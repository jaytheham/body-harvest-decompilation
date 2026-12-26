#include <ultra64.h>
#include "common.h"
#include "core/linker_symbols.h"
#include "linker/rom_assets.h"
#include "overlay_gameplay/frontend/linker_symbols.h"
#include "overlay_gameplay/inside/linker_symbols.h"
#include "overlay_gameplay/outside/F6A50.h"
#include "overlay_gameplay/outside/linker_symbols.h"
#include "overlay_level/linker_symbols.h"
#include "core/1B060.h"
#include "core/loader.h"
#include "core/FD80.h"
#include "core/53F0.h"
#include "core/1050.h"
#include "overlay_level/greece/18D7E0.h"

/* ROM offsets and RAM destinations resolved by the linker for each version. */
s32 D_80031B90_32790[] = {
	(s32)_intro_modelsSegmentRomStart,
	(s32)_greece_modelsSegmentRomStart,
	(s32)_java_modelsSegmentRomStart,
	(s32)_america_modelsSegmentRomStart,
	(s32)_siberia_modelsSegmentRomStart,
	(s32)_comet_modelsSegmentRomStart,
	(s32)_boss_modelsSegmentRomStart,
};

s32 D_80031BAC_327AC[] = {
	(s32)_detailed_adam_modelSegmentRomStart,
	(s32)_java_modelsSegmentRomStart,
	(s32)_america_modelsSegmentRomStart,
	(s32)_siberia_modelsSegmentRomStart,
	(s32)_comet_modelsSegmentRomStart,
	(s32)_boss_modelsSegmentRomStart,
};

s32 D_80031BC4_327C4[] = {
	(s32)_misc_interior_modelsSegmentRomStart,
	(s32)_overlay_level_greeceSegmentRomEnd,
	(s32)_overlay_level_javaSegmentRomEnd,
	(s32)_overlay_level_americaSegmentRomEnd,
	(s32)_overlay_level_siberiaSegmentRomEnd,
	(s32)_overlay_level_cometSegmentRomEnd,
};

s32 D_80031BDC_327DC[] = {
	(s32)_greece_interior_modelsSegmentRomStart,
	(s32)_java_interior_modelsSegmentRomStart,
	(s32)_america_interior_modelsSegmentRomStart,
	(s32)_siberia_interior_modelsSegmentRomStart,
	(s32)_comet_interior_modelsSegmentRomStart,
};

s32 D_80031BF0_327F0[] = {
	(s32)_greece_interior_texturesSegmentRomStart,
	(s32)_java_interior_texturesSegmentRomStart,
	(s32)_america_interior_texturesSegmentRomStart,
	(s32)_siberia_interior_texturesSegmentRomStart,
	(s32)_comet_interior_texturesSegmentRomStart,
};

s32 D_80031C04_32804[] = {
	(s32)_greece_interior_texturesSegmentRomStart,
	(s32)_java_interior_texturesSegmentRomStart,
	(s32)_america_interior_texturesSegmentRomStart,
	(s32)_siberia_interior_texturesSegmentRomStart,
	(s32)_comet_interior_texturesSegmentRomStart,
};

s32 D_80031C18_32818[] = {
	(s32)_overlay_level_greeceSegmentRomStart,
	(s32)_overlay_level_javaSegmentRomStart,
	(s32)_overlay_level_americaSegmentRomStart,
	(s32)_overlay_level_siberiaSegmentRomStart,
	(s32)_overlay_level_cometSegmentRomStart,
};

s32 D_80031C2C_3282C[] = {
	(s32)_overlay_level_greeceSegmentRomEnd,
	(s32)_overlay_level_javaSegmentRomEnd,
	(s32)_overlay_level_americaSegmentRomEnd,
	(s32)_overlay_level_siberiaSegmentRomEnd,
	(s32)_overlay_level_cometSegmentRomEnd,
};

/* The fifth start address is also the first entry of the following table. */
u8 *D_80031C40_32840[] = {
	_overlay_level_greeceSegmentStart,
	_overlay_level_javaSegmentStart,
	_overlay_level_americaSegmentStart,
	_overlay_level_siberiaSegmentStart,
};

/* Model load destinations include the original per-level padding. */
u8 *D_80031C50_32850[] = {
	_overlay_level_cometSegmentStart,
	_overlay_level_greece_dataSegmentStart + 0x10,
	_overlay_level_java_dataSegmentStart + 0x10,
	_overlay_level_america_dataSegmentStart,
	_overlay_level_siberia_dataSegmentStart + 0x10,
	_overlay_level_cometSegmentEnd + 0x40,
};

s32 D_80031C68_32868[] = {
	0x00000004, 0x00000009, 0x0000000A, 0x0000000B, 0x0000000C, 0x0000000D, 0x0000000E,
};

void (*__printfunc)(s32, s32) = RunLevelMissionFunction;

