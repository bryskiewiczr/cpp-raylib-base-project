#pragma once
#include <cstdint>

struct Wall {
    enum {
        dirt_wall =         54,
        stone_wall =        55,
        wooden_wall =       56,
        sandstone_wall =    57,
        brick_wall =        58,
        wall_count =        5,
    };
    std::uint16_t type = 0;
};
