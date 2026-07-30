// The Nature of Code
// Daniel Shiffman

// Example: Forces Many Mutual Boundaries

#include "noc/Sketch.h"
#include "Mover.h"
#include <vector>

float g = 0.4f;

class ForcesManyMutualBoundariesSketch : public Sketch {
public:
    std::vector<Mover*> movers;

    void setup() override {
        size(800, 200);
        smooth();
        movers.resize(20);
        for (int i = 0; i < static_cast<int>(movers.size()); i++) {
            movers[i] = new Mover(*this, random(1, 2), random(width), random(height));
        }
    }

    void draw() override {
        background(255);

        for (int i = 0; i < static_cast<int>(movers.size()); i++) {
            for (int j = 0; j < static_cast<int>(movers.size()); j++) {
                if (i != j) {
                    PVector force = movers[j]->attract(*movers[i]);
                    movers[i]->applyForce(force);
                }
            }

            movers[i]->boundaries();

            movers[i]->update();
            movers[i]->display();
        }
    }
};

int main() {
    ForcesManyMutualBoundariesSketch sketch;
    sketch.run(800, 200, "Example: Forces Many Mutual Boundaries");
    return 0;
}
