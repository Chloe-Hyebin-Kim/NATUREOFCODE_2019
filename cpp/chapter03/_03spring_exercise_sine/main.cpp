#include "noc/Sketch.h"

class SpringExerciseSineSketch : public Sketch {
public:
    float angle = 0;
    float aVelocity = 0.05f;

    void setup() override {
        size(640, 360);
        smooth();
    }

    void draw() override {
        background(255);

        float x = width / 2;
        float y = map(sin(angle), -1, 1, 50, 250);
        angle += aVelocity;

        ellipseMode(CENTER);
        stroke(0);
        fill(175);
        line(x, 0, x, y);
        ellipse(x, y, 20, 20);
    }
};

int main() {
    SpringExerciseSineSketch sketch;
    sketch.run(640, 360, "Exercise 3: spring sine");
    return 0;
}
