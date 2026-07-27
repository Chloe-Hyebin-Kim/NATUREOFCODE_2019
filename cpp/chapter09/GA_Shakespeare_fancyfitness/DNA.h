#pragma once

// Genetic Algorithm, Evolving Shakespeare
// Daniel Shiffman <http://www.shiffman.net>

// A class to describe a psuedo-DNA, i.e. genotype
//   Here, a virtual organism's DNA is an array of character.
//   Functionality:
//      -- convert DNA into a string
//      -- calculate DNA's "fitness"
//      -- mate DNA with another set of DNA
//      -- mutate DNA

#include <cmath>
#include <string>
#include <vector>

#include "noc/Compat.h"

class DNA {
public:
    // The genetic sequence
    std::vector<char> genes;

    float fitness = 0;

    // Constructor (makes a random DNA)
    explicit DNA(int num) {
        genes.resize(num);
        for (size_t i = 0; i < genes.size(); i++) {
            genes[i] = (char)random(32, 128);  // Pick from range of chars
        }
    }

    // Converts character array to a String
    std::string getPhrase() const {
        return std::string(genes.begin(), genes.end());
    }

    // Fitness function (returns floating point % of "correct" characters)
    // Renamed from the original `fitness(String target)` to `calcFitness()`
    // because C++ (unlike Java) cannot have a member function and a member
    // field share the same name.
    void calcFitness(const std::string& target) {
        int score = 0;
        for (size_t i = 0; i < genes.size(); i++) {
            if (genes[i] == target[i]) {
                score++;
            }
        }
        fitness = std::pow(2.0f, (float)score);
    }

    // Crossover
    DNA crossover(const DNA& partner) const {
        // A new child
        DNA child((int)genes.size());

        int midpoint = (int)random((float)genes.size());  // Pick a midpoint

        // Half from one, half from the other
        for (size_t i = 0; i < genes.size(); i++) {
            if ((int)i > midpoint) child.genes[i] = genes[i];
            else                   child.genes[i] = partner.genes[i];
        }
        return child;
    }

    // Based on a mutation probability, picks a new random character
    void mutate(float mutationRate) {
        for (size_t i = 0; i < genes.size(); i++) {
            if (random(1) < mutationRate) {
                genes[i] = (char)random(32, 128);
            }
        }
    }
};
