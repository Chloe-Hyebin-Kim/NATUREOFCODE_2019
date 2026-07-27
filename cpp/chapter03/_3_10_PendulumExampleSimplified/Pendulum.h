#pragma once

// Pendulum
// Daniel Shiffman <http://www.shiffman.net>

// A Simple Pendulum Class
// Includes functionality for user can click and drag the pendulum

#include "noc/PVector.h"
#include "noc/Sketch.h"

class Pendulum {
public:
    PVector location;    // Location of pendulum ball
    PVector origin;       // Location of arm origin
    float r;              // Length of arm
    float angle;          // Pendulum arm angle
    float aVelocity;      // Angle velocity
    float aAcceleration;  // Angle acceleration
    float damping;        // Arbitary damping amount

    // This constructor could be improved to allow a greater variety of pendulums
    Pendulum(Sketch& p, const PVector& origin_, float r_) : p(p) {
        // Fill all variables
        origin = origin_.copy();
        location = PVector();
        r = r_;
        angle = PI / 4;

        aVelocity = 0.0f;
        aAcceleration = 0.0f;
        damping = 0.995f;  // Arbitrary damping
    }

    void go() {
        update();
        display();
    }

    // Function to update location
    void update() {
        float gravity = 0.4f;                              // Arbitrary constant
        aAcceleration = (-1 * gravity / r) * sin(angle);   // Calculate acceleration (see: http://www.myphysicslab.com/pendulum1.html)
        aVelocity += aAcceleration;                  // Increment velocity
        aVelocity *= damping;                        // Arbitrary damping
        angle += aVelocity;                          // Increment angle
    }

    void display() {
        location.set(r * sin(angle), r * cos(angle), 0);   // Polar to cartesian conversion
        location.add(origin);                                // Make sure the location is relative to the pendulum's origin

        p.stroke(0);
        p.strokeWeight(2);
        // Draw the arm
        p.line(origin.x, origin.y, location.x, location.y);
        p.ellipseMode(CENTER);
        p.fill(175);
        // Draw the ball
        p.ellipse(location.x, location.y, 48, 48);
    }

private:
    Sketch& p;
};
