#pragma once

// Path Following
// Daniel Shiffman <http://www.shiffman.net>
// The Nature of Code

// Vehicle class

#include "noc/PVector.h"
#include "noc/Sketch.h"
#include "Path.h"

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
    Vehicle(Sketch& p, const PVector& l, float ms, float mf) : p(p) {
        location = l.copy();
        r = 4.0f;
        maxspeed = ms;
        maxforce = mf;
        acceleration = PVector(0, 0);
        velocity = PVector(maxspeed, 0);
    }

    // Main "run" function
    void run() {
        update();
        borders();
        render();
    }

    // This function implements Craig Reynolds' path following algorithm
    // http://www.red3d.com/cwr/steer/PathFollow.html
    // `debug` lives on the sketch (toggled by keyPressed()) and is passed in
    // here since Vehicle only has access to the owning Sketch, not other
    // top-level sketch variables.
    void follow(Path& path, bool debug) {
        // Predict location 25 (arbitrary choice) frames ahead
        PVector predict = velocity.copy();
        predict.normalize();
        predict.mult(25);
        PVector predictLoc = PVector::add(location, predict);

        // Now we must find the normal to the path from the predicted location
        // We look at the normal for each line segment and pick out the closest one

        PVector normal(0, 0);
        PVector target(0, 0);
        bool haveTarget = false;
        float worldRecord = 1000000;  // Start with a very high record distance that can easily be beaten

        // Loop through all points of the path
        for (size_t i = 0; i + 1 < path.points.size(); ++i) {
            // Look at a line segment
            PVector a = path.points[i];
            PVector b = path.points[i + 1];

            // Get the normal point to that line
            PVector normalPoint = getNormalPoint(predictLoc, a, b);
            // This only works because we know our path goes from left to right
            // We could have a more sophisticated test to tell if the point is in the line segment or not
            if (normalPoint.x < a.x || normalPoint.x > b.x) {
                // This is something of a hacky solution, but if it's not within the line segment
                // consider the normal to just be the end of the line segment (point b)
                normalPoint = b.copy();
            }

            // How far away are we from the path?
            float distance = PVector::dist(predictLoc, normalPoint);
            // Did we beat the record and find the closest line segment?
            if (distance < worldRecord) {
                worldRecord = distance;
                // If so the target we want to steer towards is the normal
                normal = normalPoint;

                // Look at the direction of the line segment so we can seek a little bit ahead of the normal
                PVector dir = PVector::sub(b, a);
                dir.normalize();
                // This is an oversimplification
                // Should be based on distance to path & velocity
                dir.mult(10);
                target = normalPoint.copy();
                target.add(dir);
                haveTarget = true;
            }
        }

        // Only if the distance is greater than the path's radius do we bother to steer
        if (haveTarget && worldRecord > path.radius) {
            seek(target);
        }

        // Draw the debugging stuff
        if (debug) {
            // Draw predicted future location
            p.stroke(0);
            p.fill(0);
            p.line(location.x, location.y, predictLoc.x, predictLoc.y);
            p.ellipse(predictLoc.x, predictLoc.y, 4, 4);

            // Draw normal location
            p.stroke(0);
            p.fill(0);
            p.ellipse(normal.x, normal.y, 4, 4);
            // Draw actual target (red if steering towards it)
            p.line(predictLoc.x, predictLoc.y, normal.x, normal.y);
            if (worldRecord > path.radius) p.fill(255, 0, 0);
            p.noStroke();
            p.ellipse(target.x, target.y, 8, 8);
        }
    }

    // A function to get the normal point from a point (p) to a line segment (a-b)
    // This function could be optimized to make fewer new Vector objects
    PVector getNormalPoint(const PVector& pt, const PVector& a, const PVector& b) {
        // Vector from a to p
        PVector ap = PVector::sub(pt, a);
        // Vector from a to b
        PVector ab = PVector::sub(b, a);
        ab.normalize(); // Normalize the line
        // Project vector "diff" onto line by using the dot product
        ab.mult(ap.dot(ab));
        PVector normalPoint = PVector::add(a, ab);
        return normalPoint;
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

    void applyForce(const PVector& force) {
        // We could add mass here if we want A = F / M
        acceleration.add(force);
    }

    // A method that calculates and applies a steering force towards a target
    // STEER = DESIRED MINUS VELOCITY
    void seek(const PVector& target) {
        PVector desired = PVector::sub(target, location);  // A vector pointing from the location to the target

        // If the magnitude of desired equals 0, skip out of here
        // (We could optimize this to check if x and y are 0 to avoid mag() square root
        if (desired.mag() == 0) return;

        // Normalize desired and scale to maximum speed
        desired.normalize();
        desired.mult(maxspeed);
        // Steering = Desired minus Velocity
        PVector steer = PVector::sub(desired, velocity);
        steer.limit(maxforce);  // Limit to maximum steering force

        applyForce(steer);
    }

    void render() {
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
        //if (location.y < -r) location.y = p.height+r;
        if (location.x > p.width + r) location.x = -r;
        //if (location.y > p.height+r) location.y = -r;
    }

private:
    Sketch& p;
};