Unk8031C88 D_80031C88_32888 = {0, 0, 0, 0, 0};

// AI - Whole-transfer path of the overlay loader.
// US func_8000FFC0_10BC0 (src: GUESS, high)
// EU func_8000FFF0_10BF0
s32 ReadRomData(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
	s32 var_s0;
	s32 var_s1;
	s32 var_s2;
	s32 temp_v0;
	OSIoMesg sp58;

	if (D_80068078 == 1U) {
		return 0;
	}
	/* Only the destination's cache lines need to go before the DMA writes it: osInvalDCache
	 * writes back the partly covered lines at its ends and drops the rest. It only works on a
	 * range in KSEG0 smaller than the cache, so anything else still flushes the whole cache. */
	if (arg3 > 0 && arg3 < 0x2000 && (u32)arg1 - 0x80000000 < 0x20000000) {
		osInvalDCache((void *)arg1, arg3);
	} else {
		osWritebackDCacheAll();
	}
	var_s1 = arg1;
	var_s2 = arg2;
	var_s0 = arg3 / 2048 - 1;
	if (arg3 / 2048 != 0) {
		do {
			osPiStartDma(&sp58, 0, 0, var_s2, var_s1, 0x800, arg0);
			osRecvMesg((OSMesgQueue *)arg0, NULL, OS_MESG_BLOCK);
			var_s2 += 0x800;
			var_s1 += 0x800;
		} while (var_s0--);
	}
	temp_v0 = arg3 - ((arg3 / 2048) << 0xB);
	if (temp_v0 != 0) {
		osPiStartDma(&sp58, 0, 0, var_s2, var_s1, temp_v0, arg0);
		osRecvMesg((OSMesgQueue *)arg0, NULL, OS_MESG_BLOCK);
	}
	arg2 += arg3;
	return arg2;
}

s32 func_800101F0_10DF0(s32 arg0, s32 arg1, s32 arg2) {
	return ReadRomData(&piDmaMesgQueue, arg0, arg1, arg2);
}

// US func_80010228_10E28 (src: GUESS, high)
// EU func_80010258_10E58
void ReadMio0Header(u32 rom_addr, void *dest_buffer) {
	OSIoMesg io_msg;

	osWritebackDCacheAll();
	osPiStartDma(&io_msg, 0, 0, rom_addr, dest_buffer, 0x18, &piDmaMesgQueue);
	osRecvMesg(&piDmaMesgQueue, NULL, OS_MESG_BLOCK);
}

#define MIO0_MAGIC 0x4D494F30

s32 func_80010290_10E90(s32 arg0)
{
	s32 header[6];
	s32 var_v1;
	if (((!arg0) && (!arg0)) && (!arg0))
	{
	}
	var_v1 = header[1] - (header[1] & 3);
	var_v1 = var_v1 + 4;
	ReadMio0Header(arg0, header);
	if (header[0] != MIO0_MAGIC)
	{
		return 0;
	}
	var_v1 = header[1];
	if (header[1] & 3)
	{
		var_v1 = (header[1] - (header[1] & 3)) + 4;
	}
	return arg0 + var_v1;
}

s32 func_800102EC_10EEC(s32 arg0, s32 arg1) {
	s32 temp_v0;

	temp_v0 = func_80010290_10E90(arg0);
	if (temp_v0 == 0) {
		return arg1 + arg0;
	}
	return temp_v0;
}

// US func_8001032C_10F2C (src: GUESS, high)
// EU func_8001035C_10F5C
s32 LoadMio0Block(s32 arg0, s32 arg1, s32 arg2) {
	s32 header[6];
	s32 var_a2;

	if (D_80068078 == 1) {
		return 0;
	}
	ReadMio0Header(arg1, header);
	if (header[0] != MIO0_MAGIC) {
		return 0;
	}
	var_a2 = header[1];
	if (header[1] & 3) {
		var_a2 = (header[1] - (header[1] & 3)) + 4;
	}
	func_800101F0_10DF0(arg2, arg1, var_a2);
	func_8001A460_1B060(arg2, arg0);
	return arg1 + var_a2;
}

s32 func_80010420_11020(s32 arg0, s32 arg1) {
	return LoadMio0Block(arg0, arg1, (s32)&D_802B2080);
}

// US func_80010490_11090 (src: GUESS, high)
// EU func_800104C0_110C0
s32 GetLevelDataRomAddress(u8 arg0) {
	return D_80031BC4_327C4[arg0];
}

