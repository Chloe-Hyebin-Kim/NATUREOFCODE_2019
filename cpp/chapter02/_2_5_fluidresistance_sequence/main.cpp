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

class FluidResistanceSequenceSketch : public Sketch {
public:
    // Five moving bodies
    std::vector<Mover*> movers;

    // Liquid
    Liquid* liquid = nullptr;

    void setup() override {
        size(450, 450);
        smooth();
        randomSeed(1);
        movers.resize(5);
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

        fill(255);
        //text("click mouse to reset",10,30);

        // saveFrame("ch2_05_####.png") is not backed by the shim (no
        // frame-capture support); the original recorded a PNG every 20
        // frames here. Omitted -- see cpp/CONVERSION_GUIDE.md.
        // if (frameCount % 20 == 0) saveFrame("ch2_05_####.png");
    }

    void mousePressed() override {
        reset();
    }

    // Restart all the Mover objects randomly
    void reset() {
        for (int i = 0; i < static_cast<int>(movers.size()); i++) {
            delete movers[i];
            movers[i] = new Mover(*this, random(0.5f * 2.25f, 3 * 2.25f), 20 * 2.25f + i * 40 * 2.25f, 0);
        }
    }
};

int main() {
    FluidResistanceSequenceSketch sketch;
    sketch.run(450, 450, "Example 2-5: Fluid Resistance Sequence");
    return 0;
}
