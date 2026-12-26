#include <ultra64.h>
#include "common.h"
#include "core/linker_symbols.h"
#include "core/terrain_lookup.h"
#include "core/surface_properties.h"
#include "core/world_tables.h"
#include "linker/segmented_assets.h"
#include "overlay_gameplay/outside/linker_symbols.h"
#include "core/17EE0.h"
#include "overlay_gameplay/outside/108BF0.h"
#include "overlay_gameplay/outside/1312D0.h"
#include "overlay_gameplay/outside/857E0.h"
#include "overlay_gameplay/outside/884C0.h"
#include "overlay_gameplay/outside/BF9C0.h"
#include "overlay_gameplay/outside/buildings.h"
#include "overlay_gameplay/outside/CFE30.h"
#include "overlay_gameplay/outside/missions.h"
#include "overlay_gameplay/outside/145D70.h"
#include "core/53F0.h"
#include "core/12C80.h"
#include "core/1050.h"
#include "core/FD80.h"
#include "constData.h"

// US func_800B345C_C240C_S16
#pragma weak UpdateTerrainRingColors_S16 = UpdateTerrainRingColors

#define RETAIL_TERRAIN_WIDTH 17
#define TERRAIN_MAX_RING (TERRAIN_MAX_PATCH + 1)
#define TERRAIN_TILE_TOP_LEFT_FIRST 0x8000
#define TERRAIN_TILE_STATE_MASK 0x6040
#define TERRAIN_TILE_COARSE 0x0004

/* Each tile needs at most two vertex loads, two tile setup commands and a triangle pair. */
typedef struct {
	Gfx list[TERRAIN_MAX_BLOCKS * TERRAIN_MAX_BLOCKS * 128 + 256];
	Vtx vertices[TERRAIN_MAX_PATCH * TERRAIN_MAX_PATCH];
} TerrainFrame;

typedef struct {
	TerrainFrame frames[2];
	RingEntry ring[TERRAIN_MAX_RING][TERRAIN_MAX_RING];
	EffectRgb light[TERRAIN_MAX_RING][TERRAIN_MAX_RING];
	TerrainDrawTile drawTiles[TERRAIN_MAX_WIDTH * TERRAIN_MAX_WIDTH + 1];
	/* Map index and slope key behind each ring color that UpdateTerrainRingColors wrote. */
	u32 colorStamps[TERRAIN_MAX_RING][TERRAIN_MAX_RING];
} TerrainExpansion;

typedef char TerrainExpansionFits[(EXPANSION_GFX_END + sizeof(TerrainExpansion) <= EXPANSION_FRAMEBUFFER_C) ? 1 : -1];

#define TERRAIN_EXPANSION ((TerrainExpansion *)EXPANSION_GFX_END)
#define TERRAIN_TILE(z, x) (*(sTerrainRingSize == RETAIL_TERRAIN_RING_SIZE ? \
	&D_80151DD8.tiles[z][x] : &TERRAIN_EXPANSION->ring[z][x]))
#define TERRAIN_LIGHT(z, x) (*(sTerrainRingSize == RETAIL_TERRAIN_RING_SIZE ? \
	&((EffectRgb (*)[RETAIL_TERRAIN_RING_SIZE])D_80152740)[z][x] : &TERRAIN_EXPANSION->light[z][x]))

/* Size of the ring that D_80151DD8's scroll offsets index. Kept in BSS with those offsets and set at
 * level start (func_800B41C8_C3178): .data is reloaded after every building and full-screen
 * menu, which put the size back to retail while the offsets could be past its end.
 * (In F7870_empty.c with terrainLightsClear, so that they move no other data.) */
extern s32 sTerrainRingSize;
extern s32 sTerrainPatchSize;
static TerrainDrawTile retailDrawTiles[RETAIL_TERRAIN_WIDTH * RETAIL_TERRAIN_WIDTH + 1];
/* Track the original window origin so changes in draw distance do not move the camera. */
static u8 sTerrainBaseX;
static u8 sTerrainBaseZ;
static s32 sDrawingExtendedTerrain;
/* Nonzero while every entry of the dynamic terrain light buffer is zero: set when it is cleared,
 * reset by everything that adds light. (In F7870_empty.c, last in the overlay's BSS, so that it
 * moves no other data.) */
extern s32 terrainLightsClear;

/* Water palette color bytes, each stored in an aligned data slot. */
u8 D_8013D940_14C8F0 = 0;
u8 D_8013D944_14C8F4 = 0;
u8 D_8013D948_14C8F8 = 0;
/* RGBA black colors for ground tile blending */
u8 D_8013D94C_14C8FC = 0xFF;
u8 D_8013D950_14C900 = 0xFF;
u8 D_8013D954_14C904 = 0xFF;
/* Ambient and directional light for indoor/no-lighting mode */
Lights1 D_8013D958_14C908 = { { { { 0x20, 0x20, 0x20 }, 0x00, { 0x20, 0x20, 0x20 }, 0x00 } }, { { { { 0xFF, 0xFF, 0xFF }, 0x00, { 0xFF, 0xFF, 0xFF }, 0x00, { 0x32, 0x66, 0xE7 }, 0x00 } } } };
/* Ambient and directional light for outdoor/lighting mode */
Lights1 D_8013D970_14C920 = { { { { 0x20, 0x20, 0x20 }, 0x00, { 0x20, 0x20, 0x20 }, 0x00 } }, { { { { 0x80, 0x80, 0xC0 }, 0x00, { 0x80, 0x80, 0xC0 }, 0x00, { 0x32, 0x66, 0xE7 }, 0x00 } } } };
/* Lookup table for terrain color/tile mapping */
u8 D_8013D988_14C938[0x20] = {
	0x32, 0x64, 0xFF, 0x64, 0xFA, 0xFF, 0x63, 0x48,
	0x2F, 0x78, 0x6F, 0x7A, 0xA5, 0xA5, 0xC0, 0x58,
	0x2E, 0x65, 0x05, 0x50, 0xAC, 0x8E, 0xAD, 0xFC,
	0xAF, 0x4A, 0x76, 0xD8, 0xD3, 0x00, 0x00, 0x00,
};
/* Stage gate transition timer in the high halfword. */
SignedWord D_8013D9A8_14C958 = { 0 };
/* Dynamic lighting shade value */
u8 D_8013D9AC_14C95C = 0;

/* Screen flash timer for transitions */
u8 D_8013D9B0_14C960 = 0;
/* Screen flash brightness */
s32 D_8013D9B4_14C964 = 0;
/* Unused controller pad states */
s32 D_pad14C968 = 0;
s32 D_pad14C96C = 0;
/* Previous frame pad state for detecting button presses */
s16 D_8013D9C0_14C970[2] = { 0, 0 };
s16 D_8013D9C4_14C974[2] = { 0, 0 };
/* Screen flash control flags */
s32 D_8013D9C8_14C978 = 0;
s32 D_8013D9CC_14C97C = 0;
/* Per-level terrain color multipliers (base tints, one per level) */
TerrainLightTint D_8013D9D0_14C980[5] = {
	{ 0.35f, 0.35f, 0.35f },
	{ 0.25f, 0.25f, 0.25f },
	{ 0.35f, 0.35f, 0.35f },
	{ 0.35f, 0.35f, 0.35f },
	{ 0.35f, 0.35f, 0.35f },
};
/* Per-level terrain color multipliers (bright, one per level) */
TerrainLightTint D_8013DA0C_14C9BC[5] = {
	{ 1.0f, 1.0f, 1.0f },
	{ 0.8f, 0.8f, 0.8f },
	{ 1.0f, 1.0f, 1.0f },
	{ 1.0f, 1.0f, 1.0f },
	{ 1.0f, 1.0f, 1.0f },
};
/* Per-level water alpha/min light multipliers (one per level) */
TerrainLightTint D_8013DA48_14C9F8[5] = {
	{ 0.13f, 0.13f, 0.13f },
	{ 0.1f, 0.1f, 0.1f },
	{ 0.13f, 0.13f, 0.13f },
	{ 0.13f, 0.13f, 0.13f },
	{ 0.13f, 0.13f, 0.13f },
};
/* Per-level water alpha/max light multipliers (one per level) */
TerrainLightTint D_8013DA84_14CA34[5] = {
	{ 0.5f, 0.5f, 0.75f },
	{ 0.4f, 0.4f, 0.65f },
	{ 0.5f, 0.5f, 0.75f },
	{ 0.5f, 0.5f, 0.75f },
	{ 0.5f, 0.5f, 0.75f },
};
/* Sunlight direction vector (normalized) */
f32 D_8013DAC0_14CA70[3] = { 0.39f, 0.89f, -0.3f };
/* Vertex color hue offsets per level (near/far, X/Z) */
s16 D_8013DACC_14CA7C[2] = { 248, 0 };
s16 D_8013DAD0_14CA80[2] = { 248, 0 };
s16 D_8013DAD4_14CA84[2] = { 8, 0 };
s16 D_8013DAD8_14CA88[2] = { 8, 0 };
/* Per-level base hue offset */
s16 D_8013DADC_14CA8C[2] = { 2048, 0 };
/* Active particle/effect count */
u8 D_8013DAE0_14CA90 = 0;
/* Particle/effect slot allocator index */
u8 D_8013DAE4_14CA94 = 0;
/* Colors for 5 debug effect display rings */
EffectRgb D_8013DAE8_14CA98 = {0xFF, 0x5A, 0xFF};
EffectRgb D_8013DAEC_14CA9C = {0xFF, 0x5A, 0x50};
EffectRgb D_8013DAF0_14CAA0 = {0x50, 0xFF, 0x50};
EffectRgb D_8013DAF4_14CAA4 = {0xFF, 0x9B, 0xFF};
EffectRgb D_8013DAF8_14CAA8 = {0xFF, 0xE6, 0xC8};
/* Unused sprite/pointer */
s16 D_8013DAFC_14CAAC[2] = { -1, 0 };

// US func_800B0A10_BF9C0
// AI- Linear interpolation helper: ((arg3-arg2)*arg0 + arg1*arg2) / arg3
s32 InterpolateFixedS32(s32 arg0, s32 arg1, s16 arg2, s16 arg3) {
	return (((arg3 - arg2) * arg0) + (arg1 * arg2)) / arg3;
}

// AI - Check if any of the 4 corners of a tile have height difference >= 10
s32 func_800B0A88_BFA38(s32 arg0, s32 arg1)
{
	s32 a0;
	s32 v0;
	v0 = (terrainHeightmap[arg1].col[arg0] & 0x3F) - (terrainHeightmap[arg1].col[arg0 + 1] & 0x3F);
	a0 = (-v0 < v0) ? v0 : -v0;

	if (a0 >= 0xA)
	{
		return 1;
	}

	v0 = (terrainHeightmap[arg1].col[arg0 + 1] & 0x3F) - (terrainHeightmap[arg1].col[arg0 + 0x101] & 0x3F);
	a0 = (-v0 < v0) ? v0 : -v0;

	if (a0 >= 0xA)
	{
		return 1;
	}

	v0 = (terrainHeightmap[arg1].col[arg0 + 0x101] & 0x3F) - (terrainHeightmap[arg1].col[arg0 + 0x100] & 0x3F);
	a0 = (-v0 < v0) ? v0 : -v0;

	if (a0 >= 0xA)
	{
		return 1;
	}
	v0 = (terrainHeightmap[arg1].col[arg0 + 0x100] & 0x3F) - (terrainHeightmap[arg1].col[arg0] & 0x3F);
	a0 = (-v0 < v0) ? v0 : -v0;

	if (a0 >= 0xA)
	{
		return 1;
	}
	return 0;
}

// AI- Build a 256x256 bitmask of tiles that have steep height changes (for wireframe overlay)
void func_800B0B94_BFB44(void) {
	u8 *s2;
	u8 *v0;
	s32 s0;
	s32 s1;
	s32 s3;
	s32 s4;

	s2 = D_8014FDD0;
	s3 = 0x100;
	s4 = 0;
	do {
		s0 = 0;
		v0 = s2;
		do {
			s0++;
			v0++;
			v0[-1] = 0;
		} while (s0 < 0x20);
		s0 = 0;
		s1 = s4 - 0x80;
		do {
			if (func_800B0A88_BFA38(s0 - 0x80, s1) != 0) {
				s2[s0 >> 3] |= 1 << (s0 & 7);
			}
			s0++;
		} while (s0 != s3);
		s4++;
		s2 += 0x20;
	} while (s4 != s3);
}

/* Test if tile (arg0, arg1) is marked as steep (wireframe bitmask lookup) */
s32 func_800B0C4C_BFBFC(s32 arg0, s32 arg1) {
	arg0 += 0x80;
	arg1 += 0x80;
	return D_8014FDD0[(arg1 << 5) + (arg0 >> 3)] & (1 << (arg0 & 7));
}

// US func_800B0C80_BFC30
void SetCurrentShieldWallBounds(void) {
	currentShieldWall = D_80147C30_156BE0[(currentLevel - 1)][currentShieldWallIndex];
}

// Is target position outside the current stage shield wall bounds, or overlapping one of the 2 sub-regions?
// Each stage has 1 main shield wall, and 0-2 overlapping sub-regions
// US func_800B0D10_BFCC0
s32 IsPositionOutsideCurrentStageShieldWall(s32 xPosition, s32 zPosition, s32 bufferRadius)
{
	s32 minX;
	s32 maxX;
	s32 minZ;
	s32 maxZ;
	s32 index;
	if (D_80052ACA == GAME_PHASE_BOSS)
	{
		return 0;
	}
	if (minX = xPosition - bufferRadius, (((minX < currentShieldWall.main.minX) || ((maxX = xPosition + bufferRadius, currentShieldWall.main.maxX < maxX))) || ((minZ = zPosition - bufferRadius, minZ < currentShieldWall.main.minZ))) || ((maxZ = zPosition + bufferRadius, currentShieldWall.main.maxZ < maxZ)))
	{
		return 1;
	}
	for (index = 0; index != 2; index++)
	{
		if (currentShieldWall.sub[index].minX == currentShieldWall.sub[index].maxX)
		{
			break;
		}
		if ((((currentShieldWall.sub[index].minX < maxX) && (minX < currentShieldWall.sub[index].maxX)) && (currentShieldWall.sub[index].minZ < maxZ)) && (minZ < currentShieldWall.sub[index].maxZ))
		{
			return index + 2;
		}
	}

	return 0;
}

// US func_800B0DF4_BFDA4
s16 GetShieldWallPushbackAngle(s32 xPosition, s32 zPosition, s32 bufferRadius, s32 levelBoundsCheckResult) {
	s32 extW, extH;
	s32 dx, dz;
	s32 overlapX;

	if (levelBoundsCheckResult == 1) {
		if (xPosition - bufferRadius < currentShieldWall.main.minX) {
			return 0x4000;
		}
		if (currentShieldWall.main.maxX < xPosition + bufferRadius) {
			return -0x4000;
		}
		if (zPosition - bufferRadius < currentShieldWall.main.minZ) {
			return -0x8000;
		}
		if (currentShieldWall.main.maxZ < zPosition + bufferRadius) {
			return 0;
		}
	}

	{
		s32 subIdx = levelBoundsCheckResult - 2;
		extW = currentShieldWall.sub[subIdx].maxX - currentShieldWall.sub[subIdx].minX;
		extH = currentShieldWall.sub[subIdx].maxZ - currentShieldWall.sub[subIdx].minZ;
		extW >>= 1;
		extH >>= 1;
		extW += bufferRadius;
		extH += bufferRadius;
		dx = (xPosition + bufferRadius) - currentShieldWall.sub[subIdx].minX - extW;
		dz = (zPosition + bufferRadius) - currentShieldWall.sub[subIdx].minZ - extH;
	}

	if (dx < 0) {
		overlapX = dx + extW;
	} else {
		overlapX = extW - dx;
	}

	if (dz < 0) {
		extW = dz + extH;
	} else {
		extW = extH - dz;
	}

	if (overlapX < extW) {
		if (dx < 0) {
			return -0x4000;
		}
		return 0x4000;
	}
	if (dz < 0) {
		return 0;
	}
	return -0x8000;
}

// Calculate which shield wall region (main or sub-region) a point is in, or 0xFF if outside all regions
s32 func_800B0F20_BFED0(s32 arg0, s32 arg1) {
	Unk8014FD30Type *base;
	Unk8014FD30Type *cur;
	s32 idx;
	s32 subIdx;
	s32 level;
	s32 minX;

	level = currentLevel - 1;
	idx = 0; base = D_80147C30_156BE0[level]; cur = base;
	for (; idx != 6; idx++, cur++) {
		if (arg0 < cur->main.minX || cur->main.maxX < arg0 || cur->main.minZ >= arg1) {
			continue;
		}
		if (arg1 >= cur->main.maxZ) {
			continue;
		}
		for (subIdx = 0; subIdx != 2; subIdx++) {
			if ((minX = base[idx].sub[subIdx].minX) == base[idx].sub[subIdx].maxX) {
				return (u8)idx;
			}
			if (arg0 < minX || base[idx].sub[subIdx].maxX < arg0 ||
				base[idx].sub[subIdx].minZ >= arg1 || arg1 >= base[idx].sub[subIdx].maxZ) {
				if (subIdx == 1) {
					return (u8)idx;
				}
			} else {
				break;
			}
		}
	}
	return 0xFF;
}

// US func_800B1028_BFFD8
s32 ClipLineToShieldWalls(s16 arg0, s16 arg1, s16 arg2, s32 *arg3, s32 *arg4, s32 *arg5, u8 *arg6) {
	s32 pad54; s32 pad50; s32 pad4C; s32 pad48; s32 pad44; s32 pad40;
	s32 var_a2; s32 var_a3; s32 wallIndex; BoundingBox *wall;
	f32 temp_f0;
	f32 outerScale;
	f32 temp_f2;
	f32 temp_f12;
	f32 temp_f14;
	s16 temp_a0;
	s16 temp_a1;
	s32 temp_v0_3;
	s32 temp_v0_4;
	s32 var_t0;
	s32 var_t1;
	s32 var_t2;
	s32 var_t3;

	var_t0 = *arg3 - arg0;
	var_t2 = *arg4 - arg1;
	var_t1 = *arg5 - arg2;
	*arg6 = 0;
	var_t3 = 0; if ((u32)&currentShieldWall * 0) {}
	do {
		if (currentShieldWall.main.maxX < *arg3) {
			if (var_t0 == 0) {
				break;
			}
			temp_f14 = var_t0;
			var_t3 = 1;
			outerScale = (currentShieldWall.main.maxX - arg0) / temp_f14; if ((s32)outerScale * 0) {}
			*arg3 = currentShieldWall.main.maxX;
			temp_f0 = var_t2 * outerScale;
			temp_f12 = var_t1 * outerScale;
			*arg4 = arg1 + temp_f0;
			*arg5 = arg2 + temp_f12;
			var_t0 = var_t0 * outerScale;
			var_t2 = temp_f0;
			*arg6 = 1;
			var_t1 = temp_f12;
		} else if (*arg3 < currentShieldWall.main.minX) {
			if (var_t0 == 0) {
				break;
			}
			temp_f14 = var_t0;
			var_t3 = 1;
			outerScale = (currentShieldWall.main.minX - arg0) / temp_f14; if ((s32)outerScale * 0) {}
			*arg3 = currentShieldWall.main.minX;
			temp_f0 = var_t2 * outerScale;
			temp_f12 = var_t1 * outerScale;
			*arg4 = arg1 + temp_f0;
			*arg5 = arg2 + temp_f12;
			var_t0 = var_t0 * outerScale;
			var_t2 = temp_f0;
			*arg6 = 1;
			var_t1 = temp_f12;
		}

		if (currentShieldWall.main.maxZ < *arg5) {
			if (var_t1 == 0) {
				break;
			}
			temp_f14 = var_t1;
			var_t3 = 1;
			outerScale = (currentShieldWall.main.maxZ - arg2) / temp_f14;
			temp_f12 = var_t0 * outerScale;
			temp_f0 = var_t2 * outerScale;
			*arg3 = arg0 + temp_f12;
			*arg4 = arg1 + temp_f0;
			*arg5 = currentShieldWall.main.maxZ;
			var_t0 = temp_f12;
			var_t2 = temp_f0; if ((s32)outerScale * 0) {}
			var_t1 = var_t1 * outerScale;
			*arg6 = 0; if (var_t0 * 0) {}
		} else if (*arg5 < currentShieldWall.main.minZ) {
			if (var_t1 == 0) {
				break;
			}
			temp_f14 = var_t1;
			var_t3 = 1;
			outerScale = (currentShieldWall.main.minZ - arg2) / temp_f14;
			temp_f12 = var_t0 * outerScale;
			temp_f0 = var_t2 * outerScale;
			*arg3 = arg0 + temp_f12;
			*arg4 = arg1 + temp_f0;
			*arg5 = currentShieldWall.main.minZ;
			var_t0 = temp_f12;
			var_t2 = temp_f0; if ((s32)outerScale * 0) {}
			var_t1 = var_t1 * outerScale;

			*arg6 = 0; if (var_t0 * 0) {}
		}

		for (wallIndex = 0; wallIndex < 2; wallIndex++) {
			temp_a0 = currentShieldWall.sub[wallIndex].minX;
			temp_a1 = currentShieldWall.sub[wallIndex].maxX;
			if (temp_a0 == temp_a1) {
				break;
			}
			if ((temp_a0 < arg0) && (arg0 < temp_a1) && (currentShieldWall.sub[wallIndex].minZ < arg2) && (arg2 < currentShieldWall.sub[wallIndex].maxZ)) {
				*arg3 = arg0;
				*arg4 = arg1;
				*arg5 = arg2;
				*arg6 = 0xFF;
				return 1;
			}

			if (var_t0 != 0) {
					temp_f14 = var_t0;
				if (arg0 < *arg3) {
					var_a2 = temp_a0;
				} else if (*arg3 < arg0) {
					var_a2 = temp_a1;
				}
				temp_f2 = (var_a2 - arg0) / temp_f14;
				if ((temp_f2 > 0.0f) && (temp_f2 < 1.0)) {
					temp_v0_4 = arg2 + var_t1 * temp_f2;
					var_a3 = temp_v0_4;
					if ((currentShieldWall.sub[wallIndex].minZ < temp_v0_4) && (temp_v0_4 < currentShieldWall.sub[wallIndex].maxZ)) {
						*arg3 = var_a2;
						var_t3 = 1;
						temp_f0 = var_t2 * temp_f2;
						*arg4 = arg1 + temp_f0;
						*arg5 = temp_v0_4;
						var_t0 = var_t0 * temp_f2;
						var_t2 = temp_f0;
						*arg6 = 1;
						var_t1 = var_t1 * temp_f2;
					}
				}
			}

			if (var_t1 != 0) {
					temp_f14 = var_t1;
				if (arg2 < *arg5) {
					var_a3 = currentShieldWall.sub[wallIndex].minZ;
				} else if (*arg5 < arg2) {
					var_a3 = currentShieldWall.sub[wallIndex].maxZ;
				}
				temp_f2 = (var_a3 - arg2) / temp_f14;
				if ((temp_f2 > 0.0f) && (temp_f2 < 1.0)) {
					temp_v0_4 = arg0 + var_t0 * temp_f2;
					var_a2 = temp_v0_4;
					if ((currentShieldWall.sub[wallIndex].minX < temp_v0_4) && (temp_v0_4 < currentShieldWall.sub[wallIndex].maxX)) {
						*arg3 = temp_v0_4;
						var_t3 = 1;
						temp_f0 = var_t2 * temp_f2;
						*arg4 = arg1 + temp_f0;
						var_t0 = var_t0 * temp_f2;
						var_t2 = temp_f0;
						*arg5 = var_a3;
						*arg6 = 0;
						var_t1 = var_t1 * temp_f2;
					}
				}
			}

		}
		return var_t3;
	} while (0);
	*arg3 = arg0;
	*arg4 = arg1;
	*arg5 = arg2;
	*arg6 = 0;
	return 0;
}

void func_800B165C_C060C(s32 arg0) {
	Unk8014FD30Type *wall;
	s32 z;
	s32 maxZ;

	wall = &D_80147C30_156BE0[currentLevel - 1][arg0];
	z = wall->main.minZ >> 10; maxZ = wall->main.maxZ >> 10;

	if (z < maxZ) {
		do {
			s32 minX;
			s32 maxX;
			s32 x;

			minX = wall->main.minX;
			maxX = wall->main.maxX;

			if (!(z < (wall->sub[0].minZ >> 10))) {
				if (z < (wall->sub[0].maxZ >> 10)) {
					if (minX >= wall->sub[0].minX) {
						minX = wall->sub[0].maxX;
					} else if (wall->sub[0].maxX >= maxX) {
						maxX = wall->sub[0].minX;
					}
				}
			}
			{
				s32 zSub1MinZ = wall->sub[1].minZ >> 10;
				if (!(z < zSub1MinZ)) {
					if (z < (wall->sub[1].maxZ >> 10)) {
						if (minX >= wall->sub[1].minX) {
							minX = wall->sub[1].maxX;
						} else if (wall->sub[1].maxX >= maxX) {
							maxX = wall->sub[1].minX;
						}
					}
				}
			}

			for (x = minX >> 10; x < (maxX >> 10); x++) {
				texBlockMap[(z + 32) * 64 + x + 32] |= 0xF0;
			}
			maxZ = wall->main.maxZ >> 10;
			z++;
		} while (z < maxZ);
	}
}

/* Sample terrain color at tile coordinate, bilinear-interpolating the landscape palette */
void func_800B1814_C07C4(u8 arg0, u8 arg1, u8* arg2) {
	u16 corners[4];
	u8 tileX;
	u8 tileY;
	u16 top[3];
	u16 bot[3];

	tileX = (arg0 >> 1) - 1;
	tileY = arg1 >> 1;
	corners[0] = landscapeColours[tileX][tileY];
	corners[1] = landscapeColours[tileX + 1][tileY];
	corners[2] = landscapeColours[tileX][tileY + 1];
	corners[3] = landscapeColours[tileX + 1][tileY + 1];
	if (!(arg0 & 1)) {
		top[0] = landscapePalette[corners[0]].r;
		top[1] = landscapePalette[corners[0]].g;
		top[2] = landscapePalette[corners[0]].b;

		bot[0] = landscapePalette[corners[2]].r;
		bot[1] = landscapePalette[corners[2]].g;
		bot[2] = landscapePalette[corners[2]].b;
	} else {
		top[0] = (landscapePalette[corners[0]].r + landscapePalette[corners[1]].r) >> 1;
		top[1] = (landscapePalette[corners[0]].g + landscapePalette[corners[1]].g) >> 1;
		top[2] = (landscapePalette[corners[0]].b + landscapePalette[corners[1]].b) >> 1;

		bot[0] = (landscapePalette[corners[2]].r + landscapePalette[corners[3]].r) >> 1;
		bot[1] = (landscapePalette[corners[2]].g + landscapePalette[corners[3]].g) >> 1;
		bot[2] = (landscapePalette[corners[2]].b + landscapePalette[corners[3]].b) >> 1;
	}

	if (!(arg1 & 1)) {
		arg2[0] = top[0];
		arg2[1] = top[1];
		arg2[2] = top[2];
	} else {
		arg2[0] = (top[0] + bot[0]) >> 1;
		arg2[1] = (top[1] + bot[1]) >> 1;
		arg2[2] = (top[2] + bot[2]) >> 1;
	}
}

// US 800B19F8_C09A8 - Clear the dynamic lighting buffer (19x19 grid of RGB values)
void ClearDynamicLightBuffer(void) {
	/* Nothing has added light since the last clear, so the buffer is still zero. */
	if (terrainLightsClear) {
		return;
	}
	terrainLightsClear = 1;
	if (sTerrainRingSize == RETAIL_TERRAIN_RING_SIZE) {
		bzero(D_80152740, RETAIL_TERRAIN_RING_SIZE * RETAIL_TERRAIN_RING_SIZE * sizeof(EffectRgb));
	} else {
		ZeroLargeBuffer(TERRAIN_EXPANSION->light, sTerrainRingSize * sizeof(TERRAIN_EXPANSION->light[0]));
	}
}

