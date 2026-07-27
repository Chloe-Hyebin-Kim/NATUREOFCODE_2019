// Stochastic Tree
// Daniel Shiffman <http://www.shiffman.net>
// Nature of Code, Chapter 8

// Renders a simple tree-like structure via recursion
// Angles and number of branches are random

#include "noc/Sketch.h"

class TreeStochasticAngleOnlySketch : public Sketch {
public:
    void setup() override {
        size(800, 200);
        smooth();
        newTree();
    }

    void draw() override {
        noLoop();
    }

    void mousePressed() override {
        pushMatrix();
        newTree();
        popMatrix();
        redraw();
    }

    void newTree() {
        background(255);
        fill(0);
        text("Click mouse to generate a new tree", 10, height - 10);

        stroke(0);
        // Start the tree from the bottom of the screen
        translate(width / 2, height);
        // Start the recursive branching!
        branch(60);
    }

    void branch(float h) {
        // thickness of the branch is mapped to its length
        float sw = map(h, 2, 120, 1, 5);
        strokeWeight(sw);
        float theta = random(0, PI / 3);

        line(0, 0, 0, -h);
        translate(0, -h);
        h *= 0.66f;
        if (h > 2) {
            pushMatrix();
            rotate(theta);
            branch(h);
            popMatrix();
            pushMatrix();
            rotate(-theta);
            branch(h);
            popMatrix();
        }
    }
};

int main() {
    TreeStochasticAngleOnlySketch sketch;
    sketch.run(800, 200, "Example 8-7: Stochastic Tree (angle only)");
    return 0;
}
