// Daniel Shiffman, Nature of Code
// <http://www.shiffman.net>

// A basic implementation of John Conway's Game of Life CA
// how could this be improved to use object oriented programming?
// think of it as similar to our particle system, with a "cell" class
// to describe each individual cell and a "cellular automata" class
// to describe a collection of cells

#include "noc/Sketch.h"
#include "GOL.h"

class GameOfLifeSimpleSketch : public Sketch {
public:
    GOL* gol = nullptr;

    void setup() override {
        size(800, 200);
        frameRate(30);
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
    GameOfLifeSimpleSketch sketch;
    sketch.run(800, 200, "Game of Life, simple");
    return 0;
}
