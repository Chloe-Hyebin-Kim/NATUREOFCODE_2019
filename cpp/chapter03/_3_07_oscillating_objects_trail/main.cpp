// Learning Processing
// Daniel Shiffman
// http://www.learningprocessing.com

// Exercise 13-6: Encapsulate Example 13-6 into an Oscillator object. Create an array
// of Oscillators, each moving at different rates along the x and y axes. Here is some code for the
// Oscillator class to help you get started.

#include "noc/Sketch.h"
#include "Oscillator.h"
#include <memory>
#include <vector>

class OscillatingObjectsTrailSketch : public Sketch {
public:
    // An array of objects
    std::vector<std::unique_ptr<Oscillator>> oscillators;

    void setup() override {
        size(800, 200);
        smooth();
        // Initialize all objects
        for (int i = 0; i < 10; i++) {
            oscillators.push_back(std::make_unique<Oscillator>(*this));
        }
        background(255);
    }

    void draw() override {
        rectMode(CORNER);
        noStroke();
        fill(255, 10);
        rect(0, 0, width, height);
        // Run all objects
        for (auto& oscillator : oscillators) {
            oscillator->oscillate();
            oscillator->display();
        }
    }
};

int main() {
    OscillatingObjectsTrailSketch sketch;
    sketch.run(800, 200, "Exercise 13-6: Oscillating objects with trail");
    return 0;
}
