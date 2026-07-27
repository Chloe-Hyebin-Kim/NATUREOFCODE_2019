#include "noc/Sketch.h"
#include <vector>

class RandomDistributionSketch : public Sketch {
public:
    // An array to keep track of how often random numbers are picked
    std::vector<float> randomCounts;

    void setup() override {
        size(800, 200);
        randomCounts.assign(20, 0.0f);
    }

    void draw() override {
        background(255);

        // Pick a random number and increase the count
        int index = static_cast<int>(random(static_cast<float>(randomCounts.size())));
        randomCounts[index]++;

        // Draw a rectangle to graph results
        stroke(0);
        strokeWeight(2);
        fill(127);

        int w = width / static_cast<int>(randomCounts.size());

        for (int x = 0; x < static_cast<int>(randomCounts.size()); x++) {
            rect(x * w, height - randomCounts[x], w - 1, randomCounts[x]);
        }
    }
};

int main() {
    RandomDistributionSketch sketch;
    sketch.run(800, 200, "Random Distribution");
    return 0;
}
