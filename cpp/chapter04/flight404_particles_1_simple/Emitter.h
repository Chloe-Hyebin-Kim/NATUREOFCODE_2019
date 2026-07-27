#pragma once

#include "noc/PVector.h"
#include "noc/Sketch.h"
#include "Settings.h"
#include "Particle.h"
#include <memory>
#include <vector>

/*
The emitter is just an object that follows the cursor and
can spawn new particle objects. It would be easier to just make
the location vector match the cursor position but I have opted
to use a velocity vector because later I will be allowing for
multiple emitters.
*/
class Emitter {
public:
    PVector loc;
    PVector vel;
    PVector velToMouse;

    float colorR = 1, colorG = 1, colorB = 1; // myColor, colorMode(RGB,1.0) in the original

    // Particle stores a Sketch& reference, so it can't be moved/reassigned
    // by std::vector's internal shifting during erase(); a vector of
    // unique_ptr<Particle> gives us Java ArrayList<Particle>-like
    // reference semantics and is erase-safe.
    std::vector<std::unique_ptr<Particle>> particles;

    Emitter(Sketch& p, Flight404Settings& env) : p(p), env(env) {}

    void exist() {
        setVelToMouse();
        findVelocity();
        setPosition();
        iterateListExist();
        render();

        // gl.glDisable( GL.GL_TEXTURE_2D ); -- no textures in this port

        if (env.ALLOWTRAILS)
            iterateListRenderTrails();
    }

    void setVelToMouse() {
        velToMouse.set(p.mouseX - loc.x, p.mouseY - loc.y, 0);
    }

    void findVelocity() {
        vel = PVector::lerp(vel, velToMouse, 0.35f);
    }

    void setPosition() {
        loc.add(vel);

        if (env.ALLOWFLOOR) {
            if (loc.y > env.floorLevel) {
                loc.y = env.floorLevel;
                vel.y = 0;
            }
        }
    }

    void iterateListExist() {
        // Reverse index loop so we can erase() while iterating, matching
        // the original's Iterator.remove() during traversal.
        for (int i = static_cast<int>(particles.size()) - 1; i >= 0; i--) {
            Particle& particle = *particles[i];
            if (!particle.ISDEAD) {
                particle.exist();
            } else {
                particles.erase(particles.begin() + i);
            }
        }
    }

    void render() {
        // renderImage( emitterImg, loc, 150, myColor, 1.0 ); -- no textures
        // in this port; draw the emitter as a plain filled circle instead,
        // matching the original's 150px diameter.
        p.noStroke();
        p.fill(colorR * 255, colorG * 255, colorB * 255, 255);
        p.ellipse(loc.x, loc.y, 150, 150);
    }

    void iterateListRenderTrails() {
        for (auto& particle : particles) {
            particle->renderTrails();
        }
    }

    void addParticles(int amt) {
        for (int i = 0; i < amt; i++) {
            particles.push_back(std::make_unique<Particle>(p, env, loc, vel));
        }
    }

private:
    Sketch& p;
    Flight404Settings& env;
};
