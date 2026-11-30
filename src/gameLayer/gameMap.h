#pragma once
#include <blocks.h>
#include <vector>

struct GameMap {
    int width{0};
    int height{0};
    std::vector<Block> mapData;

    void create(int width, int height);

    Block &getBlockUnsafe(int x, int y);

    Block *getBlockSafe(int x, int y);
};
