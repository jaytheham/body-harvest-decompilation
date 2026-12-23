#include <ultra64.h>
#include "common.h"
#include "core/FD80.h"
#include "core/linker_symbols.h"
#include "core/world_tables.h"
#include "libultra/initialize.h"
#include "linker/rom_assets.h"
#include "overlay_gameplay/outside/linker_symbols.h"
#include "core/17EE0.h"
#include "core/AD60.h"
#include "overlay_gameplay/outside/101840.h"
#include "overlay_gameplay/outside/108BF0.h"
#include "overlay_gameplay/outside/1312D0.h"
#include "overlay_gameplay/outside/857E0.h"
#include "overlay_gameplay/outside/884C0.h"
#include "overlay_gameplay/outside/A49A0.h"
#include "overlay_gameplay/outside/AAA70.h"
#include "overlay_gameplay/outside/AE0E0.h"
#include "overlay_gameplay/outside/BF9C0.h"
#include "overlay_gameplay/outside/buildings.h"
#include "overlay_gameplay/outside/CFE30.h"
#include "overlay_gameplay/outside/F9230.h"
#include "overlay_gameplay/outside/FEC70.h"
#include "overlay_gameplay/outside/missions.h"
#include "overlay_gameplay/outside/cheats.h"
#include "overlay_gameplay/outside/F7870.h"
#include "overlay_gameplay/outside/F6A50.h"
#include "overlay_gameplay/outside/B49C0.h"
#include "overlay_gameplay/outside/A40B0.h"
#include "overlay_gameplay/outside/7F220.h"
#include "overlay_gameplay/outside/148000.h"
#include "overlay_gameplay/outside/1416E0.h"
#include "core/loader.h"
#include "core/53F0.h"
#include "core/1B100.h"
#include "core/12C80.h"
#include "core/1050.h"
#include "overlay_gameplay/outside/trigger.h"
#include "overlay_level/greece/18D7E0.h"

s32 func_80070270_7F220(s32 arg0) {
	if (arg0 != 7) {
		if (arg0 == 8) {
			doOutsideGameplayLoop();
			D_800476A2 = 1;
		}
	} else {
		doOutsideGameplayLoop();
	}
	return 0;
}

// US func_800702C0_7F270 (src: GUESS, medium)
// EU func_800702F0_7FDD0
void UpdateLevelTimer(s16 arg0) {
	u32 referenceTick[1];
	u32 currentTick;
	u32 elapsedMicro;

	arg0 &= 0xFFFF;
	arg0 &= 0xFFFF;
	arg0 &= 0xFFFF;
	currentTick = osGetCount();
	switch (arg0) {
	case 0:
		referenceTick[0] = D_80149444;
		break;
	case 1:
		referenceTick[0] = currentTick;
		break;
	case 2:
		D_80052A90 = 0;
		referenceTick[0] = currentTick;
		break;
	default:
		referenceTick[0] = D_80149444;
		break;
	}

	if (currentTick < referenceTick[0]) {
		referenceTick[0] += 1;
	}
	D_80149444 = referenceTick[0];

	elapsedMicro = currentTick - referenceTick[0];
	referenceTick[0] = currentTick;
	elapsedMicro = __ull_div(__ll_mul(elapsedMicro, 0xF4240ULL), osClockRate);

	if (gameplayMode == GAMEPLAY_MODE_NORMAL) {
		D_80052A90 += elapsedMicro / 1000U;
	}

	D_80149444 = referenceTick[0];
}

s32 func_800703B0_7F360(s16 arg0, s16 arg1) {
	s32 var_v1;
	var_v1 = 
		arg0 >= (loadWindowCenterX - 0x800) &&
		arg1 >= (loadWindowCenterZ - 0x900) &&
		(loadWindowCenterX + 0x700) >= arg0 &&
		(loadWindowCenterZ + 0x700) >= arg1;
	return var_v1;
}

