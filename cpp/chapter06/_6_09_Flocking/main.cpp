// Flocking
// Daniel Shiffman <http://www.shiffman.net>
// The Nature of Code, Spring 2009

// Demonstration of Craig Reynolds' "Flocking" behavior
// See: http://www.red3d.com/cwr/
// Rules: Cohesion, Separation, Alignment

// Click mouse to add boids into the system

#include "noc/Sketch.h"
#include "Flock.h"

class Ex_6_09_FlockingSketch : public Sketch {
public:
    Flock flock;

    void setup() override {
        size(800, 200);
        // Add an initial set of boids into the system
        for (int i = 0; i < 200; i++) {
            Boid b(*this, width / 2, height / 2);
            flock.addBoid(b);
        }
        smooth();
    }

    void draw() override {
        background(255);
        flock.run();

        // Instructions
        fill(0);
        //text("Drag the mouse to generate new boids.",10,height-16);
    }

    // Add a new boid into the System
    void mouseDragged() override {
        flock.addBoid(Boid(*this, mouseX, mouseY));
    }
};

int main() {
    Ex_6_09_FlockingSketch sketch;
    sketch.run(800, 200, "_6_09_Flocking");
    return 0;
}
