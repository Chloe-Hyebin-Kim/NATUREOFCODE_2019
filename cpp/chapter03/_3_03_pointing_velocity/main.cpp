#include "noc/Sketch.h"
#include "Mover.h"

class PointingVelocitySketch : public Sketch {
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
    PointingVelocitySketch sketch;
    sketch.run(800, 200, "Example 3: Pointing in the direction of velocity");
    return 0;
}
