#pragma once

// Genetic Algorithm, Evolving Shakespeare
// Daniel Shiffman <http://www.shiffman.net>

// A class to describe a population of virtual organisms
// In this case, each organism is just an instance of a DNA object

#include <algorithm>
#include <cmath>
#include <string>
#include <vector>

#include "DNA.h"
#include "noc/Compat.h"

class Population {
public:
    float mutationRate;           // Mutation rate
    std::vector<DNA> population;  // Array to hold the current population
    std::vector<DNA> matingPool;  // Vector which we will use for our "mating pool"
    std::string target;           // Target phrase
    int generations = 0;          // Number of generations
    bool finished = false;        // Are we finished evolving?
    int perfectScore;

    Population(const std::string& p, float m, int num) : mutationRate(m), target(p) {
        population.clear();
        for (int i = 0; i < num; i++) {
            population.emplace_back((int)target.length());
        }
        calcFitness();
        matingPool.clear();
        finished = false;
        generations = 0;

        perfectScore = (int)std::pow(2.0f, (float)target.length());
    }

    // Fill our fitness array with a value for every member of the population
    void calcFitness() {
        for (size_t i = 0; i < population.size(); i++) {
            population[i].calcFitness(target);
        }
    }

    // Generate a mating pool
    void naturalSelection() {
        // Clear the vector
        matingPool.clear();

        float maxFitness = 0;
        for (size_t i = 0; i < population.size(); i++) {
            if (population[i].fitness > maxFitness) {
                maxFitness = population[i].fitness;
            }
        }

        // Based on fitness, each member will get added to the mating pool a certain number of times
        // a higher fitness = more entries to mating pool = more likely to be picked as a parent
        // a lower fitness = fewer entries to mating pool = less likely to be picked as a parent
        for (size_t i = 0; i < population.size(); i++) {
            float fitness = map(population[i].fitness, 0, maxFitness, 0, 1);
            int n = (int)(fitness * 100);  // Arbitrary multiplier, we can also use monte carlo method
            for (int j = 0; j < n; j++) {  // and pick two random numbers
                matingPool.push_back(population[i]);
            }
        }
    }

    // Create a new generation
    void generate() {
        // Refill the population with children from the mating pool
        for (size_t i = 0; i < population.size(); i++) {
            int a = (int)random((float)matingPool.size());
            int b = (int)random((float)matingPool.size());
            DNA& partnerA = matingPool[a];
            DNA& partnerB = matingPool[b];
            DNA child = partnerA.crossover(partnerB);
            child.mutate(mutationRate);
            population[i] = child;
        }
        generations++;
    }

    // Compute the current "most fit" member of the population
    std::string getBest() {
        float worldrecord = 0.0f;
        size_t index = 0;
        for (size_t i = 0; i < population.size(); i++) {
            if (population[i].fitness > worldrecord) {
                index = i;
                worldrecord = population[i].fitness;
            }
        }

        if (worldrecord == perfectScore) finished = true;
        return population[index].getPhrase();
    }

    // Renamed from the original `finished()` to `isFinished()` because C++
    // cannot have a member function and a member field share the same name.
    bool isFinished() {
        return finished;
    }

    int getGenerations() {
        return generations;
    }

    // Compute average fitness for the population
    float getAverageFitness() {
        float total = 0;
        for (size_t i = 0; i < population.size(); i++) {
            total += population[i].fitness;
        }
        return total / (float)population.size();
    }

    std::string allPhrases() {
        std::string everything;

        int displayLimit = std::min((int)population.size(), 50);

        for (int i = 0; i < displayLimit; i++) {
            everything += population[i].getPhrase() + "\n";
        }
        return everything;
    }
};
