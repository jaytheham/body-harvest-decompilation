#include <ultra64.h>
#include "common.h"
#include "core/linker_symbols.h"
#include "core/world_tables.h"
#include "overlay_gameplay/outside/linker_symbols.h"
#include "core/17EE0.h"
#include "overlay_gameplay/outside/108BF0.h"
#include "overlay_gameplay/outside/1312D0.h"
#include "overlay_gameplay/outside/BF9C0.h"
#include "overlay_gameplay/outside/buildings.h"
#include "overlay_gameplay/outside/CFE30.h"
#include "overlay_gameplay/outside/F9230.h"
#include "overlay_gameplay/outside/FEC70.h"
#include "overlay_gameplay/outside/B49C0.h"
#include "overlay_gameplay/outside/148000.h"
#include "overlay_gameplay/outside/145D70.h"
#include "overlay_gameplay/outside/1416E0.h"
#include "core/53F0.h"
#include "core/1B100.h"
#include "core/12C80.h"
#include "core/1050.h"

u8 D_8013D890_14C840 = 0; // Triggers beacon warp
u8 D_8013D894_14C844 = 0;
LevelBeaconData D_8013D898_14C848 = {{
	{ 0xECDF, 0xE104 }, /* Greece */
	{ 0x007C, 0x6850 }, /* Java */
	{ 0xB280, 0x3288 }, /* America */
	{ 0x39C4, 0x6000 }, /* Siberia */
	{ 0x0000, 0x0000 }, /* Comet */
},
{ 0x02, 0x0A, 0x11, 0x16 }};
EffectRgb D_8013D8B0_14C860 = { 0x32, 0x64, 0xFF };

/* ====================== .bss ====================== */

static s32 D_8014F800;
static s32 D_8014F804;

// AI - Find free PowerupItem display entry
PowerupItem* func_800A5A10_B49C0() {
	s32 i;

	i = 16;
	while (i--) {
		if (powerupItems[i].powerupType == -1) {
			return &powerupItems[i];
		}
	}

	return NULL;
}

// Activate save beacon, save level stats
// US func_800A5A50_B4A00 (src: GUESS, high)
void ActivateBeacon(s32 arg0, s32 arg1) {
	s32 sp1C;

	D_8014F800 = 1;
	osSyncPrintf("Activate beacon %d\n", arg0);
	if (D_80151DD0 == 0) { // beacons disabled starting when human meter is 2 away from game over - set by func_800BDDCC
		warpPointNumber = arg0 + 1;
		sp1C = func_80009F18_AB18(arg1);
		func_80116784_125734();
		if (sp1C == 1) {
			D_80052A98[currentLevel - 1].score = (s32) D_80052B2C->unk30;
			D_80052A98[currentLevel - 1].humansKilled = (s16) D_8004816A;
			D_80052A98[currentLevel - 1].secondsElapsed = (s16) ((u32) D_80052A90 / 1000U);
			D_800476A0 = 1;
			return;
		}
		if (sp1C == 2) {
			func_800A5F24_B4ED4(arg0);
		}
	}
}

// Check A-button press to activate beacon
void func_800A5B30_B4AE0(s32 arg0, s16 arg1) {
	if ((isButtonNewlyPressed(CONTROLLER_ONE, BUTTON_A) != 0) &&
		(CurrentPlayerVehicle->typeIndex == VEHICLE_ADAM) &&
		(D_8004794C == 0) &&
		(D_80048188 != 1)) {
		ActivateBeacon((s32) (D_8015FAD0[arg1].unk1E - 0x1000) / 2, 1);
	}
}

// AI - Spawn beacon model and collision trigger
void func_800A5BD0_B4B80(s32 beaconIndex)
{
	s32 xPosition;
	s32 zPosition;
	s32 yPosition;
	xPosition = beaconTable[currentLevel - 1][beaconIndex].x << 8;
	zPosition = beaconTable[currentLevel - 1][beaconIndex].z << 8;
	yPosition = GetTerrainHeightFixed((s16)xPosition, (s16)zPosition) >> 8;
	if (currentLevel == LEVEL_AMERICA && beaconIndex == 0) // America stage 1
	{
		yPosition = 0x7D0; // This beacon appears on top of a building (hospital)
	}
	func_8012D684_13C634(func_8012D700_13C6B0(4, (beaconIndex * 2 + 0x1000), (s16)xPosition, (s16)yPosition, (s16)zPosition, 0, 0, 0, 0x19, 0x19, 0x50, func_800A5B30_B4AE0, NULL));
	func_8012D684_13C634(func_8012D700_13C6B0(5, (beaconIndex * 2 + 0x1001), (s16)xPosition, (s16)yPosition, (s16)zPosition, 0, 0, 0, 0xF, 0xF, 0x50, NULL, func_8012E1F8_13D1A8));
}

// Initialize all beacons for current level
void func_800A5D3C_B4CEC(void)
{
	u8 i;
	s32 j;
	PowerupItem *entry;
	entry = &powerupItems[15];
	j = 0xF; do {
		powerupItems[j].powerupType = -1;
	} while (j--);

	D_8014F7F0 = 0;
	D_8014F7F4 = 0;
	osSyncPrintf("Beacons:");
	for (i = 0; i < 6; i++)
	{
		if (i < beaconsDeployed)
		{
			beaconTable[currentLevel - 1][i].timer = 0;
			beaconTable[currentLevel - 1][i].state = 8;
			func_800A5BD0_B4B80(i);
			osSyncPrintf("BEACONS %d-On,\n ", i);
		}
		else
		{
			beaconTable[currentLevel - 1][i].timer = 0;
			beaconTable[currentLevel - 1][i].state = 0;
			osSyncPrintf("BEACONS %d-Off,\n ", i);
		}
	}
	D_8014F804 = -1;
}

// warpToSaveBeacon
// US func_800A5EA8_B4E58 (src: GUESS, medium)
void RequestTeleport(u8 arg0) {
	osSyncPrintf("teleport to:%d\n", arg0);
	D_8013D890_14C840 = 1;
	D_8013D894_14C844 = arg0;
}

// AI - Handle beacon destroyed state
void func_800A5EE8_B4E98(u8 arg0) {
	D_8013D890_14C840 = 4;
	D_80157A3C = 0;
	func_800EC450_FB400();
	PlaySound2D(0xD7);
}

