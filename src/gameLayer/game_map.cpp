#include <cassert>
#include "game_map.h"

void GameMap::create(int w, int h) {
    /*
     * initialize an empty map,
     * resize using width and height
     * and finally clear all blocks
     */
    *this = {};
    map_data.resize(w * h);
    this->width = w;
    this->height = h;
    for (auto &e: map_data) {
        e = {};  // clear all blocks
    }
}

Block &GameMap::get_block_ref(int x, int y) {
    /*
     * returns a reference to a block
     * therefore can not return null
     */
    assert(map_data.size() == width * height);
    assert(
           x >= 0
        && y >= 0
        && x < width
        && y < height
    );
    return map_data[x + y * width];
}

Block *GameMap::get_block_ptr(int x, int y) {
    /*
     * returns a pointer to a block
     * returning a nullptr is safe
     */
    assert(map_data.size() == width * height);
    if (
           x < 0
        || y < 0
        || x >= width
        || y >= height
    )
        return nullptr;
    return &map_data[x + y * width];  // returns a memory address
}
