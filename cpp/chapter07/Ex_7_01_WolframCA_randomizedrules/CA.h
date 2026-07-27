#pragma once

#include <vector>

#include "noc/Sketch.h"

// Wolfram Cellular Automata
// Daniel Shiffman <http://www.shiffman.net>

// A class to manage the CA
class CA {
public:
    std::vector<int> cells;     // An array of 0s and 1s
    int generation;              // How many generations?

    std::vector<int> ruleset;   // An array to store the ruleset, for example {0,1,1,0,1,1,0,1}

    int w = 5;

    CA(Sketch& p, std::vector<int> r) : p(p), ruleset(std::move(r)) {
        cells.resize(p.width / w);
        restart();
    }

    // Make a random ruleset
    void randomize() {
        for (int i = 0; i < 8; i++) {
            ruleset[i] = int(random(2));
        }
    }

    // Reset to generation 0
    void restart() {
        for (size_t i = 0; i < cells.size(); i++) {
            cells[i] = 0;
        }
        cells[cells.size() / 2] = 1;    // We arbitrarily start with just the middle cell having a state of "1"
        generation = 0;
    }

    // The process of creating the new generation
    void generate() {
        // First we create an empty array for the new values
        std::vector<int> nextgen(cells.size(), 0);
        // For every spot, determine new state by examing current state, and neighbor states
        // Ignore edges that only have one neighor
        for (size_t i = 1; i < cells.size() - 1; i++) {
            int left = cells[i - 1];   // Left neighbor state
            int me = cells[i];         // Current state
            int right = cells[i + 1];  // Right neighbor state
            nextgen[i] = rules(left, me, right); // Compute next generation state based on ruleset
        }
        // The current generation is the new generation
        cells = nextgen;
        generation++;
    }

    // This is the easy part, just draw the cells, fill 255 for '1', fill 0 for '0'
    void display() {
        for (size_t i = 0; i < cells.size(); i++) {
            if (cells[i] == 1) p.fill(0);
            else               p.fill(255);
            p.noStroke();
            p.rect(i * w, generation * w, w, w);
        }
    }

    // Implementing the Wolfram rules
    // This is the concise conversion to binary way
    /*int rules (int a, int b, int c) {
     String s = "" + a + b + c;
     int index = Integer.parseInt(s, 2);
     return ruleset[index];
     }*/
    // For JavaScript Mode
    int rules(int a, int b, int c) {
        if (a == 1 && b == 1 && c == 1) return ruleset[0];
        if (a == 1 && b == 1 && c == 0) return ruleset[1];
        if (a == 1 && b == 0 && c == 1) return ruleset[2];
        if (a == 1 && b == 0 && c == 0) return ruleset[3];
        if (a == 0 && b == 1 && c == 1) return ruleset[4];
        if (a == 0 && b == 1 && c == 0) return ruleset[5];
        if (a == 0 && b == 0 && c == 1) return ruleset[6];
        if (a == 0 && b == 0 && c == 0) return ruleset[7];
        return 0;
    }

    // The CA is done if it reaches the bottom of the screen
    bool finished() {
        if (generation > p.height / w) {
            return true;
        } else {
            return false;
        }
    }

private:
    Sketch& p;
};
