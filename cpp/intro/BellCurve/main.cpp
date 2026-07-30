// Daniel Shiffman
// The Nature of Code
// http://www.shiffman.net/

#include "noc/Sketch.h"
#include <cmath>
#include <vector>

class BellCurveSketch : public Sketch {
public:
    // The original .pde declares a global `float[] heights` that is never
    // used (draw() immediately shadows it with a local array) -- preserved
    // here as a no-op comment rather than a dead member variable.

    void setup() override {
        size(383, 200);
        smooth();
    }

    void draw() override {
        background(255);
        float e = 2.71828183f;                          //"e", see http://mathforum.org/dr.math/faq/faq.e.html for more info
        std::vector<float> heights(width);              //use an array to store all the "y" values
        float m = 0;                                    //default mean of 0
        float sd = map(mouseX, 0, width, 0.4f, 2);       //standard deviation based on mouseX
        for (int i = 0; i < static_cast<int>(heights.size()); i++) {
            float xcoord = map(i, 0, width, -3, 3);
            float sq2pi = std::sqrt(2 * PI);                     //square root of 2 * PI
            float xmsq = -1 * (xcoord - m) * (xcoord - m);       //-(x - mu)^2
            float sdsq = sd * sd;                                //variance (standard deviation squared)
            heights[i] = (1 / (sd * sq2pi)) * (std::pow(e, (xmsq / sdsq)));  //P(x) function
        }

        // a little for loop that draws a line between each point on the graph
        stroke(0);
        strokeWeight(2);
        noFill();
        beginShape();
        for (int i = 0; i < static_cast<int>(heights.size()) - 1; i++) {
            float x = i;
            float y = map(heights[i], 0, 1, height - 2, 2);
            vertex(x, y);
        }
        endShape();
    }
};

int main() {
    BellCurveSketch sketch;
    sketch.run(383, 200, "Bell Curve");
    return 0;
}
