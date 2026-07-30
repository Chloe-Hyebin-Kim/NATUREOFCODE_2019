#pragma once

// Evolution EcoSystem
// Daniel Shiffman <http://www.shiffman.net>

// Creature class

#include <memory>

#include "DNA.h"
#include "Food.h"
#include "noc/PVector.h"
#include "noc/Sketch.h"

// Bloop objects are allocated one at a time (never copy-assigned in place --
// World replaces dead ones by erasing from a vector<unique_ptr<Bloop>> and
// pushing a brand new Bloop), so it's safe for this class to hold a Sketch&
// reference member the same way Mover.h does in the worked example.
class Bloop {
public:
    PVector location;  // Location
    DNA dna;            // DNA
    float health;       // Life timer
    float xoff;         // For perlin noise
    float yoff;
    // DNA will determine size and maxspeed
    float r;
    float maxspeed;

    // Create a "bloop" creature
    Bloop(Sketch& p, const PVector& l, const DNA& dna_) : dna(dna_), p(p) {
        location = l.copy();
        health = 200;
        xoff = random(1000);
        yoff = random(1000);
        // Gene 0 determines maxspeed and r
        // The bigger the bloop, the slower it is
        maxspeed = map(dna.genes[0], 0, 1, 15, 0);
        r = map(dna.genes[0], 0, 1, 0, 50);
    }

    void run() {
        update();
        borders();
        display();
    }

    // A bloop can find food and eat it
    void eat(Food& f) {
        std::vector<PVector>& food = f.getFood();
        // Are we touching any food objects?
        for (int i = (int)food.size() - 1; i >= 0; i--) {
            PVector foodLocation = food[i];
            float d = PVector::dist(location, foodLocation);
            // If we are, juice up our strength!
            if (d < r / 2) {
                health += 100;
                food.erase(food.begin() + i);
            }
        }
    }

    // At any moment there is a teeny, tiny chance a bloop will reproduce
    // asexual reproduction; returns nullptr if no reproduction happens
    std::unique_ptr<Bloop> reproduce() {
        if (random(1) < 0.0005f) {
            // Child is exact copy of single parent
            DNA childDNA = dna.copy();
            // Child DNA can mutate
            childDNA.mutate(0.01f);
            return std::make_unique<Bloop>(p, location, childDNA);
        } else {
            return nullptr;
        }
    }

    // Method to update location
    void update() {
        // Simple movement based on perlin noise
        float vx = map(p.noise(xoff), 0, 1, -maxspeed, maxspeed);
        float vy = map(p.noise(yoff), 0, 1, -maxspeed, maxspeed);
        PVector velocity(vx, vy);
        xoff += 0.01f;
        yoff += 0.01f;

        location.add(velocity);
        // Death always looming
        health -= 0.2f;
    }

    // Wraparound
    void borders() {
        if (location.x < -r) location.x = p.width + r;
        if (location.y < -r) location.y = p.height + r;
        if (location.x > p.width + r) location.x = -r;
        if (location.y > p.height + r) location.y = -r;
    }

    // Method to display
    void display() {
        p.ellipseMode(CENTER);
        p.stroke(0, health);
        p.fill(0, health);
        p.ellipse(location.x, location.y, r, r);
    }

    // Death
    bool dead() const {
        if (health < 0.0f) {
            return true;
        } else {
            return false;
        }
    }

private:
    Sketch& p;
};
