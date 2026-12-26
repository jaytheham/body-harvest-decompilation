#include <ultra64.h>
#include "common.h"
#include "overlay_gameplay/outside/FEC70.h"
#include "core/linker_symbols.h"
#include "linker/segmented_assets.h"
#include "overlay_gameplay/outside/linker_symbols.h"
#include "core/17EE0.h"
#include "core/AD60.h"
#include "overlay_gameplay/outside/884C0.h"
#include "overlay_gameplay/outside/AAA70.h"
#include "overlay_gameplay/outside/148000.h"
#include "core/53F0.h"
#include "core/1050.h"
#include "overlay_gameplay/outside/weaponData.h"
#include "overlay_gameplay/outside/108BF0.h"
#include "overlay_gameplay/outside/13DA70.h"
#include "overlay_gameplay/outside/AE0E0.h"
#include "overlay_gameplay/outside/missions.h"
#include "core/1B100.h"
#include "core/12C80.h"
#include "core/FD80.h"

u32 D_8013D540_14C4F0[16] = {
	0xFFFFFFFF, 0xFFFFFF00, 0xFFFFFFFF, 0xFFFFFF00,
	0xFFFFFFFF, 0xFFFFFF00, 0xFFFFFFFF, 0xFFFFFF00,
	0xFFFFFFFF, 0xFFFFFF00, 0xFFFFFFFF, 0xFFFFFF00,
	0xFFFFFFFF, 0xFFFFFF00, 0xFFFFFFFF, 0xFFFFFF00,
};

s32 D_8013D580_14C530 = 0;
u8 D_8013D584_14C534[4] = { 0x03, 0x02, 0x03, 0x03 };
Unk80052B40 D_8013D588_14C538 = { 0x0080, 0x0080, 0x0080 };
ScannerPalette D_8013D590_14C540 = { {
	0x000067C1, 0xFB013401, 0x8181FFFF, 0x66667777, 0x88889999,
	0xAAAABBBB, 0xCCCCDDDD, 0xEEEEFFFF, 0x00010000
} };
s16 D_8013D5B4_14C564 = 0;
s16 D_8013D5B8_14C568 = 0;
s16 D_8013D5BC_14C56C = 0;
s16 D_8013D5C0_14C570[8] = { 0, 0, 0, 1, 0, 0x1388, -1, -100 };
SignedWord D_8013D5D0_14C580 = { 0 };
SignedWord D_8013D5D4_14C584 = { 0 };
SignedWord D_8013D5D8_14C588 = { 0 };
s32 D_8013D5DC_14C58C = 0;
u8 *D_8013D5E0_14C590 = NULL;
u8 D_8013D5E4_14C594[4] = { 0x00, 0x00, 0x00, 0x00 };
Vtx D_8013D5E8_14C598[4] = {
	{ { { 0x0018, -24, 0x0000 }, 0, { 0x07E0, 0x0000 }, { 0xFF, 0xFF, 0xFF, 0xFF } } },
	{ { { -24, -24, 0 }, 0, { 0, 0 }, { 0xFF, 0xFF, 0xFF, 0xFF } } },
	{ { { 24, 24, 0 }, 0, { 0x07E0, 0x07E0 }, { 0xFF, 0xFF, 0xFF, 0xFF } } },
	{ { { -24, 24, 0 }, 0, { 0, 0x07E0 }, { 0xFF, 0xFF, 0xFF, 0xFF } } },
};
Vtx D_8013D628_14C5D8[4] = {
	{ { { 24, -24, 0 }, 0, { 0x0800, 0x0800 }, { 0xFF, 0xFF, 0xFF, 0xFF } } },
	{ { { -24, -24, 0 }, 0, { 0x0000, 0x0800 }, { 0xFF, 0xFF, 0xFF, 0xFF } } },
	{ { { 24, 24, 0 }, 0, { 0x0800, 0x0000 }, { 0xFF, 0xFF, 0xFF, 0xFF } } },
	{ { { -24, 24, 0 }, 0, { 0x0000, 0x0000 }, { 0xFF, 0xFF, 0xFF, 0xFF } } },
};

void func_8009BAC0_AAA70(void)
{
  s32 i;
  s32 j;
  D_8014EDD8 = D_8014EDDC = D_8014F20C = 0;
  D_8014EDDA = 0x40;
  D_8014F1E4 = 160.0f;
  D_8014F1E8 = 250.0f;
  D_8014F1EC = 160.0f;
  D_8014F1F0 = 250.0f;
  D_8014F1F4 = 0x80;
  D_8014F1F6 = 0;
  D_8014F1FA = 0x80;
	D_8014F1F8 = 0;
  D_8014ED42 = D_8014ED44 = D_8014ED46 = D_8014ED48 = D_8014ED4A = 0;
  D_8014ED4C = D_8014ED4E = D_8014ED50 = D_8014ED52 = 0;
  i = 0x20;
  while (i--) {
	  j = 8;
	  while (j--) {
		  D_8014F210[i][j] = 0;
	  }
  }
  D_8014F610 = 0;
  D_8014F202 = 0;
  D_8014F203 = 0;
  D_8014F204 = (s32) D_8004816A;
  D_8014F208 = -1;
  func_80139B34_148AE4();
}

s32 func_8009BC48_AABF8(s32 arg0, s32 arg1, s32 arg2)
{
	s32 var_v1;
	s32 new_var;
	s32 temp_t0;
	s32 temp_v1;
	temp_v1 = arg0 - 0x10;
	temp_t0 = arg1 - 0x10;
	var_v1 = arg0;
	new_var = temp_t0;
	if ((((var_v1 >= 0) && ((var_v1 - 0x10) < 0x10)) && (new_var >= (-0x10))) && (temp_t0 < 0x10))
	{
		var_v1 = 0x100;
		if (arg2 != 0)
		{
			var_v1 = 0x80;
		}
		if (((temp_v1 * temp_v1) + (temp_t0 * temp_t0)) < var_v1)
		{
			if (var_v1)
			{
			}
			return 1;
		}
	}
	return 0;
}

// US func_8009BCC0_AAC70 (src: GUESS, medium)
// EU func_8009BCF0_AB7D0
s32 SetScannerPixel(s32 arg0, s32 arg1, u8 arg2) {
	/* Inclusive left and exclusive right edge of (x - 16)^2 + (z - 16)^2 < 256. */
	static const u8 rowLimits[32][2] = {
		{ 0,  0}, {11, 22}, { 9, 24}, { 7, 26},
		{ 6, 27}, { 5, 28}, { 4, 29}, { 3, 30},
		{ 3, 30}, { 2, 31}, { 2, 31}, { 1, 32},
		{ 1, 32}, { 1, 32}, { 1, 32}, { 1, 32},
		{ 1, 32}, { 1, 32}, { 1, 32}, { 1, 32},
		{ 1, 32}, { 1, 32}, { 2, 31}, { 2, 31},
		{ 3, 30}, { 3, 30}, { 4, 29}, { 5, 28},
		{ 6, 27}, { 7, 26}, { 9, 24}, {11, 22},
	};
	u8 *ptr;

	if ((u32)arg1 >= ARRAY_COUNT(rowLimits) || arg0 < rowLimits[arg1][0] || arg0 >= rowLimits[arg1][1]) {
		return 0;
	}
	if (D_8014EDD8 == 0) {
		ptr = &D_8014EDE0.bytes[(arg1 << 4) + (arg0 >> 1)];
		if (arg0 & 1) {
			*ptr = (*ptr & 0xF0) | arg2;
		} else {
			*ptr = (*ptr & 0x0F) | (arg2 << 4);
		}
	}
	return 1;
}

// Draw letter ?
void func_8009BDB8_AAD68(u8 arg0, u8 arg1) {
	gDPLoadTextureBlock_4b(displayListCursor++, K0_TO_PHYS(D_1009C70 + (arg1 << 7)), G_IM_FMT_I, 16, 16, 0, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, 5, 5, G_TX_NOLOD, G_TX_NOLOD);

	gSPTextureRectangle(displayListCursor++, (s32)arg0 * 4, 0xA0, (arg0 + 0x15) << 2, 0xF4, G_TX_RENDERTILE, 0, 0, 0x0300, 0x0300);

	gDPPipeSync(displayListCursor++);
}

