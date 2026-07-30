// The Nature of Code
// Daniel Shiffman
// Draft book

// Example 1-5: Vector magnitude

#include "noc/Sketch.h"

class VectorMagnitudeSketch : public Sketch {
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

        float m = mouse.mag();
        fill(0);
        noStroke();
        rect(0, 0, m, 10);

        translate(width / 2, height / 2);
        stroke(0);
        strokeWeight(2);
        line(0, 0, mouse.x, mouse.y);
    }
};

int main() {
    VectorMagnitudeSketch sketch;
    sketch.run(800, 200, "Example 1-5: Vector magnitude");
    return 0;
}