/// Inits data after save file started
void func_80070440_7F3F0(void)
{
	s16 spawnX;
	Unk8003E000(*new_var)[6];
	s16 spawnY;
	s32 level;
	s32 var_a0;
	void *temp_v0;
	s16 temp_t5;
	s16 c0;
	f32 temp_f0;
	s16 sp26;
	func_8001599C_1659C();
	ResetFlamethrower();
	new_var = D_8003E000_3EC00;
	if (beaconsDeployed == 0 || currentLevel == LEVEL_COMET)
	{
		currentShieldWallIndex = 0;
	}
	else
	{
		currentShieldWallIndex = warpPointNumber - 1;
	}
	if (warpPointNumber == 5)
	{
		currentShieldWallIndex = new_var[currentLevel - 1][warpPointNumber].unk4;
		weaponSlots[0] = 2;
		sp26 = (weaponSlots[1] = 0);
		var_a0 = (weaponSlots[2] = (weaponSlots[3] = (weaponSlots[4] = (weaponSlots[5] = sp26))));
		weaponSlots[6] = var_a0;
		if (gameInfoFlags & D_80052ACD_FLAG_SUPERHERO_MODE)
		{
			weaponSlots[1] = MOD_FLAMETHROWER_ITEM; // Mod (Superhero): the boss replay starts with it too
			if (aAmmunition[MOD_FLAMETHROWER_ITEM] < MOD_FLAMETHROWER_START_AMMO)
			{
				aAmmunition[MOD_FLAMETHROWER_ITEM] = MOD_FLAMETHROWER_START_AMMO;
			}
		}
	}

	spawnX = D_8003E000_3EC00[currentLevel - 1][warpPointNumber].unk0 << 8;
	spawnY = D_8003E000_3EC00[currentLevel - 1][warpPointNumber].unk2 << 8;
	temp_t5 = D_8003E000_3EC00[currentLevel - 1][warpPointNumber].unk6;
	D_801493A0 = -0x6F;
	D_80149398 = 0x6F;
	D_801493A4 = -0x6F;
	D_8014939C = 0x6F;
	D_80052B2C = &D_80052AE8;
	vehicleStartInfos[0].unk0 = D_8003E000_3EC00[currentLevel - 1][warpPointNumber].unk0;
	vehicleStartInfos[0].unk2 = D_8003E000_3EC00[currentLevel - 1][warpPointNumber].unk2;
	vehicleStartInfos[0].unk8 = temp_t5;
	D_80052AD0 = 1;
	D_80052A8C = 0;
	D_80052B2C->unk30 = 0;
	D_8004816A = 0;
	sp26 = temp_t5;
	if (beaconsDeployed > 0)
	{
		D_80052A8C = (s32)D_80052A98[currentLevel - 1].secondsElapsed;
		D_80052B2C->unk30 = D_80052A98[currentLevel - 1].score;
		D_8004816A = (u16)D_80052A98[currentLevel - 1].humansKilled;
	}
	if (gameInfoFlags & 0x80)
	{
		gameInfoFlags |= D_80052ACD_FLAG_EASY_MODE;
	}
	else
	{
		gameInfoFlags &= ~D_80052ACD_FLAG_EASY_MODE;
	}
	if (gameInfoFlags & D_80052ACD_FLAG_EASY_MODE)
	{
		D_800314C4 = 0x28;
		D_80048168 = 8;
	}
	else
	{
		D_800314C4 = 0x19;
		D_80048168 = 6;
	}
	temp_f0 = 32767.0f;
	D_80052AD8 = 0;
	nextShadowVehicleType = -5;
	D_801493D4 = 0;
	terrainHeightmap = (D_801FEA30_Row *)((u32)postData + ((0x100 << 8) | 0x100));
	D_80152C90 = 0;
	D_801493DC = 0;
	D_801493CC = 0;
	D_801493D8 = 1;
	D_8004D148 = 1;
	D_8004DCA8 = 0;
	D_801493E0 = 0;
	D_801493E2 = 0;
	D_801493F0 = temp_f0;
	D_801493EC = D_801493F0;
	D_801493E8 = D_801493EC;
	D_801493FC = temp_f0;
	D_801493F8 = D_801493FC;
	D_801493F4 = D_801493F8;
	D_80149400 = 0.0f;
	D_80149404 = 0x2D;
	D_80149380 = 0;
	D_80149408 = 0;
	D_8004816E = 0;
	D_80048170 = 0;
	D_80031414 = 0;
	D_8013FCD0_14EC80 = 0;
	D_80048176 = 0;
	D_80052ACC = 0;
	D_80052550 = 0;
	D_80031410 = 0;
	func_8012D824_13C7D4();
	func_80017AE0_186E0();
	func_800048B8_54B8();
	func_800048E8_54E8();
	func_80004918_5518();
	D_80047B70.unk0 = 0;
	D_80047F80 = 0;
	func_800A17EC_B079C();
	func_800B41C8_C3178((u8)((spawnX >> 8) + 0x77), (u8)((spawnY >> 8) + 0x77), (u8 *)postData, 0);
	ResetNearbyTreeInstances(spawnX, spawnY);
	func_8007AA0C_899BC();
	func_8011694C_1258FC();
	func_800EA280_F9230();
	func_800F3670_102620();
	func_800EA434_F93E4();
	func_80124BA8_133B58();
	InitAmmunition();
	InitSpecialEffects();
	func_8009BAC0_AAA70();
	func_8001A500_1B100(0);
	func_800A5D3C_B4CEC();
	func_80073A74_82A24();
	func_800AE588_BD538();
	if ((warpPointNumber == 5) && (currentLevel != LEVEL_COMET))
	{
		func_800AF348_BE2F8(0x32);
	}
	func_80007548_8148();
	func_80017AAC_186AC();
	CloseCurrentLevelGates();
	func_80004AEC_56EC();
	{
		f32 fx = (f32)spawnX;
		f32 fz = (f32)spawnY;
		Unk80052B2C *obj = &D_80052AE8;

		obj->unk0 = fx;
		obj->unk4 = 4000.0f;
		obj->unk8 = fz;
		obj->unkC = fx;
		obj->unk10 = 1000.0f;
		obj->unk14 = fz;
		obj->unk18 = spawnX;
		obj->unk1A = spawnY;
		obj->unk3C = spawnX;
		obj->unk3E = spawnY;
		obj->unk1C = 0x1770;
		obj->unk1E = 0x19;
		obj->vehicleIndex = 0;
		obj->heading = 0;
		obj->vehicle = (VehicleInstance *)vehicleInstances;
	}
	func_800FCA5C_10BA0C();
	ParseMissionFile();
	func_80075E50_84E00();
	func_800BDDA0_CCD50();
	D_80052B34->facing = sp26;
	D_80052B2C->unk1C = 0x12C;
	D_80052B2C->unk1E = 0x71C;
	c0 = coss(D_80052B2C->unk1E);
	D_80052B2C->unk0 = ((((((f32)coss(0xFA0)) * (1.0 / 32768.0)) * (D_80052B2C->unk1C)) * (((f32)c0) * (1.0 / 32768.0))) + D_80052B2C->unkC);
	D_80052B2C->unk4 = (((((f32)sins(D_80052B2C->unk1E)) * (1.0 / 32768.0)) * (D_80052B2C->unk1C)) + (D_80052B34->positionY));
	c0 = coss(D_80052B2C->unk1E);
	D_80052B2C->unk8 = ((((((f32)sins(0xFA0)) * (1.0 / 32768.0)) * (D_80052B2C->unk1C)) * (((f32)c0) * (1.0 / 32768.0))) + D_80052B2C->unk14);
	cullDisabled = 0;
	D_8004DC60 = 0;
	SetCurrentShieldWallBounds();
	func_800FAC90_109C40();
	if (showDemoText == 1)
	{
		D_800313C8 = 2;
		RunLevelMissionFunction(0x13, 0);
	}
	PlayNextOutsideMusic();
	if (beaconsDeployed != 0)
	{
		if (currentLevel != LEVEL_COMET)
		{
			func_800A5EE8_B4E98((u8)currentShieldWallIndex);
		}
		else
		{
			RunLevelMissionFunction(0x10, 0);
			D_801493E0 = 0;
		}
	}
	D_801493E2 = 1;
}

void func_80070BFC_7FBAC(void) {
	func_80011E14_12A14((u8)currentLevel);
	func_80004CC8_58C8();
	func_80004D38_5938();
	D_80052B2C = &D_80052AE8;

	gSPClipRatio(displayListCursor++, FRUSTRATIO_4);
}