s32 func_800104AC_110AC(u8 arg0) {
	s32 var_s0;
	s32 var_s1;
	s32 temp_v1;

	arg0--;
	arg0 = (u8)arg0;
	var_s1 = (s32)_greece_inside_layoutsSegmentRomStart;
	if (arg0 != 0) {
		do {
			temp_v1 = var_s1 & 0xF;
			if (temp_v1 != 0) {
				var_s1 = (var_s1 - temp_v1) + 0x10;
			}
			var_s1 = func_800102EC_10EEC(var_s1, 0xFE00);
			temp_v1 = var_s1 & 0xF;
			if (temp_v1 != 0) {
				var_s1 = (var_s1 - temp_v1) + 0x10;
			}
			var_s1 = func_800102EC_10EEC(func_800102EC_10EEC(func_800102EC_10EEC(func_800102EC_10EEC(func_800102EC_10EEC(func_800102EC_10EEC(func_800102EC_10EEC(func_800102EC_10EEC(var_s1, 4), 0x3800), 0x100), 0x3800), 0x100), 0x3800), 0x100), 0x100);
			for (var_s0 = 0; var_s0 < 0xC; var_s0 = (var_s0 + 1) & 0xFF) {
				temp_v1 = var_s1 & 0xF;
				if (temp_v1 != 0) {
					var_s1 = (var_s1 - temp_v1) + 0x10;
				}
				var_s1 = func_80010290_10E90(func_80010290_10E90(var_s1));
			}
		} while (--arg0 != 0);
	}
	temp_v1 = var_s1 & 0xF;
	if (temp_v1 != 0) {
		var_s1 = (var_s1 - temp_v1) + 0x10;
	}
	return var_s1;
}

s32 func_800105F0_111F0(void *arg0, s32 *arg1, s32 *arg2, s32 arg3, u8 arg4, s32 *arg5) {
	s32 sp34;
	s32 sp30;
	s32 sp2C;
	s32 *sp28;
	s32 var_v0;
	s32 var_a1;
	s32 var_a1_2;
	s32 var_s0;
	s32 var_s1;
	s32 var_s2;

	var_v0 = func_800101F0_10DF0((s32)arg0, func_800104AC_110AC(arg4), 0xFE00);
	var_a1 = var_v0;
	if (var_v0 & 0xF) {
		var_a1 = (var_v0 - (var_v0 & 0xF)) + 0x10;
	}

	var_v0 = func_800101F0_10DF0((s32)sp28, var_a1, 4);

	switch (languageIndex) {
	default:
	case 0:
		var_a1_2 = func_800101F0_10DF0((s32)arg5, func_800101F0_10DF0((s32)arg1, var_v0, 0x3800), 0x100) + 0x7200;
		break;
	case 1:
		var_v0 += 0x3900;
		var_a1_2 = func_800101F0_10DF0((s32)arg5, func_800101F0_10DF0((s32)arg1, var_v0, 0x3800), 0x100) + 0x3900;
		break;
	case 2:
		var_v0 += 0x7200;
		var_a1_2 = func_800101F0_10DF0((s32)arg5, func_800101F0_10DF0((s32)arg1, var_v0, 0x3800), 0x100);
		break;
	}

	var_v0 = func_800101F0_10DF0((s32)arg2, var_a1_2, 0x100);
	var_s0 = arg3;
	var_s2 = (s32)&zBuffer;
	for (var_s1 = 0; var_s1 < 0xC; var_s1 = (var_s1 + 1) & 0xFF) {
		if (var_v0 & 0xF) {
			var_v0 = (var_v0 - (var_v0 & 0xF)) + 0x10;
		}
		var_v0 = LoadMio0Block(var_s0, var_v0, var_s2);
		var_s0 += 0x1400;
		var_v0 = LoadMio0Block(var_s0, var_v0, var_s2);
		var_s0 += 0x200;
	}

	return *sp28;
}

s32 destroyThreadIfMessageInQueue(void) {
	s32 result;

	result = osRecvMesg(&levelLoadDoneMesgQueue, NULL, OS_MESG_NOBLOCK);
	if (result != -1) {
		StopLoadingThread();
		return 1;
	}
	return 0;
}

void loadLevel(s32 arg0) {
	loadLevelData((u8)currentLevel);
	LoadOutsideGameplayOverlay();
	loadLevelCode((u8)currentLevel);
	func_80011D6C_1296C((u8)currentLevel);
	func_800118F8_124F8();
	osSendMesg(&levelLoadDoneMesgQueue, 0, 0);
	osSetThreadPri(0, 0);
	for (;;);
}

/*
 * Mod: a ramp out of the reservoir in the first stage of America, which had walls too steep to climb all around it. It
 * goes up beside the road across the reservoir, through the wall on the north shore. Map corners are 256 units apart and
 * heights are in steps of 32; the water is at 10.
 */
#define RESERVOIR_RAMP_X 69
#define RESERVOIR_RAMP_Z 168
#define RESERVOIR_RAMP_WIDTH 3 /* tiles */
#define RESERVOIR_RAMP_PALETTE 6 /* the one of the streets, whose tile 0 is asphalt */
#define RESERVOIR_RAMP_COLOR 0xA2 /* gray, in landscapePalette */

