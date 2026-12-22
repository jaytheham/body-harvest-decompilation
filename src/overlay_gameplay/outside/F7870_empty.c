#include <ultra64.h>
#include "common.h"
#include "overlay_gameplay/outside/145D70.h"
#include "overlay_gameplay/outside/CFE30.h"

u8 D_8013E430_14D3E0[8] = {0x06, 0xD6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
s32 D_8013E438_14D3E8 = 100;
u8 D_8013E43C_14D3EC[0x14] = {
	0x00, 0x00, 0x00, 0x00,
	0x00, 0x3E, 0xFF, 0xC2,
	0x3F, 0xFF, 0x00, 0x00,
	0x00, 0x3E, 0x00, 0x3E,
	0x3F, 0xFF, 0x00, 0x00,
};
/* Whether the terrain light buffer is all zero (BF9C0.c). Last in the overlay's BSS. */
s32 terrainLightsClear;
/* Terrain ring and patch size (BF9C0.c); they must outlive reloads of the overlay. */
s32 sTerrainRingSize;
s32 sTerrainPatchSize;
/* Looping sound voice limit state (CFE30.c). */
LoopSoundCap loopSoundCaps[LOOP_SOUND_CAP_IDS];
/* The boss arena's rim and what it hides (CFE30.c). */
ArenaMap arenaMap;
/* The last sky palette fade (CFE30.c). */
SkyFade skyFade;
/* Lock-on aiming (CFE30.c). */
LockOn lockOn;
/* Which buildings to draw (CFE30.c). */
HiddenBuildings hiddenBuildings;
