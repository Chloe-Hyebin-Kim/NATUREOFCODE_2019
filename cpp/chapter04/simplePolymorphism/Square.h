#pragma once

#include "noc/Sketch.h"
#include "Shape.h"

// Learning Processing
// Daniel Shiffman
// http://www.learningprocessing.com

// Example 22-2: Polymorphism

class Square : public Shape {
public:
    // Variables are inherited from the parent.
    // We could also add variables unique to the Square class if we so desire

    Square(Sketch& p, float x_, float y_, float r_) : Shape(p, x_, y_, r_) {}

    // Inherits jiggle() from parent

    // The square overrides its parent for display.
    void display() override {
        p.rectMode(CENTER);
        p.fill(175);
        p.stroke(0);
        p.rect(x, y, r, r);
    }
};