void func_800B1A68_C0A18(Vec2_S16 *arg0, Vec2_S16 *arg1, EffectRgb *arg2) {
	u8 quarterColor[3];
	s16 baseZ;
	s16 ringOffsetX;
	s16 ringOffsetZ;
	s16 baseX;
	u32 fractionX;
	u32 fractionZ;
	s32 neighborHigh;
	s32 twiceMinor;
	s32 neighborLow;
	s8 deltaZ;
	s8 deltaX;
	s8 error;
	s32 startX;
	s8 end;
	s8 absDeltaZ;
	s8 absDeltaX;
	s8 step;
	s32 startZ;
	s32 finishX;
	s32 finishZ;
	s32 direction;
	EffectRgb *pixel;
	s8 x;
	s8 z;

	terrainLightsClear = 0;
	direction = 0;
	baseX = D_8014F89C - 0x7F;
	baseZ = D_8014F89D - 0x7F;
	ringOffsetX = D_8014F899 - baseX;
	ringOffsetZ = D_8014F898 - baseZ;

	startX = (arg0->x >> 8) + 1;
	startZ = (arg0->z >> 8) + 1;
	finishX = (arg1->x >> 8) + 1;
	finishZ = (arg1->z >> 8) + 1;
	fractionX = arg0->x & 0xFF;
	fractionZ = arg0->z & 0xFF;
	if (fractionX >= 0x81U) {
		startX++;
	}
	if (fractionZ >= 0x81U) {
		startZ++;
	}
	fractionX = arg1->x & 0xFF;
	if (fractionX >= 0x81U) {
		finishX++;
	}
	step = -1;
	fractionZ = arg1->z & 0xFF;
	if (fractionZ >= 0x81U) {
		finishZ++;
	}
	deltaX = finishX - startX;
	deltaZ = finishZ - startZ;
	quarterColor[0] = arg2->r >> 2;
	quarterColor[1] = arg2->g >> 2;
	quarterColor[2] = arg2->b >> 2;
	if (deltaX > 0) {
		direction = 1;
	}
	if (deltaZ < 0) {
		direction = ~direction;
	}
	step = direction != 0 ? 1 : -1;
	absDeltaX = deltaX >= 0 ? deltaX : -deltaX;
	absDeltaZ = deltaZ >= 0 ? deltaZ : -deltaZ;

	if (absDeltaZ < absDeltaX) {
		if (deltaX > 0) {
			x = startX;
			z = startZ;
			end = finishX;
		} else {
			x = finishX;
			z = finishZ;
			end = startX;
		}
		twiceMinor = absDeltaZ * 2;
		error = twiceMinor - absDeltaX;
		while (end >= x) {
			if (x >= baseX) {
				neighborLow = z - 1;
				if ((s16)(baseX + sTerrainRingSize - 1) >= x) {
					neighborHigh = z + 1;
					if ((neighborLow >= baseZ) && ((s16)(baseZ + sTerrainRingSize - 1) >= neighborLow)) {
						pixel = &TERRAIN_LIGHT((s8)((ringOffsetZ + z - 1) % sTerrainRingSize), (s8)((ringOffsetX + x) % sTerrainRingSize));
						pixel->r = (u16)(quarterColor[0] + pixel->r);
						pixel->g = (quarterColor[1] + pixel->g) & 0xFF;
						pixel->b = (quarterColor[2] + pixel->b) & 0xFF;
					}
					if ((z >= baseZ) && ((s16)(baseZ + sTerrainRingSize - 1) >= z)) {
						pixel = &TERRAIN_LIGHT((s8)((ringOffsetZ + z) % sTerrainRingSize), (s8)((ringOffsetX + x) % sTerrainRingSize));
						pixel->r = (u16)(quarterColor[0] + pixel->r);
						pixel->g = arg2->g;
						pixel->b = (quarterColor[2] + pixel->b) & 0xFF;
					}
					if ((neighborHigh >= baseZ) && ((s16)(baseZ + sTerrainRingSize - 1) >= neighborHigh)) {
						pixel = &TERRAIN_LIGHT((s8)((ringOffsetZ + z + 1) % sTerrainRingSize), (s8)((ringOffsetX + x) % sTerrainRingSize));
						pixel->r = (u16)(quarterColor[0] + pixel->r);
						pixel->g = (quarterColor[1] + pixel->g) & 0xFF;
						pixel->b = (quarterColor[2] + pixel->b) & 0xFF;
					}
				}
			}
			x = (s8)(x + 1);
			if (error >= 0) {
				z = (s8)(z + step);
				error = (s8)(error + (s8)((absDeltaZ - absDeltaX) * 2));
			} else {
				error = (s8)(error + (s8)twiceMinor);
			}
		}
	} else {
		if (deltaZ > 0) {
			x = startX;
			z = startZ;
			end = finishZ;
		} else {
			x = finishX;
			z = finishZ;
			end = startZ;
		}
		twiceMinor = absDeltaX * 2;
		error = twiceMinor - absDeltaZ;
		while (end >= z) {
			if (z >= baseZ) {
				neighborLow = x - 1;
				if ((s16)(baseZ + sTerrainRingSize - 1) >= z) {
					neighborHigh = x + 1;
					if ((neighborLow >= baseX) && ((s16)(baseX + sTerrainRingSize - 1) >= neighborHigh)) {
						pixel = &TERRAIN_LIGHT((s8)((ringOffsetZ + z) % sTerrainRingSize), (s8)((ringOffsetX + x - 1) % sTerrainRingSize));
						pixel->r = (u16)(quarterColor[0] + pixel->r);
						pixel->g = (quarterColor[1] + pixel->g) & 0xFF;
						pixel->b = (quarterColor[2] + pixel->b) & 0xFF;
					}
					if ((x >= baseX) && ((s16)(baseX + sTerrainRingSize - 1) >= x)) {
						pixel = &TERRAIN_LIGHT((s8)((ringOffsetZ + z) % sTerrainRingSize), (s8)((ringOffsetX + x) % sTerrainRingSize));
						pixel->r = (u16)(quarterColor[0] + pixel->r);
						pixel->g = (quarterColor[1] + pixel->g) & 0xFF;
						pixel->b = (quarterColor[2] + pixel->b) & 0xFF;
					}
					if ((neighborHigh >= baseX) && ((s16)(baseX + sTerrainRingSize - 1) >= neighborLow)) {
						pixel = &TERRAIN_LIGHT((s8)((ringOffsetZ + z) % sTerrainRingSize), (s8)((ringOffsetX + x + 1) % sTerrainRingSize));
						pixel->r = (u16)(quarterColor[0] + pixel->r);
						pixel->g = (quarterColor[1] + pixel->g) & 0xFF;
						pixel->b = (quarterColor[2] + pixel->b) & 0xFF;
					}
				}
			}
			z = (s8)(z + 1);
			if (error >= 0) {
				x = (s8)(x + step);
				error = (s8)(error + (s8)((absDeltaX - absDeltaZ) * 2));
			} else {
				error = (s8)(error + (s8)twiceMinor);
			}
		}
	}
}

void func_800B2354_C1304(s16 *arg0, u8 *arg1, s16 arg2, s16 arg3) {
	s16 baseY;
	s16 baseX;
	s16 x;
	s16 y;
	s16 dx;
	s16 dy;
	u32 fracY;
	s32 pad;
	s32 cellSize = 256;
	u8 radius;
	s16 intensity;
	s32 tileX;
	s32 tileY;
	u32 fracX;
	EffectRgb *pixel;
	s16 ringX;
	s16 ringY;

	terrainLightsClear = 0;
	baseX = D_8014F89C - 127;
	baseY = D_8014F89D - 127;
	tileX = (arg0[0] >> 8) + 1;
	tileY = (arg0[1] >> 8) + 1;
	fracX = arg0[0] & 255;
	fracY = arg0[1] & 255;
	ringX = D_8014F899 + tileX - baseX;
	ringY = D_8014F898 + tileY - baseY;
	radius = (f32)(arg2 + arg3) / 256;
	radius++;
	for (x = 1 - radius; x < radius + 1; x++) {
		if (x <= 0) {
			dx = (s16)fracX + x * -256;
		} else {
			dx = (s16)(cellSize - fracX) + (x << 8) - 256;
		}
		for (y = 1 - radius; y < radius + 1; y++) {
			if (y <= 0) {
				dy = (s16)fracY + y * -256;
			} else {
				dy = (s16)(cellSize - fracY) + (y << 8) - 256;
			}
			intensity = (s16)(s32)sqrtf(dy * dy + dx * dx) - arg2;
			if (intensity > 0) {
				intensity = arg3 - intensity;
				if (intensity > 0) {
					intensity = ((f32)intensity / arg3) * 255.0f;
					if (intensity >= 256) {
						intensity = 255;
					}
				}
			} else {
				intensity = 255;
			}
			if (intensity <= 0) {
				continue;
			}
			{
				s16 color;
				if ((s16)(x + tileX) < baseX || (s16)(x + tileX) > (s16)(baseX + sTerrainRingSize - 1)) {
					continue;
				}
				{
					if ((s16)(y + tileY) < baseY || (s16)(y + tileY) > (s16)(baseY + sTerrainRingSize - 1)) {
						continue;
					}
					{
						pixel = &TERRAIN_LIGHT((u16)((y + ringY) % sTerrainRingSize), (u16)((x + ringX) % sTerrainRingSize));
						color = ((arg1[0] * intensity) >> 8) + pixel->r;
						if (color >= 256) color = 255;
						pixel->r = color;
						color = ((arg1[1] * intensity) >> 8) + pixel->g;
						if (color >= 256) color = 255;
						pixel->g = color;
						color = ((arg1[2] * intensity) >> 8) + pixel->b;
						if (color >= 256) color = 255;
						pixel->b = color;
					}
				}
			}
		}
	}
}

// US func_800B2854_C1804
void ApplyLandRingEffectShade(Unk80152B80 *arg0, u8 *arg1, s16 arg2, s16 arg3) {
	s16 baseY;
	s16 baseX;
	s16 x;
	s16 y;
	s16 dx;
	s16 dy;
	s16 distance;
	
	s16 color;
	u32 fracY;
	s32 padWord;
	s32 cellSize = 256;
	s32 tileX;
	s32 tileY;
	u32 fracX;
	u8 radius;
	s16 padHalf;
	s16 ringX;
	s16 ringY;
	EffectRgb *pixel;

	terrainLightsClear = 0;
	baseX = D_8014F89C - 127;
	baseY = D_8014F89D - 127;
	tileX = (arg0->unk0 >> 8) + 1;
	tileY = (arg0->unk2 >> 8) + 1;
	fracX = arg0->unk0 & 255;
	fracY = arg0->unk2 & 255;
	ringX = D_8014F899 + tileX - baseX;
	ringY = D_8014F898 + tileY - baseY;
	radius = (f32)(arg2 + arg3) / 256;
	radius++;
	for (x = 1 - radius; x < radius + 1; x++) {
		if (x <= 0) {
			dx = (s16)fracX + x * -256;
		} else {
			dx = (s16)(cellSize - fracX) + (x << 8) - 256;
		}
		
		for (y = 1 - radius; y < radius + 1; y++) {
			if (y <= 0) {
				dy = (s16)fracY + y * -256;
			} else {
				dy = (s16)(cellSize - fracY) + (y << 8) - 256;
			}
			distance = (s16)(s32)sqrtf(dy * dy + dx * dx) - arg2;
			if (distance < 0) {
				distance = -distance;
			}
			distance = arg3 - distance;
			if (distance <= 0) { continue; }
{
				distance = ((f32)distance / arg3) * 255.0f;
				if (distance >= 256) distance = 255;
				if ((s16)(x + tileX) < baseX || (s16)(x + tileX) > (s16)(baseX + sTerrainRingSize - 1)) { continue; }
{
					if ((s16)(y + tileY) < baseY || (s16)(y + tileY) > (s16)(baseY + sTerrainRingSize - 1)) { continue; }
{
						pixel = &TERRAIN_LIGHT((u16)(s16)((y + ringY) % sTerrainRingSize), (u16)(s16)((x + ringX) % sTerrainRingSize));
						color = ((s32)arg1[0] * distance) >> 8;
						if (color >= 256) color = 255;
						pixel->r = color;
						color = ((s32)arg1[1] * distance) >> 8;
						if (color >= 256) color = 255;
						pixel->g = color;
						color = ((s32)arg1[2] * distance) >> 8;
						if (color >= 256) color = 255;
						pixel->b = color;
					}
				}
			}
		}
	}
}

static void terrainLightScale(s32 dx, s32 dz, s32 underwater, f32 scale[3]) {
	s32 temp_v0;
	f32 factor;
	f32 nx;
	f32 nz;
	s8 normal[3];

	nx = (f32)(dx * 32);
	nz = (f32)(dz * 32);
	{
		f32 temp_f2;
		/* Normalize the light direction to signed byte components. */
		temp_f2 = (f32)(127.5 / sqrtf((nx * nx) + 262144.0f + (nz * nz)));
		normal[0] = (s8)(s32)(temp_f2 * nx);
		normal[1] = (s8)(s32)(temp_f2 * 512.0f);
		normal[2] = (s8)(s32)(temp_f2 * nz);
	}

	temp_v0 = (s32)((((f32)normal[0] * D_8013DAC0_14CA70[0]) + ((f32)normal[1] * D_8013DAC0_14CA70[1])) + ((f32)normal[2] * D_8013DAC0_14CA70[2]));
	if (temp_v0 <= 0) {
		temp_v0 = 1;
	} else if (temp_v0 >= 0x80) {
		temp_v0 = 0x7F;
	}

	factor = (f32)(temp_v0 / 127.5);
	if (underwater) {
		scale[0] = factor * (D_8013DA84_14CA34[currentLevel - 1].r - D_8013DA48_14C9F8[currentLevel - 1].r) + D_8013DA48_14C9F8[currentLevel - 1].r;
		scale[1] = factor * (D_8013DA84_14CA34[currentLevel - 1].g - D_8013DA48_14C9F8[currentLevel - 1].g) + D_8013DA48_14C9F8[currentLevel - 1].g;
		scale[2] = factor * (D_8013DA84_14CA34[currentLevel - 1].b - D_8013DA48_14C9F8[currentLevel - 1].b) + D_8013DA48_14C9F8[currentLevel - 1].b;
	} else {
		scale[0] = factor * (D_8013DA0C_14C9BC[currentLevel - 1].r - D_8013D9D0_14C980[currentLevel - 1].r) + D_8013D9D0_14C980[currentLevel - 1].r;
		scale[1] = factor * (D_8013DA0C_14C9BC[currentLevel - 1].g - D_8013D9D0_14C980[currentLevel - 1].g) + D_8013D9D0_14C980[currentLevel - 1].g;
		scale[2] = factor * (D_8013DA0C_14C9BC[currentLevel - 1].b - D_8013D9D0_14C980[currentLevel - 1].b) + D_8013D9D0_14C980[currentLevel - 1].b;
	}
}

/* Slope lighting cache shared by full ring refreshes and the ring scroll edges. The light
 * direction is fixed, and the level selects the tint pair. Level IDs start at one, so a
 * zero-initialized entry cannot match a valid key. */
static struct {
	s32 key;
	f32 scale[3];
} terrainLighting[128];

static f32 *cachedTerrainLightScale(s32 dx, s32 dz, s32 underwater) {
	s32 key = (currentLevel << 15) | ((dx + 63) << 8) | ((dz + 63) << 1) | underwater;
	s32 slot = (dx * 7 + dz * 11 + underwater * 64) & 127;

	if (terrainLighting[slot].key != key) {
		terrainLightScale(dx, dz, underwater, terrainLighting[slot].scale);
		terrainLighting[slot].key = key;
	}
	return terrainLighting[slot].scale;
}

void func_800B2CF0_C1CA0(u8 *heights, u8 *color, u8 *result) {
	f32 *scale = cachedTerrainLightScale(heights[3] - heights[1], heights[4] - heights[0],
	                                     heights[2] * 32 < waterLevel);

	result[0] = (u32)(scale[0] * color[0]);
	result[1] = (u32)(scale[1] * color[1]);
	result[2] = (u32)(scale[2] * color[2]);
}

/* Set or clear bits in the world tile map at (arg0, arg1) */
void func_800B316C_C211C(s8 arg0, s8 arg1, u16 arg2, u8 arg3) {
	s32 x = arg0 + 0x80;
	s32 y = arg1 + 0x80;
	if (arg3) {
		D_8014F8A0[y][x] |= arg2;
	} else {
		D_8014F8A0[y][x] &= ~arg2;
	}
}

#pragma weak func_800B325C_C220C_U16 = func_800B325C_C220C

/* Test bits in the world tile map at (arg0, arg1) */
s32 func_800B325C_C220C(s8 arg0, s8 arg1, u16 arg2)
{
  return (D_8014F8A0[128 + arg1][128 + arg0] & arg2) & 0xFFFF;
}

/* Set "underwater" flag (bit 12) on tiles below the water level */
// US func_800B32AC_C225C
void UpdateUnderwaterTileFlags(u16 *arg0) {
	s32 x;
	u8 y;
	s32 level;
	u32 i;
	s32 tile;

	x = 0;
	y = 0;
	level = waterLevel / 32;
	for (i = 0; i != 0xFF01; i++) {
		if (currentLevel == LEVEL_SIBERIA) {
			level = (x < 0x4C && y < 0x9C && y >= 0x59) ? 0x20 : 6;
		}
		tile = arg0[i];
		x++;
		if ((tile & 0x3F) < level || (arg0[i + 1] & 0x3F) < level ||
			(arg0[i + 0x100] & 0x3F) < level ||
			(arg0[i + 0x101] & 0x3F) < level) {
			arg0[i] = tile | 0x1000;
		} else {
			arg0[i] = tile & ~0x1000;
		}
		x &= 255;
		if (x == 0) {
			y = (u8)((s32)y + 1);
		}
	}
	arg0[0] = 0;
}

/*
 * Widescreen cull cone half-angles (degrees), tuned by eye at the near and far camera pitches (C-Up toggles,
 * see func_801358E8_144898). Pitches in between are blended so the near/far camera transition doesn't snap.
 * The 4:3 original is a fixed 33 degrees.
 */
#define WIDESCREEN_CULL_NEAR_PITCH 0x71C
#define WIDESCREEN_CULL_FAR_PITCH 0x1555
#define WIDESCREEN_CULL_NEAR_HALF_ANGLE 36.0f
#define WIDESCREEN_CULL_FAR_HALF_ANGLE 40.0f

/* Update fog distance based on camera pitch angle */
void func_800B33BC_C236C(s32 arg0) {
	s16 coss_val;
	f32 sp20;
	f32 sp1C;

	if (widescreenEnabled) {
		f32 halfAngle;
		s16 pitch = arg0;

		if (pitch <= WIDESCREEN_CULL_NEAR_PITCH) {
			halfAngle = WIDESCREEN_CULL_NEAR_HALF_ANGLE;
		} else if (pitch >= WIDESCREEN_CULL_FAR_PITCH) {
			halfAngle = WIDESCREEN_CULL_FAR_HALF_ANGLE;
		} else {
			halfAngle = WIDESCREEN_CULL_NEAR_HALF_ANGLE +
				(WIDESCREEN_CULL_FAR_HALF_ANGLE - WIDESCREEN_CULL_NEAR_HALF_ANGLE) *
				(f32)(pitch - WIDESCREEN_CULL_NEAR_PITCH) / (f32)(WIDESCREEN_CULL_FAR_PITCH - WIDESCREEN_CULL_NEAR_PITCH);
		}
		halfAngle *= 3.1415927f / 180.0f;
		sp1C = cosf(halfAngle); sp20 = sinf(halfAngle);
	} else {
		sp1C = cosf(0.5759139f); sp20 = sinf(0.5759139f);
	}
	coss_val = coss(arg0);
	cullConeAngle = func_80003740_4340((f32)((f64)(sp20 / sp1C) / ((f64)(f32)coss_val * (1.0 / 32768.0)))) * 2;
	if ((s16)arg0 >= 0x2E39) {
		cullConeAngle = 0x8000;
	}
}

typedef struct TerrainBaseColors {
	u8 valid;
	u8 x, z, size;
	u8 indices[TERRAIN_MAX_RING / 2 + 2][TERRAIN_MAX_RING / 2 + 2];
	TerrainPaletteColor palette[256];
	u8 rgb[TERRAIN_MAX_RING][TERRAIN_MAX_RING][3];
} TerrainBaseColors;

static TerrainBaseColors terrainBaseColors;

/*
 * Extended-ring colors are only rewritten where their inputs changed: the tile at that ring slot,
 * its slope and water state (the stamp), or anything shared by every tile (tint table, palette,
 * water level, level, ring layout). Writers other than UpdateTerrainRingColors clear the stamp.
 */
#define TERRAIN_COLOR_STAMP_NONE 0xFFFFFFFF
static s32 terrainColorsDirty = 1;
static u8 terrainColorTint[256];
static s32 terrainColorWaterLevel;
static s32 terrainColorLevel;

#define CLEAR_TERRAIN_COLOR_STAMP(z, x) do { \
	if (sTerrainRingSize != RETAIL_TERRAIN_RING_SIZE) { \
		TERRAIN_EXPANSION->colorStamps[z][x] = TERRAIN_COLOR_STAMP_NONE; \
	} \
} while (0)

static s32 terrainBytesEqual(const void *a, const void *b, s32 count) {
	const u8 *left = a;
	const u8 *right = b;
	s32 i;
	for (i = 0; i < count; i++) {
		if (left[i] != right[i]) {
			return 0;
		}
	}
	return 1;
}

/* Snapshot the inputs as well as the decoded colors. A level reload or
 * palette edit at the same address invalidates the cached window. */
static s32 prepareTerrainBaseColors(s32 x, s32 z) {
	TerrainBaseColors *cache = &terrainBaseColors;
	s32 left = x >> 1;
	s32 top = (z >> 1) - 1;
	s32 row, col = 0;
	s32 size = sTerrainRingSize;
	s32 columns = ((x + size - 1) >> 1) - left + 2;
	s32 rows = (((z + size - 1) >> 1) - 1) - top + 2;

	/* At the map edge retail samples wrapped byte coordinates. */
	if (x + size > 254 || z < 2 || z + size > 256) {
		return 0;
	}
	if (cache->valid && cache->x == x && cache->z == z && cache->size == size &&
	    terrainBytesEqual(cache->palette, landscapePalette, sizeof(cache->palette))) {
		for (row = 0; row < rows; row++) {
			if (!terrainBytesEqual(cache->indices[row], &landscapeColours[top + row][left], columns)) {
				break;
			}
		}
		if (row == rows) {
			return 1;
		}
		if (size != RETAIL_TERRAIN_RING_SIZE) {
			/* A few cells changed under an unmoved window (a scorch mark, say): recompute only the
			 * colors that read them and clear their slots' stamps (UpdateChangedTerrainBaseColors). */
			TerrainBaseColorPatch patch;

			patch.indices = cache->indices[0];
			patch.rgb = cache->rgb[0][0];
			patch.stamps = TERRAIN_EXPANSION->colorStamps[0];
			patch.indexStride = sizeof(cache->indices[0]);
			patch.ringStride = TERRAIN_MAX_RING;
			patch.first = row;
			patch.rows = rows;
			patch.columns = columns;
			patch.x = x;
			patch.z = z;
			patch.top = top;
			patch.left = left;
			patch.size = size;
			UpdateChangedTerrainBaseColors(&patch);
			return 1;
		}
	}
	/* A changed palette, or changed colors under an unmoved window, recolors the whole ring. */
	if (!cache->valid || (cache->x == x && cache->z == z && cache->size == size) ||
	    !terrainBytesEqual(cache->palette, landscapePalette, sizeof(cache->palette))) {
		terrainColorsDirty = 1;
	} else if (cache->size == size && size != RETAIL_TERRAIN_RING_SIZE) {
		/* The window moved over unchanged colors: keep the colors it still covers. */
		TerrainBaseColorShift shift;

		shift.indices = cache->indices[0];
		shift.rgb = cache->rgb[0][0];
		shift.indexStride = sizeof(cache->indices[0]);
		shift.ringStride = TERRAIN_MAX_RING;
		shift.oldX = cache->x;
		shift.oldZ = cache->z;
		shift.x = x;
		shift.z = z;
		shift.size = size;
		if (ShiftTerrainBaseColors(&shift)) {
			col = -1;
		}
	}
	bcopy(landscapePalette, cache->palette, sizeof(cache->palette));
	for (row = 0; row < rows; row++) {
		bcopy(&landscapeColours[top + row][left], cache->indices[row], columns);
	}
	for (row = 0; col != -1 && row < size; row++) {
		for (col = 0; col < size; col++) {
			func_800B1814_C07C4(z + row, x + col, cache->rgb[row][col]);
		}
	}
	cache->x = x;
	cache->z = z;
	cache->size = size;
	cache->valid = 1;
	return 1;
}

/* Compute terrain vertex colors with dynamic lighting and per-level tints into the 19x19 ring buffer */
// US func_800B345C_C240C
/* The word return value is intentionally unspecified; every caller discards it. */
s32 UpdateTerrainRingColors(u8 arg0, u8 arg1, u8 *arg2, u8 arg3) {
	s32 dx, dz, underwater;
	s32 effectX, effectZ, effectColor;
	f32 *scale;
	RingEntry *entry;
	u8 row;
	u8 col;
	u8 spAC[5];
	s32 i;
	u8 sampled[3];
	u8 *color;
	u8 tint[256];
	s32 cachedColors;
	s32 stamped;
	u32 stampValue;
	u32 *stamps;
	u16 mapIndex;
	u16 ringY;
	u16 ringColumns[TERRAIN_MAX_RING];
	f32 f0;
	s16 baseY;
	s16 sp94;

	s16 timer;

	D_8014F8A0 = (s16 (*)[256])arg2;
	sp94 = D_8014F89C;
	baseY = D_8014F89D;

	if (D_8013D9B0_14C960 != 0) {
		if (D_8013D9B0_14C960 >= 0x3D) {
			timer = D_8013D9B0_14C960 - 0x3C;
			f0 = (f32)((1.0 - ((f32)coss((u16)((u32)(((f32)timer / 15.0f) * 32768.0f))) * (1.0 / 32768.0))) / 2);
		} else {
			timer = D_8013D9B0_14C960;
			f0 = (f32)((((f32)coss((u16)((u32)(((f32)timer / 60.0f) * 32768.0f))) * (1.0 / 32768.0)) + 1.0) / 2);
		}
	}

	cachedColors = prepareTerrainBaseColors(sp94, baseY);
	for (i = 0; i < 256; i++) {
		u8 value = i;
		if (D_80151DD0 == 2) {
			value = (((64 - D_8013D9AC_14C95C) * (i / 2)) + i * D_8013D9AC_14C95C) / 64;
		} else if (D_80151DD0 == 3) {
			value = (i / 2) * D_8013D9AC_14C95C / 150;
		} else if (D_80151DD0 == 4) {
			value = 0;
		}
		tint[i] = D_8013D9C8_14C978 ? 255 : value;
	}
	/* The arrival darkening scales every channel by the same factor, so the terrain draw applies
	 * it on the RDP (SetTerrainFade) and a fade no longer recolors the whole ring every frame. */
	SetTerrainFade((D_8013D9B0_14C960 == 0 || D_8013D9C8_14C978) ? 1.0f :
		(D_8013D9B4_14C964 != 0) ? 0.5f + f0 * 0.5f : 0.25f + f0 * 0.75f);

	stamped = sTerrainRingSize != RETAIL_TERRAIN_RING_SIZE;
	if (stamped && (terrainColorsDirty || terrainColorWaterLevel != waterLevel || terrainColorLevel != currentLevel ||
					!terrainBytesEqual(terrainColorTint, tint, sizeof(tint)))) {
		/* Something every tile depends on changed: rewrite every color and stamp. */
		bcopy(tint, terrainColorTint, sizeof(tint));
		terrainColorWaterLevel = waterLevel;
		terrainColorLevel = currentLevel;
		terrainColorsDirty = 0;
		for (row = 0; row < sTerrainRingSize; row++) {
			for (col = 0; col < sTerrainRingSize; col++) {
				TERRAIN_EXPANSION->colorStamps[row][col] = TERRAIN_COLOR_STAMP_NONE;
			}
		}
	}

	for (col = 0; col < sTerrainRingSize; col++) {
		ringColumns[col] = (D_80151DD8.ringX + col) % sTerrainRingSize;
	}
	for (row = 0; row < sTerrainRingSize; row++) {
		ringY = (D_80151DD8.ringY + row) % sTerrainRingSize;
		stamps = TERRAIN_EXPANSION->colorStamps[ringY];
		for (col = 0; col < sTerrainRingSize; col++) {
			mapIndex = (u16)(sp94 + col + ((baseY + row) << 8));

			spAC[0] = ((u16 *)arg2)[mapIndex - 0x100] & 0x3F;
			spAC[1] = ((u16 *)arg2)[mapIndex - 1] & 0x3F;
			spAC[2] = ((u16 *)arg2)[mapIndex] & 0x3F;
			spAC[3] = ((u16 *)arg2)[mapIndex + 1] & 0x3F;
			spAC[4] = ((u16 *)arg2)[mapIndex + 0x100] & 0x3F;

			dx = spAC[3] - spAC[1];
			dz = spAC[4] - spAC[0];
			underwater = (spAC[2] * 32 < waterLevel);
			if (stamped) {
				stampValue = (mapIndex << 16) | ((dx + 63) << 8) | ((dz + 63) << 1) | underwater;
				if (stamps[ringColumns[col]] == stampValue) {
					continue;
				}
				stamps[ringColumns[col]] = stampValue;
			}
			if (cachedColors) {
				color = terrainBaseColors.rgb[row][col];
			} else {
				func_800B1814_C07C4(baseY + row, sp94 + col, sampled);
				color = sampled;
			}
			scale = cachedTerrainLightScale(dx, dz, underwater);
			entry = &TERRAIN_TILE(ringY, ringColumns[col]);
			/* The products are non-negative and below 2^31, so a signed conversion matches the
			 * unsigned one without switching the FPU rounding mode. */
			entry->r = (s32)(tint[color[0]] * scale[0]);
			entry->g = (s32)(tint[color[1]] * scale[1]);
			entry->b = (s32)(tint[color[2]] * scale[2]);
		}
	}

	/* Each effect names one cell. Coincident entries write identical colors. */
	for (i = 0; i < 64; i++) {
		effectX = D_8014FD48[2 * i];
		effectZ = D_8014FD48[2 * i + 1];
		if ((u32)(effectX - sp94) < sTerrainRingSize && (u32)(effectZ - baseY) < sTerrainRingSize) {
			/* Through the ring's scroll offsets, like every other slot here. Retail used the window
			 * position, which is only the slot right after a reload. */
			ringY = (D_80151DD8.ringY + effectZ - baseY) % sTerrainRingSize;
			entry = &TERRAIN_TILE(ringY, ringColumns[effectX - sp94]);
			CLEAR_TERRAIN_COLOR_STAMP(ringY, ringColumns[effectX - sp94]);
			effectColor = (effectX * effectZ) % 60;
			entry->r = effectColor + 20;
			entry->g = effectColor > 5 ? effectColor - 5 : 0;
			entry->b = effectColor > 25 ? effectColor - 25 : 0;
		}
	}
}

