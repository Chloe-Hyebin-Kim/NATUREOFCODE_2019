#pragma once

#include "noc/Sketch.h"

class Cell {
public:
    float x, y;
    float w;

    int state;
    int previous;

    Cell(Sketch& p, float x_, float y_, float w_) : p(p) {
        x = x_;
        y = y_;
        w = w_;

        state = int(random(2));
        previous = state;
    }

    void savePrevious() {
        previous = state;
    }

    void newState(int s) {
        state = s;
    }

    void display() {
        if (previous == 0 && state == 1) p.fill(0, 0, 255);
        else if (state == 1) p.fill(0);
        else if (previous == 1 && state == 0) p.fill(255, 0, 0);
        else p.fill(255);
        p.stroke(0);
        p.rect(x, y, w, w);
    }

private:
    Sketch& p;
};
