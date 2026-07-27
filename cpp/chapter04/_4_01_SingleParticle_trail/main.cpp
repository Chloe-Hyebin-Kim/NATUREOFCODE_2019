// The Nature of Code
// Daniel Shiffman

// Example 4-1: Single Particle (trail variant)

#include "noc/Sketch.h"
#include "Particle.h"
#include <memory>

class SingleParticleTrailSketch : public Sketch {
public:
    std::unique_ptr<Particle> p;

    void setup() override {
        size(800, 200);
        p = std::make_unique<Particle>(*this, PVector(width / 2.0f, 20));
        background(255);
        smooth();
    }

    // NOTE: Sketch::run() clears the window to white every frame before
    // calling draw(), regardless of whether background() is called here
    // (unlike Processing, which retains the previous frame's pixels when
    // no full-opacity background() is drawn). So this translucent
    // fill(255, 5) + rect() trick -- which in Processing slowly fades the
    // accumulated trail to white -- has nothing to fade here; the particle
    // still renders correctly each frame, just without the lingering trail.
    void draw() override {
        if (mouseIsPressed) {
            noStroke();
            fill(255, 5);
            rect(0, 0, width, height);

            p->run();
            if (p->isDead()) {
                // println("Particle dead!");
            }
        }
    }
};

int main() {
    SingleParticleTrailSketch sketch;
    sketch.run(800, 200, "Example 4-1: Single Particle (trail variant)");
    return 0;
}
