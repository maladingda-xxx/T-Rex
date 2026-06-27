#include "Dino.h"
#include "Constants.h"

void Dino_Init(Dino& dino) {
    dino.x = DINO_X;
    dino.y = static_cast<float>(GROUND_Y) - DINO_COLLISION_H;
    dino.vy = 0.0f;
    dino.jumpCount = 0;
    dino.animTimer = SDL_GetTicks();
    dino.legFrame = 0;
}

void Dino_Jump(Dino& dino) {
    if (dino.jumpCount < MAX_JUMPS) {
        dino.vy = DINO_JUMP_VELOCITY;
        dino.jumpCount++;
    }
}

void Dino_Update(Dino& dino, float dt) {
    // Apply gravity
    dino.y += dino.vy * dt;
    dino.vy += GRAVITY * dt;

    // Ground collision
    float groundY = static_cast<float>(GROUND_Y) - DINO_COLLISION_H;
    if (dino.y >= groundY) {
        dino.y = groundY;
        dino.vy = 0.0f;
        dino.jumpCount = 0;
    }

    // Leg animation when on ground
    if (dino.jumpCount == 0) {
        Uint32 now = SDL_GetTicks();
        if (now - dino.animTimer >= 80) {
            dino.legFrame = 1 - dino.legFrame;
            dino.animTimer = now;
        }
    }
}

void Dino_Render(SDL_Renderer* renderer, const Dino& dino) {
    int x = static_cast<int>(dino.x);
    int y = static_cast<int>(dino.y);

    // Body
    SDL_SetRenderDrawColor(renderer,
        COLOR_DINO.r, COLOR_DINO.g, COLOR_DINO.b, COLOR_DINO.a);
    SDL_Rect body = {x + 4, y + 4, 27, 30};
    SDL_RenderFillRect(renderer, &body);

    // Head (protruding right and slightly above the body)
    SDL_Rect head = {x + 22, y - 4, 20, 16};
    SDL_RenderFillRect(renderer, &head);

    // Eye white background
    SDL_SetRenderDrawColor(renderer,
        COLOR_EYE_BG.r, COLOR_EYE_BG.g, COLOR_EYE_BG.b, COLOR_EYE_BG.a);
    SDL_Rect eyeBg = {x + 34, y + 2, 5, 5};
    SDL_RenderFillRect(renderer, &eyeBg);

    // Eye pupil (black dot)
    SDL_SetRenderDrawColor(renderer,
        COLOR_EYE.r, COLOR_EYE.g, COLOR_EYE.b, COLOR_EYE.a);
    SDL_Rect eyePupil = {x + 35, y + 3, 3, 3};
    SDL_RenderFillRect(renderer, &eyePupil);

    // Arm (short horizontal line on the body)
    SDL_SetRenderDrawColor(renderer,
        COLOR_DINO.r, COLOR_DINO.g, COLOR_DINO.b, COLOR_DINO.a);
    SDL_Rect arm = {x + 26, y + 18, 7, 3};
    SDL_RenderFillRect(renderer, &arm);

    // Legs
    if (dino.jumpCount == 0) {
        // On ground — walking animation (legs alternate)
        if (dino.legFrame == 0) {
            SDL_Rect leg1 = {x + 6,  y + 34, 4, 10};
            SDL_Rect leg2 = {x + 22, y + 34, 4, 10};
            SDL_RenderFillRect(renderer, &leg1);
            SDL_RenderFillRect(renderer, &leg2);
        } else {
            SDL_Rect leg1 = {x + 10, y + 34, 4, 10};
            SDL_Rect leg2 = {x + 18, y + 34, 4, 10};
            SDL_RenderFillRect(renderer, &leg1);
            SDL_RenderFillRect(renderer, &leg2);
        }
    } else {
        // In air — legs tucked
        SDL_Rect leg1 = {x + 8,  y + 34, 4, 7};
        SDL_Rect leg2 = {x + 20, y + 34, 4, 7};
        SDL_RenderFillRect(renderer, &leg1);
        SDL_RenderFillRect(renderer, &leg2);
    }
}
