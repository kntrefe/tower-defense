#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <constants.hpp>
#include <enums.hpp>
#include <global.hpp>
#include <map.hpp>

#ifndef ENEMY_HPP
#define ENEMY_HPP

    class Enemies
    {
        private:
            // Settings
            float x;
            float y;
            float velocityX;
            float velocityY;
            float dirX;
            float dirY;
            double angle;

            bool pathChangeFlag;
            bool pathXReached;
            bool pathYReached;

            int activePath;
            
            // Textures.
            SDL_Texture* typeTexture; // Selected Texture.

            // Functions
            void checkPath(pathCoordiante map_Path[]);
            void pathChange(pathCoordiante map_Path[]);
            void enemyMotion();
            void checkHit();
            void destroyEnemy();

        public:
            // Status
            bool isAlive;

            // Functions
            float getEnemy_X();
            float getEnemy_Y();

            //void createProjectile(SDL_Renderer* renderer, float startX, float startY, int ProjectileType, int TargetEnemy);
            void createEnemy(SDL_Renderer* renderer, pathCoordiante map_Path[]);
            void updateEnemy(SDL_Renderer* renderer, pathCoordiante map_Path[]);
    };
#endif