/* Copy the active region from the world map and compute its vertex colors. */
static void ReloadTerrainRing(u8 arg0, u8 arg1, u8 *arg2, u8 arg3) {
	u8 row;
	u8 column;
	u16 (*map)[256] = (u16 (*)[256])arg2;

	D_8014F8A0 = (s16(*)[256])arg2;
	D_8014F89C = arg0;
	D_8014F89D = arg1;
	terrainColorsDirty = 1;
	D_80151DD8.mapPosX = D_8014F89C;
	D_80151DD8.mapPosY = D_8014F89D;
	for (row = 0; row < sTerrainRingSize; row++) {
		for (column = 0; column < sTerrainRingSize; column++) {
			TERRAIN_TILE(row, column).tileType = map[(u8)(arg1 + row)][(u8)(arg0 + column)];
		}
	}
	D_80151DD8.ringY = D_8014F898 = 0;
	D_80151DD8.ringX = D_8014F899 = 0;
	UpdateTerrainRingColors(arg0, arg1, arg2, arg3);
}

/* Leave a border for the color and normal samples at the edge of the world map. */
static u8 GetTerrainRingOrigin(u8 retailOrigin) {
	s32 origin;

	if (sTerrainRingSize == RETAIL_TERRAIN_RING_SIZE) {
		return retailOrigin;
	}
	origin = retailOrigin - (sTerrainRingSize - RETAIL_TERRAIN_RING_SIZE) / 2;
	if (origin < 2) {
		origin = 2;
	}
	if (origin > 254 - sTerrainRingSize) {
		origin = 254 - sTerrainRingSize;
	}
	return origin;
}

void ReloadTerrainRingBuffer(u8 arg0, u8 arg1, u8 *arg2, u8 arg3) {
	sTerrainBaseX = arg0;
	sTerrainBaseZ = arg1;
	ReloadTerrainRing(GetTerrainRingOrigin(arg0), GetTerrainRingOrigin(arg1), arg2, arg3);
}

/* Register a tile coordinate for special lighting treatment */
void func_800B415C_C310C(s16 arg0, s16 arg1) {
	s32 idx;
	u8 *entry;

	idx = D_8014FDC8;
	entry = &D_8014FD48[idx * 2];
	entry[0] = arg0 + 0x80;
	entry[1] = arg1 + 0x80;
	D_8014FDC8 = (idx + 1) % 64;
}

/* Full initialization of terrain rendering: shield walls, water flags, ring buffer, steep mask */
void func_800B41C8_C3178(u8 arg0, u8 arg1, u8 *arg2, u8 arg3) {
	s16 i;

	/* DrawTileBuffer switches to the current terrain distance on the first frame. */
	sTerrainRingSize = RETAIL_TERRAIN_RING_SIZE;
	sTerrainPatchSize = RETAIL_TERRAIN_WIDTH + 1;
	SetCurrentShieldWallBounds();
	UpdateUnderwaterTileFlags(arg2);
	ReloadTerrainRingBuffer(arg0, arg1, arg2, arg3);
	func_800B0B94_BFB44();
	D_8014FDC8 = 0;
	for (i = 0; i < 0x40; i++) {
		D_8014FD48[i * 2] = 0;
	}
	D_8014F838 = 0;
	if (currentLevel != LEVEL_COMET) {
		i = 0;
		if (beaconsDeployed > 0) {
			do {
				func_800B165C_C060C(i);
				i++;
			} while (i < beaconsDeployed);
		}
	}
}

/* Scroll ring buffer right: shift 1 tile column to the right, compute new column */
void func_800B42B0_C3260(s32 arg0) {
	u8 sp6F;
	u8 var_s0;
	u8 temp_t8;
	u8 sp68[3];
	u8 sp60[5];
	u16 *sp5C;
	u16 temp_t9;
	u8 sp59;
	u8 sp54[3];


	sp5C = (u16 *)D_8014F8A0;
	sTerrainBaseX++;
	if (GetTerrainRingOrigin(sTerrainBaseX) == D_80151DD8.mapPosX) {
		return;
	}

	D_8014F89C = D_80151DD8.mapPosX++;
	D_8014F89D = D_80151DD8.mapPosY;
	D_8014F899 = D_80151DD8.ringX;
	D_8014F898 = D_80151DD8.ringY;
	sp59 = D_8014F898;
	D_8014F89C++;

	for (sp6F = 0; sp6F < sTerrainRingSize; sp6F++) {
		temp_t9 = D_8014F89C + ((D_8014F89D + sp6F) << 8) + (sTerrainRingSize - 1);

		sp60[0] = (&sp5C[(s32)temp_t9])[-0x100] & 0x3F;
		sp60[1] = (&sp5C[(s32)temp_t9])[-1] & 0x3F;
		sp60[2] = sp5C[temp_t9] & 0x3F;
		sp60[3] = (&sp5C[(s32)temp_t9])[1] & 0x3F;
		sp60[4] = (&sp5C[(s32)temp_t9])[0x100] & 0x3F;

		func_800B1814_C07C4((D_8014F89D + sp6F), (D_8014F89C + (sTerrainRingSize - 1)), sp54);
		func_800B2CF0_C1CA0(sp60, sp54, sp68);

		var_s0 = 0;
		while (var_s0 < 0x40) {
			if (((D_8014F89C + (sTerrainRingSize - 1)) == D_8014FD48[(u32)var_s0 * 2]) && ((D_8014F89D + sp6F) == D_8014FD48[(u32)var_s0 * 2 + 1])) {
				temp_t8 = func_800038E0_44E0() % 60;
				if ((temp_t8 + 0x14) < 0) {
					sp68[0] = 0;
				} else {
					sp68[0] = temp_t8 + 0x14;
				}
				if ((temp_t8 - 5) < 0) {
					sp68[1] = 0;
				} else {
					sp68[1] = temp_t8 - 5;
				}
				if ((temp_t8 - 0x19) < 0) {
					sp68[2] = 0;
				} else {
					sp68[2] = temp_t8 - 0x19;
				}
			}
			var_s0++;
		}

		TERRAIN_TILE(sp59, D_8014F899).tileType = sp5C[temp_t9];
		CLEAR_TERRAIN_COLOR_STAMP(sp59, D_8014F899);
		if ((&sp5C[(s32)temp_t9])[-1] & 0x800) {
			TERRAIN_TILE(sp59, D_8014F899).r = (sp68[0] / 4) * 3;
			TERRAIN_TILE(sp59, D_8014F899).b = (sp68[2] / 4) * 3;
			TERRAIN_TILE(sp59, D_8014F899).g = (sp68[1] / 4) * 3;
		} else {
			TERRAIN_TILE(sp59, D_8014F899).r = sp68[0];
			TERRAIN_TILE(sp59, D_8014F899).g = sp68[1];
			TERRAIN_TILE(sp59, D_8014F899).b = sp68[2];
		}

		sp59 = (sp59 + 1) % sTerrainRingSize;
	}

	D_8014F899 = (D_8014F899 + 1) % sTerrainRingSize;
	D_80151DD8.ringX = D_8014F899;
}

/* Scroll ring buffer left: shift 1 tile column to the left, compute new column */
void func_800B4660_C3610(s32 arg0) {
	u8 sp6F;
	u8 var_s0;
	u8 temp_t8;
	u8 sp68[3];
	u8 sp60[5];
	u16 *sp5C;
	u16 temp_t9;
	u8 sp59;
	u8 sp54[3];

	sp5C = (u16 *)D_8014F8A0;
	sTerrainBaseX--;
	if (GetTerrainRingOrigin(sTerrainBaseX) == D_80151DD8.mapPosX) {
		return;
	}

	D_8014F89C = D_80151DD8.mapPosX--;
	D_8014F89D = D_80151DD8.mapPosY;
	D_8014F899 = D_80151DD8.ringX;
	D_8014F898 = D_80151DD8.ringY;
	D_8014F899 = (D_8014F899 + (sTerrainRingSize - 1)) % sTerrainRingSize;
	sp59 = D_8014F898;
	D_8014F89C--;

	for (sp6F = 0; sp6F < sTerrainRingSize; sp6F++) {
		temp_t9 = D_8014F89C + ((D_8014F89D + sp6F) << 8);

		sp60[0] = (&sp5C[(s32)temp_t9])[-0x100] & 0x3F;
		sp60[1] = (&sp5C[(s32)temp_t9])[-1] & 0x3F;
		sp60[2] = sp5C[temp_t9] & 0x3F;
		sp60[3] = (&sp5C[(s32)temp_t9])[1] & 0x3F;
		sp60[4] = (&sp5C[(s32)temp_t9])[0x100] & 0x3F;

		func_800B1814_C07C4((D_8014F89D + sp6F), D_8014F89C, sp54);
		func_800B2CF0_C1CA0(sp60, sp54, sp68);

		var_s0 = 0;
		while (var_s0 < 0x40) {
			if ((D_8014F89C == D_8014FD48[(u32)var_s0 * 2]) && ((D_8014F89D + sp6F) == D_8014FD48[(u32)var_s0 * 2 + 1])) {
				temp_t8 = func_800038E0_44E0() % 60;
				if ((temp_t8 + 0x14) < 0) {
					sp68[0] = 0;
				} else {
					sp68[0] = temp_t8 + 0x14;
				}
				if ((temp_t8 - 5) < 0) {
					sp68[1] = 0;
				} else {
					sp68[1] = temp_t8 - 5;
				}
				if ((temp_t8 - 0x19) < 0) {
					sp68[2] = 0;
				} else {
					sp68[2] = temp_t8 - 0x19;
				}
			}
			var_s0++;
		}

		TERRAIN_TILE(sp59, D_8014F899).tileType = sp5C[temp_t9];
		CLEAR_TERRAIN_COLOR_STAMP(sp59, D_8014F899);
		if ((&sp5C[(s32)temp_t9])[-1] & 0x800) {
			TERRAIN_TILE(sp59, D_8014F899).r = (sp68[0] / 4) * 3;
			TERRAIN_TILE(sp59, D_8014F899).b = (sp68[2] / 4) * 3;
			TERRAIN_TILE(sp59, D_8014F899).g = (sp68[1] / 4) * 3;
		} else {
			TERRAIN_TILE(sp59, D_8014F899).r = sp68[0];
			TERRAIN_TILE(sp59, D_8014F899).g = sp68[1];
			TERRAIN_TILE(sp59, D_8014F899).b = sp68[2];
		}

		sp59 = (sp59 + 1) % sTerrainRingSize;
	}

	D_80151DD8.ringX = D_8014F899;
}

/* Scroll ring buffer down: shift 1 tile row downward, compute new row */
void func_800B49A4_C3954(s32 arg0) {
	u8 sp6F;
	u8 var_s0;
	u8 temp_t8;
	u8 sp68[3];
	u8 sp60[5];
	u16 *sp5C;
	u16 temp_t9;
	u8 sp59;
	u8 sp54[3];


	sp5C = (u16 *)D_8014F8A0;
	sTerrainBaseZ++;
	if (GetTerrainRingOrigin(sTerrainBaseZ) == D_80151DD8.mapPosY) {
		return;
	}

	D_8014F89C = D_80151DD8.mapPosX;
	D_8014F89D = D_80151DD8.mapPosY++;
	D_8014F899 = D_80151DD8.ringX;
	D_8014F898 = D_80151DD8.ringY;
	sp59 = D_8014F899;
	D_8014F89D++;

	for (sp6F = 0; sp6F < sTerrainRingSize; sp6F++) {
		temp_t9 = (D_8014F89C + sp6F) + ((D_8014F89D + (sTerrainRingSize - 1)) << 8);

		sp60[0] = (&sp5C[(s32)temp_t9])[-0x100] & 0x3F;
		sp60[1] = (&sp5C[(s32)temp_t9])[-1] & 0x3F;
		sp60[2] = sp5C[temp_t9] & 0x3F;
		sp60[3] = (&sp5C[(s32)temp_t9])[1] & 0x3F;
		sp60[4] = (&sp5C[(s32)temp_t9])[0x100] & 0x3F;

		func_800B1814_C07C4((D_8014F89D + (sTerrainRingSize - 1)), (D_8014F89C + sp6F), sp54);
		func_800B2CF0_C1CA0(sp60, sp54, sp68);

		var_s0 = 0;
		while (var_s0 < 0x40) {
			if (((D_8014F89C + sp6F) == D_8014FD48[(u32)var_s0 * 2]) && ((D_8014F89D + (sTerrainRingSize - 1)) == D_8014FD48[(u32)var_s0 * 2 + 1])) {
				temp_t8 = func_800038E0_44E0() % 60;
				if ((temp_t8 + 0x14) < 0) {
					sp68[0] = 0;
				} else {
					sp68[0] = temp_t8 + 0x14;
				}
				if ((temp_t8 - 5) < 0) {
					sp68[1] = 0;
				} else {
					sp68[1] = temp_t8 - 5;
				}
				if ((temp_t8 - 0x19) < 0) {
					sp68[2] = 0;
				} else {
					sp68[2] = temp_t8 - 0x19;
				}
			}
			var_s0++;
		}

		TERRAIN_TILE(D_8014F898, sp59).tileType = sp5C[temp_t9];
		CLEAR_TERRAIN_COLOR_STAMP(D_8014F898, sp59);
		if ((&sp5C[(s32)temp_t9])[-1] & 0x800) {
			TERRAIN_TILE(D_8014F898, sp59).r = (sp68[0] / 4) * 3;
			TERRAIN_TILE(D_8014F898, sp59).b = (sp68[2] / 4) * 3;
			TERRAIN_TILE(D_8014F898, sp59).g = (sp68[1] / 4) * 3;
		} else {
			TERRAIN_TILE(D_8014F898, sp59).r = sp68[0];
			TERRAIN_TILE(D_8014F898, sp59).g = sp68[1];
			TERRAIN_TILE(D_8014F898, sp59).b = sp68[2];
		}

		sp59 = (sp59 + 1) % sTerrainRingSize;
	}

	D_8014F898 = (D_8014F898 + 1) % sTerrainRingSize;
	D_80151DD8.ringY = D_8014F898;
}

void func_800B4D4C_C3CFC(s32 arg0) {
	u8 sp6F;
	u8 var_s0;
	u8 temp_t8;
	u8 sp68[3];
	u8 sp60[5];
	u16 *sp5C;
	u16 temp_t9;
	u8 sp59;
	u8 sp54[3];


	sp5C = (u16 *)D_8014F8A0;
	sTerrainBaseZ--;
	if (GetTerrainRingOrigin(sTerrainBaseZ) == D_80151DD8.mapPosY) {
		return;
	}

	D_8014F89C = D_80151DD8.mapPosX;
	D_8014F89D = D_80151DD8.mapPosY--;
	D_8014F899 = D_80151DD8.ringX;
	D_8014F898 = D_80151DD8.ringY;
	D_8014F898 = (D_8014F898 + (sTerrainRingSize - 1)) % sTerrainRingSize;
	sp59 = D_8014F899;
	D_8014F89D--;

	for (sp6F = 0; sp6F < sTerrainRingSize; sp6F++) {
		temp_t9 = (D_8014F89C + sp6F) + (D_8014F89D << 8);

		sp60[0] = (&sp5C[(s32)temp_t9])[-0x100] & 0x3F;
		sp60[1] = (&sp5C[(s32)temp_t9])[-1] & 0x3F;
		sp60[2] = sp5C[temp_t9] & 0x3F;
		sp60[3] = (&sp5C[(s32)temp_t9])[1] & 0x3F;
		sp60[4] = (&sp5C[(s32)temp_t9])[0x100] & 0x3F;

		func_800B1814_C07C4(D_8014F89D, (D_8014F89C + sp6F), sp54);
		func_800B2CF0_C1CA0(sp60, sp54, sp68);

		var_s0 = 0;
		while (var_s0 < 0x40) {
			if ((D_8014FD48[(u32)var_s0 * 2] == D_8014F89C + sp6F) && (D_8014FD48[(u32)var_s0 * 2 + 1] == D_8014F89D)) {
				temp_t8 = func_800038E0_44E0() % 60;
				if ((temp_t8 + 0x14) < 0) {
					sp68[0] = 0;
				} else {
					sp68[0] = temp_t8 + 0x14;
				}
				if ((temp_t8 - 5) < 0) {
					sp68[1] = 0;
				} else {
					sp68[1] = temp_t8 - 5;
				}
				if ((temp_t8 - 0x19) < 0) {
					sp68[2] = 0;
				} else {
					sp68[2] = temp_t8 - 0x19;
				}
			}
			var_s0++;
		}

		TERRAIN_TILE(D_8014F898, sp59).tileType = sp5C[temp_t9];
		CLEAR_TERRAIN_COLOR_STAMP(D_8014F898, sp59);
		if ((&sp5C[(s32)temp_t9])[-1] & 0x800) {
			TERRAIN_TILE(D_8014F898, sp59).r = (sp68[0] / 4) * 3;
			TERRAIN_TILE(D_8014F898, sp59).b = (sp68[2] / 4) * 3;
			TERRAIN_TILE(D_8014F898, sp59).g = (sp68[1] / 4) * 3;
		} else {
			TERRAIN_TILE(D_8014F898, sp59).r = sp68[0];
			TERRAIN_TILE(D_8014F898, sp59).g = sp68[1];
			TERRAIN_TILE(D_8014F898, sp59).b = sp68[2];
		}

		sp59 = (sp59 + 1) % sTerrainRingSize;
	}

	D_80151DD8.ringY = D_8014F898;
}

typedef struct TerrainVertexAxis {
	s16 position;
	s16 texture;
	s16 neighborWeight;
	u8 ring, neighbor;
	s8 tile;
	s8 materialTile;
} TerrainVertexAxis;

/* Projection and edge blending depend on one axis at a time. Calculate
 * each position once and share it across the opposite axis. */
static void prepareVertexAxis(TerrainVertexAxis *axis, u8 map, u8 ring, s16 scroll,
                              s16 oddTexture, s16 evenTexture) {
	s32 i, offset, texture;
	s16 position;

	offset = scroll < 0 ? 255 - ((scroll + 1) % 256) : scroll % 256;
	for (i = 0; i < sTerrainPatchSize; i++, map++) {
		position = (map - 128) * 256;
		texture = (map & 1) ? oddTexture : evenTexture;
		axis[i].ring = ring;
		axis[i].neighbor = ring;
		axis[i].neighborWeight = 0;
		if (!sDrawingExtendedTerrain && position > scroll + 0x701) {
			position += offset - 256;
			axis[i].neighbor = ring ? ring - 1 : RETAIL_TERRAIN_RING_SIZE - 1;
			axis[i].neighborWeight = 256 - offset;
			texture = (map & 1) ? offset : 255 - offset;
		} else if (!sDrawingExtendedTerrain && position < scroll - 0x901) {
			position += offset;
			axis[i].neighbor = ring == RETAIL_TERRAIN_RING_SIZE - 1 ? 0 : ring + 1;
			axis[i].neighborWeight = offset;
			texture = (map & 1) ? 255 - offset : offset;
		}
		axis[i].position = position;
		axis[i].texture = texture * 8 + D_8013DADC_14CA8C[0];
		axis[i].tile = position >> 8;
		axis[i].materialTile = position >> 10;
		ring = ring == sTerrainRingSize - 1 ? 0 : ring + 1;
	}
}

typedef struct TerrainVertexSpan {
	u8 begin;
	u8 end;
} TerrainVertexSpan;

static TerrainVertexSpan extendedVertexSpans[TERRAIN_MAX_PATCH];

static u8 terrainWaveAmplitudes[256];

typedef union TerrainVertex {
	Vtx vtx;
	u32 words[4]; /* x and y, z and flag, s and t, rgba */
} TerrainVertex;

/* The visible vertices of the extended terrain, whose edges do not blend like the retail window's. Heights are whole
 * tile heights, so how deep below the water each of the 64 is only has to be worked out once, and the ring's copy of
 * the map gives the surface type. */
static void GenerateExtendedTerrainVertices(TerrainVertex *vertices, const TerrainVertexAxis *cols,
                                            const TerrainVertexAxis *rows, const s16 *waveSin, const s16 *waveCos) {
	s16 waveDepths[64];
	u8 typeAmplitudes[256];
	const TerrainVertexAxis *col;
	const RingEntry *center, *ringEnd;
	const EffectRgb *light;
	const u8 *groups;
	const u8 *materials = &D_8003E460_3F060[(currentLevel - 1) * 12 * 16];
	TerrainVertex *v, *vEnd;
	s32 patchSize = sTerrainPatchSize;
	s32 level = waterLevel;
	s32 heightOffset = D_8015273E * 4;
	s32 i, z, tile, height, depth, amplitude, group, texT, rowWord, begin, end;
	u32 red, green, blue;

	for (i = 0; i < 64; i++) {
		height = i << 5;
		waveDepths[i] = 0;
		if (D_801493CC == 0) {
			if (height < level - 70) {
				waveDepths[i] = (level - height - 70) / 10;
			}
		} else if (height > level + 60) {
			waveDepths[i] = (level - height - 60) / 20;
		}
	}
	for (i = 0; i < 12 * 16; i++) {
		typeAmplitudes[i] = terrainWaveAmplitudes[materials[i]];
	}
	for (z = 0; z < patchSize; z++, rows++) {
		begin = extendedVertexSpans[z].begin;
		end = extendedVertexSpans[z].end;
		if (end <= begin) {
			continue;
		}
		v = &vertices[z * patchSize + begin];
		vEnd = &v[end - begin];
		/* Every vertex of the row is written in full below. */
		CacheCreateLines(v, (end - begin) * sizeof(Vtx));
		col = &cols[begin];
		center = &TERRAIN_EXPANSION->ring[rows->ring][col->ring];
		ringEnd = &TERRAIN_EXPANSION->ring[rows->ring][sTerrainRingSize];
		light = terrainLightsClear ? NULL : &TERRAIN_EXPANSION->light[rows->ring][col->ring];
		groups = &D_8021F250[rows->materialTile * 64];
		group = (groups[col->materialTile] & 15) * 16;
		texT = rows->texture;
		rowWord = rows->position << 16;
		i = begin;
		do {
			tile = center->tileType;
			height = (tile & 63) << 5;
			depth = waveDepths[tile & 63];
			if (depth) {
				height = (height * 32768 - depth * waveCos[i]) / 32768;
			}
			v->words[0] = (col->position << 16) | ((height + heightOffset) & 0xFFFF);
			v->words[1] = rowWord;
			if ((col->tile & 3) == 0) {
				group = (groups[col->materialTile] & 15) * 16;
			}
			amplitude = tile & 0x8000 ? 0 : typeAmplitudes[((tile >> 6) & 15) | group];
			if (amplitude) {
				v->vtx.v.tc[0] = (s16)((col->texture * 32768 - amplitude * waveCos[i]) / 32768);
				v->vtx.v.tc[1] = (s16)((texT * 32768 - amplitude * waveSin[i]) / 32768);
			} else {
				v->words[2] = (col->texture << 16) | (texT & 0xFFFF);
			}
			red = center->r;
			green = center->g;
			blue = center->b;
			if (light != NULL) {
				if (light->r) {
					red += light->r;
					green += light->g;
					blue += light->b;
					if (red > 255) red = 255;
					if (green > 255) green = 255;
					if (blue > 255) blue = 255;
				}
				light++;
			}
			v->words[3] = (red << 24) | (green << 16) | (blue << 8) | 255;
			i++;
			col++;
			v++;
			center++;
			if (center == ringEnd) {
				center = TERRAIN_EXPANSION->ring[rows->ring];
				if (light != NULL) {
					light = TERRAIN_EXPANSION->light[rows->ring];
				}
			}
		} while (v != vEnd);
	}
}

/* Build the terrain vertex patch from the active tile ring. */
void GenerateTerrainVertexRing(Vtx **output, s32 scratch) {
	TerrainVertexAxis cols[TERRAIN_MAX_PATCH], rows[TERRAIN_MAX_PATCH];
	/* The waves' sine and cosine in Q15 (the value divided by 32768). Products with them are
	 * exact in integers, as they were in double precision, and division truncates the same way. */
	s16 waveSin[TERRAIN_MAX_PATCH], waveCos[TERRAIN_MAX_PATCH];
	s32 waveStart;
	s32 x, z, amplitude, distance, weight, rowWeight;
	s32 red, green, blue;
	s32 pair;
	u8 material;
	s32 terrainGroup;
	u16 tileType;
	s16 height, texT;
	RingEntry *ringRow, *rowNeighbor, *center;
	const D_801FEA30_Row *heightRow;
	const u8 *materials = &D_8003E460_3F060[(currentLevel - 1) * 12 * 16];
	const u8 *groups;
	EffectRgb *lights;
	TerrainVertexAxis *col, *row;
	Vtx *vertices = *output;
	Vtx *v;
	/* Loop invariants the vertex stores would otherwise make the compiler reload. */
	s32 patchSize = sTerrainPatchSize;
	s32 level = waterLevel;
	s32 raised = D_801493CC;
	s32 heightOffset = D_8015273E * 4;

	D_8014F899 = D_80151DD8.ringX;
	D_8014F898 = D_80151DD8.ringY;
	D_8014F89C = D_80151DD8.mapPosX;
	D_8014F89D = D_80151DD8.mapPosY;
	/* Only these materials animate. Set their level-dependent amplitudes once per patch. */
	terrainWaveAmplitudes[0x10] = currentLevel == LEVEL_COMET ? 40 : 30;
	terrainWaveAmplitudes[0x14] = currentLevel == LEVEL_COMET ? 40 : 0;
	terrainWaveAmplitudes[0x15] = currentLevel == LEVEL_JAVA ? 80 : 0;
	prepareVertexAxis(cols, D_8014F89C, D_8014F899, loadWindowCenterX, D_8013DACC_14CA7C[0], D_8013DAD4_14CA84[0]);
	prepareVertexAxis(rows, D_8014F89D, D_8014F898, loadWindowCenterZ, D_8013DAD0_14CA80[0], D_8013DAD8_14CA88[0]);
	waveStart = sDrawingExtendedTerrain ? D_8014F89C - 0x77 : loadWindowCenterX >> 8;
	for (x = 0; x < patchSize; x++) {
		pair = sinsCoss(D_80052A8C * 900U + (waveStart + x) * 0x58AC);
		waveSin[x] = SINCOS_SIN(pair);
		waveCos[x] = SINCOS_COS(pair);
	}
	*output = &vertices[patchSize * patchSize];
	if (sDrawingExtendedTerrain) {
		GenerateExtendedTerrainVertices((TerrainVertex *)vertices, cols, rows, waveSin, waveCos);
		return;
	}
	for (z = 0, row = rows; z < patchSize; z++, row++) {
		ringRow = &TERRAIN_TILE(row->ring, 0);
		lights = terrainLightsClear ? NULL : &TERRAIN_LIGHT(row->ring, 0);
		groups = &D_8021F250[row->materialTile * 64];
		heightRow = &terrainHeightmap[row->tile];
		rowWeight = row->neighborWeight;
		rowNeighbor = &TERRAIN_TILE(row->neighbor, 0);
		texT = row->texture;
		v = &vertices[z * patchSize];
		/* Every vertex of the row is written in full below. */
		CacheCreateLines(v, patchSize * sizeof(Vtx));
		for (x = 0, col = cols; x < patchSize; x++, col++, v++) {
			center = &ringRow[col->ring];
			height = (center->tileType & 63) << 5;
			weight = col->neighborWeight;
			if (weight) {
				height = ((256 - weight) * height + weight * ((ringRow[col->neighbor].tileType & 63) << 5)) / 256;
			}
			if (rowWeight) {
				height = ((256 - rowWeight) * height + rowWeight *
				          ((rowNeighbor[col->ring].tileType & 63) << 5)) / 256;
			}
			if (raised == 0 && height < level - 70) {
				distance = (s16)((level - height - 70) / 10);
				height = (height * 32768 - distance * waveCos[x]) / 32768;
			} else if (raised && height > level + 60) {
				distance = (s16)((level - height - 60) / 20);
				height = (height * 32768 - distance * waveCos[x]) / 32768;
			}
			/* GetTerrainSurfaceType(col->position, row->position), without the call. */
			tileType = heightRow->col[col->tile];
			terrainGroup = groups[col->materialTile] & 15;
			material = tileType & 0x8000 ? 0 : materials[((tileType >> 6) & 15) | (terrainGroup * 16)];
			amplitude = terrainWaveAmplitudes[material];
			v->v.ob[0] = col->position;
			v->v.ob[1] = height + heightOffset;
			v->v.ob[2] = row->position;
			v->v.flag = 0;
			if (amplitude) {
				v->v.tc[0] = (s16)((col->texture * 32768 - amplitude * waveCos[x]) / 32768);
				v->v.tc[1] = (s16)((texT * 32768 - amplitude * waveSin[x]) / 32768);
			} else {
				v->v.tc[0] = col->texture;
				v->v.tc[1] = texT;
			}
			red = center->r;
			green = center->g;
			blue = center->b;
			if (lights != NULL && lights[col->ring].r) {
				red += lights[col->ring].r;
				green += lights[col->ring].g;
				blue += lights[col->ring].b;
				if (red > 255) red = 255;
				if (green > 255) green = 255;
				if (blue > 255) blue = 255;
			}
			v->v.cn[0] = red;
			v->v.cn[1] = green;
			v->v.cn[2] = blue;
			v->v.cn[3] = 255;
		}
	}
}

TerrainVisibilityGrid terrainVisibilityGrid;

/* Grid positions depend only on the two scroll offsets and the map origin.
 * Rectangle visibility depends only on those positions and the camera. */
typedef struct TerrainConePlanes {
	s16 yaw;
	u16 cone;
	s16 leftX, leftZ, rightX, rightZ;
} TerrainConePlanes;

