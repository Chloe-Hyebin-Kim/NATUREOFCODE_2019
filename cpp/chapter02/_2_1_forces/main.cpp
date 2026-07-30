// The Nature of Code
// Daniel Shiffman

// Example 2-1: Forces

#include "noc/Sketch.h"
#include "Mover.h"

class ForcesSketch : public Sketch {
public:
    Mover* m = nullptr;

    void setup() override {
        size(800, 200);
        smooth();
        m = new Mover(*this);
    }

    void draw() override {
        background(255);

        PVector wind = PVector(0.01f, 0);
        PVector gravity = PVector(0, 0.1f);
        m->applyForce(wind);
        m->applyForce(gravity);

        m->update();
        m->display();
        m->checkEdges();
    }
};

int main() {
    ForcesSketch sketch;
    sketch.run(800, 200, "Example 2-1: Forces");
    return 0;
}
