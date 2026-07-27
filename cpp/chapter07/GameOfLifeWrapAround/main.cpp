// Daniel Shiffman, Nature of Code
// <http://www.shiffman.net>

// A basic implementation of John Conway's Game of Life CA
// how could this be improved to use object oriented programming?
// think of it as similar to our particle system, with a "cell" class
// to describe each individual cell and a "cellular automata" class
// to describe a collection of cells

// Cells wrap around

#include "noc/Sketch.h"
#include "GOL.h"

class GameOfLifeWrapAroundSketch : public Sketch {
public:
    GOL* gol = nullptr;

    void setup() override {
        size(400, 400);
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
    GameOfLifeWrapAroundSketch sketch;
    sketch.run(400, 400, "Game of Life, wrap around");
    return 0;
}
