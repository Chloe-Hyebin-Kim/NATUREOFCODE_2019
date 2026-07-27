// Daniel Shiffman
// The Nature of Code
// http://www.shiffman.net/

#include "noc/Sketch.h"
#include "Walker.h"

class RandomWalkTraditionalSketch : public Sketch {
public:
    Walker* w = nullptr;

    void setup() override {
        size(800, 200);
        // Create a walker object
        w = new Walker(*this);
        background(255);
    }

    void draw() override {
        // Run the walker object
        w->step();
        w->render();
    }
};

int main() {
    RandomWalkTraditionalSketch sketch;
    sketch.run(800, 200, "Random Walk Traditional");
    return 0;
}
