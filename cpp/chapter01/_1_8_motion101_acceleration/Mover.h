#pragma once

#include "noc/PVector.h"
#include "noc/Sketch.h"

// Ported classes hold a reference to the owning Sketch (`p`, mirroring
// Processing's implicit PApplet context) so they can read width/height and
// issue draw calls exactly like the original .pde code did.
class Mover {
public:
    PVector location;
    PVector velocity;
    PVector acceleration;
    float topspeed;

    explicit Mover(Sketch& p) : p(p) {
        location = PVector(p.width / 2, p.height / 2);
        velocity = PVector(0, 0);
        acceleration = PVector(-0.001f, 0.01f);
        topspeed = 10;
    }

    void update() {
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