// AI - Find next beacon to warp to
void func_800A5F24_B4ED4(s32 arg0)
{
	if (D_8013D890_14C840 == 0)
	{
		osSyncPrintf("beacon: %d\n", arg0);
		osSyncPrintf("state:%d\n", beaconTable[currentLevel - 1][arg0].state);
		osSyncPrintf("state+1:%d\n", beaconTable[currentLevel - 1][arg0 + 1].state);

		arg0 = (beaconTable[currentLevel - 1][arg0 + 1].state >= 4) ? arg0 + 1 : -1;

		RequestTeleport(arg0 + 1);
	}
}

// Render warp ring visual effect
void func_800A6020_B4FD0(s16 phase) {
	u8 i;
	u8 alpha;
	u8 red;
	f64 radius;
	u16 angle;
	u16 size;
	u16 value;
	s32 verticalSpacing;
	s32 heightStep;
	s32 green;
	s16 trig;
	u16 height;

	angle = D_80052A8C * 0x640;
	alpha = 0xFF;
	size = phase * 3 + 4;
	value = 0x28 - phase;
	if (phase < 0x10) {
		if (phase < 0) {
			alpha = (phase * 0x19) + 0xFA;
			size = 4;
			value = 0x32;
		}
		if (phase < 0) {
			red = (phase * 0x19) + 0xFF;
		} else {
			red = 0xFF - (phase * 0x10);
		}
		if ((phase >= 0xB) && (D_8013D890_14C840 != 5)) {
			size = 0x22;
			alpha = 0x28A - phase * 0x28;
		}
		if ((phase >= 0x15) && (D_8013D890_14C840 == 5)) {
			value = 4;
			red = 0;
			alpha = 0x41A - phase * 0x28;
		}
		verticalSpacing = value;
		value = size;
		radius = (u32)value;
		heightStep = (verticalSpacing * 4) / 10;
		green = (red / 2) + 0x7F;
		for (i = 0; i < 0x10; i++) {
			trig = coss(angle);

			height = i * verticalSpacing - 0x96;
			vertexCursor->v.ob[0] = (s16)((((f32)trig / 32768.0) * radius) + CurrentPlayerVehicle->positionX);
			vertexCursor->v.ob[1] = CurrentPlayerVehicle->positionY + height;
			trig = sins(angle);
			vertexCursor->v.ob[2] = (s16)((((f32)trig / 32768.0) * radius) + CurrentPlayerVehicle->positionZ);
			vertexCursor->v.flag = 0;
			vertexCursor->v.tc[0] = 0;
			vertexCursor->v.tc[1] = 0;
			vertexCursor->v.cn[0] = 0x23;
			vertexCursor->v.cn[1] = 0x5A;
			vertexCursor->v.cn[2] = 0xA0;
			vertexCursor->v.cn[3] = 0;
			vertexCursor++;
			angle += 0xFA0;
			height += heightStep;
			trig = coss(angle);
			vertexCursor->v.ob[0] = (s16)((((f32)trig / 32768.0) * radius) + CurrentPlayerVehicle->positionX);
			vertexCursor->v.ob[1] = CurrentPlayerVehicle->positionY + height;
			trig = sins(angle);
			vertexCursor->v.ob[2] = (s16)((((f32)trig / 32768.0) * radius) + CurrentPlayerVehicle->positionZ);
			vertexCursor->v.flag = 0;
			vertexCursor->v.tc[0] = 0;
			vertexCursor->v.tc[1] = 0;
			vertexCursor->v.cn[0] = red;
			vertexCursor->v.cn[1] = green;
			vertexCursor->v.cn[2] = 0xFF;
			vertexCursor->v.cn[3] = alpha;
			vertexCursor++;
			angle += 0x1770;
		}
		angle = D_80052A8C * 0x640 + 0x8000;
		for (i = 0; i < 0x10; i++) {
			trig = coss(angle);

			height = i * verticalSpacing - 0x96;
			vertexCursor->v.ob[0] = (s16)((((f32)trig / 32768.0) * radius) + CurrentPlayerVehicle->positionX);
			vertexCursor->v.ob[1] = CurrentPlayerVehicle->positionY + height;
			trig = sins(angle);
			vertexCursor->v.ob[2] = (s16)((((f32)trig / 32768.0) * radius) + CurrentPlayerVehicle->positionZ);
			vertexCursor->v.flag = 0;
			vertexCursor->v.tc[0] = 0;
			vertexCursor->v.tc[1] = 0;
			vertexCursor->v.cn[0] = 0x23;
			vertexCursor->v.cn[1] = 0x5A;
			vertexCursor->v.cn[2] = 0xA0;
			vertexCursor->v.cn[3] = 0;
			vertexCursor++;
			angle += 0xFA0;
			height += heightStep;
			trig = coss(angle);
			vertexCursor->v.ob[0] = (s16)((((f32)trig / 32768.0) * radius) + CurrentPlayerVehicle->positionX);
			vertexCursor->v.ob[1] = CurrentPlayerVehicle->positionY + height;
			trig = sins(angle);
			vertexCursor->v.ob[2] = (s16)((((f32)trig / 32768.0) * radius) + CurrentPlayerVehicle->positionZ);
			vertexCursor->v.flag = 0;
			vertexCursor->v.tc[0] = 0;
			vertexCursor->v.tc[1] = 0;
			vertexCursor->v.cn[0] = red;
			vertexCursor->v.cn[1] = green;
			vertexCursor->v.cn[2] = 0xFF;
			vertexCursor->v.cn[3] = alpha;
			vertexCursor++;
			angle += 0x1770;
		}
		gDPSetCycleType(D_8005BB30++, G_CYC_1CYCLE);
		gSPSetGeometryMode(D_8005BB30++, G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH);
		gDPSetRenderMode(D_8005BB30++, G_RM_AA_ZB_XLU_LINE, G_RM_NOOP2);
		gDPSetCombineMode(D_8005BB30++, G_CC_SHADE, G_CC_SHADE);
		{
			s32 lineWidth = 6;
			gDPPipeSync(D_8005BB30++);
			if ((phase >= 0xC) && (D_8013D890_14C840 != 5)) {
				lineWidth = (0x10 - phase) & 0xFF;
			}
			if ((phase >= 0x16) && (D_8013D890_14C840 == 5)) {
				lineWidth = (0x1A - phase) & 0xFF;
			}
			if (phase < -4) {
				lineWidth = (phase + 0xA) & 0xFF;
			}
			gSPVertex(D_8005BB30++, vertexCursor - 0x40, 32, 0);
			for (i = 0; i < 0x1F; i++) {
				if (!(i & 1)) {
					gSPLineW3D(D_8005BB30++, i, i + 1, lineWidth, 0);
				}
			}
			gSPVertex(D_8005BB30++, vertexCursor - 0x20, 32, 0);
			for (i = 0; i < 0x1F; i++) {
				if (!(i & 1)) {
					gSPLineW3D(D_8005BB30++, i, i + 1, lineWidth, 0);
				}
			}
		}
	}
}

