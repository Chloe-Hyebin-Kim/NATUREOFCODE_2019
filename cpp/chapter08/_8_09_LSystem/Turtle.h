#pragma once

#include <string>

#include "noc/Sketch.h"

/* Daniel Shiffman               */
/* http://www.shiffman.net       */

class Turtle {
public:
    std::string todo;
    float len;
    float theta;

    Turtle(Sketch& p, const std::string& s, float l, float t) : p(p) {
        todo = s;
        len = l;
        theta = t;
    }

    void render() {
        p.stroke(0, 175);
        for (size_t i = 0; i < todo.length(); i++) {
            char c = todo[i];
            if (c == 'F' || c == 'G') {
                p.line(0, 0, len, 0);
                p.translate(len, 0);
            } else if (c == '+') {
                p.rotate(theta);
            } else if (c == '-') {
                p.rotate(-theta);
            } else if (c == '[') {
                p.pushMatrix();
            } else if (c == ']') {
                p.popMatrix();
            }
        }
    }

    void setLen(float l) {
        len = l;
    }

    void changeLen(float percent) {
        len *= percent;
    }

    void setToDo(const std::string& s) {
        todo = s;
    }

private:
    Sketch& p;
};
