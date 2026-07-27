// Nature of Code 2011
// Daniel Shiffman
// Chapter 3: Oscillation
// Mover attached to spring connection
// PVector
// http://www.shiffman.net

#include "noc/Sketch.h"
#include "Bob.h"
#include "Spring.h"
#include <memory>

class SpringSketch : public Sketch {
public:
    // Mover object
    std::unique_ptr<Bob> bob;

    // Spring object
    std::unique_ptr<Spring> spring;

    void setup() override {
        size(800, 200);
        smooth();
        // Create objects at starting location
        // Note third argument in Spring constructor is "rest length"
        spring = std::make_unique<Spring>(*this, width / 2, 10, 100);
        bob = std::make_unique<Bob>(*this, width / 2, 100);
    }

    void draw() override {
        background(255);
        // Apply a gravity force to the bob
        PVector gravity(0, 2);
        bob->applyForce(gravity);

        // Connect the bob to the spring (this calculates the force)
        spring->connect(*bob);
        // Constrain spring distance between min and max
        spring->constrainLength(*bob, 30, 200);

        // Update bob
        bob->update();
        // If it's being dragged
        bob->drag(mouseX, mouseY);

        // Draw everything
        spring->displayLine(*bob); // Draw a line between spring and bob
        bob->display();
        spring->display();

        fill(0);
        text("click on bob to drag", 10, height - 5);
    }

    // For mouse interaction with bob

    void mousePressed() override {
        bob->clicked(mouseX, mouseY);
    }

    void mouseReleased() override {
        bob->stopDragging();
    }
};

int main() {
    SpringSketch sketch;
    sketch.run(800, 200, "Chapter 3: Spring");
    return 0;
}
