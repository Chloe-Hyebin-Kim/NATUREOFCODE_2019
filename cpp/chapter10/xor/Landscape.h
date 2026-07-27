#pragma once

#include <vector>

#include "noc/Sketch.h"
#include "Network.h"

// Daniel Shiffman
// <http://www.shiffman.net>
// "Landscape" example

// Note: the original .pde rendered this as a rotating 3D quad mesh using
// Processing's OPENGL renderer (translate/rotateX/rotateZ with a z
// coordinate, per-vertex fill colors via beginShape(QUADS)). The
// SFML-backed Sketch shim used in this port doesn't implement 3D
// rendering (see cpp/CONVERSION_GUIDE.md), so `render()` below draws the
// exact same height-field data computed by `calculate()` as a flat 2D
// grid of shaded rectangles (a top-down heatmap) instead of a rotating
// 3D mesh. The neural-network solution-space data itself is unchanged.
class Landscape {
public:
    int scl;         // size of each cell
    int w, h;        // width and height of thingie
    int rows, cols;  // number of rows and columns
    std::vector<std::vector<float>> z;  // using an array to store all the height values

    Landscape(int scl_, int w_, int h_) : scl(scl_), w(w_), h(h_) {
        cols = w / scl;
        rows = h / scl;
        z.assign(cols, std::vector<float>(rows, 0.0f));
    }

    // Calculate height values (based off a neural netork)
    void calculate(Network& nn) {
        float x = 0;
        float dx = 1.0f / cols;
        for (int i = 0; i < cols; i++) {
            float y = 0;
            float dy = 1.0f / rows;
            for (int j = 0; j < rows; j++) {
                std::vector<float> input = {x, y};
                float result = nn.feedForward(input);
                z[i][j] = z[i][j] * 0.95f + 0.05f * (result * 280.0f - 140.0f);
                y += dy;
            }
            x += dx;
        }
    }

    // Render landscape as a 2D grid of shaded cells (see class comment for
    // why this differs from the original's rotating 3D quad mesh).
    void render(Sketch& p) {
        p.noStroke();
        for (int x = 0; x < (int)z.size() - 1; x++) {
            for (int y = 0; y < (int)z[x].size() - 1; y++) {
                // Each cell's color is determined by the height value
                // (the original averaged 4 per-vertex colors across a quad;
                // here one fill color per cell stands in for that).
                p.fill(z[x][y] + 127, 220);
                p.rect(x * scl - w / 2, y * scl - h / 2, scl, scl);
            }
        }
    }
};
