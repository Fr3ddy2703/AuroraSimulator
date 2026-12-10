#ifndef RANDOM_H
#define RANDOM_H

#include <stdint.h>
 /* Not in use atp */
typedef struct
{
    uint64_t state;
} RandomGenerator;

void randomSeed(RandomGenerator* _rng, uint64_t _seed);

uint64_t randomU64(RandomGenerator* _rng);

float randomFloat(RandomGenerator* _rng);

float randomRange(RandomGenerator* _rng, float _min, float _max);

#endif