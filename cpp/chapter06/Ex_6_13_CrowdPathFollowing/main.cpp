// Crowd Path Following
// Daniel Shiffman <http://www.shiffman.net>
// The Nature of Code, Spring 2009

// Via Reynolds: http://www.red3d.com/cwr/steer/CrowdPath.html

#include <vector>

#include "noc/Sketch.h"
#include "Path.h"
#include "Vehicle.h"

class Ex_6_13_CrowdPathFollowingSketch : public Sketch {
public:
    // Using this variable to decide whether to draw all the stuff
    bool debug = false;

    // A path object (series of connected points)
    Path* path = nullptr;

    // Two vehicles
    std::vector<Vehicle> vehicles;

    void setup() override {
        size(720, 200);
        smooth();
        // Call a function to generate new Path object
        newPath();

        // We are now making random vehicles and storing them in an ArrayList
        for (int i = 0; i < 120; i++) {
            newVehicle(random(width), random(height));
        }
    }

    void draw() override {
        background(255);
        // Display the path
        path->display();

        for (Vehicle& v : vehicles) {
            // Path following and separation are worked on in this function
            v.applyBehaviors(vehicles, *path, debug);
            // Call the generic run method (update, borders, display, etc.)
            v.run();
        }

        // Instructions
        fill(0);
        textAlign(CENTER);
        text("Hit 'd' to toggle debugging lines.\nClick the mouse to generate new vehicles.", width / 2, height - 20);
    }

    void newPath() {
        // A path is a series of connected points
        // A more sophisticated path might be a curve
        delete path;
        path = new Path(*this);
        float offset = 30;
        path->addPoint(offset, offset);
        path->addPoint(width - offset, offset);
        path->addPoint(width - offset, height - offset);
        path->addPoint(width / 2, height - offset * 3);
        path->addPoint(offset, height - offset);
    }

    void newVehicle(float x, float y) {
        float maxspeed = random(2, 4);
        float maxforce = 0.3f;
        vehicles.emplace_back(*this, PVector(x, y), maxspeed, maxforce);
    }

    void keyPressed() override {
        if (key == 'd') {
            debug = !debug;
        }
    }

    void mousePressed() override {
        newVehicle(mouseX, mouseY);
    }
};

int main() {
    Ex_6_13_CrowdPathFollowingSketch sketch;
    sketch.run(720, 200, "Ex_6_13_CrowdPathFollowing");
    return 0;
}
