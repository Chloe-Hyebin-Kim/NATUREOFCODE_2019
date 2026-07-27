/**
 * Additive Wave
 * by Daniel Shiffman.
 *
 * Create a more complex wave by adding two waves together.
 */

// Maybe better for this answer to be OOP???

#include "noc/Sketch.h"
#include <vector>

class ExerciseAdditiveWaveSketch : public Sketch {
public:
    int xspacing = 8;   // How far apart should each horizontal location be spaced
    int w;               // Width of entire wave
    int maxwaves = 5;    // total # of waves to add together

    float theta = 0.0f;
    std::vector<float> amplitude = std::vector<float>(maxwaves);  // Height of wave
    std::vector<float> dx = std::vector<float>(maxwaves);         // Value for incrementing X, to be calculated as a function of period and xspacing
    std::vector<float> yvalues;                                    // Using an array to store height values for the wave (not entirely necessary)

    void setup() override {
        size(640, 360);
        // Original used colorMode(RGB, 255, 255, 255, 100) to make alpha
        // range 0-100; the shim's alpha is always 0-255, so alpha values
        // below are pre-scaled (alpha/100*255) to match.
        smooth();
        w = width + 16;

        for (int i = 0; i < maxwaves; i++) {
            amplitude[i] = random(10, 30);
            float period = random(100, 300); // How many pixels before the wave repeats
            dx[i] = (TWO_PI / period) * xspacing;
        }

        yvalues.resize(w / xspacing);
    }

    void draw() override {
        background(0);
        calcWave();
        renderWave();
    }

    void calcWave() {
        // Increment theta (try different values for 'angular velocity' here
        theta += 0.02f;

        // Set all height values to zero
        for (size_t i = 0; i < yvalues.size(); i++) {
            yvalues[i] = 0;
        }

        // Accumulate wave height values
        for (int j = 0; j < maxwaves; j++) {
            float x = theta;
            for (size_t i = 0; i < yvalues.size(); i++) {
                // Every other wave is cosine instead of sine
                if (j % 2 == 0) yvalues[i] += sin(x) * amplitude[j];
                else yvalues[i] += cos(x) * amplitude[j];
                x += dx[j];
            }
        }
    }

    void renderWave() {
        // A simple way to draw the wave with an ellipse at each location
        noStroke();
        fill(255, 50.0f / 100.0f * 255.0f); // alpha 50 out of colorMode max 100
        ellipseMode(CENTER);
        for (size_t x = 0; x < yvalues.size(); x++) {
            ellipse(x * xspacing, height / 2 + yvalues[x], 16, 16);
        }
    }
};

int main() {
    ExerciseAdditiveWaveSketch sketch;
    sketch.run(640, 360, "Exercise 3-09: Additive Wave");
    return 0;
}
