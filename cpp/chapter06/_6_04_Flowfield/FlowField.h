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
        // (noiseSeed() isn't implemented by the Sketch shim's noise(); we
        // just re-derive a fresh field from the current noise state.)
        float xoff = 0;
        for (int i = 0; i < cols; i++) {
            float yoff = 0;
            for (int j = 0; j < rows; j++) {
                float theta = map(p.noise(xoff, yoff), 0, 1, 0, TWO_PI);
                // Polar to cartesian coordinate transformation to get x and y components of the vector
                field[i][j] = PVector(cos(theta), sin(theta));
                yoff += 0.1f;
            }
            xoff += 0.1f;
        }
    }

    // Draw every vector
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
        //line(len,0,len-arrowsize,+arrowsize/2);
        //line(len,0,len-arrowsize,-arrowsize/2);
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
