#pragma once

// Pathfinding w/ Genetic Algorithms
// Daniel Shiffman <http://www.shiffman.net>

// DNA is an array of vectors

#include <cmath>
#include <vector>

#include "noc/Compat.h"
#include "noc/PVector.h"

class DNA {
public:
    // The genetic sequence
    std::vector<PVector> genes;

    // Constructor (makes a DNA of random PVectors)
    explicit DNA(int num) {
        genes.resize(num);
        for (size_t i = 0; i < genes.size(); i++) {
            float angle = random(TWO_PI);
            genes[i] = PVector(std::cos(angle), std::sin(angle));
        }
    }

    // Constructor #2, creates the instance based on an existing array
    explicit DNA(const std::vector<PVector>& newgenes) {
        // We could make a copy if necessary
        genes = newgenes;
    }

    // CROSSOVER
    // Creates new DNA sequence from two (this & and a partner)
    DNA crossover(const DNA& partner) const {
        std::vector<PVector> child(genes.size());
        // Pick a midpoint
        int crossoverPoint = (int)random((float)genes.size());
        // Take "half" from one and "half" from the other
        for (size_t i = 0; i < genes.size(); i++) {
            if ((int)i > crossoverPoint) child[i] = genes[i];
            else                         child[i] = partner.genes[i];
        }
        DNA newgenes(child);
        return newgenes;
    }

    // Based on a mutation probability, picks a new random Vector
    void mutate(float m) {
        for (size_t i = 0; i < genes.size(); i++) {
            if (random(1) < m) {
                float angle = random(TWO_PI);
                genes[i] = PVector(std::cos(angle), std::sin(angle));
            }
        }
    }
};
