// The Nature of Code
// Daniel Shiffman

// Example 4-3: Particle System with a Class

#include "noc/Sketch.h"
#include "ParticleSystem.h"
#include <memory>

class ParticleSystemClassSketch : public Sketch {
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
    ParticleSystemClassSketch sketch;
    sketch.run(800, 200, "Example 4-3: Particle System with a Class");
    return 0;
}
