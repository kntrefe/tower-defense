#include <projectiles.hpp>
#include <textures.hpp>
#include <enemy.hpp>
#include <math.h>

Projectiles projectile[constants::MAX_PROJECTILE];

// Degrees to Radian Function.
double DEG_TO_RAD(double degrees) {return degrees * M_PI / 180;} ;

// Get Actual Positions
float Projectiles::getProjectile_X() {return Projectiles::x;};
float Projectiles::getProjectile_Y() {return Projectiles::y;};

void Projectiles::createProjectile(SDL_Renderer* renderer, float startX, float startY, int projectileType, int TargetEnemy)
{
    switch (projectileType)
    {
        case enums::arrow: // Create an arrow
            Projectiles::typeTexture = textures::projectile[0];
            Projectiles::angleFixer = 90;
            break;
    };

    Projectiles::x = startX;
    Projectiles::y = startY;
    Projectiles::velX = 0.0f;
    Projectiles::velY = 0.0f;
    Projectiles::velDir = 0.0f;
    Projectiles::angle = 0.0;
    Projectiles::targetEnemyNum = TargetEnemy;
    Projectiles::isTargeted = 1;
};

void Projectiles::calcMotion(float enemyX, float enemyY, bool enemyIsAlive)
{
    // Increase Direct Velocity.
    Projectiles::velDir = (Projectiles::velDir + constants::PROJECTILE_ACC);
    if (Projectiles::velDir > constants::PROJECTILE_MAX_VEL) {Projectiles::velDir = constants::PROJECTILE_MAX_VEL;};

    // Calculate angle between enemy and projectile.
    if (enemyIsAlive)
    {
        Projectiles::angle = (((atan2f(((enemyY + (constants::ENEMY_HEIGHT/3)) - Projectiles::y), ((enemyX + (constants::ENEMY_WIDTH/3)) - Projectiles::x)) * 180) / M_PI));
        if (Projectiles::angle < 0.0) {Projectiles::angle = Projectiles::angle + constants::CIRCLE_PERIOD;}; // Range Angle 0 - 360.
    };

    // Calculate Actual Velocity.
    Projectiles::velX = Projectiles::velDir * cos(DEG_TO_RAD(Projectiles::angle));
    Projectiles::velY = Projectiles::velDir * sin(DEG_TO_RAD(Projectiles::angle));

    // Calculate Actual Position.
    Projectiles::x = (Projectiles::x + Projectiles::velX);
    Projectiles::y = (Projectiles::y + Projectiles::velY);

    // Fix Angle Texture.
    Projectiles::angleRenderer = fmod((Projectiles::angle + Projectiles::angleFixer), constants::CIRCLE_PERIOD);
};

void Projectiles::updateProjectile(SDL_Renderer* renderer, Enemies enemy[])
{
    // Calculate Angle and Velocity.
    Projectiles::calcMotion(enemy[targetEnemyNum].getEnemy_X(), enemy[targetEnemyNum].getEnemy_Y(), enemy[targetEnemyNum].isAlive);

    // Render Projectile.
    SDL_FRect projectileRect = (SDL_FRect) {Projectiles::x, Projectiles::y, constants::PROJECTILE_WIDTH, constants::PROJECTILE_HEIGHT};
    SDL_RenderTextureRotated(renderer, Projectiles::typeTexture, NULL, &projectileRect, Projectiles::angleRenderer, NULL, SDL_FLIP_NONE);

    // Check Enemy Hit.
    Projectiles::checkHit(enemy[targetEnemyNum].getEnemy_X(), enemy[targetEnemyNum].getEnemy_Y());
};

void Projectiles::checkHit(float enemyX, float enemyY)
{
    // Check for Borders.
    if ((Projectiles::x > constants::WIDTH) || (Projectiles::x < 0.0f) || (Projectiles::y > constants::HEIGHT) || (Projectiles::y < 0.0f))
    {
        Projectiles::destroyProjectile();
    };

    // Check Enemy Hit.
    if (((Projectiles::x >= (enemyX - constants::HIT_DEADBAND)) && (Projectiles::x <= (enemyX + (constants::ENEMY_WIDTH / 2) + constants::HIT_DEADBAND))) 
        && ((Projectiles::y >= (enemyY - constants::HIT_DEADBAND)) && (Projectiles::y <= (enemyY + (constants::ENEMY_HEIGHT / 2) + constants::HIT_DEADBAND))))
    {
        Projectiles::destroyProjectile();
    };
};

void Projectiles::destroyProjectile()
{
    Projectiles::x = 0.0f;
    Projectiles::y = 0.0f;
    Projectiles::velX = 0.0f;
    Projectiles::velY = 0.0f;
    Projectiles::velDir = 0.0f;
    Projectiles::angle = 0.0f;
    Projectiles::angleRenderer = 0.0f;
    Projectiles::targetEnemyNum = 0;
    Projectiles::isTargeted = 0;
};