static TerrainConePlanes terrainConePlanes;

/* Q15 margins for the sine and atan table errors. The wide terrain tests
 * allow both deltas up to 32767, while the object test limits each to 8192. */
#define TERRAIN_WIDE_CONE_MARGIN (1 << 22)
#define OBJECT_CONE_MARGIN (1 << 21)

/* The camera values the terrain rectangle tests read, captured once per terrain draw.
 * IsRectangleVisibleFromCamera and IsPointInsideCameraCone reload them from scattered
 * globals on every call, and the vertex data streaming through the cache between tests
 * keeps evicting those lines. None of them change while the terrain is drawn. */
typedef struct TerrainCamera {
	s16 eyeX;
	s16 eyeZ;
	s16 yaw;       /* 0x4000 - cameraViewYaw, the yaw IsRectangleVisibleFromCamera passes on */
	s16 usePlanes; /* the cone is in (0, 0x8000], so IsPointInsideCameraCone's plane test applies */
	s16 leftX, leftZ, rightX, rightZ;
} TerrainCamera;

static TerrainCamera terrainCamera;

void prepareTerrainVisibility(void) {
	TerrainVisibilityGrid *grid = &terrainVisibilityGrid;
	s16 eyeX = D_80052B2C->unk0;
	s16 eyeZ = D_80052B2C->unk8;

	if (grid->eyeX != eyeX || grid->eyeZ != eyeZ || grid->yaw != cameraViewYaw ||
	    grid->cone != cullConeAngle || grid->scrollX != loadWindowCenterX ||
	    grid->scrollZ != loadWindowCenterZ || grid->mapX != D_80151DD8.mapPosX ||
	    grid->mapZ != D_80151DD8.mapPosY || grid->ringSize != sTerrainRingSize) {
		if (sDrawingExtendedTerrain) {
			ZeroLargeBuffer(grid->patches, ((sTerrainPatchSize + 5) / 4) * sizeof(grid->patches[0]));
		} else {
			bzero(grid->patches, 5 * sizeof(grid->patches[0]));
		}
		grid->ringSize = sTerrainRingSize;
		grid->eyeX = eyeX;
		grid->eyeZ = eyeZ;
		grid->yaw = cameraViewYaw;
		grid->cone = cullConeAngle;
		grid->scrollX = loadWindowCenterX;
		grid->scrollZ = loadWindowCenterZ;
		grid->mapX = D_80151DD8.mapPosX;
		grid->mapZ = D_80151DD8.mapPosY;
	}

	terrainCamera.eyeX = eyeX;
	terrainCamera.eyeZ = eyeZ;
	terrainCamera.yaw = 0x4000 - cameraViewYaw;
	terrainCamera.usePlanes = cullConeAngle > 0 && cullConeAngle <= 0x8000;
	if (terrainCamera.usePlanes) {
		/* The same values IsPointInsideCameraCone caches for this yaw and cone. */
		s32 halfCone = cullConeAngle >> 1;
		terrainConePlanes.yaw = terrainCamera.yaw;
		terrainConePlanes.cone = cullConeAngle;
		terrainConePlanes.leftX = terrainCamera.leftX = coss(terrainCamera.yaw - halfCone);
		terrainConePlanes.leftZ = terrainCamera.leftZ = sins(terrainCamera.yaw - halfCone);
		terrainConePlanes.rightX = terrainCamera.rightX = coss(terrainCamera.yaw + halfCone);
		terrainConePlanes.rightZ = terrainCamera.rightZ = sins(terrainCamera.yaw + halfCone);
	}
}

/* IsPointInsideCameraCone(x, z, eyeX, eyeZ, yaw) for the retail terrain, with the camera
 * values from terrainCamera. Points it cannot classify exactly go to the original. */
static s32 terrainPointVisible(s16 x, s16 z) {
	s32 dx = x - terrainCamera.eyeX;
	s32 dz = z - terrainCamera.eyeZ;

	if (terrainCamera.usePlanes && (u32)(dx + 4500) <= 9000 && (u32)(dz + 4500) <= 9000) {
		s32 left, right;

		if (dx * dx + dz * dz >= 4500 * 4500) {
			return 0;
		}
		left = terrainCamera.leftX * dz - terrainCamera.leftZ * dx;
		right = terrainCamera.rightZ * dx - terrainCamera.rightX * dz;
		if (left < -(1 << 20) || right < -(1 << 20)) {
			return 0;
		}
		if (left > (1 << 20) && right > (1 << 20)) {
			return 1;
		}
	}
	return IsPointInsideCameraCone(x, z, terrainCamera.eyeX, terrainCamera.eyeZ, terrainCamera.yaw);
}

/* IsRectangleVisibleFromCamera(x, z, size, size) for the retail terrain. */
static s32 terrainRectVisible(s16 x, s16 z, u16 size) {
	s32 diff;

	if (cullDisabled != 0 || cullConeAngle == -0x8000U) {
		return 1;
	}
	D_8014F854 = 1;
	diff = terrainCamera.eyeX - x - (size / 2);
	if ((diff >= 0 ? diff : -diff) < size) {
		diff = terrainCamera.eyeZ - z - (size / 2);
		if ((diff >= 0 ? diff : -diff) < size) {
			return 1;
		}
	}
	D_8014F854 =
		terrainPointVisible(x + (size >> 1), z + (size >> 1)) ||
		terrainPointVisible(x, z) ||
		terrainPointVisible(x + size, z) ||
		terrainPointVisible(x, z + size) ||
		terrainPointVisible(x + size, z + size);
	return D_8014F854;
}

static s32 visibleTerrainRect(u8 *slot, s16 x, s16 z, u16 size) {
	s32 visible;

	if (cullDisabled != 0) {
		return 1;
	}
	if (slot == NULL) {
		return sDrawingExtendedTerrain ? IsRectangleVisibleFromCamera(x, z, size, size) : terrainRectVisible(x, z, size);
	}
	if (*slot) {
		D_8014F854 = *slot - 1;
		return D_8014F854;
	}
	visible = sDrawingExtendedTerrain ? IsRectangleVisibleFromCamera(x, z, size, size) : terrainRectVisible(x, z, size);
	*slot = visible + 1;
	return visible;
}


/* Shared plane bounds for squares of one size during an extended terrain draw. */
typedef struct TerrainTileCone {
	s32 valid;
	s32 eyeX, eyeZ;
	s32 leftX, leftZ, rightX, rightZ;
	s32 leftMin, leftMax, rightMin, rightMax;
} TerrainTileCone;

static void prepareTerrainTileCone(TerrainTileCone *cone, s32 size) {
	s32 a, b;

	cone->valid = sDrawingExtendedTerrain && cullDisabled == 0 && cullConeAngle > 0 && cullConeAngle <= 0x8000 &&
		terrainConePlanes.yaw == (s16)(0x4000 - cameraViewYaw) && terrainConePlanes.cone == cullConeAngle;
	if (!cone->valid) {
		return;
	}
	cone->eyeX = D_80052B2C->unk0;
	cone->eyeZ = D_80052B2C->unk8;
	cone->leftX = -terrainConePlanes.leftZ;
	cone->leftZ = terrainConePlanes.leftX;
	cone->rightX = terrainConePlanes.rightZ;
	cone->rightZ = -terrainConePlanes.rightX;
	a = cone->leftX * size;
	b = cone->leftZ * size;
	cone->leftMax = (a > 0 ? a : 0) + (b > 0 ? b : 0);
	cone->leftMin = (a < 0 ? a : 0) + (b < 0 ? b : 0);
	a = cone->rightX * size;
	b = cone->rightZ * size;
	cone->rightMax = (a > 0 ? a : 0) + (b > 0 ? b : 0);
	cone->rightMin = (a < 0 ? a : 0) + (b < 0 ? b : 0);
}

/* visibleTerrainRect(slot, x, z, 256) for extended terrain. Tiles wholly inside or outside the
 * cone are decided here with IsRectangleVisibleFromCamera's own arithmetic; the rest go to it. */
static s32 extendedTileVisible(const TerrainTileCone *cone, u8 *slot, s16 x, s16 z) {
	s32 visible, diff, dx, dz, left, right;

	if (*slot) {
		D_8014F854 = *slot - 1;
		return D_8014F854;
	}
	dx = x - cone->eyeX;
	dz = z - cone->eyeZ;
	diff = -dx - 128;
	if ((diff >= 0 ? diff : -diff) < 256) {
		diff = -dz - 128;
		if ((diff >= 0 ? diff : -diff) < 256) {
			/* The camera is over the tile. */
			D_8014F854 = 1;
			*slot = 2;
			return 1;
		}
	}
	if (x + 256 <= 32767 && z + 256 <= 32767 && dx >= -32767 && dz >= -32767 && dx + 256 <= 32767 && dz + 256 <= 32767) {
		left = cone->leftX * dx + cone->leftZ * dz;
		right = cone->rightX * dx + cone->rightZ * dz;
		if (left + cone->leftMax < -TERRAIN_WIDE_CONE_MARGIN || right + cone->rightMax < -TERRAIN_WIDE_CONE_MARGIN) {
			D_8014F854 = 0;
			*slot = 1;
			return 0;
		}
		if (left + cone->leftMin > TERRAIN_WIDE_CONE_MARGIN && right + cone->rightMin > TERRAIN_WIDE_CONE_MARGIN) {
			D_8014F854 = 1;
			*slot = 2;
			return 1;
		}
		/* On the edge, as in CollectTerrainTileRegion. */
		D_8014F854 = 1;
		*slot = 2;
		return 1;
	}
	visible = IsRectangleVisibleFromCamera(x, z, 256, 256);
	*slot = visible + 1;
	return visible;
}

/* Queue the visible tiles of a block, in the original traversal order. */
static void CollectTerrainTileRegion(TerrainDrawQueue *queue, Vtx *vertices, s32 firstVertex,
                                     s32 width, s32 height, u16 firstTile, u8 palette, u8 *visibility,
                                     const TerrainTileCone *cone, s32 coarse) {
	s32 x, y, vertex, index, left, right, isPlain, dx, dz;
	s32 visible = -1;
	s32 patchSize = sTerrainPatchSize;
	s32 visibilityMode = width == 4 && height == 4 ? (u8)D_8014F854 : D_8014F854;
	s32 testTiles = !coarse && visibilityMode == 1;
	u16 leadingCorner = width == 4 && height == 3 ? TERRAIN_TILE_TOP_LEFT_FIRST : 0;
	s32 tile, flags;
	s32 tileStep = coarse ? 2 : 1;
	s32 firstQuarter = (firstTile >> 8 & 2) + (firstTile >> 1 & 1); /* of a coarse block */
	const u16 *map = (const u16 *)D_8014F8A0 + firstTile;
	const u16 *mapEnd;
	Vtx *v = &vertices[firstVertex];
	TerrainDrawTile *tiles = queue->tiles;
	TerrainDrawTile *entry;
	TerrainTextureBatch *batches = queue->batches[palette];
	TerrainTextureBatch *batch;
	u8 *slot;

	index = queue->tileCount;
	entry = &tiles[index];
	if (!testTiles && !coarse) {
		/* Most blocks are wholly visible, so queue their tiles without the tests. */
		for (y = 0; y < height; y++) {
			vertex = firstVertex;
			mapEnd = &map[width];
			do {
				tile = *map++;
				flags = (tile & TERRAIN_TILE_STATE_MASK) | leadingCorner;
				if ((tile & 0x8000) && queue->roadCount < queue->roadLimit) {
					batch = &queue->batches[(tile >> 10) & 1][(tile >> 7) & 7];
					flags |= TERRAIN_TILE_TOP_LEFT_FIRST;
					queue->roadCount++;
				} else {
					batch = &batches[(tile >> 7) & 7];
				}
				index++;
				entry++;
				entry->vertex = vertex++;
				entry->flags = flags;
				entry->next = 0;
				if (batch->first) {
					tiles[batch->last].next = index;
				} else {
					batch->first = index;
				}
				batch->last = index;
			} while (map != mapEnd);
			map += 256 - width;
			firstVertex += patchSize;
		}
		queue->tileCount = index;
		return;
	}
	isPlain = 0;
	if (testTiles && cone->valid) {
		/* extendedTileVisible's checks for the whole block: nowhere near the camera's tile or the limits
		 * of its arithmetic. */
		dx = v->v.ob[0] - cone->eyeX;
		dz = v->v.ob[2] - cone->eyeZ;
		isPlain = (dx >= 128 || dx + (width - 1) * 256 <= -384 || dz >= 128 || dz + (height - 1) * 256 <= -384) &&
			v->v.ob[0] + width * 256 <= 32767 && v->v.ob[2] + height * 256 <= 32767 &&
			dx >= -32767 && dz >= -32767 && dx + width * 256 <= 32767 && dz + height * 256 <= 32767;
	}
	for (y = 0; y < height; y += tileStep) {
		vertex = firstVertex;
		slot = &visibility[1 + y * 4];
		if (isPlain) {
			left = cone->leftX * dx + cone->leftZ * dz;
			right = cone->rightX * dx + cone->rightZ * dz;
		}
		for (x = 0; x < width; x += tileStep, vertex += tileStep) {
			if (testTiles) {
				if (isPlain) {
					if (*slot) {
						visible = *slot - 1;
					} else if (left + cone->leftMax < -TERRAIN_WIDE_CONE_MARGIN ||
						right + cone->rightMax < -TERRAIN_WIDE_CONE_MARGIN) {
						visible = 0;
						*slot = 1;
					} else if (left + cone->leftMin > TERRAIN_WIDE_CONE_MARGIN &&
						right + cone->rightMin > TERRAIN_WIDE_CONE_MARGIN) {
						visible = 1;
						*slot = 2;
					} else {
						/* On the edge of the cone, which is wider than the screen. Drawing the tile is cheaper
						 * than finding out whether it has a corner inside. */
						visible = 1;
						*slot = 2;
					}
					left += cone->leftX << 8;
					right += cone->rightX << 8;
				} else if (cone->valid) {
					visible = extendedTileVisible(cone, slot, v[x].v.ob[0], v[x].v.ob[2]);
				} else {
					visible = visibleTerrainRect(slot, v[x].v.ob[0], v[x].v.ob[2], 256);
				}
				slot++;
				if (!visible) {
					continue;
				}
			}

			tile = map[x];
			flags = (tile & TERRAIN_TILE_STATE_MASK) | leadingCorner;
			if (coarse) {
				flags |= TERRAIN_TILE_COARSE | (firstQuarter + y + x / 2);
			}
			batch = &batches[(tile >> 7) & 7];
			if ((tile & 0x8000) && queue->roadCount < queue->roadLimit) {
				batch = &queue->batches[(tile >> 10) & 1][(tile >> 7) & 7];
				flags |= TERRAIN_TILE_TOP_LEFT_FIRST;
				queue->roadCount++;
			}
			index++;
			entry++;
			entry->vertex = vertex;
			entry->flags = flags;
			entry->next = 0;
			if (batch->first) {
				tiles[batch->last].next = index;
			} else {
				batch->first = index;
			}
			batch->last = index;
		}
		map += tileStep * 256;
		v += tileStep * patchSize;
		firstVertex += tileStep * patchSize;
		dz += 256;
	}
	queue->tileCount = index;
	if (visible >= 0) {
		D_8014F854 = visible;
	}
}

#define TERRAIN_VERTEX_BATCH_LIMIT (G_MAX_VERTS / 2 - 1)

static void DrawCoarseTerrainQuad(Vtx *vertices, s32 quadrant) {
	/* Fan from the inner corner. Keep both edge midpoints on the block boundary
	 * so the block can meet either full-detail or coarse neighbors. */
	static const u8 fan[4][6] = {
		{ 8, 2, 1, 0, 3, 6 },
		{ 6, 8, 5, 2, 1, 0 },
		{ 2, 0, 3, 6, 7, 8 },
		{ 0, 6, 7, 8, 5, 2 },
	};
	const u8 *indices = fan[quadrant];
	s32 s[3], t[3];
	s32 i, index;

	gSPVertex(displayListCursor++, vertices, 3, 0);
	gSPVertex(displayListCursor++, &vertices[sTerrainPatchSize], 3, 3);
	gSPVertex(displayListCursor++, &vertices[2 * sTerrainPatchSize], 3, 6);
	/* The fine grid alternates UVs, so the original endpoints two tiles
	 * apart have equal coordinates. Stretch the first tile's UVs instead. */
	s[0] = vertices[0].v.tc[0];
	s[2] = vertices[1].v.tc[0];
	t[0] = vertices[0].v.tc[1];
	t[2] = vertices[sTerrainPatchSize].v.tc[1];
	s[1] = (s[0] + s[2]) / 2;
	t[1] = (t[0] + t[2]) / 2;
	for (i = 0; i < 6; i++) {
		index = indices[i];
		/* ModifyVertex takes coordinates after the 0x8000 texture scale. */
		gSPModifyVertex(displayListCursor++, index, G_MWO_POINT_ST,
		                ((u32)(u16)(s[index % 3] >> 1) << 16) | (u16)(t[index / 3] >> 1));
	}
	gSP2Triangles(displayListCursor++, indices[0], indices[1], indices[2], 0,
	              indices[0], indices[2], indices[3], 0);
	gSP2Triangles(displayListCursor++, indices[0], indices[3], indices[4], 0,
	              indices[0], indices[4], indices[5], 0);
}

/* The indices of vertices i, i, i of one triangle in a display list command. */
#define TERRAIN_TRIANGLE_STEP 0x020202
/* A strip's second row of vertices goes to a fixed place in the vertex cache, so that its triangles don't depend on
 * how long the strip is. */
#define TERRAIN_SECOND_ROW (G_MAX_VERTS / 2)

/* A texture holds two tile images, and each can be mirrored in s and t. All terrain textures have the same layout, so
 * the eight ways to use one stay set in the eight tile descriptors and the triangles only have to select one. */
#define TERRAIN_TILE_DESCRIPTOR(state) ((state) >> 6 & 1 | (state) >> 12 & 6)

static Gfx *SetTerrainTileDescriptor(Gfx *gfx, s32 tile) {
	gDPSetTile(gfx, G_IM_FMT_CI, G_IM_SIZ_8b, 4, (tile & 1) * 128, tile, 0,
	           (tile & 2) ? G_TX_MIRROR : 0, 5, G_TX_NOLOD, (tile & 4) ? G_TX_MIRROR : 0, 5, G_TX_NOLOD);
	gfx++;
	gDPSetTileSize(gfx, tile, 0, 0, 31 << G_TEXTURE_IMAGE_FRAC, 63 << G_TEXTURE_IMAGE_FRAC);
	return gfx + 1;
}

#define TERRAIN_BATCHES (TERRAIN_PALETTE_COUNT * TERRAIN_TEXTURES_PER_PALETTE)

/* List the batches that have tiles, by their first tile but with each palette's together. Tiles are queued from near to
 * far, so this draws what is in front first and the RDP does not write the pixels behind it. */
static s32 SortTerrainTextureBatches(const TerrainTextureBatch *batches, u8 order[TERRAIN_BATCHES]) {
	s32 keys[TERRAIN_BATCHES];
	s32 count = 0;
	s32 palette, texture, first, key, i;

	for (palette = 0; palette < TERRAIN_BATCHES; palette += TERRAIN_TEXTURES_PER_PALETTE) {
		first = 0x7FFF;
		for (texture = palette; texture < palette + TERRAIN_TEXTURES_PER_PALETTE; texture++) {
			key = batches[texture].first;
			if (key != 0 && key < first) {
				first = key;
			}
		}
		if (first == 0x7FFF) {
			continue;
		}
		for (texture = palette; texture < palette + TERRAIN_TEXTURES_PER_PALETTE; texture++) {
			key = batches[texture].first;
			if (key == 0) {
				continue;
			}
			key += first << 16;
			for (i = count++; i > 0 && keys[i - 1] > key; i--) {
				keys[i] = keys[i - 1];
				order[i] = order[i - 1];
			}
			keys[i] = key;
			order[i] = texture;
		}
	}
	return count;
}

/* The display list is written in full, so its cache lines are created just ahead of the cursor instead of being
 * read from memory. Less than TERRAIN_LIST_MARGIN bytes of commands may be written between two uses, whose
 * lines are then all created. The last ones reach at most TERRAIN_LIST_MARGIN + TERRAIN_LIST_STEP bytes past
 * the end, into the unused part of the list. */
#define TERRAIN_LIST_MARGIN 136
#define TERRAIN_LIST_STEP 256
#define CREATE_TERRAIN_LIST_LINES(gfx, created) \
	if ((s32)(created) - (s32)(gfx) < TERRAIN_LIST_MARGIN) { \
		CacheCreateLines((void *)(created), TERRAIN_LIST_STEP); \
		(created) += TERRAIN_LIST_STEP; \
	}

