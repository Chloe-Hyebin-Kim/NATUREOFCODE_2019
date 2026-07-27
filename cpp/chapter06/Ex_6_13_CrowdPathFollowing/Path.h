#pragma once

// Path Following
// Daniel Shiffman <http://www.shiffman.net>
// The Nature of Code

#include <vector>

#include "noc/PVector.h"
#include "noc/Sketch.h"

class Path {
public:
    // A Path is an arraylist of points (PVector objects)
    std::vector<PVector> points;
    // A path has a radius, i.e how far is it ok for the boid to wander off
    float radius;

    explicit Path(Sketch& p) : p(p) {
        // Arbitrary radius of 20
        radius = 20;
    }

    // Add a point to the path
    void addPoint(float x, float y) {
        PVector point(x, y);
        points.push_back(point);
    }

    // Draw the path
    void display() {
        // NOTE: the original calls strokeJoin(ROUND) here; the Sketch shim
        // doesn't implement line-join styling, so it's omitted (cosmetic
        // only -- doesn't affect behavior).

        // Draw thick line for radius
        p.stroke(175);
        p.strokeWeight(radius * 2);
        p.noFill();
        p.beginShape();
        for (const PVector& v : points) {
            p.vertex(v.x, v.y);
        }
        p.endShape(true);
        // Draw thin line for center of path
        p.stroke(0);
        p.strokeWeight(1);
        p.noFill();
        p.beginShape();
        for (const PVector& v : points) {
            p.vertex(v.x, v.y);
        }
        p.endShape(true);
    }

private:
    Sketch& p;
};
