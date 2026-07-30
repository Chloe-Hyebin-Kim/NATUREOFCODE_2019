// Koch Curve
// Daniel Shiffman <http://www.shiffman.net>
// Nature of Code, Chapter 8

// Renders a simple fractal, the Koch snowflake
// Each recursive level drawn in sequence

#include "noc/Sketch.h"
#include "KochFractal.h"

class KochSketch : public Sketch {
public:
    KochFractal* k = nullptr;

    void setup() override {
        size(800, 250);
        background(255);
        frameRate(1); // Animate slowly
        k = new KochFractal(*this);
        smooth();
    }

    void draw() override {
        background(255);
        // Draws the snowflake!
        k->render();
        // Iterate
        k->nextLevel();
        // Let's not do it more than 5 times. . .
        if (k->getCount() > 5) {
            k->restart();
        }
    }
};

int main() {
    KochSketch sketch;
    sketch.run(800, 250, "Example 8-5: Koch Curve");
    return 0;
}
