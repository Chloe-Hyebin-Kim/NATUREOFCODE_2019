#pragma once

// Random Walker (No Vectors)
// Daniel Shiffman <http://www.shiffman.net>
// The Nature of Code

// A random walker class!

#include "noc/PVector.h"
#include "noc/Sketch.h"

class Walker {
public:
    PVector location;

    PVector noff;

    explicit Walker(Sketch& p) : p(p) {
        location = PVector(p.width / 2, p.height / 2);
        noff = PVector(random(1000), random(1000));
    }

    void display() {
        p.strokeWeight(2);
        p.fill(127);
        p.stroke(0);
        p.ellipse(location.x, location.y, 48, 48);
    }

    // Randomly move up, down, left, right, or stay in one place
    void walk() {

        location.x = map(p.noise(noff.x), 0, 1, 0, p.width);
        location.y = map(p.noise(noff.y), 0, 1, 0, p.height);

        noff.add(0.01f, 0.01f, 0);
    }

private:
    Sketch& p;
};
