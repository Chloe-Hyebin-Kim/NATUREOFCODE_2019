#pragma once

#include "Neuron.h"

// Daniel Shiffman
// The Nature of Code, Fall 2006
// Neural Network

// Hidden Neuron Class
// So far not necessary to differentiate these
// (ported from code/src/HiddenNeuron.java)

class HiddenNeuron : public Neuron {
public:
    HiddenNeuron() : Neuron() {}
    explicit HiddenNeuron(int i) : Neuron(i) {}
};
