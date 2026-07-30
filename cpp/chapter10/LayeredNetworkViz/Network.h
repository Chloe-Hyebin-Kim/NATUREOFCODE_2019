#pragma once

#include <deque>
#include <iostream>
#include <vector>

#include "noc/Compat.h"
#include "noc/PVector.h"
#include "noc/Sketch.h"
#include "Neuron.h"

// Note: the original .pde builds up `neurons` (an ArrayList<Neuron>) while
// also holding onto a `output` Neuron reference that isn't appended to the
// list until after the whole layered structure is built -- relying on
// Java's object reference semantics to keep that in sync. Here Network
// owns all Neuron storage in a std::deque (which never invalidates
// pointers/references to existing elements when growing), and
// createNeuron()/addNeuron() split "allocate" from "make visible in the
// neurons list", exactly mirroring the original's timing.
class Network {
public:
    std::deque<Neuron> neuronStorage;
    std::vector<Neuron*> neurons;
    PVector location;

    Network(Sketch& p, int layers, int inputs, int outputs) {
        (void)outputs;  // unused, exactly as in the original .pde constructor
        location = PVector(p.width / 2.0f, p.height / 2.0f);

        Neuron* output = createNeuron(250, 0);
        for (int i = 0; i < layers; i++) {
            for (int j = 0; j < inputs; j++) {
                float x = map(i, 0, layers, -200, 200);
                float y = map(j, 0, inputs - 1, -100, 100);
                std::cout << j << " " << y << std::endl;
                Neuron* n = createNeuron(x, y);

                if (i > 0) {
                    for (int k = 0; k < inputs; k++) {
                        Neuron* prev = neurons[neurons.size() - inputs + k - j];
                        prev->connect(n);
                    }
                }

                if (i == layers - 1) {
                    n->connect(output);
                }
                addNeuron(n);
            }
        }
        addNeuron(output);
    }

    // Allocate a Neuron in stable storage without making it visible in the
    // `neurons` list yet (used for `output`, matching the original timing).
    Neuron* createNeuron(float x, float y) {
        neuronStorage.emplace_back(x, y);
        return &neuronStorage.back();
    }

    void addNeuron(Neuron* n) {
        neurons.push_back(n);
    }

    void display(Sketch& p) {
        p.pushMatrix();
        p.translate(location.x, location.y);
        for (auto* n : neurons) {
            n->display(p);
        }
        p.popMatrix();
    }
};
