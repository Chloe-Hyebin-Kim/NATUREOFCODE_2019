#pragma once

#include "noc/PVector.h"
#include "noc/Sketch.h"

class Oscillator {
public:
    PVector angle;
    PVector velocity;
    PVector amplitude;

    explicit Oscillator(Sketch& p) : p(p) {
        angle = PVector();
        velocity = PVector(random(-0.05f, 0.05f), random(-0.05f, 0.05f));
        amplitude = PVector(random(20, p.width / 2), random(20, p.height / 2));
    }

    void oscillate() {
        angle.add(velocity);
    }

    void display() {
        float x = sin(angle.x) * amplitude.x;
        float y = sin(angle.y) * amplitude.y;

        p.pushMatrix();
        p.translate(p.width / 2, p.height / 2);
        p.stroke(0);
        p.strokeWeight(2);
        p.fill(127, 127);
        p.line(0, 0, x, y);
        p.ellipse(x, y, 32, 32);
        p.popMatrix();
    }

private:
    Sketch& p;
};
