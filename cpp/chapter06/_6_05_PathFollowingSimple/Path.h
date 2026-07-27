#pragma once

// Path Following
// Daniel Shiffman <http://www.shiffman.net>
// The Nature of Code, Spring 2009

#include "noc/PVector.h"
#include "noc/Sketch.h"

class Path {
public:
    // A Path is line between two points (PVector objects)
    PVector start;
    PVector end;
    // A path has a radius, i.e how far is it ok for the boid to wander off
    float radius;

    explicit Path(Sketch& p) : p(p) {
        // Arbitrary radius of 20
        radius = 20;
        start = PVector(0, p.height / 3.0f);
        end = PVector(p.width, 2 * p.height / 3.0f);
    }

    // Draw the path
    void display() {
        p.strokeWeight(radius * 2);
        p.stroke(0, 100);
        p.line(start.x, start.y, end.x, end.y);

        p.strokeWeight(1);
        p.stroke(0);
        p.line(start.x, start.y, end.x, end.y);
    }

private:
    Sketch& p;
};
