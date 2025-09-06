#include <constants.hpp>
#include <tower.hpp>
#include <textures.hpp>

Towers tower[constants::MAX_TOWER];

void Towers::plantTower(SDL_Renderer* renderer, float plantX, float plantY)
{
    Towers::isPlanted = 1;
    Towers::isTargeted = 0;
    Towers::x = plantX;
    Towers::y = plantY;
    Towers::angle = 0;
    Towers::lastShotTime = 0;
};

void Towers::updateTower(SDL_Renderer* renderer, Enemies enemy[], Projectiles projectile[])
{
    if (!Towers::isTargeted) {Towers::checkEnemies(enemy);} 
    
    if (Towers::isTargeted)
    {
        fireCondition(renderer, enemy, projectile);

        if (!enemy[Towers::targetEnemy].isAlive)
        {
            Towers::isTargeted = 0;
            Towers::lastShotTime = 0;
        };
    };

    SDL_FRect towerRect = (SDL_FRect) {Towers::x, Towers::y, constants::TOWER_WIDTH, constants::TOWER_HEIGHT};
    SDL_RenderTextureRotated(renderer, textures::tower[1], NULL, &towerRect, Towers::angle, NULL, SDL_FLIP_NONE);
};

void Towers::checkEnemies(Enemies enemy[])
{
    for (int _ACT_ENEMY_ = 0; _ACT_ENEMY_ < constants::MAX_ENEMY; _ACT_ENEMY_++)
    {
        if (enemy[_ACT_ENEMY_].isAlive == 1)
        {
            if ((((Towers::x - constants::TOWER_SIGHT) < enemy[_ACT_ENEMY_].getEnemy_X()) && ((Towers::x + constants::TOWER_SIGHT) > enemy[_ACT_ENEMY_].getEnemy_X()))
                && (((Towers::y - constants::TOWER_SIGHT) < enemy[_ACT_ENEMY_].getEnemy_Y()) && ((Towers::y + constants::TOWER_SIGHT) > enemy[_ACT_ENEMY_].getEnemy_Y())))
            {
                Towers::isTargeted = 1;
                Towers::targetEnemy = _ACT_ENEMY_;
                break;
            };
        };
    };
};

bool Towers::canShoot() 
{
    Uint64 now = SDL_GetTicks();
    return (now - Towers::lastShotTime) >= constants::TOWER_SHOOT_COOLDOWN_MS;
};

void Towers::fireCondition(SDL_Renderer* renderer, Enemies enemy[], Projectiles projectile[])
{
    if (Towers::canShoot())
    {
        for (int _ACT_PROJECTILE_ = 0; _ACT_PROJECTILE_ < constants::MAX_PROJECTILE; _ACT_PROJECTILE_++)
        {
            if (!projectile[_ACT_PROJECTILE_].isTargeted)
            {
                projectile[_ACT_PROJECTILE_].createProjectile(renderer, Towers::x, Towers::y, enums::arrow, Towers::targetEnemy);
                Towers::lastShotTime = SDL_GetTicks();
                break;
            };
        };
    };
};