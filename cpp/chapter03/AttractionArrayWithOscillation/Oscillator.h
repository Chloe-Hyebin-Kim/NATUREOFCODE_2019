#pragma once

// Attraction Array with Oscillating objects around each thing
// Daniel Shiffman <http://www.shiffman.net>
// Nature of Code, Spring 2009

#include "noc/PVector.h"
#include "noc/Sketch.h"

class Oscillator {
public:
    // Because we are going to oscillate along the x and y axis we can use PVector for two angles, amplitudes, etc.!
    float theta;
    float amplitude;

    Oscillator(Sketch& p, float r) : p(p) {
        // Initialize randomly
        theta = 0;
        amplitude = r;
    }

    // Update theta and offset
    void update(float thetaVel) {
        theta += thetaVel;
    }

    // Display based on a location
    void display(const PVector& loc) {
        float x = map(cos(theta), -1, 1, 0, amplitude);

        p.stroke(0);
        p.fill(50);
        p.line(0, 0, x, 0);
        p.ellipse(x, 0, 8, 8);
    }

private:
    Sketch& p;
};
