#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <iostream>
#include <constants.hpp>
#include <global.hpp>
#include "game.cpp"
#include "textures.cpp"

int main(int argc, char* argv[]) 
{
    // Create Window.
    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window* window = SDL_CreateWindow("Tower Defense", constants::WIDTH, constants::HEIGHT, SDL_WINDOW_RESIZABLE);

    // Create Renderer.
    SDL_Renderer* renderer = SDL_CreateRenderer(window, NULL);

    // Load Textures
    loadTextures(renderer);

    // Loop Params.
    bool loop = 0;
    global::running = 0;

    SDL_Event event;
    // Game Loop.
    while (!loop)
    {
        while (SDL_PollEvent(&event))
        {   
            // Check Quit Event Game.
            if (event.type == SDL_EVENT_QUIT) {loop = 1;};
            checkEvents(event);
        };
        updateGame(renderer);
    };

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
};