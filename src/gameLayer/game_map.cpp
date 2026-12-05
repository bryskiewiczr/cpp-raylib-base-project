#include <cassert>
#include "game_map.h"

void BlockMap::create(int w, int h) {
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

Block &BlockMap::get_block_ref(int x, int y) {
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

Block *BlockMap::get_block_ptr(int x, int y) {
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


    
void WallMap::create(int w, int h) {
    /*
    * initialize an empty map,
    * resize using width and height
    * and finally clear all blocks
    */
    *this = {};
    wall_data.resize(w * h);
    this->width = w;
    this->height = h;
    for (auto &e: wall_data) {
        e = {};  // clear all blocks
    }
}

Wall &WallMap::get_wall_ref(int x, int y) {
    /*
   * returns a reference to a wall
   * therefore can not return null
   */
    assert(wall_data.size() == width * height);
    assert(
           x >= 0
        && y >= 0
        && x <= width
        && y <= height
    );
    return wall_data[x + y * width];
}

Wall *WallMap::get_wall_ptr(int x, int y) {
    /*
     * returns a pointer to a wall
     * returning a nullptr is safe
     */
    assert(wall_data.size() == width * height);
    if (
           x <= 0
        || y <= 0
        || x >= width
        || y >= height
    )
        return nullptr;
    return &wall_data[x + y * width];  // returns a memory address
}
