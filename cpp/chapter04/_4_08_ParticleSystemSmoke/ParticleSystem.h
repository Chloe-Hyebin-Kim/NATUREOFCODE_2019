#pragma once

#include "noc/PVector.h"
#include "noc/Sketch.h"
#include "Particle.h"
#include <memory>
#include <vector>

// Smoke Particle System
// Daniel Shiffman <http://www.shiffman.net>

// A class to describe a group of Particles
// An ArrayList is used to manage the list of Particles
class ParticleSystem {
public:
    // Particle stores a Sketch& reference, so it can't be moved/reassigned
    // by std::vector's internal shifting during erase(); a vector of
    // unique_ptr<Particle> gives us Java ArrayList<Particle>-like reference
    // semantics and is erase-safe.
    std::vector<std::unique_ptr<Particle>> particles; // An arraylist for all the particles
    PVector origin;                                     // An origin point for where particles are birthed

    ParticleSystem(Sketch& p, int num, PVector v) : p(p) {
        origin = v.copy(); // Store the origin point
        for (int i = 0; i < num; i++) {
            particles.push_back(std::make_unique<Particle>(p, origin)); // Add "num" amount of particles to the arraylist
        }
    }

    void run() {
        // Using a reverse index loop so we can erase() while iterating,
        // matching the original's Iterator.remove() during traversal.
        for (int i = particles.size() - 1; i >= 0; i--) {
            Particle& particle = *particles[i];
            particle.run();
            if (particle.dead()) {
                particles.erase(particles.begin() + i);
            }
        }
    }

    // Method to add a force vector to all particles currently in the system
    void applyForce(PVector dir) {
        for (auto& particle : particles) {
            particle->applyForce(dir);
        }
    }

    void addParticle() {
        particles.push_back(std::make_unique<Particle>(p, origin));
    }

    void addParticle(std::unique_ptr<Particle> particle) {
        particles.push_back(std::move(particle));
    }

    // A method to test if the particle system still has particles
    bool dead() {
        if (particles.empty()) {
            return true;
        } else {
            return false;
        }
    }

private:
    Sketch& p;
};