// drawSky?
void func_80070CC0_7FC70(void) {
	gSPDisplayList(displayListCursor++, K0_TO_PHYS(D_800311A8));
	func_80004F64_5B64();
	func_800069FC_75FC();

	if (cullDisabled != 3 && D_8004DC60 != 0) {
		D_8004DC60 = MAX(D_8004DC60 - sceneTicks, 0);
	}

	if (D_8004DC60 != 0) {
		gDPSetCycleType(displayListCursor++, G_CYC_FILL);
		gDPSetFillColor(displayListCursor++, 0);
		gDPPipeSync(displayListCursor++);
		gDPFillRectangle(displayListCursor++, 0, 0, displayWidth - 1, D_8004DC60 - 1);
		gDPFillRectangle(displayListCursor++, 0, screenHeight - D_8004DC60 - 1, displayWidth - 1, screenHeight - 1);
		gDPPipeSync(displayListCursor++);
		gDPSetCycleType(displayListCursor++, G_CYC_1CYCLE);
		gDPSetScissor(displayListCursor++, G_SC_NON_INTERLACE, 0, D_8004DC60, displayWidth, screenHeight - D_8004DC60);
	} else {
		gDPSetScissor(displayListCursor++, G_SC_NON_INTERLACE, 0, 0, displayWidth, screenHeight);
	}

	gSPDisplayList(displayListCursor++, K0_TO_PHYS(D_800311D0));
}

// Set world fog
// US func_80070FB8_7FF68 (src: GUESS, high)
// EU func_80070FE8_80AC8
void SetWorldFog(void) {
	f32 depthScale;
	f32 end;
	s32 factor;
	s32 offset;
	s32 near = cullDisabled ? D_80157574 : 15;
	s32 far = cullDisabled ? D_80157576 : 0x500;

	gDPSetFogColor(displayListCursor++, D_80047743, D_80047744, D_80047745, D_800313F4_31FF4);
	if (terrainDistanceMultiplier == 1 || D_800313FC_31FFC <= D_800313F8_31FF8 || far <= near) {
		gSPFogPosition(displayListCursor++, D_800313F8_31FF8, D_800313FC_31FFC);
		return;
	}
	/* Convert the original projected fog distances to the extended projection.
	 * Scaling both camera-space fog distances and the far plane shrinks their
	 * projected offsets from 1000 by this ratio.
	 */
	depthScale = (f32)(far - near) / (far * terrainDistanceMultiplier - near);
	end = 1000.0f - (1000 - D_800313FC_31FFC) * depthScale;
	factor = 128000.0f / ((D_800313FC_31FFC - D_800313F8_31FF8) * depthScale);
	if (factor > 32767) {
		factor = 32767;
	}
	offset = 256.0f - (end - 500.0f) * factor / 500.0f;
	gSPFogFactor(displayListCursor++, factor, offset);
}

// Set object fog
// Used to flash aliens/buildings when damaged
// US func_800710D4_80084 (src: GUESS, medium)
// EU func_80071104_80BE4
void SetObjectFlashFog(u8 arg0, u8 arg1, u8 arg2) {
	gDPSetFogColor(displayListCursor++, arg0, arg1, arg2, 0xFF);
	gSPFogPosition(displayListCursor++, 0, 100);
}

void func_80071148_800F8(u8 arg0, u8 arg1) {
	D_80149448 = 1;
	D_80149449 = arg0;
	D_8014944A = arg1;
	D_8014944B = arg1;
}

// US func_80071178_80128 (src: GUESS, medium)
// EU func_800711A8_80C88
void ApplyPlayerHurtFlash(void) {
	s32 ticks = sceneTicks;

	if (ticks == 0) {
		if ((D_80149449 > 0) && (D_8014944A > 0) && (D_80149448 == 1)) {
			SetObjectFlashFog(0xBE, 0xBE, 0xFF);
		}
		return;
	}

	while (ticks-- && ((s32) D_80149449 > 0)) {
		if ((s32) D_8014944A > 0) {
			if ((D_80149448 == 1) && (ticks == 0)) {
				SetObjectFlashFog(0xBE, 0xBE, 0xFF);
			}
			D_8014944A -= 1;
			continue;
		}
		if (D_80149448 == 1) {
			D_80149449 -= 1;
		}
		D_80149448 = 1 - D_80149448;
		D_8014944A = D_8014944B;
	}
}

// Draw ground tiles, water, objects, and HUD
// US func_80071228_801D8
#ifdef SC64_TRACE_CPU_SPLIT
extern u32 sc64TerrainCpuTicks;
extern u32 sc64SceneCpuTicks;
extern u32 sc64SimulationCpuTicks;
#endif
#ifdef SC64_TRACE_SIMULATION
extern u32 sc64SimulationStages[6];
#define RECORD_SIMULATION_STAGE(index) do { \
	const u32 now = osGetCount(); \
	sc64SimulationStages[index] = now - stageStart; \
	stageStart = now; \
} while (0)
#else
#define RECORD_SIMULATION_STAGE(index) ((void)0)
#endif

