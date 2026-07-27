// The Nature of Code
// Daniel Shiffman

// Smart Rockets w/ Genetic Algorithms
// Daniel Shiffman <http://www.shiffman.net>

// Each Rocket's DNA is an array of PVectors
// Each PVector acts as a force for each frame of animation
// Imagine an booster on the end of the rocket that can point in any direction
// and fire at any strength every frame

// The Rocket's fitness is a function of how close it gets to the target as well as how fast it gets there

// This example is inspired by Jer Thorp's Smart Rockets
// http://www.blprnt.com/smartrockets/

#include "Population.h"
#include "noc/Sketch.h"

class SmartRocketsSuperbasicSketch : public Sketch {
public:
    int lifetime;  // How long should each generation live

    Population* population = nullptr;  // Population

    int lifeCounter;  // Timer for cycle of generation

    PVector target;  // Target location

    void setup() override {
        size(800, 200);
        smooth();

        // The number of cycles we will allow a generation to live
        lifetime = 200;

        // Initialize variables
        lifeCounter = 0;

        target = PVector(width / 2.0f, 24);

        // Create a population with a mutation rate, and population max
        float mutationRate = 0.01f;
        population = new Population(*this, target, lifetime, mutationRate, 50);
    }

    void draw() override {
        background(255);

        // Draw the start and target locations
        fill(0);
        ellipse(target.x, target.y, 24, 24);

        // If the generation hasn't ended yet
        if (lifeCounter < lifetime) {
            population->live();
            lifeCounter++;
            // Otherwise a new generation
        } else {
            lifeCounter = 0;
            population->fitness();
            population->selection();
            population->reproduction();
        }

        // Display some info
        fill(0);
        text("Generation #: " + std::to_string(population->getGenerations()), 10, 18);
        text("Cycles left: " + std::to_string(lifetime - lifeCounter), 10, 36);
    }

    // Move the target if the mouse is pressed
    // System will adapt to new target
    void mousePressed() override {
        target.x = mouseX;
        target.y = mouseY;
    }
};

int main() {
    SmartRocketsSuperbasicSketch sketch;
    sketch.run(800, 200, "Example 9-2: Smart Rockets (super basic)");
    return 0;
}
