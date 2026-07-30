// Recursive Tree (w/ ArrayList)
// Daniel Shiffman <http://www.shiffman.net>
// Nature of Code, Chapter 8

// Recursive branching "structure" without an explicitly recursive function
// Instead we have an ArrayList to hold onto N number of elements
// For every element in the ArrayList, we add 2 more elements, etc. (this is the recursion)

#include <vector>

#include "noc/Sketch.h"
#include "Branch.h"

class Tree2Sketch : public Sketch {
public:
    // A vector that will keep track of all current branches
    std::vector<Branch> tree;

    void setup() override {
        size(200, 200);
        background(255);
        smooth();

        // Setup the vector and add one branch to it
        // A branch has a starting location, a starting "velocity", and a starting "timer"
        Branch b(*this, PVector(width / 2.0f, (float)height), PVector(0, -0.5f), 100);
        // Add to vector
        tree.push_back(b);
    }

    void draw() override {
        // Try erasing the background to see how it works
        // background(255);

        // Let's stop when the vector gets too big
        if (tree.size() < 1024) {
            // For every branch in the vector
            for (int i = (int)tree.size() - 1; i >= 0; i--) {
                // Get the branch, update and draw it. In Java, `tree.get(i)`
                // returns a reference to the live object; here we take a
                // local copy so it stays valid across the erase() below,
                // and write mutated state back into the vector afterwards.
                Branch b = tree[i];
                b.update();
                b.render();
                // If it's ready to split
                if (b.timeToBranch()) {
                    tree.erase(tree.begin() + i);        // Delete it
                    tree.push_back(b.branch(30));        // Add one going right
                    tree.push_back(b.branch(-25));       // Add one going left
                } else {
                    tree[i] = b;
                }
            }
        }
    }
};

int main() {
    Tree2Sketch sketch;
    sketch.run(200, 200, "Recursive Tree (w/ ArrayList)");
    return 0;
}
