#pragma once

#include <vector>

#include "noc/Compat.h"
#include "noc/PVector.h"
#include "noc/Sketch.h"
#include "Perceptron.h"

// Seek
// Daniel Shiffman <http://www.shiffman.net>

// The "Vehicle" class

// Note: the original .pde has a global `desired` PVector (the Vehicle's
// goal location) that Vehicle::steer() reads directly. Since C++ classes
// don't share Processing's implicit sketch-global scope, `desired` is
// passed explicitly into steer() from the sketch's draw() instead.
class Vehicle {
public:
    // Vehicle now has a brain!
    Perceptron brain;

    PVector location;
    PVector velocity;
    PVector acceleration;
    float r;
    float maxforce;  // Maximum steering force
    float maxspeed;  // Maximum speed

    Vehicle(Sketch& p, int n, float x, float y)
        : brain(n, 0.001f), p(p) {
        acceleration = PVector(0, 0);
        velocity = PVector(0, 0);
        location = PVector(x, y);
        r = 3.0;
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

        location.x = constrain(location.x, 0.0f, (float)p.width);
        location.y = constrain(location.y, 0.0f, (float)p.height);
    }

    void applyForce(const PVector& force) {
        // We could add mass here if we want A = F / M
        acceleration.add(force);
    }

    // Here is where the brain processes everything
    void steer(std::vector<PVector>& targets, const PVector& desired) {
        // Make an array of forces
        std::vector<PVector> forces(targets.size());

        // Steer towards all targets
        for (size_t i = 0; i < forces.size(); i++) {
            forces[i] = seek(targets[i]);
        }

        // That array of forces is the input to the brain
        PVector result = brain.feedforward(forces);

        // Use the result to steer the vehicle
        applyForce(result);

        // Train the brain according to the error
        PVector error = PVector::sub(desired, location);
        brain.train(forces, error);
    }

    // A method that calculates a steering force towards a target
    // STEER = DESIRED MINUS VELOCITY
    PVector seek(const PVector& target) {
        PVector desired = PVector::sub(target, location);  // A vector pointing from the location to the target

        // Normalize desired and scale to maximum speed
        desired.normalize();
        desired.mult(maxspeed);
        // Steering = Desired minus velocity
        PVector steer = PVector::sub(desired, velocity);
        steer.limit(maxforce);  // Limit to maximum steering force

        return steer;
    }

    void display() {
        // Draw a triangle rotated in the direction of velocity
        float theta = velocity.heading2D() + PI / 2;
        p.fill(175);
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
