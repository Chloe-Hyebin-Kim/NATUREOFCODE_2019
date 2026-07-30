// The Nature of Code
// Daniel Shiffman

// Example 2-4: Forces No Friction

#include "noc/Sketch.h"
#include "Mover.h"
#include <vector>

class ForcesNoFrictionSketch : public Sketch {
public:
    std::vector<Mover*> movers;

    void setup() override {
        size(383, 200);
        randomSeed(1);
        smooth();
        movers.resize(5);
        for (int i = 0; i < static_cast<int>(movers.size()); i++) {
            movers[i] = new Mover(*this, random(1, 4), random(width), 0);
        }
    }

    void draw() override {
        background(255);

        for (int i = 0; i < static_cast<int>(movers.size()); i++) {

            PVector wind = PVector(0.01f, 0);
            PVector gravity = PVector(0, 0.1f * movers[i]->mass);

            float c = 0.05f;
            PVector friction = movers[i]->velocity.copy();
            friction.mult(-1);
            friction.normalize();
            friction.mult(c);

            //movers[i]->applyForce(friction);
            movers[i]->applyForce(wind);
            movers[i]->applyForce(gravity);

            movers[i]->update();
            movers[i]->display();
            movers[i]->checkEdges();
        }
    }
};

int main() {
    ForcesNoFrictionSketch sketch;
    sketch.run(383, 200, "Example 2-4: Forces No Friction");
    return 0;
}
