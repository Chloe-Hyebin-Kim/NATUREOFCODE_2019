#pragma once

#include "noc/PVector.h"
#include "noc/Sketch.h"

class Particle {
public:
    PVector location;

    explicit Particle(Sketch& p) : p(p) {
        location = PVector();
    }

    void setLocation(float x, float y) {
        location.x = x;
        location.y = y;
    }

    void display() {
        p.fill(random(255));
        p.ellipse(location.x, location.y, 16, 16);
    }

private:
    Sketch& p;
};
