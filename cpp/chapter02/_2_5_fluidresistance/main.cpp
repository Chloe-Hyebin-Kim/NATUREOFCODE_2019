/**
 * Forces (Gravity and Fluid Resistence) with Vectors
 * by Daniel Shiffman.
 *
 * Demonstration of multiple force acting on bodies (Mover class)
 * Bodies experience gravity continuously
 * Bodies experience fluid resistance when in "water"
 */

#include "noc/Sketch.h"
#include "Mover.h"
#include "Liquid.h"
#include <vector>

class FluidResistanceSketch : public Sketch {
public:
    // Five moving bodies
    std::vector<Mover*> movers;

    // Liquid
    Liquid* liquid = nullptr;

    void setup() override {
        size(800, 200);
        smooth();
        movers.resize(11);
        reset();
        // Create liquid object
        liquid = new Liquid(*this, 0, height / 2, width, height / 2, 0.1f);
    }

    void draw() override {
        background(255);

        // Draw water
        liquid->display();

        for (int i = 0; i < static_cast<int>(movers.size()); i++) {

            // Is the Mover in the liquid?
            if (liquid->contains(*movers[i])) {
                // Calculate drag force
                PVector dragForce = liquid->drag(*movers[i]);
                // Apply drag force to Mover
                movers[i]->applyForce(dragForce);
            }

            // Gravity is scaled by mass here!
            PVector gravity = PVector(0, 0.1f * movers[i]->mass);
            // Apply gravity
            movers[i]->applyForce(gravity);

            // Update and display
            movers[i]->update();
            movers[i]->display();
            movers[i]->checkEdges();
        }

        fill(0);
        text("click mouse to reset", 10, 30);
    }

    void mousePressed() override {
        reset();
    }

    // Restart all the Mover objects randomly
    void reset() {
        for (int i = 0; i < static_cast<int>(movers.size()); i++) {
            delete movers[i];
            movers[i] = new Mover(*this, random(0.5f, 3), 40 + i * 70, 0);
        }
    }
};

int main() {
    FluidResistanceSketch sketch;
    sketch.run(800, 200, "Example 2-5: Fluid Resistance");
    return 0;
}
