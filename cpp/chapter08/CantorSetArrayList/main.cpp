// Cantor Set
// Daniel Shiffman <http://www.shiffman.net>
// Nature of Code, Chapter 8

// Renders a simple fractal, the Cantor Set
// Uses an ArrayList to store list of objects
// Generates when mouse is pressed

#include <vector>

#include "noc/Sketch.h"
#include "Line.h"

class CantorSetArrayListSketch : public Sketch {
public:
    float h = 30;

    // List of line objects
    std::vector<CantorLine> cantor;

    void setup() override {
        size(729, 200);

        // Start with one line
        cantor.push_back(CantorLine(0, 100, (float)width));
    }

    // Click the mouse to advance the sequence
    void mousePressed() override {
        generate();
    }

    void draw() override {
        background(255);
        // Always show all the lines
        for (CantorLine& cl : cantor) {
            cl.display(*this);
        }

        fill(0);
        text("Click mouse to generate", 10, height - 20);
    }

    void generate() {
        // Generate the next set of lines
        std::vector<CantorLine> next;
        for (CantorLine& cl : cantor) {
            next.push_back(CantorLine(cl.x, cl.y, cl.len / 3));
            next.push_back(CantorLine(cl.x + cl.len * 2 / 3, cl.y, cl.len / 3));
        }
        cantor = next;
    }
};

int main() {
    CantorSetArrayListSketch sketch;
    sketch.run(729, 200, "Cantor Set (ArrayList)");
    return 0;
}
