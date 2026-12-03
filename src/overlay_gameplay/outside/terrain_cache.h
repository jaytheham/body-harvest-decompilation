#ifndef OUTSIDE_TERRAIN_CACHE_H
#define OUTSIDE_TERRAIN_CACHE_H

#include <ultra64.h>

typedef struct TerrainPointTest {
    s32 dx;
    s32 dz;
    s16 yaw;
    u16 cone;
    u8 resultPlusOne;
} TerrainPointTest;

extern TerrainPointTest terrainPointTests[512];

#endif
