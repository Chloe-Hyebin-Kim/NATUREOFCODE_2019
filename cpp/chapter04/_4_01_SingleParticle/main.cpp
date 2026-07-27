// The Nature of Code
// Daniel Shiffman

// Example 4-1: Single Particle

#include "noc/Sketch.h"
#include "Particle.h"
#include <memory>

class SingleParticleSketch : public Sketch {
public:
    std::unique_ptr<Particle> p;

    void setup() override {
        size(800, 200);
        p = std::make_unique<Particle>(*this, PVector(width / 2.0f, 20));
        background(255);
        smooth();
    }

    void draw() override {
        background(255);

        p->run();
        if (p->isDead()) {
            p = std::make_unique<Particle>(*this, PVector(width / 2.0f, 20));
            //println("Particle dead!");
        }
    }
};

int main() {
    SingleParticleSketch sketch;
    sketch.run(800, 200, "Example 4-1: Single Particle");
    return 0;
}
