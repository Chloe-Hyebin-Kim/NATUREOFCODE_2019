#include "noc/Sketch.h"

// Original .pde had no setup()/draw() functions — everything ran once as
// top-level ("static mode") code. Ported here as a single draw() call that
// renders once and then calls noLoop() to stop looping, matching the
// static-mode behavior.
class StaticWaveLinesSketch : public Sketch {
public:
    float angle = 0;
    float angleVel = 0.1f;

    void setup() override {
        size(800, 200);
        background(255);
        smooth();
    }

    void draw() override {
        stroke(0);
        strokeWeight(2);
        noFill();

        beginShape();
        for (int x = 0; x <= width; x += 5) {
            float y = map(sin(angle), -1, 1, 0, height);
            vertex(x, y);
            angle += angleVel;
        }
        endShape();

        noLoop();
    }
};

int main() {
    StaticWaveLinesSketch sketch;
    sketch.run(800, 200, "Static wave lines");
    return 0;
}