// AI - Warp teleport state machine
void func_800A68CC_B587C(void) {
	s16 sp2E;
	s16 sp2C;
	s16 temp;
	s16 sp28;
	s16 sp26;

	static u8 warpTimer;
	u8 cachedTimer;
	if (func_8000726C_7E6C(0x27ULL) != 0) {
		func_800A5F24_B4ED4(-1);
		func_800073B8_7FB8(0x27ULL);
	}

	D_8004794C = 2;
	switch (D_8013D890_14C840) {
	case 0:
		D_8004794C = 0;
		break;

	case 1:
		func_800EC450_FB400();
		PlaySound2D(0xD7);
		D_8013D890_14C840 = 2;
		break;

	case 2:
		D_80157A3C -= 4;
		CurrentPlayerVehicle->positionY = (CurrentPlayerVehicle->positionY - (D_80157A3C << 1)) + 0x80;

		if (D_80157A3C == 8) {
			func_800E35E0_F2590(0x50);
		}

		if (D_80157A3C == 4) {
			func_800E35E0_F2590(0xA0);
		}

		if (D_80157A3C <= 0) {
			func_800E35E0_F2590(0xFF);
			D_80157A3C = 0;
			D_8013D890_14C840 = 3;
			func_80135D44_144CF4(CurrentPlayerVehicle->positionX, CurrentPlayerVehicle->positionY, CurrentPlayerVehicle->positionZ, 2.0f);
		}

		func_800A6020_B4FD0(D_80157A3C / 4);
		warpTimer = 0;
		break;

	case 3:
		CurrentPlayerVehicle->positionY = (CurrentPlayerVehicle->positionY - (D_80157A3C << 1)) + 0x80;
		++warpTimer;

		if (warpTimer < 0xB) {
			func_800A6020_B4FD0((D_80157A3C / 4) - warpTimer);
		} else {
			func_800A6020_B4FD0((D_80157A3C / 4) + warpTimer - 0x14);
		}


		if (warpTimer == 0xA) {
			sp2E = D_8003E000_3EC00[currentLevel-1][D_8013D894_14C844].unk0 << 8;
			sp2C = (D_8003E000_3EC00[currentLevel-1][D_8013D894_14C844].unk2 + 1) << 8;
			sp28 = D_8003E000_3EC00[currentLevel-1][D_8013D894_14C844].unk6;

			if (D_8013D894_14C844 == 0) {
				currentShieldWallIndex = 0;
			} else {
				currentShieldWallIndex = D_8013D894_14C844 - 1;
			}

			SetCurrentShieldWallBounds();

			SetVehiclePositionX(CurrentPlayerVehicle, sp2E);
			SetVehiclePositionZ(CurrentPlayerVehicle, sp2C);

			temp = GetTerrainHeightFixed(sp2E, sp2C) >> 8;
			if ((currentLevel == LEVEL_AMERICA) && (D_8013D894_14C844 == 1)) {
				temp = 0x7D0;
			}
			SetVehiclePositionY(CurrentPlayerVehicle, temp);
			CurrentPlayerVehicle->direction = sp28;

			D_801493A0 = -0x6F;
			D_80149398 = 0x6F;
			D_801493A4 = -0x6F;
			D_8014939C = 0x6F;
			ReloadTerrainRingBuffer((sp2E >> 8) + 0x77, (sp2C >> 8) + 0x77, postData, 0);

			D_80052AE8.unk0 = sp2E;
			D_80052AE8.unk4 = 4000.0f;
			D_80052AE8.unkC = sp2E;
			D_80052AE8.unk8 = sp2C;
			D_80052AE8.unk14 = sp2C;
			D_80052AE8.unk10 = 1000.0f;
			D_80052AE8.unk18 = sp2E;
			D_80052AE8.unk1A = sp2C;
			D_80052AE8.unk3C = sp2E;
			D_80052AE8.unk3E = sp2C;
			CurrentPlayerVehicle->facing = sp28;

			sp26 = coss(D_80052B2C->unk1E);
			D_80052B2C->unk0 = (((f32)coss(0xFA0) / 32768.0) * D_80052B2C->unk1C * ((f32)sp26 / 32768.0)) + D_80052B2C->unkC;
			D_80052B2C->unk4 = (((f32)sins(D_80052B2C->unk1E) / 32768.0) * D_80052B2C->unk1C) + CurrentPlayerVehicle->positionY;
			sp26 = coss(D_80052B2C->unk1E);
			D_80052B2C->unk8 = (((f32)sins(0xFA0) / 32768.0) * D_80052B2C->unk1C * ((f32)sp26 / 32768.0)) + D_80052B2C->unk14;
			PlaySound2D(0xD7);
		}

		if (warpTimer == 0x12) {
			func_800E35E0_F2590(0x50);
		}

		if (warpTimer == 0x13) {
			func_800E35E0_F2590(0xA0);
		}

		if (warpTimer >= 0x14) {
			func_800E35E0_F2590(0xFF);
			D_8013D890_14C840 = 4;
			func_80135D44_144CF4(CurrentPlayerVehicle->positionX, CurrentPlayerVehicle->positionY, CurrentPlayerVehicle->positionZ, 5.0f);
		}
		break;

	case 4:
		D_80157A3C += 4;
		CurrentPlayerVehicle->positionY = (CurrentPlayerVehicle->positionY - (D_80157A3C << 1)) + 0x80;

		temp = D_80157A3C;
		if (temp >= 0x40) {
			D_80157A3C = 0x40;
			D_8013D890_14C840 = 5;
			temp = D_80157A3C;
			warpTimer = 0;
		}

		func_800A6020_B4FD0(temp / 4);
		break;

	case 5:
		cachedTimer = warpTimer;
		func_800A6020_B4FD0(cachedTimer + 0x10);
		if (warpTimer == 0xA) {
			D_8013D890_14C840 = 6;
		}

		warpTimer++;
	case 6:
		func_800EC468_FB418();
		func_800FAC90_109C40();
		D_8013D890_14C840 = 0;
		D_801493E2 = 1;
		break;


	default:
		break;
	}
}

/* These follow func_800A68CC_B587C's warpTimer in the BSS. */
static s16 D_8014F80A;
static s16 D_8014F80C;
s32 D_8014F810;

