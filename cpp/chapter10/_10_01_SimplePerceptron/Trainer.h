#pragma once

#include <vector>

// Daniel Shiffman
// The Nature of Code
// http://www.shiffman.net/teaching/nature
// Simple Perceptron Example
// See: http://en.wikipedia.org/wiki/Perceptron

// A class to describe a training point
// Has an x and y, a "bias" (1) and known output
// Could also add a variable for "guess" but not required here

// Plain data class -- doesn't draw anything, doesn't need a Sketch& member.
class Trainer {
public:
    std::vector<float> inputs;
    int answer;

    Trainer(float x, float y, int a) {
        inputs.resize(3);
        inputs[0] = x;
        inputs[1] = y;
        inputs[2] = 1;
        answer = a;
    }
};
