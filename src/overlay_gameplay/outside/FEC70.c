#include <ultra64.h>
#include "common.h"
#include "core/FD80.h"
#include "core/linker_symbols.h"
#include "linker/rom_assets.h"
#include "overlay_gameplay/outside/101840.h"
#include "overlay_gameplay/outside/linker_symbols.h"
#include "core/17EE0.h"
#include "overlay_gameplay/outside/108BF0.h"
#include "overlay_gameplay/outside/1312D0.h"
#include "overlay_gameplay/outside/857E0.h"
#include "overlay_gameplay/outside/BF9C0.h"
#include "overlay_gameplay/outside/buildings.h"
#include "overlay_gameplay/outside/CFE30.h"
#include "overlay_gameplay/outside/F9230.h"
#include "overlay_gameplay/outside/FEC70.h"
#include "overlay_gameplay/outside/1416E0.h"
#include "core/loader.h"
#include "core/53F0.h"
#include "core/1050.h"
#include "core/12C80.h"
#include "overlay_gameplay/outside/trigger.h"

u32 D_8013FCC4_14EC70[1] = {(u32)&vehicleInstances[63]};

// Mod: the level intro whose skip state below is current
static s32 sModLevelIntroCutscene = 0;
// Mod: set by a skip; holds the pause menu shut until Start is let go, so the press that skipped doesn't also pause.
u8 gModIntroSkipStartLatch = 0;
// Mod: Start was pressed during the intro before it could be skipped (its first step sets the scene up).
static u8 sModIntroSkipRequested = 0;
// Mod: controller 1's raw buttons last frame, to see a new Start press
static u16 sModIntroPrevButtons = 0;

// Mod: called every frame by the level intro cutscenes (func_800F1DDC_100D8C for levels 1-4, the Comet's own in its
// overlay) in place of the original skip check, which needed the never-set debug flag D_80031B50_32750.
// A cutscene turns game input off (D_800476A2 = 0 blanks currentControllerStates), so this reads the raw pad.
// Returns 1 when the intro should skip now.
s32 ModShouldSkipLevelIntro(s32 introStep)
{
	u16 buttons = D_800475B8[CONTROLLER_ONE].button;

	if (sModLevelIntroCutscene != introStep)
	{
		// First frame of this intro: a Start already held from before it doesn't count
		sModLevelIntroCutscene = introStep;
		sModIntroSkipRequested = 0;
		sModIntroPrevButtons = buttons;
	}
	if ((buttons & BUTTON_START) && !(sModIntroPrevButtons & BUTTON_START))
	{
		sModIntroSkipRequested = 1;
	}
	sModIntroPrevButtons = buttons;
	if (sModIntroSkipRequested && (D_80157F8C > 0))
	{
		sModIntroSkipRequested = 0;
		sModLevelIntroCutscene = 0; // the next time an intro runs, it starts fresh
		gModIntroSkipStartLatch = 1;
		return 1;
	}
	return 0;
}

void func_800EFE50_FEE00(u8 arg0) {
	func_800101F0_10DF0((s32)D_80157E90,
		((u32)cutsceneCameraRecordsSegAddr & 0xFFFFFF) + ((arg0 * 0x78) & 0xFFFF) + (s32)_animation_dataSegmentRomStart,
		0x78);
}

/// Cutscene stuff
/// 800EFEB4 is called and triggers cutscenes (may need to be followed by 80013468)
/// Greece values:
/// a0 = cutscene code pointer?
/// 800F1DDC = 0
/// 802D52C4 = 1
/// 800F1134 = 4
/// 802D57A0 = 5
/// 802D64D0 = 6
/// 802D6904 = 7
/// 
/// a1 = cutscene number
/// 0 = Alpha Zero landing at stage start
/// 1 = Bridge lowering
/// 2 = Beacon launch
/// 3 = ?
/// 4 = Destroying Shield Generator
/// 5 = Raising Atlantis
/// 6 = Dark Adam blowing up bridge
/// 7 = Dark Adam blowing up planes
/// 	
/// a2 = bool, pause gameplay while cutscene active?
void func_800EFEB4_FEE64(void *arg0, s16 arg1, s32 arg2)
{
	int new_var;
	if (D_80052AD0 != 0)
	{
		if (arg1 == 1)
		{
			D_8015EA2C = 0.0f;
		}
		D_800476A2 = 0;
		D_80047968 = 0;
		func_800EFE50_FEE00(arg1);
		D_80157F6A = arg1 & 0xffffffff;
		if (arg2 != 0)
		{
			gameplayMode = GAMEPLAY_MODE_LEVEL_START_CUTSCENE;
		}
		else
		{
			gameplayMode = GAMEPLAY_MODE_UNKB;
		}
		if (arg1 != 3)
		{
			D_801493E2 = 0;
		}
		D_80157F8C = 0;
		D_80157F8E = 0;
		new_var = 0;
		D_80157F90 = new_var;
		D_80157F70 = arg0;
		if (arg0 != NULL)
		{
			((void (*)(void))arg0)();
		}
		func_800F0340_FF2F0((u8 *)D_80157E90, 0, 5);
	}
}

