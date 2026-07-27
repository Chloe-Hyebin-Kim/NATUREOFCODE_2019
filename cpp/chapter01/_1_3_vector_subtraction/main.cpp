// The Nature of Code
// Daniel Shiffman
// Draft book

// Example 1-3: Vector subtraction

#include "noc/Sketch.h"

class VectorSubtractionSketch : public Sketch {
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

        translate(width / 2, height / 2);
        strokeWeight(2);
        stroke(0);
        line(0, 0, mouse.x, mouse.y);
    }
};

int main() {
    VectorSubtractionSketch sketch;
    sketch.run(800, 200, "Example 1-3: Vector subtraction");
    return 0;
}
