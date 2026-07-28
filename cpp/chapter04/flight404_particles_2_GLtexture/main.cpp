// Updated version of flight404 Particle Emitter release 2 (GL texture variant)
// Uses advanced openGL direct calls that use display lists
// Thank you to Jeff Gentes for helping with this!
//
// This only works with Processing 1.5.1 as of now
//
// Robert Hodgin
// flight404.com
// barbariangroup.com
//
// PORTING NOTE: comparing this .pde against
// flight404_particles_2_simple's .pde, the two are functionally
// identical -- same Particle/Emitter/Nebula logic, same
// gravity/perlin/floor-bounce/split/nebula/trails behavior. The only
// differences are low-level OpenGL specifics that don't exist in this
// 2D SFML port at all:
//   - explicit `Texture`/`TextureIO` binding (com.sun.opengl.util.texture)
//     instead of Processing's implicit PImage handling
//   - a textured, GL_POLYGON floor plane drawn each frame (drawFloor())
//   - GL_QUAD_STRIP built via raw gl.glBegin()/glVertex3f() calls for
//     particle trails, instead of Processing's beginShape/vertex/endShape
//   - depth-buffer / depth-mask toggling around the floor pass
// None of that affects the particle-system logic itself, so this port
// reuses the exact same Settings/Particle/Emitter/Nebula as
// flight404_particles_2_simple (see that directory's main.cpp for the
// full list of what's approximated: no 3D camera, no textures, no
// image-sequence saving).

#include "noc/Sketch.h"
#include "Settings.h"
#include "Emitter.h"
#include <memory>

class Flight404Particles2GLTextureSketch : public Sketch {
public:
    Flight404Settings env;
    std::unique_ptr<Emitter> emitter;

    void setup() override {
        size(750, 750);

        // pov = new POV(this); mouse = new Cursor(); images = new Images();
        // texture binding (TextureIO) -- camera/cursor/textures omitted,
        // see notes above.

        emitter = std::make_unique<Emitter>(*this, env);
        env.gravity = PVector(0, 0.5f);
        env.floorLevel = 0;
    }

    void draw() override {
        background(0);

        // pov.exist(); mouse.exist(); drawFloor(); -- no camera/cursor/
        // textured floor in this port.

        emitter->exist();

        if (mouseIsPressed && mouseButtonCode == LEFT)
            emitter->addParticles(10);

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
    Flight404Particles2GLTextureSketch sketch;
    sketch.run(750, 750, "flight404 Particle Emitter (release 2, GL texture variant)");
    return 0;
}
