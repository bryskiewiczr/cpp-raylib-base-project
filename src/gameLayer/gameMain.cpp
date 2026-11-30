#include <assetManager.h>
#include <fstream>
#include <gameMain.h>

#include <cmath>
#include <gameMap.h>
#include <raylib.h>

#include "helpers.h"

static struct GameData {
    GameMap gameMap;
    Camera2D camera;
} gameData;

AssetManager assetManager;

bool GameStart() {
    assetManager.LoadAll();

    gameData.gameMap.create(30, 10);
    gameData.gameMap.getBlockUnsafe(0, 0).type = Block::dirt;
    gameData.gameMap.getBlockUnsafe(1, 1).type = Block::grass;
    gameData.gameMap.getBlockUnsafe(2, 2).type = Block::goldBlock;
    gameData.gameMap.getBlockUnsafe(3, 3).type = Block::boneBricks;
    gameData.gameMap.getBlockUnsafe(4, 4).type = Block::glass;

    gameData.camera.target = {0, 0};
    gameData.camera.rotation = 0.0f;
    gameData.camera.zoom = 100.0f;

    return true;
}

bool GameUpdate() {
    float deltaTime = GetFrameTime();
    if (deltaTime > 1.0f / 5) {
        deltaTime = 1 / 5.0f;
    }

    ClearBackground({75, 75, 150, 255});

    gameData.camera.offset = {static_cast<float>(GetScreenWidth()) / 2.0f, static_cast<float>(GetScreenHeight()) / 2.0f};
    BeginMode2D(gameData.camera);

#pragma region camera movement
    if (IsKeyDown(KEY_LEFT)) gameData.camera.target.x -= 7.0f * deltaTime;
    if (IsKeyDown(KEY_RIGHT)) gameData.camera.target.x += 7.0f * deltaTime;
    if (IsKeyDown(KEY_UP)) gameData.camera.target.y -= 7.0f * deltaTime;
    if (IsKeyDown(KEY_DOWN)) gameData.camera.target.y += 7.0f * deltaTime;
#pragma endregion

    Vector2 cursorPosInWorld = GetScreenToWorld2D(GetMousePosition(), gameData.camera);
    int block_x = static_cast<int>(std::floor(cursorPosInWorld.x));
    int block_y = static_cast<int>(std::floor(cursorPosInWorld.y));

    DrawTexturePro(
        assetManager.frame,
        {0, 0, (float)assetManager.frame.width, (float)assetManager.frame.height},
        {static_cast<float>(block_x), static_cast<float>(block_y), 1, 1},
        {0, 0},
        0.0f,
        WHITE
    );

    for (int y = 0; y < gameData.gameMap.height; y++) {
        for (int x = 0; x < gameData.gameMap.width; x++) {
            auto &b = gameData.gameMap.getBlockUnsafe(x, y);
            if (b.type != Block::air) {

                DrawTexturePro(
                    assetManager.textures,
                    getTextureAtlas(b.type, 0, 32, 32),                                                            // source
                    {static_cast<float>(x), static_cast<float>(y), 1, 1},   // destination
                    {0, 0},                                                       // origin (top-left corner)
                    0.0f,                                                                 // rotation
                    WHITE                                                                 // tint
                );
            }
        }
    }

    EndMode2D();

    return true;
}

void CloseGame() {
    std::ofstream f(RESOURCES_PATH "log.txt");
    f << "Game Closed";
    f.close();
}
