// Smoke Particle System
// Daniel Shiffman <http://www.shiffman.net>

// Example 4-9: Additive Blending

// A basic smoke effect using a particle system
// Each particle is rendered as an alpha masked image
//
// NOTE on fidelity: two features of the original aren't backed by the
// SFML shim:
//   - loadImage()/PImage: the "texture.png" alpha-masked image isn't
//     loaded; Particle::render() draws a circle sized to match the
//     original 32x32 texture instead (see Particle.h).
//   - blendMode(ADD): SFML additive blending (sf::BlendAdd) isn't wired
//     into Sketch::ellipse()/fill() (Sketch.h is shared with other
//     examples and intentionally not modified for this one sketch), so
//     overlapping particles are approximated via the shim's normal alpha
//     compositing rather than true GPU additive blending. The visual
//     brightening-on-overlap effect the book demonstrates will therefore
//     be more subdued here than in the original.

#include "noc/Sketch.h"
#include "ParticleSystem.h"
#include <memory>

class AdditiveBlendingSketch : public Sketch {
public:
    std::unique_ptr<ParticleSystem> ps;

    void setup() override {
        size(800, 200); // originally size(800, 200, P2D)

        // Create an alpha masked image to be applied as the particle's
        // texture -- omitted; see the note above.

        ps = std::make_unique<ParticleSystem>(*this, 0, PVector(width / 2.0f, 50));
        smooth();
    }

    void draw() override {
        // blendMode(ADD); -- not implemented by the shim, see note above.

        background(0);

        ps->run();
        for (int i = 0; i < 10; i++) {
            ps->addParticle();
        }
    }
};

int main() {
    AdditiveBlendingSketch sketch;
    sketch.run(800, 200, "Example 4-9: Additive Blending");
    return 0;
}
