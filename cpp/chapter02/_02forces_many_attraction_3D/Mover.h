#pragma once

#include "noc/PVector.h"
#include "noc/Sketch.h"

// NOTE: this example is originally rendered in P3D/OPENGL using sphere().
// The shim has no 3D renderer (no sphere()/lights()/rotateY()), so display()
// below projects to 2D: the z coordinate is tracked in `location` (physics
// stays fully 3D/faithful) but dropped when drawing -- a sphere becomes a
// flat circle drawn at (location.x, location.y). See main.cpp for more.
class Mover {
public:
    PVector location;
    PVector velocity;
    PVector acceleration;
    float mass;

    Mover(Sketch& p, float m, float x, float y, float z) : p(p) {
        mass = m;
        location = PVector(x, y, z);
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
        p.noStroke();
        p.fill(255);
        p.pushMatrix();
        p.translate(location.x, location.y); // z dropped -- see note above
        p.ellipse(0, 0, mass * 16, mass * 16); // stand-in for sphere(mass*8)
        p.popMatrix();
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
