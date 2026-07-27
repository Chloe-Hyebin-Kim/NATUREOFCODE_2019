#pragma once

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <vector>

// Free functions mirroring Processing's global helper functions, so ported
// sketches can keep calling random(), map(), constrain(), noise(), etc.
// exactly as the original .pde code did.

constexpr float PI = 3.14159265358979323846f;
constexpr float HALF_PI = PI / 2.0f;
constexpr float QUARTER_PI = PI / 4.0f;
constexpr float TWO_PI = PI * 2.0f;

inline float random(float high) {
    return (static_cast<float>(std::rand()) / static_cast<float>(RAND_MAX)) * high;
}
inline float random(float low, float high) {
    return low + random(high - low);
}
inline int randomInt(int low, int high) {
    return low + std::rand() % (high - low + 1);
}
inline void randomSeed(unsigned int seed) {
    std::srand(seed);
}

inline float constrain(float v, float lo, float hi) {
    return std::min(std::max(v, lo), hi);
}
inline int constrain(int v, int lo, int hi) {
    return std::min(std::max(v, lo), hi);
}

inline float lerp(float a, float b, float amt) {
    return a + (b - a) * amt;
}

inline float map(float value, float start1, float stop1, float start2, float stop2) {
    return start2 + (stop2 - start2) * ((value - start1) / (stop1 - start1));
}

inline float dist(float x1, float y1, float x2, float y2) {
    return std::sqrt((x2 - x1) * (x2 - x1) + (y2 - y1) * (y2 - y1));
}
inline float dist(float x1, float y1, float z1, float x2, float y2, float z2) {
    return std::sqrt((x2 - x1) * (x2 - x1) + (y2 - y1) * (y2 - y1) + (z2 - z1) * (z2 - z1));
}

inline float radians(float degrees) { return degrees * (PI / 180.0f); }
inline float degrees(float rad) { return rad * (180.0f / PI); }

inline float sq(float v) { return v * v; }

// Minimal Perlin noise implementation compatible with Processing's noise().
class PerlinNoise {
public:
    PerlinNoise() { reseed(); }

    void reseed() {
        for (int i = 0; i < 256; ++i) perm_[i] = i;
        for (int i = 255; i > 0; --i) {
            int j = std::rand() % (i + 1);
            std::swap(perm_[i], perm_[j]);
        }
        for (int i = 0; i < 256; ++i) perm_[256 + i] = perm_[i];
    }

    float noise(float x, float y = 0.0f, float z = 0.0f) const {
        int X = static_cast<int>(std::floor(x)) & 255;
        int Y = static_cast<int>(std::floor(y)) & 255;
        int Z = static_cast<int>(std::floor(z)) & 255;
        x -= std::floor(x);
        y -= std::floor(y);
        z -= std::floor(z);
        float u = fade(x), v = fade(y), w = fade(z);
        int A = perm_[X] + Y, AA = perm_[A] + Z, AB = perm_[A + 1] + Z;
        int B = perm_[X + 1] + Y, BA = perm_[B] + Z, BB = perm_[B + 1] + Z;

        float res = lerp3(w,
            lerp3(v, lerp3(u, grad(perm_[AA], x, y, z), grad(perm_[BA], x - 1, y, z)),
                     lerp3(u, grad(perm_[AB], x, y - 1, z), grad(perm_[BB], x - 1, y - 1, z))),
            lerp3(v, lerp3(u, grad(perm_[AA + 1], x, y, z - 1), grad(perm_[BA + 1], x - 1, y, z - 1)),
                     lerp3(u, grad(perm_[AB + 1], x, y - 1, z - 1), grad(perm_[BB + 1], x - 1, y - 1, z - 1))));
        return (res + 1.0f) / 2.0f;
    }

private:
    int perm_[512];

    static float fade(float t) { return t * t * t * (t * (t * 6 - 15) + 10); }
    static float lerp3(float t, float a, float b) { return a + t * (b - a); }
    static float grad(int hash, float x, float y, float z) {
        int h = hash & 15;
        float u = h < 8 ? x : y;
        float v = h < 4 ? y : (h == 12 || h == 14 ? x : z);
        return ((h & 1) == 0 ? u : -u) + ((h & 2) == 0 ? v : -v);
    }
};
