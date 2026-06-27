#include "Cactus.h"
#include "Constants.h"
#include <algorithm>

void Cactus_Init(CactusManager& mgr) {
    std::random_device rd;
    mgr.rng = std::mt19937(rd());
    mgr.spawnTimer = 0.0f;

    std::uniform_real_distribution<float> dist(CACTUS_SPAWN_MIN, CACTUS_SPAWN_MAX);
    mgr.nextSpawnTime = dist(mgr.rng);

    mgr.cacti.clear();
}

void Cactus_Update(CactusManager& mgr, float dt, float speed) {
    // Move existing cacti to the left
    for (auto& c : mgr.cacti) {
        c.x -= speed * dt;
    }

    // Remove cacti that have scrolled far off-screen
    mgr.cacti.erase(
        std::remove_if(mgr.cacti.begin(), mgr.cacti.end(),
            [](const Cactus& c) { return c.x + c.w < -50.0f; }),
        mgr.cacti.end()
    );

    // Spawn new cacti
    mgr.spawnTimer += dt;
    if (mgr.spawnTimer >= mgr.nextSpawnTime) {
        mgr.spawnTimer = 0.0f;

        std::uniform_real_distribution<float> timeDist(CACTUS_SPAWN_MIN, CACTUS_SPAWN_MAX);
        mgr.nextSpawnTime = timeDist(mgr.rng);

        Cactus c;
        std::uniform_real_distribution<float> widthDist(CACTUS_MIN_W, CACTUS_MAX_W);
        std::uniform_real_distribution<float> heightDist(CACTUS_MIN_H, CACTUS_MAX_H);
        c.w = widthDist(mgr.rng);
        c.h = heightDist(mgr.rng);
        c.x = static_cast<float>(SCREEN_WIDTH);
        c.y = static_cast<float>(GROUND_Y) - c.h;
        c.counted = false;

        mgr.cacti.push_back(c);
    }
}

void Cactus_Render(SDL_Renderer* renderer, const CactusManager& mgr) {
    SDL_SetRenderDrawColor(renderer,
        COLOR_CACTUS.r, COLOR_CACTUS.g, COLOR_CACTUS.b, COLOR_CACTUS.a);

    for (const auto& c : mgr.cacti) {
        int x = static_cast<int>(c.x);
        int y = static_cast<int>(c.y);
        int w = static_cast<int>(c.w);
        int h = static_cast<int>(c.h);

        // Main trunk
        SDL_Rect trunk = {x, y, w, h};
        SDL_RenderFillRect(renderer, &trunk);

        // Left spines (3x4 rectangles sticking out left)
        const int spineW = 3;
        const int spineH = 5;
        SDL_Rect spineL1 = {x - spineW, y + static_cast<int>(h * 0.20f), spineW, spineH};
        SDL_Rect spineL2 = {x - spineW, y + static_cast<int>(h * 0.55f), spineW, spineH};
        SDL_RenderFillRect(renderer, &spineL1);
        SDL_RenderFillRect(renderer, &spineL2);

        // Right spines (3x5 rectangles sticking out right)
        SDL_Rect spineR1 = {x + w, y + static_cast<int>(h * 0.30f), spineW, spineH};
        SDL_Rect spineR2 = {x + w, y + static_cast<int>(h * 0.65f), spineW, spineH};
        SDL_RenderFillRect(renderer, &spineR1);
        SDL_RenderFillRect(renderer, &spineR2);
    }
}

void Cactus_Reset(CactusManager& mgr) {
    mgr.cacti.clear();
    mgr.spawnTimer = 0.0f;
    std::uniform_real_distribution<float> dist(CACTUS_SPAWN_MIN, CACTUS_SPAWN_MAX);
    mgr.nextSpawnTime = dist(mgr.rng);
}
