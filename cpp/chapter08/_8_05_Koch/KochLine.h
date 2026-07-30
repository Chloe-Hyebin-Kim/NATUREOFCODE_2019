#pragma once

#include "noc/PVector.h"
#include "noc/Sketch.h"

// Koch Curve
// Daniel Shiffman <http://www.shiffman.net>
// Nature of Code, Chapter 8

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
    PVector a;
    PVector b;

    KochLine(PVector start, PVector end) {
        a = start.copy();
        b = end.copy();
    }

    void display(Sketch& p) {
        p.stroke(0);
        p.line(a.x, a.y, b.x, b.y);
    }

    PVector start() {
        return a.copy();
    }

    PVector end() {
        return b.copy();
    }

    // This is easy, just 1/3 of the way
    PVector kochleft() {
        PVector v = PVector::sub(b, a);
        v.div(3);
        v.add(a);
        return v;
    }

    // More complicated, have to use a little trig to figure out where this PVector is!
    PVector kochmiddle() {
        PVector v = PVector::sub(b, a);
        v.div(3);

        PVector p = a.copy();
        p.add(v);

        rotateVector(v, -radians(60));
        p.add(v);

        return p;
    }

    // Easy, just 2/3 of the way
    PVector kochright() {
        PVector v = PVector::sub(a, b);
        v.div(3);
        v.add(b);
        return v;
    }
};
