// The Nature of Code
// Daniel Shiffman

// Example 2-6: Attraction

#include "noc/Sketch.h"
#include "Mover.h"
#include "Attractor.h"

class AttractionSketch : public Sketch {
public:
    Mover* m = nullptr;
    Attractor* a = nullptr;

    void setup() override {
        size(800, 200);
        smooth();
        m = new Mover(*this);
        a = new Attractor(*this);
    }

    void draw() override {
        background(255);

        PVector force = a->attract(*m);
        m->applyForce(force);
        m->update();

        a->drag();
        a->hover(static_cast<int>(mouseX), static_cast<int>(mouseY));

        a->display();
        m->display();
    }

    void mousePressed() override {
        a->clicked(static_cast<int>(mouseX), static_cast<int>(mouseY));
    }

    void mouseReleased() override {
        a->stopDragging();
    }
};

int main() {
    AttractionSketch sketch;
    sketch.run(800, 200, "Example 2-6: Attraction");
    return 0;
}
