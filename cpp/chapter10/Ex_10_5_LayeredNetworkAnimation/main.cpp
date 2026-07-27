// An animated drawing of a Neural Network
// Daniel Shiffman <http://www.shiffman.net>
// Nature of Code

#include <memory>

#include "noc/Sketch.h"
#include "Network.h"
#include "Neuron.h"

class LayeredNetworkAnimationSketch : public Sketch {
public:
    std::unique_ptr<Network> network;

    void setup() override {
        size(750, 200);
        smooth();

        // Create the Network object
        network = std::make_unique<Network>(width / 2, height / 2);

        int layers = 3;
        int inputs = 2;

        Neuron* output = network->createNeuron(250, 0);
        for (int i = 0; i < layers; i++) {
            for (int j = 0; j < inputs; j++) {
                float x = map(i, 0, layers, -300, 300);
                float y = map(j, 0, inputs - 1, -75, 75);
                Neuron* n = network->createNeuron(x, y);
                if (i > 0) {
                    for (int k = 0; k < inputs; k++) {
                        Neuron* prev = network->neurons[network->neurons.size() - inputs + k - j];
                        network->connect(prev, n, random(1));
                    }
                }
                if (i == layers - 1) {
                    network->connect(n, output, random(1));
                }
                network->addNeuron(n);
            }
        }
        network->addNeuron(output);
    }

    void draw() override {
        background(255);
        // Update and display the Network
        network->update();
        network->display(*this);

        // Every 30 frames feed in an input
        if (frameCount % 30 == 0) {
            network->feedforward(random(1), random(1));
        }
    }
};

int main() {
    LayeredNetworkAnimationSketch sketch;
    sketch.run(750, 200, "Example 10-5: Layered Network Animation");
    return 0;
}
