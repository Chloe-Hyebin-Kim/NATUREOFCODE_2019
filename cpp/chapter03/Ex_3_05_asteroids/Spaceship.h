#pragma once

// Nature of Code 2011
// Daniel Shiffman
// Chapter 3: Asteroids

#include "noc/PVector.h"
#include "noc/Sketch.h"

class Spaceship {
public:
    // All of our regular motion stuff
    PVector location;
    PVector velocity;
    PVector acceleration;

    // Arbitrary damping to slow down ship
    float damping = 0.995f;
    float topspeed = 6;

    // Variable for heading!
    float heading = 0;

    // Size
    float r = 16;

    // Are we thrusting (to color boosters)
    bool thrusting = false;

    explicit Spaceship(Sketch& p) : p(p) {
        location = PVector(p.width / 2, p.height / 2);
        velocity = PVector();
        acceleration = PVector();
    }

    // Standard Euler integration
    void update() {
        velocity.add(acceleration);
        velocity.mult(damping);
        velocity.limit(topspeed);
        location.add(velocity);
        acceleration.mult(0);
    }

    // Newton's law: F = M * A
    void applyForce(const PVector& force) {
        PVector f = force.copy();
        //f.div(mass); // ignoring mass right now
        acceleration.add(f);
    }

    // Turn changes angle
    void turn(float a) {
        heading += a;
    }

    // Apply a thrust force
    void thrust() {
        // Offset the angle since we drew the ship vertically
        float angle = heading - PI / 2;
        // Polar to cartesian for force vector!
        PVector force(cos(angle), sin(angle));
        force.mult(0.1f);
        applyForce(force);
        // To draw booster
        thrusting = true;
    }

    void wrapEdges() {
        float buffer = r * 2;
        if (location.x > p.width + buffer) location.x = -buffer;
        else if (location.x < -buffer) location.x = p.width + buffer;
        if (location.y > p.height + buffer) location.y = -buffer;
        else if (location.y < -buffer) location.y = p.height + buffer;
    }

    // Draw the ship
    void display() {
        p.stroke(0);
        p.strokeWeight(2);
        p.pushMatrix();
        p.translate(location.x, location.y + r);
        p.rotate(heading);
        p.fill(175);
        if (thrusting) p.fill(255, 0, 0);
        // Booster rockets
        p.rect(-r / 2, r, r / 3, r / 2);
        p.rect(r / 2, r, r / 3, r / 2);
        p.fill(175);
        // A triangle
        p.beginShape();
        p.vertex(-r, r);
        p.vertex(0, -r);
        p.vertex(r, r);
        p.endShape(true);
        p.rectMode(CENTER);
        p.popMatrix();

        thrusting = false;
    }

private:
    Sketch& p;
};
