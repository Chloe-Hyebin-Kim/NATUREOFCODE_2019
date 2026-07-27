// Noise Walker
// Daniel Shiffman <http://www.shiffman.net>
// The Nature of Code

#include "noc/Sketch.h"
#include "Walker.h"

class NoiseWalkSketch : public Sketch {
public:
    Walker* w = nullptr;

    void setup() override {
        size(800, 200);
        smooth();
        frameRate(30);

        // Create a walker object
        w = new Walker(*this);
    }

    void draw() override {
        background(255);
        // Run the walker object
        w->walk();
        w->display();
    }
};

int main() {
    NoiseWalkSketch sketch;
    sketch.run(800, 200, "Noise Walker");
    return 0;
}
