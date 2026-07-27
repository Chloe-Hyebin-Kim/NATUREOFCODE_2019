#pragma once

#include "noc/PVector.h"
#include "noc/Sketch.h"

// The original .pde declares `float g = 1;` as a sketch-wide global in the
// main tab, read directly by both Mover::repel() and Attractor::attract()
// (each defined in its own tab) -- Processing compiles all tabs into one
// class, so this "just works" there. In C++, Mover.h/Attractor.h/main.cpp
// are separate translation units, so we mirror the same global via
// extern/definition: declared here, defined once in main.cpp.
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
        p.fill(175, 200);
        p.ellipse(location.x, location.y, mass * 2, mass * 2);
    }

    PVector repel(const Mover& m) {
        PVector force = PVector::sub(location, m.location);             // Calculate direction of force
        float distance = force.mag();                                  // Distance between objects
        distance = constrain(distance, 1.0f, 10000.0f);                 // Limiting the distance to eliminate "extreme" results for very close or very far objects
        force.normalize();                                             // Normalize vector (distance doesn't matter here, we just want this vector for direction

        float strength = (g * mass * m.mass) / (distance * distance);  // Calculate gravitional force magnitude
        force.mult(-1 * strength);                                     // Get force vector --> magnitude * direction
        return force;
    }

    void checkEdges() {

        if (location.x > p.width) {
            location.x = p.width;
            velocity.x *= -1;
        } else if (location.x < 0) {
            location.x = 0;
            velocity.x *= -1;
        }

        if (location.y > p.height) {
            location.y = p.height;
            velocity.y *= -1;
        } else if (location.y < 0) {
            location.y = 0;
            velocity.y *= -1;
        }
    }

private:
    Sketch& p;
};