static const u8 reservoirRampHeights[] = { 40, 40, 37, 33, 29, 25, 21, 17, 13, 9, 5 };

static void AddReservoirRamp(void) {
	TerrainObjectCell *cell;
	s32 row;
	s32 column;
	u8 *block;

	for (row = 0; row < ARRAY_COUNT(reservoirRampHeights); row++) {
		for (column = 0; column <= RESERVOIR_RAMP_WIDTH; column++) {
			cell = (TerrainObjectCell *)&postData[RESERVOIR_RAMP_Z + row][RESERVOIR_RAMP_X + column];
			cell->height = reservoirRampHeights[row];
			cell->terrainType = 0;
		}
	}
	/* A building stands at the top. Open the wall beside it too, for the way to the street. */
	column = RESERVOIR_RAMP_X + RESERVOIR_RAMP_WIDTH + 1;
	cell = (TerrainObjectCell *)&postData[RESERVOIR_RAMP_Z][column];
	cell->terrainType = 0;
	cell = (TerrainObjectCell *)&postData[RESERVOIR_RAMP_Z + 1][column];
	cell->height = reservoirRampHeights[0];
	/* A palette is for 4x4 tiles. Give the lake bed beside the ramp the tile that it has elsewhere in this one. */
	for (row = RESERVOIR_RAMP_Z & ~3; row < RESERVOIR_RAMP_Z + ARRAY_COUNT(reservoirRampHeights) + 1; row++) {
		for (column = RESERVOIR_RAMP_X & ~3; column < RESERVOIR_RAMP_X + RESERVOIR_RAMP_WIDTH; column++) {
			block = &texBlockMap[(row >> 2) * 64 + (column >> 2)];
			*block = (*block & 0xF0) | RESERVOIR_RAMP_PALETTE;
			cell = (TerrainObjectCell *)&postData[row][column];
			if (row > RESERVOIR_RAMP_Z + 1 && column < RESERVOIR_RAMP_X) {
				cell->terrainType = 0;
			}
		}
	}
	/* There is a color for every other corner, and for the rows it is one entry back (func_800B1814_C07C4). */
	for (row = RESERVOIR_RAMP_Z / 2 - 1; row < (RESERVOIR_RAMP_Z + ARRAY_COUNT(reservoirRampHeights)) / 2; row++) {
		for (column = RESERVOIR_RAMP_X / 2; column <= (RESERVOIR_RAMP_X + RESERVOIR_RAMP_WIDTH) / 2; column++) {
			landscapeColours[row][column] = RESERVOIR_RAMP_COLOR;
		}
	}
}

