// Angle Between Two Vectors
// Daniel Shiffman <http://www.shiffman.net>
// The Nature of Code

// Using the dot product to compute the angle between two vectors

#include <cmath>
#include <string>

#include "noc/Sketch.h"

// PVector.h (shared shim, not editable from this chapter) doesn't implement
// PVector.angleBetween(), so it's ported here as a free function using the
// same dot-product formula.
static float angleBetween(const PVector& a, const PVector& b) {
    float amag = a.mag();
    float bmag = b.mag();
    if (amag == 0 || bmag == 0) return 0;
    float dotmagmag = PVector::dot(a, b) / (amag * bmag);
    // Clamp to compensate for rounding errors
    return std::acos(constrain(dotmagmag, -1.0f, 1.0f));
}

class Ex_6_09_AngleBetweenSketch : public Sketch {
public:
    void setup() override {
        size(200, 200);
        smooth();
    }

    void draw() override {
        background(255);

        // A "vector" (really a point) to store the mouse location and screen center location
        PVector mouseLoc(mouseX, mouseY);
        PVector centerLoc(width / 2, height / 2);

        // Aha, a vector to store the displacement between the mouse and center
        PVector v = PVector::sub(mouseLoc, centerLoc);
        v.normalize();
        v.mult(75);

        PVector xaxis(75, 0);
        // Render the vector
        drawVector(v, centerLoc, 1.0f);
        drawVector(xaxis, centerLoc, 1.0f);

        float theta = angleBetween(v, xaxis);

        fill(0);
        text(std::to_string(static_cast<int>(degrees(theta))) + " degrees\n" +
                 std::to_string(theta) + " radians",
             10, 160);
    }

    // Renders a vector object 'v' as an arrow and a location 'loc'
    void drawVector(const PVector& v, const PVector& loc, float scayl) {
        pushMatrix();
        float arrowsize = 6;
        // Translate to location to render vector
        translate(loc.x, loc.y);
        stroke(0);
        strokeWeight(2);
        // Call vector heading function to get direction (pointing up is a heading of 0)
        rotate(v.heading2D());
        // Calculate length of vector & scale it to be bigger or smaller if necessary
        float len = v.mag() * scayl;
        // Draw three lines to make an arrow
        line(0, 0, len, 0);
        line(len, 0, len - arrowsize, +arrowsize / 2);
        line(len, 0, len - arrowsize, -arrowsize / 2);
        popMatrix();
    }
};

int main() {
    Ex_6_09_AngleBetweenSketch sketch;
    sketch.run(200, 200, "Ex_6_09_AngleBetween");
    return 0;
}
