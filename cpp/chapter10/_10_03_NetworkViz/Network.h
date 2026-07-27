#pragma once

#include <vector>

#include "noc/Compat.h"
#include "noc/PVector.h"
#include "noc/Sketch.h"
#include "Neuron.h"

// A static drawing of a Neural Network
// Daniel Shiffman <http://www.shiffman.net>
// Nature of Code

// Note: the Neurons themselves (a, b, c, d in the original .pde) are owned
// by the sketch (stable addresses as member variables), and Network just
// keeps pointers to them here -- mirroring the original's Java reference
// semantics without needing to copy Neuron objects around.
class Network {
public:
    // The Network has a list of neurons
    std::vector<Neuron*> neurons;
    PVector location;

    Network(float x, float y) : location(x, y) {}

    // We can add a Neuron
    void addNeuron(Neuron* n) {
        neurons.push_back(n);
    }

    // We can connection two Neurons
    void connect(Neuron* a, Neuron* b) {
        Connection c(a, b, random(1.0f));
        a->addConnection(c);
    }

    // We can draw the network
    void display(Sketch& p) {
        p.pushMatrix();
        p.translate(location.x, location.y);
        for (auto* n : neurons) {
            n->display(p);
        }
        p.popMatrix();
    }
};
