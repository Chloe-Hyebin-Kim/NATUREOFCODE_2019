// Sine Wave
// Daniel Shiffman <http://www.shiffman.net>

#include "noc/Sketch.h"
#include "Wave.h"
#include <memory>

class OOPWaveParticlesSketch : public Sketch {
public:
    // Two wave objects
    std::unique_ptr<Wave> wave0;
    std::unique_ptr<Wave> wave1;

    void setup() override {
        size(640, 360);
        smooth();
        // Initialize a wave with starting point, width, amplitude, and period
        wave0 = std::make_unique<Wave>(*this, PVector(200, 75), 100, 20, 500);
        wave1 = std::make_unique<Wave>(*this, PVector(150, 250), 300, 40, 220);
    }

    void draw() override {
        background(255);

        // Update and display waves
        wave0->calculate();
        wave0->display();

        wave1->calculate();
        wave1->display();
    }
};

int main() {
    OOPWaveParticlesSketch sketch;
    sketch.run(640, 360, "OOP Wave Particles");
    return 0;
}
