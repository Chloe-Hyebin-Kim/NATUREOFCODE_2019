// Acceleration with Vectors
// by Daniel Shiffman.
//
// Demonstration of the basics of motion with vector.
// A "Mover" object stores location, velocity, and acceleration as vectors
// The motion is controlled by affecting the acceleration (in this case towards the mouse)

#pragma once

#include "noc/PVector.h"
#include "noc/Sketch.h"

class Mover {
public:
    // The Mover tracks location, velocity, and acceleration
    PVector location;
    PVector velocity;
    PVector acceleration;
    // The Mover's maximum speed
    float topspeed;

    explicit Mover(Sketch& p) : p(p) {
        // Start in the center
        location = PVector(random(p.width), random(p.height));
        velocity = PVector(0, 0);
        topspeed = 5;
    }

    void update() {

        // Compute a vector that points from location to mouse
        PVector mouse(p.mouseX, p.mouseY);
        PVector acceleration = PVector::sub(mouse, location);
        // Set magnitude of acceleration
        //acceleration.setMag(0.2);
        acceleration.normalize();
        acceleration.mult(0.2f);

        // Velocity changes according to acceleration
        velocity.add(acceleration);
        // Limit the velocity by topspeed
        velocity.limit(topspeed);
        // Location changes by velocity
        location.add(velocity);
    }

    void display() {
        p.stroke(0);
        p.strokeWeight(2);
        p.fill(127, 200);
        p.ellipse(location.x, location.y, 48, 48);
    }

private:
    Sketch& p;
};