void loadLevelData(u8 arg0)
{
	s32 j;
	s32 row;
	s32 var_s0;
	s32 sp64;
	s32 sp60;
	u16 new_var;
	Unk8031C88 sp48 = D_80031C88_32888;
	var_s0 = GetLevelDataRomAddress(arg0);
	osWritebackDCacheAll();
	var_s0 = func_80010420_11020(&postData, var_s0);
	var_s0 = func_80010420_11020(&texBlockMap, var_s0);
	var_s0 = func_80010420_11020(&landscapeColours, var_s0);
	var_s0 = func_80010420_11020(&landscapePalette, var_s0);
	osSetThreadPri(0, 4);
	var_s0 = func_80010420_11020(&treeStructs, var_s0);
	var_s0 = func_80010420_11020(&trees, var_s0);
	osWritebackDCacheAll();
	var_s0 = func_800101F0_10DF0(&treeGfx, var_s0, 0x40);
	var_s0 = func_800101F0_10DF0(&waterLevel, var_s0, 8);
	waterLevel <<= 5;
	var_s0 = func_800101F0_10DF0(&buildingTypes, var_s0, 0x400);
	var_s0 = func_800101F0_10DF0(&buildingInstances, var_s0, 0x17E8);
	var_s0 += 4;
	var_s0 = func_800101F0_10DF0(&triggers, var_s0, 0xC00);
	var_s0 = func_800101F0_10DF0(&nextTrigger, var_s0, 8);
	var_s0 = func_800101F0_10DF0(&alienWaves, var_s0, 0xF00);
	var_s0 = func_800101F0_10DF0(vehicleStartInfos, var_s0, 0x900);
	var_s0 = func_800101F0_10DF0(&missions, var_s0, 0x800);
	if (var_s0 & 0xF)
	{
		var_s0 = (var_s0 - (var_s0 & 0xF)) + 0x10;
	}
	var_s0 = func_80010420_11020(&terrainTextures, var_s0);
	var_s0 = func_80010420_11020(&terrainCMAP, var_s0);
	if (var_s0 & 0xF)
	{
		var_s0 = (var_s0 - (var_s0 & 0xF)) + 0x10;
	}
	var_s0 = func_80010420_11020(&skyBackDrop, var_s0);
	var_s0 = func_80010420_11020(&skyBackDropCMAP, var_s0);
	if (var_s0 & 0xF)
	{
		var_s0 = (var_s0 - (var_s0 & 0xF)) + 0x10;
	}
	var_s0 = func_800101F0_10DF0(&alienTypes, var_s0, 0x1380);
	var_s0 = func_800101F0_10DF0(&vehicleTypes, var_s0, 0x930);
	if (var_s0 & 0xF)
	{
		var_s0 = (var_s0 - (var_s0 & 0xF)) + 0x10;
	}
	var_s0 = func_800101F0_10DF0(&signposts, var_s0, 0x60);
	if (var_s0 & 0xF)
	{
		var_s0 = (var_s0 - (var_s0 & 0xF)) + 0x10;
	}
	switch (languageIndex)
	{
	default:

	case 0:
		var_s0 = func_800101F0_10DF0(&signStrings, var_s0, 0xC00);
		break;

	case 1:
		var_s0 += 0xD00;
		var_s0 = func_800101F0_10DF0(&signStrings, var_s0, 0xC00);
		break;

	case 2:
		var_s0 += 0x1A00;
		var_s0 = func_800101F0_10DF0(&signStrings, var_s0, 0xC00);
		break;
	}

	switch (languageIndex)
	{
	default:

	case 0:
		var_s0 = func_800101F0_10DF0(&signsDialogueOffsets, var_s0, 0x100) + 0x1A00;
		break;

	case 1:
		var_s0 = func_800101F0_10DF0(&signsDialogueOffsets, var_s0, 0x100) + 0xD00;
		break;

	case 2:
		var_s0 = func_800101F0_10DF0(&signsDialogueOffsets, var_s0, 0x100);
		break;
	}

	if (var_s0 & 0xF)
	{
		var_s0 = (var_s0 - (var_s0 & 0xF)) + 0x10;
	}
	switch (languageIndex)
	{
	default:

	case 0:
		var_s0 = func_800101F0_10DF0(commsMessages, var_s0, 0x1800);
		break;

	case 1:
		var_s0 += 0x1900;
		var_s0 = func_800101F0_10DF0(commsMessages, var_s0, 0x1800);
		break;

	case 2:
		var_s0 += 0x3200;
		var_s0 = func_800101F0_10DF0(commsMessages, var_s0, 0x1800);
		break;
	}

	switch (languageIndex)
	{
	default:

	case 0:
		var_s0 = func_800101F0_10DF0(commsDialogueOffsets, var_s0, 0x100) + 0x3200;
		break;

	case 1:
		var_s0 = func_800101F0_10DF0(commsDialogueOffsets, var_s0, 0x100) + 0x1900;
		break;

	case 2:
		var_s0 = func_800101F0_10DF0(commsDialogueOffsets, var_s0, 0x100);
		break;
	}

	if (var_s0 & 0xF)
	{
		var_s0 = (var_s0 - (var_s0 & 0xF)) + 0x10;
	}
	var_s0 = func_800101F0_10DF0(commsSentenceInfo, var_s0, 0x40);
	if (var_s0 & 0xF)
	{
		var_s0 = (var_s0 - (var_s0 & 0xF)) + 0x10;
	}
	var_s0 = func_800101F0_10DF0(&doors, var_s0, 0x280);
	func_800101F0_10DF0(&bcPoints, var_s0, 0x528);

	if (arg0 == LEVEL_AMERICA)
	{
		AddReservoirRamp();
	}

	for (row = 0; row != 0xFF; row++)
	{
		for (j = 0; j != 0xFF; j++)
		{
			new_var = postData[row][j];
			new_var ^= (j % 2) << 14;
			new_var ^= (row % 2) << 13;
			postData[row][j] = new_var;
		}
	}
}

void loadFrontendData(void) {
	osInvalICache(_overlay_gameplay_frontendSegmentStart, _overlay_gameplay_frontendSegmentTextEnd - _overlay_gameplay_frontendSegmentStart);
	osInvalDCache(_overlay_gameplay_frontendSegmentTextEnd, (u8 *)&D_800AED70 - _overlay_gameplay_frontendSegmentTextEnd);
	func_800101F0_10DF0(_overlay_gameplay_frontendSegmentStart, _overlay_gameplay_frontendSegmentRomStart,
		_overlay_gameplay_frontendSegmentRomEnd - _overlay_gameplay_frontendSegmentRomStart);
	bzero(&D_800AED70, _overlay_gameplay_frontendSegmentBssEnd - (u8 *)&D_800AED70);
}

