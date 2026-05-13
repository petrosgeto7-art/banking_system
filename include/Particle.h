/*
 * Particle.h — Physical Particle Entity
 * =========================================
 * Mass, position, velocity, trail, forces. Uses Velocity-Verlet integration.
 *
 * F = m*a  →  a = F/m
 * Verlet:
 *   x(t+dt) = x(t) + v(t)*dt + 0.5*a(t)*dt^2
 *   v(t+dt) = v(t) + 0.5*(a(t) + a(t+dt))*dt
 */
#ifndef PARTICLE_H
#define PARTICLE_H

#include "Vector2D.h"
#include "Config.h"
#include <deque>
#include <array>
#include <cstdlib>

struct Color3 {
    int r, g, b;
    Color3(int r = 255, int g = 255, int b = 255) : r(r), g(g), b(b) {}
};

class Particle {
private:
    static int nextId_;
    Vector2D netForce_;

    /** Map mass to color gradient: cool blue → hot pink. */
    Color3 colorFromMass() const {
        static const Color3 palette[] = {
            {100,200,255}, {100,255,200}, {200,255,100},
            {255,220,80},  {255,150,60},  {255,80,80}, {255,60,180}
        };
        const int N = 7;
        float t = (mass - Config::MIN_PARTICLE_MASS) /
                  std::max(1.0f, Config::MAX_PARTICLE_MASS - Config::MIN_PARTICLE_MASS);
        t = std::max(0.0f, std::min(1.0f, t));
        float idx = t * (N - 1);
        int lo = (int)idx, hi = std::min(lo + 1, N - 1);
        float frac = idx - lo;
        return Color3(
            (int)(palette[lo].r + (palette[hi].r - palette[lo].r) * frac),
            (int)(palette[lo].g + (palette[hi].g - palette[lo].g) * frac),
            (int)(palette[lo].b + (palette[hi].b - palette[lo].b) * frac)
        );
    }

public:
    int id;
    Vector2D position;
    Vector2D velocity;
    Vector2D acceleration;
    float mass;
    float radius;
    Color3 color;
    bool isPinned;
    std::deque<Vector2D> trail;

    Particle(float x, float y, float mass = Config::DEFAULT_PARTICLE_MASS,
             float vx = 0, float vy = 0, float radius = -1, bool pinned = false)
        : id(nextId_++), position(x, y), velocity(vx, vy),
          acceleration(0, 0), mass(mass), isPinned(pinned), netForce_(0, 0)
    {
        if (radius < 0)
            this->radius = std::max(4.0f, std::min(30.0f,
                Config::DEFAULT_PARTICLE_RADIUS * std::pow(mass / Config::DEFAULT_PARTICLE_MASS, 0.33f)));
        else
            this->radius = radius;
        color = colorFromMass();
    }

    /** Accumulate force. O(1). */
    void applyForce(const Vector2D& force) {
        if (!isPinned) netForce_ += force;
    }

    /** Reset forces for new frame. */
    void clearForces() { netForce_ = Vector2D(0, 0); }

    /**
     * Velocity-Verlet integration step. O(1).
     * Superior to Euler: 2nd-order, energy-conserving.
     */
    void update(float dt) {
        if (isPinned) return;

        trail.push_back(position);
        if ((int)trail.size() > Config::TRAIL_LENGTH)
            trail.pop_front();

        Vector2D newAccel = netForce_ / mass;
        position = position + velocity * dt + acceleration * (0.5f * dt * dt);
        velocity = velocity + (acceleration + newAccel) * (0.5f * dt);
        velocity = velocity.clamped(Config::MAX_VELOCITY);
        acceleration = newAccel;
    }

    /** KE = 0.5 * m * |v|^2 */
    float kineticEnergy() const { return 0.5f * mass * velocity.magnitudeSquared(); }

    /** Create random particle within bounds. */
    static Particle createRandom(float maxX, float maxY) {
        float margin = 50;
        float x = margin + (float)(rand() % (int)(maxX - 2 * margin));
        float y = margin + (float)(rand() % (int)(maxY - 2 * margin));
        float m = Config::MIN_PARTICLE_MASS + (float)(rand() % 40);
        float vx = -50.0f + (float)(rand() % 100);
        float vy = -50.0f + (float)(rand() % 100);
        return Particle(x, y, m, vx, vy);
    }

    static void resetIdCounter() { nextId_ = 0; }
};

#endif
