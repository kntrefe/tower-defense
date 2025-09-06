#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#ifndef TEXTURES_HPP
#define TEXTURES_HPP

    namespace textures
    {
        // Tiles
        SDL_Texture* tile[15];

        // Towers
        SDL_Texture* tower[5];

        // Enemies
        SDL_Texture* enemy[4];

        // Projectiles
        SDL_Texture* projectile[5];

    };

#endif