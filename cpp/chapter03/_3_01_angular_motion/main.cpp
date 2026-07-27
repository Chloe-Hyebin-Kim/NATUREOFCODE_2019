#include "noc/Sketch.h"

class AngularMotionSketch : public Sketch {
public:
    float angle = 0;
    float aVelocity = 0;
    float aAcceleration = 0.0001f;

    void setup() override {
        size(800, 200);
        smooth();
    }

    void draw() override {
        background(255);

        fill(127);
        stroke(0);

        translate(width / 2, height / 2);
        rectMode(CENTER);
        rotate(angle);
        stroke(0);
        strokeWeight(2);
        fill(127);
        line(-60, 0, 60, 0);
        ellipse(60, 0, 16, 16);
        ellipse(-60, 0, 16, 16);

        angle += aVelocity;
        aVelocity += aAcceleration;
    }
};

int main() {
    AngularMotionSketch sketch;
    sketch.run(800, 200, "Example 3: Angular motion");
    return 0;
}
