#include <assetManager.h>
#include <fstream>
#include <gameMain.h>

#include <cmath>
#include <gameMap.h>
#include <raylib.h>

#include "helpers.h"
#include "raymath.h"

static struct GameData {
    GameMap gameMap;
    Camera2D camera;
    Block selectedBlock;
} gameData;

AssetManager assetManager;

bool GameStart() {
    assetManager.LoadAll();

    gameData.gameMap.create(30, 10);
    gameData.gameMap.getBlockRef(0, 0).type = Block::dirt;
    gameData.gameMap.getBlockRef(1, 1).type = Block::grass;
    gameData.gameMap.getBlockRef(2, 2).type = Block::woodLog;
    gameData.gameMap.getBlockRef(3, 3).type = Block::leaves;
    gameData.gameMap.getBlockRef(4, 4).type = Block::glass;

    gameData.camera.target = {0, 0};
    gameData.camera.rotation = 0.0f;
    gameData.camera.zoom = 100.0f;

    gameData.selectedBlock.type = Block::dirt;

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

    Vector2 topLeftOfViewport = GetScreenToWorld2D({0, 0}, gameData.camera);
    Vector2 bottomRightOfViewport = GetScreenToWorld2D({(float)GetScreenWidth(), (float)GetScreenHeight()}, gameData.camera);

    int xViewportMin = (int)floorf(topLeftOfViewport.x - 1);
    int xViewportMax = (int)floorf(bottomRightOfViewport.x + 1);
    int yViewportMin = (int)floorf(topLeftOfViewport.y - 1);
    int yViewportMax = (int)floorf(bottomRightOfViewport.y + 1);

    xViewportMin = Clamp(xViewportMin, 0, gameData.gameMap.width - 1);
    xViewportMax = Clamp(xViewportMax, 0, gameData.gameMap.width - 1);
    yViewportMin = Clamp(yViewportMin, 0, gameData.gameMap.height - 1);
    yViewportMax = Clamp(yViewportMax, 0, gameData.gameMap.height - 1);

    for (int y = yViewportMin; y <= yViewportMax; y++) {
        for (int x = xViewportMin; x <= xViewportMax; x++) {
            auto &b = gameData.gameMap.getBlockRef(x, y);
            if (b.type != Block::air) {
                DrawTexturePro(
                    assetManager.textures,
                    getTextureAtlas(b.type, 0, 32, 32), // source
                    {static_cast<float>(x), static_cast<float>(y), 1, 1}, // destination
                    {0, 0}, // origin (top-left corner)
                    0.0f, // rotation
                    WHITE // tint
                );
            }
        }
    }

#pragma region camera movement
    if (IsKeyDown(KEY_LEFT)) gameData.camera.target.x -= 7.0f * deltaTime;
    if (IsKeyDown(KEY_RIGHT)) gameData.camera.target.x += 7.0f * deltaTime;
    if (IsKeyDown(KEY_UP)) gameData.camera.target.y -= 7.0f * deltaTime;
    if (IsKeyDown(KEY_DOWN)) gameData.camera.target.y += 7.0f * deltaTime;
#pragma endregion

    Vector2 cursorPosInWorld = GetScreenToWorld2D(GetMousePosition(), gameData.camera);
    int block_x = static_cast<int>(std::floor(cursorPosInWorld.x));
    int block_y = static_cast<int>(std::floor(cursorPosInWorld.y));

    if (IsKeyDown(KEY_ONE))
        gameData.selectedBlock.type = Block::dirt;
    if (IsKeyDown(KEY_TWO))
        gameData.selectedBlock.type = Block::grass;
    if (IsKeyDown(KEY_THREE))
        gameData.selectedBlock.type = Block::stone;
    if (IsKeyDown(KEY_FOUR))
        gameData.selectedBlock.type = Block::woodLog;
    if (IsKeyDown(KEY_FIVE))
        gameData.selectedBlock.type = Block::leaves;


    Block* block = gameData.gameMap.getBlockPtr(block_x, block_y);
    if (block) {
        if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
            if (block) { *block = {}; }
        }
        else if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT)) {
            if (block) { block->type = gameData.selectedBlock.type; }
        }
    }

    // draw block hover overlay
    DrawTexturePro(
        assetManager.frame,
        {0, 0, (float)assetManager.frame.width, (float)assetManager.frame.height},
        {static_cast<float>(block_x), static_cast<float>(block_y), 1, 1},
        {0, 0},
        0.0f,
        WHITE
    );

    EndMode2D();

    // selected block overlay
    DrawTexturePro(
        assetManager.textures,
        getTextureAtlas(gameData.selectedBlock.type, 0, 32, 32),
        {20.0f, 20.0f, 64, 64},
        {0, 0},
        0.0f,
        WHITE
    );

    DrawFPS(50, 500);

    return true;
}

void CloseGame() {
    std::ofstream f(RESOURCES_PATH "log.txt");
    f << "Game Closed";
    f.close();
}
