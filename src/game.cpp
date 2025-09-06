#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <constants.hpp>
#include <enums.hpp>
#include <global.hpp>
#include <map.hpp>
#include "tower.cpp"
#include "enemy.cpp"
#include "projectiles.cpp"

bool areaSelected = 0;
float mouseX = 0.0f;
float mouseY = 0.0f;

// Init all game parameters.
void initGame(SDL_Renderer* renderer)
{

};

void checkEvents(SDL_Event event)
{
    // Bird Events.
    switch (event.type)
    {
        case (SDL_EVENT_MOUSE_BUTTON_DOWN):
            if (event.button.button == SDL_BUTTON_LEFT)
            {
                mouseX = event.motion.x;
                mouseY = event.motion.y;
                areaSelected = 1;
                break;
            };
    };
};

/*
void startGame(SDL_Texture* waitTexture, SDL_Texture* deadTexture)
{

};

// Check Score.
void checkScore(SDL_Renderer* renderer)
{  

};
*/
void plantTower(SDL_Renderer* renderer, float createX, float createY)
{
    // Check for unTargeted Projectiles
   for (int _ACT_TOWER_ = 0; _ACT_TOWER_ < constants::MAX_TOWER; _ACT_TOWER_++)
    {
        if (!tower[_ACT_TOWER_].isPlanted) 
        {
            tower[_ACT_TOWER_].plantTower(renderer, mouseX, mouseY);
            break;
        };
    };
    areaSelected = 0;
};


void createEnemy(SDL_Renderer* renderer) 
{
    static Uint64 lastShotTime;
    Uint64 now = SDL_GetTicks();
    if ((now - lastShotTime) >= constants::ENEMY_CREATE_COOLDOWN_MS)
    {
        for (int _ACT_ENEMY_ = 0; _ACT_ENEMY_ < constants::MAX_PROJECTILE; _ACT_ENEMY_++)
        {
            if (!enemy[_ACT_ENEMY_].isAlive)
            {
                enemy[_ACT_ENEMY_].createEnemy(renderer, Paths::map1_Path);
                lastShotTime = SDL_GetTicks();
                break;
            };
        };
    };
};

void updateGame(SDL_Renderer* renderer)
{
    // Clear Render Window.        
    SDL_SetRenderDrawColor(renderer, COLOR_BLACK::r, COLOR_BLACK::g, COLOR_BLACK::b, COLOR_BLACK::a);
    SDL_RenderClear(renderer);

    // Render Map.
    SDL_RenderTexture(renderer, Map::map1, NULL, NULL);

    // Plant Tower
    if (areaSelected) {plantTower(renderer, mouseX, mouseY);};

    // Create Enemy
    createEnemy(renderer);

    // Update Towers
    for (int _ACT_TOWER_ = 0; _ACT_TOWER_ < constants::MAX_TOWER; _ACT_TOWER_++)
    {
        if (tower[_ACT_TOWER_].isPlanted) 
        {
            tower[_ACT_TOWER_].updateTower(renderer, enemy, projectile);
        };
    };

    // Update Enemies
    for (int _ACT_ENEMY_ = 0; _ACT_ENEMY_ < constants::MAX_PROJECTILE; _ACT_ENEMY_++)
    {
        if (enemy[_ACT_ENEMY_].isAlive)
        {
            enemy[_ACT_ENEMY_].updateEnemy(renderer, Paths::map1_Path);
        };
    };

    // Update Projectiles
    for (int _ACT_PROJECTILE_ = 0; _ACT_PROJECTILE_ < constants::MAX_PROJECTILE; _ACT_PROJECTILE_++)
    {
        if (projectile[_ACT_PROJECTILE_].isTargeted)
        {
           projectile[_ACT_PROJECTILE_].updateProjectile(renderer, enemy);
        };
    };
    
    // Update Window.
    SDL_RenderPresent(renderer);
    SDL_Delay(constants::FRAMERATE);
};

