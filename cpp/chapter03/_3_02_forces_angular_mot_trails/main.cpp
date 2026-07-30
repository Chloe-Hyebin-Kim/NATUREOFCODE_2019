#include "noc/Sketch.h"
#include "Mover.h"
#include "Attractor.h"
#include <memory>
#include <vector>

class ForcesAngularMotionTrailsSketch : public Sketch {
public:
    std::vector<std::unique_ptr<Mover>> movers;
    std::unique_ptr<Attractor> a;

    void setup() override {
        size(800, 200);
        smooth();
        background(255);
        for (int i = 0; i < 20; i++) {
            movers.push_back(std::make_unique<Mover>(*this, random(0.1f, 2), random(width), random(height)));
        }
        a = std::make_unique<Attractor>(*this);
    }

    void draw() override {
        //background(255);

        rectMode(CORNER);
        noStroke();
        fill(255, 5);
        rect(0, 0, width, height);

        a->display();

        for (auto& mover : movers) {
            PVector force = a->attract(*mover);
            mover->applyForce(force);

            mover->update();
            mover->display();
        }
    }
};

int main() {
    ForcesAngularMotionTrailsSketch sketch;
    sketch.run(800, 200, "Example 3: Forces, angular motion with trails");
    return 0;
}
