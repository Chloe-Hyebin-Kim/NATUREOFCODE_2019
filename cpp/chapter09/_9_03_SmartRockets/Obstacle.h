#pragma once

// Pathfinding w/ Genetic Algorithms
// Daniel Shiffman <http://www.shiffman.net>

// A class for an obstacle, just a simple rectangle that is drawn
// and can check if a Rocket touches it

// Also using this class for target location

#include "noc/PVector.h"
#include "noc/Sketch.h"

// Obstacle is stored by value (std::vector<Obstacle>, and the sketch's
// `target` is reassigned wholesale on mousePressed), so it does NOT hold a
// Sketch& member -- that would make it non-assignable. Instead display()
// takes the Sketch& as a parameter, the same way Vehicle::seek() in
// chapter06 takes its target as a parameter rather than storing it.
class Obstacle {
public:
    PVector location;
    float w, h;

    Obstacle(float x, float y, float w_, float h_) {
        location = PVector(x, y);
        w = w_;
        h = h_;
    }

    void display(Sketch& p) {
        p.stroke(0);
        p.fill(175);
        p.strokeWeight(2);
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
