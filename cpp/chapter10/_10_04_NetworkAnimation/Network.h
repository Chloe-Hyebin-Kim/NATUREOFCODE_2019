#pragma once

#include <deque>
#include <vector>

#include "noc/PVector.h"
#include "noc/Sketch.h"
#include "Neuron.h"

// An animated drawing of a Neural Network
// Daniel Shiffman <http://www.shiffman.net>
// Nature of Code

// Note: Neurons (a, b, c, d, e, f in the original .pde) are owned by the
// sketch as member variables (stable addresses); Network just keeps
// pointers to them. Connections, on the other hand, are owned here in a
// std::deque (which never invalidates references/pointers to existing
// elements when growing), since Neuron::connections and this class's own
// `connections` list must both point at the very same Connection objects
// to keep the feedforward/animation state in sync -- mirroring the
// original's Java reference semantics.
class Network {
public:
    // The Network has a list of neurons
    std::vector<Neuron*> neurons;

    // The Network now keeps a duplicate list of all Connection objects.
    // This makes it easier to draw everything in this class
    std::deque<Connection> connectionStorage;
    std::vector<Connection*> connections;
    PVector location;

    Network(float x, float y) : location(x, y) {}

    // We can add a Neuron
    void addNeuron(Neuron* n) {
        neurons.push_back(n);
    }

    // We can connection two Neurons
    void connect(Neuron* a, Neuron* b, float weight) {
        connectionStorage.emplace_back(a, b, weight);
        Connection* c = &connectionStorage.back();
        a->addConnection(c);
        // Also add the Connection here
        connections.push_back(c);
    }

    // Sending an input to the first Neuron
    // We should do something better to track multiple inputs
    void feedforward(float input) {
        Neuron* start = neurons[0];
        start->feedforward(input);
    }

    // Update the animation
    void update() {
        for (auto* c : connections) {
            c->update();
        }
    }

    // Draw everything
    void display(Sketch& p) {
        p.pushMatrix();
        p.translate(location.x, location.y);
        for (auto* n : neurons) {
            n->display(p);
        }

        for (auto* c : connections) {
            c->display(p);
        }
        p.popMatrix();
    }
};
