// Daniel Shiffman, Nature of Code
// <http://www.shiffman.net>

// Outline for game of life
// This is just a grid of hexagons right now

#include "noc/Sketch.h"
#include "GOL.h"

class HexagonCellsSketch : public Sketch {
public:
    GOL* gol = nullptr;

    void setup() override {
        size(600, 600);
        smooth();
        gol = new GOL(*this);
    }

    void draw() override {
        background(255);
        gol->display();
    }

    // reset board when mouse is pressed
    void mousePressed() override {
        gol->init();
    }
};

int main() {
    HexagonCellsSketch sketch;
    sketch.run(600, 600, "Hexagon Cells");
    return 0;
}
