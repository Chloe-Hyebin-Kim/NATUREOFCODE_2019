#pragma once

#include "noc/PVector.h"
#include "noc/Sketch.h"
#include "Particle.h"
#include "ParticleChild.h"
#include <memory>
#include <vector>

class ParticleSystem {
public:
    // Particle stores a Sketch& reference, so it can't be moved/reassigned
    // by std::vector's internal shifting during erase(); a vector of
    // unique_ptr<Particle> gives us Java ArrayList<Particle>-like reference
    // semantics (and polymorphism, via base-class pointers) and is
    // erase-safe.
    std::vector<std::unique_ptr<Particle>> particles;
    PVector origin;

    ParticleSystem(Sketch& p, PVector location) : p(p) {
        origin = location.copy();
    }

    void addParticle() {
        float r = random(1);
        if (r < 0.5f) {
            particles.push_back(std::make_unique<Particle>(p, origin));
        } else {
            particles.push_back(std::make_unique<ParticleChild>(p, origin));
        }
    }

    void run() {
        // Using a reverse index loop so we can erase() while iterating,
        // matching the original's Iterator.remove() during traversal.
        for (int i = particles.size() - 1; i >= 0; i--) {
            Particle& particle = *particles[i];
            particle.run();
            if (particle.isDead()) {
                particles.erase(particles.begin() + i);
            }
        }
    }

private:
    Sketch& p;
};
