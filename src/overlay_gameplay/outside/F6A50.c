#include <ultra64.h>
#include "common.h"
#include "core/53F0.h"
#include "core/FD80.h"
#include "core/linker_symbols.h"
#include "overlay_gameplay/outside/101840.h"
#include "overlay_gameplay/outside/F7870_empty.h"
#include "overlay_gameplay/outside/linker_symbols.h"
#include "overlay_gameplay/outside/BF9C0.h"
#include "overlay_gameplay/outside/CFE30.h"
#include "overlay_gameplay/outside/F6A50.h"
#include "overlay_gameplay/outside/7F220.h"
#include "overlay_gameplay/outside/1416E0.h"
#include "core/1050.h"


s16 D_8013B8F0 = 0xE38;
s16 D_8013B8F4_14A8A4 = 0x1F4;
s16 D_8013B8F8_14A8A8 = 0x1F4;
s16 D_8013B8FC_14A8AC = 0x40;

s16 D_8013B900_14A8B0 = 0x40;
s16 D_8013B904_14A8B4 = 0x0;
s8 D_8013B908_14A8B8 = 0;
s8 D_8013B90C_14A8BC = 0;

s16 D_8013B910_14A8C0[6] = {0x0000, 0x012C, 0x012C, 0x05DC, 0x0000, 0x03E8};
s16 D_8013B91C_14A8CC[6] = {0x0000, 0x000A, 0x0032, 0x001E, 0x0000, 0x000A};

s16 D_8013B928_14A8D8[6] = {0x05AA, 0x0578, 0x041A, 0x041A, 0x0000, 0x041A};

s16 D_8013B934_14A8E4 = 0x05DC;

void func_800E7AA0_F6A50(VehicleInstance *arg0) {
	s32 dx;
	s32 dz;
	s16 angle;

	dx = arg0->positionX - D_80052B34->positionX;
	dz = arg0->positionZ - D_80052B34->positionZ;
	angle = Atan2s((f32)dx, (f32)dz);
	if (D_80052B34->typeIndex == VEHICLE_ADAM) {
		D_80052B34->facing = angle;
		return;
	}
	D_801493DC = (angle - D_80052B34->facing + 0x1000) >> 13;
}

void func_800E7B20_F6AD0(s32 arg0, s32 arg1) {
	s32 temp;

	D_8013FD7C_14ED2C = arg1;
	D_801493D8 = (s16)arg1;
	D_8013B934_14A8E4 = D_8013B910_14A8C0[arg1];
	temp = (D_8013B91C_14A8CC[arg1] << 16) / 360;
	if (D_8013B8F0 < temp) {
		D_8013B8F0 = (s16)temp;
	}
	D_801493A8 = D_8013B928_14A8D8[arg1];
	D_801493AA = (s16)temp;
	if (D_801591BC != 0) {
		D_801493AA = 0x2260;
	}
}

void func_800E7BC4_F6B74(void) {
	D_80157580 = D_80052B34->positionX >> 2;
	D_80157582 = (D_80052B34->positionY >> 2) + 0x64;
	D_80157584 = (D_80052B34->positionZ >> 2) - 0xC8;
	D_8015758C = D_80047710;
	D_8015758E = D_80047712;
}

