// Attraction
// Daniel Shiffman <http://www.shiffman.net>

// A class for a draggable attractive body in our world

#pragma once

#include "noc/PVector.h"
#include "noc/Sketch.h"
#include "Mover.h"

class Attractor {
public:
    float mass;         // Mass, tied to size
    PVector location;   // Location
    float g;

    explicit Attractor(Sketch& p) : p(p) {
        location = PVector(0, 0);
        mass = 20;
        g = 0.4f;
    }

    PVector attract(const Mover& m) {
        PVector force = PVector::sub(location, m.location);             // Calculate direction of force
        float distance = force.mag();                                  // Distance between objects
        distance = constrain(distance, 5.0f, 25.0f);                    // Limiting the distance to eliminate "extreme" results for very close or very far objects
        force.normalize();                                             // Normalize vector (distance doesn't matter here, we just want this vector for direction)
        float strength = (g * mass * m.mass) / (distance * distance);  // Calculate gravitional force magnitude
        force.mult(strength);                                          // Get force vector --> magnitude * direction
        return force;
    }

    // Method to display
    // (originally: stroke(255); noFill(); pushMatrix(); translate(x,y,z);
    // sphere(mass*2); popMatrix(); -- see Mover.h note on the 2D projection)
    void display() {
        p.stroke(255);
        p.noFill();
        p.pushMatrix();
        p.translate(location.x, location.y); // z dropped -- 2D projection
        p.ellipse(0, 0, mass * 4, mass * 4); // stand-in for sphere(mass*2)
        p.popMatrix();
    }

private:
    Sketch& p;
};
