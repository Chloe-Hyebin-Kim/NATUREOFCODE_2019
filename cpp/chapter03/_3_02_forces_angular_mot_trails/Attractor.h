#pragma once

// Attraction
// Daniel Shiffman <http://www.shiffman.net>

// A class for a draggable attractive body in our world

#include "noc/PVector.h"
#include "noc/Sketch.h"
#include "Mover.h"

class Attractor {
public:
    float mass;         // Mass, tied to size
    PVector location;   // Location
    float g;

    explicit Attractor(Sketch& p) : p(p) {
        location = PVector(p.width / 2, p.height / 2);
        mass = 20;
        g = 0.4f;
    }

    PVector attract(const Mover& m) {
        PVector force = PVector::sub(location, m.location);             // Calculate direction of force
        float distance = force.mag();                                   // Distance between objects
        distance = constrain(distance, 5.0f, 25.0f);                    // Limiting the distance to eliminate "extreme" results for very close or very far objects
        force.normalize();                                              // Normalize vector (distance doesn't matter here, we just want this vector for direction)
        float strength = (g * mass * m.mass) / (distance * distance);   // Calculate gravitional force magnitude
        force.mult(strength);                                           // Get force vector --> magnitude * direction
        return force;
    }

    // Method to display
    void display() {
        p.stroke(0);
        p.strokeWeight(2);
        p.fill(127);
        p.ellipse(location.x, location.y, 48, 48);
    }

private:
    Sketch& p;
};