void func_800EFFB4_FEF64(void) {
	s16 temp;

	switch (currentLevel) {
		case LEVEL_GREECE:
			if (FindActiveBuildingAtTile(0x46, -0x25) == -1) {
				
			}

			if (FindActiveBuildingAtTile(0x4A, -7) == -1) {
				
			}

			if (FindActiveBuildingAtTile(-0x13, -0x1F) == -1) {
				
			}
			/* fallthrough */
		case LEVEL_JAVA:
		default:
			temp = -1;
			break;
	}

	D_80157F68 = temp;
	D_80157F70 = 0;
	D_80157F8C = 0;
	D_80157F8E = 0;
	D_80068080 = 0;
	D_8004DC60 = 0x25;
	D_80157FB4 = 0;
	D_80157F96 = 0;
}

void func_800F0094_FF044(void) {
	if (-1 == D_80157F68) {
		D_8004DC60 = 0;
		return;
	}

	if (D_80157FB4 == 0) {
		if (D_80157F68 != 0) {
			D_80157FB4 = func_800F066C_FF61C();
			goto block_22;
		}
	}

	D_8015EA2C = 0.0f;
	D_801493E0 = 1;
	if ((D_80052ACA != GAME_PHASE_BOSS) || (currentLevel == LEVEL_COMET)) {
		D_801493E2 = 1;
	}
	D_80157FB4 = 0;
	D_80159DDF = 0xFF;
	D_80157F68 = -1;
	D_80068080 = 0;
	if (D_80052550 != 0) {
		gameplayMode = GAMEPLAY_MODE_INSIDE;
		D_80047968 = 1;
	} else {
		gameplayMode = GAMEPLAY_MODE_NORMAL;
		cullDisabled = 0;
		D_8004DC60 = 0;
	}
	PlayNextOutsideMusic();
	{
		s16 temp_a0;
		s16 temp_a1;
		s32 temp_v1_2;
		s32 temp_t0;

		temp_a0 = D_80052B2C->unk3C;
		temp_a1 = D_80052B2C->unk3E;
		temp_v1_2 = (temp_a0 >> 8) + 0x77;
		temp_t0 = (temp_a1 >> 8) + 0x77;
		ReloadTerrainRingBuffer((u8)temp_v1_2, (u8)temp_t0, (u8 *)postData, 0);
	}
	D_800476A2 = 1;
	return;

block_22:
	D_80157F90++;
	if ((D_80157F70 != 0) && (((s32 (*)(void))D_80157F70)() != 0)) {
		D_80157F8C = 0;
		D_80157F8E = 0;
		D_80157F70 = 0;
	}
}

void func_800F0234_FF1E4(void) {
	D_80157F68 = 0;
	D_80157F8C = 0;
	D_80157F8E = 0;
	D_80157F70 = 0;
	D_80157F96 = 0;
	D_80047968 = 1;
}

void func_800F02EC_FF29C(s16 arg0)
{
	D_80157F4C = (void *)((((s32)arg0) * 24) + ((s32)D_80157F58));
	D_80157F50 = (void *)((s32)D_80157F4C + 0x18);
	D_80157F64 = *((s16 *)((s32)D_80157F4C + 0xC));
	D_80157F54 = 0;
}

void func_800F0340_FF2F0(u8 *arg0, s16 arg1, s16 arg2) {
	CutsceneCameraKeyframe *entry;

	D_80157F58 = arg0;
	D_80157F5C = 0;
	D_80157F60 = arg1;
	D_80157F68 = arg2 - arg1;
	func_800F02EC_FF29C(D_80157F60 + D_80157F5C);
	entry = D_80157F4C;

	switch (entry->targetMode) {
	case 0:
		D_80157586 = entry->targetX;
		D_80157588 = entry->targetY;
		D_8015758A = entry->targetZ;
		break;

	case 1:
		D_80157586 = D_80052B34->positionX >> 2;
		D_80157588 = D_80052B34->positionY >> 2;
		D_80157588 += vehicleTypes[D_80052B34->typeIndex].height >> 3;
		D_8015758A = D_80052B34->positionZ >> 2;
		break;

	case 2:
		D_80157586 = (buildingInstances[entry->targetIndex].xCoord >> 2) + (u16) D_80159DE0;
		D_80157588 = (buildingInstances[entry->targetIndex].yCoord >> 2) + D_80159DE2;
		D_80157588 += buildingTypes[buildingInstances[entry->targetIndex].buildingType].unk14 >> 3;
		D_8015758A = (u16) D_80159DE4 + (buildingInstances[entry->targetIndex].zCoord >> 2);
		break;

	case 3:
		D_80157586 = vehicleInstances[entry->targetIndex].positionX >> 2;
		D_80157588 = vehicleInstances[entry->targetIndex].positionY >> 2;
		D_8015758A = vehicleInstances[entry->targetIndex].positionZ >> 2;
		break;
	}

	if (entry->cameraMode == 0) {
		D_80157580 = D_80157586 + entry->cameraX;
		D_80157582 = D_80157588 + entry->cameraY;
		D_80157584 = D_8015758A + entry->cameraZ;
	} else {
		D_80157580 = entry->cameraX;
		D_80157582 = entry->cameraY;
		D_80157584 = entry->cameraZ;
	}
	cullDisabled = 3;
	D_8004DC60 = 0x25;
	D_80157FB0 = 0;
	D_80157FAE = D_80157FB0;
	D_80157FAC = D_80157FAE;
}

