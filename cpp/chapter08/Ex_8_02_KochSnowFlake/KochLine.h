#pragma once

#include "noc/PVector.h"
#include "noc/Sketch.h"

// Koch Curve
// Daniel Shiffman <http://www.shiffman.net>

// A class to describe one line segment in the fractal
// Includes methods to calculate midPVectors along the line according to the Koch algorithm

// Rotates a PVector by theta radians (matches the free `rotate(PVector, float)`
// helper function from the original .pde; distinct from Sketch's own
// transform-stack rotate(float) member).
inline void rotateVector(PVector& v, float theta) {
    float xTemp = v.x;
    // Might need to check for rounding errors like with angleBetween function?
    v.x = v.x * std::cos(theta) - v.y * std::sin(theta);
    v.y = xTemp * std::sin(theta) + v.y * std::cos(theta);
}

class KochLine {
public:
    // Two PVectors,
    // a is the "left" PVector and
    // b is the "right PVector
    PVector start;
    PVector end;

    KochLine(PVector a, PVector b) {
        start = a.copy();
        end = b.copy();
    }

    void display(Sketch& p) {
        p.stroke(0);
        p.line(start.x, start.y, end.x, end.y);
    }

    PVector kochA() {
        return start.copy();
    }

    // This is easy, just 1/3 of the way
    PVector kochB() {
        PVector v = PVector::sub(end, start);
        v.div(3);
        v.add(start);
        return v;
    }

    // More complicated, have to use a little trig to figure out where this PVector is!
    PVector kochC() {
        PVector a = start.copy(); // Start at the beginning

        PVector v = PVector::sub(end, start);
        v.div(3);
        a.add(v);  // Move to point B

        rotateVector(v, -radians(60)); // Rotate 60 degrees
        a.add(v);  // Move to point C

        return a;
    }

    // Easy, just 2/3 of the way
    PVector kochD() {
        PVector v = PVector::sub(end, start);
        v.mult(2 / 3.0f);
        v.add(start);
        return v;
    }

    PVector kochE() {
        return end.copy();
    }
};
