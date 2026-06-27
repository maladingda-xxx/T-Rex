#pragma once
#include <SDL.h>
#include <vector>
#include <random>

struct Cactus {
    float x, y, w, h;
    bool counted; // has this cactus already awarded points?
};

struct CactusManager {
    std::vector<Cactus> cacti;
    float spawnTimer;
    float nextSpawnTime;
    std::mt19937 rng;
};

void Cactus_Init(CactusManager& mgr);
void Cactus_Update(CactusManager& mgr, float dt, float speed);
void Cactus_Render(SDL_Renderer* renderer, const CactusManager& mgr);
void Cactus_Reset(CactusManager& mgr);
