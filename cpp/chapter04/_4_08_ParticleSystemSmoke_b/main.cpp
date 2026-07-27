// Smoke Particle System
// Daniel Shiffman <http://www.shiffman.net>

// Example 4-8: Smoke Particle System (variant b)

// A basic smoke effect using a particle system
// Each particle is rendered as an alpha masked image
//
// NOTE: loadImage()/PImage aren't implemented by the SFML shim, so the
// "texture.png" alpha-masked image is not loaded here; Particle::render()
// draws a filled circle sized to match the original 32x32 texture instead
// (this matches what the original .pde of this "_b" variant already does
// in place of image(), see Particle.h).

#include "noc/Sketch.h"
#include "ParticleSystem.h"
#include <memory>

// Renders a vector object 'v' as an arrow and a location 'loc'
void drawVector(Sketch& p, PVector v, PVector loc, float scayl) {
    p.pushMatrix();
    float arrowsize = 4;
    // Translate to location to render vector
    p.translate(loc.x, loc.y);
    p.stroke(255);
    // Call vector heading function to get direction (note that pointing up is a heading of 0) and rotate
    p.rotate(v.heading2D());
    // Calculate length of vector & scale it to be bigger or smaller if necessary
    float len = v.mag() * scayl;
    // Draw three lines to make an arrow (draw pointing up since we've rotate to the proper direction)
    p.line(0, 0, len, 0);
    p.line(len, 0, len - arrowsize, +arrowsize / 2);
    p.line(len, 0, len - arrowsize, -arrowsize / 2);
    p.popMatrix();
}

class ParticleSystemSmokeBSketch : public Sketch {
public:
    std::unique_ptr<ParticleSystem> ps;

    void setup() override {
        size(383, 200);
        ps = std::make_unique<ParticleSystem>(*this, 0, PVector(width / 2.0f, height - 25.0f));
        smooth();
    }

    void draw() override {
        background(0);

        // Calculate a "wind" force based on mouse horizontal position
        float dx = map(mouseX, 0, width, -0.2f, 0.2f);
        PVector wind(dx, 0);
        ps->applyForce(wind);
        ps->run();
        for (int i = 0; i < 2; i++) {
            ps->addParticle();
        }

        // Draw an arrow representing the wind force
        drawVector(*this, wind, PVector(width / 2.0f, 50, 0), 500);
    }
};

int main() {
    ParticleSystemSmokeBSketch sketch;
    sketch.run(383, 200, "Example 4-8: Smoke Particle System (variant b)");
    return 0;
}