// Launch beacon
// US func_800A6FD4_B5F84 (src: GUESS, high)
// EU func_800A7004_B6AE4
void LaunchNextBeacon(void)
{
	u8 sp1F;
	sp1F = beaconsDeployed;
	osSyncPrintf("Launch beacon %d\n", sp1F);
	if (currentLevel != LEVEL_SIBERIA || sp1F != 3)
	{
		func_80013314_13F14();
		D_80052AE0 = gameplayMode;
		gameplayMode = GAMEPLAY_MODE_END_OF_LEVEL;
	}
	beaconTable[currentLevel - 1][sp1F].state = 1;
	beaconTable[currentLevel - 1][sp1F].timer = 0x1E;
	beaconsDeployed++;
	D_80048025 |= 1 << sp1F;
}

// US func_800A70B8_B6068
void DisplayBeacons(void) {
	s16 i;
	s16 j;
	Gfx *gfx;
	u32 beaconBaseDl;
	u32 beaconRingDl;
	u32 beaconCoreDl;

	// there are no permanent beacons on comet to render (the destructible ones are just Building type 0 in that level)
	// during bosses, beacons are not visible outside the boss arena, but can still be interacted with- which can freeze the game and lead to an odd beacon duplication glitch
	if ((currentLevel == LEVEL_COMET) || (D_80052ACA == GAME_PHASE_BOSS)) {
		return;
	}

	gfx = displayListCursor++;
	gfx->words.w0 = _SHIFTL(G_RDPPIPESYNC, 24, 8); gfx->words.w1 = 0;
	gfx = displayListCursor++;
	gfx->words.w0 = _SHIFTL(G_CLEARGEOMETRYMODE, 24, 8); gfx->words.w1 = 0xFFFFFFFF;
	gSPSetGeometryMode(displayListCursor++, G_ZBUFFER | G_SHADE | G_CULL_BACK | G_FOG | G_LIGHTING | G_SHADING_SMOOTH);
	gDPSetRenderMode(displayListCursor++, G_RM_FOG_SHADE_A, G_RM_AA_ZB_OPA_SURF2);
	gDPSetTextureFilter(displayListCursor++, G_TF_BILERP);
	gDPSetTextureLUT(displayListCursor++, G_TT_RGBA16);

	for (i = 0; i < 6; i++) {
		if (beaconTable[currentLevel - 1][i].state == 3) {
			D_8014F80A = D_8013D898_14C848.levels[currentLevel - 1].x;
			D_8014F80C = D_8013D898_14C848.levels[currentLevel - 1].z;
			beaconBaseDl = (u32)D_5046250;
			beaconRingDl = (u32)D_5046470;
			j = GetTerrainHeightFixed(D_8014F80A, D_8014F80C) >> 8;

			D_80052B40.unk0 = D_8014F80A >> 2;
			D_80052B40.unk4 = D_8014F80C >> 2;

			D_8014F810 = 0x5E - beaconTable[currentLevel - 1][i].timer;
			D_8014F810 = D_8014F810 * D_8014F810 * 6;
			D_8014F810 /= 10;
			D_8014F810 += 0x5A;
			D_8014F810 = j + D_8014F810;
			D_80052B40.unk2 = D_8014F810 >> 2;
			D_80052B48.unk0 = D_80052B48.unk4Unsigned = 0;
			D_80052B48.unk2Unsigned = 0x8000;
			D_80052B50.unk4 = 0x14;
			D_80052B50.unk2 = D_80052B50.unk4;
			D_80052B50.unk0 = D_80052B50.unk4;

			func_800039D0_45D0(&D_80052B40, &D_80052B48, &D_80052B50, matrixCursor);
			gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
			gSPDisplayList(displayListCursor++, beaconBaseDl);

			for (j = 0; j < 8; j++) {
				D_80052B48.unk0 = j << 0xD;
				D_80052B48.unk2Unsigned = 0x8000;
				D_80052B48.unk4 = 0;
				func_800039D0_45D0(0, &D_80052B48, 0, matrixCursor);

				gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_PUSH | G_MTX_MUL | G_MTX_MODELVIEW);
				D_80052B40.unk0 = 0x1B;
				D_80052B40.unk2 = 0;
				D_80052B40.unk4 = 0;
				func_800039D0_45D0(&D_80052B40, 0, 0, matrixCursor);

				gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_NOPUSH | G_MTX_MUL | G_MTX_MODELVIEW);
				gSPDisplayList(displayListCursor++, beaconRingDl);
				gSPPopMatrix(displayListCursor++, G_MTX_MODELVIEW);
			}
		} else if (beaconTable[currentLevel - 1][i].state >= 4) {
			D_8014F80A = beaconTable[currentLevel - 1][i].x << 8;
			D_8014F80C = beaconTable[currentLevel - 1][i].z << 8;

			D_80052B40.unk0 = D_8014F80A >> 2;
			D_80052B40.unk4 = D_8014F80C >> 2;

			if ((IsPointInsideCameraCone(D_8014F80A, D_8014F80C, D_80052B2C->unk0, D_80052B2C->unk8, 0x4000 - cameraViewYaw) != 0) && (cullDisabled == 0)) {
				beaconBaseDl = (u32)D_5046250;
				beaconCoreDl = (u32)D_50468F0;
				beaconRingDl = (u32)D_5046470;
				D_8014F810 = GetTerrainHeightFixed(D_8014F80A, D_8014F80C) / 256 + 0x18;
				if ((currentLevel == LEVEL_AMERICA) && (i == 0)) {
					D_8014F810 = 0x7D0;
				}

				if (beaconTable[currentLevel - 1][i].state == 4) {
					D_8014F810 += beaconTable[currentLevel - 1][i].timer * 0x50;
				}

				D_80052B40.unk2 = D_8014F810 >> 2;
				D_80052B50.unk4 = 0x18;
				D_80052B50.unk2 = D_80052B50.unk4;
				D_80052B50.unk0 = D_80052B50.unk4;
				func_800039D0_45D0(&D_80052B40, 0, &D_80052B50, matrixCursor);

				gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
				gSPDisplayList(displayListCursor++, beaconBaseDl);

				D_80052B40.unk0 = 0;
				switch (beaconTable[currentLevel - 1][i].state) {
				case 9:
					D_80052B40.unk2 = beaconTable[currentLevel - 1][i].timer * 0x14 + 0xE;
					break;

				case 8:
					D_80052B40.unk2 = 0x78 - (beaconTable[currentLevel - 1][i].timer * 4);
					break;

				case 10:
					D_80052B40.unk2 = 0xC;
					break;

				default:
					D_80052B40.unk2 = 0x78;
				}

				D_80052B40.unk4 = 0;
				func_800039D0_45D0(&D_80052B40, 0, 0, matrixCursor);

				gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_PUSH | G_MTX_MUL | G_MTX_MODELVIEW);

				gDPSetCombineLERP(displayListCursor++, PRIMITIVE, 0, SHADE, 0, PRIMITIVE, 0, SHADE, 0, PRIMITIVE, 0, SHADE, 0, PRIMITIVE, 0, SHADE, 0);
				if (beaconTable[currentLevel - 1][i].state == 8) {
					gDPSetPrimColor(displayListCursor++, 0xFF, 0xFF, 0xFF - beaconTable[currentLevel - 1][i].timer * 10, 0xFF - beaconTable[currentLevel - 1][i].timer * 10, 0xFF - beaconTable[currentLevel - 1][i].timer * 10, 0xFF);
				} else if (beaconTable[currentLevel - 1][i].state == 10) {
					gDPSetPrimColor(displayListCursor++, 0xFF, 0xFF, beaconTable[currentLevel - 1][i].timer * 0x32, beaconTable[currentLevel - 1][i].timer * 0x32, beaconTable[currentLevel - 1][i].timer * 0x32, 0xFF);
				} else {
					gDPSetPrimColor(displayListCursor++, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
				}

				gSPDisplayList(displayListCursor++, beaconCoreDl);
				gSPPopMatrix(displayListCursor++, G_MTX_MODELVIEW);

				for (j = 0; j < 8; j++) {
					D_80052B48.unk0 = j << 0xD;
					D_80052B48.unk2 = 0;
					D_80052B48.unk4 = 0;
					func_800039D0_45D0(0, &D_80052B48, 0, matrixCursor);

					gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_PUSH | G_MTX_MUL | G_MTX_MODELVIEW);
					D_80052B40.unk0 = 0x1B;
					D_80052B40.unk2 = 0xC9;
					D_80052B40.unk4 = 0;

					D_80052B48.unk0 = 0;
					if (beaconTable[currentLevel - 1][i].state == 6) {
						D_80052B48.unk2Unsigned = ((0x32 - beaconTable[currentLevel - 1][i].timer) * 1.2 / 50.0) * 16384.0;
					} else if ((beaconTable[currentLevel - 1][i].state == 4) || (beaconTable[currentLevel - 1][i].state == 5)) {
						D_80052B48.unk2Unsigned = 0;
					} else {
						D_80052B48.unk2Unsigned = 0x4CCC;
					}

					func_800039D0_45D0(&D_80052B40, &D_80052B48, 0, matrixCursor);

					gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_NOPUSH | G_MTX_MUL | G_MTX_MODELVIEW);
					gSPDisplayList(displayListCursor++, beaconRingDl);
					gSPPopMatrix(displayListCursor++, G_MTX_MODELVIEW);
				}
			}
		}
	}
}

