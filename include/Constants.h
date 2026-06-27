#pragma once
#include <SDL.h>

// Window dimensions
constexpr int SCREEN_WIDTH = 800;
constexpr int SCREEN_HEIGHT = 300;

// Ground
constexpr int GROUND_Y = 260;
constexpr int GROUND_DASH_SPACING = 40;
constexpr int GROUND_DASH_LENGTH = 20;

// Dino
constexpr float DINO_X = 50.0f;
constexpr float DINO_COLLISION_W = 35.0f;
constexpr float DINO_COLLISION_H = 44.0f;
constexpr float DINO_JUMP_VELOCITY = -520.0f;
constexpr float GRAVITY = 1600.0f;
constexpr int MAX_JUMPS = 2;

// Cactus
constexpr float CACTUS_SPEED = 350.0f;
constexpr float CACTUS_SPAWN_MIN = 0.8f;
constexpr float CACTUS_SPAWN_MAX = 2.5f;
constexpr float CACTUS_MIN_H = 30.0f;
constexpr float CACTUS_MAX_H = 55.0f;
constexpr float CACTUS_MIN_W = 12.0f;
constexpr float CACTUS_MAX_W = 24.0f;

// Collision shrink (pixels on each side)
constexpr float COLLISION_SHRINK = 4.0f;

// Scoring
constexpr float SCORE_PER_SECOND = 10.0f;
constexpr int SCORE_PER_CACTUS = 50;

// Timing
constexpr float MAX_DT = 0.033f;

// Colors (RGBA)
constexpr SDL_Color COLOR_BG      = {255, 255, 255, 255};
constexpr SDL_Color COLOR_DINO    = {83,  83,  83,  255};
constexpr SDL_Color COLOR_EYE_BG  = {255, 255, 255, 255};
constexpr SDL_Color COLOR_EYE     = {0,   0,   0,   255};
constexpr SDL_Color COLOR_CACTUS  = {83,  83,  83,  255};
constexpr SDL_Color COLOR_GROUND  = {83,  83,  83,  255};
constexpr SDL_Color COLOR_OVERLAY = {128, 128, 128, 80};
