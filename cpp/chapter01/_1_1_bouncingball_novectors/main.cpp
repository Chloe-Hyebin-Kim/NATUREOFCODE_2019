// The Nature of Code
// Daniel Shiffman
// Draft book

// Example 1-1: Bouncing Ball, no vectors

#include "noc/Sketch.h"

class BouncingBallSketch : public Sketch {
public:
    float x = 100;
    float y = 100;
    float xspeed = 2.5f;
    float yspeed = 2;

    void setup() override {
        size(800, 200);
        smooth();
    }

    void draw() override {
        background(255);

        // Add the current speed to the location.
        x = x + xspeed;
        y = y + yspeed;

        if ((x > width) || (x < 0)) {
            xspeed = xspeed * -1;
        }
        if ((y > height) || (y < 0)) {
            yspeed = yspeed * -1;
        }

        // Display circle at x location
        stroke(0);
        strokeWeight(2);
        fill(127);
        ellipse(x, y, 48, 48);
    }
};

int main() {
    BouncingBallSketch sketch;
    sketch.run(800, 200, "Example 1-1: Bouncing Ball, no vectors");
    return 0;
}
