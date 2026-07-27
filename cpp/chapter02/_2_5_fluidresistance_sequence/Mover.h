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

class Mover {
public:

    // location, velocity, and acceleration
    PVector location;
    PVector velocity;
    PVector acceleration;

    // Mass is tied to size
    float mass;

    Mover(Sketch& p, float m, float x, float y) : p(p) {
        mass = m;
        location = PVector(x, y);
        velocity = PVector(0, 0);
        acceleration = PVector(0, 0);
    }

    // Newton's 2nd law: F = M * A
    // or A = F / M
    void applyForce(const PVector& force) {
        // Divide by mass
        PVector f = PVector::div(force, mass);
        // Accumulate all forces in acceleration
        acceleration.add(f);
    }

    void update() {

        // Velocity changes according to acceleration
        velocity.add(acceleration);
        // Location changes by velocity
        location.add(velocity);
        // We must clear acceleration each frame
        acceleration.mult(0);
    }

    // Draw Mover
    void display() {
        p.stroke(0);
        p.strokeWeight(2 * 2.25f);
        p.fill(127, 200);
        p.ellipse(location.x, location.y, mass * 16, mass * 16);
    }

    // Bounce off bottom of window
    void checkEdges() {
        if (location.y > p.height) {
            velocity.y *= -0.9f;  // A little dampening when hitting the bottom
            location.y = p.height;
        }
    }

private:
    Sketch& p;
};
