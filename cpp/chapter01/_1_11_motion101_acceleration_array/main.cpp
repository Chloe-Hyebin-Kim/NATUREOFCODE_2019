#include "noc/Sketch.h"
#include "Mover.h"
#include <vector>

class Motion101AccelerationArraySketch : public Sketch {
public:
    std::vector<Mover*> movers;

    void setup() override {
        size(800, 200);
        smooth();
        movers.resize(20);
        for (int i = 0; i < static_cast<int>(movers.size()); i++) {
            movers[i] = new Mover(*this);
        }
    }

    void draw() override {

        background(255);

        for (int i = 0; i < static_cast<int>(movers.size()); i++) {
            movers[i]->update();
            movers[i]->display();
        }
    }
};

int main() {
    Motion101AccelerationArraySketch sketch;
    sketch.run(800, 200, "Example 1-11: Motion 101 Acceleration Array");
    return 0;
}
