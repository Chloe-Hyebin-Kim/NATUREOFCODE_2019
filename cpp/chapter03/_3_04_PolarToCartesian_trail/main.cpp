/**
 * PolarToCartesian
 * by Daniel Shiffman.
 *
 * Convert a polar coordinate (r,theta) to cartesian (x,y):
 * x = r * cos(theta)
 * y = r * sin(theta)
 */

#include "noc/Sketch.h"

class PolarToCartesianTrailSketch : public Sketch {
public:
    float r;
    float theta;

    void setup() override {
        size(800, 200);
        background(255);
        smooth();

        // Initialize all values
        r = height * 0.45f;
        theta = 0;
    }

    void draw() override {
        //background(255);
        noStroke();
        fill(255, 5);
        rect(0, 0, width, height);

        // Translate the origin point to the center of the screen
        translate(width / 2, height / 2);

        // Convert polar to cartesian
        float x = r * cos(theta);
        float y = r * sin(theta);

        // Draw the ellipse at the cartesian coordinate
        ellipseMode(CENTER);
        fill(127);
        stroke(0);
        strokeWeight(2);
        line(0, 0, x, y);
        ellipse(x, y, 48, 48);

        // Increase the angle over time
        theta += 0.02f;
    }
};

int main() {
    PolarToCartesianTrailSketch sketch;
    sketch.run(800, 200, "Example 3: Polar to Cartesian with trail");
    return 0;
}
