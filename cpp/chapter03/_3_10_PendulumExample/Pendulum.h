#pragma once

// Pendulum
// Daniel Shiffman <http://www.shiffman.net>

// A Simple Pendulum Class
// Includes functionality for user can click and drag the pendulum

#include "noc/PVector.h"
#include "noc/Sketch.h"
#include <cmath>

class Pendulum {
public:
    PVector location;    // Location of pendulum ball
    PVector origin;       // Location of arm origin
    float r;              // Length of arm
    float angle;          // Pendulum arm angle
    float aVelocity;      // Angle velocity
    float aAcceleration;  // Angle acceleration

    float ballr;          // Ball radius
    float damping;        // Arbitary damping amount

    bool dragging = false;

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
        ballr = 48.0f;     // Arbitrary ball radius
    }

    void go() {
        update();
        drag();    //for user interaction
        display();
    }

    // Function to update location
    void update() {
        // As long as we aren't dragging the pendulum, let it swing!
        if (!dragging) {
            float gravity = 0.4f;                              // Arbitrary constant
            aAcceleration = (-1 * gravity / r) * sin(angle);   // Calculate acceleration (see: http://www.myphysicslab.com/pendulum1.html)
            aVelocity += aAcceleration;                  // Increment velocity
            aVelocity *= damping;                        // Arbitrary damping
            angle += aVelocity;                          // Increment angle
        }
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
        if (dragging) p.fill(0);
        // Draw the ball
        p.ellipse(location.x, location.y, ballr, ballr);
    }

    // The methods below are for mouse interaction

    // This checks to see if we clicked on the pendulum ball
    void clicked(float mx, float my) {
        float d = dist(mx, my, location.x, location.y);
        if (d < ballr) {
            dragging = true;
        }
    }

    // This tells us we are not longer clicking on the ball
    void stopDragging() {
        aVelocity = 0; // No velocity once you let go
        dragging = false;
    }

    void drag() {
        // If we are draging the ball, we calculate the angle between the
        // pendulum origin and mouse location
        // we assign that angle to the pendulum
        if (dragging) {
            PVector diff = PVector::sub(origin, PVector(p.mouseX, p.mouseY)); // Difference between 2 points
            angle = std::atan2(-1 * diff.y, diff.x) - radians(90);            // Angle relative to vertical axis
        }
    }

private:
    Sketch& p;
};
