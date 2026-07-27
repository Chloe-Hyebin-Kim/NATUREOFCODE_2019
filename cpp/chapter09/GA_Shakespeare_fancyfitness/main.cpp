// The Nature of Code
// Daniel Shiffman

// Genetic Algorithm, Evolving Shakespeare
// Daniel Shiffman <http://www.shiffman.net>

// Demonstration of using a genetic algorithm to perform a search

// setup()
//  # Step 1: The populationation
//    # Create an empty populationation (an array or ArrayList)
//    # Fill it with DNA encoded objects (pick random values to start)

// draw()
//  # Step 1: Selection
//    # Create an empty mating pool (an empty ArrayList)
//    # For every member of the populationation, evaluate its fitness based on some criteria / function,
//      and add it to the mating pool in a manner consistant with its fitness, i.e. the more fit it
//      is the more times it appears in the mating pool, in order to be more likely picked for reproduction.

//  # Step 2: Reproduction Create a new empty populationation
//    # Fill the new populationation by executing the following steps:
//       1. Pick two "parent" objects from the mating pool.
//       2. Crossover -- create a "child" object by mating these two parents.
//       3. Mutation -- mutate the child's DNA based on a given probability.
//       4. Add the child object to the new populationation.
//    # Replace the old populationation with the new populationation
//
//   # Rinse and repeat

#include <string>

#include "Population.h"
#include "noc/Sketch.h"

class GAShakespeareFancyFitnessSketch : public Sketch {
public:
    std::string target;
    int popmax;
    float mutationRate;
    Population* population = nullptr;

    void setup() override {
        size(600, 200);
        // f = createFont("Courier", 32, true); -- fonts aren't backed by the shim
        target = "To be or not to be.";
        popmax = 150;
        mutationRate = 0.01f;

        // Create a populationation with a target phrase, mutation rate, and populationation max
        population = new Population(target, mutationRate, popmax);
    }

    void draw() override {
        // Generate mating pool
        population->naturalSelection();
        // Create next generation
        population->generate();
        // Calculate fitness
        population->calcFitness();
        displayInfo();

        // If we found the target phrase, stop
        if (population->isFinished()) {
            // println(millis()/1000.0); -- millis() isn't implemented in the shim
            noLoop();
        }
    }

    void displayInfo() {
        background(255);
        // Display current status of populationation
        std::string answer = population->getBest();
        textAlign(LEFT);
        fill(0);

        textSize(16);
        text("Best phrase:", 20, 30);
        textSize(32);
        text(answer, 20, 75);

        textSize(12);
        text("total generations: " + std::to_string(population->getGenerations()), 20, 140);
        text("average fitness: " + std::to_string(population->getAverageFitness()), 20, 155);
        text("total populationation: " + std::to_string(popmax), 20, 170);
        text("mutation rate: " + std::to_string((int)(mutationRate * 100)) + "%", 20, 185);

        textSize(10);
        text("All phrases:\n" + population->allPhrases(), 450, 10);
    }
};

int main() {
    GAShakespeareFancyFitnessSketch sketch;
    sketch.run(600, 200, "Genetic Algorithm, Evolving Shakespeare (fancy fitness)");
    return 0;
}
