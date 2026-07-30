// Updated version of flight404 Particle Emitter release 2
// This works with Processing 1.0
// All of the advanced openGL direct calls that use display lists, etc. have been stripped out
//
// February 28 2011
// Daniel Shiffman
//
// Source Code release 2
// Particle Emitter
//
// Robert Hodgin
// flight404.com
// barbariangroup.com
//
// features (as ported to this 2D SFML shim -- see Settings.h/Particle.h/
// Emitter.h/Nebula.h for the specific things that had to be approximated
// or dropped):
//           perlin noise flow fields
//           ribbon trails
//           mouse-follow particle emitter with gravity + floor bounce
//           particles splitting into smaller particles on a hard bounce
//           "nebula" smoke puffs
//           approximated floor reflections
//
// NOT ported (unsupported by the 2D shim / out of scope for this port):
//           3D camera & perspective / mouse-drag orbit (POV/OCD camera)
//           OpenGL additive blending / display lists / textured floor
//           textured particle/emitter/corona/reflection sprites (PImage)
//           image-sequence saving ('s' key / saveFrame())
//
// Uses the very useful Vec3D library by Karsten Schmidt (toxi) in the
// original; ported here to the shim's 2D PVector.

#include "noc/Sketch.h"
#include "Settings.h"
#include "Emitter.h"
#include <memory>

class Flight404Particles2SimpleSketch : public Sketch {
public:
    Flight404Settings env;
    std::unique_ptr<Emitter> emitter;

    void setup() override {
        size(750, 750);

        // pov = new POV(this); mouse = new Cursor(); images = new Images();
        // -- camera/cursor/textures omitted, see notes above.

        emitter = std::make_unique<Emitter>(*this, env);
        env.gravity = PVector(0, 0.5f);
        env.floorLevel = 0;
    }

    void draw() override {
        background(0);

        // pov.exist(); mouse.exist(); -- no camera/cursor in this port.

        emitter->exist();

        if (mouseIsPressed && mouseButtonCode == LEFT)
            emitter->addParticles(2);

        // if( SAVING ) { saveFrame(...); } -- omitted, no frame capture.
    }

    void keyPressed() override {
        if (key == 'g' || key == 'G')
            env.ALLOWGRAVITY = !env.ALLOWGRAVITY;

        if (key == 'p' || key == 'P')
            env.ALLOWPERLIN = !env.ALLOWPERLIN;

        if (key == 't' || key == 'T')
            env.ALLOWTRAILS = !env.ALLOWTRAILS;

        if (key == 'f' || key == 'F')
            env.ALLOWFLOOR = !env.ALLOWFLOOR;

        if (key == 'n' || key == 'N')
            env.ALLOWNEBULA = !env.ALLOWNEBULA;

        // 's'/'S' (SAVING toggle) omitted -- no frame capture in this port.
    }

    // mousePressed()/mouseReleased() in the original toggle the camera's
    // right-mouse-drag orbit (pov.ISDRAGGING); omitted since there is no
    // 3D camera in this port.
};

int main() {
    Flight404Particles2SimpleSketch sketch;
    sketch.run(750, 750, "flight404 Particle Emitter (release 2, simple)");
    return 0;
}
