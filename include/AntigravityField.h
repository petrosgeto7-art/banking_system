/*
 * AntigravityField.h — Localized Repulsive Force Generator
 * ===========================================================
 * Scientific Model:
 *   F_antigravity = alpha * G * M_field * m_particle / r^2  (AWAY from center)
 *   With smoothstep falloff near boundary for continuity.
 *
 * Assumptions:
 *   1. Fields are stationary (don't respond to forces).
 *   2. Fields don't interact with each other.
 *   3. Smooth boundary via Hermite interpolation (3t^2 - 2t^3).
 */
#ifndef ANTIGRAVITY_FIELD_H
#define ANTIGRAVITY_FIELD_H

#include "Vector2D.h"
#include "Particle.h"
#include "Config.h"
#include <cmath>

class AntigravityField {
private:
    static int nextId_;

    /** Hermite smoothstep: smooth [0,1]->[0,1] with zero derivatives at endpoints. */
    float smoothstep(float t) const {
        t = std::max(0.0f, std::min(1.0f, t));
        return t * t * (3.0f - 2.0f * t);
    }

public:
    int id;
    Vector2D center;
    float strength;
    float radius;
    float mass;
    bool enabled;
    Color3 color;
    float pulsePhase;

    static const Color3 FIELD_COLORS[];

    AntigravityField(float x, float y,
                     float strength = Config::DEFAULT_FIELD_STRENGTH,
                     float radius = Config::DEFAULT_FIELD_RADIUS,
                     float mass = Config::DEFAULT_FIELD_MASS)
        : id(nextId_++), center(x, y), strength(strength), radius(radius),
          mass(mass), enabled(true), pulsePhase(0.0f)
    {
        static const Color3 colors[] = {
            {0,200,255}, {180,80,255}, {255,100,180}, {80,255,180}, {255,200,60}
        };
        color = colors[id % 5];
    }

    /**
     * Compute repulsive force on particle. O(1).
     * F = alpha * G * M * m / max(r^2, d_min^2) * smoothstep(1 - r/R)
     */
    Vector2D computeForce(const Particle& p) const {
        if (!enabled) return Vector2D(0, 0);

        Vector2D disp = p.position - center;
        float distSq = disp.magnitudeSquared();
        float dist = std::sqrt(distSq);

        if (dist > radius) return Vector2D(0, 0);

        float effDistSq = std::max(distSq, Config::MIN_DISTANCE * Config::MIN_DISTANCE);
        float forceMag = strength * Config::GRAVITATIONAL_CONSTANT *
                         mass * p.mass / effDistSq;

        float falloff = smoothstep(1.0f - dist / radius);
        forceMag *= falloff;

        Vector2D dir = (dist < 1e-6f) ? Vector2D(1, 0) : disp.normalized();
        return dir * forceMag;
    }

    void updateVisual(float dt) {
        pulsePhase += Config::FIELD_PULSE_SPEED * dt;
        if (pulsePhase > 2 * 3.14159265f) pulsePhase -= 2 * 3.14159265f;
    }

    bool containsPoint(const Vector2D& p) const {
        return center.distanceTo(p) <= radius;
    }

    static void resetIdCounter() { nextId_ = 0; }
};

#endif
