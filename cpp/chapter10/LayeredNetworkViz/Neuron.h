#pragma once

#include <vector>

#include "noc/Compat.h"
#include "noc/PVector.h"
#include "noc/Sketch.h"
#include "Connection.h"

class Neuron {
public:
    PVector location;

    std::vector<Connection> connections;

    Neuron(float x, float y) : location(x, y) {}

    void connect(Neuron* n) {
        Connection c(this, n, random(1.0f));
        connections.push_back(c);
    }

    void display(Sketch& p) {
        p.stroke(0);
        p.strokeWeight(1);
        p.fill(0);
        p.ellipse(location.x, location.y, 16, 16);

        for (auto& c : connections) {
            c.display(p);
        }
    }
};

// Connection::display() is defined here (rather than in Connection.h) since
// it needs Neuron to be a complete type.
inline void Connection::display(Sketch& p) {
    p.stroke(0);
    p.strokeWeight(weight * 4);
    p.line(a->location.x, a->location.y, b->location.x, b->location.y);
}
