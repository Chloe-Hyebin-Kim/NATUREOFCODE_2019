#pragma once

// Header-only base class that reproduces the subset of the Processing API
// used by the Nature of Code examples (size/background/fill/stroke/shapes/
// transforms/mouse & keyboard callbacks/noise/...), backed by SFML.
//
// A ported sketch subclasses Sketch, overrides setup()/draw() (and
// optionally mousePressed()/mouseDragged()/mouseReleased()/keyPressed()),
// and calls run() from main().

#include <SFML/Graphics.hpp>
#include <cmath>
#include <deque>
#include <string>
#include <vector>

#include "Compat.h"
#include "PVector.h"

enum { CORNER, CORNERS, CENTER, RADIUS };
enum { LEFT, RIGHT, TOP, BOTTOM, BASELINE };

class Sketch {
public:
    virtual ~Sketch() = default;

    int width = 100;
    int height = 100;

    float mouseX = 0, mouseY = 0;
    float pmouseX = 0, pmouseY = 0;
    bool mouseIsPressed = false;
    int mouseButtonCode = 0; // sf::Mouse::Button
    char key = 0;
    int keyCode = 0;
    long frameCount = 0;

    virtual void setup() {}
    virtual void draw() {}
    virtual void mousePressed() {}
    virtual void mouseReleased() {}
    virtual void mouseDragged() {}
    virtual void mouseMoved() {}
    virtual void keyPressed() {}
    virtual void keyReleased() {}

    void run(int w, int h, const std::string& title = "Nature of Code") {
        size(w, h);
        window_ = new sf::RenderWindow(sf::VideoMode(width, height), title);
        window_->setFramerateLimit(60);
        // Processing's canvas persists across frames unless the sketch
        // itself clears it (via background()) -- draw() is never called
        // against a pre-cleared buffer. A plain sf::RenderWindow is double
        // buffered, so drawing straight into it would alternate between two
        // stale buffers and flicker for any sketch that relies on that
        // persistence (trails, fading backgrounds, additive blending,
        // "static mode" drawings). Instead, all drawing goes to a single
        // persistent off-screen canvas_, which is then blitted to the
        // window every frame.
        canvas_.create(width, height);
        canvas_.clear(sf::Color::White);
        noise_.reseed();
        setup();

        while (window_->isOpen()) {
            sf::Event event;
            while (window_->pollEvent(event)) {
                handleEvent(event);
            }

            if (!noLoop_ || redrawRequested_) {
                redrawRequested_ = false;
                draw();
                canvas_.display();
                window_->draw(sf::Sprite(canvas_.getTexture()));
                window_->display();
                ++frameCount;
            }
        }
    }

public:
    // Drawing/transform/input helpers below are public (rather than
    // protected) so supporting classes (Mover, Particle, Vehicle, ...) can
    // take a `Sketch&` parameter and issue draw calls the same way the
    // original .pde code called Processing's global functions.

    // ---- setup ----------------------------------------------------------
    void size(int w, int h) { width = w; height = h; }
    void smooth() {}
    void noSmooth() {}
    void frameRate(float) {}
    void noLoop() { noLoop_ = true; }
    void loop() { noLoop_ = false; }
    void redraw() { redrawRequested_ = true; }

    // ---- color / style ----------------------------------------------------
    void background(float gray) { background(gray, gray, gray); }
    void background(float r, float g, float b, float a = 255) {
        // Drawn as a full-canvas rect (not canvas_.clear()) so that
        // background(gray, lowAlpha) fades previous frames instead of
        // wiping them -- exactly like Processing's background() does.
        sf::RectangleShape rect(sf::Vector2f(static_cast<float>(width), static_cast<float>(height)));
        rect.setPosition(0, 0);
        rect.setFillColor(toColor(r, g, b, a));
        canvas_.draw(rect, sf::RenderStates::Default);
    }

    void fill(float gray, float a = 255) { fill(gray, gray, gray, a); }
    void fill(float r, float g, float b, float a = 255) {
        fillEnabled_ = true;
        fillColor_ = toColor(r, g, b, a);
    }
    void noFill() { fillEnabled_ = false; }

    void stroke(float gray, float a = 255) { stroke(gray, gray, gray, a); }
    void stroke(float r, float g, float b, float a = 255) {
        strokeEnabled_ = true;
        strokeColor_ = toColor(r, g, b, a);
    }
    void noStroke() { strokeEnabled_ = false; }

    void strokeWeight(float w) { strokeWeight_ = w; }
    void rectMode(int mode) { rectMode_ = mode; }
    void ellipseMode(int mode) { ellipseMode_ = mode; }

