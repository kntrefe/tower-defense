#ifndef CONSTANTS_HPP
#define CONSTANTS_HPP

    // Constant Variables.
    namespace constants
    {
        // Screen Properties
        constexpr int WIDTH = 1280;
        constexpr int HEIGHT = 960;
        constexpr int FRAMERATE = 10;

        // Map Properties.
        constexpr int MAP_TILE_X_NUM = 20;
        constexpr int MAP_TILE_Y_NUM = 15;
        
        // Tile Properties
        constexpr float TILE_WIDTH = 64.0f;
        constexpr float TILE_HEIGHT = 64.0f;

        // Tower Properties
        constexpr int MAX_TOWER = 30;
        constexpr float TOWER_WIDTH = 64.0f;
        constexpr float TOWER_HEIGHT = 64.0f;
        constexpr float TOWER_SIGHT = 200.0f;
        constexpr Uint64 TOWER_SHOOT_COOLDOWN_MS = 1000;

        // Projectile Properties
        constexpr int MAX_PROJECTILE = 100;
        constexpr float PROJECTILE_WIDTH = 64.0f;
        constexpr float PROJECTILE_HEIGHT = 64.0f;
        constexpr float PROJECTILE_MAX_VEL = 5.0f;
        constexpr float PROJECTILE_ACC = 0.1f;
        constexpr float HIT_DEADBAND = 1.0f;

        // Enemy Properties
        constexpr float ENEMY_WIDTH = 64.0f;
        constexpr float ENEMY_HEIGHT = 64.0f;
        constexpr float ENEMY_VELOCITY = 2.0f;
        constexpr int MAX_ENEMY = 100;
        constexpr Uint64 ENEMY_CREATE_COOLDOWN_MS = 500;

        // Math
        constexpr double CIRCLE_PERIOD = 360.0;
    };
    
    // Colors.
    namespace COLOR_BLACK
    {
        constexpr Uint8 r = 0;
        constexpr Uint8 g = 0;
        constexpr Uint8 b = 0;
        constexpr Uint8 a = SDL_ALPHA_OPAQUE;
    };

    namespace COLOR_WHITE
    {
        constexpr Uint8 r = 255;
        constexpr Uint8 g = 255;
        constexpr Uint8 b = 255;
        constexpr Uint8 a = SDL_ALPHA_OPAQUE;
    };

#endif