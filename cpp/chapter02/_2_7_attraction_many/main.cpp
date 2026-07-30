// The Nature of Code
// Daniel Shiffman

// Example 2-7: Attraction Many

#include "noc/Sketch.h"
#include "Mover.h"
#include "Attractor.h"
#include <vector>

class AttractionManySketch : public Sketch {
public:
    std::vector<Mover*> movers;
    Attractor* a = nullptr;

    void setup() override {
        size(800, 200);
        smooth();
        movers.resize(10);
        for (int i = 0; i < static_cast<int>(movers.size()); i++) {
            movers[i] = new Mover(*this, random(0.1f, 2), random(width), random(height));
        }
        a = new Attractor(*this);
    }

    void draw() override {
        background(255);

        a->display();
        a->drag();
        a->hover(static_cast<int>(mouseX), static_cast<int>(mouseY));

        for (int i = 0; i < static_cast<int>(movers.size()); i++) {
            PVector force = a->attract(*movers[i]);
            movers[i]->applyForce(force);

            movers[i]->update();
            movers[i]->display();
        }
    }

    void mousePressed() override {
        a->clicked(static_cast<int>(mouseX), static_cast<int>(mouseY));
    }

    void mouseReleased() override {
        a->stopDragging();
    }
};

int main() {
    AttractionManySketch sketch;
    sketch.run(800, 200, "Example 2-7: Attraction Many");
    return 0;
}