    // ---- shapes ----------------------------------------------------------
    void ellipse(float x, float y, float w, float h) {
        float rx = w / 2.0f, ry = h / 2.0f;
        float cx = x, cy = y;
        applyMode(ellipseMode_, x, y, w, h, cx, cy, rx, ry);

        sf::CircleShape shape(1.0f);
        shape.setScale(rx, ry);
        shape.setOrigin(1.0f, 1.0f);
        shape.setPosition(cx, cy);
        styleShape(shape);
        canvas_.draw(shape, currentTransform());
    }

    void rect(float x, float y, float w, float h) {
        float rx = x, ry = y, rw = w, rh = h;
        applyRectMode(x, y, w, h, rx, ry, rw, rh);

        sf::RectangleShape shape(sf::Vector2f(rw, rh));
        shape.setPosition(rx, ry);
        styleShape(shape);
        canvas_.draw(shape, currentTransform());
    }

    void line(float x1, float y1, float x2, float y2) {
        sf::Vertex verts[2] = {
            sf::Vertex(sf::Vector2f(x1, y1), strokeEnabled_ ? strokeColor_ : sf::Color::Black),
            sf::Vertex(sf::Vector2f(x2, y2), strokeEnabled_ ? strokeColor_ : sf::Color::Black),
        };
        canvas_.draw(verts, 2, sf::Lines, currentTransform());
    }

    void point(float x, float y) {
        sf::Vertex v(sf::Vector2f(x, y), strokeEnabled_ ? strokeColor_ : sf::Color::Black);
        canvas_.draw(&v, 1, sf::Points, currentTransform());
    }

    void triangle(float x1, float y1, float x2, float y2, float x3, float y3) {
        sf::ConvexShape shape(3);
        shape.setPoint(0, sf::Vector2f(x1, y1));
        shape.setPoint(1, sf::Vector2f(x2, y2));
        shape.setPoint(2, sf::Vector2f(x3, y3));
        styleShape(shape);
        canvas_.draw(shape, currentTransform());
    }

    void quad(float x1, float y1, float x2, float y2, float x3, float y3, float x4, float y4) {
        sf::ConvexShape shape(4);
        shape.setPoint(0, sf::Vector2f(x1, y1));
        shape.setPoint(1, sf::Vector2f(x2, y2));
        shape.setPoint(2, sf::Vector2f(x3, y3));
        shape.setPoint(3, sf::Vector2f(x4, y4));
        styleShape(shape);
        canvas_.draw(shape, currentTransform());
    }

    void beginShape() { shapeVerts_.clear(); }
    void vertex(float x, float y) { shapeVerts_.push_back(sf::Vector2f(x, y)); }
    void endShape(bool close = false) {
        if (shapeVerts_.empty()) return;
        sf::ConvexShape shape(shapeVerts_.size());
        for (size_t i = 0; i < shapeVerts_.size(); ++i) shape.setPoint(i, shapeVerts_[i]);
        styleShape(shape);
        canvas_.draw(shape, currentTransform());
        shapeVerts_.clear();
    }

    // ---- transforms --------------------------------------------------------
    void pushMatrix() { transformStack_.push_back(transform_); }
    void popMatrix() {
        if (!transformStack_.empty()) {
            transform_ = transformStack_.back();
            transformStack_.pop_back();
        }
    }
    void translate(float x, float y) { transform_.translate(x, y); }
    void rotate(float angleRad) { transform_.rotate(degrees(angleRad)); }
    void scale(float s) { transform_.scale(s, s); }
    void scale(float sx, float sy) { transform_.scale(sx, sy); }
    void resetMatrix() { transform_ = sf::Transform::Identity; }

    // ---- text --------------------------------------------------------------
    void textSize(float s) { textSize_ = s; }
    void textAlign(int) {}
    void textFont(int) {}
    void text(const std::string& str, float x, float y) {
        if (!font_.getInfo().family.empty() || fontLoaded_) {
            sf::Text t(str, font_, static_cast<unsigned int>(textSize_));
            t.setPosition(x, y);
            t.setFillColor(fillEnabled_ ? fillColor_ : sf::Color::Black);
            canvas_.draw(t, currentTransform());
        }
    }
    void text(float value, float x, float y) { text(std::to_string(value), x, y); }
    void text(int value, float x, float y) { text(std::to_string(value), x, y); }

    // ---- input helpers reused by ported sketches ----------------------------
    float noise(float x, float y = 0.0f, float z = 0.0f) { return noise_.noise(x, y, z); }

