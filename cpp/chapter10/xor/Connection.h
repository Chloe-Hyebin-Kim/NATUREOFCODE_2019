#pragma once

#include "noc/Compat.h"

// Daniel Shiffman
// The Nature of Code, Fall 2006
// Neural Network

// Class to describe a connection between two neurons
// (ported from code/src/Connection.java)

class Neuron;  // forward declaration; Connection only ever stores/returns
               // pointers to Neuron, so it doesn't need Neuron complete.

class Connection {
public:
    Neuron* from;   // Connection goes from. . .
    Neuron* to;     // To. . .
    float weight;   // Weight of the connection. . .

    // Constructor builds a connection with a random weight
    Connection(Neuron* a_, Neuron* b_) : from(a_), to(b_) {
        weight = random(-1.0f, 1.0f);
    }

    // In case I want to set the weights manually, using this for testing
    Connection(Neuron* a_, Neuron* b_, float w) : from(a_), to(b_), weight(w) {}

    Neuron* getFrom() const { return from; }
    Neuron* getTo() const { return to; }
    float getWeight() const { return weight; }

    // Changing the weight of the connection
    void adjustWeight(float deltaWeight) { weight += deltaWeight; }
};
