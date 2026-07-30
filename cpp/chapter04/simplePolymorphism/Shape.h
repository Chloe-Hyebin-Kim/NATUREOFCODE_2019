#pragma once

#include "noc/Sketch.h"

// Learning Processing
// Daniel Shiffman
// http://www.learningprocessing.com

// Example 22-2: Polymorphism

class Shape {
public:
    float x;
    float y;
    float r;

    Shape(Sketch& p, float x_, float y_, float r_) : p(p), x(x_), y(y_), r(r_) {}

    virtual ~Shape() = default;

    virtual void jiggle() {
        x += random(-1, 1);
        y += random(-1, 1);
    }

    // A generic shape does not really know how to be displayed.
    // This will be overridden in the child classes.
    virtual void display() {
        p.point(x, y);
    }

protected:
    Sketch& p;
};
