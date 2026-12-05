#include <math.h>

#include "world_generator.h"
#include "random_generator.h"

void generate_world(BlockMap &game_map, WallMap &wall_map, const int width, const int height, int seed = 1) {

    game_map.create(width, height);
    wall_map.create(width, height);
    const int third = std::floor(height / 3);
    std::ranlux24_base rng(seed);

    // the simplest flat world map generator
    for (int x = 0; x < width; x++) {
        for (int y = 0; y < height; y++) {

            Block block;

            // random materials
            const bool gold = get_random_chance(rng, .02f);     // 2% chance for gold
            const bool copper = get_random_chance(rng, .05f);   // 5% chance for copper
            const bool grass = get_random_chance(rng, .25f);    // 25% chance for grass block to grow grass

            // building the world from the ground up
            // a layer of stone
            if (y < height && y > third * 2) {
                if (gold)
                    block.type = Block::gold;
                else if (copper)
                    block.type = Block::copper;
                else
                    block.type = Block::stone;
            }

            // then a layer of dirt
            if (y <= third * 2 && y > third) {
                block.type = Block::dirt;
            }

            // grass on top of dirt
            if (y == third) {
                block.type = Block::grass_block;
            }

            if (y == third - 1) {
                if (grass) block.type = Block::grass;
            }

            // then air
            if (y < third - 1) {
                block.type = Block::air;
            }
            game_map.get_block_ref(x, y) = block;
        }
    }
}
