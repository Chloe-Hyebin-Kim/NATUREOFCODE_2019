#pragma once

// Wander
// Daniel Shiffman <http://www.shiffman.net>
// The Nature of Code

// The "Vehicle" class (for wandering)

#include "noc/PVector.h"
#include "noc/Sketch.h"

class Vehicle {
public:
    PVector location;
    PVector velocity;
    PVector acceleration;
    float r;
    float wandertheta;
    float maxforce;    // Maximum steering force
    float maxspeed;    // Maximum speed

    Vehicle(Sketch& p, float x, float y) : p(p) {
        acceleration = PVector(0, 0);
        velocity = PVector(0, 0);
        location = PVector(x, y);
        r = 6;
        wandertheta = 0;
        maxspeed = 2;
        maxforce = 0.05f;
    }

    void run() {
        update();
        borders();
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
    }

    // `debug` lives on the sketch (toggled by mousePressed()) and is passed
    // in here since Vehicle only has access to the owning Sketch, not other
    // top-level sketch variables.
    void wander(bool debug) {
        float wanderR = 25;         // Radius for our "wander circle"
        float wanderD = 80;         // Distance for our "wander circle"
        float change = 0.3f;
        wandertheta += random(-change, change);     // Randomly change wander theta

        // Now we have to calculate the new location to steer towards on the wander circle
        PVector circleloc = velocity.copy();    // Start with velocity
        circleloc.normalize();            // Normalize to get heading
        circleloc.mult(wanderD);          // Multiply by distance
        circleloc.add(location);               // Make it relative to boid's location

        float h = velocity.heading2D();        // We need to know the heading to offset wandertheta

        PVector circleOffSet(wanderR * cos(wandertheta + h), wanderR * sin(wandertheta + h));
        PVector target = PVector::add(circleloc, circleOffSet);
        seek(target);

        // Render wandering circle, etc.
        if (debug) drawWanderStuff(location, circleloc, target, wanderR);
    }

    void applyForce(const PVector& force) {
        // We could add mass here if we want A = F / M
        acceleration.add(force);
    }

    // A method that calculates and applies a steering force towards a target
    // STEER = DESIRED MINUS VELOCITY
    void seek(const PVector& target) {
        PVector desired = PVector::sub(target, location);  // A vector pointing from the location to the target

        // Normalize desired and scale to maximum speed
        desired.normalize();
        desired.mult(maxspeed);
        // Steering = Desired minus Velocity
        PVector steer = PVector::sub(desired, velocity);
        steer.limit(maxforce);  // Limit to maximum steering force

        applyForce(steer);
    }

    void display() {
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

    // Wraparound
    void borders() {
        if (location.x < -r) location.x = p.width + r;
        if (location.y < -r) location.y = p.height + r;
        if (location.x > p.width + r) location.x = -r;
        if (location.y > p.height + r) location.y = -r;
    }

private:
    Sketch& p;

    // A method just to draw the circle associated with wandering
    void drawWanderStuff(const PVector& location_, const PVector& circle, const PVector& target, float rad) {
        p.stroke(0);
        p.noFill();
        p.ellipseMode(CENTER);
        p.ellipse(circle.x, circle.y, rad * 2, rad * 2);
        p.ellipse(target.x, target.y, 4, 4);
        p.line(location_.x, location_.y, circle.x, circle.y);
        p.line(circle.x, circle.y, target.x, target.y);
    }
};
