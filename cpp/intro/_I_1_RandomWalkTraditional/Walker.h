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
        p.point(x, y);
    }

    // Randomly move up, down, left, right, or stay in one place
    void step() {

        int choice = static_cast<int>(random(4));

        if (choice == 0) {
            x++;
        } else if (choice == 1) {
            x--;
        } else if (choice == 2) {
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
