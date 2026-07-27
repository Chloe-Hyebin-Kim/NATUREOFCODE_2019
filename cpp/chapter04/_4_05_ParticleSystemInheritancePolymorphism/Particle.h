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

    Particle(Sketch& p, PVector l) : p(p) {
        acceleration = PVector(0, 0.05f);
        velocity = PVector(random(-1, 1), random(-2, 0));
        location = l.copy();
        lifespan = 255.0f;
    }

    virtual ~Particle() = default;

    void run() {
        update();
        display();
    }

    // Method to update location
    void update() {
        velocity.add(acceleration);
        location.add(velocity);
        lifespan -= 2.0f;
    }

    // Method to display
    virtual void display() {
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

protected:
    Sketch& p;
};
