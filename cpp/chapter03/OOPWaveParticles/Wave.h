#pragma once

#include "noc/PVector.h"
#include "noc/Sketch.h"
#include "Particle.h"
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
    //std::vector<float> yvalues; // Using an array to store height values for the wave (not entirely necessary)
    std::vector<Particle> particles;

    Wave(Sketch& p, const PVector& o, int w_, float a, float per) : p(p) {
        origin = o.copy();
        w = w_;
        period = per;
        amplitude = a;
        dx = (TWO_PI / period) * xspacing;
        for (int i = 0; i < w / xspacing; i++) {
            particles.emplace_back(p);
        }
    }

    void calculate() {
        // Increment theta (try different values for 'angular velocity' here
        theta += 0.02f;

        // For every x value, calculate a y value with sine function
        float x = theta;
        for (size_t i = 0; i < particles.size(); i++) {
            particles[i].setLocation(origin.x + i * xspacing, origin.y + sin(x) * amplitude);
            x += dx;
        }
    }

    void manipulate() {
        // Loop through the array of particles and check stuff regarding the mouse
    }

    void display() {
        // A simple way to draw the wave with an ellipse at each location
        for (auto& particle : particles) {
            particle.display();
        }
    }

private:
    Sketch& p;
};
