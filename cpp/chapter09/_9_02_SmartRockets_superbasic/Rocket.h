#pragma once

// Pathfinding w/ Genetic Algorithms
// Daniel Shiffman <http://www.shiffman.net>

// Rocket class -- this is just like our Boid / Particle class
// the only difference is that it has DNA & fitness

#include <cmath>

#include "DNA.h"
#include "noc/PVector.h"
#include "noc/Sketch.h"

// Rocket objects are allocated one at a time (never copy-assigned in place --
// Population replaces them by constructing a brand new Rocket into a
// unique_ptr slot), so it's safe for this class to hold Sketch&/PVector&
// reference members the same way Mover.h does in the worked example.
class Rocket {
public:
    // All of our physics stuff
    PVector location;
    PVector velocity;
    PVector acceleration;

    // Size
    float r;

    // Fitness and DNA
    float fitness = 0;
    DNA dna;
    // To count which force we're on in the genes
    int geneCounter = 0;

    bool hitTarget = false;  // Did I reach the target

    // constructor
    // `target` is a reference to the sketch's target PVector (mutated in
    // place by mousePressed()) since the original .pde reads the global
    // `target` variable directly inside the class.
    Rocket(Sketch& p, PVector& target, const PVector& l, const DNA& dna_)
        : dna(dna_), p(p), target(target) {
        acceleration = PVector();
        velocity = PVector();
        location = l.copy();
        r = 4;
    }

    // Fitness function
    // fitness = one divided by distance squared
    // Renamed from the original `fitness()` to `calcFitness()` because C++
    // cannot have a member function and a member field share the same name.
    void calcFitness() {
        float d = dist(location.x, location.y, target.x, target.y);
        fitness = std::pow(1.0f / d, 2);
    }

    // Run in relation to all the obstacles
    // If I'm stuck, don't bother updating or checking for intersection
    void run() {
        checkTarget();  // Check to see if we've reached the target
        if (!hitTarget) {
            applyForce(dna.genes[geneCounter]);
            geneCounter = (geneCounter + 1) % (int)dna.genes.size();
            update();
        }
        display();
    }

    // Did I make it to the target?
    void checkTarget() {
        float d = dist(location.x, location.y, target.x, target.y);
        if (d < 12) {
            hitTarget = true;
        }
    }

    void applyForce(const PVector& f) {
        acceleration.add(f);
    }

    void update() {
        velocity.add(acceleration);
        location.add(velocity);
        acceleration.mult(0);
    }

    void display() {
        float theta = velocity.heading2D() + PI / 2;
        p.fill(200, 100);
        p.stroke(0);
        p.pushMatrix();
        p.translate(location.x, location.y);
        p.rotate(theta);

        // Thrusters
        p.rectMode(CENTER);
        p.fill(0);
        p.rect(-r / 2, r * 2, r / 2, r);
        p.rect(r / 2, r * 2, r / 2, r);

        // Rocket body
        p.fill(175);
        p.beginShape();  // Original: beginShape(TRIANGLES) -- the shim's
                         // beginShape() always draws a convex polygon from
                         // its vertices, which for 3 points is a triangle.
        p.vertex(0, -r * 2);
        p.vertex(-r, r * 2);
        p.vertex(r, r * 2);
        p.endShape();

        p.popMatrix();
    }

    float getFitness() const { return fitness; }

    const DNA& getDNA() const { return dna; }

private:
    Sketch& p;
    PVector& target;
};
