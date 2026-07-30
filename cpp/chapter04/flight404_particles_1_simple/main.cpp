// Updated version of flight404 Particle Emitter release 1
// This works with Processing 1.0
// All of the advanced openGL direct calls that use display lists, etc. have been stripped out
//
// February 28 2011
// Daniel Shiffman
//
// Source Code release 1
// Particle Emitter
//
// February 11th 2008
//
// Robert Hodgin
// flight404.com
// barbariangroup.com
//
// features (as ported to this 2D SFML shim -- see Particle.h/Emitter.h for
// the specific things that had to be approximated or dropped):
//           perlin noise flow fields
//           ribbon trails
//           mouse-follow particle emitter with gravity + floor bounce
//
// NOT ported (unsupported by the 2D shim / out of scope for this port):
//           3D camera & perspective (P3D/OPENGL context, Vec3D depth)
//           OpenGL additive blending / display lists
//           textured particle/emitter sprites (PImage/loadImage)
//
// Uses the very useful Vec3D library by Karsten Schmidt (toxi) in the
// original; ported here to the shim's 2D PVector.

#include "noc/Sketch.h"
#include "Settings.h"
#include "Emitter.h"
#include <memory>

class Flight404Particles1SimpleSketch : public Sketch {
public:
    Flight404Settings env;
    std::unique_ptr<Emitter> emitter;

    void setup() override {
        size(600, 600);

        // Loads in a particle image from the data folder. Image size should be a power of 2.
        // (loadImage() omitted -- see the note in Particle.h/Emitter.h)

        emitter = std::make_unique<Emitter>(*this, env);
        env.gravity = PVector(0, 0.35f);  // gravity vector
        env.floorLevel = 400;
    }

    void draw() override {
        background(0);

        emitter->exist();

        // If the mouse button is pressed, then add 10 new particles.
        if (mouseIsPressed) {
            if (env.ALLOWTRAILS && env.ALLOWFLOOR) {
                emitter->addParticles(5);
            } else {
                emitter->addParticles(10);
            }
        }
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
    }
};

int main() {
    Flight404Particles1SimpleSketch sketch;
    sketch.run(600, 600, "flight404 Particle Emitter (release 1, simple)");
    return 0;
}
