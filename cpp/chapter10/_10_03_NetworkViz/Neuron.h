#pragma once

#include <vector>

#include "noc/PVector.h"
#include "noc/Sketch.h"
#include "Connection.h"

// A static drawing of a Neural Network
// Daniel Shiffman <http://www.shiffman.net>
// Nature of Code

class Neuron {
public:
    // Neuron has a location
    PVector location;

    // Neuron has a list of connections
    std::vector<Connection> connections;

    Neuron(float x, float y) : location(x, y) {}

    // Add a Connection
    void addConnection(const Connection& c) {
        connections.push_back(c);
    }

    // Draw Neuron as a circle
    void display(Sketch& p) {
        p.stroke(0);
        p.strokeWeight(1);
        p.fill(0);
        p.ellipse(location.x, location.y, 16, 16);

        // Draw all its connections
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
