// Sine Wave
// Daniel Shiffman <http://www.shiffman.net>

#include "noc/Sketch.h"
#include "Wave.h"
#include <memory>

class OOPWaveSketch : public Sketch {
public:
    // Two wave objects
    std::unique_ptr<Wave> wave0;
    std::unique_ptr<Wave> wave1;

    void setup() override {
        size(750, 200);
        smooth();
        // Initialize a wave with starting point, width, amplitude, and period
        wave0 = std::make_unique<Wave>(*this, PVector(50, 75), 100, 20, 500);
        wave1 = std::make_unique<Wave>(*this, PVector(300, 100), 300, 40, 220);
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
    OOPWaveSketch sketch;
    sketch.run(750, 200, "Example 3-10: OOP Wave");
    return 0;
}
