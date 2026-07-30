#pragma once

// Pathfinding w/ Genetic Algorithms
// Daniel Shiffman <http://www.shiffman.net>

// Rocket class -- this is just like our Boid / Particle class
// the only difference is that it has DNA & fitness

#include <cmath>
#include <vector>

#include "DNA.h"
#include "Obstacle.h"
#include "noc/PVector.h"
#include "noc/Sketch.h"

// Rocket objects are allocated one at a time (never copy-assigned in place --
// Population replaces them by constructing a brand new Rocket into a
// unique_ptr slot), so it's safe for this class to hold Sketch&/Obstacle&
// reference members the same way Mover.h does in the worked example.
class Rocket {
public:
    // All of our physics stuff
    PVector location;
    PVector velocity;
    PVector acceleration;

    // Size
    float r;

    // How close did it get to the target
    float recordDist;

    // Fitness and DNA
    float fitness = 0;
    DNA dna;
    // To count which force we're on in the genes
    int geneCounter = 0;

    bool hitObstacle = false;  // Am I stuck on an obstacle?
    bool hitTarget = false;    // Did I reach the target
    int finishTime;            // What was my finish time?

    // constructor
    // `target` is a reference to the sketch's target Obstacle (mutated in
    // place by mousePressed()) since the original .pde reads the global
    // `target` variable directly inside the class.
    Rocket(Sketch& p, Obstacle& target, const PVector& l, const DNA& dna_, int totalRockets)
        : dna(dna_), p(p), target(target) {
        acceleration = PVector();
        velocity = PVector();
        location = l.copy();
        r = 4;
        finishTime = 0;      // We're going to count how long it takes to reach target
        recordDist = 10000;  // Some high number that will be beat instantly
        (void)totalRockets;
    }

    // FITNESS FUNCTION
    // distance = distance from target
    // finish = what order did i finish (first, second, etc. . .)
    // f(distance,finish) =   (1.0f / finish^1.5) * (1.0f / distance^6);
    // a lower finish is rewarded (exponentially) and/or shorter distance to target (exponetially)
    // Renamed from the original `fitness()` to `calcFitness()` because C++
    // cannot have a member function and a member field share the same name.
    void calcFitness() {
        if (recordDist < 1) recordDist = 1;

        // Reward finishing faster and getting close
        fitness = (1.0f / (finishTime * recordDist));

        // Make the function exponential
        fitness = std::pow(fitness, 4);

        if (hitObstacle) fitness *= 0.1f;  // lose 90% of fitness hitting an obstacle
        if (hitTarget) fitness *= 2;       // twice the fitness for finishing!
    }

    // Run in relation to all the obstacles
    // If I'm stuck, don't bother updating or checking for intersection
    void run(std::vector<Obstacle>& os) {
        if (!hitObstacle && !hitTarget) {
            applyForce(dna.genes[geneCounter]);
            geneCounter = (geneCounter + 1) % (int)dna.genes.size();
            update();
            // If I hit an edge or an obstacle
            obstacles(os);
        }
        // Draw me!
        if (!hitObstacle) {
            display();
        }
    }

    // Did I make it to the target?
    void checkTarget() {
        float d = dist(location.x, location.y, target.location.x, target.location.y);
        if (d < recordDist) recordDist = d;

        if (target.contains(location) && !hitTarget) {
            hitTarget = true;
        } else if (!hitTarget) {
            finishTime++;
        }
    }

    // Did I hit an obstacle?
    void obstacles(std::vector<Obstacle>& os) {
        for (auto& obs : os) {
            if (obs.contains(location)) {
                hitObstacle = true;
            }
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
        // background(255,0,0);
        float theta = velocity.heading2D() + PI / 2;
        p.fill(200, 100);
        p.stroke(0);
        p.strokeWeight(1);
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
        p.beginShape();  // Original: beginShape(TRIANGLES) -- with 3 points
                         // the shim's convex-polygon beginShape draws the
                         // same triangle.
        p.vertex(0, -r * 2);
        p.vertex(-r, r * 2);
        p.vertex(r, r * 2);
        p.endShape();

        p.popMatrix();
    }

    float getFitness() const { return fitness; }

    const DNA& getDNA() const { return dna; }

    bool stopped() const { return hitObstacle; }

private:
    Sketch& p;
    Obstacle& target;
};
