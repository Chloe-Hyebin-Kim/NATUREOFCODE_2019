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
//
// `dnasize`, `gridscale`, `maxforce`, `maxspeed`, and `diam` are sketch-level
// globals in the original .pde; they're passed in via the constructor here
// since Population has no implicit access to the enclosing sketch's fields.
class Population {
public:
    float mutationRate;                              // Mutation rate
    std::vector<std::unique_ptr<Rocket>> population;  // Array to hold the current population
    std::vector<Rocket*> darwin;                      // "mating pool" (non-owning aliases into population)
    int generations = 0;                              // Number of generations

    int order;  // Keep track of the order of creature's finishing the maze

    // Initialize the population
    Population(Sketch& p, Obstacle& target, Obstacle& start, int dnasize, int gridscale, float maxforce,
               float maxspeed, int diam, float m, int num)
        : mutationRate(m),
          p(p),
          target(target),
          start(start),
          dnasize(dnasize),
          gridscale(gridscale),
          maxforce(maxforce),
          maxspeed(maxspeed),
          diam(diam) {
        // make a new set of creatures
        for (int i = 0; i < num; i++) {
            PVector location(start.location.x + start.w / 2, start.location.y + start.h / 2);
            population.push_back(
                std::make_unique<Rocket>(p, target, gridscale, maxforce, maxspeed, diam, location, DNA(dnasize)));
        }
        order = 1;  // The first one to finish will be #1
    }

    void live(std::vector<Obstacle>& o) {
        // For every creature
        for (auto& r : population) {
            // If it finishes, mark it down as done!
            if ((r->finished()) && (!r->isStopped())) {
                r->setFinish(order);
                order++;
            }
            // Run it
            r->run(o);
        }
    }

    // Did anything finish?
    bool targetReached() {
        for (auto& r : population) {
            if (r->finished()) return true;
        }
        return false;
    }

    // Calculate fitness for each creature
    void calcFitness() {
        for (auto& r : population) {
            r->calcFitness();
        }
        order = 1;  // Hmmm, awkward place for this, we have to reset this for the next generation
    }

    // Generate a mating pool
    void naturalSelection() {
        // Clear the vector
        darwin.clear();

        // Calculate total fitness of whole population
        float totalFitness = getTotalFitness();

        // Calculate normalized fitness for each member of the population
        // Based on normalized fitness, each member will get added to the mating pool a certain number of times a la roulette wheel
        // A higher fitness = more entries to mating pool = more likely to be picked as a parent
        // A lower fitness = fewer entries to mating pool = less likely to be picked as a parent
        for (auto& r : population) {
            float fitnessNormal = r->getFitness() / totalFitness;
            int n = (int)(fitnessNormal * 50000);  // Arbitrary multiplier, consider mapping fix
            for (int j = 0; j < n; j++) {
                darwin.push_back(r.get());
            }
        }
    }

    // Making the next generation
    void generate() {
        // Refill the population with children from the mating pool
        for (size_t i = 0; i < population.size(); i++) {
            int m = (int)random((float)darwin.size());
            int d = (int)random((float)darwin.size());
            // Pick two parents
            Rocket* mom = darwin[m];
            Rocket* dad = darwin[d];
            // Get their genes
            const DNA& momgenes = mom->getDNA();
            const DNA& dadgenes = dad->getDNA();
            // Mate their genes
            DNA child = momgenes.crossover(dadgenes);
            // Mutate their genes
            child.mutate(mutationRate);
            // Fill the new population with the new child
            PVector location(start.location.x + start.w / 2, start.location.y + start.h / 2);
            population[i] =
                std::make_unique<Rocket>(p, target, gridscale, maxforce, maxspeed, diam, location, child);
        }
        generations++;
    }

    int getGenerations() const { return generations; }

    // compute total fitness for the population
    float getTotalFitness() {
        float total = 0;
        for (auto& r : population) {
            total += r->getFitness();
        }
        return total;
    }

private:
    Sketch& p;
    Obstacle& target;
    Obstacle& start;
    int dnasize;
    int gridscale;
    float maxforce;
    float maxspeed;
    int diam;
};
