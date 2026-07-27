#pragma once

#include "noc/PVector.h"
#include "noc/Sketch.h"

class Mover {
public:
    PVector location;
    PVector velocity;
    PVector acceleration;
    float mass;

    // Note: x and y are unused in the original .pde -- the constructor
    // randomizes the starting location itself instead of using them.
    // Preserved faithfully here even though it looks like dead code.
    Mover(Sketch& p, float m, float x, float y) : p(p) {
        (void)x;
        (void)y;
        mass = m;
        location = PVector(random(p.width), random(p.height));
        velocity = PVector(1, 0);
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
        p.ellipse(location.x, location.y, mass * 25, mass * 25);
    }

private:
    Sketch& p;
};
