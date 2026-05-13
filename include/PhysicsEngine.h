/*
 * PhysicsEngine.h — Central Physics Computation Engine
 * =======================================================
 * Orchestrates: forces → integration → boundaries → collisions.
 *
 * Per-tick pipeline:
 *   1. Clear forces on all particles               O(n)
 *   2. Rebuild spatial grid                         O(n)
 *   3. Compute inter-particle gravity               O(n^2)
 *   4. Compute antigravity field forces             O(n*k)
 *   5. Verlet integration                           O(n)
 *   6. Boundary enforcement                         O(n)
 *   7. Collision detection & elastic response       O(n) with grid
 *
 * Collision formula (elastic impulse along normal):
 *   v1' = v1 - (2*m2/(m1+m2)) * <v1-v2, n> * n   (scaled by restitution)
 */
#ifndef PHYSICS_ENGINE_H
#define PHYSICS_ENGINE_H

#include "Vector2D.h"
#include "Particle.h"
#include "AntigravityField.h"
#include "SpatialGrid.h"
#include "Config.h"
#include <vector>
#include <set>
#include <cmath>
#include <algorithm>

class PhysicsEngine {
private:
    int boundsW_, boundsH_;
    SpatialGrid grid_;

    /** Pairwise gravity: F = G * m1 * m2 / r^2 (attractive). O(n^2). */
    void computeGravity(std::vector<Particle*>& particles) {
        float G = Config::GRAVITATIONAL_CONSTANT * gravityStrength;
        if (G < 1e-6f) return;
        int n = (int)particles.size();
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                Vector2D disp = particles[j]->position - particles[i]->position;
                float dSq = std::max(disp.magnitudeSquared(), Config::MIN_DISTANCE * Config::MIN_DISTANCE);
                float d = std::sqrt(dSq);
                float mag = G * particles[i]->mass * particles[j]->mass / dSq;
                Vector2D f = (disp / d) * mag;
                particles[i]->applyForce(f);
                particles[j]->applyForce(-f);
            }
        }
    }

    /** Field repulsion on each particle. O(n*k). */
    void computeAntigravity(std::vector<Particle*>& particles,
                            std::vector<AntigravityField*>& fields) {
        for (auto* field : fields) {
            if (!field->enabled) continue;
            for (auto* p : particles) {
                Vector2D f = field->computeForce(*p);
                p->applyForce(f);
            }
        }
    }

    /** Bounce off simulation boundaries. O(n). */
    void enforceBoundaries(std::vector<Particle*>& particles) {
        float e = Config::BOUNDARY_RESTITUTION;
        for (auto* p : particles) {
            if (p->isPinned) continue;
            if (p->position.x - p->radius < 0) {
                p->position.x = p->radius;
                p->velocity.x = std::abs(p->velocity.x) * e;
            } else if (p->position.x + p->radius > boundsW_) {
                p->position.x = boundsW_ - p->radius;
                p->velocity.x = -std::abs(p->velocity.x) * e;
            }
            if (p->position.y - p->radius < 0) {
                p->position.y = p->radius;
                p->velocity.y = std::abs(p->velocity.y) * e;
            } else if (p->position.y + p->radius > boundsH_) {
                p->position.y = boundsH_ - p->radius;
                p->velocity.y = -std::abs(p->velocity.y) * e;
            }
        }
    }

    /** Detect & resolve collisions using spatial grid. ~O(n). */
    int resolveCollisions(std::vector<Particle*>& particles) {
        int count = 0;
        std::set<long long> checked;

        for (auto* p : particles) {
            auto neighbors = grid_.queryNeighbors(p->position, p->radius * 2 + 30);
            for (auto* other : neighbors) {
                if (other->id == p->id) continue;
                int lo = std::min(p->id, other->id);
                int hi = std::max(p->id, other->id);
                long long key = (long long)lo * 100000 + hi;
                if (checked.count(key)) continue;
                checked.insert(key);

                Vector2D disp = other->position - p->position;
                float dSq = disp.magnitudeSquared();
                float minD = p->radius + other->radius;
                if (dSq >= minD * minD) continue;
                if (dSq < 1e-10f) { other->position.x += 1; disp = other->position - p->position; dSq = disp.magnitudeSquared(); }

                float d = std::sqrt(dSq);
                Vector2D n = disp / d;
                float overlap = minD - d;

                if (!p->isPinned && !other->isPinned) {
                    p->position = p->position - n * (overlap * 0.5f);
                    other->position = other->position + n * (overlap * 0.5f);
                } else if (p->isPinned) {
                    other->position = other->position + n * overlap;
                } else {
                    p->position = p->position - n * overlap;
                }

                Vector2D relVel = p->velocity - other->velocity;
                float vn = relVel.dot(n);
                if (vn < 0) { count++; continue; }

                float m1 = p->isPinned ? 1e18f : p->mass;
                float m2 = other->isPinned ? 1e18f : other->mass;
                float impulse = (1 + Config::RESTITUTION) * vn / (1.0f/m1 + 1.0f/m2);

                if (!p->isPinned)     p->velocity = p->velocity - n * (impulse / m1);
                if (!other->isPinned) other->velocity = other->velocity + n * (impulse / m2);
                count++;
            }
        }
        return count;
    }

public:
    float gravityStrength;
    float totalEnergy;
    int collisionCount;

    PhysicsEngine(int w, int h)
        : boundsW_(w), boundsH_(h), grid_(w, h),
          gravityStrength(Config::DEFAULT_GRAVITY), totalEnergy(0), collisionCount(0) {}

    /**
     * Advance simulation by one time step.
     * Full pipeline: forces → integrate → bounds → collisions.
     */
    void step(std::vector<Particle*>& particles,
              std::vector<AntigravityField*>& fields, float dt) {
        if (particles.empty()) { totalEnergy = 0; return; }

        for (auto* p : particles) p->clearForces();

        grid_.clear();
        for (auto* p : particles) grid_.insert(p);

        computeGravity(particles);
        computeAntigravity(particles, fields);

        for (auto* p : particles) p->update(dt);

        enforceBoundaries(particles);
        collisionCount = resolveCollisions(particles);

        totalEnergy = 0;
        for (auto* p : particles) totalEnergy += p->kineticEnergy();

        for (auto* f : fields) f->updateVisual(dt);
    }

    /** Get net force components for visualization. */
    void getForcesOn(const Particle& target, const std::vector<Particle*>& particles,
                     const std::vector<AntigravityField*>& fields,
                     Vector2D& gravOut, Vector2D& antiOut) const {
        gravOut = Vector2D(0, 0);
        antiOut = Vector2D(0, 0);
        float G = Config::GRAVITATIONAL_CONSTANT * gravityStrength;
        for (auto* other : particles) {
            if (other->id == target.id) continue;
            Vector2D disp = other->position - target.position;
            float dSq = std::max(disp.magnitudeSquared(), Config::MIN_DISTANCE * Config::MIN_DISTANCE);
            float d = std::sqrt(dSq);
            gravOut += (disp / d) * (G * target.mass * other->mass / dSq);
        }
        for (auto* f : fields) {
            if (f->enabled) antiOut += f->computeForce(target);
        }
    }

    const SpatialGrid& getGrid() const { return grid_; }
};

#endif