// ?? and destroy vehicle hit by beacon
void func_800A7B84_B6B34(s32 beaconX, s32 beaconZ)
{
	s32 i;
	u8 vehicleIndex;
	i = D_80158FD8;
	while (i--)
	{
		vehicleIndex = D_80158E80[i];
		UpdateVehicleCornerOffsets(&vehicleInstances[vehicleIndex]);

		if (func_8010CF7C_11BF2C(beaconX, beaconZ) != 0)
		{
			func_80123AC4_132A74(&vehicleInstances[vehicleIndex]);
			return;
		}
	}

	return;
}

// Update beacon state machine lifecycle
void func_800A7C6C_B6C1C(void) {
	s16 i;
	s16 pad;
	Vec2_S16 position;
	EffectRgb spA4;
	VehicleInstance *vehicle;
	s32 range;
	s32 tempX;
	s32 tempZ;
	s16 levelX;
	s16 levelZ;
	s16 terrainY;
	u8 j;
	s32 padWords[3];
	s32 absX;
	s32 absZ;

	spA4 = D_8013D8B0_14C860;

	// there are no permanent beacons on comet to update (the destructible ones are just Building type 0 in that level)
	if (currentLevel == LEVEL_COMET) {
		return;
	}

	func_8000345C_405C(0x8000);
	if (D_8004794C > 0) {
		D_8004794C--;
	}

	for (i = 0; i < 6; i++) {
		switch (beaconTable[currentLevel - 1][i].state) {
			case 1:
				if (beaconTable[currentLevel - 1][i].timer == 0x19) {
					if ((func_8000726C_7E6C(0x14) != 0) && (currentLevel == LEVEL_SIBERIA)) {
						PlayDialogue(0xDE);
					} else if ((currentLevel == LEVEL_SIBERIA) && (currentShieldWallIndex == 2)) {
						PlayDialogue(0xDD);
						PlayNextOutsideMusic();
					} else {
						PlayDialogue(0xD4);
						PlayNextOutsideMusic();
					}
				}

				if (beaconTable[currentLevel - 1][i].timer == 0) {
					beaconTable[currentLevel - 1][i].state = 2;
				}

				if (beaconTable[currentLevel - 1][i].timer == 0xA) {
					PlayCutscene(NULL, D_8013D898_14C848.ids[currentLevel - 1], 0);
				}
				break;

			case 2:
				D_8014F7F8.unk0 = beaconTable[currentLevel - 1][i].x << 8;
				D_8014F7F8.unk4 = beaconTable[currentLevel - 1][i].z << 8;
				D_8014F7F8.unk2 = GetTerrainHeightFixed(D_8014F7F8.unk0, D_8014F7F8.unk4) >> 8;

				beaconTable[currentLevel - 1][i].state = 3;
				beaconTable[currentLevel - 1][i].timer = 0x64;

				levelX = D_8013D898_14C848.levels[currentLevel - 1].x;
				levelZ = D_8013D898_14C848.levels[currentLevel - 1].z;
				terrainY = (GetTerrainHeightFixed(levelX, levelZ) >> 8) + 0x8C;

				func_800DF038_EDFE8(D_8013D898_14C848.levels[currentLevel - 1].x, terrainY, D_8013D898_14C848.levels[currentLevel - 1].z, 0x46, 0, NULL);
				D_8014F7FE = func_800C21F0_D11A0(D_8014F80A, 0x2710, D_8014F80C, 0);
				break;

			case 3:
				CreateSmokePuffEffect(D_8014F80A, (s16)D_8014F810, D_8014F80C, D_8014F7FE, 0);
				if (beaconTable[currentLevel - 1][i].timer == 0) {
					beaconTable[currentLevel - 1][i].state = 4;
					beaconTable[currentLevel - 1][i].timer = 0x3C;
				}
				break;

			case 4:
				CreateSmokePuffEffect(D_8014F80A, (s16)D_8014F810, D_8014F80C, D_8014F7FE, 0);

				for (j = 0; j < D_80158FD8; j++) {

					vehicle = &vehicleInstances[D_80158E80[j]];

					range = vehicleTypes[vehicle->typeIndex].collisionRadius + 0x50;
					absX = BH_ABS((beaconTable[currentLevel - 1][i].x << 8) - vehicle->positionX);
					absZ = BH_ABS((beaconTable[currentLevel - 1][i].z << 8) - vehicle->positionZ);

					if (absX > range || absZ > range) {
						continue;
					}
					if ((s32) sqrtf((f32) (u32) ((absX * absX) + (absZ * absZ))) < range) {
						func_80102DDC_111D8C(vehicle, Atan2s((f32) absX, (f32) absZ), 0, 6.0f);
					}
				}
				if (beaconTable[currentLevel - 1][i].timer == 0) {
					beaconTable[currentLevel - 1][i].state = 5;
					beaconTable[currentLevel - 1][i].timer = 0x28;
					D_8014F800 = 0;
					func_800A5BD0_B4B80(i);

					tempX = beaconTable[currentLevel - 1][i].x << 8;
					tempZ = beaconTable[currentLevel - 1][i].z << 8;
					terrainY = GetTerrainHeightFixed(tempX, tempZ) >> 8;
					func_801371B8_146168(0, 0x181, tempX, terrainY, tempZ, 0.5f);
					func_800A7B84_B6B34(tempX, tempZ);
					if ((currentLevel == LEVEL_GREECE) && (currentShieldWallIndex == 0)) {
						PlayDialogue(0x101);
					}
				}
				break;

			case 5:
				if (beaconTable[currentLevel - 1][i].timer == 0) {
					beaconTable[currentLevel - 1][i].state = 6;
					beaconTable[currentLevel - 1][i].timer = 0x32;

					tempX = beaconTable[currentLevel - 1][i].x << 8;
					tempZ = beaconTable[currentLevel - 1][i].z << 8;
					terrainY = GetTerrainHeightFixed(tempX, tempZ) >> 8;
					func_801371B8_146168(0, 0x17C, tempX, terrainY, tempZ, 0.25f);
				}
				break;

			case 6:
				if (beaconTable[currentLevel - 1][i].timer == 0) {
					beaconTable[currentLevel - 1][i].state = 7;
					beaconTable[currentLevel - 1][i].timer = 0x14;
					if ((D_8014F800 == 0) && (D_8014F804 == -1)) {
						D_8014F804 = i;
					}
				}
				break;

			case 7:
				if (beaconTable[currentLevel - 1][i].timer == 0) {
					beaconTable[currentLevel - 1][i].state = 9;
					beaconTable[currentLevel - 1][i].timer = 5;
				}
				break;

			case 8:
				if (beaconTable[currentLevel - 1][i].timer == 0) {
					beaconTable[currentLevel - 1][i].state = 9;
					beaconTable[currentLevel - 1][i].timer = 5;
				}
				break;

			case 9:
				if (beaconTable[currentLevel - 1][i].timer == 0) {
					tempX = beaconTable[currentLevel - 1][i].x << 8;
					tempZ = beaconTable[currentLevel - 1][i].z << 8;
					terrainY = GetTerrainHeightFixed(tempX, tempZ) >> 8;
					func_801371B8_146168(0, 0x17D, tempX, terrainY, tempZ, 0.3f);

					position.x = beaconTable[currentLevel - 1][i].x << 8;
					position.z = beaconTable[currentLevel - 1][i].z << 8;
					CreateLandRingEffect(&position, 0x1E, 0x1F4, 0xFF, &spA4.r, 0x50, 0xA, 0);
					beaconTable[currentLevel - 1][i].state = 0xA;
					beaconTable[currentLevel - 1][i].timer = 5;
				}
				break;

			case 10:
				if (beaconTable[currentLevel - 1][i].timer == 0) {
					beaconTable[currentLevel - 1][i].state = 8;
					beaconTable[currentLevel - 1][i].timer = 0x19;
				}
				break;
		}

		beaconTable[currentLevel - 1][i].timer--;
	}
}

