#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <stdio.h>

#include "minimap.h"

#define WIDTH 800
#define HEIGHT 600

#define NB_PLAT 3
#define NB_OBS 3

typedef struct {
    SDL_Rect rect;
    int velX, velY;
} Player;

int checkCollision(SDL_Rect a, SDL_Rect b) {
    return (a.x < b.x + b.w &&
            a.x + a.w > b.x &&
            a.y < b.y + b.h &&
            a.y + a.h > b.y);
}

// ===== CLAMP PLAYER داخل الشاشة =====
void clampPlayer(Player *p)
{
    if (p->rect.x < 0)
        p->rect.x = 0;

    if (p->rect.x + p->rect.w > WIDTH)
        p->rect.x = WIDTH - p->rect.w;

    if (p->rect.y < 0)
        p->rect.y = 0;

    if (p->rect.y + p->rect.h > HEIGHT)
    {
        p->rect.y = HEIGHT - p->rect.h;
        p->velY = 0;
    }
}

int main()
{
    SDL_Init(SDL_INIT_VIDEO);
    IMG_Init(IMG_INIT_PNG);

    SDL_Window *window = SDL_CreateWindow("Game",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        WIDTH, HEIGHT, 0);

    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    SDL_Texture *bg1 = IMG_LoadTexture(renderer, "bg.png");
    SDL_Texture *bg2 = IMG_LoadTexture(renderer, "bg2.jpg");

    SDL_Texture *playerTex = IMG_LoadTexture(renderer, "player.png");
    SDL_Texture *platformTex = IMG_LoadTexture(renderer, "plateforme.png");
    SDL_Texture *platform2Tex = IMG_LoadTexture(renderer, "plateforme1.png");
    SDL_Texture *platform3Tex = IMG_LoadTexture(renderer, "plateforme2.png");
    SDL_Texture *obstacleTex = IMG_LoadTexture(renderer, "obstacle.png");
    SDL_Texture *doorTex = IMG_LoadTexture(renderer, "porte.png");

    int currentLevel = 1;

    Player player = {{50, 300, 40, 40}, 0, 0};

    SDL_Rect platforms[NB_PLAT] = {
        {200, 400, 120, 20},
        {400, 300, 120, 20},
        {600, 350, 120, 20}
    };

    int dirs[NB_PLAT] = {1, -1, 1};

    SDL_Rect obstacles[NB_OBS] = {
        {150, 520, 40, 30},
        {350, 520, 40, 30},
        {550, 520, 40, 30}
    };

    SDL_Rect door1 = {750, 470, 40, 80};
    SDL_Rect door2 = {10, 470, 40, 80};

    SDL_Rect ground = {0, 550, 800, 50};

    int running = 1;
    SDL_Event event;

    while (running)
    {
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT)
                running = 0;
        }

        const Uint8 *k = SDL_GetKeyboardState(NULL);

        player.velX = 0;
        if (k[SDL_SCANCODE_LEFT]) player.velX = -5;
        if (k[SDL_SCANCODE_RIGHT]) player.velX = 5;

        if (k[SDL_SCANCODE_SPACE] && player.velY == 0)
            player.velY = -15;

        // ===== MOVE =====
        player.rect.x += player.velX;
        player.velY += 1;
        player.rect.y += player.velY;

        // ===== LIMIT SCREEN =====
        clampPlayer(&player);

        // ===== PLATFORMS MOVE =====
        for (int i = 0; i < NB_PLAT; i++)
        {
            platforms[i].x += dirs[i] * 2;

            if (platforms[i].x > 700 || platforms[i].x < 50)
                dirs[i] *= -1;
        }

        // ===== COLLISIONS =====
        if (checkCollision(player.rect, ground))
        {
            player.rect.y = ground.y - player.rect.h;
            player.velY = 0;
        }

        for (int i = 0; i < NB_PLAT; i++)
        {
            if (checkCollision(player.rect, platforms[i]))
            {
                player.rect.y = platforms[i].y - player.rect.h;
                player.velY = 0;
            }
        }

        for (int i = 0; i < NB_OBS; i++)
        {
            if (checkCollision(player.rect, obstacles[i]))
            {
                player.rect.x = 50;
                player.rect.y = 300;
                player.velY = 0;
            }
        }

        // ===== LEVEL SWITCH =====
        if (currentLevel == 1 && checkCollision(player.rect, door1))
        {
            currentLevel = 2;
            player.rect.x = 60;
            player.rect.y = 300;
        }

        if (currentLevel == 2 && checkCollision(player.rect, door2))
        {
            currentLevel = 1;
            player.rect.x = 700;
            player.rect.y = 300;
        }

        // ===== RENDER =====
        SDL_RenderClear(renderer);

        if (currentLevel == 1 && bg1)
            SDL_RenderCopy(renderer, bg1, NULL, NULL);
        else
            SDL_RenderCopy(renderer, bg2, NULL, NULL);

        for (int i = 0; i < NB_PLAT; i++)
        {
            SDL_Texture *tex = (i == 0) ? platformTex :
                               (i == 1) ? platform2Tex : platform3Tex;

            SDL_RenderCopy(renderer, tex, NULL, &platforms[i]);
        }

        for (int i = 0; i < NB_OBS; i++)
            SDL_RenderCopy(renderer, obstacleTex, NULL, &obstacles[i]);

        SDL_RenderCopy(renderer, doorTex, NULL,
            (currentLevel == 1) ? &door1 : &door2);

        SDL_RenderCopy(renderer, playerTex, NULL, &player.rect);

        // ===== MINIMAP =====
        drawMinimap(renderer,
                    (currentLevel == 1) ? bg1 : bg2,
                    platforms, NB_PLAT,
                    obstacles, NB_OBS,
                    player.rect,
                    WIDTH, HEIGHT);

        SDL_RenderPresent(renderer);
        SDL_Delay(16);
    }

    SDL_Quit();
    return 0;
}
