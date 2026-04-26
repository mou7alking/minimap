#ifndef MINIMAP_H
#define MINIMAP_H

#include <SDL2/SDL.h>

void drawMinimap(SDL_Renderer *renderer,
                 SDL_Texture *bg,
                 SDL_Rect *platforms,
                 int nbPlat,
                 SDL_Rect *obstacles,
                 int nbObs,
                 SDL_Rect player,
                 int WIDTH,
                 int HEIGHT);

#endif
