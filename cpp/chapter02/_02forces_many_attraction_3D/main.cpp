// The Nature of Code
// Daniel Shiffman

// Example: Forces Many Attraction 3D

// The original .pde runs in P3D/OPENGL (`size(800,200,OPENGL)`), uses
// sphere()/lights()/sphereDetail()/rotateY() for a rotating 3D scene. None
// of that is implemented in the Sketch shim (no 3D renderer). The physics
// (PVector positions/velocities/accelerations, all with a real z component)
// is ported faithfully; rendering is simplified to a 2D projection that just
// draws each body's (x, y) position as a flat circle and drops z, lights(),
// sphereDetail(), and rotateY() entirely (see Mover.h/Attractor.h).

#include "noc/Sketch.h"
#include "Mover.h"
#include "Attractor.h"
#include <vector>

class ForcesManyAttraction3DSketch : public Sketch {
public:
    std::vector<Mover*> movers;
    Attractor* a = nullptr;

    // Was used to drive rotateY(angle) for the 3D rotation; kept for
    // fidelity with the original source even though nothing in the 2D
    // projection responds to it anymore.
    float angle = 0;

    void setup() override {
        size(800, 200);
        smooth();
        background(255);
        movers.resize(10);
        for (int i = 0; i < static_cast<int>(movers.size()); i++) {
            movers[i] = new Mover(*this, random(0.1f, 2),
                                   random(-width / 2.0f, width / 2.0f),
                                   random(-height / 2.0f, height / 2.0f),
                                   random(-100, 100));
        }
        a = new Attractor(*this);
    }

    void draw() override {
        background(0);
        // sphereDetail(8); lights(); -- no 3D renderer in the shim, omitted
        pushMatrix();
        translate(width / 2, height / 2);
        // rotateY(angle); -- no 3D renderer in the shim, omitted

        a->display();

        for (int i = 0; i < static_cast<int>(movers.size()); i++) {
            PVector force = a->attract(*movers[i]);
            movers[i]->applyForce(force);

            movers[i]->update();
            movers[i]->display();
        }

        popMatrix();

        angle += 0.003f;
    }
};

int main() {
    ForcesManyAttraction3DSketch sketch;
    sketch.run(800, 200, "Example: Forces Many Attraction 3D");
    return 0;
}
