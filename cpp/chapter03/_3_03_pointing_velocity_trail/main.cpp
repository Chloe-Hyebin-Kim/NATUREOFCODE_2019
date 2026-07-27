#include "noc/Sketch.h"
#include "Mover.h"

class PointingVelocityTrailSketch : public Sketch {
public:
    Mover* mover = nullptr;

    void setup() override {
        size(800, 200);
        background(255);
        smooth();
        mover = new Mover(*this);
    }

    void draw() override {
        if (mouseIsPressed) {
            //background(255);
            rectMode(CORNER);
            noStroke();
            fill(255, 5);
            rect(0, 0, width, height);

            mover->update();
            mover->checkEdges();
            mover->display();
        }
    }
};

int main() {
    PointingVelocityTrailSketch sketch;
    sketch.run(800, 200, "Example 3: Pointing in the direction of velocity, with trail");
    return 0;
}
