#pragma once

#include "noc/Sketch.h"

// Cantor Set
// Daniel Shiffman <http://www.shiffman.net>
// Nature of Code, Chapter 8

// Cantor line is a simple horizontal line with a starting point
// and length
class CantorLine {
public:
    float x, y;
    float len;

    CantorLine(float x_, float y_, float len_) : x(x_), y(y_), len(len_) {}

    void display(Sketch& p) {
        p.stroke(0);
        p.line(x, y, x + len, y);
    }
};
