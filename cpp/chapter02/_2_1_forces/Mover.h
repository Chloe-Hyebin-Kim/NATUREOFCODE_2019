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
        location = PVector(30, 30);
        velocity = PVector(0, 0);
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
        p.ellipse(location.x, location.y, 48, 48);
    }

    void checkEdges() {

        if (location.x > p.width) {
            location.x = p.width;
            velocity.x *= -1;
        } else if (location.x < 0) {
            velocity.x *= -1;
            location.x = 0;
        }

        if (location.y > p.height) {
            velocity.y *= -1;
            location.y = p.height;
        }
    }

private:
    Sketch& p;
};
