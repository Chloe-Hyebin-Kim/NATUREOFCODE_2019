// The Nature of Code
// Daniel Shiffman

// Example: Forces Attract/Repel

#include "noc/Sketch.h"
#include "Mover.h"
#include "Attractor.h"
#include <vector>

float g = 1;

class ForcesAttractRepelSketch : public Sketch {
public:
    std::vector<Mover*> movers;
    Attractor* a = nullptr;

    void setup() override {
        size(800, 200);
        smooth();
        a = new Attractor(*this);
        movers.resize(20);
        for (int i = 0; i < static_cast<int>(movers.size()); i++) {
            movers[i] = new Mover(*this, random(4, 12), random(width), random(height));
        }
    }

    void draw() override {
        background(255);

        a->display();

        for (int i = 0; i < static_cast<int>(movers.size()); i++) {
            for (int j = 0; j < static_cast<int>(movers.size()); j++) {
                if (i != j) {
                    PVector force = movers[j]->repel(*movers[i]);
                    movers[i]->applyForce(force);
                }
            }

            PVector force = a->attract(*movers[i]);
            movers[i]->applyForce(force);
            movers[i]->update();
            movers[i]->display();
        }
    }
};

int main() {
    ForcesAttractRepelSketch sketch;
    sketch.run(800, 200, "Example: Forces Attract/Repel");
    return 0;
}
