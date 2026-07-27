#pragma once

#include "noc/PVector.h"
#include "noc/Sketch.h"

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
        p.fill(0, 127);
        p.ellipse(location.x, location.y, mass * 16, mass * 16);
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
            velocity.y *= -1;
            location.y = p.height;
        }
    }

private:
    Sketch& p;
};
