#include <fstream>
#include <iostream>
#include <raylib.h>
#include <gameMain.h>


static struct GameData {
    float PositionX{100.0f};
    float PositionY{100.0f};
} gameData;


bool GameStart() {
    return true;
}

bool GameUpdate() {
    constexpr Color magenta{255, 0, 255, 255};

    float deltaTime = GetFrameTime();
    if (IsKeyDown(KEY_A)) gameData.PositionX -= 200.0f * deltaTime;
    if (IsKeyDown(KEY_D)) gameData.PositionX += 200.0f * deltaTime;
    if (IsKeyDown(KEY_W)) gameData.PositionY -= 200.0f * deltaTime;
    if (IsKeyDown(KEY_S)) gameData.PositionY += 200.0f * deltaTime;

    DrawRectangle(static_cast<int>(gameData.PositionX), static_cast<int>(gameData.PositionY), 50, 50, magenta);
    return true;
}

void CloseGame() {
    std::ofstream f(RESOURCES_PATH "log.txt");
    f << "CLOSED\n";
    f.close();
    std::cout << "\n\nCLOSED!!!!!!!!!\n\n";
}
