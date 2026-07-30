// The Nature of Code
// Daniel Shiffman

// Example 4-6: Particle System with Forces

#include "noc/Sketch.h"
#include "ParticleSystem.h"
#include <memory>

class ParticleSystemForcesSketch : public Sketch {
public:
    std::unique_ptr<ParticleSystem> ps;

    void setup() override {
        size(800, 200);
        smooth();
        ps = std::make_unique<ParticleSystem>(*this, PVector(width / 2.0f, 50));
    }

    void draw() override {
        background(255);

        // Apply gravity force to all Particles
        PVector gravity(0, 0.1f);
        ps->applyForce(gravity);

        ps->addParticle();
        ps->run();
    }
};

int main() {
    ParticleSystemForcesSketch sketch;
    sketch.run(800, 200, "Example 4-6: Particle System with Forces");
    return 0;
}
