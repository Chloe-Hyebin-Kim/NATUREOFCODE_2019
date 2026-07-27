// The Nature of Code
// http://www.shiffman.net/

#include "noc/Sketch.h"

class RandomGraphSketch : public Sketch {
public:
    void setup() override {
        size(383, 200);
        smooth();
    }

    void draw() override {
        background(255);
        noFill();
        stroke(0);
        strokeWeight(2);
        beginShape();
        for (int i = 0; i < width; i++) {
            float y = random(height);
            vertex(i, y);
        }
        endShape();
        noLoop();
    }
};

int main() {
    RandomGraphSketch sketch;
    sketch.run(383, 200, "Random Graph");
    return 0;
}
