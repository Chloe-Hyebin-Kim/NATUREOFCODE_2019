// Learning Processing
// Daniel Shiffman
// http://www.learningprocessing.com

// Example 22-1: Inheritance

// Object oriented programming allows us to defi ne classes in terms of other classes.
// A class can be a subclass (aka "child") of a super class (aka "parent").
// This is a simple example demonstrating this concept, known as "inheritance."

#include "noc/Sketch.h"
#include "Square.h"
#include "Circle.h"
#include <memory>

class SimpleInheritanceSketch : public Sketch {
public:
    std::unique_ptr<Square> s;
    std::unique_ptr<Circle> c;

    void setup() override {
        size(200, 200);
        smooth();
        // A square and circle
        s = std::make_unique<Square>(*this, 75, 75, 10);
        c = std::make_unique<Circle>(*this, 125, 125, 20, 175);
    }

    void draw() override {
        background(255);
        c->jiggle();
        s->jiggle();
        c->display();
        s->display();
    }
};

int main() {
    SimpleInheritanceSketch sketch;
    sketch.run(200, 200, "Example 22-1: Inheritance");
    return 0;
}
