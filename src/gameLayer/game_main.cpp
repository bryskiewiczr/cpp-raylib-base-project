#include <cmath>
#include <fstream>
#include <imgui.h>
#include <raylib.h>

#include "asset_manager.h"
#include "drawing.h"
#include "game_data.h"
#include "game_main.h"
#include "game_map.h"
#include "helpers.h"
#include "world_generator.h"

#define WORLD_WIDTH 2000
#define WORLD_HEIGHT 500

static AssetManager asset_manager{};
static GameData game_data;
static GameMap game_map;

static float normalize_delta_time(float delta_time) {
    if (delta_time > 1.0f / 5.0f)
        return delta_time = 1.0f / 5.0f;
    return delta_time;
}

bool game_start() {
    asset_manager.load_all(); // load all assets
    generate_world(game_map.block_map, game_map.wall_map, WORLD_WIDTH, WORLD_HEIGHT, 997);

    // set up camera
    game_data.camera.target = {0, 0};
    game_data.camera.rotation = 0.0f;
    game_data.camera.zoom = 100.0f;

    return true;
}

bool game_update() {
    const float delta_time = GetFrameTime();
    normalize_delta_time(delta_time);

    ClearBackground({75, 75, 150, 255});

    game_data.camera.offset = {static_cast<float>(GetScreenWidth()) / 2.0f, static_cast<float>(GetScreenHeight()) / 2.0f};
    BeginMode2D(game_data.camera);

    draw_map(game_map, game_data, asset_manager);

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
    Block* block = game_map.block_map.get_block_ptr(block_x, block_y);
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
        {0, 0, static_cast<float>(asset_manager.frame.width), static_cast<float>(asset_manager.frame.height)},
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
