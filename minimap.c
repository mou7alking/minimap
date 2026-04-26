#include "minimap.h"

void drawMinimap(SDL_Renderer *renderer,
                 SDL_Texture *bg,
                 SDL_Rect *platforms,
                 int nbPlat,
                 SDL_Rect *obstacles,
                 int nbObs,
                 SDL_Rect player,
                 int WIDTH,
                 int HEIGHT)
{
    SDL_Rect minimap = {10, 10, 200, 150};

    if (bg)
        SDL_RenderCopy(renderer, bg, NULL, &minimap);

    float scaleX = (float)minimap.w / WIDTH;
    float scaleY = (float)minimap.h / HEIGHT;

    // PLAYER
    SDL_Rect miniPlayer = {
        minimap.x + player.x * scaleX,
        minimap.y + player.y * scaleY,
        6, 6
    };

    SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
    SDL_RenderFillRect(renderer, &miniPlayer);

    // PLATFORMS
    for (int i = 0; i < nbPlat; i++) {
        SDL_Rect p = {
            minimap.x + platforms[i].x * scaleX,
            minimap.y + platforms[i].y * scaleY,
            platforms[i].w * scaleX,
            platforms[i].h * scaleY
        };

        SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
        SDL_RenderFillRect(renderer, &p);
    }

    // OBSTACLES
    for (int i = 0; i < nbObs; i++) {
        SDL_Rect o = {
            minimap.x + obstacles[i].x * scaleX,
            minimap.y + obstacles[i].y * scaleY,
            obstacles[i].w * scaleX,
            obstacles[i].h * scaleY
        };

        SDL_SetRenderDrawColor(renderer, 255, 0, 255, 255);
        SDL_RenderFillRect(renderer, &o);
    }

    // BORDER
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderDrawRect(renderer, &minimap);
}
