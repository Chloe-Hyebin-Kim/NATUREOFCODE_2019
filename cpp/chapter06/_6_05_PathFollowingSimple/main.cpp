// Path Following
// Daniel Shiffman <http://www.shiffman.net>
// The Nature of Code

// Path is a just a straight line in this example
// Via Reynolds: // http://www.red3d.com/cwr/steer/PathFollow.html

#include "noc/Sketch.h"
#include "Path.h"
#include "Vehicle.h"

class Ex_6_05_PathFollowingSimpleSketch : public Sketch {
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

        path = new Path(*this);

        // Each vehicle has different maxspeed and maxforce for demo purposes
        car1 = new Vehicle(*this, PVector(0, height / 2), 3, 0.05f);
        car2 = new Vehicle(*this, PVector(0, height / 2), 5, 0.1f);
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
        text("Hit space bar to toggle debugging lines.", 10, height - 30);
    }

    void keyPressed() override {
        if (key == ' ') {
            debug = !debug;
        }
    }
};

int main() {
    Ex_6_05_PathFollowingSimpleSketch sketch;
    sketch.run(800, 200, "_6_05_PathFollowingSimple");
    return 0;
}
