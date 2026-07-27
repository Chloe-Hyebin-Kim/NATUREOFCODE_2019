#pragma once

#include "noc/PVector.h"
#include "noc/Sketch.h"

// An animated drawing of a Neural Network
// Daniel Shiffman <http://www.shiffman.net>
// Nature of Code

class Neuron;  // forward declaration; Neuron.h includes this file and
               // defines Connection's method bodies after Neuron is a
               // complete type.

class Connection {
public:
    // Connection is from Neuron A to B
    Neuron* a;
    Neuron* b;

    // Connection has a weight
    float weight;

    // Variables to track the animation
    bool sending = false;
    PVector sender;

    // Need to store the output for when its time to pass along
    float output = 0;

    Connection(Neuron* from, Neuron* to, float w) : a(from), b(to), weight(w) {}

    // The Connection is active
    void feedforward(float val);

    // Update traveling sender
    void update();

    // Draw line and traveling circle
    void display(Sketch& p);
};
