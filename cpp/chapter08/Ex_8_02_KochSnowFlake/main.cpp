// Koch Snowflake
// Daniel Shiffman <http://www.shiffman.net>

// Renders a simple fractal, the Koch snowflake
// Each recursive level drawn in sequence

#include <vector>

#include "noc/Sketch.h"
#include "KochLine.h"

class KochSnowFlakeSketch : public Sketch {
public:
    std::vector<KochLine> lines; // A list to keep track of all the lines

    void setup() override {
        size(600, 692);
        background(255);
        PVector a(0, 173);
        PVector b((float)width, 173);
        PVector c(width / 2.0f, 173 + width * std::cos(radians(30)));

        // Starting with additional lines
        lines.push_back(KochLine(a, b));
        lines.push_back(KochLine(b, c));
        lines.push_back(KochLine(c, a));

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
    KochSnowFlakeSketch sketch;
    sketch.run(600, 692, "Example 8: Koch Snowflake");
    return 0;
}