// Update PowerupItems
void func_800A854C_B74FC(void)
{
	u8 alpha;
	f32 deltaX;
	s16 accel;
	s16 sp8C;
	s16 sp8A;
	s16 sp88;
	f32 deltaZ;
	PowerupItem *entry;
	f32 distCopy;
	s16 yLimit;
	s16 sp78;
	f32 dist;
	s32 i = 16;
	s32 lod;

	while (i--) // iterate through the pickup pool at D_8014F6D0, which has 16 available slots
	{
		if (i)
		{
		}
		entry = &powerupItems[i];
		if (powerupItems[i].powerupType != -1)
		{
			powerupItems[i].positionX += powerupItems[i].velocityX;
			powerupItems[i].positionY += powerupItems[i].velocityY;
			powerupItems[i].positionZ += powerupItems[i].velocityZ;
			GetSurfaceHeightsAt(powerupItems[i].positionX, powerupItems[i].positionZ, &sp8C, &sp8A, &sp88);
			yLimit = (sp88 < sp8C) ? sp8C : sp88;

			if ((currentLevel != LEVEL_SIBERIA || currentShieldWallIndex != 2) && yLimit < waterLevel) // underwater height check for Siberia 3 pickups allowed to spawn and rest underwater
			{
				yLimit = waterLevel;
			}
			if (entry->positionY < yLimit)
			{
				entry->positionY = yLimit;
				entry->velocityY = 0;

				if (waterLevel < yLimit)
				{
					if (sp8C < sp88)
					{
						powerupItems[i].velocityX += (func_800038E0_44E0() & 0xF) - 8;
						powerupItems[i].velocityZ += (func_800038E0_44E0() & 0xF) - 8;
					}
					else
					{
						powerupItems[i].velocityX = ((powerupItems[i].velocityX + yLimit) - GetSurfaceHeightAboveWater((powerupItems[i].positionX + 0x1E), powerupItems[i].positionZ));
						powerupItems[i].velocityZ = ((powerupItems[i].velocityZ + yLimit) - GetSurfaceHeightAboveWater(powerupItems[i].positionX, (powerupItems[i].positionZ + 0x1E)));
					}
					// horizontal velocities capped between -30 and 30
					if (powerupItems[i].velocityX < (-0x1E))
					{
						powerupItems[i].velocityX = -0x1E;
					}
					if (powerupItems[i].velocityX >= 0x1F)
					{
						powerupItems[i].velocityX = 0x1E;
					}
					if (powerupItems[i].velocityZ < (-0x1E))
					{
						powerupItems[i].velocityZ = -0x1E;
					}
					if (powerupItems[i].velocityZ >= 0x1F)
					{
						powerupItems[i].velocityZ = 0x1E;
					}
				}
			}
			else

			// horizontal damping - bugged? positive velocities keep drifting, negative velocities reach 0 and pickup stops moving
			{
				powerupItems[i].velocityX -= (powerupItems[i].velocityX >> 2);
				if (waterLevel < powerupItems[i].positionY)
				{
					powerupItems[i].velocityY -= 3;
				}
				powerupItems[i].velocityZ -= (powerupItems[i].velocityZ >> 2);
			}

			// attract the pickup to player if close enough
			deltaX = (CurrentPlayerVehicle->positionX - powerupItems[i].positionX);
			deltaZ = (CurrentPlayerVehicle->positionZ - powerupItems[i].positionZ);
			dist = sqrtf((deltaX * deltaX) + (deltaZ * deltaZ));
			distCopy = dist;
			sp78 = (CurrentPlayerVehicle->typeIndex == VEHICLE_ADAM) ? 0x96 : 0x12C;

			if (((dist < (f32)(vehicleTypes[CurrentPlayerVehicle->typeIndex].collisionRadius + sp78)) && (0.0f < dist)) && (yLimit == powerupItems[i].positionY))
			{

				if (CurrentPlayerVehicle->positionY == (GetTerrainHeightFixed(CurrentPlayerVehicle->positionX, CurrentPlayerVehicle->positionZ) >> 8))
				{
					accel = (((vehicleTypes[CurrentPlayerVehicle->typeIndex].collisionRadius + sp78) - (s16)distCopy) >> 2);
					powerupItems[i].velocityX = (((f32)accel) * deltaX) / distCopy;
					powerupItems[i].velocityZ = (((f32)accel) * deltaZ) / distCopy;
				}
			}

			alpha = (powerupItems[i].remainingLifetime < 0x10) ? (powerupItems[i].remainingLifetime * 4) : 0x40;
			lod = (powerupItems[i].remainingLifetime < 0x64) ? (powerupItems[i].remainingLifetime / 0x32) + 1 : 0;

			UpdateBubbleEffect((s16)(powerupItems[i].positionX >> 2), (s16)(powerupItems[i].positionY >> 2), (s16)(powerupItems[i].positionZ >> 2), alpha, powerupItems[i].unk10, lod);

			if ((powerupItems[i].powerupType != 9) && ((u32)powerupItems[i].remainingLifetime-- <= 0))
			{
				func_800CBD1C_DACCC(powerupItems[i].unk10);
				powerupItems[i].powerupType = -1;
			}
		}
	}

	// countdown timer for pickup effect- used for Defender shield effect
	if (D_8014F7F0 != 0)
	{
		D_8014F7F0--;
	}
	if (D_8014F7F4 != 0)
	{
		D_8014F7F4--;
		if (D_8014F7F4 == 0)
		{
			DeleteShieldEntry(2, (u8)D_80052B2C->vehicleIndex);
		}
	}
}