s16 D_80157FC0;
s16 D_80157FC2;
s16 D_80157FC4;

s32 func_800F066C_FF61C(void) {
	static f32 D_80157FC8;
	static s16 D_80157FCC;
	static s16 D_80157FCE;
	s32 finished;
	s16 z, currentZ;
	f32 orbitXOffset;
	s16 x, y;
	s16 targetX, targetY, targetZ;
	struct {
		union { volatile s16 stored; s16 value; } z;
		union { volatile s16 stored; s16 value; } y;
		union { volatile s16 stored; s16 value; } x;
	} savedTarget;
	CutsceneCameraKeyframe *entry;
	f32 trig;
	f32 ratio;


	finished = 0;
	entry = D_80157F4C;

	switch (entry->targetMode) {
	case 0:
		savedTarget.x.stored = entry->targetX;
		targetY = entry->targetY;
		targetX = savedTarget.x.stored;
		savedTarget.z.stored = entry->targetZ;
		targetZ = savedTarget.z.stored;
		break;
	case 1:
		savedTarget.x.stored = D_80052B34->positionX >> 2;
		targetY = D_80052B34->positionY;
		targetX = savedTarget.x.stored;
		targetY >>= 2;
		targetY += vehicleTypes[D_80052B34->typeIndex].height >> 3;
		savedTarget.z.stored = D_80052B34->positionZ >> 2;
		targetZ = savedTarget.z.stored;
		break;
	case 2: {
		s32 index = (s32)(s64)(s32)(u64)(s32)(s64)entry->targetIndex;
		BuildingInstance *building = &buildingInstances[index];
		s32 rawZ;
		u16 shiftedY;

		u16 shiftedX = (s32)(s64)building->xCoord >> 2;
		savedTarget.x.stored = (u32)(shiftedX + (u16)D_80159DE0) & 0xFFFF;
		shiftedY = (s32)(s64)(building->yCoord >> 2);
		targetY = (s16)shiftedY + D_80159DE2;
		targetY += buildingTypes[(s32)(s64)building->buildingType].unk14 >> 3;
		rawZ = (building->zCoord >> 2) + (u16)D_80159DE4;
		savedTarget.z.stored = rawZ;
		targetZ = rawZ;
		/* Prioritize the left shift over the halfword store in the IDO scheduler. */
#line 101
		targetZ = (u32)targetZ & 0xFFFF;
		targetX = (u32)savedTarget.x.value & 0xFFFF;
		targetX = (u32)targetX & 0xFFFF;
		break;
	}
	case 3: {
		VehicleInstance *vehicle = &vehicleInstances[entry->targetIndex];

		targetX = vehicle->positionX >> 2;
		targetY = vehicle->positionY >> 2;
		targetZ = vehicle->positionZ >> 2;
		break;
	}
	default:
		targetZ = savedTarget.z.value;
		targetX = savedTarget.x.value;
		targetY = savedTarget.y.value;
		break;
	}

	switch (entry->cameraMode) {
	case 0: {
		s16 x_0, y_0, z_0;

		x_0 = (s32)(s64)entry->cameraX;
		y_0 = entry->cameraY;
		z_0 = entry->cameraZ;
		/* IDO counts these comparisons when allocating the camera coordinates. */
		if ((targetY == entry->targetY) || (targetY == entry->targetY)) {}
		D_80157586 = targetX;
		D_80157588 = targetY;
		D_8015758A = (s64)targetZ;
		D_80157580 = (((s16)(u16)D_80157586) + ((s16)(u16)x_0));
		D_80157582 = (u32)(D_80157588 + y_0) & 0xffff;
		D_80157584 = (u32)(((s32)((u32)D_8015758A << 16) >> 16) + z_0) & 0xffff;
		D_80157FC0 = x_0;
		D_80157FC2 = (s64)y_0;
		D_80157FC4 = (u32)z_0 & 0xFFFF;
		break;
	}
	case 3:
		if (D_80157F54 == 0) {
			D_80068080 = 8;
		}
		/* fall through */
	case 2:
		D_80157580 = entry->cameraX;
		D_80157582 = entry->cameraY;
		D_80157584 = entry->cameraZ;
		D_80157586 = targetX;
		D_80157588 = targetY;
		D_8015758A = targetZ;
		break;
	case 4: {
		s16 x_1, y_1, z_1;

		D_80157F78 = 0.0f;
		D_80157F74 = 0;
		x_1 = entry->cameraX;
		y_1 = entry->cameraY;
		z_1 = entry->cameraZ;

		if (D_80157F64 == D_80157F54) {
			D_80157580 = x_1;
			D_80157582 = y_1;
			D_80157584 = z_1;
			D_80157586 = targetX;
			D_80157588 = targetY;
			D_8015758A = targetZ;
		} else {
			if ((D_80157F54) && (D_80157F54 == (D_80157F54 & 0xFFFF))) {}
			savedTarget.z.value = targetZ;
			savedTarget.x.stored = targetX;

			if (1) {
				ratio = (f32)D_80157F54 / (f32)D_80157F64;
				D_80157580 = (s16)(D_80157580 + (x_1 - D_80157580) * ratio);
				D_80157582 = (s16)(D_80157582 + (y_1 - D_80157582) * ratio);
				currentZ = D_80157584;
				D_80157584 = (s16)(currentZ + (z_1 - currentZ) * ratio);
				targetX = D_80157586;
				targetZ = D_8015758A;
				D_80157586 = (s16)(targetX + (savedTarget.x.stored - targetX) * ratio);
				D_80157588 = (s16)(D_80157588 + (targetY - D_80157588) * ratio);
				D_8015758A = (s16)(targetZ + (savedTarget.z.stored - targetZ) * ratio);
			}
		}
		break;
	}
	case 1: {
		if (D_80157F54 == 0) {
			D_80157FC8 = 0.0f;
			x = entry->cameraX - (s32)(s64)targetX;
			y = (s64)entry->cameraY - targetY;
			z = entry->cameraZ - targetZ;
			D_80157FC0 = x;
			D_80157FC2 = y;
			D_80157FC4 = z;
		}

		if (targetY == entry->targetY || targetY == entry->cameraY) {
		}
		/* IDO counts these address references during register allocation. */
		if ((void *)entry != (void *)&D_80157586) {}
		if ((void *)entry != (void *)&D_80157586) {}
		savedTarget.y.stored = targetY;
		savedTarget.x.stored = targetX;
		savedTarget.z.stored = targetZ;
		trig = sinf((f32)((D_80157FC8 * 6.283185307) / 360.0));
		ratio = cosf((f32)((D_80157FC8 * 6.283185307) / 360.0));
		x = D_80157FC0;
		currentZ = D_80157FC4;
		orbitXOffset = (0,ratio) * currentZ + x * trig;
		trig = cosf((f32)((D_80157FC8 * 6.283185307) / 360.0));
		ratio = sinf((f32)((D_80157FC8 * 6.283185307) / 360.0));

		targetX = (u32)savedTarget.x.value & 0xFFFF;
		targetX = (u32)targetX & 0xFFFF;
#line 100
		x = D_80157FC0; y = D_80157FC2; z = D_80157FC4;
#line 218

		D_80157586 = targetX;
		targetY = savedTarget.y.stored;
		targetZ = (s32)((u32)savedTarget.z.value << 16) >> 16;
		D_80157588 = targetY;
		D_8015758A = targetZ;
		D_80157580 = (s16)((f32)D_80157586 + orbitXOffset);
		D_80157582 = D_80157588 + y;
		D_80157584 = (s16)((f32)D_8015758A + ((x * trig) - (ratio * z)));

		if (D_80157F54 < 8) {
			D_80157FC8 += (f32)(D_80157F54 / 2);
		} else {
			u32 remainingFrames = (u32)D_80157F64 - (u32)D_80157F54;

			if (remainingFrames < 8U) {
				D_80157FC8 += (f32)(remainingFrames >> 1);
			} else {
				D_80157FC8 += 4.0f;
			}
		}
		break;
	}
	}

	D_80157586 = D_80157586 + D_80157FAC;
	D_80157588 = D_80157588 + D_80157FAE;
	D_8015758A = D_8015758A + D_80157FB0;

	if (D_80157F64 == ++D_80157F54) {
		D_80157F5C++;
		if (D_80157F5C == D_80157F68) {
			finished = 1;
		} else {
			func_800F02EC_FF29C((s16)(D_80157F60 + D_80157F5C));
		}
	}

	targetX = D_80157586;
	D_80157F08.unkC = targetX;
	D_80157F08.unk10 = D_80157588;
	targetZ = D_8015758A;
	D_80157F08.unk14 = targetZ;
	D_80157F08.unk3C = targetX * 4;
	D_80157F08.unk3E = targetZ * 4;
	D_80157F08.unk18 = targetX;
	D_80157F08.unk1A = targetZ;
	D_80157F08.unk0 = (f32)(D_80157580 * 4);
	D_80157F08.unk4 = (f32)(D_80157582 * 4);
	D_80157F08.unk8 = (f32)(D_80157584 * 4);

	if (((D_80157FCE >> 8) != (targetZ >> 8)) || ((D_80157FCC >> 8) != (targetX >> 8))) {
		ResetNearbyTreeInstances(targetX, targetZ);
		D_80157FCE = targetZ = D_8015758A;
		D_80157FCC = targetX = D_80157586;
	}

	ReloadTerrainRingBuffer((targetX >> 6) + 0x77, (targetZ >> 6) + 0x77, (u8 *)postData, 0);
	return finished;
}

