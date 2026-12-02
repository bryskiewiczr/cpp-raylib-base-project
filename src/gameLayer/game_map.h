#pragma once
#include <blocks.h>
#include <vector>

struct GameMap {
    int width{0};
    int height{0};

    std::vector<Block> map_data{};

    void create(int w, int h);

    Block &get_block_ref(int x, int y);

    Block *get_block_ptr(int x, int y);
};
