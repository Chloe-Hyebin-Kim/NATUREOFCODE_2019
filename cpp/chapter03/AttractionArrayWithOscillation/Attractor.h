#pragma once

// Attraction
// Daniel Shiffman <http://www.shiffman.net>
// Nature of Code, Spring 2009

// A class for a draggable attractive body in our world

#include "noc/PVector.h"
#include "noc/Sketch.h"
#include "Crawler.h"

class Attractor {
public:
    float mass;    // Mass, tied to size
    float G;       // Gravitational Constant
    PVector loc;   // Location
    bool dragging = false; // Is the object being dragged?
    bool rolledOver = false; // Is the mouse over the ellipse?
    PVector drag;  // holds the offset for when object is clicked on

    Attractor(Sketch& p, const PVector& l_, float m_, float g_) : p(p) {
        loc = l_.copy();
        mass = m_;
        G = g_;
        drag = PVector(0.0f, 0.0f);
    }

    void go() {
        render();
        dragUpdate();
    }

    PVector attract(const Crawler& c) {
        PVector dir = PVector::sub(loc, c.loc);           // Calculate direction of force
        float d = dir.mag();                              // Distance between objects
        d = constrain(d, 5.0f, 25.0f);                     // Limiting the distance to eliminate "extreme" results for very close or very far objects
        dir.normalize();                                   // Normalize vector (distance doesn't matter here, we just want this vector for direction)
        float force = (G * mass * c.mass) / (d * d);       // Calculate gravitional force magnitude
        dir.mult(force);                                   // Get force vector --> magnitude * direction
        return dir;
    }

    // Method to display
    void render() {
        p.ellipseMode(CENTER);
        p.stroke(0, 100);
        if (dragging) p.fill(50);
        else if (rolledOver) p.fill(100);
        else p.fill(175, 50);
        p.ellipse(loc.x, loc.y, mass * 2, mass * 2);
    }

    // The methods below are for mouse interaction
    void clicked(float mx, float my) {
        float d = dist(mx, my, loc.x, loc.y);
        if (d < mass) {
            dragging = true;
            drag.x = loc.x - mx;
            drag.y = loc.y - my;
        }
    }

    void rollover(float mx, float my) {
        float d = dist(mx, my, loc.x, loc.y);
        if (d < mass) {
            rolledOver = true;
        } else {
            rolledOver = false;
        }
    }

    void stopDragging() {
        dragging = false;
    }

    void dragUpdate() {
        if (dragging) {
            loc.x = p.mouseX + drag.x;
            loc.y = p.mouseY + drag.y;
        }
    }

private:
    Sketch& p;
};
