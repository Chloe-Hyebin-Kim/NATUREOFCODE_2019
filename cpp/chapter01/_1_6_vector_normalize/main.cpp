// Normalize
// by Daniel Shiffman.
//
// Demonstration of normalizing a vector.
// Normalizing a vector sets its length to 1.

#include "noc/Sketch.h"

class VectorNormalizeSketch : public Sketch {
public:
    void setup() override {
        size(800, 200);
        smooth();
    }

    void draw() override {
        background(255);

        // A vector that points to the mouse location
        PVector mouse(mouseX, mouseY);
        // A vector that points to the center of the window
        PVector center(width / 2, height / 2);
        // Subtract center from mouse which results in a vector that points from center to mouse
        mouse.sub(center);

        // Normalize the vector
        mouse.normalize();

        // Multiply its length by 50
        mouse.mult(150);

        translate(width / 2, height / 2);
        // Draw the resulting vector
        stroke(0);
        strokeWeight(2);
        line(0, 0, mouse.x, mouse.y);
    }
};

int main() {
    VectorNormalizeSketch sketch;
    sketch.run(800, 200, "Normalize");
    return 0;
}
