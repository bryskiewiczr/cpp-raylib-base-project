#pragma once

#include <raylib.h>

#include "blocks.h"
#include "game_map.h"

struct GameData {
    Camera2D camera{};
    Block selected_block{Block::air};
};

struct GameMap {
    BlockMap block_map{};
    WallMap wall_map{};
};
