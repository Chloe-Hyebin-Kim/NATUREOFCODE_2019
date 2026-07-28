#pragma once

#include "noc/PVector.h"
#include "noc/Sketch.h"
#include "Settings.h"
#include <cmath>
#include <vector>

// PORTING NOTES (2D SFML shim vs. the original OpenGL/Vec3D sketch) --
// see flight404_particles_1_simple for the baseline notes; this variant
// additionally drops:
//  - renderReflection()'s textured floor reflection: approximated as a
//    flattened (vertically squashed), dimmed ellipse at floor level.
//  - the caller-location-mutation quirk when jittering a new particle's
//    start position: this port copies rather than mutates, as in variant 1.

namespace flight404_detail {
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
    PVector startLoc;
    PVector vel;              // velocity vector
    PVector perlin;           // perlin noise vector
    float radius;             // particle's size
    float age;                // current age of particle
    int lifeSpan;             // max allowed age of particle
    float agePer;             // range from 1.0 (birth) to 0.0 (death)
    int gen;                  // number of times particle has been involved in a SPLIT
    float bounceAge;          // amount to age particle when it bounces off floor
    float bounceVel;          // speed at impact
    bool ISDEAD;
    bool ISBOUNCING;
    bool ISSPLIT;

    Particle(Sketch& p, Flight404Settings& env, int _gen, PVector _loc, PVector _vel)
        : gen(_gen), ISDEAD(false), ISBOUNCING(false), ISSPLIT(false), p(p), env(env) {
        radius = random(10 - gen, 50 - (gen - 1) * 10);

        len = static_cast<int>(radius * 0.5f);
        // See PORTING NOTES: copy rather than mutate the caller's loc.
        startLoc = PVector::add(_loc, PVector::mult(PVector::random2D(), random(1.0f)));

        loc.assign(len, startLoc);

        vel = _vel.copy();
        if (gen > 1) {
            vel.add(PVector::mult(PVector::random2D(), random(7.0f)));
        } else {
            vel.add(PVector::mult(PVector::random2D(), random(10.0f)));
        }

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
        float xyRads = flight404_detail::getRads(p, loc[0].x, loc[0].z, 20.0f, 50.0f, static_cast<float>(p.frameCount));
        float yRads = flight404_detail::getRads(p, loc[0].x, loc[0].y, 20.0f, 50.0f, static_cast<float>(p.frameCount));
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

        // if the particle is moving fast enough, when it hits the ground it can
        // split into a bunch of smaller particles.
        if (ISBOUNCING) {
            bounceVel = vel.mag();

            vel.mult(0.7f);
            vel.y *= -((radius / 40.0f) * 0.5f);

            if (bounceVel > 15.0f && gen < 4)
                ISSPLIT = true;
        } else {
            ISSPLIT = false;
        }
    }

    void setPosition() {
        for (int i = len - 1; i > 0; i--) {
            loc[i] = loc[i - 1];
        }

        loc[0].add(vel);
    }

    void render() {
        // color c = color( agePer - .5, agePer*.25, 1.5 - agePer );
        // renderImage(images.particle, loc[0], radius * agePer, c, 1.0 );
        p.noStroke();
        p.fill((agePer - 0.5f) * 255, agePer * 0.25f * 255, (1.5f - agePer) * 255, 255);
        p.ellipse(loc[0].x, loc[0].y, radius * agePer, radius * agePer);

        // Rendering two graphics here. Makes the particles more vivid,
        // but will hinder the performance.
        // c = color( 1, agePer, agePer );
        p.fill(255, agePer * 255, agePer * 255, agePer * 255);
        p.ellipse(loc[0].x, loc[0].y, radius * agePer * 0.5f, radius * agePer * 0.5f);
    }

    void renderReflection() {
        float altitude = env.floorLevel - loc[0].y;
        float reflectMaxAltitude = 25.0f;
        float yPer = (1.0f - (altitude / reflectMaxAltitude)) * 0.5f;

        if (yPer > 0.05f) {
            // renderImageOnFloor(...) -- approximated as a flattened,
            // dimmed ellipse sitting on the floor line.
            p.noStroke();
            p.fill(agePer * 255, agePer * 0.25f * 255, 0, (yPer + random(0.2f)) * 255);
            float diam = radius * agePer * 8.0f * yPer;
            p.ellipse(loc[0].x, env.floorLevel, diam, diam * 0.25f);
        }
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
            PVector perp(-dir.y, dir.x);
            perp.normalize();

            float off = radius * agePer * per * 0.05f;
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
                age += 0.025f;
            }
        } else {
            age++;
        }

        if (age > lifeSpan) {
            ISDEAD = true;
        } else {
            agePer = 1.0f - age / static_cast<float>(lifeSpan);
        }
    }

private:
    Sketch& p;
    Flight404Settings& env;
};
