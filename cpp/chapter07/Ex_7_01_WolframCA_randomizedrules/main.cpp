// Wolfram Cellular Automata
// Daniel Shiffman <http://www.shiffman.net>

// Simple demonstration of a Wolfram 1-dimensional cellular automata
// When the system reaches bottom of the window, it restarts with a new ruleset
// Mouse click restarts as well

#include "noc/Sketch.h"
#include "CA.h"

class Ex_7_01WolframCARandomizedRulesSketch : public Sketch {
public:
    CA* ca = nullptr;   // An object to describe a Wolfram elementary Cellular Automata

    int delay = 0;

    void setup() override {
        size(800, 200);
        background(255);
        std::vector<int> ruleset = {
            0, 1, 0, 1, 1, 0, 1, 0
        };    // An initial rule system
        ca = new CA(*this, ruleset);                 // Initialize CA
        frameRate(30);
    }

    void draw() override {
        ca->display();          // Draw the CA
        ca->generate();

        if (ca->finished()) {   // If we're done, clear the screen, pick a new ruleset and restart
            delay++;
            if (delay > 30) {
                background(255);
                ca->randomize();
                ca->restart();
                delay = 0;
            }
        }
    }

    void mousePressed() override {
        background(255);
        ca->randomize();
        ca->restart();
    }
};

int main() {
    Ex_7_01WolframCARandomizedRulesSketch sketch;
    sketch.run(800, 200, "Wolfram CA, randomized rules");
    return 0;
}
