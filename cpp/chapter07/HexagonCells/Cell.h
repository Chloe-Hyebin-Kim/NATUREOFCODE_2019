#pragma once

#include <cmath>

#include "noc/Sketch.h"

class Cell {
public:
    float x, y;
    float w;
    float xoff;
    float yoff;

    int state;

    Cell(Sketch& p, float x_, float y_, float w_) : p(p) {
        x = x_;
        y = y_;
        w = w_;
        xoff = w / 2;
        yoff = std::sin(radians(60.0f)) * w;
        state = int(random(2));
    }

    void display() {
        p.fill(state * 255);
        p.stroke(0);
        p.pushMatrix();
        p.translate(x, y);
        p.beginShape();
        p.vertex(0, yoff);
        p.vertex(xoff, 0);
        p.vertex(xoff + w, 0);
        p.vertex(2 * w, yoff);
        p.vertex(xoff + w, 2 * yoff);
        p.vertex(xoff, 2 * yoff);
        p.vertex(0, yoff);
        p.endShape();
        p.popMatrix();
    }

private:
    Sketch& p;
};