// drawTimer in M:SS format - used during missions Pollstura fire, Doomsday devices, Siberia nuke pumphouses, Siberia oil rigs
void func_8009BF64_AAF14(u16 arg0) {
	u8 minutes;
	u8 digit;
	u8 divisor;

	divisor = 60;
	if (divisor) {}

	minutes = arg0 / divisor;
	arg0 %= 60;

	gSPClearGeometryMode(displayListCursor++, G_ZBUFFER);
	gSPTexture(displayListCursor++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
	gDPSetTexturePersp(displayListCursor++, G_TP_NONE);
	gDPSetRenderMode(displayListCursor++, G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2);
	gDPPipeSync(displayListCursor++);
	gDPSetTextureLUT(displayListCursor++, G_TT_NONE);
	gDPSetCombineLERP(displayListCursor++, 0, 0, 0, PRIMITIVE, PRIMITIVE, 0, TEXEL0, 0, 0, 0, 0, PRIMITIVE, PRIMITIVE, 0, TEXEL0, 0);
	gDPSetPrimColor(displayListCursor++, 0, 0, 0x32, 0x5A, 0xE6, 0xFF); // timer color- blueish - RGB 50, 90, 230
	gDPPipeSync(displayListCursor++);

	func_8009BDB8_AAD68(0x1E, minutes); // draw minutes

    // repeating 20 frame cycle- the colon between M and SS blinks every half second
	if ((u32)D_80052A8C % 20U < 0xAU) {
		func_8009BDB8_AAD68(0x29, 0xAU);
	}

	// draw first "seconds" digit - if less than 10, add leading 0
	if (arg0 < 10) {
		func_8009BDB8_AAD68(0x32, 0);
		digit = arg0 % 10;
	} else {
		digit = arg0 % 10;
		func_8009BDB8_AAD68(0x32, (arg0 - digit) / 10);
	}

	// draw last "seconds" digit
	func_8009BDB8_AAD68(0x41, digit);
}

// drawWaypointMarker ?
void func_8009C1D8_AB188(s16 arg0, s16 arg1, s32 arg2)
{
	s16 sp36;
	s16 sp34;
	s16 var_v1;

	sp36 = Atan2s((f32)(D_80052B34->positionZ - arg1), (f32)(D_80052B34->positionX - arg0)) - cameraViewYaw;
	sp34 = ((150.0 * ((f32)sins(sp36) * (1.0 / 32768.0))) + (displayWidth >> 1));
	var_v1 = ((150.0 * ((f32)coss(sp36) * (1.0 / 32768.0))) + (screenHeight >> 1));
	if (sp34 > 0x117)
	{
		sp34 = 0x117;
	}
	if (sp34 < 0x1C)
	{
		sp34 = 0x1C;
	}
	if (var_v1 < 0x1A)
	{
		var_v1 = 0x1A;
	}
	if (var_v1 > 0xCE)
	{
		var_v1 = 0xCE;
	}
	D_80052B40.unk0 = sp34;
	D_80052B40.unk2 = var_v1;
	D_80052B40.unk4 = -1;
	if (arg2 != 0)
	{
		D_80052B48.unk0 = 0;
		D_80052B48.unk2 = (s16)(0x8000 - sp36);
		D_80052B48.unk4 = 0;
	}
	func_800039D0_45D0(&D_80052B40, (arg2 != 0) ? &D_80052B48 : NULL, &D_8013D588_14C538, matrixCursor);
	gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_PUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
	gSPVertex(displayListCursor++, K0_TO_PHYS(D_8013D5E8_14C598), 4, 0);
	gSP1Quadrangle(displayListCursor++, 1, 0, 2, 3, 0);
	gSPPopMatrix(displayListCursor++, G_MTX_MODELVIEW);
}

// AI - Trigger a screen shake by adding +0x10 to both the X/Y shake offsets
// US func_8009C458_AB408 (src: GUESS, medium)
// EU func_8009C488_ABF68
void HideHudPanels(void) {
	D_8014F1F6 = 0x10;
	D_8014F1F8 = 0x10;
}

// US func_8009C470_AB420 (src: GUESS, medium)
// EU func_8009C4A0_ABF80
void ShowHudPanels(void) {
	if (D_80052B34->typeIndex != VEHICLE_ADAM) {
		D_8014F1F6 = -0x10;
	}
	D_8014F1F8 = -0x10;
}

// US func_8009C4A0_AB450 (src: GUESS, medium)
// EU func_8009C4D0_ABFB0
void HideVehicleHudPanel(void) {
	D_8014F1F6 = 0x10;
}

// US func_8009C4B0_AB460 (src: GUESS, medium)
// EU func_8009C4E0_ABFC0
void ShowVehicleHudPanel(void) {
	if (D_80052B34->typeIndex != VEHICLE_ADAM) {
		D_8014F1F6 = -0x10;
	}
}

// Additional params
// sp10 Pointer to icon
// sp14 Type, 2=Vertical, 3=Horizontal ...
// sp18 Values > 0 scale icon smaller
// sp1c Alters color of the bar - used to make it flash
// sp20 Length of the bar background
// drawHudBarWithIcon
void func_8009C6CC_AB67C(s16 arg0, s16 arg1, f32 arg2, s32 arg3, u8 *arg4, s32 arg5, s32 arg6, s32 arg7, s16 arg8) {
	Vtx *vtx0;
	Vtx *vtx2;
	Vtx *vtx1;
	Vtx *vtx3;
	s32 pad;
	s32 iconSwap;
	s32 pad2;
	s32 tempT2;

	vertexCursor++;
	vertexCursor++;
	vertexCursor++;
	vertexCursor++;

	iconSwap = 0;

	gDPSetPrimColor(displayListCursor++, 0, 0, 0x3C, 0x50, 0x78, 0xC8);

	if ((arg5 == 2) && (arg8 >= 0x6F)) {
		arg8 = 0x6E;
	}

	if (func_80004498_5098(arg2) == 0) {
		arg2 = 0.0f;
	}

	gDPSetRenderMode(displayListCursor++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
	gDPSetTextureFilter(displayListCursor++, G_TF_BILERP);
	gSPTexture(displayListCursor++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_OFF);
	gDPSetCombineMode(displayListCursor++, G_CC_SHADE, G_CC_SHADE);
	gDPPipeSync(displayListCursor++);

	if (arg3 != 0) {
		tempT2 = D_8014F1F4;
	} else {
		tempT2 = D_8014F1FA;
	}

	D_80052B40_HudX = 0;
	if (arg5 == 2) {
		D_80052B40.unk2 = 0;
	} else {
		D_80052B40.unk2 = arg1 + tempT2;
	}
	D_80052B40.unk4 = 0;
	D_80052B50.unk0 = 0x100;
	D_80052B50.unk2 = 0x100;
	D_80052B50.unk4 = 0;

	func_800039D0_45D0(&D_80052B40, 0, &D_80052B50, matrixCursor);

	gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_PUSH | G_MTX_LOAD | G_MTX_MODELVIEW);

	if (arg3 != 0) {
		arg0 = arg0 - 7;
		func_800092B8_9EB8(((arg0 - arg8) - 6) << 2, ((arg1 + tempT2) - 8) << 2, (arg0 + 9) << 2,
			((arg1 + tempT2) + 6) << 2, 3);
	} else {
		arg0 = arg0 + 7;
		if (arg5 == 2) {
			func_800092B8_9EB8((arg0 - 0x11) << 2, ((arg1 - arg8) - 0xE) << 2, (arg0 - 2) << 2, (arg1 - 5) << 2, 3);
		} else {
			func_800092B8_9EB8(((arg0 - arg8) - 0xE) << 2, ((arg1 + tempT2) - 8) << 2, (arg0 + 5) << 2,
				((arg1 + tempT2) + 6) << 2, 3);
		}
	}

	if (arg5 != 0) {
		vtx0 = vertexCursor++;
		vtx1 = vertexCursor++;
		vtx2 = vertexCursor++;
		vtx3 = vertexCursor++;

		if (arg5 == 2) {
			vtx0->v.ob[0] = vtx3->v.ob[0] = arg0 - 0xD;
			vtx1->v.ob[0] = vtx2->v.ob[0] = arg0 - 5;

			vtx0->v.ob[1] = vtx1->v.ob[1] = arg1 - 0xA;
			vtx3->v.ob[1] = vtx2->v.ob[1] = (s16)(((f32)(arg1 - 9) - ((f32)arg8 * arg2)) - 1.0f);

			vtx2->v.ob[2] = -1;
			vtx0->v.ob[2] = vtx1->v.ob[2] = vtx3->v.ob[2] = vtx2->v.ob[2];

			vtx0->v.cn[0] = vtx1->v.cn[0] = 0xFF;
			tempT2 = arg7 << 5;
			vtx0->v.cn[1] = vtx1->v.cn[1] = MIN(0xFF, tempT2);
			vtx0->v.cn[2] = vtx1->v.cn[2] = MIN(0xFF, tempT2);

			vtx3->v.cn[0] = vtx2->v.cn[0] = 0xFF;
			vtx3->v.cn[1] = vtx2->v.cn[1] = (u32)MIN((f64)255.0f, arg2 * 255.0 + tempT2);
			vtx3->v.cn[2] = vtx2->v.cn[2] = MIN(0xFF, tempT2);

			vtx3->v.tc[0] = 0;
			vtx1->v.tc[1] = vtx2->v.tc[0] = vtx2->v.tc[1] = vtx3->v.tc[0];
			vtx0->v.tc[0] = vtx1->v.tc[0] = (s16)((f32)(arg8 * D_80047710 * 0x10) * arg2);
			vtx3->v.tc[1] = 0x400;
			vtx0->v.tc[1] = vtx3->v.tc[1];
		} else {
			if (arg3 != 0) {
				vtx0->v.ob[0] = vtx3->v.ob[0] = arg0 - 1;
				vtx1->v.ob[0] = vtx2->v.ob[0] = (s16)(((f32)arg0 - ((f32)arg8 * arg2)) - 1.0f);
			} else {
				vtx0->v.ob[0] = vtx3->v.ob[0] = arg0 - 0x2F;
				vtx1->v.ob[0] = vtx2->v.ob[0] = (s16)((f32)(arg0 - 0x30) + ((f32)arg8 * arg2) + 1.0f);
			}

			vtx1->v.ob[1] = 3;
			vtx0->v.ob[1] = vtx1->v.ob[1];
			vtx2->v.ob[1] = -4;
			vtx3->v.ob[1] = vtx2->v.ob[1];

			vtx2->v.ob[2] = -1;
			vtx0->v.ob[2] = vtx1->v.ob[2] = vtx3->v.ob[2] = vtx2->v.ob[2];

			if (arg5 == 3) {
				vtx0->v.cn[0] = (vtx3->v.cn[0] = (vtx2->v.cn[0] = (vtx1->v.cn[0] = 0xFF)));

				tempT2 = arg7 << 5;
				if (D_8013D5DC_14C58C != 0) {
					vtx0->v.cn[1] = vtx3->v.cn[1] = vtx2->v.cn[1] = vtx1->v.cn[1] = MIN(0xFF, tempT2);
				} else {
					vtx0->v.cn[1] = vtx3->v.cn[1] = vtx2->v.cn[1] = vtx1->v.cn[1] = (u32)MIN((f64)255.0f, (1.0f - arg2) * 255.0 + tempT2);
				}

				vtx0->v.cn[2] = vtx3->v.cn[2] = vtx2->v.cn[2] = vtx1->v.cn[2] = MIN(0xFF, tempT2);
			} else if (arg5 == 4) {
				tempT2 = arg7 << 5;
				vtx0->v.cn[0] = vtx3->v.cn[0] = MIN(0xFF, tempT2);
				vtx0->v.cn[1] = vtx3->v.cn[1] = MIN(0xFF, tempT2);
				vtx0->v.cn[2] = vtx3->v.cn[2] = 0xFF;

				vtx2->v.cn[0] = vtx1->v.cn[0] = (u32)MIN((f64)255.0f, arg2 * 255.0 + tempT2);
				vtx2->v.cn[1] = vtx1->v.cn[1] = (u32)MIN((f64)255.0f, arg2 * 255.0 + tempT2);
				vtx2->v.cn[2] = vtx1->v.cn[2] = 0xFF;
			} else {
				vtx0->v.cn[0] = vtx3->v.cn[0] = 0xFF;
				tempT2 = arg7 << 5;
				vtx0->v.cn[1] = vtx3->v.cn[1] = MIN(0xFF, tempT2);
				vtx0->v.cn[2] = vtx3->v.cn[2] = MIN(0xFF, tempT2);

				vtx2->v.cn[0] = vtx1->v.cn[0] = 0xFF;
				vtx2->v.cn[1] = vtx1->v.cn[1] = (u32)MIN((f64)255.0f, arg2 * 255.0 + tempT2);
				vtx2->v.cn[2] = vtx1->v.cn[2] = MIN(0xFF, tempT2);
			}

			vtx1->v.tc[1] = 0;
			vtx0->v.tc[0] = vtx0->v.tc[1] = vtx3->v.tc[0] = vtx1->v.tc[1];
			vtx2->v.tc[1] = 0x400;
			vtx3->v.tc[1] = vtx2->v.tc[1];
			vtx2->v.tc[0] = vtx1->v.tc[0] = (s16)((f64)arg8 * 128.0 * (f64)arg2);
		}

		gSPTexture(displayListCursor++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
		gDPSetRenderMode(displayListCursor++, G_RM_OPA_SURF, G_RM_OPA_SURF2);
		gDPLoadTextureBlock(displayListCursor++, D_8013D540_14C4F0, G_IM_FMT_IA, G_IM_SIZ_8b, 8, 8, 0, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, 3, 3, G_TX_NOLOD, G_TX_NOLOD);
		gDPSetTextureFilter(displayListCursor++, G_TF_POINT);
		gDPSetCombineMode(displayListCursor++, G_CC_SHADEDECALA, G_CC_SHADEDECALA);
		gSPClearGeometryMode(displayListCursor++, G_CULL_BACK);
		gSPVertex(displayListCursor++, K0_TO_PHYS(vertexCursor - 4), 4, 0);
		gDPPipeSync(displayListCursor++);
		gSP1Quadrangle(displayListCursor++, 0, 1, 2, 3, 0);
		gDPPipeSync(displayListCursor++);
		gDPSetTextureFilter(displayListCursor++, G_TF_BILERP);
	}

	if (arg4 != NULL) {
		vtx3 = vertexCursor++;
		vtx2 = vertexCursor++;
		vtx0 = vertexCursor++;
		vtx1 = vertexCursor++;

		if (arg5 == 2) {
			vtx0->v.ob[0] = vtx3->v.ob[0] = arg0 - 0x12;
			vtx2->v.ob[0] = arg0;
			vtx1->v.ob[0] = vtx2->v.ob[0];

			vtx1->v.ob[1] = arg1 + 9;
			vtx0->v.ob[1] = arg1 + 9;
			vtx2->v.ob[1] = arg1 - 9;
			vtx3->v.ob[1] = arg1 - 9;
		} else {
			vtx0->v.ob[0] = vtx3->v.ob[0] = arg0 - (arg3 != 0 ? 0 : 0x30);
			vtx1->v.ob[0] = vtx2->v.ob[0] = arg0 - (arg3 != 0 ? -0x12 : 0x42);

			vtx1->v.ob[1] = 9;
			vtx0->v.ob[1] = vtx1->v.ob[1];
			vtx2->v.ob[1] = -9;
			vtx3->v.ob[1] = vtx2->v.ob[1];
		}

		vtx2->v.ob[2] = -1;
		vtx0->v.ob[2] = vtx1->v.ob[2] = vtx3->v.ob[2] = vtx2->v.ob[2];

		vtx3->v.tc[0] = (arg6 * 0x30) + 0x600;
		vtx0->v.tc[0] = (arg6 * 0x30) + 0x600;
		vtx1->v.tc[1] = (arg6 * 0x30) + 0x600;
		vtx0->v.tc[1] = (arg6 * 0x30) + 0x600;
		vtx3->v.tc[1] = vtx2->v.tc[1] = vtx1->v.tc[0] = vtx2->v.tc[0] = -arg6 * 0x30;

		vtx0->v.cn[0] = vtx1->v.cn[0] = vtx3->v.cn[0] = vtx2->v.cn[0] = 0xB9;
		tempT2 = 0xFF;
		vtx0->v.cn[2] = vtx1->v.cn[2] = vtx3->v.cn[2] = vtx2->v.cn[2] = vtx0->v.cn[1] = vtx1->v.cn[1] = vtx3->v.cn[1] = vtx2->v.cn[1] = tempT2;

		if ((arg5 == 2) && (arg4 == &D_8025CCC0[0x1F80]) && (D_80158FEC != NULL) && (D_80158FEC->typeIndex == ALIEN_HUMAN)) {
			arg4 = &D_8025F780;
			D_8013D5E0_14C590 = &D_8025F780;
			iconSwap = 1;
		}

		gDPSetRenderMode(displayListCursor++, G_RM_AA_OPA_SURF, G_RM_AA_OPA_SURF2);
		gDPSetTextureFilter(displayListCursor++, G_TF_BILERP);
		gDPSetTexturePersp(displayListCursor++, G_TP_PERSP);
		gSPTexture(displayListCursor++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
		gDPLoadTextureBlock(displayListCursor++, arg4, G_IM_FMT_IA, G_IM_SIZ_8b, 24, 24, 0, G_TX_MIRROR | G_TX_CLAMP, G_TX_MIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
		gDPSetCombineMode(displayListCursor++, G_CC_MODULATEIDECALA, G_CC_MODULATEIDECALA);
		gSPVertex(displayListCursor++, K0_TO_PHYS(vertexCursor - 4), 4, 0);
		gSP2Triangles(displayListCursor++, 0, 1, 2, 0, 3, 1, 2, 0);
		gDPPipeSync(displayListCursor++);
		gDPSetCombineMode(displayListCursor++, G_CC_SHADE, G_CC_SHADE);
		gSPTexture(displayListCursor++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_OFF);
	}

	if (iconSwap != 0) {
		iconSwap = 1;
	}

	gSPPopMatrix(displayListCursor++, G_MTX_MODELVIEW);
}

s16 D_8014F6A0;

// US func_8009D900_AC8B0 (src: GUESS, medium)
// EU func_8009D930_AD410
void ClampStatusBarWidth(s16 *arg0, f32 *arg1, s16 arg2) {
	f32 temp_f0;
	f32 temp_f2;

	temp_f0 = (f32)*arg0 / (f32)arg2;
	temp_f2 = (f32)*arg0;
	if ((f64) temp_f0 > 1.0) {
		*arg0 = (s16) (s32) (temp_f2 / temp_f0);
		*arg1 /= temp_f0;
	}
}

// Draw health, fuel, human-count and context bars.
// US func_8009D96C_AC91C (src: GUESS, high)
// EU func_8009D99C_AD47C
void DrawStatusBars(void)
{
	s16 blinkFrame;
	AlienInstance *selectedAlien;
	u8 vehicleType;
	s16 panelHeight;
	f32 lengthValue;
	s16 buildingMaxHealth;
	s32 value;
	u8 *texture;
	s16 barWidth;
	f32 healthFraction;
	s16 flashTimer;
	s16 blinkPeriod;
	s32 entityId;
	s32 verticalOffset;
	s16 fuel;
	s16 health;
	s16 maxHealth;
	selectedAlien = D_80158FEC;
	guOrtho(&D_8014ED98, 0.0f, (f32) displayWidth, (f32) screenHeight, 0.0f, -1000.0f, 1000.0f, 1.0f);
	gSPClearGeometryMode(displayListCursor++, G_ZBUFFER | G_CULL_BOTH | G_LIGHTING);
	gSPTexture(displayListCursor++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_OFF);
	gDPSetCombineMode(displayListCursor++, G_CC_SHADE, G_CC_SHADE);
	gDPSetRenderMode(displayListCursor++, ((((((0x40 | 0x200) | 0x4000) | 0) | (0 << 30)) | (0 << 26)) | (1 << 22)) | (0 << 18), ((((((0x40 | 0x200) | 0x4000) | 0) | (0 << 28)) | (0 << 24)) | (1 << 20)) | (0 << 16));
	gDPSetCycleType(displayListCursor++, G_CYC_1CYCLE);
	gDPSetTexturePersp(displayListCursor++, G_TP_PERSP);
	gDPSetTextureLUT(displayListCursor++, G_TT_NONE);
	func_800039D0_45D0(0, 0, 0, matrixCursor);
	gSPMatrix(displayListCursor++, ((u32) (matrixCursor++)) & 0x1FFFFFFF, (G_MTX_NOPUSH | G_MTX_LOAD) | G_MTX_MODELVIEW);
	if (D_8014F1F6 != 0)
	{
		D_8014F1F4 += D_8014F1F6;
		if (D_8014F1F4 >= 0x81)
		{
			D_8014F1F4 = 0x80;
			D_8014F1F6 = 0;

		}
		if (D_8014F1F4 < 0)
		{
			D_8014F1F4 = 0;
			D_8014F1F6 = 0;
		}
	}
	if (D_8014F1F8 != 0)
	{
		D_8014F1FA += D_8014F1F8;
		if (D_8014F1FA >= 0x81)
		{
			D_8014F1FA = 0x80;
			D_8014F1F8 = 0;

		}
		if (D_8014F1FA < 0)
		{
			D_8014F1FA = 0;
			D_8014F1F8 = 0;
		}
	}
	D_8014F202 = 0;
	if (gameplayMode != GAMEPLAY_MODE_LEVEL_ENDING)
	{
		if (selectedAlien != 0)
		{
			if (selectedAlien->typeIndex != ALIEN_NULL)
			{

				if (selectedAlien->flags & ALIEN_FLAG_DEAD)
				{
					lengthValue = 0.0f;
				}
				else
				{
					lengthValue = (f32) (((f64) ((f32) selectedAlien->hitPoints)) / 100.0);
				}

				barWidth = (s16) ((((f64) alienTypes[selectedAlien->typeIndex].healthMeterSize) / 100.0) * 50.0);
				ClampStatusBarWidth(&barWidth, &lengthValue, 0xB4);

				healthFraction = ((f32) selectedAlien->hitPoints) / ((f32) alienTypes[selectedAlien->typeIndex].healthMeterSize);
				texture = &D_8025EC40;
				flashTimer = D_8014ED44;
				entityId = (s32) selectedAlien;
				D_8014F202 = 3;
				if (D_80158FF0 != 0)
				{
					D_8014F202 = 4;
				}
			}
		}
		else
		{

			if (currentControllerStates[0].button & BUTTON_R)
			{
				if (D_80158FE4 != 0)
				{

					if ((currentLevel != LEVEL_GREECE) || (D_80158FE4->typeIndex != VEHICLE_GREECE_SAPWORTH_CAMEL_STATIC))
					{
						lengthValue = (f32) (((f64) ((f32) D_80158FE4->hitPoints)) / 500.0);

						barWidth = (s16) ((((f64) vehicleTypes[D_80158FE4->typeIndex].hitPoints) / 500.0) * 50.0);
						ClampStatusBarWidth(&barWidth, &lengthValue, 0xB4);

						healthFraction = ((f32) D_80158FE4->hitPoints) / ((f32) vehicleTypes[D_80158FE4->typeIndex].hitPoints);
						texture = &D_8025EE80;
						flashTimer = D_8014ED4A;
						D_8014F202 = 2;
						entityId = (s32) D_80158FE4;
					}
				}
				else
				if (D_80158FE8 != 0)
				{

					value = D_80158FE8->hitPoints;
					buildingMaxHealth = buildingTypes[D_80158FE8->buildingType].maxHitPoints;
					if (currentLevel == LEVEL_COMET)
					{
						value = (s16)(value / 3);
					}
					lengthValue = (f32) (((f64) ((f32) value)) * 0.0625);
					barWidth = (s16) ((((f64) ((f32) buildingMaxHealth)) * 0.0625) * 50.0);
					ClampStatusBarWidth(&barWidth, &lengthValue, 0xB4);
					healthFraction = ((f32) value) / ((f32) buildingMaxHealth);
					texture = &D_8025F0C0;
					flashTimer = D_8014ED48;
					D_8014F202 = 1;
					entityId = (s32) D_80158FE8;
				}
			}
		}
	}
	if (D_8014F202 == 0)
	{
		flashTimer = 0;
		barWidth = 0;
		entityId = 0;
		healthFraction = 0.0f;
		texture = D_8013D5E0_14C590;
	}
	D_8013D5E0_14C590 = texture;
	func_8009E994_AD944(healthFraction, texture, flashTimer, barWidth, entityId);
	D_8014F203 = D_8014F202;
	if (D_8014F1FA != 0x80)
	{
		blinkPeriod = 5 - (drowningCounter / 200);
		if (currentLevel == LEVEL_COMET)
		{
			verticalOffset = 0;
		}
		else
		{
			verticalOffset = -0x14;
		}
		if ((D_80052B34->hitPoints > 0) && (blinkPeriod != 0))
		{
			blinkFrame = 7 - ((D_80052A8C / ((u32) blinkPeriod)) & 7);
			if (blinkFrame >= 5)
			{
				blinkFrame -= 4;
			}
			if (drowningCounter == 0)
			{
				blinkFrame = 0;
			}
			if ((drowningCounter > 0) && (drowningCounter < 0xC9))
			{
				D_8014ED4C = D_8014ED42;
				func_8009C6CC_AB67C(0x50, (s16) ((screenHeight + verticalOffset) - 0x1E), ((f32) (0xC8 - drowningCounter)) / 200.0f, 0, &D_8025F540, 4, blinkFrame, D_8014ED4C, 0x30);
			}
			else
			{

				if (vehicleInstances[0].hitPoints >= (((s32) vehicleTypes[vehicleInstances[0].typeIndex].hitPoints) >> 2))
				{
					D_8014ED4C = D_8014ED42;
				}
				func_8009C6CC_AB67C(0x50, (s16) ((screenHeight + verticalOffset) - 0x1E), ((f32) vehicleInstances[0].hitPoints) / ((f32) vehicleTypes[vehicleInstances[0].typeIndex].hitPoints), 0, &D_8025F540, 1, blinkFrame, D_8014ED4C, 0x30);
			}
		}
		else
		{
			func_8009C6CC_AB67C(0x50, (s16) ((screenHeight + verticalOffset) - 0x1E), 0.0f, 0, &D_8025F540, 0, 0, 0, 0x30);
		}
		if (currentLevel < LEVEL_COMET)
		{
			if ((D_8014F204 != D_8004816A) && ((((s32)(u8) D_800314C4) - 3) >= D_8004816A))
			{
				D_8014ED52 = 8;
			}
			if (((s32) ((u32)(u8) D_800314C4)) < D_8004816A)
			{
				D_8014F204 = (u8) D_800314C4;
			}
			else
			{
				D_8014F204 = D_8004816A;
			}
			func_8009C6CC_AB67C(0x50, (s16) (screenHeight - 0x1E), ((f32) D_8014F204) / ((f32)(u32)(u8) D_800314C4), 0, &D_8025F780, 3, 0, D_8014ED52, 0x30);
			D_8014F204 = D_8004816A;
			if ((D_80052A8C % 10U) == 0)
			{
				D_8013D5DC_14C58C = IsAnyHarvesterAboutToMutate();
			}
		}
	}
	if (D_8014F1F4 != 0x80)
	{

		if ((vehicleType = D_80052B34->typeIndex) != VEHICLE_ADAM)
		{
			if (transitionRequest != 2)
			{
				ShowVehicleHudPanel();
				vehicleType = D_80052B34->typeIndex;

			}
			fuel = D_80052B34->fuel;
			D_8014F69C = fuel;
			health = D_80052B34->hitPoints;

			maxHealth = (s16) vehicleTypes[vehicleType].hitPoints;
			D_8014F69E = health;
			D_8014F6A0 = maxHealth;
		}
		else
		{
			HideVehicleHudPanel();
			fuel = D_8014F69C;
			health = D_8014F69E;
			maxHealth = D_8014F6A0;
		}
		lengthValue = (f32) (((f64) ((f32) health)) / 1000.0);
		barWidth = (s16) ((((f64) ((f32) maxHealth)) / 1000.0) * 48.0);
		ClampStatusBarWidth(&barWidth, &lengthValue, 0x30);
		if (health >= (maxHealth >> 2))
		{
			D_8014ED4E = D_8014ED46;
		}
		func_8009C6CC_AB67C((s16) (displayWidth - 0x20), (s16) (screenHeight - 0x1E), ((f32) health) / ((f32) maxHealth), 1, &D_8025EE80, 1, 0, D_8014ED4E, barWidth);
		if (D_80052B34->typeIndex != VEHICLE_ALPHA_I)
		{
			func_8009C6CC_AB67C((s16) (displayWidth - 0x20), (s16) (screenHeight - 0x32), (f32) (((f64) ((f32) fuel)) / 20224.0), 1, &D_8025D800, 1, 0, D_8014ED50, 0x30);
		}
	}
	if (D_8014ED42 > 0)
	{
		D_8014ED42--;
	}
	if (D_8014ED46 > 0)
	{
		D_8014ED46--;
	}
	if (D_8014ED44 > 0)
	{
		D_8014ED44--;
	}
	if (D_8014ED4A > 0)
	{
		D_8014ED4A--;
	}
	if (D_8014ED48 > 0)
	{
		D_8014ED48--;
	}
	if (fuel < 0x13C1)
	{
		D_8014ED50 = 8 - (D_80052A8C & 7);
	}
	else
	{
		D_8014ED50 = 0;
	}
	if ((((s32)(u8) D_800314C4) - 3) < D_8004816A)
	{
		D_8014ED52 = 8 - (D_80052A8C & 7);
	}
	else
	{
		D_8014ED52 = 0;
	}
	{

		if (vehicleInstances[0].hitPoints < (((s32) vehicleTypes[vehicleInstances[0].typeIndex].hitPoints) >> 2))
		{
			D_8014ED4C = 8 - (D_80052A8C & 7);
		}
		else
		{
			D_8014ED4C = 0;
		}
	}
	if (health < (maxHealth >> 2))
	{
		D_8014ED4E = 8 - (D_80052A8C & 7);
	}
	else
	{
		D_8014ED4E = 0;
	}
	if (D_8013D5DC_14C58C != 0)
	{
		D_8014ED52 = 8 - (D_80052A8C & 7);
	}
	else
	if (D_8014ED52 > 0)
	{
		D_8014ED52--;
	}
	drawText("%Y%a", 0, 0xFF);
	if ((D_8006C6C6 > 0) && (IsDialogueBoxVisible() == 0))
	{
		if ((D_8006C6C4 - 8) < D_8006C6C6)
		{
			panelHeight = D_8006C6C4 - D_8006C6C6;
		}
		else
		{
			panelHeight = (D_8006C6C6 < 8) ? D_8006C6C6 : 8;
		}
		value = 0x30 - panelHeight * 6;
		gDPSetPrimColor(displayListCursor++, 0, 0, 0x8C, 0x96, 0xF0, 0xAA);
		func_800092B8_9EB8(((displayWidth >> 1) - 0x2A) << 2, (value + 0xAF) << 2, ((displayWidth >> 1) + 0x2C) << 2, (value + 0xD2) << 2, 0);
	}
	gDPPipeSync(displayListCursor++);
	gDPTileSync(displayListCursor++);
	gDPSetRenderMode(displayListCursor++, ((((((0x40 | 0x200) | 0x4000) | 0) | (0 << 30)) | (0 << 26)) | (1 << 22)) | (0 << 18), ((((((0x40 | 0x200) | 0x4000) | 0) | (0 << 28)) | (0 << 24)) | (1 << 20)) | (0 << 16));
}

// drawAlienHealth
void func_8009E994_AD944(f32 arg0, u8 *arg1, s16 arg2, s16 arg3, s32 arg4) {
	static f32 startValue;
	static s16 startLength;
	static s16 reservedHalfword;
	static s16 currentLength;
	static f32 currentValue;
	static s32 entityId;
	static s32 reserved[2];
	static s16 previousLength;
	static f32 previousValue;
	static f32 slide = 1.0f;
	f64 zero;
	s32 state;
	s32 mode;

	if ((arg3 == 0) || (func_80018AA0_196A0() != 0) || (func_8013B8C8_14A878() != 0)) {
		zero = 0.0;

		if (slide > zero) {
			f64 step;
			step = 0.2;
			if (slide < step) {
				slide = zero;
			} else {
				slide = slide - step;
			}
		}

		if (arg1 != 0) {
			arg3 = previousLength;
			arg0 = previousValue;
		} else {
			arg0 = 1.0f;
			arg3 = 1;
		}
	} else {
		state = (u8)D_8014F202;
		if ((state == 4) && (D_80052A8C & 4)) {
			return;
		}

		mode = (u8)D_8014F203;
		if ((state != mode) || (entityId != arg4)) {
			slide = 0.0f;
			if (mode == 0) {
				startValue = 0.0f;
				startLength = 0;
			} else {
				startValue = currentValue;
				startLength = currentLength;
			}
		}

		if (slide < 1.0) {
			f64 step;
			step = 0.2;
			currentValue = ((arg0 - startValue) * slide) + startValue;
			currentLength = startLength + (slide * (arg3 - startLength));
			slide += step;
			zero = 0.0;
		} else {
			slide = 1.0f;
			currentValue = arg0;
			currentLength = arg3;
			zero = 0.0;
		}
	}
	previousValue = arg0;
	previousLength = arg3;

	if (slide >= zero) {
		if (((u8)D_8014F202 != 0) || (!(slide >= 1.0))) {
			func_8009C6CC_AB67C((s16)(((slide * 32.0f) * 2) + -32.0f), 0x8B, arg0, 0, arg1, 2, 0, arg2, arg3);
		}
	}

	entityId = arg4;
}

u8 pauseMenuItemIcons[] = {
	0x00, 0x05, 0x00, 0x02,
	0x00, 0x00, 0x02, 0x00, 0x03, 0x00, 0x00, 0x00,
	0x0F, 0x11, 0x04, 0x00,
	0x14, // PAUSE_ITEM_ANTIALIAS
	0x14, // PAUSE_ITEM_DITHER
	0x14, // PAUSE_ITEM_WIDESCREEN
	0x14, // PAUSE_ITEM_HIRES
	0x14, // PAUSE_ITEM_FPS
	0x14, // PAUSE_ITEM_TERRAIN_DISTANCE
	0x14, // PAUSE_ITEM_INPUT_CURVE
	0x13, // PAUSE_ITEM_PLAYER_MODEL
};
// English menu strings
u32 pauseMenuLabelsEn[15] = { (u32)"Change Weapon",
	(u32)"Use Fuel", (u32)"Unhitch", (u32)"Map", (u32)"Auto", (u32)"Unload", (u32)"Load", (u32)"Exit",
	(u32)"Play", (u32)"Print", (u32)"Save", (u32)"Nowt 2", (u32)"Clue Screen", (u32)"Inventory", (u32)"Quit",
};
// French menu strings
u32 pauseMenuLabelsFr[15] = { (u32)"Change Weapon",
	(u32)"Carburant", (u32)"Unhitch", (u32)"Carte", (u32)"Auto", (u32)"Unload", (u32)"Load", (u32)"Exit",
	(u32)"Jouer", (u32)"Print", (u32)"Save", (u32)"Nowt 2", (u32)"Clue Screen", (u32)"Inventaire", (u32)"Quitter",
};
// German menu strings
u32 pauseMenuLabelsDe[15] = { (u32)"Change Weapon",
	(u32)"Tanken", (u32)"Unhitch", (u32)"Karte", (u32)"Auto", (u32)"Unload", (u32)"Load", (u32)"Exit",
	(u32)"Spielen", (u32)"Print", (u32)"Save", (u32)"Nowt 2", (u32)"Clue Screen", (u32)"Inventar", (u32)"Verlassen",
};

/*
 * The display settings form a vertical column to the right of Map, with Analog Input Curve beside Dithering.
 * The player model is on the other side of the menu, to the left of Play and Use Fuel.
 */
#define PAUSE_SLOT_MAP 5
#define PAUSE_SLOT_ANTIALIAS 9
#define PAUSE_SLOT_DITHER 10
#define PAUSE_SLOT_WIDESCREEN 11
#define PAUSE_SLOT_HIRES 12
#define PAUSE_SLOT_FPS 13
#define PAUSE_SLOT_TERRAIN_DISTANCE 14
#define PAUSE_SLOT_COUNT 17
#define PAUSE_ITEM_ANTIALIAS 0x10
#define PAUSE_ITEM_DITHER 0x11
#define PAUSE_ITEM_WIDESCREEN 0x12
#define PAUSE_ITEM_HIRES 0x13
#define PAUSE_ITEM_FPS 0x14
#define PAUSE_ITEM_TERRAIN_DISTANCE 0x15
#define PAUSE_SLOT_INPUT_CURVE 15
#define PAUSE_ITEM_INPUT_CURVE 0x16
#define PAUSE_SLOT_PLAYER_MODEL 16
#define PAUSE_ITEM_PLAYER_MODEL 0x17
#define PAUSE_SLOT_USE_FUEL 3
#define PAUSE_SLOT_PLAY 4
#define PAUSE_TOGGLE_OFF_ALPHA 0x60

static const char *GetShowFpsLabel(void) {
	if (!showFpsEnabled) {
		return "Show FPS: Off";
	}
	return D_80047720 ? "Show FPS + Graph" : "Show FPS: On";
}

static const char *terrainDistanceLabels[TERRAIN_DISTANCE_SETTING_COUNT] = {
	"Render Distance 1x",
	"Render Distance 2x",
	"Render Distance 3x",
	"Adaptive Render Distance",
};

static void DrawStickInputCurveGraph(void) {
	s32 left = (displayWidth / 2) - 64;
	s32 top = (screenHeight / 2) - 64;
	u32 fillColor;
	s32 i;
	s32 x;
	s32 y;

	gDPPipeSync(displayListCursor++);
	gDPSetCycleType(displayListCursor++, G_CYC_FILL);
	gDPSetRenderMode(displayListCursor++, G_RM_OPA_SURF, G_RM_OPA_SURF2);
	fillColor = GPACK_RGBA5551(8, 12, 20, 1);
	gDPSetFillColor(displayListCursor++, (fillColor << 16) | fillColor);
	gDPFillRectangle(displayListCursor++, left - 8, top - 8, left + 135, top + 135);

	gDPPipeSync(displayListCursor++);
	fillColor = GPACK_RGBA5551(56, 64, 76, 1);
	gDPSetFillColor(displayListCursor++, (fillColor << 16) | fillColor);
	gDPFillRectangle(displayListCursor++, left, top + 63, left + 127, top + 65);
	gDPFillRectangle(displayListCursor++, left + 63, top, left + 65, top + 127);

	gDPPipeSync(displayListCursor++);
	fillColor = GPACK_RGBA5551(112, 112, 112, 1);
	gDPSetFillColor(displayListCursor++, (fillColor << 16) | fillColor);
	for (i = 0; i <= 127; i++) {
		x = left + i;
		y = top + 127 - i;
		gDPFillRectangle(displayListCursor++, x, y, x + 2, y + 2);
	}

	gDPPipeSync(displayListCursor++);
	fillColor = GPACK_RGBA5551(32, 208, 255, 1);
	gDPSetFillColor(displayListCursor++, (fillColor << 16) | fillColor);
	for (i = 0; i <= 127; i++) {
		x = left + i;
		y = top + 127 - ApplyStickInputCurve(i);
		gDPFillRectangle(displayListCursor++, x, y, x + 2, y + 2);
	}

	gDPPipeSync(displayListCursor++);
	gDPSetCycleType(displayListCursor++, G_CYC_1CYCLE);
	gDPSetRenderMode(displayListCursor++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
	gDPPipeSync(displayListCursor++);
}

static const char *GetPlayerModelLabel(void) {
	return (displaySettings & DISPLAY_SETTING_DAISY) ? "Player Model Daisy" : "Player Model Adam";
}

/*
 * Each new D-pad press moves the pause menu's selection like a push of the analog stick, which is replaced for this frame.
 * It doesn't need the stick to have been centered first. The controllers are copied again at the start of the next frame.
 */
static void ApplyPauseMenuDpad(void) {
	u16 pressed = currentControllerStates[0].button & ~previousControllerButtonStates[0];
	s32 x = 0;
	s32 y = 0;

	if (pressed & BUTTON_D_UP) {
		y = 80;
	} else if (pressed & BUTTON_D_DOWN) {
		y = -80;
	} else if (pressed & BUTTON_D_LEFT) {
		x = -80;
	} else if (pressed & BUTTON_D_RIGHT) {
		x = 80;
	} else {
		return;
	}
	currentControllerStates[0].stick_x = x;
	D_8004758B = y; /* currentControllerStates[0].stick_y, by the name that the menu reads it with */
	D_8014F1E0 = 1;
}

/* Blank menu label, also used by AE0E0.c. */
const char D_801426B8_151668[] = " ";

/* Formerly AE0E0.c (0xAE0E0): the original file continues here. */
// US func_8009F130_AE0E0
void UpdateAndDrawPauseMenu(void) {
	static SignedWord selectedIndex = { 4 };
	static s32 pendingSelection;
	static s32 stickCurveEditor;
	static s32 stickCurveReady = 1;
	s16 alpha;
	u8 menuVals[PAUSE_SLOT_COUNT];
	u8 iconAlpha;
	s16 pad;
	s16 x;
	s16 y;
	s32 i;
	s32 icon;
	s32 selected;
	s32 stickX;
	s32 stickY;
	s32 oldSelectedIndex;
	register s16 *stickReady;

	gDPSetTextureLUT(displayListCursor++, G_TT_RGBA16);
	gDPSetTexturePersp(displayListCursor++, G_TP_NONE);
	gDPLoadTLUT_pal256(displayListCursor++, (u32) D_80260500);
	gDPPipeSync(displayListCursor++);
	gDPSetCombineMode(displayListCursor++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
	gDPSetRenderMode(displayListCursor++, G_RM_XLU_SURF, G_RM_XLU_SURF2);

	i = PAUSE_SLOT_COUNT;
	while (i--) {
		menuVals[i] = 0xF;
	}

	if (pauseMenuShownItem == -1) {
		selectedIndex.word = 4;
	}

	if (pauseMenuQuitConfirm != 0) {
		menuVals[1] = 8;
		menuVals[4] = 0xE;
	} else {
		menuVals[1] = 0xE;
		menuVals[4] = 8;
		if (D_80052ACA != GAME_PHASE_BOSS) {
			menuVals[5] = 3;
			menuVals[PAUSE_SLOT_ANTIALIAS] = PAUSE_ITEM_ANTIALIAS;
			menuVals[PAUSE_SLOT_DITHER] = PAUSE_ITEM_DITHER;
			menuVals[PAUSE_SLOT_WIDESCREEN] = PAUSE_ITEM_WIDESCREEN;
			menuVals[PAUSE_SLOT_FPS] = PAUSE_ITEM_FPS;
			if (IsHiresAvailable()) {
				menuVals[PAUSE_SLOT_HIRES] = PAUSE_ITEM_HIRES;
			}
			if (osMemSize >= 0x800000) {
				menuVals[PAUSE_SLOT_TERRAIN_DISTANCE] = PAUSE_ITEM_TERRAIN_DISTANCE;
			}
			menuVals[PAUSE_SLOT_INPUT_CURVE] = PAUSE_ITEM_INPUT_CURVE;
			menuVals[PAUSE_SLOT_PLAYER_MODEL] = PAUSE_ITEM_PLAYER_MODEL;
			if (currentLevel != LEVEL_COMET) {
				menuVals[7] = 0xD;
				if ((D_80052B34->typeIndex != VEHICLE_ADAM) && (weaponSlots[0] == 1)) {
					menuVals[3] = 1;
				}
			}
		}
	}

	if (stickCurveEditor) {
		s32 adjustment = GetStickInputCurve();
		s32 stickX = currentControllerStates[0].stick_x;
		s32 moved = 0;

		if ((isButtonNewlyPressed(0, BUTTON_A) != 0) ||
			(isButtonNewlyPressed(0, BUTTON_B) != 0) ||
			(isButtonNewlyPressed(0, BUTTON_START) != 0)) {
			stickCurveEditor = 0;
			stickCurveReady = 1;
			PlaySound2D(0xC6);
		} else {
			if (stickX > -0x14 && stickX < 0x15) {
				stickCurveReady = 1;
			}
			if ((isButtonNewlyPressed(0, BUTTON_D_LEFT) != 0) ||
				((stickX < -0x1E) && stickCurveReady)) {
				adjustment--;
				moved = 1;
			} else if ((isButtonNewlyPressed(0, BUTTON_D_RIGHT) != 0) ||
					   ((stickX >= 0x1F) && stickCurveReady)) {
				adjustment++;
				moved = 1;
			}
			if (moved) {
				if (adjustment > 3) {
					adjustment = 3;
				} else if (adjustment < -3) {
					adjustment = -3;
				}
				stickCurveReady = 0;
				if (adjustment != GetStickInputCurve()) {
					SetStickInputCurve(adjustment);
					PlaySound2D(0xC6);
				}
			}
		}

		gDPSetAlphaCompare(displayListCursor++, G_AC_NONE);
		DrawStickInputCurveGraph();
		return;
	}

	ApplyPauseMenuDpad();
	stickX = currentControllerStates[0].stick_x;
	{
		s32 x;

		if (stickX >= 0) {
			x = stickX;
		} else {
			x = -stickX;
		}

		if (x < 0x14) {
			stickY = D_8004758B;
			if (stickY >= 0) {
				selected = stickY;
			} else {
				selected = -stickY;
			}
			if (selected < 0x14) {
				stickReady = (s16 *)(s32)&D_8014F1E0_Set; if (stickReady) {}
				*stickReady = 1; if (stickY) {}
			}
		}
	}

	if (D_8014F1E0 == 1) {
		if ((stickX < -0x1E) &&
			((selectedIndex.word >= PAUSE_SLOT_ANTIALIAS && selectedIndex.word <= PAUSE_SLOT_TERRAIN_DISTANCE) ||
			 (selectedIndex.word == PAUSE_SLOT_INPUT_CURVE))) {
			selectedIndex.word = (selectedIndex.word == PAUSE_SLOT_INPUT_CURVE) ? PAUSE_SLOT_DITHER : PAUSE_SLOT_MAP;
			D_8014F1E0 = 0;
			PlaySound2D(0xC7);
			stickX = 0;
		} else if ((stickX >= 0x1F) && (D_8013D738_14C6E8[0] == 0) &&
				   (((selectedIndex.word == PAUSE_SLOT_MAP) && (menuVals[PAUSE_SLOT_DITHER] != 0xF)) ||
					((selectedIndex.word == PAUSE_SLOT_DITHER) && (menuVals[PAUSE_SLOT_INPUT_CURVE] != 0xF)))) {
			selectedIndex.word = (selectedIndex.word == PAUSE_SLOT_MAP) ? PAUSE_SLOT_DITHER : PAUSE_SLOT_INPUT_CURVE;
			D_8014F1E0 = 0;
			PlaySound2D(0xC7);
			stickX = 0;
		} else if ((stickX < -0x1E) && (menuVals[PAUSE_SLOT_PLAYER_MODEL] != 0xF) &&
				   ((selectedIndex.word == PAUSE_SLOT_USE_FUEL) ||
					((selectedIndex.word == PAUSE_SLOT_PLAY) && (menuVals[PAUSE_SLOT_USE_FUEL] == 0xF)))) {
			selectedIndex.word = PAUSE_SLOT_PLAYER_MODEL;
			D_8014F1E0 = 0;
			PlaySound2D(0xC7);
			stickX = 0;
		} else if ((stickX >= 0x1F) && (selectedIndex.word == PAUSE_SLOT_PLAYER_MODEL)) {
			selectedIndex.word = (menuVals[PAUSE_SLOT_USE_FUEL] != 0xF) ? PAUSE_SLOT_USE_FUEL : PAUSE_SLOT_PLAY;
			D_8014F1E0 = 0;
			PlaySound2D(0xC7);
			stickX = 0;
		}

		if ((stickX < -0x1E) && (selectedIndex.word >= 4) && (selectedIndex.word < PAUSE_SLOT_ANTIALIAS) && (menuVals[selectedIndex.word - 1] != 0xF)) {
			selectedIndex.word--;
			D_8014F1E0 = 0;
			PlaySound2D(0xC7);
			stickX = currentControllerStates[0].stick_x;
		}

		if ((stickX >= 0x1F) && (selectedIndex.word < 5) && (menuVals[selectedIndex.word + 1] != 0xF) && (D_8013D738_14C6E8[0] == 0)) {
			selectedIndex.word++;
			D_8014F1E0 = 0;
			PlaySound2D(0xC7);
		}
		stickY = D_8004758B;
		if ((stickY >= 0x1F) && (selectedIndex.word >= 2) && (selectedIndex.word < PAUSE_SLOT_ANTIALIAS) && (menuVals[selectedIndex.word - 3] != 0xF)) {
			selectedIndex.word -= 3;
			D_8014F1E0 = 0;
			PlaySound2D(0xC7);
			stickY = D_8004758B;
		}

		if ((stickY < -0x1E) && (selectedIndex.word < 7) && (menuVals[selectedIndex.word + 3] != 0xF)) {
			selectedIndex.word += 3;
			D_8014F1E0 = 0;
			PlaySound2D(0xC7);
		}

		if (D_8014F1E0 == 1) {
			oldSelectedIndex = selectedIndex.word;
			if ((stickY >= 0x1F) && (selectedIndex.word == PAUSE_SLOT_ANTIALIAS)) {
				selectedIndex.word = PAUSE_SLOT_FPS;
			} else if ((stickY < -0x1E) && (selectedIndex.word == PAUSE_SLOT_FPS)) {
				selectedIndex.word = PAUSE_SLOT_ANTIALIAS;
			} else if ((stickY >= 0x1F) && (selectedIndex.word == PAUSE_SLOT_DITHER)) {
				selectedIndex.word = PAUSE_SLOT_ANTIALIAS;
			} else if ((stickY < -0x1E) && (selectedIndex.word == PAUSE_SLOT_ANTIALIAS)) {
				selectedIndex.word = PAUSE_SLOT_DITHER;
			} else if ((stickY >= 0x1F) && (selectedIndex.word == PAUSE_SLOT_WIDESCREEN)) {
				selectedIndex.word = PAUSE_SLOT_DITHER;
			} else if ((stickY < -0x1E) && (selectedIndex.word == PAUSE_SLOT_DITHER)) {
				selectedIndex.word = PAUSE_SLOT_WIDESCREEN;
			} else if ((stickY >= 0x1F) && (selectedIndex.word == PAUSE_SLOT_TERRAIN_DISTANCE)) {
				selectedIndex.word = PAUSE_SLOT_WIDESCREEN;
			} else if ((stickY < -0x1E) && (selectedIndex.word == PAUSE_SLOT_WIDESCREEN) &&
					   (menuVals[PAUSE_SLOT_TERRAIN_DISTANCE] != 0xF)) {
				selectedIndex.word = PAUSE_SLOT_TERRAIN_DISTANCE;
			} else if ((stickY >= 0x1F) && (selectedIndex.word == PAUSE_SLOT_HIRES)) {
				selectedIndex.word = (menuVals[PAUSE_SLOT_TERRAIN_DISTANCE] != 0xF) ?
					PAUSE_SLOT_TERRAIN_DISTANCE : PAUSE_SLOT_WIDESCREEN;
			} else if ((stickY < -0x1E) && (selectedIndex.word == PAUSE_SLOT_TERRAIN_DISTANCE) &&
					   (menuVals[PAUSE_SLOT_HIRES] != 0xF)) {
				selectedIndex.word = PAUSE_SLOT_HIRES;
			} else if ((stickY < -0x1E) && (selectedIndex.word == PAUSE_SLOT_WIDESCREEN) &&
					   (menuVals[PAUSE_SLOT_TERRAIN_DISTANCE] == 0xF) &&
					   (menuVals[PAUSE_SLOT_HIRES] != 0xF)) {
				selectedIndex.word = PAUSE_SLOT_HIRES;
			}

			if (selectedIndex.word != oldSelectedIndex) {
				D_8014F1E0 = 0;
				PlaySound2D(0xC7);
			}
		}
	}

	alpha = pauseMenuAlpha;
	selected = menuVals[selectedIndex.word];
	if ((alpha != 0xFF) || (D_80052AD0 == 0)) {
		pauseMenuShownItem = -1;
		SetPauseMenuLabel(D_801426B8_151668);
		alpha = (pauseMenuAlpha_Write = pauseMenuAlpha - 0x20);
	} else {
		if ((pauseMenuShownItem != (selected | 0)) && (selected >= PAUSE_ITEM_ANTIALIAS)) {
			pauseMenuShownItem = selected;
			SetPauseMenuLabel((u8 *) ((selected == PAUSE_ITEM_TERRAIN_DISTANCE) ?
							  terrainDistanceLabels[GetTerrainDistanceSetting()] :
							  (selected == PAUSE_ITEM_PLAYER_MODEL) ? GetPlayerModelLabel() :
							  (selected == PAUSE_ITEM_INPUT_CURVE) ? "Analog Input Curve" :
							  (selected == PAUSE_ITEM_FPS) ? GetShowFpsLabel() :
									  (selected == PAUSE_ITEM_HIRES) ? GetResolutionLabel() :
									  (selected == PAUSE_ITEM_WIDESCREEN) ? "Widescreen" :
									  (selected == PAUSE_ITEM_DITHER) ? "Dithering" : "Anti-aliasing"));
			alpha = pauseMenuAlpha;
		} else if (pauseMenuShownItem != (selected | 0)) {
			pauseMenuShownItem = selected;
			switch (languageIndex) {
			case 0:
			default:
				SetPauseMenuLabel((u8 *) pauseMenuLabelsEn[pauseMenuShownItem_Text0]); alpha = pauseMenuAlpha;
				break;
			case 2:
				SetPauseMenuLabel((u8 *) pauseMenuLabelsDe[pauseMenuShownItem_Text2]); alpha = pauseMenuAlpha_Text2;
				break;
			case 1:
				SetPauseMenuLabel((u8 *) pauseMenuLabelsFr[pauseMenuShownItem_Text1]); alpha = pauseMenuAlpha;
				break;
			}
		}
		pendingSelection = -1;
	}

	if (pendingSelection != -1) {
		selectedIndex.word = pendingSelection;
	}

	if (alpha < 0xFF) {
		gDPSetAlphaCompare(displayListCursor++, G_AC_DITHER);
	} else {
		gDPSetAlphaCompare(displayListCursor++, G_AC_NONE);
	}

	i = PAUSE_SLOT_COUNT - 1;
	do {
		u8 item = menuVals[i];

		if (item != 0xF) {
			if (i >= PAUSE_SLOT_ANTIALIAS) {
				x = (s16) ((((i == PAUSE_SLOT_PLAYER_MODEL) ? -1 : (i == PAUSE_SLOT_INPUT_CURVE) ? 4 : 3) * 32) +
				           (displayWidth / 2) - 0x2C);
			} else {
				x = (s16) ((((i % 3) << 5) + (displayWidth / 2)) - 0x2C);
			}
			icon = pauseMenuItemIcons[item];

			iconAlpha = pauseMenuAlpha;
			if (((item == PAUSE_ITEM_ANTIALIAS) && (displaySettings & DISPLAY_SETTING_ANTIALIAS_OFF)) ||
				((item == PAUSE_ITEM_DITHER) && (displaySettings & DISPLAY_SETTING_DITHER_OFF)) ||
				((item == PAUSE_ITEM_WIDESCREEN) && !widescreenEnabled) || /* lit while hi-res forces it on */
				((item == PAUSE_ITEM_HIRES) && !(displaySettings & DISPLAY_SETTING_HIRES)) ||
				((item == PAUSE_ITEM_TERRAIN_DISTANCE) && GetTerrainDistanceSetting() == 0) ||
				((item == PAUSE_ITEM_FPS) && !showFpsEnabled)) {
				iconAlpha = (iconAlpha * PAUSE_TOGGLE_OFF_ALPHA) / 0xFF;
			}

			if (i == selectedIndex.word) {
				gDPSetPrimColor(displayListCursor++, 1, 0, 0xB9, 0xFF, 0xFF, iconAlpha);

				if (selectedIndex.word != D_8014EDDE) {
					D_8014EDDE = selectedIndex.word;
				}
			} else {
				gDPSetPrimColor(displayListCursor++, 1, 0, 0x5C, 0x7F, 0x7F, iconAlpha);
			}

			gDPLoadTextureBlock(displayListCursor++, K0_TO_PHYS(&D_8025CCC0[icon * 0x240]), G_IM_FMT_CI, G_IM_SIZ_8b, 24, 24, 0, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);

			if (i >= PAUSE_SLOT_ANTIALIAS) {
				switch (item) {
				case PAUSE_ITEM_FPS:
					y = 34;
					break;
				case PAUSE_ITEM_ANTIALIAS:
					y = 60;
					break;
				case PAUSE_ITEM_DITHER:
				case PAUSE_ITEM_INPUT_CURVE:
				case PAUSE_ITEM_PLAYER_MODEL:
					y = 86;
					break;
				case PAUSE_ITEM_WIDESCREEN:
					y = 112;
					break;
				case PAUSE_ITEM_TERRAIN_DISTANCE:
					y = 138;
					break;
				default:
					y = 164;
					break;
				}
			} else {
				y = ((i / 3) * 0x1E) + 0x38;
			}
			gSPTextureRectangle(displayListCursor++, x << 2, y << 2, (x + 0x18) << 2, (y + 0x18) << 2, G_TX_RENDERTILE, 0, 0, 0x0400, 0x0400);
		}
	} while (i--);

	if ((selectedIndex.word >= PAUSE_SLOT_ANTIALIAS) && (isButtonNewlyPressed(0, BUTTON_A) != 0) && (pauseMenuAlpha == 0xFF)) {
		if (selectedIndex.word == PAUSE_SLOT_INPUT_CURVE) {
			stickCurveEditor = 1;
			SetPauseMenuLabel((u8 *)"Analog Input Curve");
		} else if (selectedIndex.word == PAUSE_SLOT_PLAYER_MODEL) {
			ToggleDisplaySetting(DISPLAY_SETTING_DAISY);
			SetPauseMenuLabel((u8 *)GetPlayerModelLabel());
		} else if (selectedIndex.word == PAUSE_SLOT_TERRAIN_DISTANCE) {
			CycleTerrainDistance();
			SetPauseMenuLabel((u8 *) terrainDistanceLabels[GetTerrainDistanceSetting()]);
		} else if (selectedIndex.word == PAUSE_SLOT_FPS) {
			if (!showFpsEnabled) {
				showFpsEnabled = 1;
				D_80047720 = 0;
			} else if (!D_80047720) {
				D_80047720 = 1;
			} else {
				showFpsEnabled = 0;
				D_80047720 = 0;
			}
			SetPauseMenuLabel((u8 *)GetShowFpsLabel());
		} else if (selectedIndex.word == PAUSE_SLOT_HIRES) {
			CycleResolution();
			SetPauseMenuLabel((u8 *)GetResolutionLabel());
		} else if (selectedIndex.word == PAUSE_SLOT_WIDESCREEN) {
			// Hi-res mode forces widescreen on; the saved choice is kept for when hi-res is off.
			if (!GetHiresSetting()) {
				ToggleDisplaySetting(DISPLAY_SETTING_WIDESCREEN);
			}
		} else if (selectedIndex.word == PAUSE_SLOT_DITHER) {
			ToggleDisplaySetting(DISPLAY_SETTING_DITHER_OFF);
		} else {
			ToggleDisplaySetting(DISPLAY_SETTING_ANTIALIAS_OFF);
		}
		PlaySound2D(0xC6);
		gDPPipeSync(displayListCursor++);
		return;
	}

	if ((isButtonNewlyPressed(0, 0x9000) != 0) && (pauseMenuAlpha == 0xFF)) {
		if (pauseMenuQuitConfirm == 0) {
			PlaySound2D(0xC6);
		}

		if (menuVals[selectedIndex.word] == 0xE) {
			if (pauseMenuQuitConfirm == 0) {
				pauseMenuQuitConfirm = 1;
				return;
			}
			func_80006DAC_79AC(0, 1);
		}

		if (selectedIndex.word == 3) {
			D_80052B34->fuel = (s16) (vehicleTypes[D_80052B34->typeIndex].maxFuel << 8);
			func_800FD410_10C3C0(&vehicleTypes[D_80052B34->typeIndex]);
			func_801392FC_1482AC(1);
		}

		if (selectedIndex.word != 3) {
			selected = menuVals[selectedIndex.word];
			if ((selected != 0xF) && (selected != 8) && (selected < PAUSE_ITEM_ANTIALIAS)) {
				D_80050AD4 = selected;
			}
		}

		D_801591AC = D_801591B0;
		gameplayMode = D_80052AE0;
		D_80052B34->facing = D_801591D4;
		pauseMenuAlpha_Write = pauseMenuAlpha - 1;
		pendingSelection = selectedIndex.word;
	}

	if ((D_80159320 & 0x08000000) != 0) {
		func_80006DAC_79AC(0x190, 1);
		D_800476A0 = 3;
	}

	if (pauseMenuAlpha < 0x21) {
		selectedIndex.word = 4;
	}

	gDPPipeSync(displayListCursor++);
}

s32 pauseMenuShownItem = 0;
s16 D_8013D738_14C6E8[6] = { 0, 0, 0, 0, 0, 0 };
Unk80052B40 D_8013D744_14C6F4 = { 0, 0, 0 };
Unk80052B40 D_8013D74C_14C6FC = { 0, 0, 0 };

void func_8009FB58_AEB08(void) {
	AlienInstance *alien;
	VehicleInstance *player;
	s32 value;
	s32 pad1;
	s32 gapA;
	s32 gapB;
	s16 *scannerValues;
	u32 mapTexture;
	s32 reserved[1];

	if ((void *)reserved != &D_8014EDDC) {}
	gSPTexture(displayListCursor++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
	gDPSetTextureLUT(displayListCursor++, G_TT_RGBA16);
	gDPSetRenderMode(displayListCursor++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
	gDPSetCombineMode(displayListCursor++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);

	mapTexture = K0_TO_PHYS(D_5032190);
	gDPLoadTextureBlock_4b(displayListCursor++, mapTexture, G_IM_FMT_CI, 32, 32, 0, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
	gDPSetPrimColor(displayListCursor++, 0xFF, 0xFF, D_80052A8C * 12, D_80052A8C * 12, 0, 0xFF);

	gDPLoadTLUT_pal16(displayListCursor++, 0, (u32)D_5032390);
	gDPSetTexturePersp(displayListCursor++, G_TP_PERSP);
	gDPPipeSync(displayListCursor++);

	if (gzip_data_0000 != 0) {
		s32 centerX;
		s32 centerZ;

		centerX = (wayPointX << 8) + 0x80;
		player = D_80052B34;
		centerZ = (wayPointZ << 8) + 0x80;
		if ((player->positionX >= centerX - 0x200) && (player->positionX <= centerX + 0x200) &&
			(player->positionZ >= centerZ - 0x200) && (player->positionZ <= centerZ + 0x200)) {
			gzip_data_0000 = 0;
		} else {
			func_8009C1D8_AB188(centerX, centerZ, 1);
		}
	}

	scannerValues = D_8014D188;
	{
		s32 i;
		for (i = 0; i < 0x18; i++, scannerValues++) {
			if (scannerValues != &D_8014ED50) {}
			if (scannerValues != &D_8014ED50) {}
			if (scannerValues != &D_8014ED50) {}
			if (i == 0) {}
			if (i == 0) {}
			if (i == 0) {}
			if (*scannerValues > 0) {
				func_80076208_851B8(i);
			}
		}
	}

	gDPSetTexturePersp(displayListCursor++, G_TP_PERSP);

	if (D_8014ED04 != 0x186A0) {

		gDPSetPrimColor(displayListCursor++, 0xFF, 0xFF, D_80052A8C * 20, 0, D_80052A8C * 20, 0xFF);

		func_8009C1D8_AB188(((SignedWord *)&D_8014ED04)->halves.low, ((SignedWord *)&D_8014ED08)->halves.low, 1);

		value = func_800F9C40_108BF0(D_80052B34->positionX - D_8014ED04);
		if ((u32)(func_800F9C40_108BF0(D_80052B34->positionZ - D_8014ED08) + value) < 0x190000U) {
			D_8014ED04 = 0x186A0;
		}
	}

	D_8014F1E4 = (f32)(D_8014F1E4 + ((D_8014F1EC - D_8014F1E4) / 5.0));
	D_8014F1E8 = (f32)(D_8014F1E8 + ((D_8014F1F0 - D_8014F1E8) / 5.0));

	D_80052B40.unk0 = (s16)D_8014F1E4;
	D_80052B40.unk2 = (s16)D_8014F1E8;
	D_80052B40.unk4 = -1;

	D_80052B48.unk0 = 0;
	D_80052B48.unk2Unsigned = 0xF000;
	D_80052B48.unk4 = 0;

	gDPSetPrimColor(displayListCursor++, 255, 255, 0xFF, 0xFF, 0xFF, 0xFF);

	func_800039D0_45D0(&D_80052B40, &D_80052B48, &D_8013D588_14C538, matrixCursor);

	gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_PUSH | G_MTX_LOAD | G_MTX_MODELVIEW);

	gSPVertex(displayListCursor++, K0_TO_PHYS(&D_8013D5E8_14C598), 4, 0);
	gSP1Triangle(displayListCursor++, 1, 0, 2, 0);
	gSP1Triangle(displayListCursor++, 1, 2, 3, 0);
	gSPPopMatrix(displayListCursor++, G_MTX_MODELVIEW);
	gDPPipeSync(displayListCursor++);
	gDPSetCombineMode(displayListCursor++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
	gDPLoadTextureBlock_4b(displayListCursor++, mapTexture, G_IM_FMT_CI, 32, 32, 0, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
	gDPLoadTLUT_pal16(displayListCursor++, 0, (u32)D_5032390);

	{
		s32 word;
		u32 used;

		/* Only allocated slots hold an alien. Visit them from the highest. */
		for (word = ARRAY_COUNT(alienSlotUsed) - 1; word >= 0; word--) {
			used = alienSlotUsed[word];
			for (alien = &alienInstances[word * 32 + 31]; used != 0; used <<= 1, alien--) {
				if ((s32)used >= 0 || alien->typeIndex != ALIEN_DRONE_KING || (alien->flags & ALIEN_FLAG_DEAD)) {
					continue;
				}
				value = func_800F9C40_108BF0((D_80052B34->positionX - alien->positionX) >> 2);
				if (func_800F9C40_108BF0((D_80052B34->positionZ - alien->positionZ) >> 2) + value >= 0xC351) {
					gDPSetPrimColor(displayListCursor++, 0, 0, 0xFF, 0, 0, ((D_80052A8C & 0xFFFF) * 0x10) & 0xFF & 0xFF & 0xFF & 0xFF);

					func_8009C1D8_AB188(alien->positionX, alien->positionZ, 1);
				}
			}
		}
	}
}

/*
 * Show FPS pause menu option: frames drawn per second, measured on the CPU counter over roughly one second windows,
 * drawn in the top left with the dialogue font.
 */
#define FPS_COUNTER_HZ 46875000U /* OS_CPU_COUNTER, as u32 */
#define FPS_X 24
#define FPS_Y 14

static s32 DrawFpsGlyph(s32 x, s32 c) {
	s32 glyph = c + 0x130;

	if (c != ' ') {
		s32 y = FPS_Y + D_80031720_32320[glyph * 2];

		gDPLoadTextureBlock_4b(displayListCursor++, &D_801F1210[glyph * 128], G_IM_FMT_CI, 16, 16, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
		gDPSetPrimColor(displayListCursor++, 0, 0, 0, 0, 0, 0xC0);
		gSPTextureRectangle(displayListCursor++, (x + 1) << 2, (y + 1) << 2, (x + 17) << 2, (y + 17) << 2, G_TX_RENDERTILE, 0, 0, 0x0400, 0x0400);
		gDPPipeSync(displayListCursor++);
		gDPSetPrimColor(displayListCursor++, 0, 0, 0xFF, 0xFF, 0x60, 0xFF);
		gSPTextureRectangle(displayListCursor++, x << 2, y << 2, (x + 16) << 2, (y + 16) << 2, G_TX_RENDERTILE, 0, 0, 0x0400, 0x0400);
		gDPPipeSync(displayListCursor++);
	}
	return x + D_80031720_32320[glyph * 2 + 1];
}

void DrawFpsCounter(void) {
	static u32 windowStart;
	static s32 windowFrames = -1;
	static s32 fps;
	u32 now = osGetCount();
	u32 elapsed;
	char digits[4];
	s32 count;
	s32 value;
	s32 x;

	if (!showFpsEnabled) {
		windowFrames = -1;
		fps = 0;
		return;
	}

	elapsed = now - windowStart;
	if ((windowFrames < 0) || (elapsed >= FPS_COUNTER_HZ * 2)) {
		// Just switched on, or this HUD wasn't drawn for a while: start a fresh window.
		windowStart = now;
		windowFrames = 0;
	} else {
		windowFrames++;
		if (elapsed >= FPS_COUNTER_HZ) {
			u32 hundredths = elapsed / (FPS_COUNTER_HZ / 100);

			fps = (windowFrames * 100 + hundredths / 2) / hundredths;
			windowStart = now;
			windowFrames = 0;
		}
	}

	if (fps <= 0) {
		return; // No full window measured yet.
	}

	value = (fps > 999) ? 999 : fps;
	count = 0;
	do {
		digits[count++] = '0' + (value % 10);
		value /= 10;
	} while (value != 0);

	gDPPipeSync(displayListCursor++);
	gDPSetAlphaCompare(displayListCursor++, G_AC_NONE);
	gDPSetRenderMode(displayListCursor++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
	gDPSetTextureFilter(displayListCursor++, G_TF_BILERP);
	gDPSetTexturePersp(displayListCursor++, G_TP_NONE);
	gSPTexture(displayListCursor++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
	gDPSetCombineMode(displayListCursor++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
	gDPSetTextureLUT(displayListCursor++, G_TT_IA16);
	gDPLoadTLUT_pal16(displayListCursor++, 0, D_801FEA10);
	gDPTileSync(displayListCursor++);

	x = FPS_X;
	while (count--) {
		x = DrawFpsGlyph(x, digits[count]);
	}

	gDPSetTextureLUT(displayListCursor++, G_TT_NONE);
	gSPTexture(displayListCursor++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_OFF);
	gDPSetRenderMode(displayListCursor++, G_RM_AA_OPA_SURF, G_RM_AA_OPA_SURF2);
	gDPSetCombineMode(displayListCursor++, G_CC_SHADE, G_CC_SHADE);
	gDPPipeSync(displayListCursor++);
}

// US func_800A03FC_AF3AC
void DisplayScanner(void) {
	static u16 D_8013D754_14C704 = 0;
	VehicleInstance *firstPlayer;
	s16 mapX;
	Unk80052B40 sp170;
	s16 temp;
	Unk80052B40 sp168;
	s16 tempMatrixColor;
	Unk80052B40 sp160;
	u8 typeIndex;
	AlienInstance *alien;
	VehicleInstance *vehicle;
	VehicleInstance *player;
	s16 mapZ;
	s16 i;

	sp168 = D_8013D744_14C6F4;
	sp160 = D_8013D74C_14C6FC;
	temp = (++D_8013D754_14C704 % 8) / 2;
	sp170.unk0 = displayWidth - 0x2C;
	sp170.unk2 = 0x2C;
	sp170.unk4 = -1;

	if (cullDisabled != 3) {
		if (gameplayMode == GAMEPLAY_MODE_END_OF_LEVEL) {
			HideHudPanels();
		} else if ((func_80017B78_18778() != 1) && (func_80018A58_19658() == 0) && (transitionRequest != 2) && (D_80052AD0 != 0)) {
			ShowHudPanels();
		}

		D_8013D590_14C540.colors[1] = (((temp * 8) + 0x19) << 8 & 0xF800) | ((((temp * 0x19) + 0x64) << 3) & 0x7C0) | (((temp * 2 + 0xA) >> 2) & 0x3E) | 1;
		D_8013D590_14C540.colors[3] = (((temp * 4) + 0xC) << 8 & 0xF800) | ((((temp * 0xC) + 0x32) << 3) & 0x7C0) | (((temp + 5) >> 2) & 0x3E) | 1;

		bzero(D_8014EDE0.words, 256 * sizeof(u32));

		i = 0;
		while (i < 0xFF) {
			alien = &alienInstances[i];
			/* A free slot's typeIndex is ALIEN_NULL, which fails the test, so it is not loaded. */
			typeIndex = ALIEN_SLOT_USED(i) ? alien->typeIndex : ALIEN_NULL;

			if ((typeIndex >= ALIEN_FIRST_COMBAT_TYPE) || ((typeIndex == ALIEN_HUMAN) && ((alien->unk24 == 1) || (alien->unk24 == 0xF) || (alien->unk24 == 0x10)))) {
				firstPlayer = D_80052B34;
				mapX = alien->positionX;
				mapZ = alien->positionZ;
				mapX -= firstPlayer->positionX;
				mapZ -= firstPlayer->positionZ;
				mapX = (mapX + 0x1000) >> 8;
				mapZ = (mapZ + 0x1000) >> 8;

				if (func_8009BC48_AABF8(mapX, mapZ, 1) != 0) {
					if ((alien->typeIndex & 0xFF & 0xFF & 0xFF & 0xFF) == ALIEN_HUMAN) {
						if (func_800038E0_44E0() < 0x64) {
							PlaySound2D(0xF3);
						}
					} else {
						OnAlienSpottedMusic((alien->typeIndex & 0xFF & 0xFF & 0xFF & 0xFF));
					}
				} else if (D_80052ACA == GAME_PHASE_BOSS) {
					OnAlienSpottedMusic((alien->typeIndex & 0xFF & 0xFF & 0xFF & 0xFF));
				}

				/* Marker arms extend one pixel beyond their center. */
				if (!(alien->flags & ALIEN_FLAG_DEAD) && alien->typeIndex != ALIEN_HUMAN &&
				    (u32)(mapX + 1) < 34 && (u32)(mapZ + 1) < 34) {
					SetScannerPixel(mapX, mapZ, 2);
					SetScannerPixel(mapX, mapZ - 1, 4);
					SetScannerPixel(mapX - 1, mapZ, 4);
					SetScannerPixel(mapX + 1, mapZ, 4);
					SetScannerPixel(mapX, mapZ + 1, 4);
				}
			}

			i = i + 1;
		}

		i = 0;
		while (i < D_80158FD8) {
			player = D_80052B34;
			vehicle = &vehicleInstances[D_80158E80[i]];
			if (((player == NULL) + ((void *)player == &D_80052A8C) + ((void *)player == &displayWidth)) && (player == vehicle)) {}

			if ((player != vehicle) && ((currentLevel != LEVEL_GREECE) || (vehicle->typeIndex != VEHICLE_GREECE_SAPWORTH_CAMEL_STATIC))) {
				mapX = vehicle->positionX;
				mapZ = vehicle->positionZ;
				mapX -= player->positionX;
				mapZ -= player->positionZ;
				mapX = (mapX + 0x1000) >> 8;
				mapZ = (mapZ + 0x1000) >> 8;

				if ((u32)(mapX + 1) < 34 && (u32)(mapZ + 1) < 34) {
					SetScannerPixel(mapX, mapZ, 1);
					SetScannerPixel(mapX, mapZ + 1, 3);
					SetScannerPixel(mapX - 1, mapZ, 3);
					SetScannerPixel(mapX + 1, mapZ, 3);
				}
			}

			i = i + 1;
		}

		/* The RDP reads the scanner texture and palette drawn above. (The whole cache is written
		 * back again before the frame's task is sent, in func_8000F478_10078.) */
		osWritebackDCache(D_8014EDE0.bytes, sizeof(D_8014EDE0.bytes));
		osWritebackDCache(D_8013D590_14C540.colors, sizeof(D_8013D590_14C540.colors));

		gSPClearGeometryMode(displayListCursor++, G_ZBUFFER | G_CULL_BOTH | G_LIGHTING);
		gSPPerspNormalize(displayListCursor++, 0xFFFF);
		gSPMatrix(displayListCursor++, K0_TO_PHYS(&D_8014ED98), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_PROJECTION);
		gDPPipeSync(displayListCursor++);
		gDPSetRenderMode(displayListCursor++, G_RM_XLU_SURF, G_RM_XLU_SURF2);

		tempMatrixColor = ((-D_8014F1FA * 0x100) + 0x8000) >> 7;
		D_80052B50.unk4 = tempMatrixColor;
		D_80052B50.unk2 = tempMatrixColor;
		D_80052B50.unk0 = tempMatrixColor;
		func_800039D0_45D0(&sp170, NULL, &D_80052B50, matrixCursor);

		gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_PUSH | G_MTX_LOAD | G_MTX_MODELVIEW);

		gDPPipeSync(displayListCursor++);
		gDPSetTextureLUT(displayListCursor++, G_TT_NONE);

		if (D_8014EDD8 == 0) {
			sp160.unk2 = D_80052B2C->heading + 0x8000U;
			sp168.unk2 = cameraViewYaw + 0x8000U;
		} else {
			sp160.unk2 = 0;
			sp168.unk2 = 0;
			gDPSetAlphaCompare(displayListCursor++, G_AC_DITHER);
		}

		gSPTexture(displayListCursor++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
		gDPLoadTextureBlock(displayListCursor++, K0_TO_PHYS(D_502E110), G_IM_FMT_IA, G_IM_SIZ_8b, 32, 32, 0, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);

		gDPPipeSync(displayListCursor++);
		gDPSetCombineMode(displayListCursor++, G_CC_MODULATEIDECALA, G_CC_MODULATEIDECALA);

		func_800039D0_45D0(NULL, &sp168, NULL, matrixCursor);

		gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_PUSH | G_MTX_MUL | G_MTX_MODELVIEW);

		gSPVertex(displayListCursor++, K0_TO_PHYS(D_8013D5E8_14C598), 4, 0);
		gSP1Quadrangle(displayListCursor++, 1, 0, 2, 3, 0);

		gDPPipeSync(displayListCursor++);
		gDPSetAlphaCompare(displayListCursor++, G_AC_NONE);
		gDPSetRenderMode(displayListCursor++, G_RM_XLU_SURF, G_RM_XLU_SURF2);

		gDPLoadTLUT_pal16(displayListCursor++, 0, K0_TO_PHYS(D_8013D590_14C540.colors));

		gDPSetTextureLUT(displayListCursor++, G_TT_RGBA16);
		gDPSetCombineMode(displayListCursor++, G_CC_DECALRGBA, G_CC_DECALRGBA);

		gDPLoadTextureBlock_4b(displayListCursor++, K0_TO_PHYS(D_8014EDE0.bytes), G_IM_FMT_CI, 32, 32, 0, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
		gSPVertex(displayListCursor++, K0_TO_PHYS(D_8013D5E8_14C598), 4, 0);
		gSP1Quadrangle(displayListCursor++, 1, 0, 2, 3, 0);
		gSPPopMatrix(displayListCursor++, G_MTX_MODELVIEW);

		tempMatrixColor = ((-D_8014F1FA * 0x116) + 0x8B00) >> 7;
		D_80052B50.unk4 = tempMatrixColor;
		D_80052B50.unk2 = tempMatrixColor;
		D_80052B50.unk0 = tempMatrixColor;
		func_800039D0_45D0(&sp170, &sp168, &D_80052B50, matrixCursor);

		gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_PUSH | G_MTX_LOAD | G_MTX_MODELVIEW);

		gDPSetTextureLUT(displayListCursor++, G_TT_NONE);
		gDPSetRenderMode(displayListCursor++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
		gDPSetPrimColor(displayListCursor++, 0, 0, 0x60, 0x20, 0x20, 0xFF);
		gDPSetCombineMode(displayListCursor++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
		gSPTexture(displayListCursor++, 0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON);
		gDPSetTextureLUT(displayListCursor++, G_TT_NONE);
		gDPLoadTextureBlock(displayListCursor++, K0_TO_PHYS(D_503C8B0), G_IM_FMT_IA, G_IM_SIZ_8b, 32, 32, 0, G_TX_MIRROR | G_TX_WRAP, G_TX_MIRROR | G_TX_WRAP, 5, 5, G_TX_NOLOD, G_TX_NOLOD);
		gSPVertex(displayListCursor++, K0_TO_PHYS(D_8013D628_14C5D8), 4, 0);
		gDPPipeSync(displayListCursor++);
		gSP1Quadrangle(displayListCursor++, 1, 0, 2, 3, 0);
		gDPPipeSync(displayListCursor++);
		gSPTexture(displayListCursor++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
		gSPSetGeometryMode(displayListCursor++, G_SHADING_SMOOTH);

		DrawStatusBars();
		func_8001A130_1AD30(0x4A - D_8014F1FA, screenHeight - 0x50);

		if ((isButtonNewlyPressed(0, 0x20) != 0) && (D_80052B34->typeIndex != VEHICLE_ADAM)) {
			func_8001A068_1AC68();
		}

		D_80053BF8 = 0x7F;
		D_80053BF0 = D_80053BF8;
		D_80053BFA = 0xC8;
		D_80053BF2 = D_80053BFA;
		D_80053BFC = 0xDC;
		D_80053BF4 = D_80053BFC;
		D_80053BF6 = 0;
		D_80053BFE = 0xFF;

		if (func_80018AEC_196EC(0x1E, 0x1E, 0x64) != 0) {
			HideHudPanels();
			if (func_80018AA0_196A0() != 0) {
				D_80053BF8 = 0x7F;
				D_80053BF0 = D_80053BF8;
				D_80053BFA = 0xC8;
				D_80053BF2 = D_80053BFA;
				D_80053BFC = 0xDC;
				D_80053BF4 = D_80053BFC;
				D_80053BF6 = 0;
				D_80053BFE = 0xFF;

				gDPPipeSync(displayListCursor++);
				UpdateDialogue();
			}
		}

		DrawEndOfLevelScreen();
		if (pauseMenuAlpha >= 0x21) {
			UpdateAndDrawPauseMenu();
		} else {
			pauseMenuQuitConfirm = 0;
		}

		DrawMessages();
		DrawHudWeapons();
		func_8009FB58_AEB08();

		gDPPipeSync(displayListCursor++);
		gSPTexture(displayListCursor++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_OFF);
		gDPSetCombineMode(displayListCursor++, G_CC_SHADE, G_CC_SHADE);
		gDPSetTextureLUT(displayListCursor++, G_TT_NONE);
	}

	DrawFpsCounter();
}

s32 D_8013D758_14C708 = 0;
s32 D_8013D75C_14C70C = 0;
s32 D_8013D760_14C710 = 0;
s32 D_8013D764_14C714 = 0;
u8 D_8013D768_14C718 = 0;

// drawDebugTimingGraphs
void func_800A140C_B03BC(void) {
	s32 i;
	s32 j;
	s32 lry;
	s32 uly;
	u64 sum;
	s32 color;
	s32 green;
	s32 blue;

	if (D_80047720 != 0) {
		debug_drawTimingGraphBars();
		gDPPipeSync(displayListCursor++);
		gDPSetCycleType(displayListCursor++, G_CYC_FILL);
		gDPSetRenderMode(displayListCursor++, G_RM_OPA_SURF, G_RM_OPA_SURF2);
		i = 0x20;
		if (i) {
			while (i--) {
				sum = 0;
				j = 8;
				while (j--) {
					sum += D_8014F210[i][j];
				}
				sum >>= D_80047722;
				if (sum > 200) {
					sum = 200;
				}
				green = (i & 2) ? 0x3C0 : 0;
				blue = (i & 1) ? 0x1E : 0;
				color = ((i & 4) ? 0x7800 : 0) + blue + green;
				gDPPipeSync(displayListCursor++);
				gDPSetFillColor(displayListCursor++, (color << 16) | color);
				lry = i * 6 + 0x19;
				uly = i * 6 + 0x15;
				gDPFillRectangle(displayListCursor++, 0x20, uly, sum + 0x20, lry);
			}
		}
		gDPPipeSync(displayListCursor++);
		gDPSetCycleType(displayListCursor++, G_CYC_1CYCLE);
		gSPSetGeometryMode(displayListCursor++, G_ZBUFFER);
		gDPSetRenderMode(displayListCursor++, G_RM_AA_ZB_OPA_SURF, G_RM_AA_ZB_OPA_SURF2);
		D_8014F210[0][D_8014F610] = D_8013D764_14C714 - D_8013D760_14C710;
		D_8014F610++;
		if (D_8014F610 >= 8U) {
			D_8014F610 = 0;
		}
		i = 0x20;
		while (i--) {
			D_8014F210[i][D_8014F610] = 0;
		}
		D_8014F20C = 1;
	}
}

void func_800A1764_B0714(void) {
	D_8014F618.unk69 = 0;
	D_8014F618.unk6A = 0;
	D_8014F618.unk6B = 0;
	D_8014F618.unk6C = 0;
	D_8014F618.unk6F = 0xF;
	D_8014F618.unk70 = 0;
	D_8014F618.unk71 = 0x14;
	D_8014F618.unk72 = 0xE6;
	D_8014F618.unk73 = 0x1E;
	D_8014F618.unk74 = 0x14;
	D_8014F618.unk75 = 0xE6;
	D_8014F618.unk76 = 0x1E;
	D_8014F618.unk6D = 0;
	D_8014F618.unk68 = 0;
	D_8014F618.unk67 = 0;
	D_8014F618.unk6E = 0;
	D_8014F618.unk77 = 0xA;
	D_8014F618.unk78 = 0x1E;
	D_8014F618.unk79 = 0x96;
	D_8014F618.unk7A = 0xA;
	D_8014F618.unk7B = 0x1E;
	D_8014F618.unk7C = 0x96;
	D_8014F618.unk7D = 0xA;
	D_8014F618.unk7E = 0x1E;
	D_8014F618.unk7F = 0x96;
}

void func_800A17EC_B079C(void) {
	D_8013D5B4_14C564 = 0;
	D_8013D5B8_14C568 = 0;
	D_8013D5BC_14C56C = 0;
	D_8013D5C0_14C570[0] = 0;
	func_800A1764_B0714();
}

// Approach an unsigned-byte target by a bounded step.
u8 func_800A1828_B07D8(u8 arg0, u8 arg1, u8 arg2) {
	if (arg1 < arg0) {
		if ((arg0 < arg2) || ((arg0 - arg1) < arg2)) {
			arg0 = arg1;
		} else {
			arg0 -= arg2;
		}
	} else if (arg0 < arg1) {
		if (((0xFF - arg2) < arg0) || ((arg1 - arg0) < arg2)) {
			arg0 = arg1;
		} else {
			arg0 += arg2;
		}
	}
	return arg0;
}

s32 func_800A18CC_B087C(void) {
	s16 index = (s16)(D_80158FE8 - buildingInstances);
	return (D_8014D1B8[index >> 5] & (1 << (index & 0x1F))) != 0;
}

// US func_800A1924_B08D4 (src: GUESS, high)
// EU func_800A1954_B1434
void OpenPauseMenuIfStartPressed(void) {
	// Mod: the Start press that skipped the level intro must be let go before Start can pause
	if (gModIntroSkipStartLatch) {
		if (currentControllerStates[CONTROLLER_ONE].button & BUTTON_START) {
			return;
		}
		gModIntroSkipStartLatch = 0;
	}
	if ((currentControllerStates[CONTROLLER_ONE].button & BUTTON_START) &&
		(gameplayMode != GAMEPLAY_MODE_LEVEL_START_CUTSCENE) &&
		(gameplayMode != GAMEPLAY_MODE_UNKB) &&
		(D_8004794C == 0) &&
		(func_80018A58_19658() == 0) &&
		(D_80048188 == 0)) {

		D_801591B0 = D_801591AC;
		D_80052AE0 = gameplayMode;
		D_801591AC = 3;
		gameplayMode = GAMEPLAY_MODE_PAUSE_MENU;
		pauseMenuAlpha = 0xFF;
		pauseMenuQuitConfirm = 0;
		D_80050AD0 = D_80050AD4;
		D_801591D4 = D_80052B34->facing;
		D_8014ED40 = inventorySelect;
		PlaySound2D(0xC6);
	}
}

void func_800A1A18_B09C8(void) {
	s16 var_v0;
	s16 var_v1;

	if ((currentControllerStates[CONTROLLER_ONE].button & BUTTON_R) || (D_80052B34->typeIndex != VEHICLE_ADAM)) {
		var_v0 = D_8013D5B4_14C564;
		if (var_v0 != 3) {
			D_8013D5B4_14C564 = 1;
			D_8014F618.unk6A = 0xB4;
			D_8014F618.unk6C = 0xA0;
			var_v0 = D_8013D5B4_14C564;
		}
	} else {
		var_v0 = D_8013D5B4_14C564;
		if (var_v0 != 0) {
			D_8013D5B4_14C564 = 2;
			D_8014F618.unk6A = 0;
			var_v0 = D_8013D5B4_14C564;
			D_8014F618.unk6C = 0;
		}
	}

	if (var_v0 == 1) {
		D_8013D5B8_14C568 += 0x10;
		if (D_8013D5B8_14C568 >= 0xF1) {
			D_8013D5B4_14C564 = 3;
			var_v0 = D_8013D5B4_14C564;
			D_8013D5B8_14C568 = 0xFF;
		}
	}

	if (var_v0 == 2) {
		D_8013D5B8_14C568 -= 0x20;
		if (D_8013D5B8_14C568 < 0x20) {
			D_8013D5B4_14C564 = 0;
			D_8013D5B8_14C568 = 0;
		}
	}

	if (((D_80158FEC != 0) || ((D_80158FE8 != 0) && (func_800A18CC_B087C() != 0)) || (D_801591B4 == 0xE)) && (D_8013D5B4_14C564 == 3)) {
		var_v1 = D_8013D5BC_14C56C;
		if (var_v1 == 0) {
			D_8013D5BC_14C56C = 1;
			D_8013D5C0_14C570[0] = 0xA;
			D_8014F698 = func_800143C4_14FC4(0x154);
			D_8014F618.unk74 = 0xC8;
			D_8014F618.unk75 = 0xA;
			D_8014F618.unk76 = 0x28;
			D_8014F618.unk7D = 0xC8;
			D_8014F618.unk7E = 0xA;
			D_8014F618.unk7F = 0x28;
			D_8014F618.unk71 = 0xC8;
			D_8014F618.unk72 = 0xA;
			D_8014F618.unk73 = 0x28;
			D_8014F618.unk7A = 0xC8;
			D_8014F618.unk7B = 0xA;
			D_8014F618.unk7C = 0x28;
			D_8014F618.unk6C = 0xDC;
			var_v1 = D_8013D5BC_14C56C;
		}

		if (var_v1 == 1) {
			D_8013D5C0_14C570[0] -= 1;
			if (D_8013D5C0_14C570[0] == 0) {
				D_8013D5BC_14C56C = 2;
				D_8014F618.unk6E = 0xFF;
				D_8014F618.unk70 = 1;
			}
		}
	} else {
		D_8013D5BC_14C56C = 0;
		if (D_8013D768_14C718 == 1) {
			func_800158C8_164C8(D_8014F698);
		}
		D_8014F618.unk74 = 0x14;
		D_8014F618.unk75 = 0xE6;
		D_8014F618.unk76 = 0x1E;
		D_8014F618.unk7D = 0xA;
		D_8014F618.unk7E = 0x1E;
		D_8014F618.unk7F = 0x96;
		D_8014F618.unk6C = 0xA0;
		D_8014F618.unk70 = 0;
	}

	D_8014F618.unk7A = func_800A1828_B07D8(D_8014F618.unk7A, D_8014F618.unk7D, 0x14);
	D_8014F618.unk7B = func_800A1828_B07D8(D_8014F618.unk7B, D_8014F618.unk7E, 0x14);
	D_8014F618.unk7C = func_800A1828_B07D8(D_8014F618.unk7C, D_8014F618.unk7F, 0x14);
	D_8014F618.unk6B = func_800A1828_B07D8(D_8014F618.unk6B, D_8014F618.unk6C, 0xA);
	D_8014F618.unk69 = func_800A1828_B07D8(D_8014F618.unk69, D_8014F618.unk6A, 0xA);
	D_8014F618.unk68 = func_800A1828_B07D8(D_8014F618.unk68, D_8014F618.unk67, 0xA);

	var_v1 = D_8013D5BC_14C56C;
	if (var_v1 == 1) {
		D_8014F618.unk6D += 0xA;
	} else {
		if (var_v1 == 2) {
			D_8014F618.unk6D = func_800A1828_B07D8(D_8014F618.unk6D, D_8014F618.unk6E, 0x14);
			var_v1 = D_8013D5BC_14C56C;
		} else {
			D_8014F618.unk71 = func_800A1828_B07D8(D_8014F618.unk71, D_8014F618.unk74, 0x14);
			D_8014F618.unk72 = func_800A1828_B07D8(D_8014F618.unk72, D_8014F618.unk75, 0x14);
			D_8014F618.unk73 = func_800A1828_B07D8(D_8014F618.unk73, D_8014F618.unk76, 0x14);
			D_8014F618.unk6D += 2;
			var_v1 = D_8013D5BC_14C56C;
		}
	}

	D_8013D768_14C718 = var_v1;
}

void func_800A2260_B1210(void)
{
	f32 sp6C;
	f32 sp68;
	f32 sp64;
	f32 sp60;
	f32 sp5C;
	f32 sp58;
	gDPLoadTextureBlock_4b(displayListCursor++, ((u32) D_1009A70) & 0x1FFFFFFF, 4, 32, 32, 0, 0 | 0x2, 0 | 0x2, 0, 0, 0, 0);
	gDPPipeSync(displayListCursor++);
	sp64 = (f32) (((f64) (D_8014F618.head.unkC + D_8014F618.head.unk18)) * 0.5);
	sp68 = (f32) (((f64) (D_8014F618.head.unk10 + D_8014F618.head.unk1C)) * 0.5);
	sp6C = (f32) (((f64) (D_8014F618.head.unk14 + D_8014F618.head.unk20)) * 0.5);
	sp58 = (f32) (((f64) (D_8014F618.head.unkC - D_8014F618.head.unk18)) * 0.5);
	sp5C = (f32) (((f64) (D_8014F618.head.unk10 - D_8014F618.head.unk1C)) * 0.5);
	sp60 = (f32) (((f64) (D_8014F618.head.unk14 - D_8014F618.head.unk20)) * 0.5);
	vertexCursor->v.ob[0] = D_8014F618.head.unk0 + D_8014F618.head.unkC;
	vertexCursor->v.ob[1] = D_8014F618.head.unk4 + D_8014F618.head.unk10;
	vertexCursor->v.ob[2] = D_8014F618.head.unk8 + D_8014F618.head.unk14;
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = 0;
	vertexCursor->v.tc[1] = 0;
	vertexCursor->v.cn[0] = 0;
	vertexCursor->v.cn[1] = 0;
	vertexCursor->v.cn[2] = 0;
	vertexCursor->v.cn[3] = 0;
	vertexCursor++;
	vertexCursor->v.ob[0] = D_8014F618.head.unk0 + sp64;
	vertexCursor->v.ob[1] = D_8014F618.head.unk4 + sp68;
	vertexCursor->v.ob[2] = D_8014F618.head.unk8 + sp6C;
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = 0x800;
	vertexCursor->v.tc[1] = 0;
	vertexCursor->v.cn[0] = 0;
	vertexCursor->v.cn[1] = 0;
	vertexCursor->v.cn[2] = 0;
	vertexCursor->v.cn[3] = 0;
	vertexCursor++;
	vertexCursor->v.ob[0] = D_8014F618.head.unk0 + D_8014F618.head.unk18;
	vertexCursor->v.ob[1] = D_8014F618.head.unk4 + D_8014F618.head.unk1C;
	vertexCursor->v.ob[2] = D_8014F618.head.unk8 + D_8014F618.head.unk20;
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = 0;
	vertexCursor->v.tc[1] = 0;
	vertexCursor->v.cn[0] = 0;
	vertexCursor->v.cn[1] = 0;
	vertexCursor->v.cn[2] = 0;
	vertexCursor->v.cn[3] = 0;
	vertexCursor++;
	vertexCursor->v.ob[0] = D_8014F618.head.unk0 + sp58;
	vertexCursor->v.ob[1] = D_8014F618.head.unk4 + sp5C;
	vertexCursor->v.ob[2] = D_8014F618.head.unk8 + sp60;
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = 0;
	vertexCursor->v.tc[1] = 0x800;
	vertexCursor->v.cn[0] = 0;
	vertexCursor->v.cn[1] = 0;
	vertexCursor->v.cn[2] = 0;
	vertexCursor->v.cn[3] = 0;
	vertexCursor++;
	vertexCursor->v.ob[0] = (s16) ((s32) D_8014F618.head.unk0);
	vertexCursor->v.ob[1] = (s16) ((s32) D_8014F618.head.unk4);
	vertexCursor->v.ob[2] = (s16) ((s32) D_8014F618.head.unk8);
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = 0x800;
	vertexCursor->v.tc[1] = 0x800;
	vertexCursor->v.cn[0] = 0;
	vertexCursor->v.cn[1] = 0;
	vertexCursor->v.cn[2] = 0;
	vertexCursor->v.cn[3] = 0;
	vertexCursor++;
	vertexCursor->v.ob[0] = D_8014F618.head.unk0 - sp58;
	vertexCursor->v.ob[1] = D_8014F618.head.unk4 - sp5C;
	vertexCursor->v.ob[2] = D_8014F618.head.unk8 - sp60;
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = 0;
	vertexCursor->v.tc[1] = 0x800;
	vertexCursor->v.cn[0] = 0;
	vertexCursor->v.cn[1] = 0;
	vertexCursor->v.cn[2] = 0;
	vertexCursor->v.cn[3] = 0;
	vertexCursor++;
	vertexCursor->v.ob[0] = D_8014F618.head.unk0 - D_8014F618.head.unk18;
	vertexCursor->v.ob[1] = D_8014F618.head.unk4 - D_8014F618.head.unk1C;
	vertexCursor->v.ob[2] = D_8014F618.head.unk8 - D_8014F618.head.unk20;
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = 0;
	vertexCursor->v.tc[1] = 0;
	vertexCursor->v.cn[0] = 0;
	vertexCursor->v.cn[1] = 0;
	vertexCursor->v.cn[2] = 0;
	vertexCursor->v.cn[3] = 0;
	vertexCursor++;
	vertexCursor->v.ob[0] = D_8014F618.head.unk0 - sp64;
	vertexCursor->v.ob[1] = D_8014F618.head.unk4 - sp68;
	vertexCursor->v.ob[2] = D_8014F618.head.unk8 - sp6C;
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = 0x800;
	vertexCursor->v.tc[1] = 0;
	vertexCursor->v.cn[0] = 0;
	vertexCursor->v.cn[1] = 0;
	vertexCursor->v.cn[2] = 0;
	vertexCursor->v.cn[3] = 0;
	vertexCursor++;
	vertexCursor->v.ob[0] = D_8014F618.head.unk0 - D_8014F618.head.unkC;
	vertexCursor->v.ob[1] = D_8014F618.head.unk4 - D_8014F618.head.unk10;
	vertexCursor->v.ob[2] = D_8014F618.head.unk8 - D_8014F618.head.unk14;
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = 0;
	vertexCursor->v.tc[1] = 0;
	vertexCursor->v.cn[0] = 0;
	vertexCursor->v.cn[1] = 0;
	vertexCursor->v.cn[2] = 0;
	vertexCursor->v.cn[3] = 0;
	vertexCursor++;
	gSPVertex(displayListCursor++, K0_TO_PHYS(&vertexCursor[-9]), 9, 0);
	gSP1Quadrangle(displayListCursor++, 0, 1, 4, 3, 0);
	gSP2Triangles(displayListCursor++, 2, 5, 1, 0, 5, 4, 1, 0);
	gSP2Triangles(displayListCursor++, 7, 3, 4, 0, 6, 3, 7, 0);
	gSP2Triangles(displayListCursor++, 8, 4, 5, 0, 7, 4, 8, 0);
	gDPPipeSync(displayListCursor++);
}

s32 func_800A2A88_B1A38(void) {
	s32 temp_v0;

	if (D_8013D5B4_14C564 == 0) {
		return 0;
	}
	temp_v0 = vehicleTypes[D_80052B34->typeIndex].weapon1;
	if (temp_v0 == 0) {
		return 0;
	}
	if (((s32)weaponTable[temp_v0].packedFlags >> 8) & 0x200000) {
		return 0;
	}
	if (D_80159320 & 0x10000) {
		return 0;
	}
	if (gameplayMode == GAMEPLAY_MODE_LEVEL_START_CUTSCENE) {
		return 0;
	}
	if (gameplayMode == GAMEPLAY_MODE_UNKB) {
		return 0;
	}
	return 1;
}

// R-trigger aiming reticle?
// US func_800A2B58_B1B08
void DrawGhostTarget(void)
{
	u8 *new_var;
	Gfx *dl;
	if (D_8014F618.unk66 != 1)
	{
		return;
	}
	if (func_800A2A88_B1A38() == 0)
	{
		return;
	}
	gSPMatrix(displayListCursor++, K0_TO_PHYS((u32)(&D_80031160)), (G_MTX_NOPUSH | G_MTX_LOAD) | G_MTX_MODELVIEW);
	gDPPipeSync(displayListCursor++);
	gSPClearGeometryMode(displayListCursor++, G_ZBUFFER | G_CULL_BACK | G_FOG | G_LIGHTING);
	gDPPipeSync(displayListCursor++);
	gSPSetGeometryMode(displayListCursor++, 0x00000004);
	gSPTexture(displayListCursor++, 0x8000, 0x8000, 0, 0, 1);
	gDPSetTextureFilter(displayListCursor++, 2 << 12);
	gDPSetColorDither(displayListCursor++, 0 << 6);
	gDPSetTexturePersp(displayListCursor++, 1 << 19);
	gDPSetRenderMode(displayListCursor++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
	gDPSetTextureLUT(displayListCursor++, 0 << 14);
	gDPSetCombineLERP(displayListCursor++, 0, 0, 0, PRIMITIVE, PRIMITIVE, 0, TEXEL0, 0, 0, 0, 0, PRIMITIVE, PRIMITIVE, 0, TEXEL0, 0);
	new_var = &D_8014F618.unk79;
	gDPSetPrimColor(displayListCursor++, 0, 0, D_8014F618.unk77, D_8014F618.unk78, *new_var, D_8014F618.unk69 / 2);
	gDPPipeSync(displayListCursor++);
	func_800A2260_B1210();
}

void func_800A2D98_B1D48(s16 arg0, s16 arg1, s16 arg2, s32 arg3)
{
  s32 flatDistI;
  f32 dx;
  f32 dz;
  f32 dy;
  f32 distScale;
  s16 pointY;
  s32 pulse;
  dx = arg0;
  pointY = arg1;
  dy = pointY;
  dz = arg2;
  D_8014F618.unk66 = 1;
  D_8014F618.head.unk0 = dx;
  D_8014F618.head.unk4 = dy;
  D_8014F618.head.unk8 = dz;
  gSPMatrix(displayListCursor++, ((u32) (&D_80031160)) & 0x1FFFFFFF, (G_MTX_NOPUSH | G_MTX_LOAD) | G_MTX_MODELVIEW);
  gDPPipeSync(displayListCursor++);
  gSPClearGeometryMode(displayListCursor++, G_ZBUFFER | G_CULL_BACK | G_FOG | G_LIGHTING);
  gDPPipeSync(displayListCursor++);
  gSPSetGeometryMode(displayListCursor++, 0x00000004);
  gSPTexture(displayListCursor++, 0x8000, 0x8000, 0, 0, 1);
  gDPSetTextureFilter(displayListCursor++, 2 << 12);
  gDPSetColorDither(displayListCursor++, 0 << 6);
  gDPSetTexturePersp(displayListCursor++, 1 << 19);
  gDPSetRenderMode(displayListCursor++, ((((((0x40 | 0x200) | 0x4000) | 0) | (0 << 30)) | (0 << 26)) | (1 << 22)) | (0 << 18), ((((((0x40 | 0x200) | 0x4000) | 0) | (0 << 28)) | (0 << 24)) | (1 << 20)) | (0 << 16));
  gDPSetTextureLUT(displayListCursor++, 0 << 14);
  gDPPipeSync(displayListCursor++);
  if (D_8014F618.unk70 == 1)
  {
	D_8014F618.unk6F += 0xF;
	pulse = D_8014F618.unk6F;
  }
  else
	if (D_8014F618.unk70 == 2)
  {
	D_8014F618.unk6F -= 0xF;
	pulse = D_8014F618.unk6F;
  }
  else
  {
	pulse = D_8014F618.unk6F;
	if (pulse < 0xA)
	{
	  D_8014F618.unk6F = pulse + 0xA;
	  pulse = D_8014F618.unk6F;
	}
	else
	  if (pulse >= 0x15)
	{
	  D_8014F618.unk6F = pulse - 0xA;
	  pulse = D_8014F618.unk6F;
	}
  }
  if ((pulse >= 0x79) && (D_8014F618.unk70 == 1))
  {
	D_8014F618.unk70 = 2;
  }
  if ((pulse < 0xF) && (D_8014F618.unk70 == 2))
  {
	D_8014F618.unk70 = 1;
  }
  gDPPipeSync(displayListCursor++);
  gDPSetCombineLERP(displayListCursor++, 0, 0, 0, PRIMITIVE, PRIMITIVE, 0, TEXEL0, 0, 0, 0, 0, PRIMITIVE, PRIMITIVE, 0, TEXEL0, 0);
  gDPSetPrimColor(displayListCursor++, 0, 0, D_8014F618.unk77, D_8014F618.unk78, ((0, D_8014F618)).unk79, D_8014F618.unk69);
  dx = D_80052B34->positionX - arg0;
  dy = D_80052B34->positionY - pointY;
  dz = D_80052B34->positionZ - arg2;
  sqrtf((((dx) * (dx)) + ((dy) * (dy))) + ((dz) * dz));
  dx = ((D_80047954 * 4.0f) - arg0);
  dy = ((D_80047958 * 4.0f) - pointY);
  dz = ((D_8004795C * 4.0f) - arg2);
  distScale = sqrtf(((dx * dx) + (dy * dy)) + (dz * dz));
  D_8014F618.unk60 = distScale;
  distScale /= 6.0f;
  D_8014F618.head.unkC = distScale * D_80153AB8.up.x;
  D_8014F618.head.unk10 = distScale * D_80153AB8.up.y;
  D_8014F618.head.unk14 = distScale * D_80153AB8.up.z;
  D_8014F618.head.unk18 = distScale * D_80153AB8.right.x;
  D_8014F618.head.unk1C = distScale * D_80153AB8.right.y;
  D_8014F618.head.unk20 = distScale * D_80153AB8.right.z;
  D_8014F618.head.unk24 = D_8014F618.head.unk0 + D_8014F618.head.unk18;
  D_8014F618.head.unk28 = D_8014F618.head.unk4 + D_8014F618.head.unk1C;
  D_8014F618.head.unk2C = D_8014F618.head.unk8 + D_8014F618.head.unk20;
  func_800A2260_B1210();
  gDPSetPrimColor(displayListCursor++, 0, 0, D_8014F618.unk71, D_8014F618.unk72, (0, D_8014F618.unk73), D_8014F618.unk6B);
  flatDistI = ((D_80052B2C->unk0 - arg0) * (D_80052B2C->unk0 - arg0));
  flatDistI = ((flatDistI) + ((D_80052B2C->unk8 - arg2) * (D_80052B2C->unk8 - arg2)));
  flatDistI = sqrtf(flatDistI);
  D_80052B40.unk0 = arg0;
  D_80052B40.unk2 = arg1;
  D_80052B40.unk4 = arg2;
  D_80052B48.unk0 = Atan2s(D_80052B2C->unk14 - D_80052B2C->unk8, D_80052B2C->unkC - D_80052B2C->unk0);
 D_80052B48.unk2 = D_8014F618.unk6D << 8; D_80052B48.unk4 = 0x4000 - Atan2s(D_80052B2C->unk4 - pointY, flatDistI); if (!D_8004795C) { } pulse = (s16) (((f32) D_8014F618.unk6F) + distScale); D_80052B50.unk4 = pulse; D_80052B50.unk2 = pulse; D_80052B50.unk0 = pulse;
  func_800039D0_45D0(&D_80052B40, &D_80052B48, &D_80052B50, matrixCursor);
  gSPMatrix(displayListCursor++, ((u32) (matrixCursor++)) & 0x1FFFFFFF, (G_MTX_NOPUSH | G_MTX_MUL) | G_MTX_MODELVIEW);
  gSPDisplayList(displayListCursor++, (u32) D_100ACB0);
}

void func_800A3490_B2440(VehicleInstance *arg0) {
	static s32 D_8013D76C_14C71C = 0;
	static s32 D_8013D770_14C720 = 10;
	static s32 D_8013D774_14C724 = 0;
	VehicleType *type;
	s32 distance;
	s32 marker;
	s16 dx;
	s16 dz;
	s32 value;
	s16 alpha;
	u8 red;
	u8 green;
	u8 blue;
	u8 fade;
	u8 pulse;

	type = func_800FAFB8_109F68(arg0);
	fade = D_8013D5B8_14C568;
	red = 0x2D;
	green = 0x2E;
	blue = 0x91;
	D_8014F618.unk66 = 0;

	if (func_800A2A88_B1A38() != 0) {
		if ((D_80158FE8 != NULL) && (func_800A18CC_B087C() != 0)) {
			value = 1;
		} else {
			value = 0;
		}

		if ((value != 0) || (D_801591B4 == 7) || (D_801591B4 == 8)) {
			red = 0xFF;
			green = 0;
			blue = 0;
		}

		D_8013D770_14C720 = MAX(0, D_8013D770_14C720);
		if (D_8013D770_14C720 > 30) {
			D_8013D770_14C720 = 30;
		}
		if (D_8013D76C_14C71C > 0) {
			D_8013D76C_14C71C--;
		}
		D_8013D5D0_14C580.word = arg0->positionX;
		D_8013D5D4_14C584.word = arg0->positionY;
		D_8013D5D8_14C588.word = arg0->positionZ;

		dx = D_80052B2C->unk0 - arg0->positionX;
		dz = D_80052B2C->unk8 - arg0->positionZ;
		distance = sqrtf(SquareS16(D_80052B2C->unk4 - arg0->positionY) + (dx * dx) + (dz * dz));
		value = D_8013D774_14C724;
		distance = ((distance - value) / 2) + value;
		D_8013D774_14C724 = distance;

		marker = 4;
		switch (D_8013D5B4_14C564) {
			case 3:
				gDPSetPrimColor(displayListCursor++, 0xFF, 0xFF, red, green, blue, 0xFF);
				break;
			case 1:
				if (fade < 0x8C) {
					gDPSetPrimColor(displayListCursor++, 0xFF, 0xFF, (fade * 0xFF) / 140, (fade * 0xFF) / 140, (fade * 0xFF) / 140, (fade * 0xFF) / 140);
				} else {
					red = (f32)red + ((0xFF - red) * ((0xFF - fade) / 115.0f));
					green = (f32)green + ((0xFF - green) * ((0xFF - fade) / 115.0f));
					blue = (f32)blue + ((0xFF - blue) * ((0xFF - fade) / 115.0f));
					gDPSetPrimColor(displayListCursor++, 0xFF, 0xFF, red, green, blue, 0xFF);
				}
				break;
			case 2:
				gDPSetPrimColor(displayListCursor++, 0xFF, 0xFF, red, green, blue, fade);
				break;
		}

		value = (0x587 - distance) / 12;
		while (marker >= 2) {
			if ((D_8013D5B4_14C564 != 1) || (fade >= 0x8D)) {
				alpha = 0xFF - value;
			} else {
				alpha = (fade * 2) - value;
			}

			func_800A2D98_B1D48(D_8013D5D0_14C580.halves.low, D_8013D5D4_14C584.halves.low, D_8013D5D8_14C588.halves.low, alpha);

			if (type->flightSpecIndex != 0) {
				marker--;
			} else {
				marker = 1;
			}
		}

		if (((D_80158FEC != NULL) || (D_80158FE4 != NULL) || (D_80158FE8 != NULL)) && (D_8013D5B4_14C564 == 3)) {
			if (D_8013D5BC_14C56C != 2) {
				gDPSetPrimColor(displayListCursor++, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, (u32)(0xFF - (D_8013D5C0_14C570[0] * 0xC)));
			} else {
				pulse = (D_80052A8C & 7) * 0x10;
				gDPSetPrimColor(displayListCursor++, 0xFF, 0xFF, 0xFF, (pulse * 2) + 0x32, pulse + 0x32, 0xFF);
			}
		}

		gDPSetTextureFilter(displayListCursor++, G_TF_BILERP);
		gSPTexture(displayListCursor++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
		gDPPipeSync(displayListCursor++);
		gDPSetRenderMode(displayListCursor++, G_RM_AA_ZB_OPA_SURF, G_RM_AA_ZB_OPA_SURF2);
		gSPSetGeometryMode(displayListCursor++, G_ZBUFFER | G_LIGHTING);
	}
}

s32 func_800A3CD0_B2C80(void) {
	if (D_8014F1FA == 0) {
		return 1;
	}
	return 0;
}
