// The Nature of Code
// Daniel Shiffman

// Pathfinding Flowfield w/ Genetic Algorithms
// Daniel Shiffman <http://www.shiffman.net>

// This example produces an obstacle course with a start and finish
// Virtual "creatures" are rewarded for making it closer to the finish

// Each creature's DNA is a "flowfield" of PVectors that
// determine steering vectors for each cell on the screen

#include <vector>

#include "Obstacle.h"
#include "Population.h"
#include "noc/Sketch.h"

class EvolveFlowFieldSketch : public Sketch {
public:
    int gridscale = 24;  // Scale of grid is 1/24 of screen size

    // DNA needs one vector for every spot on the grid
    // (it's like a pixel array, but with vectors instead of colors)
    int dnasize;

    int lifetime;  // How long should each generation live

    // Global maxforce and maxspeed (hmmm, could make this part of DNA??)
    float maxspeed = 4.0f;
    float maxforce = 1.0f;

    Population* population = nullptr;  // Population
    int lifecycle;                     // Timer for cycle of generation
    int recordtime;                    // Fastest time to target
    Obstacle target;                   // Target location
    Obstacle start;                    // Start location
    int diam = 24;                     // Size of target

    std::vector<Obstacle> obstacles;  // a vector to keep track of all the obstacles!

    void setup() override {
        size(640, 480);
        smooth();

        dnasize = (width / gridscale) * (height / gridscale);
        lifetime = width / 2;

        // Initialize variables
        lifecycle = 0;
        recordtime = lifetime;
        target = Obstacle((float)(width - diam - diam / 2), height / 2.0f - diam / 2.0f, (float)diam, (float)diam);
        start = Obstacle(diam / 2.0f, height / 2.0f - diam / 2.0f, (float)diam, (float)diam);

        // Create a population with a mutation rate, and population max
        int popmax = 1000;
        float mutationRate = 0.05f;
        population = new Population(*this, target, start, dnasize, gridscale, maxforce, maxspeed, diam, mutationRate,
                                     popmax);

        // Create the obstacle course
        obstacles.clear();
        obstacles.push_back(Obstacle(width / 4.0f, 40, 10, (float)(height - 80)));
        obstacles.push_back(Obstacle(width / 2.0f, 0, 10, height / 2.0f - 10));
        obstacles.push_back(Obstacle(width / 2.0f, height - height / 2.0f + 10, 10, height / 2.0f - 10));
        obstacles.push_back(Obstacle(2.0f * width / 3.0f, height / 2.0f - height / 8.0f, 10, height / 4.0f));
    }

    void draw() override {
        background(255);

        // Draw the start and target locations
        start.display(*this);
        target.display(*this);

        // Draw the obstacles
        for (auto& obs : obstacles) {
            obs.display(*this);
        }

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
            population->calcFitness();
            population->naturalSelection();
            population->generate();
        }

        // Display some info
        textAlign(RIGHT);
        fill(0);
        text("Generation #:" + std::to_string(population->getGenerations()), width - 10, 18);
        text("Cycles left:" + std::to_string((lifetime - lifecycle) / 10), width - 10, 36);
        text("Record cycles: " + std::to_string(recordtime), width - 10, 54);
    }

    // Move the target if the mouse is pressed
    // System will adapt to new target
    void mousePressed() override {
        target = Obstacle(mouseX, mouseY, (float)diam, (float)diam);
        recordtime = lifetime;
    }
};

int main() {
    EvolveFlowFieldSketch sketch;
    sketch.run(640, 480, "Pathfinding Flowfield w/ Genetic Algorithms");
    return 0;
}
