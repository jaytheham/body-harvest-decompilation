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

typedef struct TerrainVisibilityGrid {
	s16 eyeX, eyeZ, yaw;
	u16 cone;
	s16 scrollX, scrollZ, mapX, mapZ;
	/* Each patch has one parent and at most sixteen single-tile tests. */
	u8 patches[25][17];
} TerrainVisibilityGrid;

extern TerrainVisibilityGrid terrainVisibilityGrid;

#endif