s16 D_80157FD0;
s16 D_80157FD2;
s16 D_80157FD4;
s16 D_80157FD6;
u8 D_80157FD8[4];
u8 D_80157FDC[6];
u8 D_80157FE2[2];
f32 D_80157FE4;
u8 D_80157FE8[8];

// Spawn boss after delay and dialogue
void func_800F1004_FFFB4(void) {
	AlienInstance *alien;
	s16 z;

	D_80157FD0--;
	if ((D_80157FD0 == 0x32) && (warpPointNumber != 5)) {
		switch (currentLevel) {
			case LEVEL_GREECE:
				PlayDialogue(0xFF);
				break;
			case LEVEL_JAVA:
				PlayDialogue(0xE2);
				break;
			case LEVEL_AMERICA:
				PlayDialogue(0xFA);
				break;
			case LEVEL_SIBERIA:
				PlayDialogue(0xE6);
				break;
			case LEVEL_COMET:
				PlayDialogue(0xFA);
				break;
		}

		func_80014A3C_1563C(0, 0x17B, 0.0f, 0, 0.3f);
	}

	if (D_80157FD0 <= 0) {
		alien = &alienInstances[D_80157F94];
		z = alien->positionZ - 0x3E8;
		func_800B0710_BF6C0(alien->positionX, z);
		DequeueCallback(func_800F1004_FFFB4);
	}
}

