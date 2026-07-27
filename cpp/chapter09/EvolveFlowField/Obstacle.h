#pragma once

// Pathfinding w/ Genetic Algorithms
// Daniel Shiffman <http://www.shiffman.net>

// A class for an obstacle, just a simple rectangle that is drawn
// and can check if a creature touches it

// Also using this class for starting point and target location

// Original used java.awt.Rectangle (`r.x`, `r.y`, `r.width`, `r.height`);
// ported here as a plain location/w/h struct, matching the equivalent
// Obstacle class in the _9_03_SmartRockets example.

#include "noc/PVector.h"
#include "noc/Sketch.h"

// Obstacle is stored by value (std::vector<Obstacle>, and the sketch's
// `target`/`start` are reassigned wholesale on mousePressed / setup), so it
// does NOT hold a Sketch& member -- that would make it non-assignable.
// Instead display() takes the Sketch& as a parameter.
class Obstacle {
public:
    PVector location;
    float w = 0, h = 0;

    Obstacle() = default;
    Obstacle(float x, float y, float w_, float h_) {
        location = PVector(x, y);
        w = w_;
        h = h_;
    }

    void display(Sketch& p) {
        p.stroke(0);
        p.fill(175);
        p.rectMode(CORNER);
        p.rect(location.x, location.y, w, h);
    }

    bool contains(const PVector& spot) const {
        if (spot.x > location.x && spot.x < location.x + w && spot.y > location.y && spot.y < location.y + h) {
            return true;
        } else {
            return false;
        }
    }
};
