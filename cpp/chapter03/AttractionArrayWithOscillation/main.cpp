// Attraction Array with Oscillating objects around each Crawler
// Daniel Shiffman <http://www.shiffman.net>
// Nature of Code, Spring 2012

// Click and drag attractive body to move throughout space

#include "noc/Sketch.h"
#include "Attractor.h"
#include "Crawler.h"
#include <memory>
#include <vector>

class AttractionArrayWithOscillationSketch : public Sketch {
public:
    std::vector<std::unique_ptr<Crawler>> crawlers;
    std::unique_ptr<Attractor> a;

    void setup() override {
        size(640, 360);
        smooth();

        // Some random bodies
        for (int i = 0; i < 6; i++) {
            crawlers.push_back(std::make_unique<Crawler>(*this));
        }
        // Create an attractive body
        a = std::make_unique<Attractor>(*this, PVector(width / 2, height / 2), 20, 0.4f);
    }

    void draw() override {
        background(255);
        a->rollover(mouseX, mouseY);
        a->go();

        for (auto& crawler : crawlers) {
            // Calculate a force exerted by "attractor" on "Crawler"
            PVector f = a->attract(*crawler);
            // Apply that force to the Crawler
            crawler->applyForce(f);
            // Update and render
            crawler->update();
            crawler->display();
        }
    }

    void mousePressed() override {
        a->clicked(mouseX, mouseY);
    }

    void mouseReleased() override {
        a->stopDragging();
    }
};

int main() {
    AttractionArrayWithOscillationSketch sketch;
    sketch.run(640, 360, "Attraction Array with Oscillation");
    return 0;
}
