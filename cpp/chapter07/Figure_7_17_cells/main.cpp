// Figure 7-17: cells
// Daniel Shiffman, Nature of Code

// The original .pde has no setup()/draw() functions at all -- it is a
// "static mode" Processing sketch that runs its top-level statements once.
// We replicate that here by doing the drawing once in draw() and then
// calling noLoop() so the window simply displays the finished figure.

#include <iostream>
#include <vector>

#include "noc/Sketch.h"

class Figure_7_17CellsSketch : public Sketch {
public:
    int w = 90;

    int total = 0;

    std::vector<int> cells = {1, 0, 1, 0, 0, 0, 0, 1, 0, 1, 1, 1, 0, 0, 0, 1, 1, 1, 0, 0};

    void setup() override {
        size(1800, 90);
        total = width / w;
    }

    void draw() override {
        std::cout << "int[] cells = {";
        for (size_t i = 0; i < cells.size(); i++) {
            if (cells[i] == 0) fill(255);
            else fill(64);
            stroke(0);
            rect(i * w, 0, w - 1, w - 1);
            std::cout << cells[i] << ",";
        }
        std::cout << std::endl;

        // saveFrame("cells.png"); // frame saving not implemented in this port

        noLoop();
    }
};

int main() {
    Figure_7_17CellsSketch sketch;
    sketch.run(1800, 90, "Figure 7-17: cells");
    return 0;
}
