#pragma once

// Separation
// Daniel Shiffman <http://www.shiffman.net>
// The Nature of Code, 2011

// Vehicle class

#include <vector>

#include "noc/PVector.h"
#include "noc/Sketch.h"

class Vehicle {
public:
    // All the usual stuff
    PVector location;
    PVector velocity;
    PVector acceleration;
    float r;
    float maxforce;    // Maximum steering force
    float maxspeed;    // Maximum speed

    // Constructor initialize all values
    Vehicle(Sketch& p, float x, float y) : p(p) {
        location = PVector(x, y);
        r = 12;
        maxspeed = 3;
        maxforce = 0.2f;
        acceleration = PVector(0, 0);
        velocity = PVector(0, 0);
    }

    void applyForce(const PVector& force) {
        // We could add mass here if we want A = F / M
        acceleration.add(force);
    }

    void applyBehaviors(std::vector<Vehicle>& vehicles) {
        PVector separateForce = separate(vehicles);
        PVector seekForce = seek(PVector(p.mouseX, p.mouseY));
        separateForce.mult(2);
        seekForce.mult(1);
        applyForce(separateForce);
        applyForce(seekForce);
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

    // Separation
    // Method checks for nearby vehicles and steers away
    PVector separate(std::vector<Vehicle>& vehicles) {
        float desiredseparation = r * 2;
        PVector sum;
        int count = 0;
        // For every boid in the system, check if it's too close
        for (Vehicle& other : vehicles) {
            float d = PVector::dist(location, other.location);
            // If the distance is greater than 0 and less than an arbitrary amount (0 when you are yourself)
            if ((d > 0) && (d < desiredseparation)) {
                // Calculate vector pointing away from neighbor
                PVector diff = PVector::sub(location, other.location);
                diff.normalize();
                diff.div(d);        // Weight by distance
                sum.add(diff);
                count++;            // Keep track of how many
            }
        }
        // Average -- divide by how many
        if (count > 0) {
            sum.div(count);
            // Our desired vector is the average scaled to maximum speed
            sum.normalize();
            sum.mult(maxspeed);
            // Implement Reynolds: Steering = Desired - Velocity
            sum.sub(velocity);
            sum.limit(maxforce);
        }
        return sum;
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
        p.fill(175);
        p.stroke(0);
        p.pushMatrix();
        p.translate(location.x, location.y);
        p.ellipse(0, 0, r, r);
        p.popMatrix();
    }

private:
    Sketch& p;
};
