#include "noc/Sketch.h"

class WaveSketch : public Sketch {
public:
    float startAngle = 0;
    float angleVel = 0.23f;

    void setup() override {
        size(800, 200);
        smooth();
    }

    void draw() override {
        background(255);

        startAngle += 0.015f;
        float angle = startAngle;

        for (int x = 0; x <= width; x += 24) {
            float y = map(sin(angle), -1, 1, 0, height);
            stroke(0);
            fill(0, 50);
            strokeWeight(2);
            ellipse(x, y, 48, 48);
            angle += angleVel;
        }
    }
};

int main() {
    WaveSketch sketch;
    sketch.run(800, 200, "Example 3-09: Wave");
    return 0;
}
