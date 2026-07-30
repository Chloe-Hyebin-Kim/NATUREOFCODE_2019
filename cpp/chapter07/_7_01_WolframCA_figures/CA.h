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

    // The original .pde reads a sketch-level global `scl` here (declared in
    // the main tab); we take it as an explicit constructor parameter instead
    // since the C++ Sketch base doesn't expose sketch-specific globals.
    int scl;

    CA(Sketch& p, std::vector<int> r, int scl_) : ruleset(std::move(r)), scl(scl_), p(p) {
        cells.resize(p.width / scl);
        restart();
    }

    explicit CA(Sketch& p) : ruleset(8, 0), p(p) {
        scl = 1;
        cells.resize(p.width / scl);
        randomize();
        restart();
    }

    // Set the rules of the CA
    void setRules(std::vector<int> r) {
        ruleset = std::move(r);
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
    void render() {
        for (size_t i = 0; i < cells.size(); i++) {
            if (cells[i] == 1) p.fill(0);
            else               p.fill(255);
            //p.stroke(0);
            p.noStroke();
            p.rect(i * scl, generation * scl, scl, scl);
        }
    }

    // Implementing the Wolfram rules
    // Could be improved and made more concise, but here we can explicitly see what is going on for each case
    int rules(int a, int b, int c) {
        // String s = "" + a + b + c; int index = Integer.parseInt(s,2);
        int index = a * 4 + b * 2 + c;
        return ruleset[index];
    }

    // The CA is done if it reaches the bottom of the screen
    bool finished() {
        if (generation > p.height / scl) {
            return true;
        } else {
            return false;
        }
    }

private:
    Sketch& p;
};
