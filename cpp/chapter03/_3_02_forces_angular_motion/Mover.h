#pragma once

#include "noc/PVector.h"
#include "noc/Sketch.h"

class Mover {
public:
    PVector location;
    PVector velocity;
    PVector acceleration;
    float mass;

    float angle = 0;
    float aVelocity = 0;
    float aAcceleration = 0;

    Mover(Sketch& p, float m, float x, float y) : p(p) {
        mass = m;
        location = PVector(x, y);
        velocity = PVector(random(-1, 1), random(-1, 1));
        acceleration = PVector(0, 0);
    }

    void applyForce(const PVector& force) {
        PVector f = PVector::div(force, mass);
        acceleration.add(f);
    }

    void update() {
        velocity.add(acceleration);
        location.add(velocity);

        aAcceleration = acceleration.x / 10.0f;
        aVelocity += aAcceleration;
        aVelocity = constrain(aVelocity, -0.1f, 0.1f);
        angle += aVelocity;

        acceleration.mult(0);
    }

    void display() {
        p.stroke(0);
        p.fill(175, 200);
        p.rectMode(CENTER);
        p.pushMatrix();
        p.translate(location.x, location.y);
        p.rotate(angle);
        p.rect(0, 0, mass * 16, mass * 16);
        p.popMatrix();
    }

private:
    Sketch& p;
};
