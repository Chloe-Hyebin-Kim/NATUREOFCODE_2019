// Nature of Code
// Daniel Shiffman
// http://www.learningprocessing.com

#include "noc/Sketch.h"

class Ex304SpiralSketch : public Sketch {
public:
    // A Polar coordinate, radius now starts at 0 to spiral outwards
    float r = 0;
    float theta = 0;

    void setup() override {
        size(750, 200);
        background(255);
        smooth();
    }

    void draw() override {
        // Polar to Cartesian conversion
        float x = r * cos(theta);
        float y = r * sin(theta);

        // Draw an ellipse at x,y
        noStroke();
        fill(0);
        // Adjust for center of window
        ellipse(x + width / 2, y + height / 2, 16, 16);

        // Increment the angle
        theta += 0.01f;
        // Increment the radius
        r += 0.05f;
    }
};

int main() {
    Ex304SpiralSketch sketch;
    sketch.run(750, 200, "Example 3-04: Spiral");
    return 0;
}