/* Spawn PowerupItem
	arg3:
	1	Small Heart
	x10	Large Heart
	x15 20 Alpha1 Fragcannon ammo
	x16 10 Alpha1 Fragcannon ammo
	x17 3 Alpha1 Resonator ammo
	x18 5 Alpha1 Plasmabomb ammo
	x19 30 Alpha1 Laser Missile ammo
	x1A 15 Alpha1 Missile ammo
	x1B 2 shotgun ammo
*/
void func_800A8A68_B7A18(s16 arg0, s16 arg1, s16 arg2, s32 arg3) {
	PowerupItem *entry;

	entry = func_800A5A10_B49C0();
	if (entry == NULL) {
		if (arg3 != 9) {
			return;
		}
		entry = &powerupItems;
	}
	if (arg3 != 9) {
		entry->unk10 = func_800CB19C_DA14C((s16)(arg0 >> 2), (s16)(arg1 >> 2), (s16)(arg2 >> 2), (u8)arg3);
		if (entry->unk10 == -3) {
			entry->powerupType = -1;
			return;
		}
	}
	if (arg1 < waterLevel) {
		entry->positionY = arg1;
		entry->velocityY = -2;
	} else {
		entry->positionY = (s16)((arg1 - (func_800038E0_44E0() % 128)) + 0x40);
		entry->velocityY = (s16)((func_800038E0_44E0() % 16) + 0x14);
	}
	entry->positionX = (s16)((arg0 - (func_800038E0_44E0() % 128)) + 0x40);
	entry->positionZ = (s16)((arg2 - (func_800038E0_44E0() % 128)) + 0x40);
	entry->velocityX = (s16)(0x20 - (func_800038E0_44E0() % 64));
	entry->velocityZ = (s16)(0x20 - (func_800038E0_44E0() % 64));
	entry->powerupType = (s16)arg3;
	entry->remainingLifetime = (s16)((func_800038E0_44E0() & 0x7F) + 0x1F4);
}

// AI - Spawn random PowerupItem item - func is not called anywhere in finished game
void func_800A8C44_B7BF4(s16 arg0, s16 arg1, s16 arg2)
{
	u8 weaponIndex;
	s16 rand1;
	s32 rand2;
	u8 slot;

	u8 offset;
	rand1 = func_800038E0_44E0() % 100;
	rand2 = func_800038E0_44E0();

	slot = 0;
	offset = rand2 % 7;
	if (rand1 < 0x1E)
	{
		do
		{
			weaponIndex = (slot + offset);

			if (weaponIndex >= 7)
			{
				weaponIndex -= 7;
			}

			if (weaponSlots[weaponIndex] == 3)
			{
				func_800A8A68_B7A18(arg0, arg1, arg2, 0xB); // Invalid?
				return;
			}
			if (weaponSlots[weaponIndex] == 6)
			{
				func_800A8A68_B7A18(arg0, arg1, arg2, 0xD); // Invalid?
				return;
			}
			if (weaponSlots[weaponIndex] == 5)
			{
				func_800A8A68_B7A18(arg0, arg1, arg2, 0x11); // Invalid?
				return;
			}
			if (weaponSlots[weaponIndex] == 4)
			{
				func_800A8A68_B7A18(arg0, arg1, arg2, 0x1);
				return;
			}
			if (weaponSlots[weaponIndex] == 0xA)
			{
				func_800A8A68_B7A18(arg0, arg1, arg2, 0xF); // Invalid?
				return;
			}
			slot++;
		} while (slot < 7);
	}
	if (rand1 < 0x4B)
	{
		func_800A8A68_B7A18(arg0, arg1, arg2, 0x1); // Small heart
		return;
	}
	if (rand1 < 0x61)
	{
		func_800A8A68_B7A18(arg0, arg1, arg2, 0x10); // Large heart
		return;
	}
	if (rand1 < 0x61)
	{
		func_800A8A68_B7A18(arg0, arg1, arg2, 0xA); // Invalid?
	}
}

