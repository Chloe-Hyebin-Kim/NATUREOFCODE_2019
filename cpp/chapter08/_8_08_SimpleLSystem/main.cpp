// L-System
// Daniel Shiffman <http://www.shiffman.net>
// Nature of Code, Chapter 8

// Just demonstrating working with L-System strings
// No drawing

#include <iostream>
#include <string>

#include "noc/Sketch.h"

class SimpleLSystemSketch : public Sketch {
public:
    // Start with "A"
    std::string current = "A";
    // Number of generations
    int count = 0;

    void setup() override {
        size(800, 200);
        std::cout << "Generation " << count << ": " << current << std::endl;
    }

    void draw() override {
        background(255);
        fill(0);
        text("Click mouse to generate", 10, height - 20);
        noLoop();
    }

    void mousePressed() override {
        // A new string for the next generation
        std::string next;

        // Look through the current String to replace according to L-System rules
        for (size_t i = 0; i < current.length(); i++) {
            char c = current[i];
            if (c == 'A') {
                // If we find A replace with AB
                next += "AB";
            } else if (c == 'B') {
                // If we find B replace with A
                next += "A";
            }
        }
        // The current String is now the next one
        current = next;
        count++;
        // Print to message console
        std::cout << "Generation " << count << ": " << current << std::endl;
        // println(count + " " + current.length());
    }
};

int main() {
    SimpleLSystemSketch sketch;
    sketch.run(800, 200, "Example 8-8: Simple L-System");
    return 0;
}
