#pragma once

// Interactive Selection
// http://www.genarts.com/karl/papers/siggraph91.html
// Daniel Shiffman <http://www.shiffman.net>

#include <vector>

#include "noc/Compat.h"

class DNA {
public:
    // The genetic sequence
    std::vector<float> genes;
    int len = 20;  // Arbitrary length

    // Constructor (makes a random DNA)
    DNA() {
        // DNA is random floating point values between 0 and 1 (!!)
        genes.resize(len);
        for (size_t i = 0; i < genes.size(); i++) {
            genes[i] = random(0, 1);
        }
    }

    explicit DNA(const std::vector<float>& newgenes) {
        genes = newgenes;
    }

    // Crossover
    // Creates new DNA sequence from two (this &
    DNA crossover(const DNA& partner) const {
        std::vector<float> child(genes.size());
        int crossoverPoint = (int)random((float)genes.size());
        for (size_t i = 0; i < genes.size(); i++) {
            if ((int)i > crossoverPoint) child[i] = genes[i];
            else                         child[i] = partner.genes[i];
        }
        DNA newgenes(child);
        return newgenes;
    }

    // Based on a mutation probability, picks a new random character in array spots
    void mutate(float m) {
        for (size_t i = 0; i < genes.size(); i++) {
            if (random(1) < m) {
                genes[i] = random(0, 1);
            }
        }
    }
};
