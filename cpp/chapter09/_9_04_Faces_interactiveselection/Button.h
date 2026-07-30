#pragma once

// Interactive Selection
// http://www.genarts.com/karl/papers/siggraph91.html
// Daniel Shiffman <http://www.shiffman.net>

#include <string>

#include "Rectangle.h"
#include "noc/Sketch.h"

class Button {
public:
    Rectangle r;             // Button's rectangle
    std::string txt;         // Button's text
    bool clickedOn = false;  // Did i click on it?
    bool rolloverOn = false; // Did i rollover it?

    Button(Sketch& p, int x, int y, int w, int h, const std::string& s) : r(x, y, w, h), p(p) {
        txt = s;
    }

    void display() {
        // Draw rectangle and text based on whether rollover or clicked
        p.rectMode(CORNER);
        p.stroke(0);
        p.noFill();
        if (rolloverOn) p.fill(0.5f * 255);
        if (clickedOn) p.fill(0);
        p.rect((float)r.x, (float)r.y, (float)r.width, (float)r.height);
        float b = 0.0f;
        if (clickedOn) b = 1;
        else if (rolloverOn) b = 0.2f;
        else b = 0;
        p.fill(b * 255);
        p.textAlign(LEFT);
        p.text(txt, (float)(r.x + 10), (float)(r.y + 14));
    }

    // Methods to check rollover, clicked, or released (must be called from appropriate
    // Places in draw, mousePressed, mouseReleased
    bool rollover(int mx, int my) {
        if (r.contains(mx, my)) rolloverOn = true;
        else rolloverOn = false;
        return rolloverOn;
    }

    bool clicked(int mx, int my) {
        if (r.contains(mx, my)) clickedOn = true;
        return clickedOn;
    }

    void released() {
        clickedOn = false;
    }

private:
    Sketch& p;
};
