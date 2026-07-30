// Wolfram Cellular Automata
// Daniel Shiffman <http://www.shiffman.net>

// Simple demonstration of a Wolfram 1-dimensional cellular automata

#include "noc/Sketch.h"
#include "CA.h"

class WolframCASimpleSketch : public Sketch {
public:
    CA* ca = nullptr;   // An instance object to describe the Wolfram basic Cellular Automata

    void setup() override {
        size(800, 200);
        background(255);
        ca = new CA(*this);                 // Initialize CA
    }

    void draw() override {
        ca->display();    // Draw the CA
        if (ca->generation < height / ca->w) {
            ca->generate();
        }
    }
};

int main() {
    WolframCASimpleSketch sketch;
    sketch.run(800, 200, "Wolfram CA, simple");
    return 0;
}
