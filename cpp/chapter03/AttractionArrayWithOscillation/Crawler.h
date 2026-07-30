#pragma once

// Attraction
// Daniel Shiffman <http://www.shiffman.net>
// Nature of Code, Spring 2012

// A class to describe a thing in our world, has vectors for location, velocity, and acceleration
// Also includes scalar values for mass, maximum velocity, and elasticity

#include "noc/PVector.h"
#include "noc/Sketch.h"
#include "Oscillator.h"

class Crawler {
public:
    PVector loc;
    PVector vel;
    PVector acc;
    float mass;

    Oscillator osc;

    // Note: mass and osc are initialized directly in the member-init list
    // (rather than assigned in the constructor body, as in the original
    // Processing code) because Oscillator holds a Sketch& reference member,
    // which makes it non-copy-assignable.
    explicit Crawler(Sketch& p)
        : loc(random(p.width), random(p.height)),
          vel(random(-1, 1), random(-1, 1)),
          acc(),
          mass(random(8, 16)),
          osc(p, mass * 2),
          p(p) {}

    void applyForce(const PVector& force) {
        PVector f = force.copy();
        f.div(mass);
        acc.add(f);
    }

    // Method to update location
    void update() {
        vel.add(acc);
        loc.add(vel);
        // Multiplying by 0 sets the all the components to 0
        acc.mult(0);

        osc.update(vel.mag() / 10);
    }

    // Method to display
    void display() {
        float angle = vel.heading2D();
        p.pushMatrix();
        p.translate(loc.x, loc.y);
        p.rotate(angle);
        p.ellipseMode(CENTER);
        p.stroke(0);
        p.fill(175, 100);
        p.ellipse(0, 0, mass * 2, mass * 2);

        osc.display(loc);
        p.popMatrix();
    }

private:
    Sketch& p;
};
