// Simple Recursion
// Daniel Shiffman <http://www.shiffman.net>
// Nature of Code, Chapter 8

#include "noc/Sketch.h"

class RecursionSketch : public Sketch {
public:
    void setup() override {
        size(800, 200);
        smooth();
    }

    void draw() override {
        background(255);
        drawCircle(width / 2, height / 2, 400);
        noLoop();
    }

    // Recursive function
    void drawCircle(float x, float y, float r) {
        stroke(0);
        noFill();
        ellipse(x, y, r, r);
        if (r > 2) {
            // Now we draw two more circles, one to the left
            // and one to the right
            drawCircle(x + r / 2, y, r / 2);
            drawCircle(x - r / 2, y, r / 2);
        }
    }
};

int main() {
    RecursionSketch sketch;
    sketch.run(800, 200, "Example 8-2: Simple Recursion");
    return 0;
}
