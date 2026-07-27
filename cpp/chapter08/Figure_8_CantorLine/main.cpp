// Figure 8: Cantor Line
// Daniel Shiffman <http://www.shiffman.net>
// Nature of Code, Chapter 8

#include "noc/Sketch.h"

class CantorLineSketch : public Sketch {
public:
    void setup() override {
        size(800, 60);
        background(255);
    }

    void cantor(float x, float y, float len) {
        line(x, y, x + len, y);

        y += 20;
        line(x, y, x + len / 3, y);            // [bold]
        line(x + len * 2 / 3, y, x + len, y);   // [bold]
    }

    void draw() override {
        cantor(10, 20, width - 20);
        // save("chapter08_12.png"); // saveFrame() not implemented in this port
        noLoop();
    }
};

int main() {
    CantorLineSketch sketch;
    sketch.run(800, 60, "Figure 8: Cantor Line");
    return 0;
}
