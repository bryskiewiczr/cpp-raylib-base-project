#include "random_generator.h"

float get_random_float(std::ranlux24_base &rng, float min, float max) {
    std::uniform_real_distribution<float> distribution(min, max);
    return distribution(rng);
}

float get_random_int(std::ranlux24_base &rng, int min, int max) {
    std::uniform_int_distribution<int> distribution(min, max);
    return distribution(rng);
}

bool get_random_chance(std::ranlux24_base &rng, float chance) {
    const float dice = get_random_float(rng, 0.0f, 1.0f);
    return dice <= chance;
}
