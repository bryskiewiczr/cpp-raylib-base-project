#pragma once

#include <raylib.h>

struct AssetManager {
    Texture2D dirt{};
    Texture2D textures{};
    Texture2D tree_textures{};
    Texture2D wall_textures{};
    Texture2D frame{};

    void load_all();
};
