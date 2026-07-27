#pragma once

#include "noc/Sketch.h"
#include "Particle.h"

class ParticleChild : public Particle {
public:
    // We could add variables for only Confetti here if we so

    ParticleChild(Sketch& p, PVector l) : Particle(p, l) {}

    // Inherits update() from parent

    // Override the display method
    void display() override {
        Particle::display();
        float theta = map(location.x, 0, p.width, 0, TWO_PI * 2);
        p.rotate(theta);
        p.stroke(0);
        p.line(0, 0, 50, 0);
    }
};
