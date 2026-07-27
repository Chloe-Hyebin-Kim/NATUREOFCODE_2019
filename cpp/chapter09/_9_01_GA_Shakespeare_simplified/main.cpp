// The Nature of Code
// Daniel Shiffman

// Genetic Algorithm, Evolving Shakespeare
// Daniel Shiffman <http://www.shiffman.net>

// Demonstration of using a genetic algorithm to perform a search

// setup()
//  # Step 1: The Population
//    # Create an empty population (an array or ArrayList)
//    # Fill it with DNA encoded objects (pick random values to start)

// draw()
//  # Step 1: Selection
//    # Create an empty mating pool (an empty ArrayList)
//    # For every member of the population, evaluate its fitness based on some criteria / function,
//      and add it to the mating pool in a manner consistant with its fitness, i.e. the more fit it
//      is the more times it appears in the mating pool, in order to be more likely picked for reproduction.

//  # Step 2: Reproduction Create a new empty population
//    # Fill the new population by executing the following steps:
//       1. Pick two "parent" objects from the mating pool.
//       2. Crossover -- create a "child" object by mating these two parents.
//       3. Mutation -- mutate the child's DNA based on a given probability.
//       4. Add the child object to the new population.
//    # Replace the old population with the new population
//
//   # Rinse and repeat

#include <string>
#include <vector>

#include "DNA.h"
#include "noc/Sketch.h"

class GAShakespeareSimplifiedSketch : public Sketch {
public:
    float mutationRate = 0.01f;  // Mutation rate
    int totalPopulation = 150;   // Total Population

    std::vector<DNA> population;  // Array to hold the current population
    std::vector<DNA> matingPool;  // Vector which we will use for our "mating pool"
    std::string target;           // Target phrase

    void setup() override {
        size(800, 200);
        target = "To be or not to be.";

        population.clear();
        for (int i = 0; i < totalPopulation; i++) {
            population.emplace_back((int)target.length());
        }

        // f = createFont("Courier",12,true); -- fonts aren't backed by the
        // shim; text() falls back to SFML's default font.
    }

    void draw() override {
        for (size_t i = 0; i < population.size(); i++) {
            population[i].calcFitness(target);
        }

        matingPool.clear();  // Vector which we will use for our "mating pool"

        for (size_t i = 0; i < population.size(); i++) {
            int nnnn = (int)(population[i].fitness * 100);  // Arbitrary multiplier, we can also use monte carlo method
            for (int j = 0; j < nnnn; j++) {                // and pick two random numbers
                matingPool.push_back(population[i]);
            }
        }

        for (size_t i = 0; i < population.size(); i++) {
            int a = (int)random((float)matingPool.size());
            int b = (int)random((float)matingPool.size());
            DNA& partnerA = matingPool[a];
            DNA& partnerB = matingPool[b];
            DNA child = partnerA.crossover(partnerB);
            child.mutate(mutationRate);
            population[i] = child;
        }

        background(255);
        fill(0);
        std::string everything;
        for (size_t i = 0; i < population.size(); i++) {
            everything += population[i].getPhrase() + "    ";
        }
        textSize(12);
        // Original: text(everything,10,10,width,height) -- wrapped text
        // boxes aren't implemented in the shim, so we draw a single line.
        text(everything, 10, 10);
    }
};

int main() {
    GAShakespeareSimplifiedSketch sketch;
    sketch.run(800, 200, "Example 9-1: Genetic Algorithm, Evolving Shakespeare (simplified)");
    return 0;
}
