#ifndef OUTSIDE_TERRAIN_CACHE_H
#define OUTSIDE_TERRAIN_CACHE_H

#include <ultra64.h>
#include "common.h"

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
	u16 cardinalCutoff;
	/* Each patch has one parent and at most sixteen single-tile tests. */
	u8 patches[25][17];
} TerrainVisibilityGrid;

extern TerrainVisibilityGrid terrainVisibilityGrid;

typedef struct TerrainBaseColors {
	u8 valid;
	u8 x, z;
	u8 indices[11][11];
	TerrainPaletteColor palette[256];
	u8 rgb[19][19][3];
} TerrainBaseColors;

extern TerrainBaseColors terrainBaseColors;

typedef struct WaterVisibilityGrid {
	s16 originX, originZ, eyeX, eyeZ, yaw;
	u16 cone;
	u8 points[9][9];
} WaterVisibilityGrid;

extern WaterVisibilityGrid waterVisibilityGrid;

typedef struct GroundCommands {
	Gfx triangles[5][16];
	Gfx tiles[8];
	u8 ready;
} GroundCommands;

extern GroundCommands groundCommands;

typedef struct TerrainConePlanes {
	s16 yaw;
	u16 cone;
	s16 leftX, leftZ, rightX, rightZ;
} TerrainConePlanes;

extern TerrainConePlanes terrainConePlanes;

/* The two pools have the same ownership as the alternating graphics arenas. */
typedef struct GroundPatchKey {
	u32 tiles[4];
	u8 shape, palette, valid;
} GroundPatchKey;

extern GroundPatchKey groundPatchKeys[2][25];
extern Gfx groundPatchLists0[25][32];
extern Gfx groundPatchLists1[25][32];

#endif
