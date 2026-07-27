#pragma once

// Interactive Selection
// http://www.genarts.com/karl/papers/siggraph91.html
// Daniel Shiffman <http://www.shiffman.net>

// The class for our "face", contains DNA sequence, fitness value, position on screen

// Fitness Function f(t) = t (where t is "time" mouse rolls over face)

#include "DNA.h"
#include "Rectangle.h"
#include "noc/Sketch.h"

// Face objects are allocated one at a time (never copy-assigned in place --
// Population replaces them by constructing a brand new Face into a
// unique_ptr slot), so it's safe for this class to hold a Sketch& reference
// member the same way Mover.h does in the worked example.
class Face {
public:
    DNA dna;              // Face's DNA
    float fitness;        // How good is this face?
    float x, y;            // Position on screen
    int wh = 70;           // Size of square enclosing face
    bool rolloverOn = false;  // Are we rolling over this face?

    Rectangle r;

    // Create a new face
    Face(Sketch& p, const DNA& dna_, float x_, float y_)
        : dna(dna_), r((int)(x_ - 70 / 2), (int)(y_ - 70 / 2), 70, 70), p(p) {
        x = x_;
        y = y_;
        fitness = 1;
        // Using a java.awt.Rectangle-alike (see Rectangle.h)
    }

    // Display the face
    void display() {
        // We are using the face's DNA to pick properties for this face
        // such as: head size, color, eye position, etc.
        // Now, since every gene is a floating point between 0 and 1, we map the values
        float headR = map(dna.genes[0], 0, 1, 0, 70);
        // color(...) with colorMode(RGB,1.0) means components are 0..1;
        // the shim's fill()/stroke() expect 0..255, so we scale by 255.
        float cR = dna.genes[1] * 255, cG = dna.genes[2] * 255, cB = dna.genes[3] * 255;
        float eye_y = map(dna.genes[4], 0, 1, 0, 5);
        float eye_x = map(dna.genes[5], 0, 1, 0, 10);
        float eye_size = map(dna.genes[5], 0, 1, 0, 10);
        float eR = dna.genes[4] * 255, eG = dna.genes[5] * 255, eB = dna.genes[6] * 255;
        float mR = dna.genes[7] * 255, mG = dna.genes[8] * 255, mB = dna.genes[9] * 255;
        float mouth_y = map(dna.genes[5], 0, 1, 0, 25);
        float mouth_x = map(dna.genes[5], 0, 1, -25, 25);
        float mouthw = map(dna.genes[5], 0, 1, 0, 50);
        float mouthh = map(dna.genes[5], 0, 1, 0, 10);

        // Once we calculate all the above properties, we use those variables to draw rects, ellipses, etc.
        p.pushMatrix();
        p.translate(x, y);
        p.noStroke();

        // Draw the head
        p.smooth();
        p.fill(cR, cG, cB);
        p.ellipseMode(CENTER);
        p.ellipse(0, 0, headR, headR);

        // Draw the eyes
        p.fill(eR, eG, eB);
        p.rectMode(CENTER);
        p.rect(-eye_x, -eye_y, eye_size, eye_size);
        p.rect(eye_x, -eye_y, eye_size, eye_size);

        // Draw the mouth
        p.fill(mR, mG, mB);
        p.rectMode(CENTER);
        p.rect(mouth_x, mouth_y, mouthw, mouthh);

        // Draw the bounding box
        p.stroke(0.25f * 255);
        if (rolloverOn) p.fill(0, 0.25f * 255);
        else p.noFill();
        p.rectMode(CENTER);
        p.rect(0, 0, (float)wh, (float)wh);
        p.popMatrix();

        // Display fitness value
        p.textAlign(CENTER);
        if (rolloverOn) p.fill(0);
        else p.fill(0.25f * 255);
        p.text((int)fitness, x, y + 55);
    }

    float getFitness() const { return fitness; }

    const DNA& getDNA() const { return dna; }

    // Increment fitness if mouse is rolling over face
    void rollover(int mx, int my) {
        if (r.contains(mx, my)) {
            rolloverOn = true;
            fitness += 0.25f;
        } else {
            rolloverOn = false;
        }
    }

private:
    Sketch& p;
};
