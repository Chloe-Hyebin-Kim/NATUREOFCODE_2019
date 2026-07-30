#pragma once

// Flow Field Following
// Daniel Shiffman <http://www.shiffman.net>
// The Nature of Code, Spring 2011

#include <vector>

#include "noc/PVector.h"
#include "noc/Sketch.h"

class FlowField {
public:
    // A flow field is a two dimensional array of PVectors
    std::vector<std::vector<PVector>> field;
    int cols, rows; // Columns and Rows
    int resolution; // How large is each "cell" of the flow field

    FlowField(Sketch& p, int r) : p(p) {
        resolution = r;
        // Determine the number of columns and rows based on sketch's width and height
        cols = p.width / resolution;
        rows = p.height / resolution;
        field.assign(cols, std::vector<PVector>(rows));
        init();
    }

    void init() {
        // Reseed noise so we get a new flow field every time
        // (noiseSeed() isn't implemented by the Sketch shim; the field
        // below doesn't actually use noise, matching the original which
        // has the noise-based theta computation commented out in favor of
        // a simple radial vector field.)
        float xoff = 0;
        for (int i = 0; i < cols; i++) {
            float yoff = 0;
            for (int j = 0; j < rows; j++) {
                //float theta = random(TWO_PI);
                //float theta = map(noise(xoff,yoff),0,1,0,TWO_PI);
                float x = i * resolution;
                float y = j * resolution;
                PVector v(p.width / 2.0f - x, -y);
                v.normalize();
                // Polar to cartesian coordinate transformation to get x and y components of the vector
                field[i][j] = v; // PVector(cos(theta),sin(theta));
                yoff += 0.1f;
            }
            xoff += 0.1f;
        }
    }

    // Draw every vector
    //
    // NOTE: the original renders each flow-field cell as an arrow image
    // (image(a,0,0) with imageMode(CENTER)) loaded via loadImage(). The
    // Sketch shim doesn't back PImage/loadImage()/image(), so this port
    // instead uses the line-based arrow renderer the original .pde already
    // includes (drawVector(), commented out there) -- same information,
    // just drawn with primitive lines instead of a raster arrow sprite.
    void display() {
        for (int i = 0; i < cols; i++) {
            for (int j = 0; j < rows; j++) {
                drawVector(field[i][j], i * resolution, j * resolution, resolution - 2);
            }
        }
    }

    // Renders a vector object 'v' as an arrow and a location 'x,y'
    void drawVector(const PVector& v, float x, float y, float scayl) {
        p.pushMatrix();
        float arrowsize = 4;
        // Translate to location to render vector
        p.translate(x, y);
        p.stroke(0, 100);
        // Call vector heading function to get direction (note that pointing up is a heading of 0) and rotate
        p.rotate(v.heading2D());
        // Calculate length of vector & scale it to be bigger or smaller if necessary
        float len = v.mag() * scayl;
        // Draw three lines to make an arrow (draw pointing up since we've rotate to the proper direction)
        p.line(0, 0, len, 0);
        p.line(len, 0, len - arrowsize, +arrowsize / 2);
        p.line(len, 0, len - arrowsize, -arrowsize / 2);
        p.popMatrix();
    }

    PVector lookup(const PVector& lookupVec) {
        int column = static_cast<int>(constrain(lookupVec.x / resolution, 0.0f, (float)(cols - 1)));
        int row = static_cast<int>(constrain(lookupVec.y / resolution, 0.0f, (float)(rows - 1)));
        return field[column][row].copy();
    }

private:
    Sketch& p;
};
