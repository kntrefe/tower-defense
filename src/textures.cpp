#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <textures.hpp>
#include <map.hpp>

void loadTowers(SDL_Renderer* renderer)
{
    textures::tower[0] = IMG_LoadTexture(renderer, "assets/images/weapons/towerDefense_tile250.png");
    textures::tower[1] = IMG_LoadTexture(renderer, "assets/images/weapons/towerDefense_tile204.png");
};

void loadEnemies(SDL_Renderer* renderer)
{
    textures::enemy[0] = IMG_LoadTexture(renderer, "assets/images/enemies/towerDefense_tile245.png");
    textures::enemy[1] = IMG_LoadTexture(renderer, "assets/images/enemies/towerDefense_tile246.png");
    textures::enemy[2] = IMG_LoadTexture(renderer, "assets/images/enemies/towerDefense_tile247.png");
    textures::enemy[3] = IMG_LoadTexture(renderer, "assets/images/enemies/towerDefense_tile248.png");
};

void loadProjectiles(SDL_Renderer* renderer)
{
    textures::projectile[0] = IMG_LoadTexture(renderer, "assets/images/weapons/towerDefense_tile251.png");
};

void loadTiles(SDL_Renderer* renderer)
{
    textures::tile[0] = IMG_LoadTexture(renderer, "assets/images/tiles/towerDefense_tile124.png");
    textures::tile[1] = IMG_LoadTexture(renderer, "assets/images/tiles/towerDefense_tile232.png");
    textures::tile[2] = IMG_LoadTexture(renderer, "assets/images/tiles/towerDefense_tile230.png");
    textures::tile[3] = IMG_LoadTexture(renderer, "assets/images/tiles/towerDefense_tile233.png");
    textures::tile[4] = IMG_LoadTexture(renderer, "assets/images/tiles/towerDefense_tile253.png");
    textures::tile[5] = IMG_LoadTexture(renderer, "assets/images/tiles/towerDefense_tile254.png");
    textures::tile[6] = IMG_LoadTexture(renderer, "assets/images/tiles/towerDefense_tile208.png");
    textures::tile[7] = IMG_LoadTexture(renderer, "assets/images/tiles/towerDefense_tile255.png");
    textures::tile[8] = IMG_LoadTexture(renderer, "assets/images/tiles/towerDefense_tile234.png");
    textures::tile[9] = IMG_LoadTexture(renderer, "assets/images/tiles/towerDefense_tile207.png");
    textures::tile[10] = IMG_LoadTexture(renderer, "assets/images/tiles/towerDefense_tile210.png");
    textures::tile[11] = IMG_LoadTexture(renderer, "assets/images/tiles/towerDefense_tile209.png");
    textures::tile[12] = IMG_LoadTexture(renderer, "assets/images/tiles/towerDefense_tile211.png");
};

// Load Map.
SDL_Texture* createMap(SDL_Renderer* renderer, int map[][constants::MAP_TILE_X_NUM] ,SDL_Texture* tile[], int mapWidth, int mapHeight, float tileWidth, float tileHeight)
{
    SDL_Texture* mapTexture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_TARGET, (mapWidth * tileWidth), (mapHeight * tileHeight));

    SDL_SetRenderTarget(renderer, mapTexture);

    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    for (int y = 0; y < mapHeight; y++)
    {
        for (int x = 0; x < mapWidth; x++) 
        {
            SDL_FRect tileRect = (SDL_FRect) {(x * tileWidth), (y * tileHeight), tileWidth, tileHeight};

            switch (map[y][x])
            {
                case 0:
                    SDL_RenderTexture(renderer, tile[0],NULL, &tileRect);
                    break;
            
                case 1:
                    SDL_RenderTexture(renderer, tile[1], NULL, &tileRect);
                    break;

                case 2:
                    SDL_RenderTexture(renderer, tile[2],NULL, &tileRect);
                    break;
            
                case 3:
                    SDL_RenderTexture(renderer, tile[3], NULL, &tileRect);
                    break;

                case 4:
                    SDL_RenderTexture(renderer, tile[4], NULL, &tileRect);
                    break;

                case 5:
                    SDL_RenderTexture(renderer, tile[5], NULL, &tileRect);
                    break;

                case 6:
                    SDL_RenderTexture(renderer, tile[6], NULL, &tileRect);
                    break;

                case 7:
                    SDL_RenderTexture(renderer, tile[7], NULL, &tileRect);
                    break; 

                case 8:
                    SDL_RenderTexture(renderer, tile[8], NULL, &tileRect);
                    break;

                case 9:
                    SDL_RenderTexture(renderer, tile[9], NULL, &tileRect);
                    break;

                case 10:
                    SDL_RenderTexture(renderer, tile[10], NULL, &tileRect);
                    break;

                case 11:
                    SDL_RenderTexture(renderer, tile[11], NULL, &tileRect);
                    break;

                case 12:
                    SDL_RenderTexture(renderer, tile[12], NULL, &tileRect);
                    break;
            };
        };
    };

    SDL_SetRenderTarget(renderer, NULL);
    return mapTexture;
};

// Load all textures
void loadTextures(SDL_Renderer* renderer)
{
    // Load Enviorements
    loadTowers(renderer);
    loadEnemies(renderer);
    loadProjectiles(renderer);

    // Load Map.
    loadTiles(renderer);
    Map::map1 = createMap(renderer, Layers::map1_Layer1, textures::tile, constants::MAP_TILE_X_NUM, constants::MAP_TILE_Y_NUM, constants::TILE_WIDTH, constants::TILE_HEIGHT);
};