// Set up the boss fight cutscene.
s32 func_800F1134_1000E4(void) {
	s16 focusX;
	s16 focusZ;
	s16 i;
	s16 y;
	s16 x;
	s16 z;
	s16 zOffset;
	s16 ringY;
	s16 xOffset;
	u8 sfxVol;
	struct {
		Vec2_S16 xy;
		s16 z;
	} particlePosition;
	u8 color[4];
	VehicleInstance *vehicle;
	s16 effectX0;
	s16 effectZ0;
	s16 effectX1;
	s16 effectZ1;
	s16 effectX2;
	s16 effectZ2;
	EffectColorPalette palette = {{-136, 0x78789696, 0x963C3C3C}};

	PlayCutsceneMusic(0x11);
	D_80157FA4 = &buildingInstances[func_80120634_12F5E4()];
	D_80159DDF = func_80120634_12F5E4();
	focusX = alienInstances[D_80157F94].positionX;
	focusZ = alienInstances[D_80157F94].positionZ;
	if (currentLevel == LEVEL_AMERICA) {
		x = buildingInstances[D_80159DDF].xCoord;
		z = buildingInstances[D_80159DDF].zCoord;
		effectZ0 = z + 0x64;
		effectX1 = x + 0x78;
		effectZ1 = z - 0x50;
		effectX2 = x - 0x78;
		effectZ2 = z - 0x50;
		effectX0 = x;
	} else {
		x = buildingInstances[D_80159DDF].xCoord;
		z = buildingInstances[D_80159DDF].zCoord;
		effectX0 = x - 0x64;
		effectX1 = x + 0x64;
		effectZ1 = z + 0x78;
		effectX2 = x + 0x50;
		effectZ2 = z - 0x78;
		effectZ0 = z;
	}
	switch (*(u16 *)&D_80157F8C) {
	case 0:
		D_80157FA8 = 1;
		D_801493E0 = 0;
		if (D_80157F8E == 1) {
			func_8012B21C_13A1CC();
		}
		if (D_80157F8E == 0x5E) {
			func_800B91C8_C8178((focusX >> 8) + 1, focusZ >> 8, 0x14);
		}
		if (D_80157F8E >= 0x5B) {
			if ((D_80052A8C & 1) == 0) {
				func_80014A3C_1563C(0, 0xEB, 0.0f, 0, 0.8f);
				func_80135D08_144CB8(10.0f, 1, 1, 1);
			}
		}
		if (D_80157F8E++ >= 0x8D) {
			D_80157F8E = 0;
			D_80157F8C = D_80157F8C + 1;
		}
		break;

	case 1:
		if (D_80157F8E == 0xA) {
			y = D_80157FA4->yCoord;
			focusX = D_80157FA4->xCoord;
			focusZ = D_80157FA4->zCoord;
			D_80157FD2 = CreateJetStreamEffect(effectX0, y, effectZ0, 0, -35, 0);
			D_80157FD4 = CreateJetStreamEffect(effectX1, y, effectZ1, 0, -35, 0);
			D_80157FD6 = CreateJetStreamEffect(effectX2, y, effectZ2, 0, -35, 0);
			func_80135D44_144CF4(focusX, y, focusZ, 3.0f);
			func_800DF9C8_EE978(effectX0, y, effectZ0, 0x32, 0, 0);
			func_800DF9C8_EE978(effectX1, y, effectZ1, 0x32, 0, 0);
			func_800DF9C8_EE978(effectX2, y, effectZ2, 0x32, 0, 0);
		}
		if (D_80157F8E++ >= 0xD) {
			D_80157F8E = 0;
			D_80157F8C = D_80157F8C + 1;
		}
		break;

	case 2:
		if (D_80157F8E >= 0x15) {
			D_80157FA4->yCoord += D_80157F8E / 10;
		}
		y = D_80157FA4->yCoord;
		UpdateJetStreamEffect(effectX0, y, effectZ0, (u8)D_80157FD2);
		UpdateJetStreamEffect(effectX1, y, effectZ1, (u8)D_80157FD4);
		UpdateJetStreamEffect(effectX2, y, effectZ2, (u8)D_80157FD6);
		if (D_80157F8E++ >= 0x60) {
			D_80157F8E = 0;
			D_80157F8C = D_80157F8C + 1;
		}
		break;

	case 3:
		y = GetTerrainHeightFixed(focusX, focusZ) >> 8;
		if (D_80157F8E == 0) {
			D_80157FA4->xCoord = focusX;
			D_80157FA4->zCoord = focusZ;
			D_80157FA4->yCoord = y;
		}
		if (200 - (D_80157F8E * 2) > 0) {
			D_80159DE2 = 200 - (D_80157F8E * 2);
		} else {
			D_80159DE2 = 0;
		}
		y = D_80157FA4->yCoord + (D_80159DE2 * 4);
		if (D_80159DE2 == 2) {
			func_80135D44_144CF4(buildingInstances[D_80159DDF].xCoord, buildingInstances[D_80159DDF].yCoord, buildingInstances[D_80159DDF].zCoord, 2.0f);
		}
		if (D_80157F8E < 0x64) {
			UpdateJetStreamEffect(effectX0, y, effectZ0, (u8)D_80157FD2);
			UpdateJetStreamEffect(effectX1, y, effectZ1, (u8)D_80157FD4);
			UpdateJetStreamEffect(effectX2, y, effectZ2, (u8)D_80157FD6);
		}
		if (D_80157F8E++ >= 0x6A) {
			D_80157F8E = 0;
			D_80157F8C = D_80157F8C + 1;
		}
		break;

	case 4:
		D_80052ACC = 0;
		D_8015930E = 0;
		focusX = D_80157FA4->xCoord;
		y = D_80157FA4->yCoord;
		focusZ = D_80157FA4->zCoord;
		if (D_80157F8E == 0) {
			StopJetStreamEffect((u8)D_80157FD2);
			StopJetStreamEffect((u8)D_80157FD4);
			StopJetStreamEffect((u8)D_80157FD6);
		}
		CreateRadialSparksEffect(focusX, y + 0x32, focusZ, 0x190, 0x14, 5, 2);
		if (D_80157F8E++ >= 0x33) {
			D_80157F8E = 0;
			D_80157F8C = D_80157F8C + 1;
		}
		break;

	case 5:
		focusX = D_80157FA4->xCoord;
		y = D_80157FA4->yCoord;
		focusZ = D_80157FA4->zCoord;
		if (D_80157F8E < 0x1E) {
			CreateRadialSparksEffect(focusX, y + 0x32, focusZ, 0x190, 0x14, 5, 2);
		}
		if ((D_80157F8E % 0x12) == 0) {
			CreateLightningWithImpactBubbleEffect(focusX, y, focusZ, 0x3E8, 0xFA, 0x64, 0x14);
			func_800DEE5C_EDE0C(focusX, y + 0x1E, focusZ, 0xA, 2);
			func_800DEE5C_EDE0C(focusX, y + 0x1E, focusZ, 0xD, 1);
			particlePosition.xy.x = focusX;
			particlePosition.xy.z = y;
			particlePosition.z = focusZ;
			color[0] = 0xFA;
			color[1] = 0x64;
			color[2] = 0x14;
			CreateLandRingEffect(&particlePosition.xy, 0x1E, 0x1F4, 0xFF, color, 0x50, 0xA, 0);
		}
		if (D_80157F8E == 0x30) {
			func_800DF9C8_EE978(focusX, y, focusZ, 0x190, 0, &palette);
		}
		if (D_80157F8E++ >= 0x33) {
			D_80157F8E = 0;
			D_80157F8C = D_80157F8C + 1;
		}
		break;

	case 6:
		focusX = D_80157FA4->xCoord;
		y = D_80157FA4->yCoord;
		focusZ = D_80157FA4->zCoord;
		D_80052ACA = GAME_PHASE_BOSS;
		func_8012D84C_13C7FC();
		if (D_80157F8E == 0) {
			D_801493E0 = 1;
			if (D_80052B34->typeIndex != VEHICLE_ADAM) {
				func_800FDEA8_10CE58(D_80052B2C, 1);
			}
			func_8011592C_1248DC(focusX, focusZ);
			func_800FD510_10C4C0(0, 0x72);
			for (i = 0; i < D_80158FD8; i++) {
				vehicle = &vehicleInstances[D_80158E80[i]];
				if (vehicle->typeIndex != VEHICLE_ALPHA_I) {
					vehicle->flags &= ~0x8000;
				}
			}

			D_8013FD78_14ED28->unkA = 0;
			func_800FAD10_109CC0();
			D_80052B34->facing = -0x41E3;
			func_800DEE5C_EDE0C(focusX, y + 0x1E, focusZ, 0xD, 2);
			func_800DEE5C_EDE0C(focusX, y + 0x1E, focusZ, 0xF, 1);
			func_800E35E0_F2590(0xFF);
		}
		if (D_80157F8E++ > 0) {
			D_80157F8E = 0;
			D_80157F8C = D_80157F8C + 1;
		}
		break;

	case 7:
		focusX = D_80157FA4->xCoord;
		y = D_80157FA4->yCoord;
		focusZ = D_80157FA4->zCoord;
		if (D_80157F8E < 5) {
			sfxVol = 0xFF - (D_80157F8E * 0x33);
			func_800E35E0_F2590(sfxVol);
		}
		ringY = y + 0x1E;
		for (i = 0; i < 6; i++) {
			if (D_80157F8E == 0) {
				D_80157FDC[i] = func_800DA6F0_E96A0(focusX, ringY, focusZ, 1);
			} else {
				xOffset = ((f32)coss(i * 0x2AAA) * (1.0 / 32768.0)) * (D_80157F8E * 40);
				zOffset = ((f32)sins(i * 0x2AAA) * (1.0 / 32768.0)) * (D_80157F8E * 40);
				func_800D9B14_E8AC4(focusX + xOffset, ringY, focusZ + zOffset, D_80157FDC[i]);
			}
		}

		if (D_80157F8E++ >= 0x47) {
			D_80157F8E = 0;
			D_80157F8C = D_80157F8C + 1;
		}
		break;

	case 8:
		if (D_80157F8E == 0) {
			for (i = 0; i < 6; i++) {
				func_800D9C60_E8C10(D_80157FDC[i]);
			}

			D_80159DDF = 0xFF;
		}
		if (D_80157F8E++ >= 0x15) {
			D_80157F8E = 0;
			D_80157F8C = D_80157F8C + 1;
		}
		break;

	case 9:
		D_80157FD0 = 100;
		EnqueueCallback(func_800F1004_FFFB4);
		func_800FAC90_109C40();
		return 1;
	}
	return 0;
}

