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

Block &GameMap::getBlockRef(int x, int y) {  // declares a reference // unsafe
    assert(mapData.size() == width * height);
    assert(x >= 0 && y >= 0 && x < width && y < height);
    return mapData[x + y * width];  // returns a reference to a block
}

Block *GameMap::getBlockPtr(int x, int y) {  // declares a pointer // safe
    assert(mapData.size() == width * height);
    if (x < 0 || y < 0 || x >= width || y >= height)
        return nullptr;
    return &mapData[x + y * width];  // returns a memory address
}
