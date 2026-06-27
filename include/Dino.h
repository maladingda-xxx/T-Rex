#pragma once
#include <SDL.h>

struct Dino {
    float x, y;       // top-left of collision box
    float vy;         // vertical velocity
    int jumpCount;    // 0 = grounded, 1 = first jump, 2 = double jump
    Uint32 animTimer; // last leg animation toggle time
    int legFrame;     // 0 or 1 for walking animation
};

void Dino_Init(Dino& dino);
void Dino_Jump(Dino& dino);
void Dino_Update(Dino& dino, float dt);
void Dino_Render(SDL_Renderer* renderer, const Dino& dino);
