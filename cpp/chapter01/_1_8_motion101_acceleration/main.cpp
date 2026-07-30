// The Nature of Code
// Daniel Shiffman
// Draft book

// Example 1-8: Motion 101 Acceleration

#include "noc/Sketch.h"
#include "Mover.h"

class Motion101AccelerationSketch : public Sketch {
public:
    Mover* mover = nullptr;

    void setup() override {
        size(800, 200);
        smooth();
        mover = new Mover(*this);
    }

    void draw() override {
        background(255);

        mover->update();
        mover->checkEdges();
        mover->display();
    }
};

int main() {
    Motion101AccelerationSketch sketch;
    sketch.run(800, 200, "Example 1-8: Motion 101 Acceleration");
    return 0;
}
