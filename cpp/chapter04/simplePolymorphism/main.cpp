// Learning Processing
// Daniel Shiffman
// http://www.learningprocessing.com

// Example 22-2: Polymorphism

#include "noc/Sketch.h"
#include "Shape.h"
#include "Circle.h"
#include "Square.h"
#include <memory>
#include <vector>

class SimplePolymorphismSketch : public Sketch {
public:
    // One array of Shapes
    std::vector<std::unique_ptr<Shape>> shapes;

    void setup() override {
        size(200, 200);
        smooth();

        shapes.resize(30);
        for (size_t i = 0; i < shapes.size(); i++) {
            int r = static_cast<int>(random(2));
            // Randomly put either circles or squares in our array
            if (r == 0) {
                shapes[i] = std::make_unique<Circle>(*this, 100, 100, 10, random(255), 100);
            } else {
                shapes[i] = std::make_unique<Square>(*this, 100, 100, 10);
            }
        }
    }

    void draw() override {
        background(255);
        // Jiggle and display all shapes
        for (auto& shape : shapes) {
            shape->jiggle();
            shape->display();
        }
    }
};

int main() {
    SimplePolymorphismSketch sketch;
    sketch.run(200, 200, "Example 22-2: Polymorphism");
    return 0;
}
