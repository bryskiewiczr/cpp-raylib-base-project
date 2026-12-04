#include <cmath>
#include <fstream>
#include <imgui.h>
#include <raylib.h>
#include <raymath.h>

#include "asset_manager.h"
#include "game_main.h"
#include "game_map.h"
#include "helpers.h"
#include "world_generator.h"


#define WORLD_WIDTH 200
#define WORLD_HEIGHT 50


namespace {
    struct GameData {
        GameMap game_map{};
        WallMap wall_map{};
        Camera2D camera{};
        Block selected_block{};
    };
}

static AssetManager asset_manager;
static GameData game_data;

bool game_start() {
    asset_manager.load_all();

    generate_world(game_data.game_map, game_data.wall_map, WORLD_WIDTH, WORLD_HEIGHT, 1);

    game_data.wall_map.create(WORLD_WIDTH, WORLD_HEIGHT);
    game_data.wall_map.get_wall_ref(5, 5).type = Wall::dirt_wall;

    game_data.camera.target = {0, 0};
    game_data.camera.rotation = 0.0f;
    game_data.camera.zoom = 100.0f;

    game_data.selected_block.type = Block::dirt;

    return true;
}

bool game_update() {
    float delta_time = GetFrameTime();
    if (delta_time > 1.0f / 5)
        delta_time = 1 / 5.0f;

    ClearBackground({75, 75, 150, 255});

    game_data.camera.offset = {static_cast<float>(GetScreenWidth()) / 2.0f, static_cast<float>(GetScreenHeight()) / 2.0f};
    BeginMode2D(game_data.camera);

    // draw only blocks that are within the viewport
    Vector2 top_left_of_viewport = GetScreenToWorld2D({0, 0}, game_data.camera);
    Vector2 bottom_right_of_viewport = GetScreenToWorld2D({static_cast<float>(GetScreenWidth()), static_cast<float>(GetScreenHeight())}, game_data.camera);

    int viewport_min_x = static_cast<int>(floorf(top_left_of_viewport.x - 1));
    int viewport_max_x = static_cast<int>(floorf(bottom_right_of_viewport.x + 1));
    int viewport_min_y = static_cast<int>(floorf(top_left_of_viewport.y - 1));
    int viewport_max_y = static_cast<int>(floorf(bottom_right_of_viewport.y + 1));

    viewport_min_x = Clamp(viewport_min_x, 0, game_data.game_map.width - 1);
    viewport_max_x = Clamp(viewport_max_x, 0, game_data.game_map.width - 1);
    viewport_min_y = Clamp(viewport_min_y, 0, game_data.game_map.height - 1);
    viewport_max_y = Clamp(viewport_max_y, 0, game_data.game_map.height - 1);

    // rendering the blocks within the viewport
    for (int y = viewport_min_y; y <= viewport_max_y; y++) {
        for (int x = viewport_min_x; x <= viewport_max_x; x++) {
            auto &b = game_data.game_map.get_block_ref(x, y);
            auto &w = game_data.wall_map.get_wall_ref(x, y);

            if (w.type != Block::air) {
                DrawTexturePro(
                    asset_manager.wall_textures,
                    get_texture_atlas(w.type, 0, 32, 32),
                    {static_cast<float>(x), static_cast<float>(y), 1, 1},
                    {0, 0},
                    0.0f,
                    WHITE
                );
            }

            if (b.type != Block::air && b.type != Block::wooden_log) {
                DrawTexturePro(
                    asset_manager.textures,
                    get_texture_atlas(b.type, b.variant, 32, 32), // source
                    {static_cast<float>(x), static_cast<float>(y), 1, 1}, // destination
                    {0, 0}, // origin (top-left corner)
                    0.0f, // rotation
                    WHITE // tint
                );
            } else if (b.type == Block::wooden_log || b.type == Block::leaves) {
                /*
                 * if block is wooden log or leaves, we're drawing a tree
                 * we need to check if any adjacent blocks are logs or trees
                 * to select a correct texture from the atlas
                 */
                auto* left_block = game_data.game_map.get_block_ptr(x -1, y);
                auto* right_block = game_data.game_map.get_block_ptr(x + 1, y);
                auto* upper_block = game_data.game_map.get_block_ptr(x, y - 1);
                auto* lower_block = game_data.game_map.get_block_ptr(x, y + 1);

                int block_to_draw{};
                if (b.type == Block::wooden_log) {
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
                    get_texture_atlas(block_to_draw, b.variant, 32, 32),
            {static_cast<float>(x), static_cast<float>(y), 1, 1},
                    {0, 0},
                    0.0f,
                    WHITE
                );
            }
        }
    }

#pragma region camera movement
    static float CAMERA_SPEED = 10.0f;
    if (IsKeyDown(KEY_A)) game_data.camera.target.x -= CAMERA_SPEED * delta_time;
    if (IsKeyDown(KEY_D)) game_data.camera.target.x += CAMERA_SPEED * delta_time;
    if (IsKeyDown(KEY_W)) game_data.camera.target.y -= CAMERA_SPEED * delta_time;
    if (IsKeyDown(KEY_S)) game_data.camera.target.y += CAMERA_SPEED * delta_time;
#pragma endregion

    Vector2 cursor_pos_in_world = GetScreenToWorld2D(GetMousePosition(), game_data.camera);
    int block_x = static_cast<int>(std::floor(cursor_pos_in_world.x));
    int block_y = static_cast<int>(std::floor(cursor_pos_in_world.y));

    if (IsKeyDown(KEY_ONE))
        game_data.selected_block.type = Block::dirt;
    if (IsKeyDown(KEY_TWO))
        game_data.selected_block.type = Block::grass;
    if (IsKeyDown(KEY_THREE))
        game_data.selected_block.type = Block::stone;
    if (IsKeyDown(KEY_FOUR))
        game_data.selected_block.type = Block::wooden_log;
    if (IsKeyDown(KEY_FIVE))
        game_data.selected_block.type = Block::leaves;

    // block placing and destruction
    Block* block = game_data.game_map.get_block_ptr(block_x, block_y);
    if (block) {
        if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
            if (block) { *block = {}; }
        }
        else if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT)) {
            if (block) {
                block->type = game_data.selected_block.type;
                block->variant = GetRandomValue(0, 3);
            }
        }
    }

    // draw block hover overlay
    DrawTexturePro(
        asset_manager.frame,
        {0, 0, (float)asset_manager.frame.width, (float)asset_manager.frame.height},
        {static_cast<float>(block_x), static_cast<float>(block_y), 1, 1},
        {0, 0},
        0.0f,
        WHITE
    );

    EndMode2D();

    ImGui::Begin("Game Controls");
    ImGui::SliderFloat("Camera zoom: ", &game_data.camera.zoom, 10, 150);
    ImGui::SliderFloat("Camera speed: ", &CAMERA_SPEED, 5, 30);
    ImGui::End();

    // selected block overlay
    DrawTexturePro(
        asset_manager.textures,
        get_texture_atlas(game_data.selected_block.type, 0, 32, 32),
        {20.0f, 20.0f, 64, 64},
        {0, 0},
        0.0f,
        WHITE
    );

    DrawFPS(50, 500);

    return true;
}

void close_game() {
    std::ofstream f(RESOURCES_PATH "log.txt");
    f << "Game Closed";
    f.close();
}
