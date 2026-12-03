#include "asset_manager.h"

void AssetManager::load_all() {
    dirt = LoadTexture(RESOURCES_PATH "dirt.png");
    textures = LoadTexture(RESOURCES_PATH "textures.png");
    tree_textures = LoadTexture(RESOURCES_PATH "treetextures.png");
    wall_textures = LoadTexture(RESOURCES_PATH "texturesWithBackgroundVersion.png");
    frame = LoadTexture(RESOURCES_PATH "frame.png");
}
