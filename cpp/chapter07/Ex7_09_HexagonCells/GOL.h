#pragma once

#include <cmath>
#include <vector>

#include "noc/Sketch.h"
#include "Cell.h"

class GOL {
public:
    float w = 20;
    float h = std::sin(radians(60.0f)) * w;
    int columns, rows;

    // Game of life board
    std::vector<std::vector<Cell*>> board;

    explicit GOL(Sketch& p) : p(p) {
        // Initialize rows, columns and set-up arrays
        columns = p.width / int(w * 3);
        rows = p.height / int(h);
        board.assign(columns, std::vector<Cell*>(rows, nullptr));
        init();
    }

    void init() {
        float h = std::sin(radians(60.0f)) * w;
        for (int i = 0; i < columns; i++) {
            for (int j = 0; j < rows; j++) {
                delete board[i][j];
                if (j % 2 == 0) board[i][j] = new Cell(p, i * w * 3, j * h, w);
                else board[i][j] = new Cell(p, i * w * 3 + w + h / 2, j * h, w);
            }
        }
    }

    // This is the easy part, just draw the cells, fill 255 for '1', fill 0 for '0'
    void display() {
        for (int i = 0; i < columns; i++) {
            for (int j = 0; j < rows; j++) {
                board[i][j]->display();
            }
        }
    }

private:
    Sketch& p;
};
