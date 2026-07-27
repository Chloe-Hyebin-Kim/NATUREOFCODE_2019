// The Nature of Code
// Daniel Shiffman
// Draft book

// Example 1-4: Vector multiplication

#include "noc/Sketch.h"

class VectorMultiplicationSketch : public Sketch {
public:
    void setup() override {
        size(800, 200);
        smooth();
    }

    void draw() override {
        background(255);

        PVector mouse(mouseX, mouseY);
        PVector center(width / 2, height / 2);
        mouse.sub(center);

        // Multiplying a vector!  The vector is now half its original size (multiplied by 0.5).
        mouse.mult(0.5f);

        translate(width / 2, height / 2);
        strokeWeight(2);
        stroke(0);
        line(0, 0, mouse.x, mouse.y);
    }
};

int main() {
    VectorMultiplicationSketch sketch;
    sketch.run(800, 200, "Example 1-4: Vector multiplication");
    return 0;
}
