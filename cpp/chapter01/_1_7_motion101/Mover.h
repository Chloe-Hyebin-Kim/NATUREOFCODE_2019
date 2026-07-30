#pragma once

#include "noc/PVector.h"
#include "noc/Sketch.h"

class Mover {
public:
    PVector location;
    PVector velocity;

    explicit Mover(Sketch& p) : p(p) {
        location = PVector(random(p.width), random(p.height));
        velocity = PVector(random(-2, 2), random(-2, 2));
    }

    void update() {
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
