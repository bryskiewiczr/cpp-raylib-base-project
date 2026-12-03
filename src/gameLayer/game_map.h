#pragma once

#include <vector>

#include "blocks.h"
#include "walls.h"

struct GameMap {
    int width{0};
    int height{0};

    std::vector<Block> map_data{};

    void create(int w, int h);

    Block &get_block_ref(int x, int y);

    Block *get_block_ptr(int x, int y);

};

struct WallMap {
    int width{0};
    int height{0};

    std::vector<Wall> wall_data{};

    void create(int w, int h);

    Wall &get_wall_ref(int x, int y);

    Wall *get_wall_ptr(int x, int y);
};
