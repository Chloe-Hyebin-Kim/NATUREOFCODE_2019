#pragma once

#include "noc/PVector.h"
#include "noc/Sketch.h"
#include "Settings.h"
#include "Particle.h"
#include "Nebula.h"
#include <memory>
#include <vector>

// PORTING NOTE: the original targets a `Cursor` object whose location is a
// contorted remapping of the mouse into "3D" space
// (`(mouseX - xMid) * 2.25, (mouseY - yMid) * 2.25, 0`), itself explicitly
// called "a crappy placeholder" in the source comments since it doesn't
// account for the camera. This port has no 3D camera, so the emitter
// follows the mouse directly in screen space instead (matching how
// flight404_particles_1_simple's Emitter does it), which is simpler and
// arguably closer to the intended behavior anyway.
class Emitter {
public:
    PVector loc;
    PVector vel;
    PVector velToMouse;
    float radius = 100;

    float colorR = 1, colorG = 1, colorB = 1; // myColor, colorMode(RGB,1.0) in the original

    // Particle/Nebula store a Sketch& reference, so they can't be
    // moved/reassigned by std::vector's internal shifting during erase();
    // a vector of unique_ptr gives us Java ArrayList-like reference
    // semantics and is erase-safe.
    std::vector<std::unique_ptr<Particle>> particles;
    std::vector<std::unique_ptr<Nebula>> nebulae;

    Emitter(Sketch& p, Flight404Settings& env) : p(p), env(env) {}

    void exist() {
        findVelocity();
        setPosition();
        iterateListExist();
        render();

        if (env.ALLOWTRAILS)
            iterateListRenderTrails();
    }

    void findVelocity() {
        PVector dirToMouse = PVector::mult(PVector(p.mouseX - loc.x, p.mouseY - loc.y), 0.15f);
        vel.set(dirToMouse);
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
        // Reverse index loop so we can splice in split-children and
        // erase() dead particles while iterating, matching the original's
        // "swap with last, then remove last" idiom.
        for (int i = static_cast<int>(particles.size()) - 1; i >= 0; i--) {
            Particle& particle = *particles[i];
            if (particle.ISSPLIT)
                addParticles(particle);

            if (!particle.ISDEAD) {
                particle.exist();
            } else {
                particles.erase(particles.begin() + i);
            }
        }

        if (env.ALLOWFLOOR) {
            for (auto& particle : particles) {
                particle->renderReflection();
            }
        }

        for (int i = static_cast<int>(nebulae.size()) - 1; i >= 0; i--) {
            Nebula& nebula = *nebulae[i];
            if (!nebula.ISDEAD) {
                nebula.exist();
            } else {
                nebulae.erase(nebulae.begin() + i);
            }
        }
    }

    void render() {
        // renderImage( images.emitter, loc, radius, myColor, 1.0 ); -- no
        // textures in this port; draw the emitter as a plain filled circle.
        p.noStroke();
        p.fill(colorR * 255, colorG * 255, colorB * 255, 255);
        p.ellipse(loc.x, loc.y, radius, radius);

        if (env.ALLOWNEBULA) {
            nebulae.push_back(std::make_unique<Nebula>(p, loc, 15.0f, true));
            nebulae.push_back(std::make_unique<Nebula>(p, loc, 45.0f, true));
        }

        if (env.ALLOWFLOOR) {
            renderReflection();
        }
    }

    void renderReflection() {
        float altitude = env.floorLevel - loc.y;
        float reflectMaxAltitude = 300.0f;
        float yPer = 1.0f - altitude / reflectMaxAltitude;

        p.noStroke();
        if (yPer > 0.05f) {
            p.fill(0.5f * 255, 255, yPer * 0.25f * 255, yPer * 255);
            p.ellipse(loc.x, env.floorLevel, radius * 10.0f, radius * 10.0f * 0.25f);
        }

        if (p.mouseIsPressed) {
            float diam = radius + (yPer + 1.0f) * radius * random(2.0f, 3.5f);
            p.fill(255, 0, 0, yPer * 255);
            p.ellipse(loc.x, env.floorLevel, diam, diam * 0.25f);
        }
    }

    void iterateListRenderTrails() {
        for (auto& particle : particles) {
            particle->renderTrails();
        }
    }

    void addParticles(int amt) {
        for (int i = 0; i < amt; i++) {
            particles.push_back(std::make_unique<Particle>(p, env, 1, loc, vel));
        }

        if (env.ALLOWNEBULA) {
            nebulae.push_back(std::make_unique<Nebula>(p, loc, 40.0f, false));
            nebulae.push_back(std::make_unique<Nebula>(p, loc, 100.0f, false));
        }
    }

    // play with amt if you want to control how many particles spawn when splitting
    void addParticles(Particle& splitParticle) {
        int amt = static_cast<int>(splitParticle.radius * 0.15f);
        for (int i = 0; i < amt; i++) {
            particles.push_back(std::make_unique<Particle>(p, env, splitParticle.gen + 1, splitParticle.loc[0], splitParticle.vel));
            if (env.ALLOWNEBULA)
                nebulae.push_back(std::make_unique<Nebula>(p, splitParticle.loc[0], random(5.0f, 50.0f), true));
        }
    }

private:
    Sketch& p;
    Flight404Settings& env;
};
