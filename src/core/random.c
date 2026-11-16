#include "random.h"
#include <stddef.h>

void randomSeed(RandomGenerator* _rng, uint64_t _seed)
{    
    if(_rng == NULL)
        return;

    if(_seed == 0)
        _seed = 0x9E3779B97F4A7C15ULL;

    _rng->state = _seed;
}

uint64_t randomU64(RandomGenerator* _rng)
{
    if(_rng == NULL)
        return 0;
    
    uint64_t x = _rng->state;

    x ^= x >> 12;
    x ^= x << 25;
    x ^= x >> 27;

    _rng->state = x;

    return x * 2685821657736338717ULL;
}

float randomFloat(RandomGenerator* _rng)
{
    uint32_t value = (uint32_t)(randomU64(_rng) >> 40);

    return (float)value / 16777216.0f;
}

float randomRange(RandomGenerator* _rng, float _min, float _max)
{
    return _min + randomFloat(_rng) * (_max - _min);
}