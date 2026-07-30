// Flow Field Following
// Daniel Shiffman <http://www.shiffman.net>
// The Nature of Code

// Via Reynolds: http://www.red3d.com/cwr/steer/FlowFollow.html

#include "noc/Sketch.h"
#include "FlowField.h"
// NOTE: the original directory also has a Vehicle.pde, but the sketch's
// setup()/draw() never actually instantiate or use a Vehicle -- it only
// displays the flow field itself. Ported faithfully: Vehicle.h exists
// (mirroring Vehicle.pde) but main.cpp doesn't use it either, exactly like
// the original.

class Ex_6_04_FlowFiguresSketch : public Sketch {
public:
    FlowField* flowfield = nullptr;

    void setup() override {
        size(1800, 60 * 9);
        smooth();
        // Make a new flow field with "resolution" of 60
        flowfield = new FlowField(*this, 60);
        // NOTE: original also does:
        //   arrow = loadShape("arrow.svg");
        //   a = loadImage("arrow60.png");
        // loadShape()/loadImage() aren't backed by the Sketch shim (no
        // PImage/PShape support), and FlowField::display() here draws the
        // vectors as line arrows instead of the image sprite -- see the
        // comment in FlowField.h.
    }

    void draw() override {
        background(255);
        // Display the flowfield in "debug" mode
        translate(30, 30);
        flowfield->display();
        // saveFrame("ch6_exc6.png"); -- frame capture omitted, not supported by the shim
        noLoop();
    }

    // Make a new flowfield
    void mousePressed() override {
        flowfield->init();
    }
};

int main() {
    Ex_6_04_FlowFiguresSketch sketch;
    sketch.run(1800, 60 * 9, "_6_04_Flow_Figures");
    return 0;
}
