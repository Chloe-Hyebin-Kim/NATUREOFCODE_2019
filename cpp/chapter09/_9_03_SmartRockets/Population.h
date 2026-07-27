#pragma once

// Pathfinding w/ Genetic Algorithms
// Daniel Shiffman <http://www.shiffman.net>

// A class to describe a population of "creatures"

#include <memory>
#include <vector>

#include "DNA.h"
#include "Obstacle.h"
#include "Rocket.h"
#include "noc/Compat.h"
#include "noc/PVector.h"
#include "noc/Sketch.h"

// Population is only ever constructed once (held via a pointer in the main
// sketch, like the Mover* pattern in the worked example), so it's safe for
// it to hold Sketch&/Obstacle& reference members.
class Population {
public:
    float mutationRate;                              // Mutation rate
    std::vector<std::unique_ptr<Rocket>> population;  // Array to hold the current population
    std::vector<Rocket*> matingPool;                  // "mating pool" (non-owning aliases into population)
    int generations = 0;                              // Number of generations

    // Initialize the population
    Population(Sketch& p, Obstacle& target, int lifetime, float m, int num)
        : mutationRate(m), p(p), target(target), lifetime(lifetime) {
        // make a new set of creatures
        for (int i = 0; i < num; i++) {
            PVector location(p.width / 2.0f, p.height + 20.0f);
            population.push_back(std::make_unique<Rocket>(p, target, location, DNA(lifetime), num));
        }
    }

    void live(std::vector<Obstacle>& os) {
        // For every creature
        for (auto& r : population) {
            // If it finishes, mark it down as done!
            r->checkTarget();
            r->run(os);
        }
    }

    // Did anything finish?
    bool targetReached() {
        for (auto& r : population) {
            if (r->hitTarget) return true;
        }
        return false;
    }

    // Calculate fitness for each creature
    void fitness() {
        for (auto& r : population) {
            r->calcFitness();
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
        for (auto& r : population) {
            float fitnessNormal = map(r->getFitness(), 0, maxFitness, 0, 1);
            int n = (int)(fitnessNormal * 100);  // Arbitrary multiplier
            for (int j = 0; j < n; j++) {
                matingPool.push_back(r.get());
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
            Rocket* mom = matingPool[m];
            Rocket* dad = matingPool[d];
            // Get their genes
            const DNA& momgenes = mom->getDNA();
            const DNA& dadgenes = dad->getDNA();
            // Mate their genes
            DNA child = momgenes.crossover(dadgenes);
            // Mutate their genes
            child.mutate(mutationRate);
            // Fill the new population with the new child
            PVector location(p.width / 2.0f, p.height + 20.0f);
            population[i] = std::make_unique<Rocket>(p, target, location, child, (int)population.size());
        }
        generations++;
    }

    int getGenerations() const { return generations; }

    // Find highest fintess for the population
    float getMaxFitness() {
        float record = 0;
        for (auto& r : population) {
            if (r->getFitness() > record) {
                record = r->getFitness();
            }
        }
        return record;
    }

private:
    Sketch& p;
    Obstacle& target;
    int lifetime;
};
