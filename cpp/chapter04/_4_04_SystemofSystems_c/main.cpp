// The Nature of Code
// Daniel Shiffman

// Example 4-4: System of Systems (variant c)

// Particles are generated each cycle through draw(),
// fall with gravity and fade out over time
// A ParticleSystem object manages a variable size (ArrayList)
// list of particles.

#include "noc/Sketch.h"
#include "ParticleSystem.h"
#include <vector>

class SystemOfSystemsCSketch : public Sketch {
public:
    std::vector<ParticleSystem> systems;

    void setup() override {
        size(800, 200);
        systems.emplace_back(*this, 1, PVector(100, 25));
        for (int i = 0; i < 6; i++) {
            systems.emplace_back(*this, 1, PVector(random(width), random(height)));
        }

        smooth();
    }

    void draw() override {
        background(255);
        for (ParticleSystem& ps : systems) {
            ps.run();
            ps.addParticle();
        }
    }

    void mousePressed() override {
        systems.emplace_back(*this, 1, PVector(mouseX, mouseY));
    }
};

int main() {
    SystemOfSystemsCSketch sketch;
    sketch.run(800, 200, "Example 4-4: System of Systems (variant c)");
    return 0;
}
