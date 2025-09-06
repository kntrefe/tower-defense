#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <constants.hpp>
#include <enums.hpp>
#include <global.hpp>
#include <map.hpp>
#include <enemy.hpp>
#include <projectiles.hpp>

#ifndef TOWERS_HPP
#define TOWERS_HPP

    class Towers
    {
        private:
            // Settings
            float x;
            float y;
            double angle;

            // Cooldown
            Uint64 lastShotTime;
            Uint64 cooldownTime;

            bool canShoot();
            void checkEnemies(Enemies enemy[]);
            void fireCondition(SDL_Renderer* renderer, Enemies enemy[], Projectiles projectile[]);

        public:
            // Status
            bool isPlanted;
            bool isTargeted;
            int targetEnemy;

            void plantTower(SDL_Renderer* renderer, float plantX, float plantY);
            void updateTower(SDL_Renderer* renderer, Enemies enemy[], Projectiles projectile[]);
    };
#endif