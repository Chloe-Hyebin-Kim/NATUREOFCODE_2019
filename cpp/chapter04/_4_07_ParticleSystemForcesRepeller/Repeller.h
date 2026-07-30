#pragma once

#include "noc/PVector.h"
#include "noc/Sketch.h"
#include "Particle.h"

// Particles + Forces
// Daniel Shiffman <http://www.shiffman.net>

// A very basic Repeller class
class Repeller {
public:
    // Gravitational Constant
    float G = 100;
    // Location
    PVector location;
    float r = 10;

    Repeller(Sketch& p, float x, float y) : p(p) {
        location = PVector(x, y);
    }

    void display() {
        p.stroke(0);
        p.strokeWeight(2);
        p.fill(175);
        p.ellipse(location.x, location.y, 48, 48);
    }

    // Calculate a force to push particle away from repeller
    PVector repel(const Particle& particle) {
        PVector dir = PVector::sub(location, particle.location); // Calculate direction of force
        float d = dir.mag();                                     // Distance between objects
        dir.normalize();                                         // Normalize vector (distance doesn't matter here, we just want this vector for direction)
        d = constrain(d, 5.0f, 100.0f);                          // Keep distance within a reasonable range
        float force = -1 * G / (d * d);                          // Repelling force is inversely proportional to distance
        dir.mult(force);                                         // Get force vector --> magnitude * direction
        return dir;
    }

private:
    Sketch& p;
};
