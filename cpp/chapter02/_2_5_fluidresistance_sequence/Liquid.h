/**
 * Forces (Gravity and Fluid Resistence) with Vectors
 * by Daniel Shiffman.
 *
 * Demonstration of multiple force acting on bodies (Mover class)
 * Bodies experience gravity continuously
 * Bodies experience fluid resistance when in "water"
 */

#pragma once

#include "noc/PVector.h"
#include "noc/Sketch.h"
#include "Mover.h"

// Liquid class
class Liquid {
public:

    // Liquid is a rectangle
    float x, y, w, h;
    // Coefficient of drag
    float c;

    Liquid(Sketch& p, float x_, float y_, float w_, float h_, float c_) : p(p) {
        x = x_;
        y = y_;
        w = w_;
        h = h_;
        c = c_;
    }

    // Is the Mover in the Liquid?
    bool contains(const Mover& m) {
        PVector l = m.location;
        if (l.x > x && l.x < x + w && l.y > y && l.y < y + h) {
            return true;
        } else {
            return false;
        }
    }

    // Calculate drag force
    PVector drag(const Mover& m) {
        // Magnitude is coefficient * speed squared
        float speed = m.velocity.mag();
        float dragMagnitude = c * speed * speed;

        // Direction is inverse of velocity
        PVector dragForce = m.velocity.copy();
        dragForce.mult(-1);

        // Scale according to magnitude
        // dragForce.setMag(dragMagnitude);
        dragForce.normalize();
        dragForce.mult(dragMagnitude);
        return dragForce;
    }

    void display() {
        p.noStroke();
        p.fill(50);
        p.rect(x, y, w, h);
    }

private:
    Sketch& p;
};
