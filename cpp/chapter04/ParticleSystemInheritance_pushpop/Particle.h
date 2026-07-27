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
        push();
        display();
        pop();
    }

    // Method to update location
    void update() {
        velocity.add(acceleration);
        location.add(velocity);
        lifespan -= 2.0f;
    }

    void push() {
        p.pushMatrix();
    }

    void pop() {
        p.popMatrix();
    }

    // Method to display
    virtual void display() {
        p.stroke(0, lifespan);
        p.fill(0, lifespan);
        p.translate(location.x, location.y);
        p.ellipse(0, 0, 8, 8);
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
