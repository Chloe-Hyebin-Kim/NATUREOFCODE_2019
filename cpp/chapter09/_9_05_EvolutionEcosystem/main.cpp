// The Nature of Code
// Daniel Shiffman

// Evolution EcoSystem
// Daniel Shiffman <http://www.shiffman.net>
// The Nature of Code

// A World of creatures that eat food
// The more they eat, the longer they survive
// The longer they survive, the more likely they are to reproduce
// The bigger they are, the easier it is to land on food
// The bigger they are, the slower they are to find food
// When the creatures die, food is left behind

#include "World.h"
#include "noc/Sketch.h"

class EvolutionEcosystemSketch : public Sketch {
public:
    World* world = nullptr;

    void setup() override {
        size(800, 200);
        // World starts with 20 creatures
        // and 20 pieces of food
        world = new World(*this, 20);
        smooth();
    }

    void draw() override {
        background(255);
        world->run();
    }

    // We can add a creature manually if we so desire
    void mousePressed() override {
        world->born(mouseX, mouseY);
    }
};

int main() {
    EvolutionEcosystemSketch sketch;
    sketch.run(800, 200, "Example 9-5: Evolution Ecosystem");
    return 0;
}
