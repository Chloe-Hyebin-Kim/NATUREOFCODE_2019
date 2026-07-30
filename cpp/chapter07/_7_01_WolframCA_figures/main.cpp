// Wolfram Cellular Automata
// Daniel Shiffman <http://www.shiffman.net>

// Simple demonstration of a Wolfram 1-dimensional cellular automata
// When the system reaches bottom of the window, it restarts with a new ruleset
// Mouse click restarts as well

#include "noc/Sketch.h"
#include "CA.h"

class WolframCAFiguresSketch : public Sketch {
public:
    CA* ca = nullptr;   // An instance object to describe the Wolfram basic Cellular Automata

    int scl = 20;

    void setup() override {
        size(1800, 600);
        background(255);
        std::vector<int> ruleset = {0, 1, 1, 1, 1, 0, 1, 1};    // 222
        //std::vector<int> ruleset = {1, 0, 1, 1, 1, 0, 1, 0};  // 190
        //std::vector<int> ruleset = {0, 0, 0, 1, 1, 1, 1, 0};    // 30
        //std::vector<int> ruleset = {0, 1, 1, 1, 0, 1, 1, 0};             // Rule 110

        //std::vector<int> ruleset = {0, 1, 0, 1, 1, 0, 1, 0};  // 90
        ca = new CA(*this, ruleset, scl);                 // Initialize CA
    }

    void draw() override {
        ca->render();    // Draw the CA
        ca->generate();  // Generate the next level

        if (ca->finished()) {   // If we're done, clear the screen, pick a new ruleset and restart
            // saveFrame("rule222.png"); // frame saving not implemented in this port
            noLoop();
        }
    }

    void mousePressed() override {
        background(255);
        ca->randomize();
        ca->restart();
    }
};

int main() {
    WolframCAFiguresSketch sketch;
    sketch.run(1800, 600, "Wolfram CA figures");
    return 0;
}
