#pragma once

#include "noc/PVector.h"
#include "noc/Sketch.h"

// Simple Particle System
// Daniel Shiffman <http://www.shiffman.net>

// A simple Particle class
class Particle {
public:
    PVector loc;
    PVector vel;
    PVector acc;
    float lifespan;
    // Original texture.png is 32x32; stands in for img.width/img.height
    // since PImage/loadImage()/image()/tint() aren't implemented in the
    // SFML shim.
    static constexpr float imgWidth = 32;
    static constexpr float imgHeight = 32;

    // Another constructor (the one we are using here)
    Particle(Sketch& p, PVector l) : p(p) {
        // Boring example with constant acceleration
        acc = PVector(0, 0.05f, 0);
        vel = PVector(random(-1, 1), random(-1, 0), 0);
        vel.mult(2);
        loc = l.copy();
        lifespan = 255;
    }

    void run() {
        update();
        render();
    }

    // Method to update location
    void update() {
        vel.add(acc);
        loc.add(vel);
        lifespan -= 2.0f;
    }

    // Method to display
    void render() {
        // Original:
        //   imageMode(CENTER);
        //   tint(lifespan);
        //   image(img,loc.x,loc.y);
        // PImage/tint()/image() aren't implemented in the shim, so we draw
        // a grayscale circle sized to match the original 32x32 texture
        // instead, using the same `lifespan` value for both the
        // brightness and the alpha (the sketch's blendMode(ADD) is also
        // not wired up -- see the note in main.cpp -- so overlapping
        // particles blend via ordinary alpha compositing rather than
        // true additive glow).
        p.noStroke();
        p.fill(lifespan, lifespan, lifespan, lifespan);
        p.ellipse(loc.x, loc.y, imgWidth, imgHeight);
    }

    // Is the particle still useful?
    bool dead() {
        if (lifespan <= 0.0f) {
            return true;
        } else {
            return false;
        }
    }

private:
    Sketch& p;
};
