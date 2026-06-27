#include <cstdio>
#include <cmath>
#include <string>
#include <random>
#include <SDL.h>
#include "Constants.h"
#include "Dino.h"
#include "Cactus.h"

// ---- 5x7 bitmap font (pure geometric text rendering) ----
// Each entry: 7 rows of 5-bit patterns (bit 4 = leftmost pixel)
static const uint8_t FONT_5X7[][7] = {
    {14,17,17,31,17,17,17},  // A  0b01110 -> 14 etc.
    {31,16,16,31,16,16,31},  // E
    {14,17,16,23,17,17,14},  // G
    {17,27,21,17,17,17,17},  // M
    {14,17,17,17,17,17,14},  // O
    {30,17,17,30,17,17,17},  // R
    {17,17,17,17,10,10,4},   // V
};

static int CharToFontIndex(char c) {
    switch (c) {
        case 'A': return 0;
        case 'E': return 1;
        case 'G': return 2;
        case 'M': return 3;
        case 'O': return 4;
        case 'R': return 5;
        case 'V': return 6;
        default:  return -1;
    }
}

static void RenderBitmapText(SDL_Renderer* renderer, const char* text,
                             int x, int y, int pixelSize,
                             Uint8 r, Uint8 g, Uint8 b, Uint8 a)
{
    SDL_SetRenderDrawColor(renderer, r, g, b, a);
    int curX = x;
    for (const char* p = text; *p; ++p) {
        if (*p == ' ') {
            curX += 6 * pixelSize;
            continue;
        }
        int idx = CharToFontIndex(*p);
        if (idx < 0) continue;
        for (int row = 0; row < 7; ++row) {
            uint8_t bits = FONT_5X7[idx][row];
            for (int col = 0; col < 5; ++col) {
                if (bits & (1 << (4 - col))) {
                    SDL_Rect px = {curX + col * pixelSize,
                                   y + row * pixelSize,
                                   pixelSize, pixelSize};
                    SDL_RenderFillRect(renderer, &px);
                }
            }
        }
        curX += 6 * pixelSize;
    }
}