void DrawTerrainTextureBatches(TerrainDrawQueue *queue, Vtx *vertices) {
	TerrainDrawTile *tiles = queue->tiles;
	TerrainDrawTile *tile, *nextTile;
	TerrainTextureBatch *batches = &queue->batches[0][0];
	u8 order[TERRAIN_BATCHES];
	s32 texture, index, batchCount;
	s32 vertex, count, triangles, state, more;
	s32 tileState = -1;
	s32 loadTileSet = 0;
	s32 loadedPalette = -1;
	s32 i;
	s32 patchSize = sTerrainPatchSize;
	/* Commands that only a few bits change in are made once, here. */
	Gfx selectTile, topRightFirst, topLeftFirst, snake;
	Gfx *gfx = displayListCursor;
	Gfx *load;
	u32 created = ((u32)gfx + 15) & ~15; /* end of the list's created cache lines */

	CREATE_TERRAIN_LIST_LINES(gfx, created);
	gDPTileSync(gfx++);
	for (i = 0; i < G_TX_LOADTILE; i++) {
		gfx = SetTerrainTileDescriptor(gfx, i);
	}
	gSPTexture(&selectTile, 0x8000, 0x8000, 0, 0, G_ON);
	gSP2Triangles(&topRightFirst, 1, 0, TERRAIN_SECOND_ROW, 0, 1, TERRAIN_SECOND_ROW, TERRAIN_SECOND_ROW + 1, 0);
	gSP2Triangles(&topLeftFirst, 0, TERRAIN_SECOND_ROW, 1, 0, 1, TERRAIN_SECOND_ROW, TERRAIN_SECOND_ROW + 1, 0);
	/* The four triangles of two adjacent tiles fit in one command.
	 * Terrain uses smooth shading, so cyclic vertex rotations preserve interpolation.
	 */
	gSPTriSnake(&snake, 0, TERRAIN_SECOND_ROW, 1,
	            TERRAIN_SECOND_ROW + 1, G_SNAKE_RIGHT,
	            2, G_SNAKE_LEFT,
	            (TERRAIN_SECOND_ROW + 2) | G_SNAKE_LAST, G_SNAKE_RIGHT,
	            0, 0);
	batchCount = SortTerrainTextureBatches(batches, order);
	for (i = 0; i < batchCount; i++) {
		texture = order[i];
		index = batches[texture].first;
		CREATE_TERRAIN_LIST_LINES(gfx, created);
		if (loadedPalette != texture / TERRAIN_TEXTURES_PER_PALETTE) {
			loadedPalette = texture / TERRAIN_TEXTURES_PER_PALETTE;
			gDPLoadTLUT_pal256(gfx++, K0_TO_PHYS(&terrainCMAP[loadedPalette * 512]));
		}
		/* gDPLoadTextureBlock without its render tile. Loading uses the last descriptor. */
		if (loadTileSet) {
			gDPTileSync(gfx++);
			loadTileSet = 0;
			if (tileState == TERRAIN_TILE_STATE_MASK) {
				tileState = -1;
			}
		}
		gDPSetTextureImage(gfx++, G_IM_FMT_CI, G_IM_SIZ_8b_LOAD_BLOCK, 1, K0_TO_PHYS(&terrainTextures[texture * 2048]));
		gDPSetTile(gfx++, G_IM_FMT_CI, G_IM_SIZ_8b_LOAD_BLOCK, 0, 0, G_TX_LOADTILE, 0, G_TX_WRAP, G_TX_NOMASK,
		           G_TX_NOLOD, G_TX_WRAP, G_TX_NOMASK, G_TX_NOLOD);
		gDPLoadSync(gfx++);
		gDPLoadBlock(gfx++, G_TX_LOADTILE, 0, 0, ((32 * 64 + G_IM_SIZ_8b_INCR) >> G_IM_SIZ_8b_SHIFT) - 1,
		             CALC_DXT(32, G_IM_SIZ_8b_BYTES));
		gDPPipeSync(gfx++);
		tile = &tiles[index];
		do {
			vertex = tile->vertex;
			if (tile->flags & TERRAIN_TILE_COARSE) {
				CREATE_TERRAIN_LIST_LINES(gfx, created);
				state = tile->flags & TERRAIN_TILE_STATE_MASK;
				if (state != tileState) {
					if (state == TERRAIN_TILE_STATE_MASK && !loadTileSet) {
						gfx = SetTerrainTileDescriptor(gfx, G_TX_LOADTILE);
						loadTileSet = 1;
					}
					gfx->words.w0 = selectTile.words.w0 | TERRAIN_TILE_DESCRIPTOR(state) << 8;
					gfx->words.w1 = selectTile.words.w1;
					gfx++;
					tileState = state;
				}
				displayListCursor = gfx;
				DrawCoarseTerrainQuad(&vertices[vertex], tile->flags & 3);
				gfx = displayListCursor;
				index = tile->next;
				tile = &tiles[index];
				continue;
			}
			/* A strip loads two rows, with one extra vertex at each row's end. How many is known at its end. */
			load = gfx;
			gfx += 2;
			count = 0;
			triangles = 0;
			do {
				CREATE_TERRAIN_LIST_LINES(gfx, created);
				state = tile->flags & TERRAIN_TILE_STATE_MASK;
				if (state != tileState) {
					if (state == TERRAIN_TILE_STATE_MASK && !loadTileSet) {
						gfx = SetTerrainTileDescriptor(gfx, G_TX_LOADTILE);
						loadTileSet = 1;
					}
					gfx->words.w0 = selectTile.words.w0 | TERRAIN_TILE_DESCRIPTOR(state) << 8;
					gfx->words.w1 = selectTile.words.w1;
					gfx++;
					tileState = state;
				}
				count++;
				index = tile->next;
				nextTile = &tiles[index];
				more = index && nextTile->vertex == vertex + count && count < TERRAIN_VERTEX_BATCH_LIMIT &&
					!(nextTile->flags & TERRAIN_TILE_COARSE);
				if (more && (nextTile->flags & TERRAIN_TILE_STATE_MASK) == state) {
					gfx->words.w0 = snake.words.w0 + triangles;
					gfx->words.w1 = snake.words.w1 + (triangles << 8);
					triangles += 2 * TERRAIN_TRIANGLE_STEP;
					count++;
					index = nextTile->next;
					nextTile = &tiles[index];
					more = index && nextTile->vertex == vertex + count && count < TERRAIN_VERTEX_BATCH_LIMIT &&
						!(nextTile->flags & TERRAIN_TILE_COARSE);
				} else {
					if (tile->flags & TERRAIN_TILE_TOP_LEFT_FIRST) {
						gfx->words.w0 = topLeftFirst.words.w0 + triangles;
						gfx->words.w1 = topLeftFirst.words.w1 + triangles;
					} else {
						gfx->words.w0 = topRightFirst.words.w0 + triangles;
						gfx->words.w1 = topRightFirst.words.w1 + triangles;
					}
					triangles += TERRAIN_TRIANGLE_STEP;
				}
				gfx++;
				tile = nextTile;
			} while (more);
			gSPVertex(load, &vertices[vertex], count + 1, 0);
			gSPVertex(load + 1, &vertices[vertex + patchSize], count + 1, TERRAIN_SECOND_ROW);
		} while (index);
	}
	gSPTexture(gfx++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
	displayListCursor = gfx;
}

// Get height of terrain at given position
// US func_800B84D0_C7480
s32 GetTerrainHeightFixed(s16 xPosition, s16 zPosition)
{
	u32 xPosInTile;
	u32 zPosInTile;
	s32 var_t0;
	s32 var_t1;
	s32 var_t2;

	xPosInTile = xPosition & 0xFF;
	zPosInTile = zPosition & 0xFF;
	var_t0 = 0;
	var_t1 = 0;
	var_t2 = 0;
	if ((xPosInTile + zPosInTile) < 0x100U)
	{
		var_t0 = terrainHeightmap[zPosition >> 8].col[xPosition >> 8] & 0x3F;
		var_t1 = ((&terrainHeightmap[zPosition >> 8].col[xPosition >> 8])[1] & 0x3F) - var_t0;
		var_t2 = ((&terrainHeightmap[zPosition >> 8])[1].col[xPosition >> 8] & 0x3F) - var_t0;
	}
	else
	{
		xPosInTile = 0x100 - xPosInTile;
		zPosInTile = 0x100 - zPosInTile;
		var_t0 = (&terrainHeightmap[zPosition >> 8])[1].col[(xPosition >> 8) + 1] & 0x3F;
		var_t1 = ((&terrainHeightmap[zPosition >> 8])[1].col[xPosition >> 8] & 0x3F) - var_t0;
		var_t2 = ((&terrainHeightmap[zPosition >> 8].col[xPosition >> 8])[1] & 0x3F) - var_t0;
	}
	return (((var_t0 << 8) + (var_t1 * xPosInTile)) + (var_t2 * zPosInTile)) << 5;
}

/* Legacy callers prepare two additional words; terrain height ignores them. */
#pragma weak GetTerrainHeightFixed_4Args = GetTerrainHeightFixed

/* Get terrain height with random variation (roughness) */
s32 func_800B85CC_C757C(s16 arg0, s16 arg1) {
	Unk8003E290Entry *sp1C;

	sp1C = &D_8003E290_3EE90[GetTerrainSurfaceType(arg0, arg1)];
	return GetTerrainHeightFixed(arg0, arg1) +
		   (s32)((s32)((arg0 >> (((s32)(arg1 >> 4) << 16) + 4)) * 0x41C64E6D + 0x3039) >> 16) % sp1C->unk8 -
		   sp1C->unkA;
}

/* Animate crater expansion (destroyed ground tiles with expanding bright ring) */
// US func_800B879C_C774C
void AnimateActiveCrater(void) {
	s16 radiusLimit;
	s32 distanceSquared;
	s32 levelIndex;
	s32 height;
	s32 xDistance;
	s32 terrainObject;
	s32 zDistance;
	s32 count;
	s32 rows;
	s32 craterX;
	s32 craterZ;
	TerrainCell* tile;
	VehicleInstance* vehicle;
	f32 two;

	if (gameplayMode != GAMEPLAY_MODE_PAUSE_MENU) {
		if (D_8014F838 == 1) {
			waterLevel -= waterLevel >> 2;
		}

		count = D_80158FD8;
		if (count--) {
			do {
				vehicle = &vehicleInstances[D_80158E80[count]];
				if ((((vehicle->positionX >> 8) - D_8014F83C) < 0x60) && (((vehicle->positionZ >> 8) - D_8014F83E) < 0x60)) {
					vehicle->flags |= 1;
				}
			} while (count--);
		}

		tile = &terrainHeightmap[D_8014F83E].cells[D_8014F83C];
		radiusLimit = D_8014F84C;
		two = 2.0f;

		rows = D_8014F842;
		if (rows--) {
			do {
				count = D_8014F840;
				if (count--) {
					do {
						craterX = D_8014F846 + count;
						xDistance = craterX - 0x30;
						craterZ = (u32)rows + D_8014F848;
						zDistance = craterZ - 0x30;
						distanceSquared = (xDistance * xDistance) + (zDistance * zDistance);
						if (distanceSquared < radiusLimit) {
							if (((f32)radiusLimit - (D_8014F850 * two)) < (f32)distanceSquared) {
								tile->height = (u32)(D_8014F834 + ((0x3F - D_8014F834) * ((f32)D_8014F830 / (f32)D_8014F832)));
							} else {
								terrainObject = FindActiveBuildingAtTile(craterX, craterZ);
								if (terrainObject != -1) {
									DestroyBuilding(terrainObject);
								}
								height = tile->height;
								tile->height = height - (height >> 2);
							}
						}
						tile = &tile[1];
					} while (count--);
				}
				tile = &((TerrainCell *)tile)[D_8014F844];
			} while (rows--);
		}

		D_8014F84C += D_8014F850;
		D_8014F850 *= 1.022;
		D_8014F830 += 1;

		ReloadTerrainRing(D_8014F89C, D_8014F89D, (u8 *)postData, 0);
		ResetNearbyTreeInstances(loadWindowCenterX, loadWindowCenterZ);

		if (D_8014F830 >= D_8014F832) {
			UpdateUnderwaterTileFlags((u16 *)postData);
			levelIndex = currentLevel - 1;
			D_800313F8_31FF8 = D_80031634_32234[levelIndex * 2];
			D_800313E8_31FE8 = D_80031620_32220[levelIndex].unk0;
			D_8014F838 = 0;
		}
	}
}

/* Initialize crater creation parameters at a world position */
void func_800B8C2C_C7BDC(s16 arg0, s16 arg1, s32 arg2) {
	arg2 &= 0xFFFF;
	D_8014F830 = 0;
	D_8014F832 = 0x76;
	D_8014F84C = 0.0f;
	arg0++;
	D_8014F850 = 0.7f;
	arg1++;
	D_8014F834 = (&arg2)[0];
	D_8014F840 = 0x60;
	D_8014F842 = 0x60;
	D_8014F846 = 0;
	D_8014F848 = 0;
	D_8014F83C = (arg0 - 0x30) & 0xFFFF;
	D_8014F83E = arg1 - 0x30;
	if (D_8014F83C < -0x80) {
		D_8014F83C = -0x80;
		D_8014F840 = arg0 + 0xB0;
	}
	if (D_8014F83C >= 0x20) {
		D_8014F840 = 0x80 - D_8014F83C;
		D_8014F846 = 0x60 - D_8014F840;
	}
	if (D_8014F83E < -0x80) {
		D_8014F83E = -0x80;
		D_8014F842 = arg1 + 0xB0;
	}
	if (D_8014F83E >= 0x20) {
		D_8014F842 = 0x80 - D_8014F83E;
		D_8014F848 = 0x60 - D_8014F842;
	}
	D_8014F844 = 0x100 - D_8014F840;
}

/* Register the clamped tile region around a world position for lighting updates. */
void func_800B8D80_C7D30(s16 worldX, s16 worldZ, s16 radius, s32 unused) {
	s32 value;
	s16 minX;
	s16 z;
	s16 x;
	s16 maxZ;
	s16 minZ;
	s16 maxX;
	s32 tileX;
	s32 tileZ;

	tileX = (worldX + 0x80) >> 8;
	value = (s16)tileX - radius;
	if (value < -0x7F) {
		minX = -0x7F;
	} else {
		minX = value;
	}
	value = (s16)tileX + radius;
	if (value >= 0x81) {
		maxX = 0x80;
	} else {
		maxX = value;
	}
	tileZ = (worldZ + 0x80) >> 8;
	value = (s16)tileZ - radius;
	if (value < -0x7F) {
		minZ = -0x7F;
	} else {
		minZ = value;
	}
	value = (s16)tileZ + radius;
	if (value >= 0x81) {
		maxZ = 0x80;
	} else {
		maxZ = value;
	}
	value = 0; tileX = 0; tileZ = 0;
	x = minX;
	if (maxX >= minX) {
		do {
			z = minZ;
			if (maxZ >= minZ) {
				do {
					func_800B415C_C310C(x, z); if (x) { value ^= 0; tileX ^= 0; tileZ ^= 0; }
					z += 1;
				} while (maxZ >= z);
			}
			x += 1;
		} while (maxX >= x);
	}
	/* Relight only what changed: UpdateTerrainRingColors writes the cells registered above and
	 * clears their stamps. Every alien death and building collapse comes here, and the reload this
	 * replaces recolored the whole ring, a single-frame spike of about 15 ms at 2x terrain distance.
	 * None of the callers change the map's heights, which a reload would copy into the ring. */
	UpdateTerrainRingColors(D_8014F89C, D_8014F89D, (u8 *)postData, 0);
}

/* Dispatch crater creation and the Greece terrain replacement. */
// US func_800B8F30_C7EE0 (src: GUESS, high)
void CreateCrater(s16 tileX, s16 tileZ, u8 craterType) {
	s32 stackPadding[4];
	s32 height;
	s32 mode;

	if (D_8014F838 != 0) {
		return;
	}

	mode = craterType;

	switch (mode) {
	case 0:
		func_800B8C2C_C7BDC(tileX, tileZ, 0x1F);
		D_8014F832 = 0x12;
		D_8014F850 = 3.2f;
		D_8014F838 = 3;
		break;

	case 1:
		if (currentLevel != LEVEL_GREECE) {
			return;
		}

		if (GetTerrainSurfaceType(tileX << 8, tileZ << 8) != 0x12) {
			return;
		}

		terrainHeightmap[tileZ].objects[tileX].terrainType = 0xB;
		terrainHeightmap[tileZ].objects[tileX].flag14 = 0;
		terrainHeightmap[tileZ].objects[tileX].flag13 = 0;
		terrainHeightmap[tileZ].objects[tileX].terrainObject = 1;
		terrainHeightmap[tileZ].objects[tileX].flag10 = 0;
		terrainHeightmap[tileZ].objects[tileX].height = 0x1B;
		terrainHeightmap[tileZ].objects[tileX + 1].height = 0x1B;
		terrainHeightmap[tileZ].objects[tileX + 0x100].height = 0x1B;
		terrainHeightmap[tileZ].objects[tileX + 0x101].height = 0x1B;
		ReloadTerrainRing(D_8014F89C, D_8014F89D, (u8 *)postData, 0);
		break;

	case 2:
		height = GetTerrainHeightFixed(D_80052B34->positionX, D_80052B34->positionZ);
		func_800B8C2C_C7BDC(tileX, tileZ, (s16)(height >> 8));
		D_8014F832 = 2;
		D_8014F850 = 1.0f;
		D_8014F838 = 5;
	}
}

/* Start arena creation crater at (arg0, arg1) */
void func_800B91C8_C8178(s16 arg0, s16 arg1, s32 arg2) {
	func_800B8C2C_C7BDC(arg0, arg1, 0x1F);
	D_8014F850 = 2.0f;
	D_8014F832 = 0x46;
	D_8014F838 = 1;
}

/* Distance past which IsPointInsideCameraCone rejects points when not drawing the extended terrain
 * (retail 4500). Raised while the buildings are tested, to match the object draw distance. */
static s32 sPointConeMaxDistance = 4500;

s32 IsPointInsideCameraCone(s16 x, s16 z, s16 eyeX, s16 eyeZ, s16 yaw) {
	s32 dx, dz;
	u32 distanceSquared;
	s32 halfCone;
	s16 angle;
	s32 maxDistance = sPointConeMaxDistance;
	s32 wide = sDrawingExtendedTerrain || maxDistance > 4500;

	if (cullDisabled != 0 || cullConeAngle == -0x8000U) {
		return 1;
	}
	dx = x - eyeX;
	dz = z - eyeZ;
	/* For the ordinary cone, classify points well away from either edge
	 * with two integer half-plane tests. Near an edge use the retail angle:
	 * its atan ratio is truncated to 1/1024, and sine phases to 1/4096.
	 * At radius 4500 the combined directional error is below 1<<20 in
	 * Q15 cross-product units. Keep wrapped long distances on the old path. */
	/* A wider dead band covers table and sine quantization error for the larger window. */
	if ((wide ?
	    ((u32)(dx + 32767) <= 65534 && (u32)(dz + 32767) <= 65534) :
	    ((u32)(dx + 4500) <= 9000 && (u32)(dz + 4500) <= 9000)) &&
	    cullConeAngle > 0 && cullConeAngle <= 0x8000) {
		s32 left, right;
		s32 deadBand = wide ? TERRAIN_WIDE_CONE_MARGIN : 1 << 20;
		if (!sDrawingExtendedTerrain && (u32)dx * dx + (u32)dz * dz >= (u32)maxDistance * maxDistance) {
			return 0;
		}
		if (terrainConePlanes.yaw != yaw || terrainConePlanes.cone != cullConeAngle) {
			halfCone = cullConeAngle >> 1;
			terrainConePlanes.yaw = yaw;
			terrainConePlanes.cone = cullConeAngle;
			terrainConePlanes.leftX = coss(yaw - halfCone);
			terrainConePlanes.leftZ = sins(yaw - halfCone);
			terrainConePlanes.rightX = coss(yaw + halfCone);
			terrainConePlanes.rightZ = sins(yaw + halfCone);
		}
		left = terrainConePlanes.leftX * dz - terrainConePlanes.leftZ * dx;
		right = terrainConePlanes.rightZ * dx - terrainConePlanes.rightX * dz;
		if (left < -deadBand || right < -deadBand) {
			return 0;
		}
		if (left > deadBand && right > deadBand) {
			return 1;
		}
	}
	/* Retail treats a nonpositive wrapped 32-bit sum as distance zero. The
	 * two integers immediately below 4500 squared cannot be sums of squares
	 * (residues 6 and 7 modulo 8), so float rounding cannot move a valid
	 * integer distance across this threshold. */
	if (!sDrawingExtendedTerrain) {
		distanceSquared = (u32)dx * dx + (u32)dz * dz;
		if (distanceSquared >= (u32)maxDistance * maxDistance) {
			return 0;
		}
	}

	halfCone = cullConeAngle >> 1;
	angle = Atan2s(dx, dz);
	if (yaw < -0x4000 || yaw > 0x4000) {
		angle += 0x8000;
		yaw += 0x8000;
	}
	return yaw - halfCone < angle && angle < yaw + halfCone;
}

static s32 IsInCameraConeWithin(s16 arg0, s16 arg1, s32 arg2, s16 arg3, s32 arg4, s32 arg5, s32 maxDistance) {
	s32 dist;
	s32 angle;
	s32 diffX;
	s32 diffZ;
	s32 absX;
	s32 absZ;

	if (cullDisabled != 0 || cullConeAngle == -0x8000U) {
		return 1;
	}

	diffX = arg0 - arg3;
	diffZ = arg1 - (s16)arg4;
	/* Stay on the original path near either cone edge or on wrapped
	 * distances. The dead band covers the angle and sine table errors. */
	if ((u32)(diffX + 8192) <= 16384 && (u32)(diffZ + 8192) <= 16384 &&
		(u32)arg2 <= 1024 && cullConeAngle > 0 && cullConeAngle <= 0x8000) {
		s32 halfCone = cullConeAngle >> 1;
		s32 left;
		s32 right;
		s32 margin = arg2 * 32768 + OBJECT_CONE_MARGIN;

		if (diffX * diffX + diffZ * diffZ >= maxDistance * maxDistance) {
			return 0;
		}
		if (terrainConePlanes.yaw != (s16)arg5 || terrainConePlanes.cone != cullConeAngle) {
			terrainConePlanes.yaw = arg5;
			terrainConePlanes.cone = cullConeAngle;
			terrainConePlanes.leftX = coss(arg5 - halfCone);
			terrainConePlanes.leftZ = sins(arg5 - halfCone);
			terrainConePlanes.rightX = coss(arg5 + halfCone);
			terrainConePlanes.rightZ = sins(arg5 + halfCone);
		}
		left = terrainConePlanes.leftX * diffZ - terrainConePlanes.leftZ * diffX;
		right = terrainConePlanes.rightZ * diffX - terrainConePlanes.rightX * diffZ;
		if (left < -margin || right < -margin) {
			return 0;
		}
		if (left > OBJECT_CONE_MARGIN && right > OBJECT_CONE_MARGIN) {
			return 1;
		}
	}
	dist = sqrtf((f32)(((s16)diffX * (s16)diffX) + ((s16)diffZ * (s16)diffZ)));
	angle = Atan2s((f32)(s16)diffX, (f32)(s16)diffZ) - arg5;
	angle += cullConeAngle / 2;

	if ((s16)((((f32)sins(angle) * (1.0 / 32768.0)) * dist)) < -(u16)arg2) {
		return 0;
	}

	angle -= cullConeAngle;
	if ((s16)((((f32)sins(angle) * (1.0 / 32768.0)) * dist)) > (u16)arg2) {
		return 0;
	}

	if (-diffX < diffX) {
		absX = diffX;
	} else {
		absX = -diffX;
	}

	if (-diffZ < diffZ) {
		absZ = diffZ;
	} else {
		absZ = -diffZ;
	}

	angle = absX * absX;
	angle += absZ * absZ;
	absZ = angle > 0 ? (s32)sqrtf((f32)angle) : 0;

	if (absZ >= maxDistance) {
		return 0;
	}
	return 1;
}

s32 func_800B93AC_C835C(s16 arg0, s16 arg1, s32 arg2, s16 arg3, s32 arg4, s32 arg5) {
	return IsInCameraConeWithin(arg0, arg1, arg2, arg3, arg4, arg5, 4000);
}

/* Distance beyond each side of the retail window for buildings and aliens, in world units. */
s32 GetObjectExtraDistance(void) {
	return (terrainDistanceMultiplier - 1) * 0xA00;
}

/* Aliens draw out to the same distance past the retail cutoff as they are kept active. */
s32 IsAlienInCameraCone(s16 arg0, s16 arg1, s32 arg2, s16 arg3, s32 arg4, s32 arg5) {
	return IsInCameraConeWithin(arg0, arg1, arg2, arg3, arg4, arg5, 4000 + GetObjectExtraDistance() * 2);
}

static s32 ClassifyExtendedConePoint(s32 dx, s32 dz, s32 left, s32 right)
{
	s16 yaw;
	s32 halfCone;
	s16 angle;

	if (left < -TERRAIN_WIDE_CONE_MARGIN || right < -TERRAIN_WIDE_CONE_MARGIN) {
		return 0;
	}
	if (left > TERRAIN_WIDE_CONE_MARGIN && right > TERRAIN_WIDE_CONE_MARGIN) {
		return 1;
	}
	yaw = terrainConePlanes.yaw;
	halfCone = terrainConePlanes.cone >> 1;
	angle = Atan2s(dx, dz);
	if (yaw < -0x4000 || yaw > 0x4000) {
		angle += 0x8000;
		yaw += 0x8000;
	}
	return yaw - halfCone < angle && angle < yaw + halfCone;
}

/* Set by IsRectangleVisibleFromCamera when every point of the rectangle is inside the cone by more
 * than the margin; callers clear it first. Any rectangle within such a rectangle is visible too. */
static s32 sRectInsideCone;

/* IsRectangleVisibleFromCamera with the point distance cutoff moved to maxDistance. */
s32 IsRectangleVisibleFromCameraWithin(s16 x, s16 z, u16 width, u16 depth, s32 maxDistance) {
	s32 visible;

	sPointConeMaxDistance = maxDistance;
	visible = IsRectangleVisibleFromCamera(x, z, width, depth);
	sPointConeMaxDistance = 4500;
	return visible;
}

/* World-space bounding box frustum cull: checks tile against camera position + angle */
// US func_800B960C_C85BC
s32 IsRectangleVisibleFromCamera(s16 arg0, s16 arg1, u16 arg2, u16 arg3) {
	s16 objX;
	s16 objZ;
	s32 angleOffset;

	if (cullDisabled != 0 || cullConeAngle == -0x8000U) {
		return 1;
	}

	objX = D_80052B2C->unk0;
	objZ = D_80052B2C->unk8;
	angleOffset = 0x4000 - cameraViewYaw;
	D_8014F854 = 1;

	{
		s32 diffX = objX - arg0 - (arg2 / 2);
		if ((diffX >= 0 ? diffX : -diffX) < arg2) {
			s32 diffZ;
			s32 absZ;
			diffX = arg3;
			diffZ = objZ - arg1 - (diffX / 2);
			absZ = diffZ >= 0 ? diffZ : -diffZ;
			if (absZ < diffX) {
				return 1;
			}
		}
	}

	if (sDrawingExtendedTerrain && cullConeAngle > 0 && cullConeAngle <= 0x8000 &&
	    terrainConePlanes.yaw == (s16)angleOffset && terrainConePlanes.cone == cullConeAngle &&
	    arg0 + arg2 <= 32767 && arg1 + arg3 <= 32767) {
		s32 dx = arg0 - objX;
		s32 dz = arg1 - objZ;
		if (dx >= -32767 && dz >= -32767 && dx + arg2 <= 32767 && dz + arg3 <= 32767) {
			s32 rightX = terrainConePlanes.rightZ;
			s32 rightZ = -terrainConePlanes.rightX;
			s32 leftX = -terrainConePlanes.leftZ;
			s32 leftZ = terrainConePlanes.leftX;
			s32 left = leftX * dx + leftZ * dz;
			s32 right = rightX * dx + rightZ * dz;
			s32 leftWidth = leftX * arg2;
			s32 leftDepth = leftZ * arg3;
			s32 rightWidth = rightX * arg2;
			s32 rightDepth = rightZ * arg3;
			s32 halfWidth = arg2 >> 1;
			s32 halfDepth = arg3 >> 1;
			s32 leftCenter, rightCenter;

			if (arg2 == arg3 && (arg2 == 256 || arg2 == 1024)) {
				s32 leftMax = left + (leftWidth > 0 ? leftWidth : 0) + (leftDepth > 0 ? leftDepth : 0);
				s32 rightMax = right + (rightWidth > 0 ? rightWidth : 0) + (rightDepth > 0 ? rightDepth : 0);
				s32 leftMin = left + (leftWidth < 0 ? leftWidth : 0) + (leftDepth < 0 ? leftDepth : 0);
				s32 rightMin = right + (rightWidth < 0 ? rightWidth : 0) + (rightDepth < 0 ? rightDepth : 0);

				if (leftMax < -TERRAIN_WIDE_CONE_MARGIN || rightMax < -TERRAIN_WIDE_CONE_MARGIN) {
					D_8014F854 = 0;
					return 0;
				}
				if (leftMin > TERRAIN_WIDE_CONE_MARGIN && rightMin > TERRAIN_WIDE_CONE_MARGIN) {
					sRectInsideCone = 1;
					return 1;
				}
				leftCenter = left + (leftWidth >> 1) + (leftDepth >> 1);
				rightCenter = right + (rightWidth >> 1) + (rightDepth >> 1);
			} else {
				leftCenter = left + leftX * halfWidth + leftZ * halfDepth;
				rightCenter = right + rightX * halfWidth + rightZ * halfDepth;
			}
			/* The cone planes are linear. Reuse the origin and axis offsets for all corners. */
			D_8014F854 =
				ClassifyExtendedConePoint(dx + halfWidth, dz + halfDepth, leftCenter, rightCenter) ||
				ClassifyExtendedConePoint(dx, dz, left, right) ||
				ClassifyExtendedConePoint(dx + arg2, dz, left + leftWidth, right + rightWidth) ||
				ClassifyExtendedConePoint(dx, dz + arg3, left + leftDepth, right + rightDepth) ||
				ClassifyExtendedConePoint(dx + arg2, dz + arg3,
				                          left + leftWidth + leftDepth, right + rightWidth + rightDepth);
			return D_8014F854;
		}
	}
	D_8014F854 =
		IsPointInsideCameraCone(arg0 + (arg2 >> 1), arg1 + (arg3 >> 1), objX, objZ, angleOffset) ||
		IsPointInsideCameraCone(arg0, arg1, objX, objZ, angleOffset) ||
		IsPointInsideCameraCone(arg0 + arg2, arg1, objX, objZ, angleOffset) ||
		IsPointInsideCameraCone(arg0, arg1 + arg3, objX, objZ, angleOffset) ||
		IsPointInsideCameraCone(arg0 + arg2, arg1 + arg3, objX, objZ, angleOffset);

	return D_8014F854;
}

/* Deactivate a particle/effect slot */
// US func_800B9954_C8904
void DeactivateLandRingEffect(u8 arg0) {
	D_80152B80[arg0].unk8 = 0;
	if (arg0 < D_8013DAE4_14CA94) {
		D_8013DAE4_14CA94 = arg0;
	}
	D_8013DAE0_14CA90--;
}

/* Spawn a particle/effect (light ring) at a position with color, radius, and duration */
// US func_800B99A8_C8958 (src: GUESS, high)
void CreateLandRingEffect(Vec2_S16 *arg0, s16 arg1, s16 arg2, u8 arg3, u8 *arg4, s16 arg5, s16 arg6, u16 arg7) {
	u8 i;

	if (D_8013DAE0_14CA90 == 0xF) {
		return;
	}
	D_80152B80[D_8013DAE4_14CA94].unk0 = arg0->x;
	D_80152B80[D_8013DAE4_14CA94].unk2 = arg0->z;
	D_80152B80[D_8013DAE4_14CA94].unk4 = arg1;
	D_80152B80[D_8013DAE4_14CA94].unk6 = arg2;
	D_80152B80[D_8013DAE4_14CA94].unk8 = arg3;
	D_80152B80[D_8013DAE4_14CA94].unk9 = arg4[0];
	D_80152B80[D_8013DAE4_14CA94].unkA = arg4[1];
	D_80152B80[D_8013DAE4_14CA94].unkB = arg4[2];
	D_80152B80[D_8013DAE4_14CA94].unkC = arg5;
	D_80152B80[D_8013DAE4_14CA94].unkE = arg6;
	D_80152B80[D_8013DAE4_14CA94].unk10 = arg7;
	D_8013DAE0_14CA90++;

	for (i = D_8013DAE4_14CA94; i < 0xF; i++) {
		if (D_80152B80[i].unk8 == 0) {
			D_8013DAE4_14CA94 = i;
			break;
		}
	}
}

/* Update all active particle/effects: interpolate brightness and position */
// US func_800B9AC8_C8A78
void UpdateActiveLandRingEffects(void) {
	s32 brightness;
	u8 color[3];
	s32 i;

	if ((s32) D_8013DAE0_14CA90 > 0) {
		for (i = 0; i < 0xF; i = (i + 1) & 0xFF) {
			brightness = D_80152B80[i].unk8;
			if (brightness > 0) {
				if (D_80152B80[i].unk10 > 0) {
					D_80152B80[i].unk10 = D_80152B80[i].unk10 - 1;
				} else {
					color[0] = (s8) ((s32) (D_80152B80[i].unk9 * D_80152B80[i].unk8) >> 8);
					color[1] = (s8) ((s32) (D_80152B80[i].unkA * D_80152B80[i].unk8) >> 8);
					color[2] = (s8) ((s32) (D_80152B80[i].unkB * D_80152B80[i].unk8) >> 8);
					ApplyLandRingEffectShade(&D_80152B80[i], color, D_80152B80[i].unk4, D_80152B80[i].unk6);
					if ((s16) (D_80152B80[i].unk8 - D_80152B80[i].unkE) <= 0) {
						DeactivateLandRingEffect((u8) i);
					} else if ((s16) (D_80152B80[i].unk8 - D_80152B80[i].unkE) >= 0x100) {
						DeactivateLandRingEffect((u8) i);
					} else {
						D_80152B80[i].unk8 = (u8) (s16) (D_80152B80[i].unk8 - D_80152B80[i].unkE);
					}
					D_80152B80[i].unk4 += D_80152B80[i].unkC;
					if (D_80152B80[i].unk4 <= 0) {
						D_80152B80[i].unk4 = 1;
					}
				}
			}
		}
	}
}

/* visibleTerrainRect for an extended terrain block, returning 2 when the whole block is inside the
 * cone. The block's slot is only read here, so it can keep that state as 3. */
static s32 classifyTerrainBlock(const TerrainTileCone *cone, u8 *slot, s16 x, s16 z) {
	s32 visible;
	s32 dx, dz, left, right;

	if (cullDisabled != 0) {
		return 1;
	}
	if (*slot) {
		return *slot - 1;
	}
	if (cone->valid) {
		dx = x - cone->eyeX;
		dz = z - cone->eyeZ;
		/* Preserve the rectangle test's unconditional near-camera acceptance. */
		if ((u32)(dx + 1535) < 2047 && (u32)(dz + 1535) < 2047) {
			*slot = 2;
			return 1;
		}
		if (x <= 32767 - 1024 && z <= 32767 - 1024 &&
			(u32)(dx + 32767) <= 65534 - 1024 && (u32)(dz + 32767) <= 65534 - 1024) {
			left = cone->leftX * dx + cone->leftZ * dz;
			right = cone->rightX * dx + cone->rightZ * dz;
			if (left + cone->leftMax < -TERRAIN_WIDE_CONE_MARGIN || right + cone->rightMax < -TERRAIN_WIDE_CONE_MARGIN) {
				*slot = 1;
				return 0;
			}
			if (left + cone->leftMin > TERRAIN_WIDE_CONE_MARGIN && right + cone->rightMin > TERRAIN_WIDE_CONE_MARGIN) {
				*slot = 3;
				return 2;
			}
		}
	}
	sRectInsideCone = 0;
	visible = IsRectangleVisibleFromCamera(x, z, 0x400, 0x400);
	if (visible && sRectInsideCone) {
		visible = 2;
	}
	*slot = visible + 1;
	return visible;
}

/* Each block shares its edge vertices with the next block. Include both edges. */
static void PrepareExtendedVertexSpans(u8 blockVisibility[TERRAIN_MAX_BLOCKS][TERRAIN_MAX_BLOCKS],
									   u8 hiddenQuarters[TERRAIN_MAX_BLOCKS][TERRAIN_MAX_BLOCKS], s32 mapX, s32 mapZ, s32 width)
{
	s32 blockX, blockZ;
	s32 startX, endX, row, half, hidden;
	s32 firstX = mapX / 4;
	s32 firstZ = mapZ / 4;
	s32 lastX = (mapX + width - 1) / 4;
	s32 lastZ = (mapZ + width - 1) / 4;
	s32 savedVisibility = D_8014F854;
	s32 visible;
	s32 isPlain, x, z, dx, left, right;
	TerrainVertexSpan *span;
	u8 *visibility;
	TerrainTileCone cone;

	prepareTerrainTileCone(&cone, 1024);
	/* classifyTerrainBlock's checks for all blocks at once: nowhere near the limits of its arithmetic. */
	x = firstX * 1024 - 0x8000 - cone.eyeX;
	z = firstZ * 1024 - 0x8000 - cone.eyeZ;
	isPlain = cone.valid && lastX < 63 && lastZ < 63 && x >= -32767 && z >= -32767 &&
		x + (lastX - firstX + 1) * 1024 <= 32767 && z + (lastZ - firstZ + 1) * 1024 <= 32767;
	for (row = 0; row <= width; row++) {
		extendedVertexSpans[row].begin = width + 1;
		extendedVertexSpans[row].end = 0;
	}
	for (blockZ = firstZ; blockZ <= lastZ; blockZ++) {
		u8 *rowVisibility = blockVisibility[blockZ - firstZ];

		visibility = terrainVisibilityGrid.patches[blockZ - firstZ][0];
		dx = x;
		if (isPlain) {
			left = cone.leftX * dx + cone.leftZ * z;
			right = cone.rightX * dx + cone.rightZ * z;
		}
		for (blockX = firstX; blockX <= lastX; blockX++, visibility += sizeof(terrainVisibilityGrid.patches[0][0])) {
			if (!isPlain) {
				visible = classifyTerrainBlock(&cone, visibility, blockX * 1024 - 0x8000, blockZ * 1024 - 0x8000);
			} else {
				if (*visibility) {
					visible = *visibility - 1;
				} else {
					/* On the edge of the cone, which is wider than the screen, leave it to the tiles' tests. */
					visible = 1;
					if ((u32)(dx + 1535) >= 2047 || (u32)(z + 1535) >= 2047) {
						if (left + cone.leftMax < -TERRAIN_WIDE_CONE_MARGIN ||
							right + cone.rightMax < -TERRAIN_WIDE_CONE_MARGIN) {
							visible = 0;
						} else if (left + cone.leftMin > TERRAIN_WIDE_CONE_MARGIN &&
							right + cone.rightMin > TERRAIN_WIDE_CONE_MARGIN) {
							visible = 2;
						}
					}
					*visibility = visible + 1;
				}
				dx += 1024;
				left += cone.leftX << 10;
				right += cone.rightX << 10;
			}
			*rowVisibility++ = visible;
		}
		z += 1024;
	}
	D_8014F854 = savedVisibility;

	FindHiddenTerrain(blockVisibility, hiddenQuarters, firstX, firstZ, lastX - firstX + 1, lastZ - firstZ + 1);
	for (blockZ = firstZ; blockZ <= lastZ; blockZ++) {
		for (half = 0; half < 2; half++) {
			s32 bandBegin = width + 1;
			s32 bandEnd = 0;
			s32 firstRow = blockZ * 4 + half * 2 - mapZ;
			s32 lastRow = firstRow + 2;

			for (blockX = firstX; blockX <= lastX; blockX++) {
				hidden = hiddenQuarters[blockZ - firstZ][blockX - firstX] >> (half * 2) & 3;
				if (!blockVisibility[blockZ - firstZ][blockX - firstX] || hidden == 3) {
					continue;
				}
				startX = blockX * 4 - mapX + ((hidden & 1) ? 2 : 0);
				endX = blockX * 4 - mapX + ((hidden & 2) ? 3 : 5);
				if (startX < bandBegin) {
					bandBegin = startX < 0 ? 0 : startX;
				}
				bandEnd = endX > width + 1 ? width + 1 : endX;
			}
			for (row = firstRow < 0 ? 0 : firstRow; row <= lastRow && row <= width; row++) {
				span = &extendedVertexSpans[row];
				if (bandBegin < span->begin) {
					span->begin = bandBegin;
				}
				if (bandEnd > span->end) {
					span->end = bandEnd;
				}
			}
		}
	}
}

static s32 IsCoarseTerrainBlock(s32 blockX, s32 blockZ) {
	s32 x = blockX * 4;
	s32 z = blockZ * 4;
	s32 row, col;
	s32 centerX = sTerrainBaseX * 8 + RETAIL_TERRAIN_WIDTH * 4;
	s32 centerZ = sTerrainBaseZ * 8 + RETAIL_TERRAIN_WIDTH * 4;
	s32 innerRadius = TERRAIN_MAX_WIDTH * 3;

	/* In eighths of a tile, three quarters of the radius is width * 3.
	 * Keep blocks touching the inner square at full detail. */
	if (x * 8 < centerX + innerRadius && (x + 4) * 8 > centerX - innerRadius &&
	    z * 8 < centerZ + innerRadius && (z + 4) * 8 > centerZ - innerRadius) {
		return 0;
	}
	for (row = 0; row < 4; row++) {
		for (col = 0; col < 4; col++) {
			if (D_8014F8A0[z + row][x + col] & 0x8000) {
				return 0;
			}
		}
	}
	return 1;
}

// US 800B9DB8_C8D68
void DrawTileBuffer(u8 arg0) {
	Gfx *mainList = NULL;
	Vtx *mainVertices = vertexCursor;
	Vtx *patch;
	TerrainFrame *frame;
	TerrainDrawQueue queue;
	s32 width = terrainDistanceMultiplier == 1 ? RETAIL_TERRAIN_WIDTH :
		RETAIL_TERRAIN_RING_SIZE * terrainDistanceMultiplier;
	s32 mapX;
	s32 mapZ;
	s32 endX;
	s32 endZ;
	s32 blockX;
	s32 blockZ;
	s32 left;
	s32 right;
	s32 top;
	s32 bottom;
	s32 coarse;
	s32 exploredX, exploredZ, exploredEndX, exploredEndZ;
	u8 *textureBlock;
	u8 palette;
	u8 *visibility;
	u8 blockVisibility[TERRAIN_MAX_BLOCKS][TERRAIN_MAX_BLOCKS];
	u8 hiddenQuarters[TERRAIN_MAX_BLOCKS][TERRAIN_MAX_BLOCKS];
	s32 hidden, half, stepX, stepZ;
	TerrainTileCone cone;

	if (sTerrainPatchSize != width + 1) {
		sTerrainPatchSize = width + 1;
		sTerrainRingSize = width + 2;
		ReloadTerrainRing(GetTerrainRingOrigin(sTerrainBaseX), GetTerrainRingOrigin(sTerrainBaseZ),
			(u8 *)postData, 0);
		/* The light buffer for the new size has not been cleared since the old one was in use. */
		terrainLightsClear = 0;
		ClearDynamicLightBuffer();
	}
	UpdateActiveLandRingEffects();
	if (D_8014F838 != 0) {
		AnimateActiveCrater();
	}

	sDrawingExtendedTerrain = terrainDistanceMultiplier > 1;
	bzero(queue.batches, sizeof(queue.batches));
	queue.tiles = sDrawingExtendedTerrain ? TERRAIN_EXPANSION->drawTiles : retailDrawTiles;
	queue.tileCount = 0;
	queue.roadCount = 0;
	queue.roadLimit = sDrawingExtendedTerrain ? width * width : 0x90 - 1;
	PrepareTerrainVisibilityInArena();
	if (sDrawingExtendedTerrain) {
		frame = &TERRAIN_EXPANSION->frames[D_80031B84_32784];
		gSPDisplayList(displayListCursor++, K0_TO_PHYS(frame->list));
		mainList = displayListCursor;
		displayListCursor = frame->list;
		vertexCursor = frame->vertices;
		PrepareExtendedVertexSpans(blockVisibility, hiddenQuarters, D_80151DD8.mapPosX, D_80151DD8.mapPosY, width);
	}
	patch = vertexCursor;
	GenerateTerrainVertexRing(&vertexCursor, arg0);
	prepareTerrainTileCone(&cone, 256);
	gDPSetTextureFilter(displayListCursor++, G_TF_BILERP);

	gDPSetRenderMode(displayListCursor++, G_RM_FOG_SHADE_A, G_RM_ZB_OPA_SURF2);
	gDPSetTexturePersp(displayListCursor++, G_TP_PERSP);
	gSPTexture(displayListCursor++, 0x8000, 0x8000, 0, 0, 1);
	gDPSetTextureLUT(displayListCursor++, G_TT_RGBA16);
	gSPSetGeometryMode(displayListCursor++, G_CULL_BACK | G_LIGHTING | G_SHADING_SMOOTH);

	if (D_801493CC != 0)
	{
		gSPSetLights1(displayListCursor++, D_8013D970_14C920);
	}
	else
	{
		gSPSetLights1(displayListCursor++, D_8013D958_14C908);
	}

	mapX = D_80151DD8.mapPosX;
	mapZ = D_80151DD8.mapPosY;
	endX = mapX + width;
	endZ = mapZ + width;
	exploredX = sTerrainBaseX / 4;
	exploredZ = sTerrainBaseZ / 4;
	exploredEndX = (sTerrainBaseX + RETAIL_TERRAIN_WIDTH - 1) / 4;
	exploredEndZ = (sTerrainBaseZ + RETAIL_TERRAIN_WIDTH - 1) / 4;
	/* From near to far (SortTerrainTextureBatches). */
	stepX = (coss((u16)(0x4000 - cameraViewYaw)) >= 0) ? 1 : -1;
	stepZ = (sins((u16)(0x4000 - cameraViewYaw)) >= 0) ? 1 : -1;
	for (blockZ = (stepZ > 0) ? mapZ / 4 : (endZ - 1) / 4; blockZ >= mapZ / 4 && blockZ * 4 < endZ; blockZ += stepZ) {
		top = (blockZ == mapZ / 4) ? mapZ % 4 : 0;
		bottom = (endZ - blockZ * 4 < 4) ? endZ - blockZ * 4 : 4;
		for (blockX = (stepX > 0) ? mapX / 4 : (endX - 1) / 4; blockX >= mapX / 4 && blockX * 4 < endX; blockX += stepX) {
			textureBlock = &texBlockMap[blockZ * 64 + blockX];
			/* The upper nibble tracks explored blocks for the map and overview camera. */
			if (blockX >= exploredX && blockX <= exploredEndX && blockZ >= exploredZ && blockZ <= exploredEndZ &&
				(*textureBlock & 0xF0) != 0xF0) {
				*textureBlock += 0x10;
			}
			visibility = terrainVisibilityGrid.patches[blockZ - mapZ / 4][blockX - mapX / 4];
			if (sDrawingExtendedTerrain) {
				if (!blockVisibility[blockZ - mapZ / 4][blockX - mapX / 4]) {
					if (!cullDisabled) {
						D_8014F854 = 0;
					}
					continue;
				}
				if (!cullDisabled) {
					/* 2 when the whole block is inside the cone: CollectTerrainTileRegion then skips
					 * the tile tests, which would all pass. */
					D_8014F854 = blockVisibility[blockZ - mapZ / 4][blockX - mapX / 4];
				}
			} else if (!visibleTerrainRect(visibility, blockX * 1024 - 0x8000, blockZ * 1024 - 0x8000, 0x400)) {
				continue;
			}
			palette = *textureBlock & 0xF;
			left = (blockX == mapX / 4) ? mapX % 4 : 0;
			right = (endX - blockX * 4 < 4) ? endX - blockX * 4 : 4;
			coarse = terrainDistanceMultiplier == 3 && left == 0 && top == 0 && right == 4 && bottom == 4 &&
				(D_8014F854 == 2 || cullDisabled) && IsCoarseTerrainBlock(blockX, blockZ);
			hidden = sDrawingExtendedTerrain ? hiddenQuarters[blockZ - mapZ / 4][blockX - mapX / 4] : 0;
			if (hidden == 0) {
				CollectTerrainTileRegion(&queue, patch,
					(blockZ * 4 + top - mapZ) * sTerrainPatchSize + blockX * 4 + left - mapX,
					right - left, bottom - top, ((blockZ * 4 + top) << 8) + blockX * 4 + left, palette, visibility, &cone, coarse);
			} else if (hidden != 0xF) {
				/* Queue what can be seen of each half. */
				s32 blockState = D_8014F854;

				for (half = 0; half < 4; half += 2, hidden >>= 2) {
					s32 halfTop = (top > half) ? top : half;
					s32 halfBottom = (bottom < half + 2) ? bottom : half + 2;
					s32 halfLeft = ((hidden & 1) && left < 2) ? 2 : left;
					s32 halfRight = ((hidden & 2) && right > 2) ? 2 : right;

					if (halfTop < halfBottom && halfLeft < halfRight) {
						D_8014F854 = blockState;
						CollectTerrainTileRegion(&queue, patch,
							(blockZ * 4 + halfTop - mapZ) * sTerrainPatchSize + blockX * 4 + halfLeft - mapX,
							halfRight - halfLeft, halfBottom - halfTop,
							((blockZ * 4 + halfTop) << 8) + blockX * 4 + halfLeft, palette,
							visibility + (halfTop - top) * 4 + halfLeft - left, &cone, coarse);
					}
				}
			}
			if (D_8014F854 == 2) {
				/* What the skipped tile tests would have left. */
				D_8014F854 = 1;
			}
		}
	}
	gSPClearGeometryMode(displayListCursor++, G_LIGHTING);
	SetTerrainCombine();
	DrawUnhiddenArenaTerrain(&queue, patch);
	DrawTerrainTextureBatches(&queue, patch);
	gDPPipeSync(displayListCursor++);
	gDPSetTextureLUT(displayListCursor++, G_TT_NONE);
	if (sDrawingExtendedTerrain) {
		gSPEndDisplayList(displayListCursor++);
		displayListCursor = mainList;
		vertexCursor = mainVertices;
		sDrawingExtendedTerrain = 0;
	}
}

/* Compute water opacity based on distance from camera */
// US func_800BA52C_C94DC (src: GUESS, medium)
// EU func_800BA55C_CA03C
s32 GetDistanceFadedAlpha(s16 arg0, s16 arg1, u8 arg2, u8 arg3)
{
	s32 var_v1;
	var_v1 = 0xC8 - (((s32) ((arg0 * arg0) + (arg1 * arg1))) / 75000);
	if (arg3 < var_v1)
	{
		var_v1 = arg3;
	}
	if (var_v1 < arg2)
	{
		var_v1 = arg2;
	}
	return var_v1;
}

typedef struct WaterAxisSample {
	s32 position, alphaSquare;
	s8 phase;
	u8 nearEye, nearPlayer;
} WaterAxisSample;

static void prepareWaterAxis(WaterAxisSample *axis, s32 origin, s32 step, s32 phase,
                             f32 alphaEye, f32 eye, s16 player) {
	s32 i, position, delta;
	s16 alphaDelta;
	f32 eyeDelta;

	for (i = 0; i < 9; i++) {
		position = origin + step * i;
		alphaDelta = (s16)(s32)((f32)position - alphaEye);
		eyeDelta = eye - (f32)position;
		delta = player - position;
		axis[i].position = position;
		axis[i].alphaSquare = alphaDelta * alphaDelta;
		axis[i].phase = (phase + i) % 2;
		axis[i].nearEye = eyeDelta > -128.0f && eyeDelta < 128.0f;
		axis[i].nearPlayer = delta > -256 && delta < 256;
	}
}

/* IsPointInsideCameraCone from the camera. The terrain has just been drawn with the same cone planes, which decide
 * most points; the rest go to the original. */
static s32 IsWaterVisible(s16 x, s16 z) {
	s16 eyeX = (s32)D_80052B2C->unk0;
	s16 eyeZ = (s32)D_80052B2C->unk8;
	s16 yaw = 0x4000 - cameraViewYaw;
	s32 dx = x - eyeX;
	s32 dz = z - eyeZ;
	s32 left, right;

	if (cullDisabled == 0 && cullConeAngle > 0 && cullConeAngle <= 0x8000 && terrainConePlanes.yaw == yaw &&
		terrainConePlanes.cone == cullConeAngle && (u32)(dx + 4500) <= 9000 && (u32)(dz + 4500) <= 9000) {
		if (dx * dx + dz * dz >= 4500 * 4500) {
			return 0;
		}
		left = terrainConePlanes.leftX * dz - terrainConePlanes.leftZ * dx;
		right = terrainConePlanes.rightZ * dx - terrainConePlanes.rightX * dz;
		if (left < -(1 << 20) || right < -(1 << 20)) {
			return 0;
		}
		if (left > (1 << 20) && right > (1 << 20)) {
			return 1;
		}
	}
	return IsPointInsideCameraCone(x, z, eyeX, eyeZ, yaw);
}

/* Whether all of the terrain in a square of the water grid, from its corner with the lowest x and z, is above the
 * water. No water can be seen there, and it has no waves. */
static s32 IsWaterUnderground(s32 x, s32 z) {
	s32 row, column;

	x >>= 8;
	z >>= 8;
	for (row = z; row <= z + 2; row++) {
		for (column = x; column <= x + 2; column++) {
			if ((terrainHeightmap[row].col[column] & 0x3F) * 32 <= waterLevel) {
				return FALSE;
			}
		}
	}
	return TRUE;
}

/* Draw water surfaces: textured quads with scrolling UV animation */
// US func_800BA5B0_C9560
void DrawVtxBufferWater(u8 arg0, s32 unused) {
	Unk80052B2C *water;
	u8 *rowFlags;
	Gfx *gfx;
	s16 texXBase;
	s16 texZBase;
	s32 worldX;
	s16 waterX;
	s16 waterZ;
	s16 waveY;
	s16 waveDepth;
	s32 terrainHeight;
	s32 rowZ;
	s32 maxAlpha;
	s32 rowTexZ;
	u8 flags[9][9];
	u8 *flag;
	WaterAxisSample columns[9], rows[9];
	WaterAxisSample *xSample;
	Unk80052B2C *alphaEye;
	s16 wave[3][3];
	s32 xPhase, zPhase, alpha, playerNearSurface;
	s16 row;
	union {
		s32 column;
		Gfx *packet;
	} scratch;
	s32 tileBase;
	s32 tileScratch;
	s32 rowPhase;
	s32 texAnim;
	u8 color;

	water = &(&D_80052AE8)[arg0];
	waterX = water->unk3C;
	waterZ = water->unk3E;
	if (((u32)gameplayMode == GAMEPLAY_MODE_UNKB) || ((u32)gameplayMode == GAMEPLAY_MODE_LEVEL_START_CUTSCENE)) {
		waterX = D_80157F08.unk3C;
		waterZ = D_80157F08.unk3E;
	}

	if (waterX < 0) {
		waterX = waterX - 0x100;
	}
	if (waterX > 0) {
		waterX = waterX + 0x100;
	}
	if (waterZ < 0) {
		waterZ = waterZ - 0x100;
	}
	if (waterZ > 0) {
		waterZ = waterZ + 0x100;
	}

	D_8013D940_14C8F0 = D_8013D988_14C938[currentLevel * 6 - 6];
	D_8013D944_14C8F4 = D_8013D988_14C938[currentLevel * 6 - 5];
	D_8013D948_14C8F8 = D_8013D988_14C938[currentLevel * 6 - 4];
	D_8013D94C_14C8FC = D_8013D988_14C938[currentLevel * 6 - 3];
	D_8013D950_14C900 = D_8013D988_14C938[currentLevel * 6 - 2];
	D_8013D954_14C904 = D_8013D988_14C938[currentLevel * 6 - 1];

	// Configure the two-cycle water combiner and texture tiles.
	gDPSetTextureLOD(displayListCursor++, G_TL_TILE);
	gDPSetEnvColor(displayListCursor++, D_8013D940_14C8F0, D_8013D944_14C8F4, D_8013D948_14C8F8, 0xFF);
	gDPSetPrimColor(displayListCursor++, 0xFF, 0xFF, D_8013D94C_14C8FC, D_8013D950_14C900, D_8013D954_14C904, 0xFF);
	gDPSetTexturePersp(displayListCursor++, G_TP_PERSP);
	gSPClearGeometryMode(displayListCursor++, G_CULL_BOTH | G_FOG);
	gSPTexture(displayListCursor++, 0x8000, 0x8000, 1, 0, G_ON);
	gfx = displayListCursor++;
	gfx->words.w0 = _SHIFTL(G_RDPPIPESYNC, 24, 8); gfx->words.w1 = 0;
	gDPSetCycleType(displayListCursor++, G_CYC_2CYCLE);

	texAnim = 0x40 - ((D_80052A8C * 2) & 0x7F);
	tileBase = BH_ABS((u32)texAnim);
	gDPSetKeyR(displayListCursor++,0x80,(color = (0x78 - tileBase) & 0xFF),0);
	gfx = displayListCursor++;
	gfx->words.w0 = _SHIFTL(G_SETKEYGB, 24, 8); gfx->words.w1 = _SHIFTL(color, 16, 8) | 0x80000000 | 0x8000 | _SHIFTL(color, 0, 8);

	gDPSetCombineLERP(displayListCursor++, TEXEL0, TEXEL1, SCALE, TEXEL1, TEXEL0, 0, TEXEL1, 0, ENVIRONMENT, PRIMITIVE, COMBINED, PRIMITIVE, 0, 0, 0, SHADE);
	gDPSetRenderMode(displayListCursor++, G_RM_PASS, G_RM_AA_ZB_XLU_INTER2);
	gDPSetTextureFilter(displayListCursor++, G_TF_BILERP);
	gDPSetTextureImage(displayListCursor++, G_IM_FMT_I, G_IM_SIZ_16b, 1, K0_TO_PHYS(D_5041A80));
	gDPSetTile(displayListCursor++, G_IM_FMT_I, G_IM_SIZ_16b, 0, 0, G_TX_LOADTILE, 0, G_TX_WRAP, G_TX_NOMASK, G_TX_NOLOD, G_TX_WRAP, G_TX_NOMASK, G_TX_NOLOD);
	gfx = displayListCursor++;
	gfx->words.w0 = _SHIFTL(G_RDPLOADSYNC, 24, 8); gfx->words.w1 = 0;
	gfx = displayListCursor++;
	gfx->words.w0 = _SHIFTL(G_LOADBLOCK, 24, 8); gfx->words.w1 = _SHIFTL(G_TX_LOADTILE, 24, 3) | _SHIFTL(2047, 12, 12) | 256;
	scratch.packet = displayListCursor;
	displayListCursor = scratch.packet + 1; scratch.packet->words.w0 = _SHIFTL(G_RDPPIPESYNC, 24, 8); scratch.packet->words.w1 = 0;
	gfx = displayListCursor++;
	gfx->words.w0 = _SHIFTL((G_SETTILE), 24, 8) | _SHIFTL((G_IM_FMT_I), 21, 3) | _SHIFTL((G_IM_SIZ_8b), 19, 2) | _SHIFTL((8), 9, 9) | _SHIFTL((0), 0, 9); gfx->words.w1 = _SHIFTL((1), 24, 3) | _SHIFTL((0), 20, 4) | _SHIFTL((G_TX_NOMIRROR | G_TX_WRAP), 18, 2) | _SHIFTL((6), 14, 4) | _SHIFTL((G_TX_NOLOD), 10, 4) | _SHIFTL((G_TX_NOMIRROR | G_TX_WRAP), 8, 2) | _SHIFTL((6), 4, 4) | _SHIFTL((G_TX_NOLOD), 0, 4);

	tileScratch = (u32)D_80052A8C >> 1;
	gDPSetTileSize(displayListCursor++, 1, -tileScratch, 60, 252 - tileScratch, 312);

	gDPSetTile(displayListCursor++, G_IM_FMT_I, G_IM_SIZ_8b, 8, 0, 2, 0,
		G_TX_NOMIRROR | G_TX_WRAP, 6, G_TX_NOLOD,
		G_TX_NOMIRROR | G_TX_WRAP, 6, G_TX_NOLOD);

	tileScratch = D_80052A8C;
	texAnim = tileScratch + 0xFC;
	gDPSetTileSize(displayListCursor++, 2, tileScratch, tileScratch, texAnim, texAnim);

	gSPTexture(displayListCursor++, 0x8000, 0x8000, 0, 1, G_ON);
	gDPPipeSync(displayListCursor++);

	texXBase = waterX % 0x200;
	waterX -= texXBase;
	if (texXBase) {}

	waterZ -= (s16)(waterZ % 0x200);

	gSPClearGeometryMode(displayListCursor++, G_CULL_BOTH);

	alphaEye = D_80052B2C;
	if (gameplayMode == GAMEPLAY_MODE_UNKB || gameplayMode == GAMEPLAY_MODE_LEVEL_START_CUTSCENE) {
		alphaEye = &D_80157F08;
	}
	prepareWaterAxis(columns, waterX - 0x900, 512, waterX / 512,
	                 alphaEye->unk0, D_80052B2C->unk0, D_80052B34->positionX);
	prepareWaterAxis(rows, waterZ + 0x700, -512, waterZ / 512 + 1,
	                 alphaEye->unk8, D_80052B2C->unk8, D_80052B34->positionZ);
	for (zPhase = -1; zPhase <= 1; zPhase++) {
		for (xPhase = -1; xPhase <= 1; xPhase++) {
			wave[zPhase + 1][xPhase + 1] = coss((u16)(D_80052A8C * 700U + xPhase * 0x58AC + zPhase * 0x9B14));
		}
	}
	maxAlpha = currentLevel == LEVEL_GREECE ? 200 : 100;
	playerNearSurface = D_80052B34->positionY < waterLevel + 16;
	tileScratch = waterX % 0x1000;
	texXBase = tileScratch * 4;

	tileScratch = waterZ % 0x1000;
	texZBase = tileScratch * 4;

	CacheCreateLines(vertexCursor, 81 * sizeof(Vtx)); /* the 9x9 grid, written in full */
	for (row = 0; row < 9; row++) {
		rowFlags = flags[row];

		rowTexZ = texZBase - (row << 0xB);

		for (scratch.column = 0; scratch.column < 9; scratch.column = (s16)(scratch.column + 1)) {
			xSample = &columns[scratch.column];
			worldX = xSample->position;
			rowZ = rows[row].position;
			flag = &rowFlags[scratch.column];
			*flag = 4;

			/* Each water vertex lands on an exact terrain corner. */
			terrainHeight = (terrainHeightmap[(s16)rowZ >> 8].col[(s16)worldX >> 8] & 0x3F) * 32;
			waveDepth = waterLevel - terrainHeight;
			waveY = 0;
			if (waveDepth > 0) {
				waveY = wave[rows[row].phase + 1][xSample->phase + 1] * (waveDepth / 10) / 32768;
			}

			alpha = 200 - (s32)((u32)xSample->alphaSquare + rows[row].alphaSquare) / 75000;
			if (alpha > maxAlpha) {
				alpha = maxAlpha;
			}
			if (alpha < 0) {
				alpha = 0;
			}

			vertexCursor->v.ob[0] = worldX;
			vertexCursor->v.ob[1] = waveY + waterLevel;
			vertexCursor->v.ob[2] = rowZ;
			vertexCursor->v.flag = 0;
			vertexCursor->v.tc[0] = texXBase - (scratch.column << 0xB);
			vertexCursor->v.tc[1] = rowTexZ;
			vertexCursor->v.cn[0] = 0;
			vertexCursor->v.cn[1] = 0;
			vertexCursor->v.cn[2] = 0;
			vertexCursor->v.cn[3] = alpha;
			vertexCursor++;

			if ((xSample->nearEye && rows[row].nearEye) ||
			    (playerNearSurface && xSample->nearPlayer && rows[row].nearPlayer)) {
				*flag = 1;
				continue;
			}

			if ((waterLevel + 0x20) < terrainHeight) {
				*flag |= 2;
			}
			if (IsWaterVisible(worldX, rowZ)) {
				*flag &= ~4;
				*flag |= 1;
			}
		}
	}

	/* Two cache loads cover the 9x9 grid, sharing the row at the seam. */
	{
		Vtx *vertices = &vertexCursor[-81];
		s32 startRow;
		s32 endRow;
		s32 column;

		for (startRow = 0; startRow < 8; startRow = endRow) {
			endRow = startRow == 0 ? 5 : 8;
			gSPVertex(displayListCursor++, &vertices[startRow * 9], (endRow - startRow + 1) * 9, 0);
			for (row = startRow; row < endRow; row++) {
				for (column = 0; column < 8; column++) {
					if ((flags[row][column] & flags[row][column + 1] &
					     flags[row + 1][column] & flags[row + 1][column + 1]) & (2 | 4)) {
						continue;
					}
					/* The squares around the eye and the player get here even if they are all land. */
					if (IsWaterUnderground(columns[column].position, rows[row + 1].position)) {
						continue;
					}
					/* The highest waves are a tenth of the greatest depth. */
					if (terrainDistanceMultiplier > 1 &&
						IsSquareBehindTerrain(columns[column].position + 256, rows[row].position - 256, 256,
							waterLevel + waterLevel / 10)) {
						continue;
					}
					tileBase = (row - startRow) * 9 + column;
					if ((column + waterX / 512) & 1) {
						gSP2Triangles(displayListCursor++, tileBase, tileBase + 1, tileBase + 9, 0,
						              tileBase + 1, tileBase + 10, tileBase + 9, 0);
					} else {
						gSP2Triangles(displayListCursor++, tileBase, tileBase + 1, tileBase + 10, 0,
						              tileBase, tileBase + 10, tileBase + 9, 0);
					}
				}

				/* The phase counts the original two-row groups from far to near. */
				rowPhase = 0x40 - (((6 - (row & ~1) + (row & 1) + D_80052A8C) * 3U) & 0x7F);
				color = 0x78 - BH_ABS((u32)rowPhase);
				gDPSetKeyR(displayListCursor++, 0x80, color, 0);
				gDPSetKeyGB(displayListCursor++, 0x80, color, 0, 0x80, color, 0);
			}
		}
	}
}

/* Rectangle bounding overlap test with parameter extraction */
s32 func_800BB3D0_CA380(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 *arg4, s16 *arg5, s16 *arg6, s16 *arg7) {
	s16 temp;

	if (arg2 < arg0) {
		temp = arg0;
		arg0 = arg2;
		arg2 = temp;
	}

	if (arg3 < arg1) {
		temp = arg1;
		arg1 = arg3;
		arg3 = temp;
	}

	if (*arg6 < *arg4) {
		temp = *arg4;
		*arg4 = *arg6;
		*arg6 = temp;
	}

	if (*arg7 < *arg5) {
		temp = *arg5;
		*arg5 = *arg7;
		*arg7 = temp;
	}

	if (*arg4 == *arg6) {
		if ((arg0 < *arg4) && (*arg4 < arg2)) {
			if (arg3 < *arg5) {
				return 0;
			}

			if (*arg7 < arg1) {
				return 0;
			}

			if (*arg5 < arg1) {
				*arg5 = arg1;
			}

			if (arg3 < *arg5) {
				*arg5 = arg3;
			}

			if (*arg7 < arg1) {
				*arg7 = arg1;
			}

			if (arg3 < *arg7) {
				*arg7 = arg3;
			}

			goto success;
		}

		return 0;
	}

	if ((arg1 < *arg5) && (*arg5 < arg3)) {
		if (arg2 < *arg4) {
			return 0;
		}

		if (*arg6 < arg0) {
			return 0;
		}

		if (*arg4 < arg0) {
			*arg4 = arg0;
		}

		if (arg2 < *arg4) {
			*arg4 = arg2;
		}

		if (*arg6 < arg0) {
			*arg6 = arg0;
		}

		if (arg2 < *arg6) {
			*arg6 = arg2;
		}

		goto success;
	}

	return 0;

success:
	return 1;
}

// US func_800BB5E0_CA590
void DrawShieldWalls(void) {
	s16 i;
	s16 segment;
	s16 t;
	s16 sampleYOrEndS;
	u8 alphaStart;
	u8 alphaEnd;
	s16 minY;
	f32 segmentDx;
	f32 segmentDz;
	s32 level;
	s8 p1Index;
	s8 p0Index;
	s16 colorStart;
	s16 startX;
	s16 startZ;
	s16 endX;
	s16 endZ;
	s16 colorEnd;
	s16 texEndT;
	f64 texScale;
	s16 segStartX;
	s16 segStartZ;
	s16 baseX;
	s16 baseZ;
	s16 segEndX;
	s16 segEndZ;
	u32 scrollT;
	u32 scrollS;
	Vec2_S16 lightStart;
	Vec2_S16 lightEnd;
	EffectRgb color;
	f64 texStartUnroundedS;
	Gfx *gfx;
	s32 linkCount;
	s32 texStartS;
	s32 texStartT;

	gSPDisplayList(displayListCursor++, D_80031230);
	gDPSetTexturePersp(displayListCursor++, G_TP_PERSP);
	gSPTexture(displayListCursor++, 0x8000, 0x8000, 0, 0, G_ON);
	gDPSetTextureFilter(displayListCursor++, G_TF_BILERP);
	gDPSetTextureLUT(displayListCursor++, G_TT_NONE);
	gDPSetRenderMode(displayListCursor++, G_RM_AA_ZB_XLU_SURF, G_RM_NOOP2);
	gSPSetGeometryMode(displayListCursor++, G_LIGHTING | G_SHADING_SMOOTH);
	gDPSetEnvColor(displayListCursor++, 0x47, 0xA, 0xD4, 0x64);
	gDPSetPrimColor(displayListCursor++, 0xFF, 0xFF, 0x62, 0xEF, 0xFF, 0xC8);
	gfx = displayListCursor++;
	gDPSetTextureFilter(gfx, G_TF_BILERP);
	gfx = displayListCursor++;
	gSPTexture(gfx, 0x8000, 0x8000, 0, 0, G_ON);
	gDPLoadTextureBlock(displayListCursor++, K0_TO_PHYS(D_1003990), G_IM_FMT_IA, G_IM_SIZ_8b, 16, 16, 0, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, 4, 4, G_TX_NOLOD, G_TX_NOLOD);
	gfx = displayListCursor++;
	gfx->words.w0 = _SHIFTL(G_RDPPIPESYNC, 24, 8); \
	gfx->words.w1 = 0;
	gDPSetCombineMode(displayListCursor++, G_CC_BLENDPE, G_CC_BLENDPE);
	level = currentLevel;
	linkCount = D_8003E0F0_3ECF0[level - 1] * 8;
	texScale = 0.4;
	for (i = 0; i < linkCount; i++) {
		p0Index = D_801479B0_156960[level - 1][i].startIdx;
		if (p0Index != -1) {
			p1Index = D_801479B0_156960[level - 1][i].endIdx;
			baseX = startX = D_801475F0_1565A0[level - 1][p0Index].x << 8;
			baseZ = startZ = D_801475F0_1565A0[level - 1][p0Index].z << 8;
			endX = D_801475F0_1565A0[level - 1][p1Index].x << 8;
			endZ = D_801475F0_1565A0[level - 1][p1Index].z << 8;

			if (func_800BB3D0_CA380((s16)(loadWindowCenterX - 0x800), (s16)(loadWindowCenterZ - 0x900), (s16)(loadWindowCenterX + 0x700),
									 (s16)(loadWindowCenterZ + 0x700), &startX, &startZ, &endX, &endZ) != 0) {

				minY = 0x7D00;
				segmentDx = (f32)((endX - startX) / 4);
				segmentDz = (f32)((endZ - startZ) / 4);

				for (segment = 0; segment < 4; segment++) {

					segStartX = (s16)(s32)((f32)startX + (segmentDx * segment));
					segStartZ = (s16)(s32)((f32)startZ + (segmentDz * segment));

					for (t = 0; t < 9; t++) {

						sampleYOrEndS = GetTerrainHeightFixed((s16)(s32)((f32)segStartX + ((segmentDx / 8) * t)),
												 (s16)(s32)((f32)segStartZ + ((segmentDz / 8) * t)))
									  >> 8;
						if (sampleYOrEndS < minY) {
							minY = sampleYOrEndS;
						}
					}

					if (segment != 3) {
						segEndX = (s16)(s32)((f32)startX + (segmentDx * (segment + 1)));
						segEndZ = (s16)(s32)((f32)startZ + (segmentDz * (segment + 1)));
					} else {
						segEndX = endX;
						segEndZ = endZ;
					}

					if (segEndX) {}
					if (segEndX) {}
					lightStart.x = segStartX;
					lightStart.z = segStartZ;
					lightEnd.x = segEndX;
					lightEnd.z = segEndZ;
					colorStart = 0x20 - (D_80052A8C & 0x3F);
					color.r = 0x62 - (colorStart >= 0 ? colorStart : -colorStart);

					colorEnd = 0x80 - ((D_80052A8C * 8) & 0xFF);
					color.g = 0xEF - (colorEnd >= 0 ? colorEnd : -colorEnd);
					color.b = 0xFF - (colorEnd >= 0 ? colorEnd : -colorEnd);

					func_800B1A68_C0A18(&lightStart, &lightEnd, &color);

					if (segStartX == segEndX) {
						scrollT = 0;
						scrollS = (u32)(D_80052A8C * 10) % 32000U;
					} else {
						scrollS = 0;
						scrollT = (u32)(D_80052A8C * 10) % 32000U;
					}

					if ((gameplayMode != GAMEPLAY_MODE_LEVEL_START_CUTSCENE) && (gameplayMode != GAMEPLAY_MODE_UNKB)) {
						alphaStart = GetDistanceFadedAlpha((s16)(s32)((f32)segStartX - D_80052B2C->unk0), (s16)(s32)((f32)segStartZ - D_80052B2C->unk8), 0, 0x64);
						alphaEnd = GetDistanceFadedAlpha((s16)(s32)((f32)segEndX - D_80052B2C->unk0), (s16)(s32)((f32)segEndZ - D_80052B2C->unk8), 0, 0x64);
					} else {
						alphaStart = GetDistanceFadedAlpha((s16)(s32)((f32)segStartX - D_80157F08.unk0), (s16)(s32)((f32)segStartZ - D_80157F08.unk8), 0, 0x64);
						alphaEnd = GetDistanceFadedAlpha((s16)(s32)((f32)segEndX - D_80157F08.unk0), (s16)(s32)((f32)segEndZ - D_80157F08.unk8), 0, 0x64);
					}

					colorStart = baseX;
					if (colorStart) {}
					colorEnd = baseZ;
					if (colorEnd) {}
					texStartUnroundedS = (baseX - segStartX) * texScale + scrollS; \
					sampleYOrEndS = (s32)((colorStart - segEndX) * texScale + scrollS);
					texEndT = (s32)((colorEnd - segEndZ) * texScale + scrollT);
					if (baseZ) {}
					vertexCursor[0].v.ob[0] = segStartX;
					vertexCursor[0].v.ob[1] = minY;
					vertexCursor[0].v.ob[2] = segStartZ;

					vertexCursor[0].v.flag = 0;
					vertexCursor[0].v.tc[0] = texStartS = (s16)(s32)texStartUnroundedS;
					vertexCursor[0].v.tc[1] = texStartT = (s16)(s32)((baseZ - segStartZ) * texScale + scrollT);
					vertexCursor[0].v.cn[0] = 0x46;
					vertexCursor[0].v.cn[1] = 0x46;
					vertexCursor[0].v.cn[2] = 0x96;
					vertexCursor[0].v.cn[3] = alphaStart;

					vertexCursor[1].v.ob[0] = segStartX;
					vertexCursor[1].v.ob[1] = 0xBB8;
					vertexCursor[1].v.ob[2] = segStartZ;
					vertexCursor[1].v.flag = 0;
					vertexCursor[1].v.tc[0] = texStartS;
					vertexCursor[1].v.tc[1] = texStartT;
					vertexCursor[1].v.cn[0] = 0x46;
					vertexCursor[1].v.cn[1] = 0x46;
					vertexCursor[1].v.cn[2] = 0x96;
					vertexCursor[1].v.cn[3] = alphaStart;

					vertexCursor[2].v.ob[0] = segEndX;
					vertexCursor[2].v.ob[1] = minY;
					vertexCursor[2].v.ob[2] = segEndZ;
					vertexCursor[2].v.flag = 0;
					vertexCursor[2].v.tc[0] = sampleYOrEndS;
					vertexCursor[2].v.tc[1] = texEndT;
					vertexCursor[2].v.cn[0] = 0x46;
					vertexCursor[2].v.cn[1] = 0x46;
					vertexCursor[2].v.cn[2] = 0x96;
					vertexCursor[2].v.cn[3] = alphaEnd;

					vertexCursor[3].v.ob[0] = segEndX;

					vertexCursor[3].v.ob[1] = 0xBB8;
					vertexCursor[3].v.ob[2] = segEndZ;
					if (baseX) {} vertexCursor[3].v.flag = 0;
					vertexCursor[3].v.tc[0] = sampleYOrEndS;
					vertexCursor[3].v.tc[1] = texEndT;
					vertexCursor[3].v.cn[0] = 0x46;
					vertexCursor[3].v.cn[1] = 0x46;
					vertexCursor[3].v.cn[2] = 0x96;
					vertexCursor[3].v.cn[3] = alphaEnd;

					vertexCursor[4].v.ob[0] = segStartX;
					vertexCursor[4].v.ob[1] = 0xBB8;
					vertexCursor[4].v.ob[2] = segStartZ;
					vertexCursor[4].v.flag = 0;
					vertexCursor[4].v.tc[0] = texStartS;
					vertexCursor[4].v.tc[1] = texStartT;
					vertexCursor[4].v.cn[0] = 0x46;
					vertexCursor[4].v.cn[1] = 0x46;
					vertexCursor[4].v.cn[2] = 0x96;
					vertexCursor[4].v.cn[3] = alphaStart;

					vertexCursor[5].v.ob[0] = segStartX;
					vertexCursor[5].v.ob[1] = 0xFA0;
					vertexCursor[5].v.ob[2] = segStartZ;
					vertexCursor[5].v.flag = 0;
					vertexCursor[5].v.tc[0] = texStartS;
					vertexCursor[5].v.tc[1] = texStartT;
					vertexCursor[5].v.cn[0] = 0x46;
					vertexCursor[5].v.cn[1] = 0x46;
					vertexCursor[5].v.cn[2] = 0x96;
					vertexCursor[5].v.cn[3] = 0;

					vertexCursor[6].v.ob[0] = segEndX;
					vertexCursor[6].v.ob[1] = 0xBB8;
					vertexCursor[6].v.ob[2] = segEndZ;
					vertexCursor[6].v.flag = 0;
					vertexCursor[6].v.tc[0] = sampleYOrEndS;
					vertexCursor[6].v.tc[1] = texEndT;
					vertexCursor[6].v.cn[0] = 0x46;
					vertexCursor[6].v.cn[1] = 0x46;
					vertexCursor[6].v.cn[2] = 0x96;
					vertexCursor[6].v.cn[3] = alphaEnd;

					vertexCursor[7].v.ob[0] = segEndX;
					vertexCursor[7].v.ob[1] = 0xFA0;
					if (segStartX == 0xFA0) {}
					vertexCursor[7].v.ob[2] = segEndZ;
					vertexCursor[7].v.flag = 0;
					vertexCursor[7].v.tc[0] = sampleYOrEndS;
					vertexCursor[7].v.tc[1] = texEndT;
					vertexCursor[7].v.cn[0] = 0x46;
					vertexCursor[7].v.cn[1] = 0x46;
					vertexCursor[7].v.cn[2] = 0x96;
					vertexCursor[7].v.cn[3] = 0;

					if (alphaEnd | texStartS | texStartT | texEndT) {}
					gSPVertex(displayListCursor++, OS_K0_TO_PHYSICAL(vertexCursor), 8, 0);

					vertexCursor = &vertexCursor[8];

					gfx = displayListCursor++;
					gSP1Triangle(gfx, 0, 1, 2, 0);
					gSP1Triangle(displayListCursor++, 1, 2, 3, 0);
					gSP1Triangle(displayListCursor++, 4, 5, 6, 0);
					gSP1Triangle(displayListCursor++, 5, 6, 7, 0);
				}
			}
			level = currentLevel;
			linkCount = D_8003E0F0_3ECF0[level - 1] * 8;
		}
	}

	gfx = displayListCursor++; \
	gfx->words.w1 = 0; \
	gfx->words.w0 = _SHIFTL(G_RDPPIPESYNC, 24, 8);
	gfx = displayListCursor++; \
	gfx->words.w0 = _SHIFTL(G_DL, 24, 8); \
	gfx->words.w1 = (u32)D_80031200;
}

void func_800BC2F8_CB2A8(s16 playerX, s16 playerZ) {
	s16 tileZ;
	s16 tileX;
	s16 playerZCopy;
	u16 tile;
	u16 *tilePtr;
	s32 stickX;
	s32 stickY;
	s16 pad20;
	u16 randVal;
	u32 tileBits;
	s32 tileType;
	s16 (*tiles)[256];

	tiles = D_8014F8A0;
	tileZ = (playerZ >> 8) + 0x80;
	tileX = (playerX >> 8) + 0x80;
	tilePtr = &tiles[tileZ][tileX];
	tile = *tilePtr;
	tileBits = (u32)tile << 0x16;
	tileType = tileBits >> 0x1C;

	if ((tileType < 8) || (tileType >= 0xD)) {
		return;
	}

	if ((texBlockMap[(tileZ / 4) * 0x40 + (tileX / 4)] & 0xF) != 7) {
		return;
	}

	if (((u32)tile >> 0xF) == 1) {
		return;
	}

	{
		s32 sx = currentControllerStates[0].stick_x;
		if (sx >= 0) {
			stickX = sx;
		} else {
			stickX = -sx;
		}
	}
	{
		s32 sy = currentControllerStates[0].stick_y;
		if (sy >= 0) {
			stickY = sy;
		} else {
			stickY = -sy;
		}
	}
	if ((stickY + stickX) < 0x11) {
		return;
	}

	if (D_80052B34->flags & VEHICLE_FLAG_AIRBORNE) {
		return;
	}

	if (currentLevel != LEVEL_JAVA) {
		return;
	}

	*tilePtr = (tile & 0xFC3F) | 0x380;
	playerZCopy = playerZ;
	func_800DF9C8_EE978(playerX, (GetTerrainHeightFixed(playerX, playerZCopy) >> 8) + 0xA, playerZCopy, 0x78, 0, 0);

	if ((D_80052B34->typeIndex != VEHICLE_DEBUG_BUMP_TYPE_SLOT_7) || !(D_80052B34->forwardSpeed < 0.0f)) {
		randVal = func_800038E0_44E0();
		func_80102D00_111CB0(D_80052B34,
			(f32)(0x10 - ((randVal & 0xFF) / 8)),
			40.0f,
			(f32)(0x10 - ((func_800038E0_44E0() & 0xFF) / 8)));
	}

	D_80159320 |= 0x800;
	D_80052B34->pitchVelocity = 0x7FF - (func_800038E0_44E0() & 0xFFF);
	D_80052B34->yawVelocity = 0x7FF - (func_800038E0_44E0() & 0xFFF);
	D_80052B34->rollVelocity = 0x7FF - (func_800038E0_44E0() & 0xFFF);

	if (D_80052B34->typeIndex == VEHICLE_ADAM) {
		func_80124170_133120(playerX, (GetTerrainHeightFixed(playerX, playerZCopy) >> 8) + 0xA, playerZCopy, 0x64, 0x64, 0);
		func_80124118_1330C8(D_80052B34, 0x96);
	}
}

s32 func_800BC5DC_CB58C(s16 arg0) {
	s16 sp36;
	s16 sp34;
	s16 a1;
	s16 a3;
	u16 *tilePtr;
	s16 (*tiles)[256];

	sp36 = alienInstances[arg0].positionX;
	sp34 = alienInstances[arg0].positionZ;
	tiles = D_8014F8A0;
	a1 = (sp34 >> 8) + 0x80;
	a3 = (sp36 >> 8) + 0x80;
	tilePtr = (u16 *)&tiles[a1][a3];
	if (((s32)(((u32)*tilePtr << 0x16) >> 0x1C) >= 8) && ((s32)(((u32)*tilePtr << 0x16) >> 0x1C) < 0xD) &&
		((texBlockMap[(a1 / 4) * 0x40 + (a3 / 4)] & 0xF) == 7) && (((u32)*tilePtr >> 0xF) != 1)) {
		*tilePtr = (*tilePtr & 0xFC3F) | 0x380;
		func_800DF038_EDFE8(sp36, (GetTerrainHeightFixed(sp36, sp34) >> 8) + 0xA, sp34, 0x78, 0, 0);
		CreateColoredExplosionEffect(alienInstances[arg0].positionX, alienInstances[arg0].positionY, alienInstances[arg0].positionZ, (u16)alienTypes[alienInstances[arg0].typeIndex].collisionRadius, 0);
		RemoveAlien(arg0);
		return 1;
	}

	return 0;
}

void func_800BC760_CB710(s16 arg0, s16 arg1, s16 arg2, u8 arg3, s16 arg4) {
	s16 vertexIndex;
	s16 y;
	s16 x;
	u8 phase;
	u8 alpha;
	Unk80052B40 position;
	Unk80052B40 rotation;
	s32 groundHeight;
	s32 innerRadius;
	s32 outerRadius;

	D_80052B58 = 0x80;
	groundHeight = GetTerrainHeightFixed(arg0, arg2) >> 8;
	if (groundHeight < waterLevel) {
		groundHeight = waterLevel;
	}

	if ((groundHeight + 0xC8) < arg1) {
		innerRadius = (arg3 * 4) - ((s32)phase / 4);
		outerRadius = innerRadius + 0x3C;
	} else {
		innerRadius = (arg3 * 2) - ((s32)phase / 4);
		outerRadius = innerRadius + 0x1E;
	}

	if ((u32)((u32)D_80052A8C & 0x1FU) >= 0x11) {
		phase = 0x20 - ((u32)D_80052A8C & 0x1FU);
	} else {
		phase = ((u32)D_80052A8C & 0x1FU);
	}

	gSPSetGeometryMode(displayListCursor++, G_CULL_BACK);

	position.unk0 = arg0;
	position.unk2 = arg1;
	position.unk4 = arg2;
	rotation.unk0 = arg4;
	rotation.unk2 = 0;
	rotation.unk4 = 0;
	func_800039D0_45D0(&position, &rotation, NULL, matrixCursor);

	gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_PUSH | G_MTX_MUL | G_MTX_MODELVIEW);

	vertexCursor->v.ob[0] = 0;
	vertexCursor->v.ob[1] = 0;
	vertexCursor->v.ob[2] = 0x1C;
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = 0;
	vertexCursor->v.tc[1] = 0;
	vertexCursor->v.cn[0] = 0xFF - (phase * 7);
	vertexCursor->v.cn[1] = 0xFF - (phase * 5);
	vertexCursor->v.cn[2] = 0xFF;
	vertexCursor->v.cn[3] = 0;
	vertexIndex = 0; vertexCursor++;


	arg4 = 0;

	for (; vertexIndex < 10; vertexIndex++) {

		x = (s16)(s32)((((f32)coss(((D_80052A8C * 0x64) + ((vertexIndex << 0x10) / 10))) * (1.0 / 32768.0)) * (f64)innerRadius) + arg4);
		x = (s16)(s32)((((f32)coss((((vertexIndex << 0x10) / 3) + (D_80052A8C * 0x708))) * (1.0 / 32768.0)) * 14.0) + (f64)x);
		y = (s16)(s32)((((f32)sins(((D_80052A8C * 0x64) + ((vertexIndex << 0x10) / 10))) * (1.0 / 32768.0)) * (f64)innerRadius) + arg4);
		y = (s16)(s32)((((f32)sins((((vertexIndex << 0x10) / 3) + (D_80052A8C * 0x708))) * (1.0 / 32768.0)) * 14.0) + (f64)y);

		if (D_80052B58 < (phase * 4) + 0x64) {
			alpha = D_80052B58;
		} else {
			alpha = (phase * 4) + 0x64;
		}

		vertexCursor->v.ob[0] = x;
		vertexCursor->v.ob[1] = y;
		vertexCursor->v.ob[2] = 0x1C;
		vertexCursor->v.flag = 0;
		vertexCursor->v.tc[0] = 0;
		vertexCursor->v.tc[1] = 0;
		vertexCursor->v.cn[0] = 0xDC;
		vertexCursor->v.cn[1] = 0xE6;
		vertexCursor->v.cn[2] = 0xFF;
		vertexCursor->v.cn[3] = alpha;
		vertexCursor++;
	}

	for (vertexIndex = 0; vertexIndex < 10; vertexIndex++) {

		x = (s16)(s32)((((f32)coss(((D_80052A8C * 0x64) + ((vertexIndex << 0x10) / 10))) * (1.0 / 32768.0)) * (f64)outerRadius) + arg4);
		x = (s16)(s32)((((f32)coss((((vertexIndex << 0x10) / 3) + (D_80052A8C * 0x708))) * (1.0 / 32768.0)) * 7.0) + (f64)x);
		y = (s16)(s32)((((f32)sins(((D_80052A8C * 0x64) + ((vertexIndex << 0x10) / 10))) * (1.0 / 32768.0)) * (f64)outerRadius) + arg4);
		y = (s16)(s32)((((f32)sins((((vertexIndex << 0x10) / 3) + (D_80052A8C * 0x708))) * (1.0 / 32768.0)) * 7.0) + (f64)y);

		if (D_80052B58 < 0xB4 - (phase * 6)) {
			alpha = D_80052B58;
		} else {
			alpha = 0xB4 - (phase * 6);
		}

		if (!(vertexIndex & 1)) {
			vertexCursor->v.ob[0] = x;
			vertexCursor->v.ob[1] = y;
			vertexCursor->v.ob[2] = 3;
			vertexCursor->v.flag = 0;
			vertexCursor->v.tc[0] = 0;
			vertexCursor->v.tc[1] = 0;
			vertexCursor->v.cn[0] = 0x47;
			vertexCursor->v.cn[1] = 0x0A;
			vertexCursor->v.cn[2] = 0xD4;
			vertexCursor->v.cn[3] = alpha;
		} else {
			vertexCursor->v.ob[0] = x;
			vertexCursor->v.ob[1] = y;
			vertexCursor->v.ob[2] = 3;
			vertexCursor->v.flag = 0;
			vertexCursor->v.tc[0] = 0;
			vertexCursor->v.tc[1] = 0;
			vertexCursor->v.cn[0] = 0x62;
			vertexCursor->v.cn[1] = 0xEF;
			vertexCursor->v.cn[2] = 0xFF;
			vertexCursor->v.cn[3] = alpha;
		}
		vertexCursor++;
	}

	gSPVertex(displayListCursor++, K0_TO_PHYS(vertexCursor - 0x15), 21, 0);
	for (vertexIndex = 1; vertexIndex < 10; vertexIndex++) {
		gSP1Triangle(displayListCursor++, 0, vertexIndex, vertexIndex + 1, 0);
	}
	gSP1Triangle(displayListCursor++, 0, 10, 1, 0);

	for (vertexIndex = 1; vertexIndex < 10; vertexIndex++) {
		gSP2Triangles(displayListCursor++, vertexIndex + 1, vertexIndex, vertexIndex + 10, 0, vertexIndex + 10, vertexIndex + 11, vertexIndex + 1, 0);
	}
	gSP2Triangles(displayListCursor++, 1, 10, 20, 0, 20, 11, 1, 0);

	rotation.unk0Unsigned = 0x8000;
	rotation.unk2 = 0;
	rotation.unk4 = 0;
	func_800039D0_45D0(NULL, &rotation, NULL, matrixCursor);
	gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_PUSH | G_MTX_MUL | G_MTX_MODELVIEW);

	gSPVertex(displayListCursor++, K0_TO_PHYS(vertexCursor - 0x15), 21, 0);
	for (vertexIndex = 1; vertexIndex < 10; vertexIndex++) {
		gSP1Triangle(displayListCursor++, 0, vertexIndex, vertexIndex + 1, 0);
	}
	gSP1Triangle(displayListCursor++, 0, 10, 1, 0);

	for (vertexIndex = 1; vertexIndex < 10; vertexIndex++) {
		gSP2Triangles(displayListCursor++, vertexIndex + 1, vertexIndex, vertexIndex + 10, 0, vertexIndex + 10, vertexIndex + 11, vertexIndex + 1, 0);
	}
	gSP2Triangles(displayListCursor++, 1, 10, 20, 0, 20, 11, 1, 0);

	gDPPipeSync(displayListCursor++);
	gSPPopMatrix(displayListCursor++, G_MTX_MODELVIEW);
	gSPPopMatrix(displayListCursor++, G_MTX_MODELVIEW);
	gSPClearGeometryMode(displayListCursor++, G_CULL_BACK);
}


