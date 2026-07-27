#pragma once

#include <vector>

#include "noc/Compat.h"
#include "noc/PVector.h"

// Daniel Shiffman
// The Nature of Code
// http://www.shiffman.net/teaching/nature
// Simple Perceptron Example
// See: http://en.wikipedia.org/wiki/Perceptron

// Perceptron Class

// This class does not draw anything and does not need width/height, so it
// does not need a Sketch& member (per the conversion guide).
class Perceptron {
public:
    std::vector<float> weights;  // Array of weights for inputs
    float c;                     // learning constant

    // Perceptron is created with n weights and learning constant
    Perceptron(int n, float c_) {
        weights.resize(n);
        c = c_;
        // Start with random weights
        for (size_t i = 0; i < weights.size(); i++) {
            weights[i] = random(0, 1);
        }
    }

    // Function to train the Perceptron
    // Weights are adjusted based on vehicle's error
    void train(std::vector<PVector>& forces, const PVector& error) {
        for (size_t i = 0; i < weights.size(); i++) {
            weights[i] += c * error.x * forces[i].x;
            weights[i] += c * error.y * forces[i].y;
            weights[i] = constrain(weights[i], 0.0f, 1.0f);
        }
    }

    // Give me a steering result
    PVector feedforward(std::vector<PVector>& forces) {
        // Sum all values
        PVector sum;
        for (size_t i = 0; i < weights.size(); i++) {
            forces[i].mult(weights[i]);
            sum.add(forces[i]);
        }
        return sum;
    }
};
