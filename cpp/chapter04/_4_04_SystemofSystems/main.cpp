// The Nature of Code
// Daniel Shiffman

// Example 4-4: System of Systems

// Particles are generated each cycle through draw(),
// fall with gravity and fade out over time
// A ParticleSystem object manages a variable size (ArrayList)
// list of particles.

#include "noc/Sketch.h"
#include "ParticleSystem.h"
#include <vector>

class SystemOfSystemsSketch : public Sketch {
public:
    std::vector<ParticleSystem> systems;

    void setup() override {
        size(800, 200);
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
    SystemOfSystemsSketch sketch;
    sketch.run(800, 200, "Example 4-4: System of Systems");
    return 0;
}
