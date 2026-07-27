// Path Following
// Daniel Shiffman <http://www.shiffman.net>
// The Nature of Code

// Via Reynolds: // http://www.red3d.com/cwr/steer/PathFollow.html

#include "noc/Sketch.h"
#include "Path.h"
#include "Vehicle.h"

class Ex_6_06_PathFollowingSketch : public Sketch {
public:
    // Using this variable to decide whether to draw all the stuff
    bool debug = true;

    // A path object (series of connected points)
    Path* path = nullptr;

    // Two vehicles
    Vehicle* car1 = nullptr;
    Vehicle* car2 = nullptr;

    void setup() override {
        size(800, 200);
        smooth();

        // Call a function to generate new Path object
        newPath();

        // Each vehicle has different maxspeed and maxforce for demo purposes
        car1 = new Vehicle(*this, PVector(0, height / 2), 3, 0.1f);
        car2 = new Vehicle(*this, PVector(0, height / 2), 5, 0.2f);
    }

    void draw() override {
        background(255);
        // Display the path
        path->display();
        // The boids follow the path
        car1->follow(*path, debug);
        car2->follow(*path, debug);
        // Call the generic run method (update, borders, display, etc.)
        car1->run();
        car2->run();

        // Instructions
        fill(0);
        text("Hit space bar to toggle debugging lines.\nClick the mouse to generate a new path.", 10, height - 30);
    }

    void newPath() {
        // A path is a series of connected points
        // A more sophisticated path might be a curve
        delete path;
        path = new Path(*this);
        path->addPoint(0, height / 2);
        path->addPoint(random(0, width / 2), random(0, height));
        path->addPoint(random(width / 2, width), random(0, height));
        path->addPoint(width, height / 2);
    }

    void keyPressed() override {
        if (key == ' ') {
            debug = !debug;
        }
    }

    void mousePressed() override {
        newPath();
    }
};

int main() {
    Ex_6_06_PathFollowingSketch sketch;
    sketch.run(800, 200, "_6_06_PathFollowing");
    return 0;
}