// Outdoors debug camera? Controller 2 moves camera when function runs
void func_800E7C28_F6BD8(void)
{
	s32 sp3C;
	s32 sp38;
	s32 sp34;
	s16 sp32;
	s16 sp30;
	if (!(currentControllerStates[1].button & BUTTON_L))
	{
		if (cullDisabled == 4)
		{
			D_8015758E -= currentControllerStates[1].stick_x * 0x10;
			D_8015758C += currentControllerStates[1].stick_y * 8;
			sp32 = 5;
			if (currentControllerStates[1].button & BUTTON_C_DOWN)
			{
				D_8013E438_14D3E8 = D_8013E438_14D3E8 + sp32;
			}
			if (currentControllerStates[1].button & BUTTON_C_UP)
			{
				D_8013E438_14D3E8 = D_8013E438_14D3E8 - sp32;
			}
			D_80157586 = sp3C;
			D_80157588 = sp38;
			D_8015758A = sp34;
			sp32 = coss(D_8015758C);
			D_80157580 = ((f32)coss(D_8015758E) * (1.0 / 32768.0)) * (((f32)sp32 * (1.0 / 32768.0)) * debugCameraDistanceX) + D_80157586;
			D_80157582 = ((((f32) sins(D_8015758C)) * (1.0 / 32768.0)) * debugCameraDistanceY) + D_80157588;
			sp32 = coss(D_8015758C);
			D_80157584 = ((((f32) sins(D_8015758E)) * (1.0 / 32768.0)) * ((((f32) sp32) * (1.0 / 32768.0)) * debugCameraDistanceZ)) + D_8015758A;
		}
		else {
			if (currentControllerStates[1].button & BUTTON_R)
			{
				D_8015758E += currentControllerStates[1].stick_x * 0x10;
				D_8015758C += currentControllerStates[1].stick_y * 8;
			}
			else
			{
				sp30 = sins(D_8015758E);
				D_80157580 += (((-(currentControllerStates[1].stick_y >> 2)) * (((f32) coss(D_8015758E)) * (1.0 / 32768.0))) + ((currentControllerStates[1].stick_x >> 2) * (((f32) sp30) * (1.0 / 32768.0))));
				sp30 = coss(D_8015758E);
				D_80157584 += (((-(currentControllerStates[1].stick_y >> 2)) * (((f32) sins(D_8015758E)) * (1.0 / 32768.0))) - ((currentControllerStates[1].stick_x >> 2) * (((f32) sp30) * (1.0 / 32768.0))));
			}
			if (currentControllerStates[1].button & BUTTON_C_UP)
			{
				D_80157582 += 1;
			}
			if (currentControllerStates[1].button & BUTTON_C_DOWN)
			{
				D_80157582 -= 1;
			}
			sp32 = coss(D_8015758C);
			D_80157586 = D_80157580 - ((((f32) coss(D_8015758E)) * (1.0 / 32768.0)) * ((((f32) sp32) * (1.0 / 32768.0)) * 10000.0));
			D_80157588 = D_80157582 - ((((f32) sins(D_8015758C)) * (1.0 / 32768.0)) * 10000.0);
			sp32 = coss(D_8015758C);
			D_8015758A = D_80157584 - ((((f32) sins(D_8015758E)) * (1.0 / 32768.0)) * ((((f32) sp32) * (1.0 / 32768.0)) * 10000.0));
		}
	}
}

void func_800E8190_F7140(void) {
	InitGameCamera(&D_80160080);
	D_8013B91C_14A8CC[0] = 0;
	D_8013B91C_14A8CC[1] = 0xA;
	D_8013B91C_14A8CC[2] = 0x32;
	D_8013B91C_14A8CC[3] = 0x1E;
	D_8013B91C_14A8CC[4] = 0;
	D_8013B91C_14A8CC[5] = 0xA;
	D_8013B928_14A8D8[0] = 0x578;
	D_8013B928_14A8D8[1] = 0x514;
	D_8013B928_14A8D8[2] = 0x41A;
	D_8013B928_14A8D8[3] = 0x41A;
	D_8013B928_14A8D8[4] = 0;
	D_8013B928_14A8D8[5] = 0x41A;
	D_8013B910_14A8C0[0] = 0;
	D_8013B910_14A8C0[1] = 0x12C;
	D_8013B910_14A8C0[2] = 0x12C;
	D_8013B910_14A8C0[3] = 0x5DC;
	D_8013B910_14A8C0[4] = 0;
	D_8013B910_14A8C0[5] = 0x3E8;
	D_801493DC = 0;
	D_8014940E = 0;
	if (D_80052B34->typeIndex == VEHICLE_ADAM) {
		D_80052B34->facing = D_80052B34->direction;
	}
	D_80157574 = 0xF;
	D_80157576 = 0x500;
	D_8013B90C_14A8BC = 0;
	D_8013B8F4_14A8A4 = 0x1F4;
	D_8013B8FC_14A8AC = 0x40;
	D_8013B8F8_14A8A8 = 0x1F4;
	D_8013B900_14A8B0 = 0x40;
	D_8013B908_14A8B8 = 0;
}