// US func_800BD20C_CC1BC (src: GUESS, medium)
// EU func_800BD23C_CCD1C
void OpenLaunchedBeaconGates(void)
{
	u8 beaconIndex;
	u8 gateIndex;

	for (beaconIndex = 0; beaconIndex < beaconsDeployed; beaconIndex++)
	{
		for (gateIndex = 0; gateIndex < 0x10; gateIndex++)
		{
			if ((D_80147F00_156EB0[currentLevel - 1][beaconIndex] & (1 << gateIndex)) &&
				D_8003E0FC_3ECFC[currentLevel - 1][gateIndex].openness != 0x50)
			{
				D_8003E0FC_3ECFC[currentLevel - 1][gateIndex].openness =
					((-D_8003E0FC_3ECFC[currentLevel - 1][gateIndex].openness < D_8003E0FC_3ECFC[currentLevel - 1][gateIndex].openness
					  ? D_8003E0FC_3ECFC[currentLevel - 1][gateIndex].openness
					  : -D_8003E0FC_3ECFC[currentLevel - 1][gateIndex].openness) + 1);
			}
		}
	}
}

// US func_800BD2F4_CC2A4
void CloseCurrentLevelGates(void)
{
  u8 i;
  for (i = 0;i < 8;i++)
  {
	D_8003E0FC_3ECFC[currentLevel - 1][i].openness = 0;
  }
  OpenLaunchedBeaconGates();
}

