#pragma once

// Re-implementing java.awt.Rectangle
// so JS mode works

class Rectangle {
public:
    int x;
    int y;
    int width;
    int height;

    Rectangle(int x_, int y_, int w, int h) {
        x = x_;
        y = y_;
        width = w;
        height = h;
    }

    bool contains(int px, int py) const {
        return (px > x && px < x + width && py > y && py < y + height);
    }
};
