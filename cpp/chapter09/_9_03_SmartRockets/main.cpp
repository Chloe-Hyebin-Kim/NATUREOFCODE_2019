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

#include <vector>

#include "Obstacle.h"
#include "Population.h"
#include "noc/Sketch.h"

class SmartRocketsSketch : public Sketch {
public:
    int lifetime;  // How long should each generation live

    Population* population = nullptr;  // Population

    int lifecycle;   // Timer for cycle of generation
    int recordtime;  // Fastest time to target

    Obstacle target{0, 0, 0, 0};  // Target location

    // int diam = 24;          // Size of target

    std::vector<Obstacle> obstacles;  // a vector to keep track of all the obstacles!

    void setup() override {
        size(800, 200);
        smooth();

        // The number of cycles we will allow a generation to live
        lifetime = 300;

        // Initialize variables
        lifecycle = 0;
        recordtime = lifetime;

        target = Obstacle(width / 2.0f - 12, 24, 24, 24);

        // Create a population with a mutation rate, and population max
        float mutationRate = 0.01f;
        population = new Population(*this, target, lifetime, mutationRate, 50);

        // Create the obstacle course
        obstacles.clear();
        obstacles.push_back(Obstacle(300, height / 2.0f, width - 600, 10));
    }

    void draw() override {
        background(255);

        // Draw the start and target locations
        target.display(*this);

        // If the generation hasn't ended yet
        if (lifecycle < lifetime) {
            population->live(obstacles);
            if ((population->targetReached()) && (lifecycle < recordtime)) {
                recordtime = lifecycle;
            }
            lifecycle++;
            // Otherwise a new generation
        } else {
            lifecycle = 0;
            population->fitness();
            population->selection();
            population->reproduction();
        }

        // Draw the obstacles
        for (auto& obs : obstacles) {
            obs.display(*this);
        }

        // Display some info
        fill(0);
        text("Generation #: " + std::to_string(population->getGenerations()), 10, 18);
        text("Cycles left: " + std::to_string(lifetime - lifecycle), 10, 36);
        text("Record cycles: " + std::to_string(recordtime), 10, 54);
    }

    // Move the target if the mouse is pressed
    // System will adapt to new target
    void mousePressed() override {
        target.location.x = mouseX;
        target.location.y = mouseY;
        recordtime = lifetime;
    }
};

int main() {
    SmartRocketsSketch sketch;
    sketch.run(800, 200, "Example 9-3: Smart Rockets");
    return 0;
}
