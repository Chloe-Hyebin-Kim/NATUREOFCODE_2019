// Wolfram Cellular Automata
// Daniel Shiffman <http://www.shiffman.net>

// Simple demonstration of a Wolfram 1-dimensional cellular automata
// with the system scrolling by
// Also implements wrap around

#include "noc/Sketch.h"
#include "CA.h"

class Ex_7_04WolframCAScrolling222Sketch : public Sketch {
public:
    CA* ca = nullptr;   // An object to describe a Wolfram elementary Cellular Automata

    void setup() override {
        size(800, 100);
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
};

int main() {
    Ex_7_04WolframCAScrolling222Sketch sketch;
    sketch.run(800, 100, "Wolfram CA, scrolling (Rule 222)");
    return 0;
}
