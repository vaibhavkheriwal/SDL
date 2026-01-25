#define SDL_MAIN_USE_CALLBACKS 1

#include "SDL3/SDL.h"
#include "SDL3/SDL_main.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define WINDOW_HEIGHT 600
#define WINDOW_WEDTH 1200
#define PLAYER_SIZE 200

static SDL_Window *window = NULL;
static SDL_Renderer *renderer = NULL;

// Lane marking
static float laneMarking1Ax = WINDOW_WEDTH / 2;
static float laneMarking1ABy = WINDOW_HEIGHT / 2;
static float laneMarking1Bx = WINDOW_WEDTH / 2;
static float laneMarking1Cx = WINDOW_WEDTH / 2;
static float laneMarking1CDy = WINDOW_HEIGHT / 2;
static float laneMarking1Dx = WINDOW_WEDTH / 2;

static float laneMarking2Ax = WINDOW_WEDTH / 2;
static float laneMarking2ABy = WINDOW_HEIGHT / 2;
static float laneMarking2Bx = WINDOW_WEDTH / 2;
static float laneMarking2Cx = WINDOW_WEDTH / 2;
static float laneMarking2CDy = WINDOW_HEIGHT / 2;
static float laneMarking2Dx = WINDOW_WEDTH / 2;

static float playerX = 0;
static float playerY = WINDOW_HEIGHT - PLAYER_SIZE;
static float playerObliqueABx = PLAYER_SIZE + PLAYER_SIZE / 4;
static float playerObliqueBCy = WINDOW_HEIGHT - (PLAYER_SIZE + PLAYER_SIZE / 4);
static float playerObliqueCDx = 0; // This will update using playerObliqueABx in gameloop.
static float playerObliqueADy = WINDOW_HEIGHT - PLAYER_SIZE / 4;
static float playerSpeed = 4;                                                                       // For playerX and playerY speed
static float speedDifference = (float)WINDOW_WEDTH / (float)(WINDOW_WEDTH - (PLAYER_SIZE / 4) * 2); // Speed difference For playerOblique1Ax and playerOblique1Ay speed
static float playerShadowPointX = 0 - (PLAYER_SIZE + PLAYER_SIZE / 2);
static float playerShadowPointY = WINDOW_HEIGHT;
static bool movePlayerLeft = false;
static bool movePlayerRight = false;
static bool movePlayerUp = false;
static bool movePlayerDown = false;

static float speed1 = 0.1; // For lane Marking 1, line AB
static float speed2 = 0.1; // For lane Marking 1, line CD
static float speed3 = 0.1; // For lane Marking 2, line AB
static float speed4 = 0.1; // For lane Marking 2, line CD
static float randomColorR = 0;
static float randomColorG = 0;
static float randomColorB = 0;
static bool startMovingLane2 = false;
// static bool startMovingRandomShape = false;

// Color mat
static float colorMatAx = WINDOW_WEDTH / 2;
static float colorMatCx = WINDOW_WEDTH / 2;
static float colorMatBDx = WINDOW_WEDTH / 2;
static float colorMatABy = WINDOW_HEIGHT / 2;
static float colorMatCDy = WINDOW_HEIGHT / 2;
static bool colorMatOnLeft = true;

