// The Nature of Code
// Daniel Shiffman

// Example 4-7: Particle System with Forces and a Repeller

#include "noc/Sketch.h"
#include "ParticleSystem.h"
#include "Repeller.h"
#include <memory>

class ParticleSystemForcesRepellerSketch : public Sketch {
public:
    std::unique_ptr<ParticleSystem> ps;
    std::unique_ptr<Repeller> repeller;

    void setup() override {
        size(800, 200);
        smooth();
        ps = std::make_unique<ParticleSystem>(*this, PVector(width / 2.0f, 50));
        repeller = std::make_unique<Repeller>(*this, width / 2.0f - 20, height / 2.0f);
    }

    void draw() override {
        background(255);
        ps->addParticle();

        // Apply gravity force to all Particles
        PVector gravity(0, 0.1f);
        ps->applyForce(gravity);

        ps->applyRepeller(*repeller);

        repeller->display();
        ps->run();
    }
};

int main() {
    ParticleSystemForcesRepellerSketch sketch;
    sketch.run(800, 200, "Example 4-7: Particle System with Forces and a Repeller");
    return 0;
}
