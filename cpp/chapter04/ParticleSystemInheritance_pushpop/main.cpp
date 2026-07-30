// The Nature of Code
// Daniel Shiffman

// Example 4-6 (variant): Particle System Inheritance with push/pop matrix

#include "noc/Sketch.h"
#include "ParticleSystem.h"
#include <memory>

class ParticleSystemInheritancePushPopSketch : public Sketch {
public:
    std::unique_ptr<ParticleSystem> ps;

    void setup() override {
        size(200, 200);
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
    ParticleSystemInheritancePushPopSketch sketch;
    sketch.run(200, 200, "_04_6ParticleSystemInheritance_pushpop");
    return 0;
}
