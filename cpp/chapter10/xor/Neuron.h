#pragma once

#include <cmath>
#include <vector>

#include "Connection.h"

// Daniel Shiffman
// The Nature of Code, Fall 2006
// Neural Network

// Generic Neuron Class
// Can be a bias neuron (true or false)
// (ported from code/src/Neuron.java)

class Neuron {
public:
    // A regular Neuron
    Neuron() {
        output = 0;
        bias = false;
    }

    // Constructor for a bias neuron
    explicit Neuron(int i) {
        output = i;
        bias = true;
    }

    virtual ~Neuron() = default;

    // Function to calculate output of this neuron
    // Output is sum of all inputs*weight of connections
    void calcOutput() {
        if (bias) {
            // do nothing
        } else {
            float sum = 0;
            float biasVal = 0;
            for (auto* c : connections) {
                Neuron* from = c->getFrom();
                Neuron* to = c->getTo();
                // Is this connection moving forward to us
                // Ignore connections that we send our output to
                if (to == this) {
                    // This isn't really necessary
                    // But I am treating the bias individually in case I need to at some point
                    if (from->bias) {
                        biasVal = from->getOutput() * c->getWeight();
                    } else {
                        sum += from->getOutput() * c->getWeight();
                    }
                }
            }
            // Output is result of sigmoid function
            output = f(biasVal + sum);
        }
    }

    void addConnection(Connection* c) {
        connections.push_back(c);
    }

    float getOutput() const { return output; }

    // Sigmoid function
    static float f(float x) {
        return 1.0f / (1.0f + std::exp(-x));
    }

    std::vector<Connection*>& getConnections() { return connections; }

protected:
    float output;
    std::vector<Connection*> connections;
    bool bias = false;
};
