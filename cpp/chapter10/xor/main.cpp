// Daniel Shiffman
// The Nature of Code
// http://www.shiffman.net/teaching/nature

// XOR Multi-Layered Neural Network Example
// Neural network code is all in the "code" folder (ported here as
// Neuron.h/InputNeuron.h/HiddenNeuron.h/OutputNeuron.h/Connection.h/Network.h)

// Note: the original used `size(400,400,OPENGL)` plus rotateX/rotateZ/box()
// to render a rotating 3D solution-space landscape, and createFont() /
// textFont() to draw a status overlay. The SFML-backed Sketch shim in this
// port doesn't implement 3D rendering or custom font loading (see
// cpp/CONVERSION_GUIDE.md), so this sketch runs as a plain 2D window: the
// landscape is drawn as a 2D heatmap (see Landscape.h) that still spins via
// a 2D rotation, and the status text calls are kept (p.text() is simply a
// no-op without a loaded font, exactly like the rest of this port).

#include <cmath>
#include <memory>
#include <sstream>
#include <vector>

#include "noc/Sketch.h"
#include "Landscape.h"
#include "Network.h"

class XorSketch : public Sketch {
public:
    std::vector<std::vector<float>> inputs;  // List of training input values
    std::unique_ptr<Network> nn;             // Neural Network Object
    long count = 0;                          // Total training interations
    std::unique_ptr<Landscape> land;         // Solution space
    float theta = 0.0f;                      // Angle of rotation

    void setup() override {
        size(400, 400);

        // Create a landscape object
        land = std::make_unique<Landscape>(20, 300, 300);

        nn = std::make_unique<Network>(2, 4);

        // Create a list of 4 training inputs
        inputs.clear();
        inputs.push_back({1, 0});
        inputs.push_back({0, 1});
        inputs.push_back({1, 1});
        inputs.push_back({0, 0});
    }

    void draw() override {
        int trainingIterationsPerFrame = 5;

        for (int i = 0; i < trainingIterationsPerFrame; i++) {
            // Pick a random training input
            int pick = (int)random((float)inputs.size());
            // Grab that input
            std::vector<float> inp = inputs[pick];
            // Compute XOR
            float known = 1;
            if ((inp[0] == 1.0f && inp[1] == 1.0f) || (inp[0] == 0 && inp[1] == 0)) known = 0;
            // Train that sucker!
            float result = nn->train(inp, known);
            (void)result;
            count++;
        }

        // Ok, visualize the solution space
        background(175);
        pushMatrix();
        translate(width / 2, height / 2 + 20);
        rotate(theta);

        // Put a little BOX on screen (drawn as a 2D square outline here --
        // see class/file comments on the lack of 3D support)
        pushMatrix();
        stroke(50);
        noFill();
        translate(-10, -10);
        rectMode(CENTER);
        rect(0, 0, 280, 280);
        rectMode(CORNER);
        popMatrix();

        // Draw the landscape
        land->calculate(*nn);
        land->render(*this);
        theta += 0.0025f;
        popMatrix();

        // Display overal neural net stats
        networkStatus();
    }

    void networkStatus() {
        float mse = 0.0f;

        fill(0);
        text("Your friendly neighborhood neural network solving XOR.", 10, 20);
        text("Total iterations: " + std::to_string(count), 10, 40);

        for (size_t i = 0; i < inputs.size(); i++) {
            std::vector<float> inp = inputs[i];
            float known = 1;
            if ((inp[0] == 1.0f && inp[1] == 1.0f) || (inp[0] == 0 && inp[1] == 0)) known = 0;
            float result = nn->feedForward(inp);
            mse += (result - known) * (result - known);
        }

        float rmse = std::sqrt(mse / 4.0f);
        std::ostringstream df;
        df.setf(std::ios::fixed);
        df.precision(3);
        df << rmse;
        text("Root mean squared error: " + df.str(), 10, 60);
    }
};

int main() {
    XorSketch sketch;
    sketch.run(400, 400, "XOR Multi-Layered Neural Network Example");
    return 0;
}
