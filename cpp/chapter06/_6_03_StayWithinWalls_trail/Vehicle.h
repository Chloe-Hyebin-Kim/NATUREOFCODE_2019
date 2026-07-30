#pragma once

// Wander
// Daniel Shiffman <http://www.shiffman.net>
// The Nature of Code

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

    float maxspeed;
    float maxforce;

    // `d` is a global variable in the original .pde (distance from the
    // walls at which the vehicle starts steering back); passed in here
    // since Vehicle only has access to the owning Sketch, not other
    // top-level sketch variables.
    Vehicle(Sketch& p, float x, float y, float d) : p(p), d(d) {
        acceleration = PVector(0, 0);
        velocity = PVector(3, -2);
        velocity.mult(5);
        location = PVector(x, y);
        r = 6;
        maxspeed = 3;
        maxforce = 0.15f;
    }

    void run() {
        update();
        display();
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

        history.push_back(location.copy());
        if (history.size() > 500) {
            history.erase(history.begin());
        }
    }

    void boundaries() {
        PVector desired;
        bool hasDesired = false;

        if (location.x < d) {
            desired = PVector(maxspeed, velocity.y);
            hasDesired = true;
        } else if (location.x > p.width - d) {
            desired = PVector(-maxspeed, velocity.y);
            hasDesired = true;
        }

        if (location.y < d) {
            desired = PVector(velocity.x, maxspeed);
            hasDesired = true;
        } else if (location.y > p.height - d) {
            desired = PVector(velocity.x, -maxspeed);
            hasDesired = true;
        }

        if (hasDesired) {
            desired.normalize();
            desired.mult(maxspeed);
            PVector steer = PVector::sub(desired, velocity);
            steer.limit(maxforce);
            applyForce(steer);
        }
    }

    void applyForce(const PVector& force) {
        // We could add mass here if we want A = F / M
        acceleration.add(force);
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
        float theta = velocity.heading2D() + radians(90);
        p.fill(127);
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

private:
    Sketch& p;
    float d;
};