// A gate is a portal through the shield wall
// US func_800BD360_CC310
void DisplayGates(void)
{
	u8 i;
	s16 sp88[2];

	if (currentLevel == LEVEL_COMET)
	{
		return;
	}

	gDPSetRenderMode(displayListCursor++,
		Z_CMP | Z_UPD | IM_RD | CLR_ON_CVG | CVG_DST_WRAP | ZMODE_XLU | FORCE_BL | G_RM_PASS,
		Z_CMP | Z_UPD | IM_RD | CLR_ON_CVG | CVG_DST_WRAP | ZMODE_XLU | FORCE_BL | GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_1MA));
	gSPClearGeometryMode(displayListCursor++, G_FOG | G_LIGHTING);
	gDPSetCombineMode(displayListCursor++, G_CC_SHADE, G_CC_PASS2);
	gDPPipeSync(displayListCursor++);

	for (i = 0; i < 8; i++)
	{
		if (D_8003E0FC_3ECFC[currentLevel - 1][i].unk9 == 2)
		{
			if (D_8003E0FC_3ECFC[currentLevel - 1][i].openness == 0)
			{
				return;
			}
			return;
		}

		sp88[1] = D_8003E0FC_3ECFC[currentLevel - 1][i].xPosition << 8;
		sp88[0] = D_8003E0FC_3ECFC[currentLevel - 1][i].zPosition << 8;
		if (func_800BB3D0_CA380(
			loadWindowCenterX - 0x800,
			loadWindowCenterZ - 0x900,
			loadWindowCenterX + 0x700,
			loadWindowCenterZ + 0x700,
			&sp88[1],
			&sp88[0],
			&sp88[1],
			&sp88[0]) != 0)
		{
			if (func_800B93AC_C835C(
				D_8003E0FC_3ECFC[currentLevel - 1][i].xPosition << 8,
				D_8003E0FC_3ECFC[currentLevel - 1][i].zPosition << 8,
				0xA0,
				(s16)(s32)D_80052B2C->unk0,
				(s32)D_80052B2C->unk8,
				0x4000 - cameraViewYaw) != 0)
			{
				s8 v1;
				s32 a0;
				s32 absAnim;
				s16 gateY;

				GetTerrainHeightFixed(
					D_8003E0FC_3ECFC[currentLevel - 1][i].xPosition << 8,
					D_8003E0FC_3ECFC[currentLevel - 1][i].zPosition << 8);

				gateY = D_8003E0FC_3ECFC[currentLevel - 1][i].yPosition;
				v1 = D_8003E0FC_3ECFC[currentLevel - 1][i].openness;
				a0 = -v1;
				if (a0 < v1)
				{
					absAnim = v1;
				}
				else
				{
					absAnim = a0;
				}

				func_800BC760_CB710(
					D_8003E0FC_3ECFC[currentLevel - 1][i].xPosition << 8,
					gateY,
					D_8003E0FC_3ECFC[currentLevel - 1][i].zPosition << 8,
					(u8)absAnim,
					(D_8003E0FC_3ECFC[currentLevel - 1][i].unk9 << 14) + 0x4000);
			}
		}
	}

	gSPSetGeometryMode(displayListCursor++, G_FOG | G_LIGHTING);
	gDPPipeSync(displayListCursor);
}

