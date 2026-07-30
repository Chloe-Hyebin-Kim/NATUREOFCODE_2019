#include <memory>

#include "noc/Sketch.h"
#include "Network.h"

class LayeredNetworkVizSketch : public Sketch {
public:
    std::unique_ptr<Network> network;

    void setup() override {
        size(640, 360);
        smooth();
        network = std::make_unique<Network>(*this, 4, 3, 1);
    }

    void draw() override {
        background(255);
        network->display(*this);
    }
};

int main() {
    LayeredNetworkVizSketch sketch;
    sketch.run(640, 360, "Layered Network Viz");
    return 0;
}
