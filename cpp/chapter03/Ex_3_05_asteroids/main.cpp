// Nature of Code 2011
// Daniel Shiffman
// Chapter 3: Asteroids exercise
// http://www.shiffman.net

#include "noc/Sketch.h"
#include "Spaceship.h"
#include <memory>

class AsteroidsSketch : public Sketch {
public:
    // Mover object
    std::unique_ptr<Spaceship> ship;

    void setup() override {
        size(750, 200);
        smooth();
        ship = std::make_unique<Spaceship>(*this);
    }

    void draw() override {
        background(255);

        // Update location
        ship->update();
        // Wrap edges
        ship->wrapEdges();
        // Draw ship
        ship->display();

        fill(0);
        text("left right arrows to turn, z to thrust", 10, height - 5);

        // Turn or thrust the ship depending on what key is pressed.
        // The original .pde polled Processing's `keyPressed`/`keyCode`/CODED
        // globals; this shim doesn't track continuous key state the same
        // way, so we poll SFML's keyboard state directly for the same
        // "held key" behavior.
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left)) {
            ship->turn(-0.03f);
        } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) {
            ship->turn(0.03f);
        } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Z)) {
            ship->thrust();
        }
    }
};

int main() {
    AsteroidsSketch sketch;
    sketch.run(750, 200, "Chapter 3: Asteroids exercise");
    return 0;
}
