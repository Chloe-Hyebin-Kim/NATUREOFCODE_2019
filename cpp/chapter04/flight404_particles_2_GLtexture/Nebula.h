#pragma once

#include "noc/PVector.h"
#include "noc/Sketch.h"
#include <cmath>

// A small "smoke puff" effect spawned by the emitter/particles.
//
// PORTING NOTE: the original's `vel` is derived from `pov.eyeNormal`, the
// camera's forward vector, so nebulae always drift towards the viewer.
// This port has no 3D camera, so nebulae instead drift gently upward
// (a reasonable stand-in for smoke), and renderImageAndRotate()'s textured
// corona sprite is drawn as a soft alpha-faded circle (the `rot` field is
// kept for fidelity but has no visible effect on a circle).
class Nebula {
public:
    PVector loc;
    PVector vel;
    float radius;
    float scaleFac;
    float age;
    int lifeSpan;
    float agePer;
    float rot;
    float colorR, colorG, colorB;

    bool ISDEAD;
    bool ISGROUNDED;

    Nebula(Sketch& p, PVector _loc, float _radius, bool _ISGROUNDED) : ISDEAD(false), p(p) {
        loc = _loc.copy();
        vel = PVector(0, -0.5f); // stand-in for pov.eyeNormal * 2.0 (see note above)
        radius = random(_radius * 0.8f, _radius * 1.75f);

        scaleFac = random(1.005f, 1.10f);
        age = 0;
        lifeSpan = static_cast<int>(random(10, 30));
        rot = random(TWO_PI);
        colorR = random(0.75f, 1.0f);
        colorG = random(0.5f, 0.75f);
        colorB = random(0.2f, 0.8f);
        ISGROUNDED = _ISGROUNDED;

        if (ISGROUNDED) {
            scaleFac = random(1.01f, 1.025f);
            vel.y -= random(1.0f);
            radius *= 2.0f;
        }
    }

    void exist() {
        move();
        render();
        checkAge();
    }

    void move() {
        radius *= scaleFac;
        loc.add(vel);
    }

    void render() {
        // renderImageAndRotate(images.corona, loc, radius, c, sin(agePer*PI) * .4, rot);
        float alpha = std::sin(agePer * PI) * 0.4f;
        p.noStroke();
        p.fill(colorR * 255, colorG * 255, colorB * 255, alpha * 255);
        p.ellipse(loc.x, loc.y, radius, radius);
    }

    void checkAge() {
        age++;
        agePer = 1.0f - age / static_cast<float>(lifeSpan);

        if (age > lifeSpan)
            ISDEAD = true;
    }

private:
    Sketch& p;
};
