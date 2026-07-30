// The Nature of Code
// Daniel Shiffman

// Example 4-5: Particle System with Inheritance and Polymorphism

#include "noc/Sketch.h"
#include "ParticleSystem.h"
#include <memory>

class ParticleSystemInheritancePolymorphismSketch : public Sketch {
public:
    std::unique_ptr<ParticleSystem> ps;

    void setup() override {
        size(800, 200);
        smooth();
        ps = std::make_unique<ParticleSystem>(*this, PVector(width / 2.0f, 50));
    }

    void draw() override {
        background(255);
        ps->addParticle();
        ps->run();
    }
};

int main() {
    ParticleSystemInheritancePolymorphismSketch sketch;
    sketch.run(800, 200, "Example 4-5: Particle System with Inheritance and Polymorphism");
    return 0;
}
