#include "noc/Sketch.h"

class SimpleHarmonicMotionSketch : public Sketch {
public:
    void setup() override {
        size(800, 200);
    }

    void draw() override {
        background(255);

        float period = 120;
        float amplitude = 300;
        // Calculating horizontal location according to formula for simple harmonic motion
        float x = amplitude * cos(TWO_PI * frameCount / period);
        stroke(0);
        strokeWeight(2);
        fill(127);
        translate(width / 2, height / 2);
        line(0, 0, x, 0);
        ellipse(x, 0, 48, 48);
    }
};

int main() {
    SimpleHarmonicMotionSketch sketch;
    sketch.run(800, 200, "Simple Harmonic Motion");
    return 0;
}
