#pragma once

#include "noc/PVector.h"
#include "noc/Sketch.h"
#include "Settings.h"
#include <cmath>
#include <vector>

/*
General Structure notes.
 My classes tend to have a similar naming scheme and flow. I start with the 'exist' method.
 Exist is what an object needs to do every frame. Usually 'existing' consists of four main things.
 1) Find the velocity. This involves determining what influences there are on the velocity.
 2) Apply the velocity to the location.
 3) Render the object.
 4) Age the object.

 I also use the metaphor of aging and death. When first made, a particle's age will be zero.
 Every frame, the age will increment. If the age reaches the lifeSpan (which is a random number
 that I set in the constructor), then the boolean ISDEAD is set to true and the arraylist iterator
 removes the dead element from the list.
 */

// PORTING NOTES (2D SFML shim vs. the original OpenGL/Vec3D sketch):
//  - Vec3D -> PVector (2D shim; z is carried along but not used for any
//    real depth projection since Sketch.h is a 2D renderer).
//  - There is no camera/perspective in this port, so particles are drawn
//    directly in screen space.
//  - renderImage()/PImage-based textured sprites aren't backed by the
//    shim; particles are rendered as filled, alpha-faded circles instead
//    (color still follows the original's age-based red->blue formula).
//  - OpenGL additive blending isn't wired up; overlapping particles use
//    the shim's normal alpha compositing.
//  - The original mutates the *caller's* location vector in place when
//    jittering a new particle's starting position
//    (`_loc.add(new Vec3D().randomVector()...)`), which as a side effect
//    nudges the Emitter's own location slightly every time a particle
//    spawns. This port copies `_loc` instead of mutating it, since that
//    appears to be an incidental side effect of the original rather than
//    something pedagogically important to the particle system itself.

namespace flight404_detail {
// getRads(): a Perlin-noise based angle in radians, normalized towards a
// 0..mult range using a running min/max (mirrors the original file-scope
// minNoise/maxNoise/getRads()).
inline float getRads(Sketch& p, float val1, float val2, float mult, float div, float counter) {
    static float minNoise = 0.499f;
    static float maxNoise = 0.501f;

    float rads = p.noise(val1 / div, val2 / div, counter / div);

    if (rads < minNoise) minNoise = rads;
    if (rads > maxNoise) maxNoise = rads;

    rads -= minNoise;
    rads *= 1.0f / (maxNoise - minNoise);

    return rads * mult;
}
} // namespace flight404_detail

class Particle {
public:
    int len;                  // number of elements in position array
    std::vector<PVector> loc; // array of position vectors (trail)
    PVector startLoc;         // just used to make sure every loc[] is initialized to the same position
    PVector vel;              // velocity vector
    PVector perlin;           // perlin noise vector
    float radius;             // particle's size
    float age;                // current age of particle
    int lifeSpan;             // max allowed age of particle
    float agePer;             // range from 1.0 (birth) to 0.0 (death)
    float bounceAge;          // amount to age particle when it bounces off floor
    bool ISDEAD;               // if age == lifeSpan, make particle die
    bool ISBOUNCING;           // if particle hits the floor...

    Particle(Sketch& p, Flight404Settings& env, PVector _loc, PVector _vel)
        : ISDEAD(false), ISBOUNCING(false), p(p), env(env) {
        radius = random(10, 40);
        len = static_cast<int>(radius);

        // See PORTING NOTES above: copy rather than mutate the caller's loc.
        startLoc = PVector::add(_loc, PVector::mult(PVector::random2D(), random(5.0f)));

        loc.assign(len, startLoc);

        vel = PVector::add(PVector::mult(_vel, 0.5f), PVector::mult(PVector::random2D(), random(10.0f)));

        perlin = PVector(0, 0);

        age = 0;
        bounceAge = 2;
        lifeSpan = static_cast<int>(radius);
    }

    void exist() {
        if (env.ALLOWPERLIN)
            findPerlin();

        findVelocity();
        setPosition();
        render();
        setAge();
    }

    void findPerlin() {
        float xyRads = flight404_detail::getRads(p, loc[0].x, loc[0].z, 10.0f, 20.0f, static_cast<float>(p.frameCount));
        float yRads = flight404_detail::getRads(p, loc[0].x, loc[0].y, 10.0f, 20.0f, static_cast<float>(p.frameCount));
        perlin.set(std::cos(xyRads), -std::sin(yRads), std::sin(xyRads));
        perlin.mult(0.5f);
    }

    void findVelocity() {
        if (env.ALLOWGRAVITY)
            vel.add(env.gravity);

        if (env.ALLOWPERLIN)
            vel.add(perlin);

        if (env.ALLOWFLOOR) {
            if (loc[0].y + vel.y > env.floorLevel) {
                ISBOUNCING = true;
            } else {
                ISBOUNCING = false;
            }
        }

        if (ISBOUNCING) {
            vel.mult(0.75f);
            vel.y *= -0.5f;
        }
    }

    void setPosition() {
        // Every frame, the current location will be passed on to
        // the next element in the location array. Think 'cursor trail effect'.
        for (int i = len - 1; i > 0; i--) {
            loc[i] = loc[i - 1];
        }

        // Set the initial location.
        // loc[0] represents the current position of the particle.
        loc[0].add(vel);
    }

    void render() {
        // As the particle ages, it will gain blue but will lose red and green.
        // color c = color( agePer, agePer*.75, 1.0 - agePer );
        // renderImage(particleImg, loc[0], radius * agePer, c, 1.0 );
        p.noStroke();
        p.fill(agePer * 255, agePer * 0.75f * 255, (1.0f - agePer) * 255, 255);
        p.ellipse(loc[0].x, loc[0].y, radius * agePer, radius * agePer);
    }

    void renderTrails() {
        // Approximated in 2D: rather than a 3D QUAD_STRIP ribbon built from
        // cross products (see the original .pde), each trail segment is
        // drawn as its own quad offset perpendicular to the segment's
        // direction -- same gradient-fill-per-segment look, computed in 2D.
        for (int i = 0; i < len - 2; i++) {
            float per = 1.0f - static_cast<float>(i) / static_cast<float>(len - 1);

            PVector a = loc[i];
            PVector b = loc[i + 1];
            PVector dir = PVector::sub(a, b);
            // Perpendicular to `dir` in 2D (equivalent in spirit to the
            // cross-product-derived ribbon normal in the original).
            PVector perp(-dir.y, dir.x);
            perp.normalize();

            float off = radius * agePer * per * 0.1f;
            float xOff = perp.x * off;
            float yOff = perp.y * off;

            p.noStroke();
            p.fill(per * 255, per * 0.5f * 255, (1.5f - per) * 255, per * 255);
            p.quad(a.x - xOff, a.y - yOff, a.x + xOff, a.y + yOff,
                   b.x + xOff, b.y + yOff, b.x - xOff, b.y - yOff);
        }
    }

    void setAge() {
        if (env.ALLOWFLOOR) {
            if (ISBOUNCING) {
                age += bounceAge;
                bounceAge++;
            } else {
                age += 0.25f;
            }
        } else {
            age++;
        }

        if (age > lifeSpan) {
            ISDEAD = true;
        } else {
            // When spawned, the agePer is 1.0.
            // When death occurs, the agePer is 0.0.
            agePer = 1.0f - age / static_cast<float>(lifeSpan);
        }
    }

private:
    Sketch& p;
    Flight404Settings& env;
};
