// Daniel Shiffman, Nature of Code
// <http://www.shiffman.net>

// A basic implementation of John Conway's Game of Life CA

// Each cell is now an object!

#include "noc/Sketch.h"
#include "GOL.h"

class GameOfLifeOOPSketch : public Sketch {
public:
    GOL* gol = nullptr;

    void setup() override {
        size(800, 200);
        smooth();
        gol = new GOL(*this);
    }

    void draw() override {
        background(255);

        gol->generate();
        gol->display();
    }

    // reset board when mouse is pressed
    void mousePressed() override {
        gol->init();
    }
};

int main() {
    GameOfLifeOOPSketch sketch;
    sketch.run(800, 200, "Game of Life, OOP");
    return 0;
}
