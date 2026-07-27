#pragma once

#include <vector>

#include "noc/Compat.h"
#include "noc/PVector.h"
#include "noc/Sketch.h"
#include "Connection.h"

// An animated drawing of a Neural Network
// Daniel Shiffman <http://www.shiffman.net>
// Nature of Code

// Note: connections are pointers into the owning Network's Connection
// storage (see Network.h) so that Network's update()/display() loop and
// this Neuron's own fire() logic operate on the very same Connection
// object, matching the original .pde's shared-object (Java reference)
// semantics.
class Neuron {
public:
    // Neuron has a location
    PVector location;

    // Neuron has a list of connections
    std::vector<Connection*> connections;

    // We now track the inputs and sum them
    float sum = 0;

    // The Neuron's size can be animated
    float r = 32;

    Neuron(float x, float y) : location(x, y) {}

    // Add a Connection
    void addConnection(Connection* c) {
        connections.push_back(c);
    }

    // Receive an input
    void feedforward(float input) {
        // Accumulate it
        sum += input;
        // Activate it?
        if (sum > 1) {
            fire();
            sum = 0;  // Reset the sum to 0 if it fires
        }
    }

    // The Neuron fires
    void fire() {
        r = 64;  // It suddenly is bigger

        // We send the output through all connections
        for (auto* c : connections) {
            c->feedforward(sum);
        }
    }

    // Draw it as a circle
    void display(Sketch& p) {
        p.stroke(0);
        p.strokeWeight(1);
        // Brightness is mapped to sum
        float b = map(sum, 0, 1, 255, 0);
        p.fill(b);
        p.ellipse(location.x, location.y, r, r);

        // Size shrinks down back to original dimensions
        r = lerp(r, 32, 0.1f);
    }
};

// Connection method bodies, defined here since they need Neuron complete.
inline void Connection::feedforward(float val) {
    output = val * weight;         // Compute output
    sender = a->location.copy();   // Start animation at Neuron A
    sending = true;                // Turn on sending
}

inline void Connection::update() {
    if (sending) {
        // Use a simple interpolation
        sender.x = lerp(sender.x, b->location.x, 0.1f);
        sender.y = lerp(sender.y, b->location.y, 0.1f);
        float d = PVector::dist(sender, b->location);
        // If we've reached the end
        if (d < 1) {
            // Pass along the output!
            b->feedforward(output);
            sending = false;
        }
    }
}

inline void Connection::display(Sketch& p) {
    p.stroke(0);
    p.strokeWeight(1 + weight * 4);
    p.line(a->location.x, a->location.y, b->location.x, b->location.y);

    if (sending) {
        p.fill(0);
        p.strokeWeight(1);
        p.ellipse(sender.x, sender.y, 16, 16);
    }
}
