#pragma once

// Seek_Arrive
// Daniel Shiffman <http://www.shiffman.net>

// The "Vehicle" class

#include "noc/PVector.h"
#include "noc/Sketch.h"

class Vehicle {
public:
    PVector location;
    PVector velocity;
    PVector acceleration;
    float r;
    float maxforce;    // Maximum steering force
    float maxspeed;    // Maximum speed

    Vehicle(Sketch& p, float x, float y) : p(p) {
        acceleration = PVector(0, 0);
        velocity = PVector(0, -2);
        location = PVector(x, y);
        r = 6;
        maxspeed = 4;
        maxforce = 0.1f;
    }

    // Method to update location
    void update() {
        // Update velocity
        velocity.add(acceleration);
        // Limit speed
        velocity.limit(maxspeed);
        location.add(velocity);
        // Reset accelerationelertion to 0 each cycle
        acceleration.mult(0);
    }

    void applyForce(const PVector& force) {
        // We could add mass here if we want A = F / M
        acceleration.add(force);
    }

    // A method that calculates a steering force towards a target
    // STEER = DESIRED MINUS VELOCITY
    void seek(const PVector& target) {
        PVector desired = PVector::sub(target, location);  // A vector pointing from the location to the target

        // Normalize desired and scale to maximum speed
        desired.normalize();
        desired.mult(maxspeed);
        // Steering = Desired minus velocity
        PVector steer = PVector::sub(desired, velocity);
        steer.limit(maxforce);  // Limit to maximum steering force

        applyForce(steer);
    }

    void display() {
        // Draw a triangle rotated in the direction of velocity
        float theta = velocity.heading2D() + PI / 2;
        p.fill(127);
        p.stroke(0);
        p.strokeWeight(1);
        p.pushMatrix();
        p.translate(location.x, location.y);
        p.rotate(theta);
        p.beginShape();
        p.vertex(0, -r * 2);
        p.vertex(-r, r * 2);
        p.vertex(r, r * 2);
        p.endShape(true);
        p.popMatrix();
    }

private:
    Sketch& p;
};
