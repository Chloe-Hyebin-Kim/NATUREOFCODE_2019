#pragma once

// Evolution EcoSystem
// Daniel Shiffman <http://www.shiffman.net>

// Class to describe DNA
// Has more features for two parent mating (not used in this example)

#include <vector>

#include "noc/Compat.h"

class DNA {
public:
    // The genetic sequence
    std::vector<float> genes;

    // Constructor (makes a random DNA)
    DNA() {
        // DNA is random floating point values between 0 and 1 (!!)
        genes.resize(1);
        for (size_t i = 0; i < genes.size(); i++) {
            genes[i] = random(0, 1);
        }
    }

    explicit DNA(const std::vector<float>& newgenes) {
        genes = newgenes;
    }

    DNA copy() const {
        // arraycopy(genes,newgenes);
        // JS mode not supporting arraycopy
        std::vector<float> newgenes(genes.size());
        for (size_t i = 0; i < newgenes.size(); i++) {
            newgenes[i] = genes[i];
        }

        return DNA(newgenes);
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
