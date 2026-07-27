// Smoke Particle System
// Daniel Shiffman <http://www.shiffman.net>

// Example 4-8 (supplement): Circle vs Blob
//
// The original .pde is not an interactive sketch: setup() renders the
// "texture.png" image scaled to fill the canvas and save()s it as
// "blob.tif", then renders a solid white circle and save()s it as
// "circle.tif". draw() is empty, so in Processing the window is left
// showing whatever was drawn last in setup() -- the solid circle -- since
// Processing does not clear the canvas between frames unless background()
// is called in draw(). These two saved images were used side by side in
// the book to compare a hard-edged circle particle against a soft,
// alpha-masked "blob" particle.
//
// Ported behavior: loadImage()/save() aren't implemented by the SFML
// shim (see CONVERSION_GUIDE.md), and Sketch::run() clears the window
// every frame regardless of background() calls, so we can't reproduce
// "whatever setup() left on screen" the way Processing does. Instead we
// redraw the same final circle every frame in draw(), which reproduces
// the sketch's actual persisted visual output.

#include "noc/Sketch.h"

class CircleVsBlobSketch : public Sketch {
public:
    void setup() override {
        size(200, 200);
        smooth();
    }

    void draw() override {
        background(0);
        fill(255);
        noStroke();
        ellipse(100, 100, width, height);
    }
};

int main() {
    CircleVsBlobSketch sketch;
    sketch.run(200, 200, "Example 4-8 (supplement): Circle vs Blob");
    return 0;
}
