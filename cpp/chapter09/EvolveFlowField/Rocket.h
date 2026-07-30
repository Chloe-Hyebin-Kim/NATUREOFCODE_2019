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
//
// `gridscale`, `maxforce`, `maxspeed`, and `diam` are sketch-level globals in
// the original .pde, read directly inside the class; since Rocket has no
// implicit access to the enclosing sketch's fields, they're passed in via
// the constructor and stored.
class Rocket {
public:
    // All of our physics stuff
    PVector location;
    PVector velocity;
    PVector acceleration;
    float r;
    float recordDist;

    float fitness = 0;
    DNA dna;

    bool stopped = false;  // Am I stuck?
    int finish;            // What was my finish? (first, second, etc. . . )

    // constructor
    Rocket(Sketch& p, Obstacle& target, int gridscale, float maxforce, float maxspeed, int diam,
           const PVector& l, const DNA& dna_)
        : dna(dna_), p(p), target(target), gridscale(gridscale), maxforce(maxforce), maxspeed(maxspeed), diam(diam) {
        acceleration = PVector();
        velocity = PVector();
        location = l.copy();
        r = 2;
        stopped = false;
        finish = 100000;  // Some high number to begin with
        recordDist = p.width;
    }

    // FITNESS FUNCTION
    // distance = distance from target
    // finish = what order did i finish (first, second, etc. . .)
    // f(distance,finish) =   (1.0f / finish^1.5) * (1.0f / distance^6);
    // a lower finish is rewarded (exponentially) and/or shorter distance to target (exponetially)
    void calcFitness() {
        float d = recordDist;
        if (d < diam / 2.0f) {
            d = 1.0f;
        }
        // Reward finishing faster and getting closer
        fitness = (1.0f / std::pow((float)finish, 1.5f)) * (1.0f / std::pow(d, 6));
    }

    void setFinish(int f) {
        finish = f;
    }

    // Run in relation to all the obstacles
    // If I'm stuck, don't bother updating or checking for intersection
    void run(std::vector<Obstacle>& o) {
        if (!stopped) {
            update();
            // If I hit an edge or an obstacle
            if ((borders()) || (obstacles(o))) {
                stopped = true;
            }
        }
        // Draw me!
        display();
    }

    // Did I hit an edge?
    bool borders() {
        if ((location.x < 0) || (location.y < 0) || (location.x > p.width) || (location.y > p.height)) {
            return true;
        } else {
            return false;
        }
    }

    // Did I make it to the target?
    bool finished() {
        float d = dist(location.x, location.y, target.location.x, target.location.y);
        if (d < recordDist) recordDist = d;
        if (target.contains(location)) {
            stopped = true;
            return true;
        }
        return false;
    }

    // Did I hit an obstacle?
    bool obstacles(std::vector<Obstacle>& o) {
        for (auto& obs : o) {
            if (obs.contains(location)) {
                return true;
            }
        }
        return false;
    }

    void update() {
        if (!finished()) {
            // Where are we?  Our location will tell us what steering vector to look up in our DNA;
            int x = (int)location.x / gridscale;
            int y = (int)location.y / gridscale;
            x = constrain(x, 0, p.width / gridscale - 1);   // Make sure we are not off the edge
            y = constrain(y, 0, p.height / gridscale - 1);  // Make sure we are not off the edge

            // Get the steering vector out of our genes in the right spot
            // We could do (desired - velocity) to be more in line with the Reynolds flow field following
            acceleration.add(dna.genes[x + y * (p.width / gridscale)]);

            // This is all the same stuff we've done before
            acceleration.mult(maxforce);
            velocity.add(acceleration);
            velocity.limit(maxspeed);
            location.add(velocity);
            acceleration.mult(0);
        }
    }

    void display() {
        // fill(0,150);
        // stroke(0);
        // ellipse(location.x,location.y,r,r);
        float theta = velocity.heading2D() + PI / 2;
        p.fill(200, 100);
        p.stroke(0);
        p.pushMatrix();
        p.translate(location.x, location.y);
        p.rotate(theta);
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

    // Renamed from the original `stopped()` to `isStopped()` because C++
    // cannot have a member function and a member field share the same name.
    bool isStopped() const { return stopped; }

private:
    Sketch& p;
    Obstacle& target;
    int gridscale;
    float maxforce;
    float maxspeed;
    int diam;
};
