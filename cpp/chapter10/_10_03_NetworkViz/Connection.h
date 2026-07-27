#pragma once

#include "noc/Sketch.h"

// A static drawing of a Neural Network
// Daniel Shiffman <http://www.shiffman.net>
// Nature of Code

class Neuron;  // forward declaration; Neuron.h includes this file and defines
               // Connection::display() after Neuron is a complete type.

class Connection {
public:
    // Connection is from Neuron A to B
    Neuron* a;
    Neuron* b;

    // Connection has a weight
    float weight;

    Connection(Neuron* from, Neuron* to, float w) : a(from), b(to), weight(w) {}

    // Drawn as a line
    void display(Sketch& p);
};
