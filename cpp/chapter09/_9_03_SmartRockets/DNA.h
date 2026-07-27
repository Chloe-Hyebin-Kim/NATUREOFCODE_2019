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

    // The maximum strength of the forces
    float maxforce = 0.1f;

    // Constructor (makes a DNA of random PVectors)
    // `lifetime` (how long a generation lives) is a global in the original
    // .pde; it's passed in explicitly here since DNA has no Sketch& to read
    // sketch-level globals from.
    explicit DNA(int lifetime) {
        genes.resize(lifetime);
        for (size_t i = 0; i < genes.size(); i++) {
            float angle = random(TWO_PI);
            genes[i] = PVector(std::cos(angle), std::sin(angle));
            genes[i].mult(random(0, maxforce));
        }

        // Let's give each Rocket an extra boost of strength for its first frame
        genes[0].normalize();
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
                genes[i].mult(random(0, maxforce));
                //        float angle = random(-0.1,0.1);
                //        genes[i].rotate(angle);
                //        float factor = random(0.9,1.1);
                //        genes[i].mult(factor);
                if (i == 0) genes[i].normalize();
            }
        }
    }
};
