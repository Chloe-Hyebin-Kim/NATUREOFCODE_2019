// Recursive Tree
// Daniel Shiffman <http://www.shiffman.net>
// Nature of Code, Chapter 8

// Renders a simple tree-like structure via recursion
// Branching angle calculated as a function of horizontal mouse location

#include "noc/Sketch.h"

class TreeStaticSketch : public Sketch {
public:
    void setup() override {
        size(800, 200);
        smooth();
    }

    void draw() override {
        background(255);
        // Start the tree from the bottom of the screen
        translate(width / 2, height);
        stroke(0);
        branch(60);
        noLoop();
    }

    void branch(float len) {
        strokeWeight(2);

        line(0, 0, 0, -len);
        // Move to the end of that line
        translate(0, -len);

        len *= 0.66f;
        // All recursive functions must have an exit condition!!!!
        // Here, ours is when the length of the branch is 2 pixels or less
        if (len > 2) {
            pushMatrix();    // Save the current state of transformation (i.e. where are we now)
            rotate(PI / 5);  // Rotate by theta
            branch(len);     // Ok, now call myself to draw two new branches!!
            popMatrix();     // Whenever we get back here, we "pop" in order to restore the previous matrix state

            // Repeat the same thing, only branch off to the "left" this time!
            pushMatrix();
            rotate(-PI / 5);
            branch(len);
            popMatrix();
        }
    }
};

int main() {
    TreeStaticSketch sketch;
    sketch.run(800, 200, "Example 8-6: Recursive Tree (static angle)");
    return 0;
}
