#pragma once

// Evolution EcoSystem
// Daniel Shiffman <http://www.shiffman.net>
// Spring 2007, The Nature of Code

// The World we live in
// Has bloops and food

#include <memory>
#include <vector>

#include "Bloop.h"
#include "DNA.h"
#include "Food.h"
#include "noc/PVector.h"
#include "noc/Sketch.h"

// World is only ever constructed once (held via a pointer in the main
// sketch, like the Mover* pattern in the worked example), so it's safe for
// it to hold a Sketch& reference member.
class World {
public:
    std::vector<std::unique_ptr<Bloop>> bloops;  // A vector for all the creatures
    Food food;

    // Constructor
    World(Sketch& p, int num) : food(p, num), p(p) {
        // Start with initial food and creatures
        bloops.clear();  // Initialize the vector
        for (int i = 0; i < num; i++) {
            PVector l(random(p.width), random(p.height));
            DNA dna;
            bloops.push_back(std::make_unique<Bloop>(p, l, dna));
        }
    }

    // Make a new creature
    void born(float x, float y) {
        PVector l(x, y);
        DNA dna;
        bloops.push_back(std::make_unique<Bloop>(p, l, dna));
    }

    // Run the world
    void run() {
        // Deal with food
        food.run();

        // Cycle through the vector backwards b/c we are deleting
        for (int i = (int)bloops.size() - 1; i >= 0; i--) {
            // All bloops run and eat
            Bloop* b = bloops[i].get();
            b->run();
            b->eat(food);
            // If it's dead, kill it and make food
            //
            // We defer actually destroying the Bloop until after
            // reproduce() below: the original Java code calls
            // bloops.remove(i) (dropping the ArrayList's reference) but
            // keeps using the local `b` afterwards -- garbage collection
            // doesn't reclaim it until the method returns. `removed` keeps
            // the object alive the same way until this iteration ends.
            std::unique_ptr<Bloop> removed;
            if (b->dead()) {
                removed = std::move(bloops[i]);
                bloops.erase(bloops.begin() + i);
                food.add(b->location);
            }
            // Perhaps this bloop would like to make a baby?
            std::unique_ptr<Bloop> child = b->reproduce();
            if (child != nullptr) bloops.push_back(std::move(child));
        }
    }

private:
    Sketch& p;
};
