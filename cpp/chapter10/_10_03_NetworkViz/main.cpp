// A static drawing of a Neural Network
// Daniel Shiffman <http://www.shiffman.net>
// Nature of Code, Spring 2011

#include <memory>

#include "noc/Sketch.h"
#include "Network.h"
#include "Neuron.h"

class NetworkVizSketch : public Sketch {
public:
    std::unique_ptr<Network> network;

    // Create a bunch of Neurons
    Neuron a{-300, 0};
    Neuron b{0, 75};
    Neuron c{0, -75};
    Neuron d{300, 0};

    void setup() override {
        size(800, 200);
        smooth();

        // Create the Network object
        network = std::make_unique<Network>(width / 2, height / 2);

        // Connect them
        network->connect(&a, &b);
        network->connect(&a, &c);
        network->connect(&b, &d);
        network->connect(&c, &d);

        // Add them to the Network
        network->addNeuron(&a);
        network->addNeuron(&b);
        network->addNeuron(&c);
        network->addNeuron(&d);
    }

    void draw() override {
        background(255);
        // Draw the Network
        network->display(*this);
        noLoop();
    }
};

int main() {
    NetworkVizSketch sketch;
    sketch.run(800, 200, "Example 10-3: Network Viz");
    return 0;
}