SDL_AppResult SDL_AppInit(void **appstate, int argc, char *argv[])
{
    printf("Hello!\n");

    // Initialize SDL
    if (SDL_Init(SDL_INIT_VIDEO) != true)
    {
        printf("Failed: %s\n", SDL_GetError());
    }

    // Create a window and renderer
    if (SDL_CreateWindowAndRenderer("Game", WINDOW_WEDTH, WINDOW_HEIGHT, 0, &window, &renderer) != true)
    {
        printf("Failed: %s\n", SDL_GetError());
    }
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);

    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event)
{
    if (event->type == SDL_EVENT_QUIT)
    {
        return SDL_APP_SUCCESS;
    }
    if (event->type == SDL_EVENT_KEY_DOWN)
    {
        if (event->key.scancode == SDL_SCANCODE_LEFT)
        {
            movePlayerLeft = true;
        }
        if (event->key.scancode == SDL_SCANCODE_RIGHT)
        {
            movePlayerRight = true;
        }
    }
    if (event->type == SDL_EVENT_KEY_UP)
    {
        if (event->key.scancode == SDL_SCANCODE_LEFT)
        {
            movePlayerLeft = false;
        }
        if (event->key.scancode == SDL_SCANCODE_RIGHT)
        {
            movePlayerRight = false;
        }
    }
    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppIterate(void *appstate)
{
    // Background color
    SDL_SetRenderDrawColor(renderer, 193, 196, 137, 255);
    SDL_RenderClear(renderer);

    // Move lane marking and color mat
    if (laneMarking1ABy <= WINDOW_HEIGHT)
    {
        laneMarking1Ax -= (((WINDOW_WEDTH / WINDOW_HEIGHT) / 2) * speed1) / 2;
        laneMarking1Bx += (((WINDOW_WEDTH / WINDOW_HEIGHT) / 2) * speed1) / 2;
        laneMarking1ABy += (WINDOW_WEDTH / WINDOW_HEIGHT) * speed1;

        colorMatAx -= ((WINDOW_WEDTH / WINDOW_HEIGHT) * 2) * speed1;
        colorMatABy = laneMarking1ABy;

        speed1 += 0.1;
    }
    if (laneMarking1ABy >= WINDOW_HEIGHT - (WINDOW_HEIGHT / 4))
    {
        laneMarking1Cx -= (((WINDOW_WEDTH / WINDOW_HEIGHT) / 2) * speed2) / 2;
        laneMarking1Dx += (((WINDOW_WEDTH / WINDOW_HEIGHT) / 2) * speed2) / 2;
        laneMarking1CDy += (WINDOW_WEDTH / WINDOW_HEIGHT) * speed2;

        colorMatCDy = laneMarking1CDy;
        colorMatCx -= ((WINDOW_WEDTH / WINDOW_HEIGHT) * 2) * speed2;

        speed2 += 0.1;
    }
    if (laneMarking1CDy >= WINDOW_HEIGHT / 2 + (WINDOW_WEDTH / WINDOW_HEIGHT) * 4)
    {
        startMovingLane2 = true;
    }
    if (laneMarking1CDy >= WINDOW_HEIGHT)
    {
        laneMarking1Ax = WINDOW_WEDTH / 2;
        laneMarking1Bx = WINDOW_WEDTH / 2;
        laneMarking1Cx = WINDOW_WEDTH / 2;
        laneMarking1Dx = WINDOW_WEDTH / 2;
        laneMarking1ABy = WINDOW_HEIGHT / 2;
        laneMarking1CDy = WINDOW_HEIGHT / 2;
        speed1 = 0.1;
        speed2 = 0.1;
    }
    if (startMovingLane2)
    {
        if (laneMarking2ABy <= WINDOW_HEIGHT)
        {
            laneMarking2Ax -= (((WINDOW_WEDTH / WINDOW_HEIGHT) / 2) * speed3) / 2;
            laneMarking2Bx += (((WINDOW_WEDTH / WINDOW_HEIGHT) / 2) * speed3) / 2;
            laneMarking2ABy += (WINDOW_WEDTH / WINDOW_HEIGHT) * speed3;
            speed3 += 0.1;
        }
        if (laneMarking2ABy >= WINDOW_HEIGHT - (WINDOW_HEIGHT / 4))
        {
            laneMarking2Cx -= (((WINDOW_WEDTH / WINDOW_HEIGHT) / 2) * speed4) / 2;
            laneMarking2Dx += (((WINDOW_WEDTH / WINDOW_HEIGHT) / 2) * speed4) / 2;
            laneMarking2CDy += (WINDOW_WEDTH / WINDOW_HEIGHT) * speed4;
            speed4 += 0.1;
        }
        if (laneMarking2CDy >= WINDOW_HEIGHT)
        {
            laneMarking2Ax = WINDOW_WEDTH / 2;
            laneMarking2Bx = WINDOW_WEDTH / 2;
            laneMarking2Cx = WINDOW_WEDTH / 2;
            laneMarking2Dx = WINDOW_WEDTH / 2;
            laneMarking2ABy = WINDOW_HEIGHT / 2;
            laneMarking2CDy = WINDOW_HEIGHT / 2;
            speed3 = 0.1;
            speed4 = 0.1;
            startMovingLane2 = false;
        }
    }
    // if (!startMovingRandomShape)
    // {
    //     // srand(time(NULL));
    //     // randomShape = rand() % 10;
    //     // randomShape = 1;
    //     startMovingRandomShape = true;
    // }
    if (colorMatCDy >= WINDOW_HEIGHT)
    {
        colorMatABy = WINDOW_HEIGHT / 2;
        colorMatAx = WINDOW_WEDTH / 2;
        colorMatCx = WINDOW_WEDTH / 2;
        colorMatCDy = WINDOW_HEIGHT / 2;
        // startMovingRandomShape = false;
    }

    // Move player
    if (movePlayerLeft == true)
    {
        if (playerX - playerSpeed * playerSpeed >= 0)
        {
            playerX -= playerSpeed * playerSpeed;
            playerShadowPointX -= playerSpeed * playerSpeed;
            playerObliqueABx -= (playerSpeed / speedDifference) * (playerSpeed / speedDifference);
        }
        else
        {
            playerX = 0;
            playerShadowPointX = 0 - (PLAYER_SIZE + PLAYER_SIZE / 2);
            playerObliqueABx = PLAYER_SIZE + PLAYER_SIZE / 4;
        }
    }
    if (movePlayerRight == true)
    {
        if (playerX + playerSpeed * playerSpeed <= WINDOW_WEDTH - PLAYER_SIZE)
        {
            playerX += playerSpeed * playerSpeed;
            playerShadowPointX += playerSpeed * playerSpeed;
            playerObliqueABx += (playerSpeed / speedDifference) * (playerSpeed / speedDifference);
        }
        else
        {
            playerX = WINDOW_WEDTH - PLAYER_SIZE;
            playerShadowPointX = (WINDOW_WEDTH - PLAYER_SIZE) - (PLAYER_SIZE + PLAYER_SIZE / 2);
            playerObliqueABx = WINDOW_WEDTH - PLAYER_SIZE / 2;
        }
    }
    playerObliqueCDx = playerObliqueABx - (PLAYER_SIZE - PLAYER_SIZE / 4);

    /* Road

               A
               .
              / \
             /   \
            /_____\
           B       C
     */
    SDL_FPoint roadA = {WINDOW_WEDTH / 2, WINDOW_HEIGHT / 2};
    SDL_FPoint roadB = {0, WINDOW_HEIGHT};
    SDL_FPoint roadC = {WINDOW_WEDTH, WINDOW_HEIGHT};

    SDL_Vertex road[3] = {
        {roadA, {0.2, 0.2, 0.2, 1}},
        {roadB, {0.2, 0.2, 0.2, 1}},
        {roadC, {0.2, 0.2, 0.2, 1}}};

    /* Color mat

            C +--+ D
             /   |
            /    |
           /     |
        A +------+ B
    */
    SDL_FPoint colorMatA = {colorMatAx, colorMatABy};
    SDL_FPoint colorMatB = {colorMatBDx, colorMatABy};
    SDL_FPoint colorMatC = {colorMatCx, colorMatCDy};
    SDL_FPoint colorMatD = {colorMatBDx, colorMatCDy};

    SDL_Vertex colorMat[6] = {
        {colorMatA, {0.5, 0, 0, 1}},
        {colorMatB, {0.5, 0, 0, 1}},
        {colorMatC, {0.5, 0, 0, 1}},
        
        {colorMatD, {0.5, 0, 0, 1}},
        {colorMatB, {0.5, 0, 0, 1}},
        {colorMatC, {0.5, 0, 0, 1}}};

    SDL_FPoint laneMarking1A = {laneMarking1Ax, laneMarking1ABy};
    SDL_FPoint laneMarking1B = {laneMarking1Bx, laneMarking1ABy};
    SDL_FPoint laneMarking1C = {laneMarking1Cx, laneMarking1CDy};
    SDL_FPoint laneMarking1D = {laneMarking1Dx, laneMarking1CDy};
    SDL_FPoint laneMarking2A = {laneMarking2Ax, laneMarking2ABy};
    SDL_FPoint laneMarking2B = {laneMarking2Bx, laneMarking2ABy};
    SDL_FPoint laneMarking2C = {laneMarking2Cx, laneMarking2CDy};
    SDL_FPoint laneMarking2D = {laneMarking2Dx, laneMarking2CDy};

    SDL_Vertex laneMarking[12] = {
        {laneMarking1A, {1, 1, 1, 1}},
        {laneMarking1B, {1, 1, 1, 1}},
        {laneMarking1C, {1, 1, 1, 1}},

        {laneMarking1B, {1, 1, 1, 1}},
        {laneMarking1C, {1, 1, 1, 1}},
        {laneMarking1D, {1, 1, 1, 1}},

        {laneMarking2A, {1, 1, 1, 1}},
        {laneMarking2B, {1, 1, 1, 1}},
        {laneMarking2C, {1, 1, 1, 1}},

        {laneMarking2B, {1, 1, 1, 1}},
        {laneMarking2C, {1, 1, 1, 1}},
        {laneMarking2D, {1, 1, 1, 1}}};

    /* Player box

                          C >  +--------+  < B
                              /|       /|
                             / |      / |
        playerX, playerY >  +--------+  |
                            |  |     |  |
                       D >  |  +-----|--+  < A
                            | /      | /
                            |/       |/
                            +--------+
    */

    SDL_FPoint playerObliqueA = {playerObliqueABx, playerObliqueADy};
    SDL_FPoint playerObliqueB = {playerObliqueABx, playerObliqueBCy};
    SDL_FPoint playerObliqueC = {playerObliqueCDx, playerObliqueBCy};
    SDL_FPoint playerObliqueD = {playerObliqueCDx, playerObliqueADy};
    SDL_FPoint playerObliqueFrontA = {playerX + PLAYER_SIZE, playerY + PLAYER_SIZE};
    SDL_FPoint playerObliqueFrontB = {playerX + PLAYER_SIZE, playerY};
    SDL_FPoint playerObliqueFrontC = {playerX, playerY};
    SDL_FPoint playerObliqueFrontD = {playerX, playerY + PLAYER_SIZE};
    SDL_FPoint playerShadowPoint = {playerShadowPointX, playerShadowPointY};

    SDL_Vertex playerOblique[27] = {
        {playerObliqueA, {0, 1, 0, 1}},
        {playerObliqueB, {0, 1, 0, 1}},
        {playerObliqueFrontA, {0, 1, 0, 1}},

        {playerObliqueB, {0, 1, 0, 1}},
        {playerObliqueFrontB, {0, 1, 0, 1}},
        {playerObliqueFrontA, {0, 1, 0, 1}},

        {playerObliqueC, {0, 0.5, 0, 1}},
        {playerObliqueD, {0, 0.3, 0, 1}},
        {playerObliqueFrontD, {0, 0.3, 0, 1}},

        {playerObliqueC, {0, 0.5, 0, 1}},
        {playerObliqueFrontC, {0, 0.5, 0, 1}},
        {playerObliqueFrontD, {0, 0.3, 0, 1}},

        {playerObliqueB, {1, 1, 0.7, 1}},
        {playerObliqueC, {0, 1, 0, 1}},
        {playerObliqueFrontC, {0, 1, 0, 1}},

        {playerObliqueB, {1, 1, 0.7, 1}},
        {playerObliqueFrontB, {1, 1, 0.7, 1}},
        {playerObliqueFrontC, {0, 1, 0, 1}},

        {playerShadowPoint, {0, 0, 0, 0.5}},
        {playerObliqueFrontD, {0, 0, 0, 0.5}},
        {playerObliqueD, {0, 0, 0, 0.5}},

        {playerObliqueFrontA, {0, 0.5, 0, 1}},
        {playerObliqueFrontB, {0, 0.5, 0, 1}},
        {playerObliqueFrontC, {0, 0.2, 0, 1}},

        {playerObliqueFrontA, {0, 0.5, 0, 1}},
        {playerObliqueFrontD, {0, 0.2, 0, 1}},
        {playerObliqueFrontC, {0, 0.2, 0, 1}}};

    SDL_FRect sky = {0, 0, WINDOW_WEDTH, WINDOW_HEIGHT / 2};
    SDL_SetRenderDrawColor(renderer, 0, 145, 255, 255);

    SDL_RenderFillRect(renderer, &sky);
    SDL_RenderGeometry(renderer, NULL, road, 3, NULL, 0);
    // SDL_RenderGeometry(renderer, NULL, colorMat, 6, NULL, 0);
    SDL_RenderGeometry(renderer, NULL, laneMarking, 12, NULL, 0);
    SDL_RenderGeometry(renderer, NULL, playerOblique, 27, NULL, 0);

    SDL_RenderPresent(renderer);
    SDL_Delay(16);
    return SDL_APP_CONTINUE;
}

void SDL_AppQuit(void *appstate, SDL_AppResult result)
{
    printf("Bye!");
}