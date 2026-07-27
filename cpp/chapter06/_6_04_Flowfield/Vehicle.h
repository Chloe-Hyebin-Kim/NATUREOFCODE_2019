#pragma once

// Flow Field Following
// Daniel Shiffman <http://www.shiffman.net>
// The Nature of Code, Spring 2011

#include "noc/PVector.h"
#include "noc/Sketch.h"
#include "FlowField.h"

class Vehicle {
public:
    // The usual stuff
    PVector location;
    PVector velocity;
    PVector acceleration;
    float r;
    float maxforce;    // Maximum steering force
    float maxspeed;    // Maximum speed

    Vehicle(Sketch& p, const PVector& l, float ms, float mf) : p(p) {
        location = l.copy();
        r = 3.0f;
        maxspeed = ms;
        maxforce = mf;
        acceleration = PVector(0, 0);
        velocity = PVector(0, 0);
    }

    void run() {
        update();
        borders();
        display();
    }

    // Implementing Reynolds' flow field following algorithm
    // http://www.red3d.com/cwr/steer/FlowFollow.html
    void follow(FlowField& flow) {
        // What is the vector at that spot in the flow field?
        PVector desired = flow.lookup(location);
        // Scale it up by maxspeed
        desired.mult(maxspeed);
        // Steering is desired minus velocity
        PVector steer = PVector::sub(desired, velocity);
        steer.limit(maxforce);  // Limit to maximum steering force
        applyForce(steer);
    }

    void applyForce(const PVector& force) {
        // We could add mass here if we want A = F / M
        acceleration.add(force);
    }

    // Method to update location
    void update() {
        // Update velocity
        velocity.add(acceleration);
        // Limit speed
        velocity.limit(maxspeed);
        location.add(velocity);
        // Reset accelertion to 0 each cycle
        acceleration.mult(0);
    }

    void display() {
        // Draw a triangle rotated in the direction of velocity
        float theta = velocity.heading2D() + radians(90);
        p.fill(175);
        p.stroke(0);
        p.pushMatrix();
        p.translate(location.x, location.y);
        p.rotate(theta);
        p.beginShape();
        p.vertex(0, -r * 2);
        p.vertex(-r, r * 2);
        p.vertex(r, r * 2);
        p.endShape();
        p.popMatrix();
    }

    // Wraparound
    void borders() {
        if (location.x < -r) location.x = p.width + r;
        if (location.y < -r) location.y = p.height + r;
        if (location.x > p.width + r) location.x = -r;
        if (location.y > p.height + r) location.y = -r;
    }

private:
    Sketch& p;
};
