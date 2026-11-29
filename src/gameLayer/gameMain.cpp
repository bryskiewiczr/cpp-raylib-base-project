#include <fstream>
#include <raylib.h>
#include <gameMain.h>
#include <assetManager.h>
#include <gameMap.h>

static struct GameData {
    GameMap gameMap;
} gameData;

AssetManager assetManager;

bool GameStart() {
    assetManager.LoadAll();

    gameData.gameMap.create(30, 10);
    gameData.gameMap.getBlockUnsafe(0, 0).type = Block::dirt;
    gameData.gameMap.getBlockUnsafe(1, 1).type = Block::dirt;
    gameData.gameMap.getBlockUnsafe(2, 2).type = Block::dirt;
    gameData.gameMap.getBlockUnsafe(3, 3).type = Block::dirt;

    return true;
}

bool GameUpdate() {
    float deltaTime = GetFrameTime();
    if (deltaTime > 1.0f / 5) { deltaTime = 1 / 5.0f; }

    for (int y = 0; y < gameData.gameMap.height; y++) {
        for (int x = 0; x < gameData.gameMap.width; x++) {
            auto &b = gameData.gameMap.getBlockUnsafe(x, y);
            if (b.type != Block::air) {
                float size = 32;
                float posX = x * size;
                float posY = y * size;
                DrawTexturePro(
                    assetManager.dirt,
                    Rectangle{0, 0, (float)assetManager.dirt.width, (float)assetManager.dirt.height},
                    {posX, posY, size, size},   // destination
                    {0, 0}, // origin (top-left corner)
                    0,            //rotation
                    WHITE               // tint
                );
            }
        }
    }
    return true;
}

void CloseGame() {
    std::ofstream f(RESOURCES_PATH "log.txt");
    f << "Game Closed";
    f.close();
}
