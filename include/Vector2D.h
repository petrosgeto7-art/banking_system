/*
 * Vector2D.h — 2D Vector Mathematics
 * =====================================
 * Provides a Vector2D class with operator overloading for clean physics code.
 *
 * Mathematical Basis:
 *   v = (x, y) in R^2
 *   Addition:    v + w = (vx+wx, vy+wy)
 *   Scalar mul:  c*v   = (c*vx, c*vy)
 *   Dot product: v.w   = vx*wx + vy*wy
 *   Magnitude:   |v|   = sqrt(vx^2 + vy^2)
 */
#ifndef VECTOR2D_H
#define VECTOR2D_H

#include <cmath>
#include <string>

class Vector2D {
public:
    float x, y;

    Vector2D() : x(0.0f), y(0.0f) {}
    Vector2D(float x, float y) : x(x), y(y) {}

    Vector2D operator+(const Vector2D& other) const {
        return Vector2D(x + other.x, y + other.y);
    }

    Vector2D operator-(const Vector2D& other) const {
        return Vector2D(x - other.x, y - other.y);
    }

    Vector2D operator*(float scalar) const {
        return Vector2D(x * scalar, y * scalar);
    }

    Vector2D operator/(float scalar) const {
        if (scalar == 0.0f) return Vector2D(0, 0);
        return Vector2D(x / scalar, y / scalar);
    }

    Vector2D operator-() const {
        return Vector2D(-x, -y);
    }

    Vector2D& operator+=(const Vector2D& other) {
        x += other.x; y += other.y;
        return *this;
    }

    Vector2D& operator-=(const Vector2D& other) {
        x -= other.x; y -= other.y;
        return *this;
    }

    Vector2D& operator*=(float scalar) {
        x *= scalar; y *= scalar;
        return *this;
    }

    friend Vector2D operator*(float scalar, const Vector2D& v) {
        return Vector2D(v.x * scalar, v.y * scalar);
    }

    /** Dot product: v.w = vx*wx + vy*wy */
    float dot(const Vector2D& other) const {
        return x * other.x + y * other.y;
    }

    /** Euclidean magnitude |v| = sqrt(x^2 + y^2). O(1) */
    float magnitude() const {
        return std::sqrt(x * x + y * y);
    }

    /** Squared magnitude — avoids sqrt for comparisons. O(1) */
    float magnitudeSquared() const {
        return x * x + y * y;
    }

    /** Unit vector v/|v|. Returns zero if magnitude is ~0. O(1) */
    Vector2D normalized() const {
        float mag = magnitude();
        if (mag < 1e-10f) return Vector2D(0, 0);
        return Vector2D(x / mag, y / mag);
    }

    /** Distance to another point. O(1) */
    float distanceTo(const Vector2D& other) const {
        float dx = x - other.x, dy = y - other.y;
        return std::sqrt(dx * dx + dy * dy);
    }

    /** Squared distance — avoids sqrt. O(1) */
    float distanceSquaredTo(const Vector2D& other) const {
        float dx = x - other.x, dy = y - other.y;
        return dx * dx + dy * dy;
    }

    /** Clamp magnitude to max value (terminal velocity). O(1) */
    Vector2D clamped(float maxMag) const {
        float magSq = magnitudeSquared();
        if (magSq <= maxMag * maxMag) return *this;
        float mag = std::sqrt(magSq);
        float scale = maxMag / mag;
        return Vector2D(x * scale, y * scale);
    }

    /** Rotate by angle (radians) counter-clockwise. O(1) */
    Vector2D rotated(float angle) const {
        float c = std::cos(angle), s = std::sin(angle);
        return Vector2D(x * c - y * s, x * s + y * c);
    }

    bool operator==(const Vector2D& other) const {
        return std::abs(x - other.x) < 1e-6f && std::abs(y - other.y) < 1e-6f;
    }

    static Vector2D zero()  { return Vector2D(0, 0); }
    static Vector2D up()    { return Vector2D(0, -1); }
    static Vector2D down()  { return Vector2D(0, 1); }
    static Vector2D left()  { return Vector2D(-1, 0); }
    static Vector2D right() { return Vector2D(1, 0); }
};

#endif
