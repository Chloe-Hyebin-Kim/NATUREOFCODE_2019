// Koch Curve
// Daniel Shiffman <http://www.shiffman.net>
// Nature of Code, Chapter 8

// Renders a simple fractal, the Koch snowflake
// Each recursive level drawn in sequence

#include <vector>

#include "noc/Sketch.h"
#include "KochLine.h"

class Figure814KochSketch : public Sketch {
public:
    std::vector<KochLine> lines; // A list to keep track of all the lines

    void setup() override {
        size(1820, 200);

        smooth();
    }

    void draw() override {
        translate(10, 0);
        int spacing = 10;
        int total = 5;

        background(255);
        float w = (1800 - spacing * (total - 1)) / 5.0f;
        for (int n = 0; n < total; n++) {
            lines.clear();
            PVector start(0, height * 2 / 3.0f);
            PVector end(w, height * 2 / 3.0f);
            lines.push_back(KochLine(start, end));
            for (int i = 0; i < n; i++) {
                generate();
            }
            strokeWeight(2);
            for (KochLine& l : lines) {
                l.display(*this);
            }
            noFill();
            strokeWeight(1);
            stroke(127);
            rect(0, 10, w, height - 20);
            translate(w + spacing, 0);
        }
        // save("chapter08_14.png"); // saveFrame() not implemented in this port
        noLoop();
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
    Figure814KochSketch sketch;
    sketch.run(1820, 200, "Figure 8-14: Koch Curve");
    return 0;
}
