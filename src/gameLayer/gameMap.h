#pragma once
#include <blocks.h>
#include <vector>

struct GameMap {
    int width{0};
    int height{0};
    std::vector<Block> mapData;

    void create(int width, int height);

    Block &getBlockRef(int x, int y);

    Block *getBlockPtr(int x, int y);
};
