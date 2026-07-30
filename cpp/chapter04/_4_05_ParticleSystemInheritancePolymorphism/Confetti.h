#pragma once

#include "noc/Sketch.h"
#include "Particle.h"

class Confetti : public Particle {
public:
    // We could add variables for only Confetti here if we so

    Confetti(Sketch& p, PVector l) : Particle(p, l) {}

    // Inherits update() from parent

    // Override the display method
    void display() override {
        p.rectMode(CENTER);
        p.fill(127, lifespan);
        p.stroke(0, lifespan);
        p.strokeWeight(2);
        p.pushMatrix();
        p.translate(location.x, location.y);
        float theta = map(location.x, 0, p.width, 0, TWO_PI * 2);
        p.rotate(theta);
        p.rect(0, 0, 12, 12);
        p.popMatrix();
    }
};
