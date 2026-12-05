
#include <cmath>

#include "drawing.h"
#include "helpers.h"
#include "raymath.h"

static Viewport viewport{};

void draw_map(GameMap &game_map, const GameData &game_data, AssetManager &asset_manager) {
    viewport.viewport_start = GetScreenToWorld2D({0, 0,}, game_data.camera);
    viewport.viewport_end = GetScreenToWorld2D({
        static_cast<float>(GetScreenWidth()),
        static_cast<float>(GetScreenHeight())
    }, game_data.camera);

    viewport.viewport_min_x = static_cast<int>(std::floorf(viewport.viewport_start.x - 1));
    viewport.viewport_min_y = static_cast<int>(std::floorf(viewport.viewport_start.y - 1));
    viewport.viewport_max_x = static_cast<int>(std::floorf(viewport.viewport_end.x + 1));
    viewport.viewport_max_y = static_cast<int>(std::floorf(viewport.viewport_end.y + 1));

    viewport.viewport_min_x = Clamp(viewport.viewport_min_x, 0, game_map.block_map.width - 1);
    viewport.viewport_min_y = Clamp(viewport.viewport_min_y, 0, game_map.block_map.height - 1);
    viewport.viewport_max_x = Clamp(viewport.viewport_max_x, 0, game_map.block_map.width - 1);
    viewport.viewport_max_y = Clamp(viewport.viewport_max_y, 0, game_map.block_map.height - 1);

    for (int y = viewport.viewport_min_y; y <= viewport.viewport_max_y; y++) {
        for (int x = viewport.viewport_min_x; x <= viewport.viewport_max_x; x++) {
            auto &block = game_map.block_map.get_block_ref(x, y);
            auto &wall = game_map.wall_map.get_wall_ref(x, y);

            if (wall.type != Block::air) {
                DrawTexturePro(
                    asset_manager.wall_textures,
                    get_texture_atlas(wall.type, 0, 32, 32),
                    {static_cast<float>(x), static_cast<float>(y), 1, 1},
                    {0, 0},
                    0.0f,
                    WHITE
                );
            }

            if (block.type != Block::air && block.type != Block::wooden_log) {
                DrawTexturePro(
                    asset_manager.textures,
                    get_texture_atlas(block.type, block.variant, 32, 32), // source
                    {static_cast<float>(x), static_cast<float>(y), 1, 1}, // destination
                    {0, 0}, // origin (top-left corner)
                    0.0f, // rotation
                    WHITE // tint
                );
            } else if (block.type == Block::wooden_log || block.type == Block::leaves) {
                /*
                 * if block is wooden log or leaves, we're drawing a tree
                 * we need to check if any adjacent blocks are logs or trees
                 * to select a correct texture from the atlas
                 */
                auto* left_block = game_map.block_map.get_block_ptr(x -1, y);
                auto* right_block = game_map.block_map.get_block_ptr(x + 1, y);
                auto* upper_block = game_map.block_map.get_block_ptr(x, y - 1);
                auto* lower_block = game_map.block_map.get_block_ptr(x, y + 1);

                int block_to_draw{};
                if (block.type == Block::wooden_log) {
                    if (upper_block->type == Block::air)
                        block_to_draw = 6;
                    else if (
                           (upper_block->type == Block::leaves && lower_block->type == Block::wooden_log)
                        || (upper_block->type == Block::leaves && (left_block->type == Block::leaves || right_block->type == Block::leaves))
                        || (upper_block->type == Block::air && (left_block->type != Block::air || right_block->type != Block::air))
                    )
                        block_to_draw = 5;
                    else if (left_block->type == Block::leaves && right_block->type != Block::leaves)
                        block_to_draw = 3;
                    else if (right_block->type == Block::leaves && left_block->type != Block::leaves)
                        block_to_draw = 2;
                    else if (right_block->type == Block::leaves && left_block->type == Block::leaves)
                        block_to_draw = 1;
                    else if (right_block->type != Block::leaves && left_block->type != Block::leaves)
                        block_to_draw = 0;
                }

                DrawTexturePro(
                    asset_manager.tree_textures,
                    get_texture_atlas(block_to_draw, block.variant, 32, 32),
            {static_cast<float>(x), static_cast<float>(y), 1, 1},
                    {0, 0},
                    0.0f,
                    WHITE
                );
            }
        }
    }
}
