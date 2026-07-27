#pragma once

// Interactive Selection
// http://www.genarts.com/karl/papers/siggraph91.html
// Daniel Shiffman <http://www.shiffman.net>

// A class to describe a population of faces
// this hasn't changed very much from example to example

#include <memory>
#include <vector>

#include "DNA.h"
#include "Face.h"
#include "noc/Compat.h"
#include "noc/Sketch.h"

// Population is only ever constructed once (held via a pointer in the main
// sketch, like the Mover* pattern in the worked example), so it's safe for
// it to hold a Sketch& reference member.
class Population {
public:
    float mutationRate;                            // Mutation rate
    std::vector<std::unique_ptr<Face>> population;  // array to hold the current population
    std::vector<Face*> matingPool;                  // "mating pool" (non-owning aliases into population)
    int generations = 0;                            // Number of generations

    // Create the population
    Population(Sketch& p, float m, int num) : mutationRate(m), p(p) {
        for (int i = 0; i < num; i++) {
            population.push_back(std::make_unique<Face>(p, DNA(), 50.0f + i * 75.0f, 60.0f));
        }
    }

    // Display all faces
    void display() {
        for (auto& f : population) {
            f->display();
        }
    }

    // Are we rolling over any of the faces?
    void rollover(int mx, int my) {
        for (auto& f : population) {
            f->rollover(mx, my);
        }
    }

    // Generate a mating pool
    void selection() {
        // Clear the vector
        matingPool.clear();

        // Calculate total fitness of whole population
        float maxFitness = getMaxFitness();

        // Calculate fitness for each member of the population (scaled to value between 0 and 1)
        // Based on fitness, each member will get added to the mating pool a certain number of times
        // A higher fitness = more entries to mating pool = more likely to be picked as a parent
        // A lower fitness = fewer entries to mating pool = less likely to be picked as a parent
        for (auto& f : population) {
            float fitnessNormal = map(f->getFitness(), 0, maxFitness, 0, 1);
            int n = (int)(fitnessNormal * 100);  // Arbitrary multiplier
            for (int j = 0; j < n; j++) {
                matingPool.push_back(f.get());
            }
        }
    }

    // Making the next generation
    void reproduction() {
        // Refill the population with children from the mating pool
        for (size_t i = 0; i < population.size(); i++) {
            // Sping the wheel of fortune to pick two parents
            int m = (int)random((float)matingPool.size());
            int d = (int)random((float)matingPool.size());
            // Pick two parents
            Face* mom = matingPool[m];
            Face* dad = matingPool[d];
            // Get their genes
            const DNA& momgenes = mom->getDNA();
            const DNA& dadgenes = dad->getDNA();
            // Mate their genes
            DNA child = momgenes.crossover(dadgenes);
            // Mutate their genes
            child.mutate(mutationRate);
            // Fill the new population with the new child
            population[i] = std::make_unique<Face>(p, child, 50.0f + i * 75.0f, 60.0f);
        }
        generations++;
    }

    int getGenerations() const { return generations; }

    // Find highest fintess for the population
    float getMaxFitness() {
        float record = 0;
        for (auto& f : population) {
            if (f->getFitness() > record) {
                record = f->getFitness();
            }
        }
        return record;
    }

private:
    Sketch& p;
};
