// An animated drawing of a Neural Network
// Daniel Shiffman <http://www.shiffman.net>
// Nature of Code

#include <memory>

#include "noc/Sketch.h"
#include "Network.h"
#include "Neuron.h"

class NetworkAnimationSketch : public Sketch {
public:
    std::unique_ptr<Network> network;

    // Create a bunch of Neurons
    Neuron a{-350, 0};
    Neuron b{-200, 0};
    Neuron c{0, 75};
    Neuron d{0, -75};
    Neuron e{200, 0};
    Neuron f{350, 0};

    void setup() override {
        size(800, 200);
        smooth();

        // Create the Network object
        network = std::make_unique<Network>(width / 2, height / 2);

        // Connect them
        network->connect(&a, &b, 1);
        network->connect(&b, &c, random(1));
        network->connect(&b, &d, random(1));
        network->connect(&c, &e, random(1));
        network->connect(&d, &e, random(1));
        network->connect(&e, &f, 1);

        // Add them to the Network
        network->addNeuron(&a);
        network->addNeuron(&b);
        network->addNeuron(&c);
        network->addNeuron(&d);
        network->addNeuron(&e);
        network->addNeuron(&f);
    }

    void draw() override {
        background(255);
        // Update and display the Network
        network->update();
        network->display(*this);

        // Every 30 frames feed in an input
        if (frameCount % 30 == 0) {
            network->feedforward(random(1));
        }
    }
};

int main() {
    NetworkAnimationSketch sketch;
    sketch.run(800, 200, "Example 10-4: Network Animation");
    return 0;
}