int main(int argc, char* argv[]) {
    (void)argc;
    (void)argv;

    // ---- Init SDL ----
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        std::fprintf(stderr, "SDL_Init failed: %s\n", SDL_GetError());
        return 1;
    }

    SDL_Window* window = SDL_CreateWindow(
        "Dino Game",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        SCREEN_WIDTH, SCREEN_HEIGHT,
        SDL_WINDOW_SHOWN
    );
    if (!window) {
        std::fprintf(stderr, "SDL_CreateWindow failed: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_Renderer* renderer = SDL_CreateRenderer(
        window, -1,
        SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC
    );
    if (!renderer) {
        std::fprintf(stderr, "SDL_CreateRenderer failed: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    // Enable alpha blending for the game-over overlay
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);

    // ---- Game State ----
    enum class State { PLAYING, GAME_OVER };
    State state = State::PLAYING;

    Dino dino;
    Dino_Init(dino);

    CactusManager cactusMgr;
    Cactus_Init(cactusMgr);

    float score = 0.0f;
    float groundOffset = 0.0f;
    float gameOverTimer = 0.0f;
    std::mt19937 speedRng(std::random_device{}());
    std::uniform_real_distribution<float> speedDist(0.4f, 1.8f);
    std::uniform_real_distribution<float> intervalDist(0.8f, 2.5f);

    float speedMultiplier = 1.0f;
    float speedTarget = 1.0f;
    float speedChangeTimer = 0.0f;
    float speedChangeInterval = intervalDist(speedRng);

    Uint32 prevTicks = SDL_GetTicks();
    bool quit = false;

    // ---- Main Loop ----
    while (!quit) {
        // -- Timing --
        Uint32 now = SDL_GetTicks();
        float dt = (now - prevTicks) / 1000.0f;
        prevTicks = now;
        if (dt > MAX_DT) dt = MAX_DT;

        // -- Events --
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                quit = true;
            } else if (event.type == SDL_KEYDOWN) {
                SDL_Keycode key = event.key.keysym.sym;
                Uint16 mod  = event.key.keysym.mod;

                // Quit: Cmd+Q (macOS), Ctrl+Q (others), or Escape
                if ((key == SDLK_q && (mod & KMOD_GUI)) || key == SDLK_ESCAPE) {
                    quit = true;
                }

                // Jump / Restart
                if (key == SDLK_SPACE || key == SDLK_UP) {
                    if (state == State::PLAYING) {
                        Dino_Jump(dino);
                    }
                }
            }
        }

        // -- Update --
        if (state == State::PLAYING) {
            Dino_Update(dino, dt);

            // Speed changes randomly at irregular intervals (0.4x ~ 1.8x)
            speedChangeTimer += dt;
            if (speedChangeTimer >= speedChangeInterval) {
                speedChangeTimer = 0.0f;
                speedTarget = speedDist(speedRng);
                speedChangeInterval = intervalDist(speedRng);
            }
            speedMultiplier += (speedTarget - speedMultiplier) * 3.0f * dt;
            float currentSpeed = CACTUS_SPEED * speedMultiplier;

            Cactus_Update(cactusMgr, dt, currentSpeed);

            // Ground scroll
            groundOffset += currentSpeed * dt;
            groundOffset = std::fmod(groundOffset, static_cast<float>(GROUND_DASH_SPACING));

            // Score: time-based
            score += SCORE_PER_SECOND * dt;

            // Score: cacti that have passed the dino
            for (auto& c : cactusMgr.cacti) {
                if (!c.counted && (c.x + c.w < DINO_X)) {
                    c.counted = true;
                    score += static_cast<float>(SCORE_PER_CACTUS);
                }
            }

            // Collision detection (AABB with shrink for better feel)
            SDL_Rect dinoBox = {
                static_cast<int>(dino.x + COLLISION_SHRINK),
                static_cast<int>(dino.y + COLLISION_SHRINK),
                static_cast<int>(DINO_COLLISION_W - 2.0f * COLLISION_SHRINK),
                static_cast<int>(DINO_COLLISION_H - 2.0f * COLLISION_SHRINK)
            };

            for (const auto& c : cactusMgr.cacti) {
                SDL_Rect cactusBox = {
                    static_cast<int>(c.x + COLLISION_SHRINK),
                    static_cast<int>(c.y + COLLISION_SHRINK),
                    static_cast<int>(c.w  - 2.0f * COLLISION_SHRINK),
                    static_cast<int>(c.h  - 2.0f * COLLISION_SHRINK)
                };

                if (SDL_HasIntersection(&dinoBox, &cactusBox)) {
                    state = State::GAME_OVER;
                    gameOverTimer = 0.0f;
                    break;
                }
            }
        }

        // -- Auto-restart after game over --
        if (state == State::GAME_OVER) {
            gameOverTimer += dt;
            if (gameOverTimer >= 1.5f) {
                state = State::PLAYING;
                Dino_Init(dino);
                Cactus_Reset(cactusMgr);
                score = 0.0f;
                groundOffset = 0.0f;
                speedMultiplier = 1.0f;
                speedTarget = 1.0f;
                speedChangeTimer = 0.0f;
                speedChangeInterval = intervalDist(speedRng);
            }
        }

        // -- Render --
        SDL_SetRenderDrawColor(renderer,
            COLOR_BG.r, COLOR_BG.g, COLOR_BG.b, COLOR_BG.a);
        SDL_RenderClear(renderer);

        // Ground dashes (scrolling)
        SDL_SetRenderDrawColor(renderer,
            COLOR_GROUND.r, COLOR_GROUND.g, COLOR_GROUND.b, COLOR_GROUND.a);
        for (float gx = -groundOffset; gx < static_cast<float>(SCREEN_WIDTH); gx += GROUND_DASH_SPACING) {
            SDL_Rect dash = {
                static_cast<int>(gx), GROUND_Y,
                GROUND_DASH_LENGTH, 2
            };
            SDL_RenderFillRect(renderer, &dash);
        }

        // Cacti
        Cactus_Render(renderer, cactusMgr);

        // Dino
        Dino_Render(renderer, dino);

        // Game-over semi-transparent overlay
        if (state == State::GAME_OVER) {
            // dim overlay
            SDL_SetRenderDrawColor(renderer,
                COLOR_OVERLAY.r, COLOR_OVERLAY.g,
                COLOR_OVERLAY.b, COLOR_OVERLAY.a);
            SDL_Rect overlay = {
                SCREEN_WIDTH  / 2 - 110,
                SCREEN_HEIGHT / 2 - 30,
                220, 80
            };
            SDL_RenderFillRect(renderer, &overlay);

            // "GAME OVER" text centred on the overlay
            // text "GAME OVER" = 8 chars, each 5px + 1 spacing = 6, pixelSize = 5
            // total width = 48 grid units * 5 = 240 px
            int textX = SCREEN_WIDTH  / 2 - (48 * 5) / 2;
            int textY = SCREEN_HEIGHT / 2 - (7  * 5) / 2;
            RenderBitmapText(renderer, "GAME OVER",
                             textX, textY, 5,
                             COLOR_DINO.r, COLOR_DINO.g,
                             COLOR_DINO.b, COLOR_DINO.a);
        }

        SDL_RenderPresent(renderer);

        // -- Title Bar --
        std::string title;
        if (state == State::GAME_OVER) {
            title = "Game Over!  Score: " + std::to_string(static_cast<int>(score));
        } else {
            title = "Dino Game  Score: " + std::to_string(static_cast<int>(score));
        }
        SDL_SetWindowTitle(window, title.c_str());
    }

    // ---- Cleanup ----
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
