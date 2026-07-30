// Daniel Shiffman
// The Nature of Code
// http://www.shiffman.net/

#include "noc/Sketch.h"
#include <cmath>
#include <cstdlib>

namespace {
// The original sketch uses Java's java.util.Random#nextGaussian(), which
// isn't part of the Processing-compat shim (Compat.h only has the uniform
// random()). Reproduced locally with the standard Box-Muller / polar method
// (the same algorithm java.util.Random uses internally).
float nextGaussian() {
    static bool haveNextGaussian = false;
    static float nextGaussianValue = 0.0f;
    if (haveNextGaussian) {
        haveNextGaussian = false;
        return nextGaussianValue;
    }
    float v1, v2, s;
    do {
        v1 = 2.0f * (static_cast<float>(std::rand()) / RAND_MAX) - 1.0f;
        v2 = 2.0f * (static_cast<float>(std::rand()) / RAND_MAX) - 1.0f;
        s = v1 * v1 + v2 * v2;
    } while (s >= 1.0f || s == 0.0f);
    float multiplier = std::sqrt(-2.0f * std::log(s) / s);
    nextGaussianValue = v2 * multiplier;
    haveNextGaussian = true;
    return v1 * multiplier;
}
}  // namespace

class GaussianSketch : public Sketch {
public:
    void setup() override {
        size(800, 200);
        background(255);
        // Declare a Random number generator object -- handled via nextGaussian() above
        smooth();
    }

    void draw() override {

        // Get a gaussian random number w/ mean of 0 and standard deviation of 1.0
        float xloc = nextGaussian();

        float sd = 60;                 // Define a standard deviation
        float mean = width / 2;        // Define a mean value (middle of the screen along the x-axis)
        xloc = (xloc * sd) + mean;     // Scale the gaussian random number by standard deviation and mean

        noStroke();
        fill(0, 10);
        noStroke();
        ellipse(xloc, height / 2, 16, 16);   // Draw an ellipse at our "normal" random location
    }
};

int main() {
    GaussianSketch sketch;
    sketch.run(800, 200, "Gaussian");
    return 0;
}
