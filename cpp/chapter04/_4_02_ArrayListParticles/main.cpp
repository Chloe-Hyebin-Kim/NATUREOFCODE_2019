// The Nature of Code
// Daniel Shiffman

// Example 4-2: Array List of Particles

#include "noc/Sketch.h"
#include "Particle.h"
#include <memory>
#include <vector>

class ArrayListParticlesSketch : public Sketch {
public:
    // Particle stores a Sketch& reference, so it can't be reassigned/moved
    // by std::vector's internal shifting during erase(); a vector of
    // unique_ptr<Particle> gives us Java ArrayList<Particle>-like reference
    // semantics and is erase-safe.
    std::vector<std::unique_ptr<Particle>> particles;

    void setup() override {
        size(800, 200);
        smooth();
    }

    void draw() override {
        background(255);

        particles.push_back(std::make_unique<Particle>(*this, PVector(width / 2.0f, 50)));

        // Using a reverse index loop so we can erase() while iterating,
        // matching the original's Iterator.remove() during traversal.
        for (int i = particles.size() - 1; i >= 0; i--) {
            Particle& p = *particles[i];
            p.run();
            if (p.isDead()) {
                particles.erase(particles.begin() + i);
            }
        }
    }
};

int main() {
    ArrayListParticlesSketch sketch;
    sketch.run(800, 200, "Example 4-2: Array List of Particles");
    return 0;
}
