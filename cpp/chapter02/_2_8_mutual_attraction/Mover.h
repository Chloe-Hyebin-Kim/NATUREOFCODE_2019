#pragma once

#include "noc/PVector.h"
#include "noc/Sketch.h"

// The original .pde declares `float g = 0.4;` as a sketch-wide global in the
// main tab, and Mover::attract() (defined in a separate tab) reads it
// directly -- Processing compiles all tabs of a sketch into one class, so
// this "just works" there. In C++, Mover.h and main.cpp are separate
// translation units, so we mirror the same global via extern/definition:
// declared here, defined once in main.cpp.
extern float g;

class Mover {
public:
    PVector location;
    PVector velocity;
    PVector acceleration;
    float mass;

    Mover(Sketch& p, float m, float x, float y) : p(p) {
        mass = m;
        location = PVector(x, y);
        velocity = PVector(0, 0);
        acceleration = PVector(0, 0);
    }

    void applyForce(const PVector& force) {
        PVector f = PVector::div(force, mass);
        acceleration.add(f);
    }

    void update() {
        velocity.add(acceleration);
        location.add(velocity);
        acceleration.mult(0);
    }

    void display() {
        p.stroke(0);
        p.strokeWeight(2);
        p.fill(0, 100);
        p.ellipse(location.x, location.y, mass * 24, mass * 24);
    }

    PVector attract(const Mover& m) {
        PVector force = PVector::sub(location, m.location);             // Calculate direction of force
        float distance = force.mag();                                  // Distance between objects
        distance = constrain(distance, 5.0f, 25.0f);                    // Limiting the distance to eliminate "extreme" results for very close or very far objects
        force.normalize();                                             // Normalize vector (distance doesn't matter here, we just want this vector for direction

        float strength = (g * mass * m.mass) / (distance * distance);  // Calculate gravitional force magnitude
        force.mult(strength);                                          // Get force vector --> magnitude * direction
        return force;
    }

private:
    Sketch& p;
};