    // Pixel/image helpers are not backed by SFML in this port; sketches that
    // rely on loadImage()/get()/set() pixel access should be adapted per-case.

private:
    sf::RenderWindow* window_ = nullptr;
    sf::RenderTexture canvas_;
    sf::Color fillColor_ = sf::Color::White;
    sf::Color strokeColor_ = sf::Color::Black;
    bool fillEnabled_ = true;
    bool strokeEnabled_ = true;
    float strokeWeight_ = 1.0f;
    int rectMode_ = CORNER;
    int ellipseMode_ = CENTER;
    float textSize_ = 12.0f;
    bool fontLoaded_ = false;
    sf::Font font_;
    bool noLoop_ = false;
    bool redrawRequested_ = false;

    sf::Transform transform_ = sf::Transform::Identity;
    std::vector<sf::Transform> transformStack_;
    std::vector<sf::Vector2f> shapeVerts_;

    PerlinNoise noise_;

    const sf::Transform& currentTransform() const { return transform_; }

    static sf::Color toColor(float r, float g, float b, float a) {
        auto c = [](float v) {
            return static_cast<sf::Uint8>(constrain(v, 0.0f, 255.0f));
        };
        return sf::Color(c(r), c(g), c(b), c(a));
    }

    template <typename Shape>
    void styleShape(Shape& shape) {
        if (fillEnabled_) {
            shape.setFillColor(fillColor_);
        } else {
            shape.setFillColor(sf::Color::Transparent);
        }
        if (strokeEnabled_) {
            shape.setOutlineColor(strokeColor_);
            shape.setOutlineThickness(strokeWeight_);
        } else {
            shape.setOutlineThickness(0);
        }
    }

    static void applyMode(int mode, float x, float y, float w, float h,
                           float& cx, float& cy, float& rx, float& ry) {
        switch (mode) {
            case CENTER:
                cx = x; cy = y; rx = w / 2.0f; ry = h / 2.0f;
                break;
            case RADIUS:
                cx = x; cy = y; rx = w; ry = h;
                break;
            case CORNER:
                cx = x + w / 2.0f; cy = y + h / 2.0f; rx = w / 2.0f; ry = h / 2.0f;
                break;
            case CORNERS:
                cx = (x + w) / 2.0f; cy = (y + h) / 2.0f;
                rx = std::fabs(w - x) / 2.0f; ry = std::fabs(h - y) / 2.0f;
                break;
            default:
                cx = x; cy = y; rx = w / 2.0f; ry = h / 2.0f;
        }
    }

    void applyRectMode(float x, float y, float w, float h,
                        float& rx, float& ry, float& rw, float& rh) {
        switch (rectMode_) {
            case CORNER:
                rx = x; ry = y; rw = w; rh = h;
                break;
            case CORNERS:
                rx = x; ry = y; rw = w - x; rh = h - y;
                break;
            case CENTER:
                rx = x - w / 2.0f; ry = y - h / 2.0f; rw = w; rh = h;
                break;
            case RADIUS:
                rx = x - w; ry = y - h; rw = w * 2.0f; rh = h * 2.0f;
                break;
            default:
                rx = x; ry = y; rw = w; rh = h;
        }
    }

    void handleEvent(const sf::Event& event) {
        switch (event.type) {
            case sf::Event::Closed:
                window_->close();
                break;
            case sf::Event::MouseMoved:
                pmouseX = mouseX;
                pmouseY = mouseY;
                mouseX = static_cast<float>(event.mouseMove.x);
                mouseY = static_cast<float>(event.mouseMove.y);
                if (mouseIsPressed) mouseDragged();
                else mouseMoved();
                break;
            case sf::Event::MouseButtonPressed:
                mouseIsPressed = true;
                mouseButtonCode = event.mouseButton.button;
                mouseX = static_cast<float>(event.mouseButton.x);
                mouseY = static_cast<float>(event.mouseButton.y);
                mousePressed();
                break;
            case sf::Event::MouseButtonReleased:
                mouseIsPressed = false;
                mouseX = static_cast<float>(event.mouseButton.x);
                mouseY = static_cast<float>(event.mouseButton.y);
                mouseReleased();
                break;
            case sf::Event::TextEntered:
                if (event.text.unicode < 128) {
                    key = static_cast<char>(event.text.unicode);
                    keyPressed();
                }
                break;
            case sf::Event::KeyPressed:
                keyCode = event.key.code;
                break;
            default:
                break;
        }
    }
};
