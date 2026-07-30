#pragma once

#include "noc/PVector.h"
#include "noc/Sketch.h"

// Simple Particle System
// Daniel Shiffman <http://www.shiffman.net>

// A simple Particle class
class Particle {
public:
    PVector location;
    PVector velocity;
    PVector acceleration;
    float lifespan;

    float mass = 1; // Let's do something better here!

    Particle(Sketch& p, PVector l) : p(p) {
        acceleration = PVector(0, 0);
        velocity = PVector(random(-1, 1), random(-2, 0));
        location = l.copy();
        lifespan = 255.0f;
    }

    void run() {
        update();
        display();
    }

    void applyForce(PVector force) {
        PVector f = force.copy();
        f.div(mass);
        acceleration.add(f);
    }

    // Method to update location
    void update() {
        velocity.add(acceleration);
        location.add(velocity);
        acceleration.mult(0);
        lifespan -= 2.0f;
    }

    // Method to display
    void display() {
        p.stroke(0, lifespan);
        p.strokeWeight(2);
        p.fill(127, lifespan);
        p.ellipse(location.x, location.y, 12, 12);
    }

    // Is the particle still useful?
    bool isDead() {
        if (lifespan < 0.0f) {
            return true;
        } else {
            return false;
        }
    }

private:
    Sketch& p;
};
