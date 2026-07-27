// The Nature of Code
// Daniel Shiffman

// Example 2-3: Forces Many Real Gravity

#include "noc/Sketch.h"
#include "Mover.h"
#include <vector>

class ForcesManyRealGravitySketch : public Sketch {
public:
    std::vector<Mover*> movers;

    void setup() override {
        size(800, 200);
        smooth();
        movers.resize(20);
        for (int i = 0; i < static_cast<int>(movers.size()); i++) {
            movers[i] = new Mover(*this, random(1, 4), 0, 0);
        }
    }

    void draw() override {
        background(255);

        for (int i = 0; i < static_cast<int>(movers.size()); i++) {

            PVector wind = PVector(0.01f, 0);
            PVector gravity = PVector(0, 0.1f * movers[i]->mass);

            movers[i]->applyForce(wind);
            movers[i]->applyForce(gravity);

            movers[i]->update();
            movers[i]->display();
            movers[i]->checkEdges();
        }
    }
};

int main() {
    ForcesManyRealGravitySketch sketch;
    sketch.run(800, 200, "Example 2-3: Forces Many Real Gravity");
    return 0;
}
