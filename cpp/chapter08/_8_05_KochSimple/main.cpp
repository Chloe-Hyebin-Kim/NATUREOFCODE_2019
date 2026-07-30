// Koch Curve
// Daniel Shiffman <http://www.shiffman.net>
// Nature of Code, Chapter 8

// Renders a simple fractal, the Koch snowflake
// Each recursive level drawn in sequence

#include <vector>

#include "noc/Sketch.h"
#include "KochLine.h"

class KochSimpleSketch : public Sketch {
public:
    std::vector<KochLine> lines; // A list to keep track of all the lines

    void setup() override {
        size(383, 200);
        background(255);
        PVector start(0, 150);
        PVector end((float)width, 150);
        lines.push_back(KochLine(start, end));

        for (int i = 0; i < 5; i++) {
            generate();
        }

        smooth();
    }

    void draw() override {
        background(255);
        for (KochLine& l : lines) {
            l.display(*this);
        }
    }

    void generate() {
        std::vector<KochLine> next; // Create empty list
        for (KochLine& l : lines) {
            // Calculate 5 koch PVectors (done for us by the line object)
            PVector a = l.kochA();
            PVector b = l.kochB();
            PVector c = l.kochC();
            PVector d = l.kochD();
            PVector e = l.kochE();
            // Make line segments between all the PVectors and add them
            next.push_back(KochLine(a, b));
            next.push_back(KochLine(b, c));
            next.push_back(KochLine(c, d));
            next.push_back(KochLine(d, e));
        }
        lines = next;
    }
};

int main() {
    KochSimpleSketch sketch;
    sketch.run(383, 200, "Example 8-5: Koch Curve (simple)");
    return 0;
}
