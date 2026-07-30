#pragma once

// Flocking
// Daniel Shiffman <http://www.shiffman.net>
// The Nature of Code, Spring 2011

// Flock class
// Does very little, simply manages the ArrayList of all the boids

#include <vector>

#include "Boid.h"

class Flock {
public:
    std::vector<Boid> boids; // An ArrayList for all the boids

    void run() {
        for (Boid& b : boids) {
            b.run(boids);  // Passing the entire list of boids to each boid individually
        }
    }

    void addBoid(const Boid& b) {
        boids.push_back(b);
    }
};
