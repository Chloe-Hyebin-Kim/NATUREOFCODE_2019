// The Nature of Code
// Daniel Shiffman

// Example 2-8: Mutual Attraction

#include "noc/Sketch.h"
#include "Mover.h"
#include <vector>

float g = 0.4f;

class MutualAttractionSketch : public Sketch {
public:
    std::vector<Mover*> movers;

    void setup() override {
        size(800, 200);
        smooth();
        movers.resize(20);
        for (int i = 0; i < static_cast<int>(movers.size()); i++) {
            movers[i] = new Mover(*this, random(0.1f, 2), random(width), random(height));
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

            movers[i]->update();
            movers[i]->display();
        }
    }
};

int main() {
    MutualAttractionSketch sketch;
    sketch.run(800, 200, "Example 2-8: Mutual Attraction");
    return 0;
}
