#pragma once

#include <helpers.h>

Rectangle get_texture_atlas(int x, int y, int cell_size_x_px, int cell_size_y_px) {
    return Rectangle{
        static_cast<float>(x * cell_size_x_px),
        static_cast<float>(y * cell_size_y_px),
        static_cast<float>(cell_size_x_px),
        static_cast<float>(cell_size_y_px),
    };
}
