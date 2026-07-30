// Stochastic Tree with angles fluctuating with Perlin noise
// Daniel Shiffman <http://www.shiffman.net>
// Nature of Code, Chapter 8

#include "noc/Sketch.h"
#include <chrono>

namespace {
// The original sketch calls Processing's millis() (milliseconds since the
// sketch started) to pick a new random seed on each click. millis() isn't
// part of the Processing-compat shim, so it's reproduced locally here with
// std::chrono rather than touching Sketch.h/Compat.h.
long millis() {
    using namespace std::chrono;
    static const auto start = steady_clock::now();
    return static_cast<long>(duration_cast<milliseconds>(steady_clock::now() - start).count());
}
}  // namespace

class TreeStochasticNoiseSketch : public Sketch {
public:
    // Perlin noise offset
    float yoff = 0;
    // Random seed to control randomness while drawing the tree
    int seed = 5;

    void setup() override {
        size(380, 200);
        smooth();
    }

    void draw() override {
        background(255);
        fill(0);
        //text("Click mouse to generate a new tree", 10, height-20);

        stroke(0);
        // Start the tree from the bottom of the screen
        translate(width / 2, height);
        // Move alogn through noise
        yoff += 0.005f;
        randomSeed(seed);
        // Start the recursive branching!
        branch(60, 0);
    }

    void mousePressed() override {
        // New tree starts with new noise offset and new random seed
        yoff = random(1000);
        seed = static_cast<int>(millis());
    }

    void branch(float h, float xoff) {
        // thickness of the branch is mapped to its length
        float sw = map(h, 2, 100, 1, 5);
        strokeWeight(sw);
        // Draw the branch
        line(0, 0, 0, -h);
        // Move along to end
        translate(0, -h);

        // Each branch will be 2/3rds the size of the previous one
        h *= 0.7f;

        // Move along through noise space
        xoff += 0.1f;

        if (h > 4) {
            // Random number of branches
            int n = static_cast<int>(random(0, 5));
            for (int i = 0; i < n; i++) {

                // Here the angle is controlled by perlin noise
                // This is a totally arbitrary way to do it, try others!
                float theta = map(noise(xoff + i, yoff), 0, 1, -PI / 3, PI / 3);
                if (n % 2 == 0) theta *= -1;

                pushMatrix();      // Save the current state of transformation (i.e. where are we now)
                rotate(theta);     // Rotate by theta
                branch(h, xoff);   // Ok, now call myself to branch again
                popMatrix();       // Whenever we get back here, we "pop" in order to restore the previous matrix state
            }
        }
    }
};

int main() {
    TreeStochasticNoiseSketch sketch;
    sketch.run(380, 200, "Stochastic Tree with Perlin Noise");
    return 0;
}