// US func_80011674_12274 (src: GUESS, high)
// EU func_800116A4_122A4
void LoadOutsideGameplayOverlay(void) {
	osInvalICache(_overlay_gameplay_outsideSegmentStart, (u8 *)&D_8013B8F0 - _overlay_gameplay_outsideSegmentStart);
	osInvalDCache(&D_8013B8F0, (u8 *)&D_80149380 - (u8 *)&D_8013B8F0);
	func_800101F0_10DF0(_overlay_gameplay_outsideSegmentStart, _overlay_gameplay_outsideSegmentRomStart,
		_overlay_gameplay_outsideSegmentRomEnd - _overlay_gameplay_outsideSegmentRomStart);
}

void loadLevelCode(u8 arg0)
{
	func_800101F0_10DF0(
		D_80031C40_32840[(s32)arg0 - 1],
		D_80031C18_32818[(s32)arg0 - 1],
		D_80031C2C_3282C[(s32)arg0 - 1] - D_80031C18_32818[(s32)arg0 - 1]);
	D_8006AA68 = &D_80031C40_32840[(s32)arg0 - 1][D_80031C50_32850[(s32)arg0] - D_80031C40_32840[(s32)arg0 - 1]];
	__printfunc = (void (*)(s32, s32))D_8006AA68;
}

void func_800117D8_123D8(void) {
	osInvalICache(_overlay_gameplay_insideSegmentStart, _overlay_gameplay_insideSegmentTextEnd - _overlay_gameplay_insideSegmentStart);
	osInvalDCache(_overlay_gameplay_insideSegmentTextEnd, D_800A5720 - _overlay_gameplay_insideSegmentTextEnd);
	func_800101F0_10DF0(_overlay_gameplay_insideSegmentStart, _overlay_gameplay_insideSegmentRomStart,
		_overlay_gameplay_insideSegmentRomEnd - _overlay_gameplay_insideSegmentRomStart);
	bzero(D_800A5720, _overlay_gameplay_insideSegmentBssEnd - D_800A5720);
}

/* The C89 promoted int argument remains a byte inside the loader. */
void func_80011858_12458(arg0, arg1)
u8 arg0;
s32 arg1;
{
	LoadMio0Block(arg1, D_80031C04_32804[arg0 - 1], D_8006AA6C);
}

void __osInitialize_emu(void) {
	__printfunc = RunLevelMissionFunction;
}

void func_800118F8_124F8(void) {
	s32 ptr;
	s32 temp;

	ptr = (s32)_hud_iconsSegmentRomStart;
	temp = ptr & 0xF;
	if (temp != 0) {
		ptr = (ptr - temp) + 0x10;
	}
	ptr = func_80010420_11020((s32)D_8025CCC0, ptr);
	ptr = func_80010420_11020((s32)D_80260500, ptr);
	temp = ptr & 0xF;
	if (temp != 0) {
		ptr = (ptr - temp) + 0x10;
	}
	ptr = func_80010420_11020((s32)D_801F1210, ptr);
	ptr = func_80010420_11020((s32)D_801FEA10, ptr);
	temp = ptr & 0xF;
	if (temp != 0) {
		ptr = (ptr - temp) + 0x10;
	}
	ptr = func_80010420_11020((s32)D_80264B00, ptr);
	func_80010420_11020((s32)D_80265880, ptr);
}

/*
 * The player's model. Daisy takes the place of Adam's body at the start of his models, so she needs no memory of her own;
 * nothing else uses that part, and the weapons after it are for both. She is in the interior models of the Comet.
 */
#define ADAM_BODY_SIZE 0x3370
#define DAISY_MODEL_START 0xDA00 /* in the Comet's interior models, segment 13 */
#define DAISY_MODEL_SIZE 0x1DC0
#define PLAYER_MODEL_SWITCH_FRAMES 3 /* until no frame that draws the old one is left */

s32 loadedPlayerModel = PLAYER_MODEL_ADAM;
static s32 playerModelSwitchFrames;

/* Where segment 13 has to start for the model's own addresses. */
s32 GetDaisyModelBase(void) {
	return (s32)__printfunc - DAISY_MODEL_START;
}

static void LoadDaisyModel(void) {
	Gfx *gfx = (Gfx *)__printfunc;
	s32 i;

	func_800101F0_10DF0((s32)gfx, (s32)_comet_interior_modelsSegmentRomStart + DAISY_MODEL_START, DAISY_MODEL_SIZE);
	/* Its combine modes are for one-cycle rendering. With fog, the second cycle has to keep the color of the first. */
	for (i = 0; i < DAISY_MODEL_SIZE / sizeof(Gfx); i++) {
		if (gfx[i].words.w0 == 0xFC127E24 && gfx[i].words.w1 == 0xFFFFF9FC) {
			gDPSetCombineMode(&gfx[i], G_CC_MODULATEIDECALA, G_CC_PASS2);
		} else if (gfx[i].words.w0 == 0xFC323864 && gfx[i].words.w1 == 0xFF73FFFF) {
			gDPSetCombineLERP(&gfx[i], PRIMITIVE, 0, SHADE, 0, PRIMITIVE, 0, SHADE, 0,
				0, 0, 0, COMBINED, 0, 0, 0, COMBINED);
		}
	}
	osWritebackDCache(gfx, DAISY_MODEL_SIZE);
	loadedPlayerModel = PLAYER_MODEL_DAISY;
}

