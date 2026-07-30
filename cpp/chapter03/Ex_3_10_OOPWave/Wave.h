#pragma once

#include "noc/PVector.h"
#include "noc/Sketch.h"
#include <vector>

class Wave {
public:
    int xspacing = 8; // How far apart should each horizontal location be spaced
    int w;             // Width of entire wave

    PVector origin;          // Where does the wave's first point start
    float theta = 0.0f;      // Start angle at 0
    float amplitude;         // Height of wave
    float period;            // How many pixels before the wave repeats
    float dx;                // Value for incrementing X, to be calculated as a function of period and xspacing
    std::vector<float> yvalues; // Using an array to store height values for the wave (not entirely necessary)

    Wave(Sketch& p, const PVector& o, int w_, float a, float per) : p(p) {
        origin = o.copy();
        w = w_;
        period = per;
        amplitude = a;
        dx = (TWO_PI / period) * xspacing;
        yvalues.resize(w / xspacing);
    }

    void calculate() {
        // Increment theta (try different values for 'angular velocity' here
        theta += 0.02f;

        // For every x value, calculate a y value with sine function
        float x = theta;
        for (size_t i = 0; i < yvalues.size(); i++) {
            yvalues[i] = sin(x) * amplitude;
            x += dx;
        }
    }

    void display() {
        // A simple way to draw the wave with an ellipse at each location
        for (size_t x = 0; x < yvalues.size(); x++) {
            p.stroke(0);
            p.fill(0, 50);
            p.ellipseMode(CENTER);
            p.ellipse(origin.x + x * xspacing, origin.y + yvalues[x], 48, 48);
        }
    }

private:
    Sketch& p;
};
