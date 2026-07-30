#pragma once

#include "noc/PVector.h"
#include "noc/Sketch.h"
#include <cmath>
#include <cstdlib>

// Simple Particle System
// Daniel Shiffman <http://www.shiffman.net>

// A simple Particle class, renders the particle as an image
// (this port falls back to a filled circle -- see the note in display()
// below -- since PImage/loadImage()/image()/tint() aren't backed by the
// SFML shim; sized to match the original 32x32 texture.png).

// Created 2 May 2005

namespace smoke_detail {
// Box-Muller transform, standing in for Java's Random.nextGaussian() (not
// provided by Compat.h), so the particle's initial velocity keeps the same
// statistical spread as the original.
inline float nextGaussian() {
    static bool haveSpare = false;
    static float spare;
    if (haveSpare) {
        haveSpare = false;
        return spare;
    }
    haveSpare = true;
    float u, v, s;
    do {
        u = random(-1.0f, 1.0f);
        v = random(-1.0f, 1.0f);
        s = u * u + v * v;
    } while (s >= 1.0f || s == 0.0f);
    float mul = std::sqrt(-2.0f * std::log(s) / s);
    spare = v * mul;
    return u * mul;
}
} // namespace smoke_detail

class Particle {
public:
    PVector loc;
    PVector vel;
    PVector acc;
    float lifespan;
    // Original texture.png is 32x32; stands in for img.width/img.height
    // since PImage isn't available.
    static constexpr float imgWidth = 32;
    static constexpr float imgHeight = 32;

    Particle(Sketch& p, PVector l) : p(p) {
        acc = PVector(0, 0);
        float vx = smoke_detail::nextGaussian() * 0.3f;
        float vy = smoke_detail::nextGaussian() * 0.3f - 1.0f;
        vel = PVector(vx, vy);
        loc = l.copy();
        lifespan = 100.0f;
    }

    void run() {
        update();
        render();
    }

    // Method to apply a force vector to the Particle object
    // Note we are ignoring "mass" here
    void applyForce(PVector f) {
        acc.add(f);
    }

    // Method to update location
    void update() {
        vel.add(acc);
        loc.add(vel);
        lifespan -= 2.5f;
        acc.mult(0); // clear Acceleration
    }

    // Method to display
    void render() {
        // Original:
        //   imageMode(CENTER);
        //   tint(255,lifespan);
        //   image(img,loc.x,loc.y);
        // PImage/tint()/image() aren't implemented in the shim, so we draw
        // a soft alpha-faded circle instead, matching the img.width/height
        // sized fallback that the book's own "_b" variant of this sketch
        // uses in place of the textured image.
        p.fill(255, lifespan);
        p.noStroke();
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