/* Once a frame outdoors: after the pause menu's setting has changed, wait for the frames that are still being drawn,
 * then replace the model. */
void UpdatePlayerModel(void) {
	s32 wanted = (displaySettings & DISPLAY_SETTING_DAISY) ? PLAYER_MODEL_DAISY : PLAYER_MODEL_ADAM;

	if (loadedPlayerModel == wanted) {
		return;
	}
	if (loadedPlayerModel != PLAYER_MODEL_NONE) {
		loadedPlayerModel = PLAYER_MODEL_NONE;
		playerModelSwitchFrames = PLAYER_MODEL_SWITCH_FRAMES;
	} else if (--playerModelSwitchFrames <= 0) {
		if (wanted == PLAYER_MODEL_DAISY) {
			LoadDaisyModel();
		} else {
			func_800101F0_10DF0((s32)__printfunc, (s32)_detailed_adam_modelSegmentRomStart, ADAM_BODY_SIZE);
			loadedPlayerModel = PLAYER_MODEL_ADAM;
		}
	}
}

s32 func_800119A8_125A8(s32 arg0)
{
	void (*new_var2)(s32, s32);
	new_var2 = (__printfunc = (void (*)(s32, s32))arg0);
	func_800101F0_10DF0(new_var2, _detailed_adam_modelSegmentRomStart, _general_gameplay_modelsSegmentRomStart - _detailed_adam_modelSegmentRomStart);
	loadedPlayerModel = PLAYER_MODEL_ADAM;
	if (displaySettings & DISPLAY_SETTING_DAISY) {
		LoadDaisyModel();
	}
	return _general_gameplay_modelsSegmentRomStart - _detailed_adam_modelSegmentRomStart + arg0;
}

s32 func_800119F4_125F4(s32 arg0)
{
	D_8006AA6C = arg0;
	func_800101F0_10DF0(D_8006AA6C, _general_gameplay_modelsSegmentRomStart, _item_modelsSegmentRomStart - _general_gameplay_modelsSegmentRomStart);
	return _item_modelsSegmentRomStart - _general_gameplay_modelsSegmentRomStart + arg0;
}

s32 func_80011A40_12640(u8 arg0, s32 arg1) {
	D_8006AA70 = arg1;
	func_800101F0_10DF0((u32)D_8006AA70, (u32)D_80031B90_32790[arg0], D_80031BAC_327AC[arg0] - D_80031B90_32790[arg0]);
	return D_80031BAC_327AC[arg0] - D_80031B90_32790[arg0] + arg1;
}

s32 func_80011AC8_126C8(s32 arg0) {
	D_8006AA74 = arg0;
	func_800101F0_10DF0(D_8006AA74, _item_modelsSegmentRomStart, _greece_modelsSegmentRomStart - _item_modelsSegmentRomStart);
	return (_greece_modelsSegmentRomStart - _item_modelsSegmentRomStart) + arg0;
}

s32 func_80011B14_12714(s32 arg0) {
	D_8006AA6C = arg0;
	func_800101F0_10DF0(D_8006AA6C, _misc_interior_modelsSegmentRomStart, _greece_interior_modelsSegmentRomStart - _misc_interior_modelsSegmentRomStart);
	return (_greece_interior_modelsSegmentRomStart - _misc_interior_modelsSegmentRomStart) + arg0;
}

s32 func_80011B60_12760(u8 arg0, s32 arg1) {
	D_8006AA70 = arg1;
	func_800101F0_10DF0((u32)D_8006AA70, (u32)D_80031BDC_327DC[arg0 - 1], D_80031BF0_327F0[arg0 - 1] - D_80031BDC_327DC[arg0 - 1]);
	return D_80031BF0_327F0[arg0 - 1] - D_80031BDC_327DC[arg0 - 1] + arg1;
}

s32 func_80011BE8_127E8(s32 arg0) {
	D_8006AA70 = arg0;
	/* Mod: without the publisher's logo at its end, which only LoadPublisherLogo needs. The menus over a level load this
	 * too, and are what leaves the least memory for its code. */
	func_800101F0_10DF0(D_8006AA70, _intro_modelsSegmentRomStart, INTRO_MODELS_LOGO_OFFSET);
	return INTRO_MODELS_LOGO_OFFSET + arg0;
}

/* Mod: loads the rest of the intro models: the publisher's logo and its palette. Only for when no level's code is loaded,
 * as with a level there may be no room for it. */
