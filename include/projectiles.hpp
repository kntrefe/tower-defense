#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <constants.hpp>
#include <enums.hpp>
#include <global.hpp>

#ifndef PROJECTILES_HPP
#define PROJECTILES_HPP

    class Projectiles
    {

        private:
            // Settings
            float x;
            float velX;
            float y;
            float velY;
            float velDir;
            double angle;
            double angleRenderer;
            double angleFixer;

            // Textures.
            SDL_Texture* typeTexture; // Selected Texture.

            // Functions
            void calcMotion(float enemyX, float enemY, bool enemyIsAlive);
            void checkHit(float enemyX, float enemyY);
            void destroyProjectile();

        public:
            // Functions
            float getProjectile_X();
            float getProjectile_Y();

            // Status
            int targetEnemyNum;
            bool isTargeted;
            bool isHit;

            // Functions
            void createProjectile(SDL_Renderer* renderer, float startX, float startY, int projectileType, int TargetEnemy);
            void updateProjectile(SDL_Renderer* renderer, Enemies enemy[]);
    };
#endif