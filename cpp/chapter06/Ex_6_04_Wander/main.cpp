// Wander
// Daniel Shiffman <http://www.shiffman.net>
// The Nature of Code

// Demonstration of Craig Reynolds' "Wandering" behavior
// See: http://www.red3d.com/cwr/

// Click mouse to turn on and off rendering of the wander circle

#include "noc/Sketch.h"
#include "Vehicle.h"

class Ex_6_04_WanderSketch : public Sketch {
public:
    Vehicle* wanderer = nullptr;
    bool debug = true;

    void setup() override {
        size(740, 200);
        wanderer = new Vehicle(*this, width / 2, height / 2);
        smooth();
    }

    void draw() override {
        background(255);
        wanderer->wander(debug);
        wanderer->run();
    }

    void mousePressed() override {
        debug = !debug;
    }
};

int main() {
    Ex_6_04_WanderSketch sketch;
    sketch.run(740, 200, "Ex_6_04_Wander");
    return 0;
}
