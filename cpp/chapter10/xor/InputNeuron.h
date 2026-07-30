#pragma once

#include "Neuron.h"

// Daniel Shiffman
// The Nature of Code, Fall 2006
// Neural Network

// Input Neuron Class
// Has additional functionality to receive beginning input
// (ported from code/src/InputNeuron.java)

class InputNeuron : public Neuron {
public:
    InputNeuron() : Neuron() {}
    explicit InputNeuron(int i) : Neuron(i) {}

    void input(float d) { output = d; }
};
