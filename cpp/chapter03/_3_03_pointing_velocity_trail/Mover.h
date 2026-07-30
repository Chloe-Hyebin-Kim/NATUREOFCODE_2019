#pragma once

#include "noc/PVector.h"
#include "noc/Sketch.h"

class Mover {
public:
    PVector location;
    PVector velocity;
    PVector acceleration;
    float topspeed;

    float xoff, yoff;

    float r = 16;

    explicit Mover(Sketch& p) : p(p) {
        location = PVector(p.width / 2, p.height / 2);
        velocity = PVector(0, 0);
        topspeed = 4;
        xoff = 1000;
        yoff = 0;
    }

    void update() {
        PVector mouse(p.mouseX, p.mouseY);
        PVector dir = PVector::sub(mouse, location);
        dir.normalize();
        dir.mult(0.5f);
        acceleration = dir;

        velocity.add(acceleration);
        velocity.limit(topspeed);
        location.add(velocity);
    }

    void display() {
        float theta = velocity.heading2D();

        p.stroke(0);
        p.strokeWeight(2);
        p.fill(127);
        p.pushMatrix();
        p.rectMode(CENTER);
        p.translate(location.x, location.y);
        p.rotate(theta);
        p.rect(0, 0, 30, 10);
        p.popMatrix();
    }

    void checkEdges() {
        if (location.x > p.width) {
            location.x = 0;
        } else if (location.x < 0) {
            location.x = p.width;
        }

        if (location.y > p.height) {
            location.y = 0;
        } else if (location.y < 0) {
            location.y = p.height;
        }
    }

private:
    Sketch& p;
};
