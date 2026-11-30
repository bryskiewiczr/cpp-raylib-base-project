#include "gameMap.h"
#include <cassert>

void GameMap::create(int width, int height) {
    *this = {};
    mapData.resize(width * height);

    this->width = width;
    this->height = height;

    for (auto &e: mapData) {
        e = {}; // clear all blocks
    }
}

Block &GameMap::getBlockUnsafe(int x, int y) {
    assert(mapData.size() == width * height);
    assert(x >= 0 && y >= 0 && x < width && y < height);
    return mapData[x + y * width];
}

Block *GameMap::getBlockSafe(int x, int y) {
    assert(mapData.size() == width * height);
    if (x < 0 || y < 0 || x >= width || y >= height)
        return nullptr;
    return &mapData[x + y * width];
}
