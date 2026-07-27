// Attraction
// Daniel Shiffman <http://www.shiffman.net>

// A class for a draggable attractive body in our world

#pragma once

#include "noc/PVector.h"
#include "noc/Sketch.h"
#include "Mover.h"

extern float g; // see Mover.h for why this is an extern global

// NOTE: the original .pde has a PVector field named `drag` alongside a
// method `void drag()`, and a boolean field `rollover` alongside a method
// `void rollover(int, int)`. Processing/Java allow a field and a method to
// share a name (they live in separate namespaces); C++ does not. The field
// is renamed `dragOffset` (matching the book's own later revision of this
// example) and the method is renamed `hover()` (ditto) purely to make this
// compile -- behavior is unchanged.
class Attractor {
public:
    float mass;              // Mass, tied to size
    PVector location;        // Location
    bool dragging = false;   // Is the object being dragged?
    bool rollover = false;   // Is the mouse over the ellipse?
    PVector dragOffset;      // holds the offset for when object is clicked on

    explicit Attractor(Sketch& p) : p(p) {
        location = PVector(p.width / 2, p.height / 2);
        mass = 10;
        dragOffset = PVector(0.0f, 0.0f);
    }

    PVector attract(const Mover& m) {
        PVector force = PVector::sub(location, m.location);   // Calculate direction of force
        float d = force.mag();                                // Distance between objects
        d = constrain(d, 5.0f, 25.0f);                        // Limiting the distance to eliminate "extreme" results for very close or very far objects
        force.normalize();                                    // Normalize vector (distance doesn't matter here, we just want this vector for direction)
        float strength = (g * mass * m.mass) / (d * d);        // Calculate gravitional force magnitude
        force.mult(strength);                                 // Get force vector --> magnitude * direction
        return force;
    }

    // Method to display
    void display() {
        p.ellipseMode(CENTER);
        p.stroke(0);
        if (dragging) p.fill(50);
        else if (rollover) p.fill(100);
        else p.fill(0);
        p.ellipse(location.x, location.y, mass * 6, mass * 6);
    }

    // The methods below are for mouse interaction
    void clicked(int mx, int my) {
        float d = dist(mx, my, location.x, location.y);
        if (d < mass) {
            dragging = true;
            dragOffset.x = location.x - mx;
            dragOffset.y = location.y - my;
        }
    }

    void hover(int mx, int my) {
        float d = dist(mx, my, location.x, location.y);
        if (d < mass) {
            rollover = true;
        } else {
            rollover = false;
        }
    }

    void stopDragging() {
        dragging = false;
    }

    void drag() {
        if (dragging) {
            location.x = p.mouseX + dragOffset.x;
            location.y = p.mouseY + dragOffset.y;
        }
    }

private:
    Sketch& p;
};
