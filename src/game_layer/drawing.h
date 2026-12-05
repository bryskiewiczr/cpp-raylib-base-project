#pragma once

#include "asset_manager.h"
#include "raylib.h"
#include "game_data.h"

struct Viewport {
    Vector2 viewport_start{};   // (0 x, 0 y)
    Vector2 viewport_end{};     // (max x, max y)

    int viewport_min_x{};
    int viewport_min_y{};
    int viewport_max_x{};
    int viewport_max_y{};
};

void draw_map(GameMap &game_map, const GameData &game_data, AssetManager &asset_manager);
