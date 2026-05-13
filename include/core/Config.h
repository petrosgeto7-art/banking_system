/*
 * Config.h — Global Configuration Constants
 * ============================================
 * Centralizes all tunable parameters for the simulation.
 * Changing values here affects the entire system.
 */
#ifndef CONFIG_H
#define CONFIG_H

namespace Config {
    constexpr int WINDOW_WIDTH        = 1280;
    constexpr int WINDOW_HEIGHT       = 720;
    constexpr int CONTROL_PANEL_WIDTH = 300;
    constexpr int SIM_WIDTH           = WINDOW_WIDTH - CONTROL_PANEL_WIDTH;
    constexpr int SIM_HEIGHT          = WINDOW_HEIGHT;
    constexpr int FPS                 = 60;

    constexpr float GRAVITATIONAL_CONSTANT  = 500.0f;
    constexpr float DEFAULT_GRAVITY         = 1.0f;
    constexpr float DEFAULT_ANTIGRAVITY     = 2.0f;
    constexpr float DEFAULT_PARTICLE_MASS   = 10.0f;
    constexpr float DEFAULT_PARTICLE_RADIUS = 8.0f;
    constexpr float MIN_PARTICLE_MASS       = 1.0f;
    constexpr float MAX_PARTICLE_MASS       = 100.0f;
    constexpr float MIN_GRAVITY             = 0.0f;
    constexpr float MAX_GRAVITY             = 5.0f;
    constexpr float MIN_ANTIGRAVITY         = 0.0f;
    constexpr float MAX_ANTIGRAVITY         = 10.0f;

    constexpr float DEFAULT_TIME_SCALE      = 1.0f;
    constexpr float MAX_TIME_SCALE          = 5.0f;
    constexpr float MIN_DISTANCE            = 20.0f;
    constexpr int   MAX_PARTICLES           = 200;
    constexpr float MAX_VELOCITY            = 500.0f;
    constexpr float RESTITUTION             = 0.85f;
    constexpr float BOUNDARY_RESTITUTION    = 0.9f;

    constexpr float DEFAULT_FIELD_RADIUS    = 120.0f;
    constexpr float DEFAULT_FIELD_STRENGTH  = 3.0f;
    constexpr float DEFAULT_FIELD_MASS      = 50.0f;

    constexpr int GRID_CELL_SIZE            = 80;

    constexpr int   TRAIL_LENGTH            = 40;
    constexpr float FORCE_VECTOR_SCALE      = 0.05f;
    constexpr float FIELD_PULSE_SPEED       = 2.0f;
}

#endif
