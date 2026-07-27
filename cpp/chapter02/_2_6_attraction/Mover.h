#pragma once

#include "noc/PVector.h"
#include "noc/Sketch.h"

class Mover {
public:
    PVector location;
    PVector velocity;
    PVector acceleration;
    float mass;

    explicit Mover(Sketch& p) : p(p) {
        location = PVector(400, 50);
        velocity = PVector(1, 0);
        acceleration = PVector(0, 0);
        mass = 1;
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
        p.fill(127);
        p.ellipse(location.x, location.y, 16, 16);
    }

    void checkEdges() {

        if (location.x > p.width) {
            location.x = 0;
        } else if (location.x < 0) {
            location.x = p.width;
        }

        if (location.y > p.height) {
            velocity.y *= -1;
            location.y = p.height;
        }
    }

private:
    Sketch& p;
};
