/**
 * Acceleration with Vectors
 * by Daniel Shiffman.
 *
 * Demonstration of the basics of motion with vector.
 * A "Mover" object stores location, velocity, and acceleration as vectors
 * The motion is controlled by affecting the acceleration (in this case towards the mouse)
 */

#include "noc/Sketch.h"
#include "Mover.h"

class Motion101AccelerationSketch : public Sketch {
public:
    // A Mover object
    Mover* mover = nullptr;

    void setup() override {
        size(800, 200);
        smooth();
        mover = new Mover(*this);
    }

    void draw() override {
        background(255);

        // Update the location
        mover->update();
        // Display the Mover
        mover->display();
    }
};

int main() {
    Motion101AccelerationSketch sketch;
    sketch.run(800, 200, "Acceleration with Vectors");
    return 0;
}
