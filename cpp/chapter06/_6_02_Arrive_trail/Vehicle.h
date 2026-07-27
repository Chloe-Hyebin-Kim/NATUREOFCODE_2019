#pragma once

// Seek_Arrive
// Daniel Shiffman <http://www.shiffman.net>

// The "Vehicle" class

#include <vector>

#include "noc/PVector.h"
#include "noc/Sketch.h"

class Vehicle {
public:
    std::vector<PVector> history;

    PVector location;
    PVector velocity;
    PVector acceleration;
    float r;
    float maxforce;    // Maximum steering force
    float maxspeed;    // Maximum speed

    Vehicle(Sketch& p, float x, float y) : p(p) {
        acceleration = PVector(0, 0);
        velocity = PVector(0, 0);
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

        history.push_back(location.copy());
        if (history.size() > 100) {
            history.erase(history.begin());
        }
    }

    void applyForce(const PVector& force) {
        // We could add mass here if we want A = F / M
        acceleration.add(force);
    }

    // A method that calculates a steering force towards a target
    // STEER = DESIRED MINUS VELOCITY
    void arrive(const PVector& target) {
        PVector desired = PVector::sub(target, location);  // A vector pointing from the location to the target
        float d = desired.mag();
        // Normalize desired and scale with arbitrary damping within 100 pixels
        desired.normalize();
        if (d < 100) {
            float m = map(d, 0, 100, 0, maxspeed);
            desired.mult(m);
        } else {
            desired.mult(maxspeed);
        }

        // Steering = Desired minus Velocity
        PVector steer = PVector::sub(desired, velocity);
        steer.limit(maxforce);  // Limit to maximum steering force
        applyForce(steer);
    }

    void display() {
        p.beginShape();
        p.stroke(0);
        p.strokeWeight(1);
        p.noFill();
        for (const PVector& hv : history) {
            p.vertex(hv.x, hv.y);
        }
        p.endShape();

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
