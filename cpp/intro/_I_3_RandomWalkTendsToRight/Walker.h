#pragma once

// Daniel Shiffman
// The Nature of Code
// http://www.shiffman.net/

// A random walker object!

#include "noc/Sketch.h"

class Walker {
public:
    int x, y;

    explicit Walker(Sketch& p) : p(p) {
        x = p.width / 2;
        y = p.height / 2;
    }

    void render() {
        p.stroke(0);
        p.strokeWeight(2);
        p.point(x, y);
    }

    // Randomly move up, down, left, right, or stay in one place
    void step() {

        float r = random(1);
        // A 40% of moving to the right!
        if (r < 0.4f) {
            x++;
        } else if (r < 0.6f) {
            x--;
        } else if (r < 0.8f) {
            y++;
        } else {
            y--;
        }

        x = constrain(x, 0, p.width - 1);
        y = constrain(y, 0, p.height - 1);
    }

private:
    Sketch& p;
};
