#pragma once

#include <cmath>
#include <cstdlib>

// C++ port of Processing's PVector class used throughout Nature of Code.
class PVector {
public:
    float x = 0;
    float y = 0;
    float z = 0;

    PVector() = default;
    PVector(float x_, float y_, float z_ = 0) : x(x_), y(y_), z(z_) {}

    static PVector add(const PVector& a, const PVector& b) {
        return PVector(a.x + b.x, a.y + b.y, a.z + b.z);
    }
    static PVector sub(const PVector& a, const PVector& b) {
        return PVector(a.x - b.x, a.y - b.y, a.z - b.z);
    }
    static PVector mult(const PVector& a, float n) {
        return PVector(a.x * n, a.y * n, a.z * n);
    }
    static PVector div(const PVector& a, float n) {
        return PVector(a.x / n, a.y / n, a.z / n);
    }
    static float dist(const PVector& a, const PVector& b) {
        return sub(a, b).mag();
    }
    static float dot(const PVector& a, const PVector& b) {
        return a.x * b.x + a.y * b.y + a.z * b.z;
    }
    static PVector lerp(const PVector& a, const PVector& b, float amt) {
        return PVector(a.x + (b.x - a.x) * amt,
                        a.y + (b.y - a.y) * amt,
                        a.z + (b.z - a.z) * amt);
    }
    static PVector fromAngle(float angle) {
        return PVector(std::cos(angle), std::sin(angle));
    }
    static PVector random2D() {
        float angle = ((float)std::rand() / RAND_MAX) * TWO_PI;
        return fromAngle(angle);
    }

    PVector& add(const PVector& v) { x += v.x; y += v.y; z += v.z; return *this; }
    PVector& add(float vx, float vy, float vz = 0) { x += vx; y += vy; z += vz; return *this; }
    PVector& sub(const PVector& v) { x -= v.x; y -= v.y; z -= v.z; return *this; }
    PVector& sub(float vx, float vy, float vz = 0) { x -= vx; y -= vy; z -= vz; return *this; }
    PVector& mult(float n) { x *= n; y *= n; z *= n; return *this; }
    PVector& div(float n) { x /= n; y /= n; z /= n; return *this; }

    float mag() const { return std::sqrt(x * x + y * y + z * z); }
    float magSq() const { return x * x + y * y + z * z; }

    PVector& normalize() {
        float m = mag();
        if (m != 0) div(m);
        return *this;
    }

    PVector& limit(float max) {
        if (magSq() > max * max) {
            normalize();
            mult(max);
        }
        return *this;
    }

    PVector& setMag(float len) {
        normalize();
        mult(len);
        return *this;
    }

    float heading() const { return std::atan2(y, x); }
    float heading2D() const { return std::atan2(y, x); }

    PVector& rotate(float angle) {
        float newX = x * std::cos(angle) - y * std::sin(angle);
        float newY = x * std::sin(angle) + y * std::cos(angle);
        x = newX;
        y = newY;
        return *this;
    }

    float dot(const PVector& v) const { return x * v.x + y * v.y + z * v.z; }
    float dist(const PVector& v) const { return sub(*this, v).mag(); }

    PVector copy() const { return PVector(x, y, z); }
    PVector get() const { return PVector(x, y, z); }

    void set(float vx, float vy, float vz = 0) { x = vx; y = vy; z = vz; }
    void set(const PVector& v) { x = v.x; y = v.y; z = v.z; }

    PVector operator+(const PVector& v) const { return PVector(x + v.x, y + v.y, z + v.z); }
    PVector operator-(const PVector& v) const { return PVector(x - v.x, y - v.y, z - v.z); }
    PVector operator*(float n) const { return PVector(x * n, y * n, z * n); }
    PVector operator/(float n) const { return PVector(x / n, y / n, z / n); }
    PVector operator-() const { return PVector(-x, -y, -z); }

    PVector& operator+=(const PVector& v) { return add(v); }
    PVector& operator-=(const PVector& v) { return sub(v); }
    PVector& operator*=(float n) { return mult(n); }
    PVector& operator/=(float n) { return div(n); }

    static constexpr float TWO_PI = 6.28318530718f;
};