void LoadPublisherLogo(void) {
	func_800101F0_10DF0(D_8006AA70 + INTRO_MODELS_LOGO_OFFSET, _intro_modelsSegmentRomStart + INTRO_MODELS_LOGO_OFFSET,
		_detailed_adam_modelSegmentRomStart - _intro_modelsSegmentRomStart - INTRO_MODELS_LOGO_OFFSET);
}

// US func_80011D24_12924 (src: GUESS, medium)
// EU func_80011D54_12954
void LoadFrontendModels(void) {
	s32 temp_v0;

	temp_v0 = func_800119A8_125A8(__printfunc);
	temp_v0 = func_80011AC8_126C8(temp_v0);
	func_80011BE8_127E8(temp_v0);
}

s32 func_80011D6C_1296C(s32 arg0) {
	s32 temp_v0;

	temp_v0 = func_800119A8_125A8(__printfunc);
	temp_v0 = func_800119F4_125F4(temp_v0);
	temp_v0 = func_80011A40_12640((u8)arg0, temp_v0);
	return temp_v0;
}

s32 func_80011DBC_129BC(s32 arg0) {
	s32 temp_v0;

	temp_v0 = func_800119A8_125A8(__printfunc);
	temp_v0 = func_80011B14_12714(temp_v0);
	temp_v0 = func_80011B60_12760((u8)arg0, temp_v0);
	temp_v0 = func_80011AC8_126C8(temp_v0);
	return temp_v0;
}

void func_80011E14_12A14(u8 arg0) {
	gSPSegment(displayListCursor++, 0, 0);
	gSPSegment(displayListCursor++, 1, K0_TO_PHYS(__printfunc));
	gSPSegment(displayListCursor++, 5, K0_TO_PHYS(D_8006AA6C));
	gSPSegment(displayListCursor++, 0xF, K0_TO_PHYS(D_8006AA74));
	gSPSegment(displayListCursor++, D_80031C68_32868[arg0], K0_TO_PHYS(D_8006AA70));
	if (D_80052ACA == GAME_PHASE_BOSS && currentLevel != LEVEL_COMET) {
		gSPSegment(displayListCursor++, D_80031C68_32868[6], K0_TO_PHYS(D_8006AA70));
	}
	func_80004C8C_588C();
}

// ---------------------------------------------------------------------------
// Segmented (banked) addressing for model/texture data.
//
// The game references its model/texture data with "segmented" addresses whose
// top byte is a segment id and whose low 24 bits are an offset within that
// segment, e.g. 0x01010880 = segment 0x01, offset 0x10880.  These are NOT ROM
// offsets (the ROM is only 0xC00000) and NOT absolute RAM addresses - the real
// location is derived at runtime by adding the segment's base address, which is
// chosen when the segment is DMA'd from ROM into RDRAM (see func_800119A8_125A8,
// func_80011E14_12A14 and loadLevelCode).
//
// The segment bases are:
//   0x01 (models/textures) : __printfunc  (per-level, KSEG0 ~0x802D4CD0)
//   0x05                   : D_8006AA6C
//   0x0F                   : D_8006AA74
//   default (per level)    : D_8006AA70
//
// Example - the shared palette used by func_8008B594_173654:
//   D_1010880 (0x01010880) is segment 0x01, offset 0x10880.
//   func_80011FAC_12BAC resolves it to __printfunc + 0x10880; with
//   __printfunc = 0x802D4CD0 that lands at RDRAM 0x802E5550 (KSEG0) / physical
//   0x002E5550, where the palette actually lives.  At render time the raw
//   0x01010880 written into gDPSetTextureImage is segment-translated by the RSP
//   to that RDRAM address.
// ---------------------------------------------------------------------------
s32 func_80011F90_12B90(void *arg0) {
	return ((s32)arg0 & 0xFFFFFF) + D_8006AA70;
}

s32 func_80011FAC_12BAC(void *arg0) {
	return ((s32)arg0 & 0xFFFFFF) + (s32)__printfunc;
}

s32 func_80011FC8_12BC8(void *arg0) {
	return ((s32)arg0 & 0xFFFFFF) + (s32)D_8006AA6C;
}

s32 func_80011FE4_12BE4(void *arg0) {
	return ((s32)arg0 & 0xFFFFFF) + D_8006AA74;
}

// Convert model-bank id+offset into RAM address?
s32 func_80012000_12C00(s32 arg0) {
	switch ((u32)arg0 >> 24) {
	case 1:
		return func_80011FAC_12BAC((void *)arg0);
	case 5:
		return func_80011FC8_12BC8((void *)arg0);
	case 0xF:
		return func_80011FE4_12BE4((void *)arg0);
	case 0x80: /* Mod: already an address, as of the models made for new aliens */
		return arg0;
	default:
		return func_80011F90_12B90((void *)arg0);
	}
}

/* Takes the place of two unused debug strings, so the core data and BSS that follow keep their data
 * cache placement. */
const u32 rodataPadLoader[8] = { 1 };