// AI - Give power-up to player
s32 func_800A8E18_B7DC8(u32 arg0)
{
	s32 result = 0;

	switch (arg0)
	{
	case 0:
		result = AddInventoryItem(9, -0x8000); // give infinite grenades
		break;

	case 1:	 // small heart
	case 16: // large heart
		if (vehicleInstances[0].hitPoints != 0)
		{
			if (CurrentPlayerVehicle->hitPoints < vehicleTypes[CurrentPlayerVehicle->typeIndex].hitPoints)
			{
				if (arg0 == 1)
				{
					CurrentPlayerVehicle->hitPoints += vehicleTypes[CurrentPlayerVehicle->typeIndex].hitPoints / 4;

					if (vehicleTypes[CurrentPlayerVehicle->typeIndex].hitPoints < CurrentPlayerVehicle->hitPoints)
					{
						CurrentPlayerVehicle->hitPoints = vehicleTypes[CurrentPlayerVehicle->typeIndex].hitPoints;
					}
				}
				else
				{
					CurrentPlayerVehicle->hitPoints = vehicleTypes[CurrentPlayerVehicle->typeIndex].hitPoints;
				}
				result = 1;
			}
			else
			{
				if (vehicleInstances[0].hitPoints < vehicleTypes[vehicleInstances[0].typeIndex].hitPoints)
				{
					if (arg0 == 1)
					{
						vehicleInstances[0].hitPoints += vehicleTypes[vehicleInstances[0].typeIndex].hitPoints / 4;

						if (vehicleTypes[vehicleInstances[0].typeIndex].hitPoints < vehicleInstances[0].hitPoints)
						{
							vehicleInstances[0].hitPoints = vehicleTypes[vehicleInstances[0].typeIndex].hitPoints;
						}
					}
					else
					{
						vehicleInstances[0].hitPoints = vehicleTypes[vehicleInstances[0].typeIndex].hitPoints;
					}
					result = 1;
				}
			}
		}

		break;

	case 2:
		result = AddInventoryItem(1, -0x8000); // ??
		break;

	case 3:
		result = AddInventoryItem(2, -0x8000); // unlimited pistol
		break;

	case 4:
		if ((currentLevel == LEVEL_SIBERIA) && (currentShieldWallIndex == 0)) // if Siberia stage 1..
		{
			result = AddInventoryItem(3, 0); // give 0 shotgun ammo
		}
		else
		{
			result = AddInventoryItem(3, 0xA); // else give 10 shotgun ammo
		}
		break;

	case 5:
		result = AddInventoryItem(4, 0xA); // give 10 rifle ammo
		break;

	case 6:
		result = AddInventoryItem(5, 0x64); // give 100 machine gun ammo.. case 6 has no break and feeds directly into case 9 why?
	case 9:
		break;

	case 7:
		result = AddInventoryItem(6, 5); // give 5 rockets
		break;

	case 8:
		result = AddInventoryItem(7, 3); // give 3 TNT
		break;

	case 10: // creates small temporary shield used by the ZDefender cheat
		if (IsShieldActive(2, (u8)D_80052B2C->vehicleIndex) != 0)
		{
			D_8014F7F4 += 0x258; // add 600 units (~30 seconds) to effect timer if already running
			result = 1;
		}
		else
		{
			D_8014F7F4 = 0x258; // set effect timer to 600 units (~30 seconds)
			AddShield(2, (u8)D_80052B2C->vehicleIndex);
			result = 1;
		}
		break;

	case 11:
		result = func_80139150_148100(3, 5); // give 5 shotgun ammo
		break;

	case 12:
		result = func_80139150_148100(3, 0x14); // give 20 shotgun ammo
		break;

	case 13:
		result = func_80139150_148100(6, 3); // give 3 rockets
		break;

	case 14:
		result = func_80139150_148100(6, 0xA); // give 10 rockets
		break;

	case 15:
		result = func_80139150_148100(0xA, 0x19); // give 25 special weapon ammo
		break;

	case 17:
		result = func_80139150_148100(5, 0x32); // give 50 machine gun ammo
		break;

	case 18:
		result = func_80139150_148100(4, 0x14); // give 20 fragcannon
		break;

	case 19:
		D_8004DC5C++;		 // give 1 Weapon Crystal
		if (D_8004DC5C == 3) // if now have 3 Weapon Crystals...
		{
			result = AddInventoryItem(0xA, 0x32); // ...give 50 Special Weapon ammo and gun
			func_800DA994_E9944();
			QueueMessage(0x15);
		}
		break;

	case 20:
		D_8004DC5E++; // increment total Alien Artifacts collected count
		break;

	case 21:
		result = func_80139150_148100(0xE, 0x14); // give 20 fragcannon ammo
		break;

	case 22:
		result = func_80139150_148100(0xE, 0xA); // give 10 fragcannon ammo
		break;

	case 23:
		result = func_80139150_148100(0x10, 3); // give 3 resonator ammo
		break;

	case 24:
		result = func_80139150_148100(0x11, 5); // give 5 plasma bomb ammo
		break;

	case 25:
		result = func_80139150_148100(0xF, 0x1E); // give 30 laser missile ammo
		break;

	case 26:
		result = func_80139150_148100(0xF, 0xF); // give 15 laser missile ammo
		break;

	case 27:
		result = func_80139150_148100(3, 2); // give 2 shotgun ammo
		break;
	}
	if (result != 0)
	{
		func_80139020_147FD0(arg0);
	}
	return result;
}

// guess_givePowerUp
// US func_800A9238_B81E8 (src: GUESS, high)
// EU func_800A9268_B8D48
void GiveDelayedPowerUps() {
	s16* powerupTypePtr = &D_80047F7E + 1;
	s16 powerupType;
	s32 i = 0x10;
	s16 negOne = -1;

	while (powerupTypePtr--, i--) {
		powerupType = *powerupTypePtr;
		if (negOne != powerupType) {
			osSyncPrintf("Giving delayed powerup %d\n", powerupType);
			func_800A8E18_B7DC8(*powerupTypePtr);
		}
	}
}

// reset the pickup items pool?
void func_800A92B0_B8260(void) {
	s32 i;

	i = 16;
	while (i--) {
		powerupItems[i].powerupType = -1;
	} ;
}
