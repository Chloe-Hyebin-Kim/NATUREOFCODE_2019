#include "noc/Sketch.h"

class Ex301ExerciseBatonSketch : public Sketch {
public:
    float angle = 0;

    void setup() override {
        size(750, 150);
        smooth();
    }

    void draw() override {
        background(255);

        fill(127);
        stroke(0);
        rectMode(CENTER);
        translate(width / 2, height / 2);
        rotate(angle);
        line(-50, 0, 50, 0);
        stroke(0);
        strokeWeight(2);
        fill(127);
        ellipse(50, 0, 16, 16);
        ellipse(-50, 0, 16, 16);
        angle += 0.05f;
    }
};

int main() {
    Ex301ExerciseBatonSketch sketch;
    sketch.run(750, 150, "Exercise 3-01: baton");
    return 0;
}
