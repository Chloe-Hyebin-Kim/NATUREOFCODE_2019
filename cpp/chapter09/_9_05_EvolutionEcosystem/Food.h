#pragma once

// Evolution EcoSystem
// Daniel Shiffman <http://www.shiffman.net>

// A collection of food in the world

#include <vector>

#include "noc/PVector.h"
#include "noc/Sketch.h"

// Food is only ever constructed once (as a member of World, which itself is
// only ever constructed once via a pointer in the main sketch), so it's safe
// for it to hold a Sketch& reference member.
class Food {
public:
    std::vector<PVector> food;

    Food(Sketch& p, int num) : p(p) {
        // Start with some food
        food.clear();
        for (int i = 0; i < num; i++) {
            food.push_back(PVector(random(p.width), random(p.height)));
        }
    }

    // Add some food at a location
    void add(const PVector& l) {
        food.push_back(l.copy());
    }

    // Display the food
    void run() {
        for (auto& f : food) {
            p.rectMode(CENTER);
            p.stroke(0);
            p.fill(175);
            p.rect(f.x, f.y, 8, 8);
        }

        // There's a small chance food will appear randomly
        if (random(1) < 0.001f) {
            food.push_back(PVector(random(p.width), random(p.height)));
        }
    }

    // Return the list of food
    std::vector<PVector>& getFood() {
        return food;
    }

private:
    Sketch& p;
};
