// Flow Field Following
// Daniel Shiffman <http://www.shiffman.net>
// The Nature of Code

// Via Reynolds: http://www.red3d.com/cwr/steer/FlowFollow.html

#include "noc/Sketch.h"
#include "FlowField.h"
#include "Vehicle.h"
#include <vector>

class FlowfieldSketch : public Sketch {
public:
    // Using this variable to decide whether to draw all the stuff
    bool debug = true;

    // Flowfield object
    FlowField* flowfield = nullptr;
    // A vector of vehicles (was an ArrayList<Vehicle> in the original)
    std::vector<Vehicle> vehicles;

    void setup() override {
        size(380, 200);
        smooth();
        // Make a new flow field with "resolution" of 16
        flowfield = new FlowField(*this, 20);
        // Make a whole bunch of vehicles with random maxspeed and maxforce values
        for (int i = 0; i < 120; i++) {
            vehicles.emplace_back(*this, PVector(random(width), random(height)), random(2, 5), random(0.1f, 0.5f));
        }
    }

    void draw() override {
        background(255);
        // Display the flowfield in "debug" mode
        if (debug) flowfield->display();
        // Tell all the vehicles to follow the flow field
        for (auto& v : vehicles) {
            v.follow(*flowfield);
            v.run();
        }

        // Instructions
        fill(0);
        //text("Hit space bar to toggle debugging lines.\nClick the mouse to generate a new flow field.",10,height-20);
    }

    void keyPressed() override {
        if (key == ' ') {
            debug = !debug;
        }
    }

    // Make a new flowfield
    void mousePressed() override {
        flowfield->init();
    }
};

int main() {
    FlowfieldSketch sketch;
    sketch.run(380, 200, "Flow Field Following");
    return 0;
}
