#pragma once

#include "noc/Sketch.h"

class Neuron;  // forward declaration; Neuron.h includes this file and
                // defines Connection::display() after Neuron is complete.

class Connection {
public:
    float weight;
    Neuron* a;
    Neuron* b;

    Connection(Neuron* from, Neuron* to, float w) : weight(w), a(from), b(to) {}

    void display(Sketch& p);
};
