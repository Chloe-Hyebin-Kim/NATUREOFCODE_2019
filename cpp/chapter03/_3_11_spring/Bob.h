#pragma once

// Nature of Code 2011
// Daniel Shiffman
// Chapter 3: Oscillation

// Bob class, just like our regular Mover (location, velocity, acceleration, mass)

// NOTE: in the original Processing sketch this class lives in a file named
// "Mover.pde" but defines a class called "Bob" (a leftover naming quirk in
// the source). Named Bob.h here to match the class it actually contains.

#include "noc/PVector.h"
#include "noc/Sketch.h"

class Bob {
public:
    PVector location;
    PVector velocity;
    PVector acceleration;
    float mass = 24;

    // Arbitrary damping to simulate friction / drag
    float damping = 0.98f;

    // For mouse interaction
    PVector dragOffset;
    bool dragging = false;

    // Constructor
    Bob(Sketch& p, float x, float y) : p(p) {
        location = PVector(x, y);
        velocity = PVector();
        acceleration = PVector();
        dragOffset = PVector();
    }

    // Standard Euler integration
    void update() {
        velocity.add(acceleration);
        velocity.mult(damping);
        location.add(velocity);
        acceleration.mult(0);
    }

    // Newton's law: F = M * A
    void applyForce(const PVector& force) {
        PVector f = force.copy();
        f.div(mass);
        acceleration.add(f);
    }

    // Draw the bob
    void display() {
        p.stroke(0);
        p.strokeWeight(2);
        p.fill(175);
        if (dragging) {
            p.fill(50);
        }
        p.ellipse(location.x, location.y, mass * 2, mass * 2);
    }

    // The methods below are for mouse interaction

    // This checks to see if we clicked on the mover
    void clicked(float mx, float my) {
        float d = dist(mx, my, location.x, location.y);
        if (d < mass) {
            dragging = true;
            dragOffset.x = location.x - mx;
            dragOffset.y = location.y - my;
        }
    }

    void stopDragging() {
        dragging = false;
    }

    void drag(float mx, float my) {
        if (dragging) {
            location.x = mx + dragOffset.x;
            location.y = my + dragOffset.y;
        }
    }

private:
    Sketch& p;
};
