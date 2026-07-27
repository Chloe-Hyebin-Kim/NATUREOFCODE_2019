#pragma once

#include <deque>
#include <vector>

#include "noc/PVector.h"
#include "noc/Sketch.h"
#include "Neuron.h"

// An animated drawing of a Neural Network
// Daniel Shiffman <http://www.shiffman.net>
// Nature of Code

// Note: in the original .pde, the layered structure of Neurons is built up
// in the main sketch's setup(), which creates an `output` Neuron before the
// loop but doesn't add it to network.neurons until after the loop -- while
// still using it as a connection target during the loop. That relies on
// Java's object reference semantics. Here Network owns all Neuron and
// Connection storage in std::deque (which never invalidates
// pointers/references to existing elements when growing), and
// createNeuron()/addNeuron() split "allocate stable storage" from "make
// visible in the neurons list", exactly mirroring the original's timing.
class Network {
public:
    // The Network has a list of neurons
    std::deque<Neuron> neuronStorage;
    std::vector<Neuron*> neurons;

    // The Network now keeps a duplicate list of all Connection objects.
    // This makes it easier to draw everything in this class
    std::deque<Connection> connectionStorage;
    std::vector<Connection*> connections;
    PVector location;

    Network(float x, float y) : location(x, y) {}

    // Allocate a Neuron in stable storage without making it visible in the
    // `neurons` list yet (used for `output`, matching the original timing).
    Neuron* createNeuron(float x, float y) {
        neuronStorage.emplace_back(x, y);
        return &neuronStorage.back();
    }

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
    void feedforward(float input1, float input2) {
        Neuron* n1 = neurons[0];
        n1->feedforward(input1);

        Neuron* n2 = neurons[1];
        n2->feedforward(input2);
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
