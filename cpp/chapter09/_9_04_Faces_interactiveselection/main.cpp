// The Nature of Code
// Daniel Shiffman

// Interactive Selection
// http://www.genarts.com/karl/papers/siggraph91.html
// Daniel Shiffman <http://www.shiffman.net>

#include "Button.h"
#include "Population.h"
#include "noc/Sketch.h"

class FacesInteractiveSelectionSketch : public Sketch {
public:
    Population* population = nullptr;
    Button* button = nullptr;

    void setup() override {
        size(800, 200);
        // colorMode(RGB,1.0) -- the shim always works in 0..255; Face/Button
        // scale their 0..1 gene values by 255 before calling fill()/stroke().
        smooth();
        int popmax = 10;
        float mutationRate = 0.05f;  // A pretty high mutation rate here, our population is rather small we need to enforce variety
        // Create a population with a target phrase, mutation rate, and population max
        population = new Population(*this, mutationRate, popmax);
        // A simple button class
        button = new Button(*this, 15, 150, 160, 20, "evolve new generation");
    }

    void draw() override {
        background(255);
        // Display the faces
        population->display();
        population->rollover((int)mouseX, (int)mouseY);
        // Display some text
        textAlign(LEFT);
        fill(0);
        text("Generation #:" + std::to_string(population->getGenerations()), 15, 190);

        // Display the button
        button->display();
        button->rollover((int)mouseX, (int)mouseY);
    }

    // If the button is clicked, evolve next generation
    void mousePressed() override {
        if (button->clicked((int)mouseX, (int)mouseY)) {
            population->selection();
            population->reproduction();
        }
    }

    void mouseReleased() override {
        button->released();
    }
};

int main() {
    FacesInteractiveSelectionSketch sketch;
    sketch.run(800, 200, "Example 9-4: Faces, Interactive Selection");
    return 0;
}
