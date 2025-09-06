#include <constants.hpp>
#include <enemy.hpp>
#include <textures.hpp>

Enemies enemy[constants::MAX_ENEMY];

// Get Actual Positions
float Enemies::getEnemy_X() {return Enemies::x;};
float Enemies::getEnemy_Y() {return Enemies::y;};

void Enemies::createEnemy(SDL_Renderer* renderer, pathCoordiante map_Path[])
{
    Enemies::isAlive = 1;
    Enemies::x = map_Path[0].x;
    Enemies::y = map_Path[0].y;
    Enemies::velocityX = 0.0f;
    Enemies::velocityY = 0.0f;
    Enemies::dirX = 0;
    Enemies::dirY = 0;
    Enemies::angle = 0;
    Enemies::activePath = 1;
    Enemies::pathXReached = 0;
    Enemies::pathYReached = 0;
    Enemies::pathChangeFlag = 1;
};

void Enemies::pathChange(pathCoordiante map_Path[])
{
    // Check X Path Coordinate
    if (Enemies::x < map_Path[Enemies::activePath].x)
    {
        Enemies::dirX = 1; // Forward Motion.
    }
    else if (Enemies::x > map_Path[Enemies::activePath].x)
    {
        Enemies::dirX = -1; // Backward Motion.
    }
    else if (Enemies::x == map_Path[Enemies::activePath].x)
    {
        Enemies::dirX = 0; // No motion for this coordinate.
    };

        // Check Y Path Coordinate
    if (Enemies::y < map_Path[Enemies::activePath].y)
    {
        Enemies::dirY = 1; // Forward Motion.
    }
    else if (Enemies::y > map_Path[Enemies::activePath].y)
    {
        Enemies::dirY = -1; // Backward Motion.
    }
    else if (Enemies::y == map_Path[Enemies::activePath].y)
    {
        Enemies::dirY = 0; // No motion for this coordinate.
    };
    
    Enemies::pathXReached = 0;
    Enemies::pathYReached = 0;
    Enemies::pathChangeFlag = 0;
};

void Enemies::checkPath(pathCoordiante map_Path[])
{
    // Check X Position
    if (dirX == 1)
    {
        if (Enemies::x > (map_Path[Enemies::activePath].x)) {Enemies::pathXReached = 1;};
    }
    else if (dirX == -1)
    {
        if (Enemies::x < (map_Path[Enemies::activePath].x)) {Enemies::pathXReached = 1;};
    }
    else if (dirX == 0)
    {
        Enemies::pathXReached = 1;
    }
    else
    {
        Enemies::pathXReached = 0;
    };

    // Check Y Position
    if (dirY == 1)
    {
        if (Enemies::y > (map_Path[Enemies::activePath].y)) {Enemies::pathYReached = 1;};
    }
    else if (dirY == -1)
    {
        if (Enemies::y < (map_Path[Enemies::activePath].y)) {Enemies::pathYReached = 1;};
    }
    else if (dirY == 0)
    {
        Enemies::pathYReached = 1;
    }
    else
    {
        Enemies::pathYReached = 0;
    };

    if ((Enemies::pathXReached == 1) && (Enemies::pathYReached == 1))
    {
        Enemies::activePath = Enemies::activePath + 1;
        Enemies::pathChangeFlag = 1;
    }; 
};

void Enemies::enemyMotion()
{
    if (!Enemies::pathXReached) {Enemies::x = Enemies::x + (constants::ENEMY_VELOCITY * Enemies::dirX);} else {Enemies::dirX = 0;};
    if (!Enemies::pathYReached) {Enemies::y = Enemies::y + (constants::ENEMY_VELOCITY * Enemies::dirY);} else {Enemies::dirY = 0;};
    if (Enemies::dirX == 1) {Enemies::angle = 0;} else if (Enemies::dirX == -1) {Enemies::angle = 180;};
    if (Enemies::dirY == 1) {Enemies::angle = 90;} else if (Enemies::dirY == -1) {Enemies::angle = 270;};
};

void Enemies::updateEnemy(SDL_Renderer* renderer, pathCoordiante map_Path[])
{
    if (Enemies::pathChangeFlag) {Enemies::pathChange(map_Path);};

    Enemies::checkPath(map_Path);
    
    Enemies::enemyMotion();

    SDL_FRect enemyRect = (SDL_FRect) {Enemies::x, Enemies::y, constants::ENEMY_WIDTH, constants::ENEMY_HEIGHT};
    SDL_RenderTextureRotated(renderer, textures::enemy[1], NULL, &enemyRect, Enemies::angle, NULL, SDL_FLIP_NONE);

    Enemies::checkHit();
};

void Enemies::checkHit()
{
    // Check for Borders.
    if ((Enemies::x > constants::WIDTH) || (Enemies::x < 0.0f) || (Enemies::y > constants::HEIGHT) || (Enemies::y < 0.0f))
    {
        Enemies::destroyEnemy();
    };

    // Check Enemy Hit.
    /*
    for (int _ACT_PROJECTILE_ = 0; _ACT_PROJECTILE_ < constants::MAX_PROJECTILE; _ACT_PROJECTILE_++)
    {
        if (((projectile[_ACT_PROJECTILE_].getProjectile_X() >= (Enemies::x + constants::ENEMY_WIDTH - constants::HIT_DEADBAND)) && (projectile[_ACT_PROJECTILE_].getProjectile_X() <= (Enemies::x - constants::ENEMY_WIDTH + constants::HIT_DEADBAND)))
            && (projectile[_ACT_PROJECTILE_].getProjectile_Y() >= (Enemies::y + constants::ENEMY_HEIGHT - constants::HIT_DEADBAND)) && (projectile[_ACT_PROJECTILE_].getProjectile_Y() <= (Enemies::y - constants::ENEMY_HEIGHT + constants::HIT_DEADBAND)))
        {
            Enemies::destroyEnemy();
        };
    };
    */
};

void Enemies::destroyEnemy()
{
    Enemies::isAlive = 0;
    Enemies::x = 0.0f;
    Enemies::y = 0.0f;
    Enemies::velocityX = 0.0f;
    Enemies::velocityY = 0.0f;
    Enemies::dirX = 0;
    Enemies::dirY = 0;
    Enemies::angle = 0;
    Enemies::activePath = 0;
    Enemies::pathXReached = 0;
    Enemies::pathYReached = 0;
    Enemies::pathChangeFlag = 0;
};