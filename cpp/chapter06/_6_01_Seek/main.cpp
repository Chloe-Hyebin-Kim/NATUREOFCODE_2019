// Seek_Arrive
// Daniel Shiffman <http://www.shiffman.net>
// Nature of Code, Spring 2011

// Two "vehicles" follow the mouse position

// Implements Craig Reynold's autonomous steering behaviors
// One vehicle "seeks"
// One vehicle "arrives"
// See: http://www.red3d.com/cwr/

#include "noc/Sketch.h"
#include "Vehicle.h"

class Ex_6_01_SeekSketch : public Sketch {
public:
    Vehicle* v = nullptr;

    void setup() override {
        size(800, 200);
        v = new Vehicle(*this, width / 2, height / 2);
        smooth();
    }

    void draw() override {
        background(255);

        PVector mouse(mouseX, mouseY);

        // Draw an ellipse at the mouse location
        fill(200);
        stroke(0);
        strokeWeight(2);
        ellipse(mouse.x, mouse.y, 48, 48);

        // Call the appropriate steering behaviors for our agents
        v->seek(mouse);
        v->update();
        v->display();
    }
};

int main() {
    Ex_6_01_SeekSketch sketch;
    sketch.run(800, 200, "_6_01_Seek");
    return 0;
}