void func_800E82AC_F725C(Unk80052B2C *arg0)
{
	f32 var_f0;
	f32 sp30;
	f32 temp_f0;
	f32 temp_f2;
	s32 temp_t2;
	s32 temp_t7;
	int new_var;
	s32 var_t3;
	D_80149404 = 0x2D;
	switch (cullDisabled)
	{
	case 1:
		func_800E7BC4_F6B74();

	case 2:
	case 4:
		func_800E7C28_F6BD8();

	case 3:
		guLookAt((Mtx *)(D_8005BB20 + 0x200), (f32)D_80157580, (f32)D_80157582, (f32)D_80157584, (f32)D_80157586, (f32)D_80157588, (f32)D_8015758A, 0.0f, 1.0f, 0.0f);
		D_80153BAC = D_80157586;
		D_80153BAE = D_80157588;
		D_80153BB0 = D_8015758A;
		func_800C1268_D0218((f32)D_80157580, (f32)D_80157582, (f32)D_80157584);
		temp_f0 = ((f32)D_80157586) - ((f32)D_80157580);
		sp30 = ((f32)D_80157588) - ((f32)D_80157582);
		temp_f2 = ((f32)D_8015758A) - ((f32)D_80157584);
		D_8004794E = -Atan2s(sqrtf((temp_f0 * temp_f0) + (temp_f2 * temp_f2)), -sp30);
		D_80047964 = Atan2s((f32)(D_8015758A - D_80157584), (f32)(D_80157586 - D_80157580));
		D_80047960 = (f32)D_80157588;
		break;

	default:
		break;
	}

	func_80135F0C_144EBC();
	D_80149404 += D_8016016C;
	D_801493CC = (((cullDisabled == 3) ? (f32)D_80157582 : D_80047958) * 4.0f) < ((f32)waterLevel);
	guPerspective((Mtx *)(D_8005BB20 + 0x180), &D_801493D6, (f32)D_80149404, GAMEPLAY_ASPECT_RATIO,
		(f32)D_80157574, (f32)D_80157576 * terrainDistanceMultiplier, 1.0f);
	gSPPerspNormalize(displayListCursor++, D_801493D6);
	gSPMatrix(displayListCursor++, K0_TO_PHYS(D_8005BB20 + 0x180), (G_MTX_NOPUSH | G_MTX_LOAD) | G_MTX_PROJECTION);
	gSPMatrix(displayListCursor++, K0_TO_PHYS(D_8005BB20 + 0x200), (G_MTX_NOPUSH | G_MTX_MUL) | G_MTX_PROJECTION);
	D_80031404 = (((f32)sins(cameraViewYaw + 0x4000))) * (1.0 / 32768.0);
	D_8003140C = (((f32)coss(cameraViewYaw + 0x4000))) * (1.0 / 32768.0);

	D_801493C0 = ((s32)arg0->unk3C - 0x780) >> 8;
	D_801493C8 = ((s32)arg0->unk3E - 0x780) >> 8;
	D_801493BC = D_801493C0 + 0x10;
	D_801493C4 = D_801493C8 + 0x10;
	D_801493B0 = D_801493C0 << 8;
	D_801493B8 = D_801493C8 << 8;
	D_801493AC = D_801493BC << 8;
	D_801493B4 = D_801493C4 << 8;
}

/*
 * Writes the view and projection of the scripted and debug cameras for the frame again. The frame's lists already load
 * them, unless func_800E82AC_F725C has not run for it.
 */
void WriteScriptedCameraMatrices(s32 load) {
	guLookAt((Mtx *)(D_8005BB20 + 0x200), D_80157580, D_80157582, D_80157584, D_80157586, D_80157588, D_8015758A,
		0.0f, 1.0f, 0.0f);
	if (load) {
		guPerspective((Mtx *)(D_8005BB20 + 0x180), &D_801493D6, D_80149404, GAMEPLAY_ASPECT_RATIO,
			D_80157574, (f32)D_80157576 * terrainDistanceMultiplier, 1.0f);
		gSPPerspNormalize(displayListCursor++, D_801493D6);
		gSPMatrix(displayListCursor++, K0_TO_PHYS(D_8005BB20 + 0x180), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_PROJECTION);
		gSPMatrix(displayListCursor++, K0_TO_PHYS(D_8005BB20 + 0x200), G_MTX_NOPUSH | G_MTX_MUL | G_MTX_PROJECTION);
	}
}

// updateCamera?
void func_800E87C8_F7778(void) {
	func_800B33BC_C236C((s16)(-D_8004794E));
	if (D_80157F68 > 0) {
		func_800E82AC_F725C(&D_80157F08);
		func_80071E88_80E38(&D_80157F08);
		return;
	}
	if ((cullDisabled == 0) && (D_80157F96 != 0)) {
		InitGameCamera(&D_80160080);
	}
	func_80132980_141930(&D_80160080, D_80052B2C);
	if (cullDisabled != 0) {
		func_800E82AC_F725C(D_80052B2C);
	}
	func_80071E88_80E38(D_80052B2C);
}

// Setup camera for drawing gameplay frame?
void func_800E8890_F7840(void) {
	SetupCameraMatrices(&D_80160080);
}
