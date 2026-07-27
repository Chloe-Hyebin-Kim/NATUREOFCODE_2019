#pragma once

#include "noc/PVector.h"
#include "noc/Sketch.h"

// Recursive Tree (w/ ArrayList)
// Daniel Shiffman <http://www.shiffman.net>
// Nature of Code, Chapter 8

// A class for one branch in the system
class Branch {
public:
    // Each has a location, velocity, and timer
    // We could implement this same idea with different data
    PVector loc;
    PVector vel;
    float timer;
    float timerstart;

    Branch(Sketch& p_, PVector l, PVector v, float n) : p(&p_) {
        loc = l.copy();
        vel = v.copy();
        timerstart = n;
        timer = timerstart;
    }

    // Move location
    void update() {
        loc.add(vel);
    }

    // Draw a dot at location
    void render() {
        p->fill(0);
        p->noStroke();
        p->ellipseMode(CENTER);
        p->ellipse(loc.x, loc.y, 2, 2);
    }

    // Did the timer run out?
    bool timeToBranch() {
        timer--;
        if (timer < 0) {
            return true;
        } else {
            return false;
        }
    }

    // Create a new branch at the current location, but change direction by a given angle
    Branch branch(float angle) {
        // What is my current heading
        float theta = vel.heading2D();
        // What is my current speed
        float mag = vel.mag();
        // Turn me
        theta += radians(angle);
        // Look, polar coordinates to cartesian!!
        PVector newvel(mag * std::cos(theta), mag * std::sin(theta));
        // Return a new Branch
        return Branch(*p, loc, newvel, timerstart * 0.66f);
    }

private:
    // A pointer (rather than a reference like other ported classes) so that
    // Branch stays copy/move-assignable, which std::vector<Branch>'s
    // erase()/reallocation need.
    Sketch* p;
};
