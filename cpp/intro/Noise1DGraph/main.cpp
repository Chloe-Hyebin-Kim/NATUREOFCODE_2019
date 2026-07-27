// The Nature of Code
// http://www.shiffman.net/

#include "noc/Sketch.h"

class Noise1DGraphSketch : public Sketch {
public:
    // TIME
    float t = 0.0f;

    void setup() override {
        size(383, 200);
        smooth();
    }

    void draw() override {
        background(255);
        float xoff = t;
        noFill();
        stroke(0);
        strokeWeight(2);
        beginShape();
        for (int i = 0; i < width; i++) {
            float y = noise(xoff) * height;
            xoff += 0.01f;
            vertex(i, y);
        }
        endShape();
        t += 0.01f;
    }
};

int main() {
    Noise1DGraphSketch sketch;
    sketch.run(383, 200, "Noise 1D Graph");
    return 0;
}
