// The Nature of Code
// Daniel Shiffman

// Example 9: brute force timing test
// (Original .pde has no setup()/draw() -- it's a Processing "static mode"
// sketch whose whole body runs once, like the inside of setup(). It's a
// console benchmark with no drawing, so it's ported as a plain console
// program rather than a Sketch subclass.)

#include <chrono>
#include <iostream>

#include "noc/Compat.h"

int main() {
    auto start = std::chrono::steady_clock::now();
    auto millis = [&]() -> long {
        return std::chrono::duration_cast<std::chrono::milliseconds>(
                   std::chrono::steady_clock::now() - start)
            .count();
    };

    long now = millis();

    long passedTime = millis() - now;
    int count = 0;
    while (passedTime < 1000) {
        for (int i = 0; i < 33; i++) {
            float r = random(27);
            (void)r;
        }
        count++;
        passedTime = millis() - now;
    }
    std::cout << count << std::endl;

    return 0;
}