// Is target outside all open gates
s32 func_800BD688_CC638(s16 targetX, s16 targetY, s16 targetZ, VehicleInstance *vehicle)
{
	s16 i;
	s16 dist;
	s32 x;
	s32 y;
	s32 z;
	s32 absX;
	s32 absY;
	s32 absZ;
	s32 height;
	u32 distSq;
	height = GetTerrainHeightFixed(targetX, targetZ) >> 8;
	if (height < waterLevel)
	{
		height = waterLevel;
	}
	if (vehicle != D_80052B34)
	{
		return 1; // Target is not player
	}
	for (i = 0; i < 8; i++)
	{
		if (D_8003E0FC_3ECFC[currentLevel - 1][i].openness != 0x50)
		{
			continue; // Gate is not fully open
		}
		x = (D_8003E0FC_3ECFC[currentLevel - 1][i].xPosition << 8) - targetX;
		absX = x >= 0 ? x : -x;
		z = (D_8003E0FC_3ECFC[currentLevel - 1][i].zPosition << 8) - targetZ;
		absZ = z >= 0 ? z : -z;
		y = D_8003E0FC_3ECFC[currentLevel - 1][i].yPosition - targetY;
		absY = y >= 0 ? y : -y;
		distSq = ((absX * absX) + (absZ * absZ)) + (absY * absY);
		dist = sqrtf(distSq);
		if (dist >= 0xFAU)
		{
			if (dist >= 0x1F4U)
			{
				continue;
			}
			if ((height + 0xC8) >= D_8003E0FC_3ECFC[currentLevel - 1][i].yPosition)
			{
				continue;
			}
		}
		return 0;
	}

	return 1;
}

// Expand opening gates and change level bounds if player passes through
void func_800BD8B8_CC868(void) {
	u8 i;
	s8 state;
	s32 absX;
	s32 absZ;
	s32 diff;
	s32 gateX;
	s32 gateZ;

	if (currentLevel == LEVEL_COMET) {
		return;
	}

	if (D_801591AC == 5) {
		currentShieldWallIndex = func_800B0F20_BFED0(D_80052B34->positionX, D_80052B34->positionZ);
		SetCurrentShieldWallBounds();
		func_800FAC90_109C40();
	}

	for (i = 0; i < 8; i++) {
		if (D_8003E0FC_3ECFC[currentLevel - 1][i].unk9 == 2) {
			return;
		}

		state = D_8003E0FC_3ECFC[currentLevel - 1][i].openness;
		if ((state != 0) && (state < 0x50)) {
			D_8003E0FC_3ECFC[currentLevel - 1][i].openness = state + 4;
			state = D_8003E0FC_3ECFC[currentLevel - 1][i].openness;
			D_8003E0FC_3ECFC[currentLevel - 1][i].openness = state - (state % 2);
			state = D_8003E0FC_3ECFC[currentLevel - 1][i].openness;
		}

		if (state >= 0x50) {
			gateX = D_8003E0FC_3ECFC[currentLevel - 1][i].xPosition << 8;
			diff = D_80052B34->positionX - gateX;
			if (diff >= 0) {
				absX = diff;
			} else {
				absX = -diff;
			}
			if (absX < 0xFA) {
				gateZ = D_8003E0FC_3ECFC[currentLevel - 1][i].zPosition << 8;
				diff = D_80052B34->positionZ - gateZ;
				if (diff >= 0) {
					absZ = diff;
				} else {
					absZ = -diff;
				}
				if (absZ < 0xFA) {
					if (D_8003E0FC_3ECFC[currentLevel - 1][i].unk9 == 1) {
						if (gateZ < D_80052B34->positionZ) {
							currentShieldWallIndex = D_8003E0FC_3ECFC[currentLevel - 1][i].unk8;
						} else {
							currentShieldWallIndex = D_8003E0FC_3ECFC[currentLevel - 1][i].unk7;
						}
					} else if (gateX < D_80052B34->positionX) {
						currentShieldWallIndex = D_8003E0FC_3ECFC[currentLevel - 1][i].unk8;
					} else {
						currentShieldWallIndex = D_8003E0FC_3ECFC[currentLevel - 1][i].unk7;
					}
					SetCurrentShieldWallBounds();
					func_800FAC90_109C40();
					D_8013D9A8_14C958.halves.high = 30;
				}
			}
		}
	}

	if (D_8013D9A8_14C958.halves.high > 0) {
		D_8013D9A8_14C958.halves.high -= 1;
	}
}

// US func_800BDAF4_CCAA4
void openCurrentStageGate(void) {
	u8 stage;
	GateEntry *gate;
	s32 gateState;
	s32 absGateState;
	s16 x;
	s16 z;
	s16 y;

	for (stage = 0; stage < 0x10; stage++) {
		if (!(D_80147F00_156EB0[currentLevel][currentShieldWallIndex - 6] & (1 << stage))) {
			continue;
		}

		gate = &D_8003E0FC_3ECFC[currentLevel][stage];
		gateState = gate[-8].openness;
		if (gateState == 0x50) {
			continue;
		}

		if ((-gateState) < gateState) {
			absGateState = gateState;
		} else {
			absGateState = -gateState;
		}

		gate[-8].openness = absGateState + 1;
		x = gate[-8].xPosition << 8;
		y = gate[-8].yPosition;
		z = gate[-8].zPosition << 8;
		func_800DEE5C_EDE0C(x, y, z, 0x64, 3);
		func_800DEE5C_EDE0C(x, y, z, 0x32, 3);
		CreateLightningWithImpactBubbleEffect(x, y, z, 0x1F4, 0xC8, 0xC8, 0xFA);
	}
}

void func_800BDDA0_CCD50(void) {
	D_80151DD0 = 0;
	D_8013D9AC_14C95C = 0;
}

// called thru Black Adam's death - trigger visual effects thru state 3 of func_800BDDCC
void func_800BDDB4_CCD64(void) {
	D_80151DD0 = 3;
	D_8013D9AC_14C95C = 0;
}

// compare current Human Meter against Max Human Count - game over and endgame effects
void func_800BDDCC_CCD7C(void) {
	s16 buildingIndex;
	s16 x;
	s16 z;
	EffectRgb color;
	Vec2_S16 position;
	s32 value;
	if ((D_80151DD0 == 0) && (D_8013D9AC_14C95C == 0)) {
		if ((D_8004816A >= ((u8)D_800314C4 - 2)) || (func_8000726C_7E6C(0x33) != 0)) { // when human meter is 2 away from max human count..
			D_80151DD0 = 1; // set state 1 (save beacons disabled here onwards via check in func_800A5A50)
			D_8013D9AC_14C95C = 0x40;
		}
	} else {
		if ((D_80151DD0 == 1) && (D_8013D9AC_14C95C == 0)) {
			if ((D_8004816A >= ((u8)D_800314C4 - 1)) || (func_8000726C_7E6C(0x33) != 0)) { // when human meter is 1 away from max human count...
				D_80151DD0 = 2; // set state 2
				D_8013D9AC_14C95C = 0x40;
			}
		} else if ((D_80151DD0 == 2) && (D_8013D9AC_14C95C == 0)) {
			if ((D_8004816A >= (u8)D_800314C4) || (func_8000726C_7E6C(0x33) != 0)) { // if human meter has reached max human count... bad things
				D_80151DD0 = 3; // set state 3
				D_8013D9AC_14C95C = 0x96; // timer ~7.5 seconds
				func_800755E0_84590(); // clear all missions/dialogue
				buildingIndex = 0xFE;
				do {
					buildingInstances[buildingIndex].hitPoints = 0; // destroy all buildings
					func_8011BB94_12AB44(buildingIndex, 1);
				value = buildingIndex;
					buildingIndex--;
				} while (value);
				func_80087F08_96EB8(); // remove all active aliens
			}
		} else if ((D_80151DD0 == 3) && (D_8013D9AC_14C95C == 0) && (currentLevel != LEVEL_COMET)) { // Game Over effects only if not on comet (Black Adam death jumps to state 3 for visual effects only)
			func_80006DAC_79AC(0x64, 0); // start frontend/game over screen countdown ~5 seconds
			func_80123AC4_132A74(D_80052B34); // kill active player vehicle
			func_80123AC4_132A74(D_80052B34); // kill active player vehicle again ensuring Adam dies
			func_800DFBA8_EEB58(D_80052B34->positionX, D_80052B34->positionY, D_80052B34->positionZ, 0xFA, 6); // player-centered explosion effects
			D_80151DD0 = 4;
		}
	}

	if ((D_80151DD0 == 3) && (D_8013D9AC_14C95C == 0x28) && (currentLevel != LEVEL_COMET)) { // call pre-Game Over dialogue only if not on comet (Black Adam death jumps to state 3 for visual effects only)
		PlayDialogue(0xE5);
	}

	if (D_8013D9AC_14C95C != 0) {
		D_8013D9AC_14C95C = D_8013D9AC_14C95C - 1;
	}

	// 2 away from max human count - random white splash visual effects on ground only
	if ((D_80151DD0 == 1) && ((D_80052A8C % 5U) == 0)) {
		x = ((func_800038E0_44E0() / 32) + D_80052B34->positionX) - 0x404;
		z = ((func_800038E0_44E0() / 32) + D_80052B34->positionZ) - 0x404;
		value = GetTerrainHeightFixed(x, z);
		CreateDirectionalSparksEffect(x, (s16)(value >> 8), z, 0, 0x7F, 0, 0x32, 0xA0, (func_800038E0_44E0() % 5) + 5,
						  0xA, 0xFF, 0xFF, 0xFF);
	}

	if (D_80151DD0 == 2) { // 1 away from max human count
		value = D_80052A8C;
		// random white splash effects on the ground
		if (((u32)value % 3U) == 0) {
			x = ((func_800038E0_44E0() / 32) + D_80052B34->positionX) - 0x404;
			z = ((func_800038E0_44E0() / 32) + D_80052B34->positionZ) - 0x404;
			value = GetTerrainHeightFixed(x, z);
			CreateDirectionalSparksEffect(x, (s16)(value >> 8), z, 0, 0x7F, 0, 0x50, 0xA0, (func_800038E0_44E0() % 10) + 5,
							  0xA, 0xFF, 0xFF, 0xFF);
			value = D_80052A8C;
		}

		// random explosion visual effects on the ground
		if (((u32)value % 9U) == 0) {
			x = ((func_800038E0_44E0() / 32) + D_80052B34->positionX) - 0x404;
			z = ((func_800038E0_44E0() / 32) + D_80052B34->positionZ) - 0x404;
			func_800DF9C8_EE978(x, (s16)(GetTerrainHeightFixed(x, z) >> 8), z, 0x32, 0, 0);
		}
	}
	if ((D_80151DD0 == 3) || (D_80151DD0 == 4)) { // at max human meter and after Black Adam death
		value = D_80052A8C;
		// random expanding light ring visual effects on the ground
		if ((value & 7) == 0) {
			position.x = ((func_800038E0_44E0() / 32) + D_80052B34->positionX) - 0x404;
			position.z = ((func_800038E0_44E0() / 32) + D_80052B34->positionZ) - 0x404;
			color.r = (func_800038E0_44E0() / 512) + 0x7F;
			color.g = (func_800038E0_44E0() / 512) + 0x7F;
			color.b = (func_800038E0_44E0() / 512) + 0x7F;
			CreateLandRingEffect(&position, 0x1E, 0x1F4, 0xFF, &color.r, 0x50, 0xA, 0);
			value = D_80052A8C;
		}

		// random explosion visual effects on the ground
		if (((u32)value % 5U) == 0) {
			x = ((func_800038E0_44E0() / 32) + D_80052B34->positionX) - 0x404;
			z = ((func_800038E0_44E0() / 32) + D_80052B34->positionZ) - 0x404;
			value = GetTerrainHeightFixed(x, z);
			func_800DF9C8_EE978(x, (s16)(value >> 8), z, (func_800038E0_44E0() % 0x32) + 0x3C, 0, 0);
			value = D_80052A8C;
		}

		// random lightning visual effects
		if (((u32)value % 10U) == 3) {
			x = ((func_800038E0_44E0() / 32) + D_80052B34->positionX) - 0x404;
			z = ((func_800038E0_44E0() / 32) + D_80052B34->positionZ) - 0x404;
			value = GetTerrainHeightFixed(x, z);
			
			CreateLightningEffect(x, (s16)(value >> 8), z, x, (s16)(value >> 8) + 0xBB8, z, 0xD);
		}
	}
}

/* Blend the landscape palette during the human-meter game-over effects. */
void func_800BE5C0_CD570(void) {
	u8 red;
	u8 green;
	u8 blue;
	s16 i;
	u16 colorA;
	u16 colorB;
	u16 *colors;

	if (D_80151DD0 == 0) {
		return;
	}

	if (D_80151DD0 == 2) {
		ReloadTerrainRing(D_8014F89C, D_8014F89D, (u8 *)postData, 0);
		if (D_8013D9AC_14C95C != 0) {
			colors = D_802D4AD0;
			for (i = 0; i < 0x100; i++) {
				func_80004A38_5638(i, &red, &green, &blue);
				colors[i] = (InterpolateFixedS32(red / 2, red, D_8013D9AC_14C95C, 0x40) << 11);
				colors[i] += (InterpolateFixedS32(green / 2, green, D_8013D9AC_14C95C, 0x40) << 6);
				colors[i] += (InterpolateFixedS32(blue / 2, blue, D_8013D9AC_14C95C, 0x40) * 2);
			}

			func_80004A38_5638(skyBackDrop, &red, &green, &blue);
			colorA = (InterpolateFixedS32(red / 2, red, D_8013D9AC_14C95C - 1, 0x40) << 11);
			colorA += (InterpolateFixedS32(green / 2, green, D_8013D9AC_14C95C - 1, 0x40) << 6);
			colorA += (InterpolateFixedS32(blue / 2, blue, D_8013D9AC_14C95C - 1, 0x40) * 2);

			func_80004A38_5638(D_802D48CF, &red, &green, &blue);
			colorB = (InterpolateFixedS32(red / 2, red, D_8013D9AC_14C95C - 1, 0x40) << 11);
			colorB += (InterpolateFixedS32(green / 2, green, D_8013D9AC_14C95C - 1, 0x40) << 6);
			colorB += (InterpolateFixedS32(blue / 2, blue, D_8013D9AC_14C95C - 1, 0x40) * 2);

			func_800049D4_55D4(colorA, colorB);
			leoInitUnit_atten();

			D_80047743 = InterpolateFixedS32(D_800313E8_31FE8 / 2, D_800313E8_31FE8, D_8013D9AC_14C95C, 0x40);
			D_80047744 = InterpolateFixedS32(D_800313EC_31FEC / 2, D_800313EC_31FEC, D_8013D9AC_14C95C, 0x40);
			D_80047745 = InterpolateFixedS32(D_800313F0_31FF0 / 2, D_800313F0_31FF0, D_8013D9AC_14C95C, 0x40);
		}
	}

	if ((D_80151DD0 == 3) || (D_80151DD0 == 4)) {
		ReloadTerrainRing(D_8014F89C, D_8014F89D, (u8 *)postData, 0);
		if (D_8013D9AC_14C95C != 0) {
			colors = D_802D4AD0;
			for (i = 0; i < 0x100; i++) {
				func_80004A38_5638(i, &red, &green, &blue);
				colors[i] = (InterpolateFixedS32(0, red / 2, D_8013D9AC_14C95C, 0x96) << 11);
				colors[i] += (InterpolateFixedS32(0, green / 2, D_8013D9AC_14C95C, 0x96) << 6);
				colors[i] += (InterpolateFixedS32(0, blue / 2, D_8013D9AC_14C95C, 0x96) * 2);
			}

			func_80004A38_5638(skyBackDrop, &red, &green, &blue);
			colorA = (InterpolateFixedS32(0, red / 2, D_8013D9AC_14C95C - 1, 0x96) << 11);
			colorA += (InterpolateFixedS32(0, green / 2, D_8013D9AC_14C95C - 1, 0x96) << 6);
			colorA += (InterpolateFixedS32(0, blue / 2, D_8013D9AC_14C95C - 1, 0x96) * 2);

			func_80004A38_5638(D_802D48CF, &red, &green, &blue);
			colorB = (InterpolateFixedS32(0, red / 2, D_8013D9AC_14C95C - 1, 0x96) << 11);
			colorB += (InterpolateFixedS32(0, green / 2, D_8013D9AC_14C95C - 1, 0x96) << 6);
			colorB += (InterpolateFixedS32(0, blue / 2, D_8013D9AC_14C95C - 1, 0x96) * 2);

			func_800049D4_55D4(colorA, colorB);
			leoInitUnit_atten();

			D_80047743 = InterpolateFixedS32(0, D_800313E8_31FE8 / 2, D_8013D9AC_14C95C, 0x96);
			D_80047744 = InterpolateFixedS32(0, D_800313EC_31FEC / 2, D_8013D9AC_14C95C, 0x96);
			D_80047745 = InterpolateFixedS32(0, D_800313F0_31FF0 / 2, D_8013D9AC_14C95C, 0x96);
		}
	}
}

void func_800BECE0_CDC90(void) {
	D_8013D9B0_14C960 = 0x4B;
}

void func_800BECF0_CDCA0(void) {
	D_8013D9B0_14C960 = 0x4B;
	D_8013D9B4_14C964 = 1;
}

void func_800BED0C_CDCBC(void) {
	D_8013D9B0_14C960 = 1;
	D_8013D9B4_14C964 = 0;
}

void func_800BED24_CDCD4(void) {
	D_8013D9B4_14C964 = 0;
}

void func_800BED30_CDCE0(void) {
	f32 lightFactor;
	u8 red;
	u8 green;
	u8 blue;
	u16 firstColor;
	s16 timer;
	PaletteFadeWork work;

	if ((u32)D_8013D9B0_14C960 > 0U) {
		if (D_8013D9B0_14C960 >= 0x3D) {
			timer = D_8013D9B0_14C960 - 0x3C;
			lightFactor = ((1.0 - ((f32)coss((((timer / 15.0f) * 32768.0f))) * (1.0 / 32768.0))) / 2);
		} else {
			work.timer = D_8013D9B0_14C960;
			lightFactor = ((((f32)coss((((work.timer / 60.0f) * 32768.0f))) * (1.0 / 32768.0)) + 1.0) / 2);
		}

		FadeSkyPalette(lightFactor);

		if ((D_8013D9B0_14C960 - 1) >= 0x3D) {
			work.timer = D_8013D9B0_14C960 - 0x3D;
			lightFactor = ((1.0 - ((f32)coss((((work.timer / 15.0f) * 32768.0f))) * (1.0 / 32768.0))) / 2);
		} else {
			if (D_8013D9B0_14C960 > 0) {
				timer = (D_8013D9B0_14C960 - 1);
			} else {
				timer = (s16)D_8013D9B0_14C960;
			}
			lightFactor = ((((f32)coss((((timer / 60.0f) * 32768.0f))) * (1.0 / 32768.0)) + 1.0) / 2);
		}
		func_80004A38_5638(skyBackDrop, &red, &green, &blue);
		
		if (D_8013D9B4_14C964 != 0) {
			red = ((red >> 1) + ((lightFactor * (f32)(u32)red) / 2));
			green = ((green >> 1) + ((lightFactor * (f32)(u32)green) / 2));
			blue = (u32)((blue >> 1) + ((lightFactor * (f32)(u32)blue) / 2));
		} else {
			red = ((red >> 2) + ((lightFactor * (f32)(u32)red) * 0.75));
			green = ((green >> 2) + ((lightFactor * (f32)(u32)green) * 0.75));
			blue = ((blue >> 2) + ((lightFactor * (f32)(u32)blue) * 0.75));
		}
		firstColor = red << 11;
		firstColor += green << 6;
		firstColor += blue * 2;
		func_80004A38_5638(D_802D48CF, &red, &green, &blue);
		
		if (D_8013D9B4_14C964 != 0) {
			red = ((red >> 1) + ((lightFactor * (f32)(u32)red) / 2));
			green = ((green >> 1) + ((lightFactor * (f32)(u32)green) / 2));
			blue = (u32)((blue >> 1) + ((lightFactor * (f32)(u32)blue) / 2));
		} else {
			red = ((red >> 2) + ((lightFactor * (f32)(u32)red) * 0.75));
			green = ((green >> 2) + ((lightFactor * (f32)(u32)green) * 0.75));
			blue = ((blue >> 2) + ((lightFactor * (f32)(u32)blue) * 0.75));
		}
		work.color = red << 11;
		work.color += green << 6;
		work.color += blue * 2;
		func_800049D4_55D4(firstColor, work.color);
		leoInitUnit_atten();
		if (D_8013D9B4_14C964 != 0) {

			D_80047743 = (u32)((D_800313E8_31FE8 >> 1) + (((f32)(u32)D_800313E8_31FE8 * lightFactor) / 2));
			D_80047744 = (u32)((D_800313EC_31FEC >> 1) + (((f32)(u32)D_800313EC_31FEC * lightFactor) / 2));
			D_80047745 = (u32)((D_800313F0_31FF0 >> 1) + (((f32)(u32)D_800313F0_31FF0 * lightFactor) / 2));
		} else {

			D_80047743 = (u32)((D_800313E8_31FE8 >> 2) + (((f32)(u32)D_800313E8_31FE8 * lightFactor) * 0.75));
			D_80047744 = (u32)((D_800313EC_31FEC >> 2) + (((f32)(u32)D_800313EC_31FEC * lightFactor) * 0.75));
			D_80047745 = (u32)((D_800313F0_31FF0 >> 2) + (((f32)(u32)D_800313F0_31FF0 * lightFactor) * 0.75));
		}
		/* The darkening is applied when the terrain is drawn, so only its factor changes here; the
		 * ring colors no longer depend on it. */
		UpdateTerrainFade();
		if (((u32)D_8013D9B0_14C960 > 0U) && (gameplayMode == GAMEPLAY_MODE_NORMAL) && ((D_8013D9B4_14C964 == 0) || (D_8013D9B0_14C960 >= 0x3D))) {
			D_8013D9B0_14C960 -= 1;
			if (D_8013D9B0_14C960 >= 0x24) {
				func_80137468_146418(-1, 0x21);
			}
		}
	}
}

void func_800C0678_CF628(void) {
	static u8 flashCount = 0;
	s16 var_a1;
	s16 delta[1];
	s32 temp_v1;
	u16 color;
	f32 sp30;
	s32 pad;
	s32 clamp;
	s32 remaining;
	var_a1 = D_8013DAFC_14CAAC[0];
	if (var_a1 == -1) {
		if (D_8013D9CC_14C97C != 0) {
			flashCount = 2;
		} else {
			flashCount = (func_800038E0_44E0() % 2) + 2;
		}
		D_8013D9C0_14C970[0] += 8;
		var_a1 = D_8013D9C0_14C970[0];
		D_80152B7C = D_800313F8_31FF8;
		D_8013DB08_14CAB8 = 1;
	}
	remaining = D_8013D9C0_14C970[0];
	D_8013DAFC_14CAAC[0] = (u16)var_a1;
	if ((var_a1 - 8) < remaining) {
		delta[0] = var_a1 - remaining;
		sp30 = (f32)((f64)(f32)D_8013D9C4_14C974[0] * 0.001953125);
		temp_v1 = (s16)(s32)(200.0f - (100.0f * sp30)) - (delta[0] * 0xF);
		D_8013DAFC_14CAAC[0] = var_a1;
		if (temp_v1 < 0) {
			D_80047743 = 0;
		} else {
			D_80047743 = temp_v1;
		}
		if (temp_v1 < 0) {
			D_80047744 = 0;
		} else {
			D_80047744 = temp_v1;
		}
		if (temp_v1 < 0) {
			D_80047745 = 0;
		} else {
			D_80047745 = temp_v1;
		}
		temp_v1 = (s16)(s32)(28.0f - (10.0f * sp30)) - delta[0];
		clamp = temp_v1 < 0 ? 0 : temp_v1;
		color = clamp << 11;
		clamp = temp_v1 < 0 ? 0 : temp_v1;
		color += clamp << 6;
		clamp = temp_v1 < 0 ? 0 : temp_v1;
		color += clamp * 2;
		if (delta[0] * delta[0]) {} func_800049D4_55D4(color, color);
		remaining = 7 - delta[0];
		D_800313F8_31FF8 = D_80152B7C - ((s16)(s32)((f64)(f32)remaining * (1.0 - (f64)sp30)) * 0x32);
		D_8013D9C8_14C978 = 1;
		UpdateTerrainRingColors_S16(D_8014F89C, (var_a1 = D_8014F89D), (u8 *)postData, 0);
		if ((remaining == 7) && (flashCount > 0U)) {
			flashCount--;
		}
		remaining = ((volatile s16 *)D_8013D9C0_14C970)[0];
		var_a1 = D_8013DAFC_14CAAC[0];
		if (var_a1 == (remaining + 7)) {
			D_8013DB04_14CAB4 = 1;
			if (flashCount != 0) {
				D_8013D9C0_14C970[0] = remaining + 8;
				var_a1 = D_8013D9C0_14C970[0];
				var_a1--;
				D_8013DAFC_14CAAC[0] = var_a1;
			}
		} else if (*(u8 *)&flashCount != 0) { // a separate read of flashCount, not reused from the decrement above
			if ((u32)(func_800038E0_44E0() % 8) < 1U) {
				D_8013D9C0_14C970[0] += 8;
				var_a1 = D_8013D9C0_14C970[0];
				var_a1--;
				D_8013DAFC_14CAAC[0] = var_a1;
			}
		}
	}
	if (((D_8013D9CC_14C97C != 0) && (D_8013DB08_14CAB8 != 0)) || ((D_8013D9CC_14C97C == 0) && (D_8013D9C0_14C970[0] <= 0))) {
		s16 angle;
		sp30 = (f32)(((f32)D_8013D9C4_14C974[0] * 0.00390625 > 1.0) ? 1.0 : ((f32)D_8013D9C4_14C974[0] * 0.00390625));
		angle = func_80136ECC_145E7C(-0x4000, 0, -0x8000);
		D_8013DB08_14CAB8 = 0;
		if (currentShieldWallIndex == 3) {
			if (D_8013D9CC_14C97C != 0) {
				func_80014A3C_1563C(0, 0xE8, 0.0f, angle,
					(f32)(0.1 + (0.2 - ((f64)sp30 * 0.2))));
			} else {
				func_80014A3C_1563C(0, 0xE8, (f32)(D_8013D9C4_14C974[0] * 5), angle,
					(f32)(0.1 + (0.2 - ((f64)sp30 * 0.2))));
			}
		} else {
			func_80014A3C_1563C(0, 0xE8, (f32)(D_8013D9C4_14C974[0] * 5), angle, 0.1f);
		}
	}
	if ((D_8013DB04_14CAB4 != 0) || ((remaining = D_8013D9C0_14C970[0]) <= 0)) {
		remaining = D_80151DD0;
		if (remaining == 2) {
			D_80047743 = (s32)D_800313E8_31FE8 / 2;
			D_80047744 = (s32)D_800313EC_31FEC / 2;
			D_80047745 = (s32)D_800313F0_31FF0 / 2;
		} else if (remaining == 3) {
			D_80047743 = 0;
			D_80047744 = 0;
			D_80047745 = 0;
		} else {
			D_80047743 = D_800313E8_31FE8;
			D_80047744 = D_800313EC_31FEC;
			D_80047745 = D_800313F0_31FF0;
		}
		D_800313F8_31FF8 = D_80152B7C;
		func_80004948_5548();
		D_8013DB04_14CAB4 = 0;
		D_8013D9C8_14C978 = 0;
		UpdateTerrainRingColors_S16(D_8014F89C, D_8014F89D, (u8 *)postData, 0);
	}
	remaining = D_8013D9C0_14C970[0];
	if (remaining <= 0) {
		var_a1 |= -1;
		D_8013DAFC_14CAAC[0] = (s16)(((u64)(u32)func_800C0678_CF628 | ~(u64)0) & (u64)(s64)var_a1);
		DequeueCallback(func_800C0678_CF628);
		remaining = D_8013D9C0_14C970[0];
	}
	if (remaining != 0) {
		D_8013D9C0_14C970[0] = (s16)(s64)remaining - 1;
	}
}


s32 D_8013DB04_14CAB4 = 0;
s32 D_8013DB08_14CAB8 = 0;

s32 func_800C0D1C_CFCCC(s16 arg0, s16 arg1, s32 arg2) {
	s32 dx;
	s32 dz;

	if ((D_8013D9C0_14C970[0] == 0) && ((u8)D_8013D9B0_14C960 == 0) && (D_8013D9AC_14C95C == 0)) {
		D_8013D9CC_14C97C = arg2;
		dx = BH_ABS((D_80052B34->positionX >> 7) - arg0);
		dz = BH_ABS((D_80052B34->positionZ >> 7) - arg1);
		D_8013D9C4_14C974[0] = (s32)sqrtf(dx * dx + dz * dz);
		if (arg2 != 0) {
			D_8013D9C0_14C970[0] = 0;
		} else {
			D_8013D9C0_14C970[0] = D_8013D9C4_14C974[0] / 2;
		}
		D_800313F8_31FF8 = D_80031634_32234[(currentLevel - 1) << 1];
		EnqueueCallback(func_800C0678_CF628);
		return 1;
	} else {
		return 0;
	}
}