// Cutscene - Alpha 1 landing at start of levels 1-4 (Comet uses func_802D67A8 in Comet overlay)
int func_800F1DDC_100D8C(void) {
	f32 speed;
	s32 level;
	s16 p3X;
	s16 p3Z;
	s16 maxX;
	s16 maxZ;
	s16 minX;
	s16 minZ;
	f32 f12;
	f32 temp;
	s32 x;
	s32 z;
	s32 flag;
	s32 once;

	flag = 1;
	D_80157F96 = flag;
	// Original: skippable by holding A or Start only if the debug flag D_80031B50 was 1, which the finished game never sets.
	// Mod: pressing Start skips it.
	if (ModShouldSkipLevelIntro((s32)func_800F1DDC_100D8C)) {
		buildingInstances[D_80159DDF].yCoord =
			GetTerrainHeightFixed(buildingInstances[D_80159DDF].xCoord, buildingInstances[D_80159DDF].zCoord) >> 8;
		D_80159DE2 = 0;

		StopJetStreamEffect(D_80157F9E);
		StopJetStreamEffect(D_80157F9F);
		StopJetStreamEffect(D_80157FA0);

		if (currentLevel == LEVEL_GREECE) {
			SetVehiclePositionX(D_80052B34, -5296.0f);
			SetVehiclePositionZ(D_80052B34, -7936.0f);
			SetVehiclePositionY(D_80052B34, (f32)func_800F9F00_108EB0(D_80052B34->positionX, D_80052B34->positionZ));
		} else if (currentLevel == LEVEL_JAVA) {
			SetVehiclePositionX(D_80052B34, -256.0f);
			SetVehiclePositionZ(D_80052B34, 26624.0f);
			SetVehiclePositionY(D_80052B34, (f32)func_800F9F00_108EB0(D_80052B34->positionX, D_80052B34->positionZ));
		} else if (currentLevel == LEVEL_AMERICA) {
			SetVehiclePositionX(D_80052B34, -19712.0f);
			SetVehiclePositionZ(D_80052B34, 13312.0f);
			SetVehiclePositionY(D_80052B34, (f32)func_800F9F00_108EB0(D_80052B34->positionX, D_80052B34->positionZ));
		} else {
			SetVehiclePositionX(D_80052B34, 14336.0f);
			SetVehiclePositionZ(D_80052B34, 24576.0f);
			SetVehiclePositionY(D_80052B34, (f32)func_800F9F00_108EB0(D_80052B34->positionX, D_80052B34->positionZ));
		}

		f12 = 0.0f;
		D_8015EA2C = f12;
		func_800F0234_FF1E4();
		return 1;
	}

	D_80159DDF = func_80120634_12F5E4();

	level = currentLevel;
	if (level == LEVEL_AMERICA) {
		x = buildingInstances[D_80159DDF].xCoord;
		z = buildingInstances[D_80159DDF].zCoord;
		p3Z = z + 0x64;
		maxX = x + 0x78;
		maxZ = z - 0x50;
		minX = x - 0x78;
		minZ = maxZ;
		p3X = x;
	} else {
		x = buildingInstances[D_80159DDF].xCoord;
		z = buildingInstances[D_80159DDF].zCoord;
		p3X = x - 0x64;
		maxX = x + 0x64;
		maxZ = z + 0x78;
		minX = x + 0x50;
		minZ = z - 0x78;
		p3Z = z;
	}

	switch (*(u16 *)&D_80157F8C) {
	case 0:
		D_801493E0 = 0;
		if (D_80157F8E == 0) {
			PlayCutsceneMusic(0);
		}

		D_80159DE0 = 0;
		D_80159DE2 = 0;
		D_80159DE4 = 0;
		D_8005254C = D_80159DDF << 4;
		D_80157F92 = 0;
		f12 = 0.0f;
		D_8015EA2C = f12;

		if (currentLevel == LEVEL_AMERICA) {
			D_80052B34->direction = 0x4000;
		} else {
			D_80052B34->direction = -0x8000;
		}

		SetVehiclePositionX(D_80052B34, (f32)buildingInstances[D_80159DDF].xCoord);
		SetVehiclePositionY(D_80052B34, f12);
		SetVehiclePositionZ(D_80052B34, (f32)buildingInstances[D_80159DDF].zCoord);

		D_80157F8E = 0;
		D_80157F9E = D_80157F9F = D_80157FA0 = 0xFF;
		D_80157F8C = D_80157F8C + 1;

		if (currentLevel == LEVEL_GREECE) {
			temp = 15.9f;
			D_80159DE2 = 0x28F;
			D_80157FE4_Write = temp;
		} else {
			temp = 13.7f;
			D_80159DE2 = 0x1F4;
			D_80157FE4_Write = temp;
		}
		/* Retain the float temporary through IDO's branch-store optimization. */
		if (temp) {
		}

		D_80157F9E = CreateJetStreamEffect(p3X, buildingInstances[D_80159DDF].yCoord, p3Z, 0, -35, 0);
		D_80157F9F = CreateJetStreamEffect(maxX, buildingInstances[D_80159DDF].yCoord, maxZ, 0, -35, 0);
		D_80157FA0 = CreateJetStreamEffect(minX, buildingInstances[D_80159DDF].yCoord, minZ, 0, -35, 0);

		if (D_80157F8E++ >= 2) {
			D_80157F8E = 0;
			D_80157F8C = D_80157F8C + 1;
		}
		break;

	case 1:
		speed = D_80157FE4;
		D_80159DE2 -= speed;
		if (((D_80159DE2 >= 0x8001) || (D_80159DE2 == 0)) && (speed != 0.0f)) {
			D_80159DE2 = 0;
			level = buildingInstances[D_80159DDF].yCoord;
			/* Keep call setup ahead of the store; IDO removes this single-pass loop. */
			for (once = 1; once; func_80135D44_144CF4(x, level, z, 2.0f), once = 0) {
				D_80157FE4_Write = 0.0f;
			}
		} else if (speed != 0.0f) {
			speed -= 0.2;
			D_80157FE4_Write = speed;
		}

		UpdateJetStreamEffect(p3X, (s16)(buildingInstances[D_80159DDF].yCoord + (D_80159DE2 * 4)), p3Z, D_80157F9E);
		UpdateJetStreamEffect(maxX, (s16)(buildingInstances[D_80159DDF].yCoord + (D_80159DE2 * 4)), maxZ, D_80157F9F);
		UpdateJetStreamEffect(minX, (s16)(buildingInstances[D_80159DDF].yCoord + (D_80159DE2 * 4)), minZ, D_80157FA0);

		if (D_80157F8E++ >= 0x79) {
			D_80157F8E = 0;
			D_80157F8C = D_80157F8C + 1;
		}
		break;

	case 2:
		if (D_80157F8E == 0) {
			StopJetStreamEffect(D_80157F9E);
			StopJetStreamEffect(D_80157F9F);
			StopJetStreamEffect(D_80157FA0);
			D_801493E0 = 1;
		}

		D_8015EA2C += 0.04511;

		if (D_80157F8E++ >= 0x14) {
			D_80157F8E = 0;
			D_80157F8C = D_80157F8C + 1;
		}
		break;

	case 3:
		func_800EC3A0_FB350(4);

		if (D_80157F8E++ >= 2) {
			D_80157F8E = 0;
			D_80157F8C = D_80157F8C + 1;
		}
		break;

	case 4:
		func_800EC484_FB434(D_80052B34, currentControllerStates);
		func_800EB0C8_FA078(D_80052B34);

		temp = GetTerrainHeightFixed(D_80052B34->positionX, D_80052B34->positionZ) >> 8;
		if (D_80157F8E < 0x17) {
			SetVehiclePositionY(D_80052B34, ((f32)temp + 44.0f) - ((f32)(D_80157F8E * 2)));
		} else {
			if (D_8015EA2C >= 0.0) {
				D_8015EA2C -= 0.022;
			} else {
				D_8015EA2C = 0.0f;
				D_8005254C = -1;
			}
			SetVehiclePositionY(D_80052B34, (f32)temp);
		}

		if (D_80157F8E++ >= 0xB5) {
			D_80157F8E = 0;
			D_80157F8C = D_80157F8C + 1;
		}
		break;

	case 5:
		D_80159DDF = 0xFF;
		D_8015EA2C = 0.0f;
		D_8005254C = -1;
		return 1;
	}

	return 0;
}


