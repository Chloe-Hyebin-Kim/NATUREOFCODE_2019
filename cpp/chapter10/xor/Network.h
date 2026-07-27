#pragma once

#include <deque>
#include <memory>
#include <vector>

#include "Connection.h"
#include "HiddenNeuron.h"
#include "InputNeuron.h"
#include "Neuron.h"
#include "OutputNeuron.h"

// Daniel Shiffman
// The Nature of Code, Fall 2006
// Neural Network

// Class to describe the entire network
// Arrays for input neurons, hidden neurons, and output neuron

// Need to update this so that it would work with an array out outputs
// Rather silly that I didn't do this initially

// Also need to build in a "Layer" class so that there can easily
// be more than one hidden layer
// (ported from code/src/Network.java)

// Note: Neurons are heap-owned (std::unique_ptr) so Connection pointers
// into them stay stable, matching Java's reference semantics. Connections
// themselves live in a std::deque (stable references/pointers on growth)
// since both endpoints' connection lists need to point at the same shared
// Connection object.
class Network {
public:
    // Layers
    std::vector<std::unique_ptr<InputNeuron>> input;
    std::vector<std::unique_ptr<HiddenNeuron>> hidden;
    std::unique_ptr<OutputNeuron> output;

    static constexpr float LEARNING_CONSTANT = 0.5f;

    // Only One output now to start!!! (i can do better, really. . .)
    // Constructor makes the entire network based on number of inputs & number of neurons in hidden layer
    // Only One hidden layer!!!  (fix this dood)
    Network(int inputs, int hiddentotal) {
        input.resize(inputs + 1);   // Got to add a bias input
        hidden.resize(hiddentotal + 1);

        // Make input neurons
        for (size_t i = 0; i < input.size() - 1; i++) {
            input[i] = std::make_unique<InputNeuron>();
        }

        // Make hidden neurons
        for (size_t i = 0; i < hidden.size() - 1; i++) {
            hidden[i] = std::make_unique<HiddenNeuron>();
        }

        // Make bias neurons
        input[input.size() - 1] = std::make_unique<InputNeuron>(1);
        hidden[hidden.size() - 1] = std::make_unique<HiddenNeuron>(1);

        // Make output neuron
        output = std::make_unique<OutputNeuron>();

        // Connect input layer to hidden layer
        for (size_t i = 0; i < input.size(); i++) {
            for (size_t j = 0; j < hidden.size() - 1; j++) {
                // Create the connection object and put it in both neurons
                connectionStorage.emplace_back(input[i].get(), hidden[j].get());
                Connection* c = &connectionStorage.back();
                input[i]->addConnection(c);
                hidden[j]->addConnection(c);
            }
        }

        // Connect the hidden layer to the output neuron
        for (size_t i = 0; i < hidden.size(); i++) {
            connectionStorage.emplace_back(hidden[i].get(), output.get());
            Connection* c = &connectionStorage.back();
            hidden[i]->addConnection(c);
            output->addConnection(c);
        }
    }

    float feedForward(std::vector<float>& inputVals) {
        // Feed the input with an array of inputs
        for (size_t i = 0; i < inputVals.size(); i++) {
            input[i]->input(inputVals[i]);
        }

        // Have the hidden layer calculate its output
        for (size_t i = 0; i < hidden.size() - 1; i++) {
            hidden[i]->calcOutput();
        }

        // Calculate the output of the output neuron
        output->calcOutput();

        // Return output
        return output->getOutput();
    }

    float train(std::vector<float>& inputs, float answer) {
        float result = feedForward(inputs);

        // This is where the error correction all starts
        // Derivative of sigmoid output function * diff between known and guess
        float deltaOutput = result * (1 - result) * (answer - result);

        // BACKPROPOGATION
        // This is easier b/c we just have one output
        // Apply Delta to connections between hidden and output
        auto& connections = output->getConnections();
        for (auto* c : connections) {
            Neuron* neuron = c->getFrom();
            float neuronOutput = neuron->getOutput();
            float deltaWeight = neuronOutput * deltaOutput;
            c->adjustWeight(LEARNING_CONSTANT * deltaWeight);
        }

        // ADJUST HIDDEN WEIGHTS
        for (size_t i = 0; i < hidden.size(); i++) {
            auto& hiddenConnections = hidden[i]->getConnections();
            float sum = 0;
            // Sum output delta * hidden layer connections (just one output)
            for (auto* c : hiddenConnections) {
                // Is this a connection from hidden layer to next layer (output)?
                if (c->getFrom() == hidden[i].get()) {
                    sum += c->getWeight() * deltaOutput;
                }
            }
            // Then adjust the weights coming in based:
            // Above sum * derivative of sigmoid output function for hidden neurons
            for (auto* c : hiddenConnections) {
                // Is this a connection from previous layer (input) to hidden layer?
                if (c->getTo() == hidden[i].get()) {
                    float hiddenOutput = hidden[i]->getOutput();
                    float deltaHidden = hiddenOutput * (1 - hiddenOutput);  // Derivative of sigmoid(x)
                    deltaHidden *= sum;  // Would sum for all outputs if more than one output
                    Neuron* neuron = c->getFrom();
                    float deltaWeight = neuron->getOutput() * deltaHidden;
                    c->adjustWeight(LEARNING_CONSTANT * deltaWeight);
                }
            }
        }

        return result;
    }

private:
    std::deque<Connection> connectionStorage;
};
