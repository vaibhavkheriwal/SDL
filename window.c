#include "SDL3/SDL.h"
#include <stdio.h>
#include <stdbool.h>
#include <string.h>

#define WINDOW_HEIGHT 600
#define WINDOW_WEDTH 1200

int main(int argc, char const *argv[])
{
    // Initialize SDL
    if (SDL_Init(SDL_INIT_VIDEO) == true)
    {
        printf("Success: Initialize the window\n");
    }
    else
    {
        printf("Failed: %s\n", SDL_GetError());
    }

    // Create a window
    SDL_Window *win = SDL_CreateWindow("SDL3 Window", WINDOW_WEDTH, WINDOW_HEIGHT, 0);
    if (win != NULL)
    {
        printf("Success: Window is created\n");
    }
    else
    {
        printf("Failed: %s\n", SDL_GetError());
    }

    // Renderer, event, game loop and other variables
    SDL_Renderer *anyRenderer = SDL_CreateRenderer(win, NULL);
    SDL_Event anyEvent;
    bool gameLoop = true;
    int cubeHeight = 0;
    int cubeWedth = 0;
    char helloMessage[] = "Hello World!";
    int helloMessageLength = strlen(helloMessage);
    float textScale4 = 4;
    int colorPicker = 1;

    while (gameLoop == true) // Game Loop
    {
        while (SDL_PollEvent(&anyEvent)) // Event loop
        {
            if (anyEvent.type == SDL_EVENT_QUIT)
            {
                gameLoop = false;
                printf("Success: Quit operation");
            }
        }
        SDL_SetRenderDrawColor(anyRenderer, 0, 0, 0, 255);
        SDL_RenderClear(anyRenderer);

        switch (colorPicker)
        {
        case 1:
            SDL_SetRenderDrawColor(anyRenderer, 200, 0, 0, 255);
            break;

        case 2:
            SDL_SetRenderDrawColor(anyRenderer, 252, 186, 3, 255);
            break;

        case 3:
            SDL_SetRenderDrawColor(anyRenderer, 215, 3, 252, 255);
            break;

        case 4:
            SDL_SetRenderDrawColor(anyRenderer, 3, 177, 252, 255);
            break;

        case 5:
            SDL_SetRenderDrawColor(anyRenderer, 3, 252, 11, 255);
            break;

        case 6:
            SDL_SetRenderDrawColor(anyRenderer, 105, 105, 105, 255);
            break;

        case 7:
            SDL_SetRenderDrawColor(anyRenderer, 255, 140, 0, 255);
            break;

        case 8:
            SDL_SetRenderDrawColor(anyRenderer, 170, 255, 0, 255);
            break;

        case 9:
            SDL_SetRenderDrawColor(anyRenderer, 255, 0, 106, 255);
            break;

        case 10:
            SDL_SetRenderDrawColor(anyRenderer, 0, 255, 140, 255);
            break;
        }

        SDL_FRect rect1 = {(WINDOW_WEDTH / 2) - (cubeWedth / 2), (WINDOW_HEIGHT / 2) - (cubeHeight / 2), cubeWedth, cubeHeight};
        SDL_RenderFillRect(anyRenderer, &rect1);
        if (cubeWedth == WINDOW_WEDTH)
        {
            cubeHeight = 0;
            cubeWedth = 0;
            SDL_RenderClear(anyRenderer);
            if (colorPicker == 10)
            {
                colorPicker = 1;
            }
            else
            {
                colorPicker++;
            }
        }
        else
        {
            cubeHeight += 10;
            cubeWedth += 20;
        }

        SDL_SetRenderDrawColor(anyRenderer, 255, 255, 255, 255);
        SDL_SetRenderScale(anyRenderer, textScale4, textScale4);
        SDL_RenderDebugText(anyRenderer, (float)((WINDOW_WEDTH / textScale4 - (SDL_DEBUG_TEXT_FONT_CHARACTER_SIZE * helloMessageLength)) / 2), (float)(((WINDOW_HEIGHT / textScale4) - SDL_DEBUG_TEXT_FONT_CHARACTER_SIZE) / 2), helloMessage);
        SDL_SetRenderScale(anyRenderer, 1, 1);

        SDL_RenderPresent(anyRenderer);
        SDL_Delay(16); // ~60 FPS
    }
    SDL_DestroyRenderer(anyRenderer);
    SDL_DestroyWindow(win);
    SDL_Quit();
    return 0;
}