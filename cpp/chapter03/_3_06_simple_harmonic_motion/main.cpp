#include "noc/Sketch.h"

class SimpleHarmonicMotion2Sketch : public Sketch {
public:
    float angle = 0;
    float aVelocity = 0.03f;

    void setup() override {
        size(640, 360);

        smooth();
    }

    void draw() override {
        background(255);

        float amplitude = 300;
        float x = amplitude * cos(angle);
        angle += aVelocity;

        ellipseMode(CENTER);
        stroke(0);
        fill(175);
        translate(width / 2, height / 2);
        line(0, 0, x, 0);
        ellipse(x, 0, 20, 20);
    }
};

int main() {
    SimpleHarmonicMotion2Sketch sketch;
    sketch.run(640, 360, "Example 3-06: Simple Harmonic Motion");
    return 0;
}
