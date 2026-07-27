// Pendulum
// Daniel Shiffman <http://www.shiffman.net>

// A simple pendulum simulation
// Given a pendulum with an angle theta (0 being the pendulum at rest) and a radius r
// we can use sine to calculate the angular component of the gravitational force.

// Gravity Force = Mass * Gravitational Constant;
// Pendulum Force = Gravity Force * sine(theta)
// Angular Acceleration = Pendulum Force / Mass = gravitational acceleration * sine(theta);

// Note this is an ideal world scenario with no tension in the
// pendulum arm, a more realistic formula might be:
// Angular Acceleration = (g / R) * sine(theta)

// For a more substantial explanation, visit:
// http://www.myphysicslab.com/pendulum1.html

#include "noc/Sketch.h"
#include "Pendulum.h"
#include <memory>

class PendulumExampleSketch : public Sketch {
public:
    std::unique_ptr<Pendulum> p_;

    void setup() override {
        size(800, 200);
        smooth();

        // Make a new Pendulum with an origin location and armlength
        p_ = std::make_unique<Pendulum>(*this, PVector(width / 2, 0), 175);
    }

    void draw() override {
        background(255);
        p_->go();
    }

    void mousePressed() override {
        p_->clicked(mouseX, mouseY);
    }

    void mouseReleased() override {
        p_->stopDragging();
    }
};

int main() {
    PendulumExampleSketch sketch;
    sketch.run(800, 200, "Pendulum Example");
    return 0;
}
