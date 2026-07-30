// Stay Within Walls
// Daniel Shiffman <http://www.shiffman.net>
// The Nature of Code

// "Made-up" Steering behavior to stay within walls

#include "noc/Sketch.h"
#include "Vehicle.h"

class Ex_6_03_StayWithinWallsTrailSketch : public Sketch {
public:
    Vehicle* v = nullptr;
    bool debug = true;

    float d = 25;

    void setup() override {
        size(800, 200);
        v = new Vehicle(*this, width / 2, height / 2, d);
        smooth();
    }

    void draw() override {
        background(255);

        if (debug) {
            stroke(175);
            noFill();
            rectMode(CENTER);
            rect(width / 2, height / 2, width - d * 2, height - d * 2);
        }

        v->boundaries();
        v->run();
    }

    void mousePressed() override {
        debug = !debug;
    }
};

int main() {
    Ex_6_03_StayWithinWallsTrailSketch sketch;
    sketch.run(800, 200, "_6_03_StayWithinWalls_trail");
    return 0;
}
