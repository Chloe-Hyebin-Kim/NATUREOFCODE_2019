// Wolfram Cellular Automata
// Daniel Shiffman <http://www.shiffman.net>

// Simple demonstration of a Wolfram 1-dimensional cellular automata
// with the system scrolling by
// Also implements wrap around

#include "noc/Sketch.h"
#include "CA.h"

class Ex_7_04WolframCAScrollingSketch : public Sketch {
public:
    CA* ca = nullptr;   // An object to describe a Wolfram elementary Cellular Automata

    void setup() override {
        size(800, 200);
        frameRate(30);
        background(255);
        std::vector<int> ruleset = {0, 1, 1, 1, 1, 0, 1, 1};           // Rule 222
        //std::vector<int> ruleset = {0, 1, 1, 1, 1, 1, 0, 1};           // Rule 190
        //std::vector<int> ruleset = {0, 1, 1, 1, 1, 0, 0, 0};           // Rule 30
        //std::vector<int> ruleset = {0, 1, 1, 1, 0, 1, 1, 0};             // Rule 110

        ca = new CA(*this, ruleset);                 // Initialize CA
    }

    void draw() override {
        ca->display();          // Draw the CA
        ca->generate();
    }

    void mousePressed() override {
        // saveFrame("222-####.png"); // frame saving not implemented in this port
        //background(255);
        //ca->randomize();
        //ca->restart();
    }
};

int main() {
    Ex_7_04WolframCAScrollingSketch sketch;
    sketch.run(800, 200, "Wolfram CA, scrolling");
    return 0;
}
