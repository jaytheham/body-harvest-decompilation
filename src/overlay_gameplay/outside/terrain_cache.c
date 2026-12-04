#include "overlay_gameplay/outside/terrain_cache.h"

/* Loaded as zeros in the fixed-address overlay image. */
TerrainPointTest terrainPointTests[512];
TerrainVisibilityGrid terrainVisibilityGrid;
TerrainBaseColors terrainBaseColors;
WaterVisibilityGrid waterVisibilityGrid;
GroundCommands groundCommands;
TerrainConePlanes terrainConePlanes;
GroundPatchKey groundPatchKeys[2][25];