/* Draws everything up to the HUD. Returns 0 if it ran out of graphics memory; the frame then has no HUD either. */
static s32 DrawSceneWorld(void)
{
	s32 saved[3];
	s32 offset;
#ifdef SC64_TRACE_CPU_SPLIT
	u32 terrainStart;
#endif
	func_800E8890_F7840();

	gSPMatrix(displayListCursor++, K0_TO_PHYS(&D_80031160), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
	gSPSetGeometryMode(displayListCursor++, G_LIGHTING);
	gSPDisplayList(displayListCursor++, D_80031200);

	SetWorldFog();
#ifdef SC64_TRACE_CPU_SPLIT
	terrainStart = osGetCount();
#endif
	DrawTileBuffer(0);
#ifdef SC64_TRACE_CPU_SPLIT
	sc64TerrainCpuTicks = osGetCount() - terrainStart;
#endif
	ClearDynamicLightBuffer();

	if (D_80052ACB == 0)
	{
		SetupForShadows();

		DrawComplexObjectShadows();

		DisplayVehicleShadows();

		DrawLegsShadows();

		DrawNonZBufferedEffects();

		StopDrawingShadows();
	}

	if (D_80052ACB == 2)
	{
		return 0;
	}

	DrawLegs();
	if (D_80052ACB == 2)
	{
		return 0;
	}

	gSPSetGeometryMode(displayListCursor++, G_CULL_BACK);
	gSPDisplayList(displayListCursor++, D_800311D0);
	gDPSetRenderMode(displayListCursor++, G_RM_FOG_SHADE_A, G_RM_AA_ZB_OPA_INTER2);
	gDPPipeSync(displayListCursor++);

	func_80124D60_133D10();

	if (D_80052ACB == 2)
	{
		return 0;
	}

	if (D_80052ACA != GAME_PHASE_BOSS)
	{
		DisplayTrees();
	}

	if (D_80052ACB == 2)
	{
		return 0;
	}

	DisplayVehicles(0);

	if (D_80052ACB == 2)
	{
		return 0;
	}

	DisplayDeadVehicles();
	if (D_80052ACB == 2)
	{
		return 0;
	}

	if (cullDisabled != 0)
	{
		DisplayVehicles(1);
	}

	if (D_80052ACB == 2)
	{
		return 0;
	}

	if ((D_80052ACA != GAME_PHASE_BOSS) || (currentLevel == LEVEL_COMET))
	{

		if (D_80159320 & 0x80)
		{
			saved[0] = D_800311A0.unk0;
			saved[1] = D_800311A0.unk2;
			saved[2] = D_800311A0.unk4;

			offset = (s32)(((f32)sins((u16)(D_80052A8C << 12)) * (1.0 / 32768.0)) * 32.0);
			D_800311A0.unk2 += offset;
			D_800311A0.unk0 -= offset >> 1;
			D_800311A0.unk4 -= offset >> 1;
		}

		func_80118774_127724();

		if (D_80159320 & 0x80)
		{
			D_800311A0.unk0 = saved[0];
			D_800311A0.unk2 = saved[1];
			D_800311A0.unk4 = saved[2];
		}
	}

	if (D_80052ACB == 2)
	{
		return 0;
	}

	DrawComplexObjects();

	if (D_80052ACB == 2)
	{
		return 0;
	}

	if (currentLevel == LEVEL_COMET)
	{
		RunLevelMissionFunction(0x11, 0);
	}
	if (currentLevel == LEVEL_AMERICA)
	{
		RunLevelMissionFunction(0xE, 0);
	}

	if (D_80052ACB == 2)
	{
		return 0;
	}

	DisplayBeacons();

	if (D_80052ACB == 2)
	{
		return 0;
	}

	DisplaySignposts();

	if (D_80052ACB == 2)
	{
		return 0;
	}

	if (cullDisabled == 0)
	{
		gSPDisplayList(displayListCursor++, D_80031230);

		func_800A3490_B2440(D_80159020);

		gSPDisplayList(displayListCursor++, D_80031200);

		gSPMatrix(displayListCursor++, K0_TO_PHYS(&D_80031160), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
		gDPSetTextureLUT(displayListCursor++, G_TT_RGBA16);
		gSPSetGeometryMode(displayListCursor++, G_SHADE | G_FOG | G_SHADING_SMOOTH);
		gDPSetRenderMode(displayListCursor++, G_RM_FOG_SHADE_A, G_RM_AA_ZB_OPA_INTER2);
		gDPSetCycleType(displayListCursor++, G_CYC_2CYCLE);
		gDPSetCombineMode(displayListCursor++, G_CC_SHADE, G_CC_PASS2);
		gDPSetTextureFilter(displayListCursor++, G_TF_BILERP);
		gSPTexture(displayListCursor++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
		gDPPipeSync(displayListCursor++);
		gSPSetGeometryMode(displayListCursor++, G_ZBUFFER | G_CULL_BACK | G_LIGHTING);

		ApplyPlayerHurtFlash();
		DisplayVehicles(1);
		SetWorldFog();

		gDPSetCycleType(displayListCursor++, G_CYC_1CYCLE);
	}

	gDPSetTextureLUT(displayListCursor++, G_TT_NONE);
	gSPClearGeometryMode(displayListCursor++, G_LIGHTING);
	gDPPipeSync(displayListCursor++);
	gSPMatrix(displayListCursor++, K0_TO_PHYS(&D_80031160), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);

	if (D_80052ACB == 2)
	{
		return 0;
	}

	DisplayFXUnderWater();

	if (D_80052ACB == 2)
	{
		return 0;
	}

	/* No boss arena shows the water surface. */
	if (D_80052ACA != GAME_PHASE_BOSS)
	{
		DrawVtxBufferWater(0, 1);
	}

	if (D_80052ACB == 2)
	{
		return 0;
	}

	DisplayGates();

	if (D_80052ACB == 2)
	{
		return 0;
	}

	if (D_80052ACA != GAME_PHASE_BOSS)
	{
		DrawShieldWalls();
	}

	if (D_80052ACB == 2)
	{
		return 0;
	}

	if (D_80052ACB != 2)
	{
		DisplayFXOnWater();
	}

	if (D_80052ACB == 2)
	{
		return 0;
	}

	gSPDisplayList(displayListCursor++, D_80031230);

	DisplayLasers();

	if (D_80052ACB == 2)
	{
		return 0;
	}

	DrawGhostTarget();

	if (D_80052ACB == 2)
	{
		return 0;
	}

	return 1;
}

void DrawScene(void)
{
	s32 complete = 1;

	if (!sceneSkipped)
	{
		complete = DrawSceneWorld();
	}
	else if (D_80052B34->typeIndex == VEHICLE_ADAM && D_801493E0 != 0)
	{
		/* Drawing the player has this effect, which the simulation relies on (RoundPlayerPosition). */
		MoveVehicleY(D_80052B34, 0.0f);
		MoveVehicleZ(D_80052B34, 0.0f);
	}
	EndScenePoses();
	hudReplay.start = NULL;
	if (!complete)
	{
		return;
	}
	if (sceneTicks == 0)
	{
		ReplayHud();
		return;
	}
	MarkHudStart();

	gSPViewport(displayListCursor++, K0_TO_PHYS(currentViewport));
	guPerspective((void *)(D_8005BB20 + 0x140), &D_801493D6, (f32)D_80149404, GAMEPLAY_ASPECT_RATIO, 10.0f, 10000.0f, 1.0f);
	gSPPerspNormalize(displayListCursor++, D_801493D6);
	gSPDisplayList(displayListCursor++, D_800311D0);
	gSPMatrix(displayListCursor++, K0_TO_PHYS(*(&D_8005BB20) + 0x140), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_PROJECTION);
	gSPMatrix(displayListCursor++, K0_TO_PHYS(*(&D_8005BB20) + 0x200), G_MTX_NOPUSH | G_MTX_MUL | G_MTX_PROJECTION);

	DisplayScanner();
}

void func_80071E88_80E38(Unk80052B2C* arg0) {
	D_80149430 = (s16) arg0->unkC;
	D_80149432 = (s16) arg0->unk14;
	loadWindowCenterX = arg0->unk3C;
	loadWindowCenterZ = arg0->unk3E;
	D_80047954 = (f32) arg0->unk0 * 0.25;
	D_80047958 = (f32) arg0->unk4 * 0.25;
	D_8004795C = (f32) arg0->unk8 * 0.25;
}

// guess_doGamePlay
void func_80071F28_80ED8(void)
{
#ifdef SC64_TRACE_CPU_SPLIT
	u32 sceneStart = osGetCount();
	u32 simulationStart;
#endif
#ifdef SC64_TRACE_SIMULATION
	u32 stageStart;
#endif
	D_80052B34 = D_80052B2C->vehicle;
	D_80149440 = D_80052B2C->vehicleIndex;
	DrawScene();
#ifdef SC64_TRACE_CPU_SPLIT
	simulationStart = osGetCount();
	sc64SceneCpuTicks = simulationStart - sceneStart;
#endif
#ifdef SC64_TRACE_SIMULATION
	stageStart = simulationStart;
#endif
	func_801052E8_114298(D_80052B2C, &currentControllerStates[CONTROLLER_ONE]);
	D_80149406 = -D_80149406;
	if (D_80149406 > 0)
	{
		D_80149406 -= (s16)D_80149406 >> 1;
		D_80149406 -= 1;
	}
	if (D_80149406 >= 0x12D)
	{
		D_80149406 = 0x12C;
	}
	RECORD_SIMULATION_STAGE(0);
	func_800BDDCC_CCD7C();
	RunQueuedCallbacks();
	func_800BD8B8_CC868();
	func_800E72A0_F6250();
	func_8012B26C_13A21C();
	RECORD_SIMULATION_STAGE(1);
	UpdateVehicles();
	RECORD_SIMULATION_STAGE(2);
	func_80112F98_121F48();
	if ((D_8004D148 != 0) && (D_80159260 == 0))
	{
		func_800F4DB0_103D60();
		func_800AE6CC_BD67C();
		func_8007AAEC_89A9C();
	}
	func_800FB504_10A4B4();
	UpdateFlamethrower();
	RECORD_SIMULATION_STAGE(3);
	OpenPauseMenuIfStartPressed();
	UpdateAimReticle();
	func_8012E258_13D208();
	func_8011A604_1295B4();
	func_800A854C_B74FC();
	func_800A7C6C_B6C1C();
	RECORD_SIMULATION_STAGE(4);
	if (currentLevel == LEVEL_COMET)
	{
		RunLevelMissionFunction(0x12, 0);
	}
	func_80075AA4_84A54();
	func_800A68CC_B587C();
	UpdateWeaponSelection();
	func_800BE5C0_CD570();
	func_800BED30_CDCE0();
	RunLevelMissionFunction(0x45, 0);
	RECORD_SIMULATION_STAGE(5);
#ifdef SC64_TRACE_CPU_SPLIT
	sc64SimulationCpuTicks = osGetCount() - simulationStart;
#endif
}

void func_800720B8_81068(void)
{
	D_80052B34 = D_80052B2C->vehicle;
	D_80149440 = D_80052B2C->vehicleIndex;
	DrawScene();
}

#ifdef BOOT_TO_BOSS
/*
 * Boss benchmark input (BOOT_TO_BOSS=<level>). The script runs once per game frame, so a build
 * replays the same fight on every boot: hold fire, steer in a slow circle, page through dialogue
 * with A and keep the player vehicle at full hit points.
 */
u32 bossBenchmarkFrame;

static void BossBenchmarkInput(void) {
	static u16 previousButtons;
	OSContPad *pad = &currentControllerStates[CONTROLLER_ONE];
	u32 frame = bossBenchmarkFrame++;
	s16 angle = frame * 0xC0;

	if (gameplayMode == GAMEPLAY_MODE_NORMAL && talkyIndex == -1) {
		pad->button = BUTTON_Z;
	} else {
		pad->button = (frame & 8) ? BUTTON_A : 0;
	}
	pad->stick_x = (coss(angle) * 60) >> 15;
	pad->stick_y = (sins(angle) * 60) >> 15;
	previousControllerButtonStates[CONTROLLER_ONE] = previousButtons;
	controllerButtonStates[CONTROLLER_ONE] = previousButtons = pad->button;
	if (D_80052B34 != NULL) {
		D_80052B34->hitPoints = vehicleTypes[D_80052B34->typeIndex].hitPoints;
	}
}
#endif

/* The sky counts the letterbox bars down by sceneTicks, so a skipped scene can leave it out. */
static void DrawTickSky(void)
{
	if (!sceneSkipped)
	{
		func_80070CC0_7FC70();
	}
}

/* One tick of the game: input, camera, scene, simulation and HUD, as a retail frame did it. Returns 1 to leave the level. */
static s32 RunOutsideTick(void)
{
	s32 exitFlag = 0;
	s32 frames = submittedFrameCount;
	s32 xxx;

	hudReplay.start = NULL;
#ifdef BOOT_TO_BOSS
	BossBenchmarkInput();
#endif
	sceneryScanGeneration++;
	if ((gameplayMode == GAMEPLAY_MODE_LEVEL_ENDING) && (talkyIndex == (-1)))
	{
		currentControllerStates[0].button = 0;
		currentControllerStates[0].stick_x = 0;
		currentControllerStates[0].stick_y = 0;
	}
	ClearHeldButtons(0x1000, 0);
	if (cullDisabled == 2)
	{
		ClearHeldButtons(0xDF03, 1);
	}
	else
	{
		ClearHeldButtons(0xDF3F, 1);
	}
	func_80070BFC_7FBAC();
	func_800BC2F8_CB2A8(D_80052B34->positionX, D_80052B34->positionZ);
	if (D_801493E6 != 0)
	{
		if (beaconsDeployed == 0)
		{
			RunLevelMissionFunction(0x15, 0);
			D_801493E6 = 0;
		}
	}
	if (showDemoText == 1)
	{
		SetRainbowTextColor();
		drawText("%Y", -12);
		drawText("%@Demo", 15, 0);
	}
	if (isButtonNewlyPressed(CONTROLLER_TWO, BUTTON_R))
	{
		openCurrentStageGate();
	}
	tickRanScene = IsTickedMode();
	switch (gameplayMode)
	{
	case GAMEPLAY_MODE_PAUSE_MENU:

	case GAMEPLAY_MODE_DIALOGUE:
		setRandomSeed(0xFACADE);
		func_800E87C8_F7778();
		BeginScenePoses();
		DrawTickSky();
		func_800720B8_81068();
		func_800A140C_B03BC();
		DrawTickText();
		break;

	case GAMEPLAY_MODE_UNKB:
		func_800F0094_FF044();
		DrawTickSky();
		func_800E87C8_F7778();
		BeginScenePoses();
		func_80071F28_80ED8();
		func_800A140C_B03BC();
		DrawTickText();
		if (!sceneSkipped)
		{
			GenerateVehicleShadow();
		}
		D_80052A8C++;
		break;

	case GAMEPLAY_MODE_NORMAL:
		func_800E87C8_F7778();
		BeginScenePoses();
		DrawTickSky();
		func_80071F28_80ED8();
		func_800A140C_B03BC();
		DrawTickText();
		if (!sceneSkipped)
		{
			GenerateVehicleShadow();
		}
		D_80052A8C++;
		break;

	case GAMEPLAY_MODE_LEVEL_START_CUTSCENE:
		RunQueuedCallbacks();
		func_800F0094_FF044();
		func_800E72A0_F6250();
		func_800BD8B8_CC868();
		OpenPauseMenuIfStartPressed();
		DrawTickSky();
		func_800E87C8_F7778();
		BeginScenePoses();
		D_80052B34 = D_80052B2C->vehicle;
		D_80149440 = D_80052B2C->vehicleIndex;
		DrawScene();
		func_800A140C_B03BC();
		DrawTickText();
		if (!sceneSkipped)
		{
			GenerateVehicleShadow();
		}
		D_80052A8C++;
		break;

	case GAMEPLAY_MODE_END_OF_LEVEL:
		setRandomSeed(0xFACADE);
		func_800E87C8_F7778();
		BeginScenePoses();
		DrawTickSky();
		func_800720B8_81068();
		func_800A140C_B03BC();
		DrawTickText();
		if (D_8013D580_14C530 != 0)
		{
			gameplayMode = GAMEPLAY_MODE_NORMAL;
			D_8013D580_14C530 = 0;
			D_80048170 = 0;
			D_8004816E = D_80048170;
			D_80048176 = 0;
		}
		break;

	case GAMEPLAY_MODE_LEVEL_MAP:
		PlayMapMusic();
		func_8009811C_A70CC();
		UpdateLevelTimer((s16)1);
		if (D_80052550 != 0)
		{
			gameplayMode = GAMEPLAY_MODE_INSIDE;
			D_80052550 = 0;
		}
		else
		{
			if (D_80052B34->typeIndex == VEHICLE_ADAM)
			{
				if ((playerStateFlags & PLAYER_STATE_FLAG_SWIMMING) == 0)
				{
					if (D_80159300 == 0)
					{
						func_800EA5B8_F9568();
						func_800EA434_F93E4();
					}
				}
			}
		}
		pauseMenuAlpha = 0;
		break;

	case GAMEPLAY_MODE_INVENTORY:
		PlayInventoryMusic();
		guess_displayInventory();
		if (D_80052550 != 0)
		{
			gameplayMode = GAMEPLAY_MODE_INSIDE;
			D_80052550 = 0;
		}
		else
		{
			func_80116784_125734();
		}
		pauseMenuAlpha = 0;
		break;

	case GAMEPLAY_MODE_INSIDE:
		func_80008C18_9818();
		func_800EA5B8_F9568();
		RunInsideGameplay();
		func_800BED0C_CDCBC();
		func_800EA434_F93E4();
		func_80116784_125734();
		FindBuildingDoorForInterior();
		func_80117F34_126EE4();
		func_800EC330_FB2E0();
		if (D_80047968 != 0)
		{
			cullDisabled = 0;
			D_8004DC60 = 0;
		}
		currentShieldWallIndex = func_800B0F20_BFED0(D_80052B34->positionX, D_80052B34->positionZ);
		SetCurrentShieldWallBounds();
		GiveDelayedPowerUps();
		func_80115A74_124A24();
		UpdateLevelTimer((s16)1);
		if (gameplayMode == GAMEPLAY_MODE_LEVEL_ENDING)
		{
			exitFlag = 1;
		}
		break;

	case GAMEPLAY_MODE_LEVEL_ENDING:
		D_800476A2 = 1;
		func_800E87C8_F7778();
		BeginScenePoses();
		DrawTickSky();
		func_80071F28_80ED8();
		func_800A140C_B03BC();
		DrawTickText();
		if (!sceneSkipped)
		{
			GenerateVehicleShadow();
		}
		D_80052A8C++;
		if (D_80052AD4-- <= 0)
		{
			exitFlag = 1;
		}
		if (D_80052AD4 == 30)
		{
			HideHudPanels();
		}
		if (transitionRequest == 2)
		{
			if (D_80052AD4 < 20)
			{
				xxx = ((-D_80052AD4) * 13) + 260;
				func_800E35E0_F2590((u8)((xxx >= 256) ? 0xFF : xxx));
			}
		}
		if ((D_80159320 << 4) < 0)
		{
			drawText("%C%@UNLUCKY ANDREW!", 0xFF, 0, 0, 0x80, 5);
		}
		break;

	case GAMEPLAY_MODE_SAVE_BEACON:

	case GAMEPLAY_MODE_UNK5:

	case GAMEPLAY_MODE_LOADING_LEVEL:

	case GAMEPLAY_MODE_UNK8:

	case GAMEPLAY_MODE_FRONTEND:

	case GAMEPLAY_MODE_UNKE:

	case GAMEPLAY_MODE_LEVEL_ENDED:
		break;
	}

	D_80052AD8++;
	if ((gameplayMode != GAMEPLAY_MODE_END_OF_LEVEL) && (D_80052AD0 == 0))
	{
		gameplayMode = GAMEPLAY_MODE_LEVEL_ENDING;
	}
	if (submittedFrameCount != frames)
	{
		/* The map, an interior or a save beacon ran frames of its own: the display lists are now for a new frame. */
		tickRanScene = 0;
	}
	return exitFlag;
}

/* The rest of a tick, which retail did after finishing the frame's display lists. */
static void FinishOutsideTick(void)
{
	s32 gfxUsed;
	s32 dx;
	s32 dz;
	s16 angle;

	func_80073B78_82B28();
	if (gameplayMode != GAMEPLAY_MODE_LEVEL_MAP)
	{
		if ((D_801493D8 == 1) || (D_801493D8 == 2))
		{
			func_800E7B20_F6AD0(D_80052B34, D_801493D8);
		}
		if (gameplayMode == GAMEPLAY_MODE_NORMAL)
		{
			if (((D_80159320 << 13) < 0) && D_80158FF4 != 0)
			{
				dx = ((D_80052B2C->unk0 - D_80052B2C->unkC) / 4);
				dz = ((D_80052B2C->unk8 - D_80052B2C->unk14) / 4);
				gfxUsed = sqrtf((dx * dx) + (dz * dz));
				dx = ((D_80052B2C->unk0 - D_80158FF4[0]) / 4);
				dz = ((D_80052B2C->unk8 - D_80158FF4[2]) / 4);
				dz = (s32)sqrtf((f32)((dx * dx) + (dz * dz)));
				angle = Atan2s(dz, D_80052B2C->unk4 - ((f32)D_80158FF4[1]));
				D_801493DA = -((gfxUsed * ((f64)(f32)sins((u16)angle) / 32768)) / ((f64)(f32)sins((u16)(0x4000 - angle)) / 32768));
				D_801493D0 = 1;
			}
			else
			{
				D_801493DA = D_801493DA - (D_801493DA >> 2);
				D_801493D0 = 0;
			}
		}
	}
}

/* Draws the last tick's scene again, exactly on that tick. Nothing that the simulation uses may change here. */
static void RedrawOutsideScene(void)
{
	u32 seed = D_800476C0;

	func_80070BFC_7FBAC();
	if (gameplayMode == GAMEPLAY_MODE_PAUSE_MENU || gameplayMode == GAMEPLAY_MODE_DIALOGUE ||
		gameplayMode == GAMEPLAY_MODE_END_OF_LEVEL)
	{
		setRandomSeed(0xFACADE);
	}
	sceneTicks = 0;
	BeginScenePoses();
	func_80070CC0_7FC70();
	if (cullDisabled != 0)
	{
		WriteScriptedCameraMatrices(1);
	}
	DrawScene();
	D_800476C0 = seed;
}

/* Runs a tick without drawing the scene, and drops the display lists that the rest of it makes. */
static void RunSkippedTick(void)
{
	Gfx *list = displayListCursor;
	Gfx *lines = D_8005BB30;
	Vtx *vertices = vertexCursor;
	Mtx *matrices = matrixCursor;

	sceneSkipped = 1;
	RunOutsideTick();
	FinishOutsideTick();
	sceneSkipped = 0;

	if (tickRanScene)
	{
		displayListCursor = list;
		D_8005BB30 = lines;
		vertexCursor = vertices;
		matrixCursor = matrices;
	}
}

/* Finishes the frame's display lists. */
static void FinishOutsideFrame(s32 *maxGfxDl)
{
	s32 gfxUsed;

	func_8011DBA0_12CB50();
	BeginLegacyLinePass();
	func_80070BFC_7FBAC();
	gSPClearGeometryMode(displayListCursor++, 0xFFFFFFFF);
	gSPSetGeometryMode(displayListCursor++, G_SHADE | G_SHADING_SMOOTH);
	gDPPipeSync(displayListCursor++);
	if (D_8004DC60 != 0)
	{
		gDPSetScissor(displayListCursor++, G_SC_NON_INTERLACE, 0, D_8004DC60, displayWidth, screenHeight - D_8004DC60);
	}
	else
	{
		gDPSetScissor(displayListCursor++, G_SC_NON_INTERLACE, 0, 0, displayWidth, screenHeight);
	}
	gDPSetColorImage(displayListCursor++, 0, G_IM_SIZ_16b, 320, K0_TO_PHYS(D_8005BB48[D_80031B84_32784]));
	gSPDisplayList(displayListCursor++, D_800311D0);
	gSPDisplayList(displayListCursor++, D_80031200);
	SetWorldFog();
	gDPSetCombineMode(displayListCursor++, G_CC_SHADE, G_CC_PASS2);
	gDPSetRenderMode(displayListCursor++, G_RM_FOG_SHADE_A, G_RM_AA_ZB_XLU_LINE2);
	guPerspective((Mtx *)(D_8005BB20 + 0x180), &D_801493D6, D_80149404, GAMEPLAY_ASPECT_RATIO,
		D_80157574, D_80157576 * terrainDistanceMultiplier, 1.0f);
	gSPPerspNormalize(displayListCursor++, D_801493D6);
	gSPMatrix(displayListCursor++, K0_TO_PHYS(D_8005BB20 + 0x180), (G_MTX_NOPUSH | G_MTX_LOAD) | G_MTX_PROJECTION);
	gSPMatrix(displayListCursor++, K0_TO_PHYS(D_8005BB20 + 0x200), (G_MTX_NOPUSH | G_MTX_MUL) | G_MTX_PROJECTION);
	gSPMatrix(displayListCursor++, K0_TO_PHYS(&D_80031160), (G_MTX_NOPUSH | G_MTX_LOAD) | G_MTX_MODELVIEW);
	gSPBranchList(displayListCursor++, K0_TO_PHYS(D_8005BB20 + 0xE380));
	gDPFullSync(D_8005BB30++);
	gSPEndDisplayList(D_8005BB30++);
	D_80052ACB = 0;
	gfxUsed = ((s32)((((u32)displayListCursor) - ((u32)D_8005BB20)) - 0x280)) >> 3;
	if (gfxUsed >= 0x1C21)
	{
		D_80052ACB = 2;
	}
	else if (gfxUsed >= 0x1AB9)
	{
		D_80052ACB = 1;
	}
	if (D_80149380 != 0)
	{
		D_80149384 += gfxUsed;
	}
	if (maxGfxDl[3] < gfxUsed)
	{
		maxGfxDl[3] = gfxUsed;
	}
	gfxUsed = ((s32)((((u32)D_8005BB30) - ((u32)D_8005BB20)) + ((s32)0xFFFF1C80))) >> 3;
	if (D_80149380 != 0)
	{
		D_80149388 += gfxUsed;
	}
	if (maxGfxDl[2] < gfxUsed)
	{
		maxGfxDl[2] = gfxUsed;
	}
	gfxUsed = ((s32)((((u32)vertexCursor) - ((u32)D_8005BB20)) + ((s32)0xFFFF0B00))) >> 4;
	if (gfxUsed >= 0xED9)
	{
		D_80052ACB = 2;
	}
	else if (gfxUsed >= 0xE1B)
	{
		D_80052ACB = 1;
	}
	if (D_80149380 != 0)
	{
		D_8014938C += gfxUsed;
	}
	if (maxGfxDl[1] < gfxUsed)
	{
		maxGfxDl[1] = gfxUsed;
	}
	gfxUsed = ((s32)((((u32)matrixCursor) - ((u32)D_8005BB20)) + ((s32)0xFFFE1D80))) >> 6;
	if (gfxUsed >= 0x123)
	{
		D_80052ACB = 2;
	}
	else if (gfxUsed >= 0x115)
	{
		D_80052ACB = 1;
	}
	if (D_80149380 != 0)
	{
		D_80149390 += gfxUsed;
	}
	if (maxGfxDl[0] < gfxUsed)
	{
		maxGfxDl[0] = gfxUsed;
	}
	if (D_80149380 != 0)
	{
		D_80149380--;
		if (D_80149380 == 0)
		{
			D_80149394 = 300;
		}
	}
	if (currentControllerStates[CONTROLLER_TWO].button & BUTTON_Z)
	{
		if (D_80149380 == 0)
		{
			D_80149380 = 100; // For the next 100 frames, add the per-frame usage to:
			D_80149394 = 0;
			D_80149384 = 0; // graphics display-list commands
			D_80149388 = 0; // line-list commands
			D_8014938C = 0; // vertices
			D_80149390 = 0; // matrices
		}
	}
}

// US 800720F4_810A4
void doOutsideGameplayLoop(void)
{
	s32 exitFlag;
	s32 ticks;
	s32 units;
	s32 maxGfxDl[5];

	exitFlag = 0;
	maxGfxDl[3] = 0;
	maxGfxDl[2] = 0;
	maxGfxDl[1] = 0;
	maxGfxDl[0] = 0;

	transitionRequest = -1;
	func_80070440_7F3F0();
	ClearTextBuffer();
	D_80052AD4 = 60;
	func_800E8190_F7140();
	func_800E7B20_F6AD0(D_80052B34, D_801493D8);
	D_801493E0 = 1;
	gameplayMode = GAMEPLAY_MODE_NORMAL;
	D_801493E6 = 1;
	func_800EFFB4_FEF64();
	func_800BED0C_CDCBC();
	tickClockReset = 1;
	posesValid = 0;
	hudReplay.copy = NULL;
	units = TickUnits();
	do
	{
		UpdateLevelTimer(0);
		osRecvMesg(&frameStartMesgQueue, &D_80068038, OS_MESG_BLOCK);
		outdoorSamplesInput = 0;

		ticks = CountDueTicks();
		if (ticks == 0 && !CanRedrawScene())
		{
			/* Run the next tick early. */
			ticks = 1;
			tickLead = MIN(tickLead + units, units);
		}
		poseWeight = (units - tickLead) * 256 / units;

		if (ticks == 0)
		{
			RedrawOutsideScene();
			FinishOutsideFrame(maxGfxDl);
		}
		else
		{
			sceneTicks = 1;
			if (!frameInputSampled)
			{
				SampleTickInput();
			}
			/* The last frames of a level fade out one tick at a time. */
			while (--ticks > 0 && IsTickedMode() && gameplayMode != GAMEPLAY_MODE_LEVEL_ENDING)
			{
				RunSkippedTick();
				if (tickRanScene)
				{
					SampleTickInput();
				}
				else
				{
					ticks = 1;
					tickClockReset = 1;
				}
				sceneTicks++;
			}
			exitFlag = RunOutsideTick();
			FinishOutsideFrame(maxGfxDl);
			FinishOutsideTick();
			if (!tickRanScene)
			{
				/* Those frames took an unknown time. */
				tickClockReset = 1;
				posesValid = 0;
			}
		}
		KeepHudForRedraw();
		outdoorSamplesInput = !exitFlag;
		SendOutdoorDisplayList(&displayListDoneMesgQueue, &D_800314CC_320CC, 1);
		submittedFrameCount++;
	} while (exitFlag == 0);
	D_80052ACA = GAME_PHASE_FRONTEND;
	gameplayMode = GAMEPLAY_MODE_LEVEL_ENDED;
	func_800EA5B8_F9568();
	func_8001599C_1659C();
}

/* Never called: makes up for the debug checks removed from DrawScene and missions.c, keeping the
 * code after them in place. Resize it when the code above changes size. */
#pragma GLOBAL_ASM("src/overlay_gameplay/outside/7F220_pad.s")
