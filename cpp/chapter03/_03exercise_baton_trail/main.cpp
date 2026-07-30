#include "noc/Sketch.h"

class BatonTrailSketch : public Sketch {
public:
    float angle = 0;

    void setup() override {
        size(800, 200);
        background(255);
        smooth();
    }

    void draw() override {
        //background(50);

        noStroke();
        fill(255, 5);
        rect(0, 0, width, height);

        fill(175);
        stroke(255);
        rectMode(CENTER);
        translate(width / 2, height / 2);
        rotate(angle);
        line(-50, 0, 50, 0);
        stroke(0);
        strokeWeight(2);
        fill(127);
        ellipse(50, 0, 48, 48);
        ellipse(-50, 0, 48, 48);

        angle += 0.05f;
    }
};

int main() {
    BatonTrailSketch sketch;
    sketch.run(800, 200, "Exercise 3: baton with trail");
    return 0;
}
