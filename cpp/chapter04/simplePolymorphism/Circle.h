#pragma once

#include "noc/Sketch.h"
#include "Shape.h"

// Learning Processing
// Daniel Shiffman
// http://www.learningprocessing.com

// Example 22-2: Polymorphism

class Circle : public Shape {
public:
    // Inherits all instance variables from parent + adding one.
    // Processing's packed `color` type is represented here as an explicit
    // grayscale + alpha pair (Compat.h's color() helper isn't part of the
    // shim, and fill()/stroke() already take separate float components).
    float colorGray;
    float colorAlpha;

    Circle(Sketch& p, float x_, float y_, float r_, float colorGray_, float colorAlpha_ = 255)
        : Shape(p, x_, y_, r_), colorGray(colorGray_), colorAlpha(colorAlpha_) {}

    // Call the parent jiggle, but do some more stuff too
    void jiggle() override {
        Shape::jiggle();
        // The Circle jiggles its size as well as its x,y location.
        r += random(-1, 1);
        r = constrain(r, 0.0f, 100.0f);
    }

    // The changeColor() function is unique to the Circle class.
    void changeColor() {
        colorGray = random(255);
        colorAlpha = 255; // color(v) resets alpha to opaque, as in Processing
    }

    void display() override {
        p.ellipseMode(CENTER);
        p.fill(colorGray, colorAlpha);
        p.stroke(0);
        p.ellipse(x, y, r, r);
    }
};
