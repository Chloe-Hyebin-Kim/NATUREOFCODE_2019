#pragma once

#include "noc/PVector.h"
#include "noc/Sketch.h"

class Mover {
public:
    PVector location;
    PVector velocity;
    PVector acceleration;
    float topspeed;

    explicit Mover(Sketch& p) : p(p) {
        location = PVector(p.width / 2, p.height / 2);
        velocity = PVector(0, 0);
        topspeed = 6;
    }

    void update() {

        acceleration = PVector(random(-1, 1), random(-1, 1));
        acceleration.normalize();
        acceleration.mult(random(2));

        velocity.add(acceleration);
        velocity.limit(topspeed);
        location.add(velocity);
    }

    void display() {
        p.stroke(0);
        p.strokeWeight(2);
        p.fill(127);
        p.ellipse(location.x, location.y, 48, 48);
    }

    void checkEdges() {

        if (location.x > p.width) {
            location.x = 0;
        } else if (location.x < 0) {
            location.x = p.width;
        }

        if (location.y > p.height) {
            location.y = 0;
        } else if (location.y < 0) {
            location.y = p.height;
        }
    }

private:
    Sketch& p;
};
