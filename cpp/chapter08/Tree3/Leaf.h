#pragma once

#include "noc/PVector.h"
#include "noc/Sketch.h"

// Recursive Tree (w/ ArrayList)
// Daniel Shiffman <http://www.shiffman.net>
// Nature of Code, Chapter 8

// A class for a leaf that gets placed at the end of
// the last branches
class Leaf {
public:
    PVector loc;

    Leaf(Sketch& p, PVector l) : p(p) {
        loc = l.copy();
    }

    void display() {
        p.noStroke();
        p.fill(50, 100);
        p.ellipse(loc.x, loc.y, 4, 4);
    }

private:
    Sketch& p;
};
