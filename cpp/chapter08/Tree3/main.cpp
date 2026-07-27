// Recursive Tree (w/ ArrayList)
// Daniel Shiffman <http://www.shiffman.net>
// Nature of Code, Chapter 8

// Recursive branching "structure" without an explicitly recursive function
// Instead we have an ArrayList to hold onto N number of elements
// For every element in the ArrayList, we add 2 more elements, etc. (this is the recursion)

#include <vector>

#include "noc/Sketch.h"
#include "Branch.h"
#include "Leaf.h"

class Tree3Sketch : public Sketch {
public:
    // A vector that will keep track of all current branches
    std::vector<Branch> tree;
    std::vector<Leaf> leaves;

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
        background(255);

        // Let's stop when the vector gets too big
        // For every branch in the vector
        for (int i = (int)tree.size() - 1; i >= 0; i--) {
            // Get the branch, update and draw it. As in Tree2, take a local
            // copy (Java's tree.get(i) is a live reference) and write the
            // mutated state back into the vector afterward.
            Branch b = tree[i];
            b.update();
            b.render();
            // If it's ready to split
            if (b.timeToBranch()) {
                if (tree.size() < 1024) {
                    // tree.remove(i);              // Delete it
                    tree.push_back(b.branch(30));    // Add one going right
                    tree.push_back(b.branch(-25));   // Add one going left
                } else {
                    leaves.push_back(Leaf(*this, b.end));
                }
            }
            tree[i] = b;
        }

        for (Leaf& leaf : leaves) {
            leaf.display();
        }
    }
};

int main() {
    Tree3Sketch sketch;
    sketch.run(200, 200, "Recursive Tree (w/ ArrayList, Leaves)");
    return 0;
}
