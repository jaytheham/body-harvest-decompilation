#include <ultra64.h>
#include "common.h"
#include "core/FD80.h"
#include "core/linker_symbols.h"
#include "linker/rom_assets.h"
#include "linker/segmented_assets.h"
#include "overlay_gameplay/outside/constData.h"
#include "overlay_gameplay/outside/linker_symbols.h"
#include "overlay_gameplay/outside/weaponData.h"
#include "core/17EE0.h"
#include "core/AD60.h"
#include "core/animation_channels.h"
#include "core/E830.h"
#include "overlay_gameplay/outside/108BF0.h"
#include "overlay_gameplay/outside/A49A0.h"
#include "overlay_gameplay/outside/BF9C0.h"
#include "core/loader.h"
#include "core/53F0.h"
#include "core/12C80.h"
#include "core/1050.h"

u8 D_8013D1B0_14C160[] = {
	0xFF, 0xF2, 0xFF, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x03, 0x00, 0x00,
	0xFF, 0xF8, 0xFF, 0xC0, 0x00, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0xFF, 0x00, 0x00,
	0xFF, 0xF8, 0xFF, 0xC4, 0xFF, 0xFD, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0x00, 0x00,
	0x00, 0x12, 0xFF, 0xF8, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x03, 0x00, 0x00,
	0x00, 0x05, 0xFF, 0xC1, 0x00, 0x06, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0xFF, 0x00, 0x00,
	0x00, 0x02, 0xFF, 0xC3, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x0C, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0xFF, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x32, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x02, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x0F, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0x00, 0x00,
	0xFF, 0xE6, 0x00, 0x2C, 0xFF, 0xFE, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x03, 0x00, 0x00,
	0xFF, 0xF1, 0xFF, 0xD8, 0xFF, 0xF9, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0xFF, 0x00, 0x00,
	0xFF, 0xFA, 0xFF, 0xDA, 0x00, 0x15, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0x00, 0x00,
	0x00, 0x1A, 0x00, 0x2B, 0xFF, 0xFD, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0xFF, 0x00, 0x00,
	0x00, 0x0C, 0xFF, 0xD9, 0xFF, 0xFB, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0xFF, 0x00, 0x00,
	0x00, 0x07, 0xFF, 0xDB, 0x00, 0x15, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0x00, 0x00,
	0x7F, 0x7F, 0x7F, 0x00, 0x7F, 0x7F, 0x7F, 0x00
};

u8 D_8013D2A8_14C258[] = {
	0xE5, 0xE5, 0xE5, 0x00, 0xE5, 0xE5, 0xE5, 0x00,
};

FrontendLoadMenuData D_8013D2B0_14C260 = {
	{ 0x28, 0x64, 0x14, 0x00, 0x00, 0x00, 0x00, 0x00 },
	{
		"Frontend", "Greece", "Java",
		"America", "Siberia", "Alien",
	},
};

MapCameraStages D_8013D2D0_14C280 = {
	{
		{ 0xFF90, 0x006C, 0x0000, 0x0000, 0x0154 },
		{ 0xFF90, 0xFF94, 0x0000, 0x0000, 0x0154 },
		{ 0x0070, 0xFF94, 0x0000, 0x00D8, 0x0154 },
		{ 0x0000, 0x0000, 0x0000, 0x0000, 0x00B4 },
		{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000 },
		{ 0x0002, 0xFF72, 0x0000, 0x0000, 0x0104 },
		{ 0x0087, 0xFF97, 0x0000, 0x0000, 0x015E },
		{ 0x0078, 0x0074, 0xFF9A, 0x0000, 0x0136 },
		{ 0xFF68, 0x0099, 0x0000, 0xFEC9, 0x00C8 },
		{ 0xFFED, 0xFFEC, 0x0000, 0x0000, 0x00C8 },
		{ 0xFF7D, 0xFF7D, 0x0000, 0x0080, 0x010E },
		{ 0xFF7B, 0x0089, 0x010A, 0x0000, 0x00FA },
		{ 0x0061, 0xFFC3, 0x0000, 0x0000, 0x01EA },
		{ 0x00B0, 0xFF51, 0x0000, 0x0000, 0x008C },
		{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0096 },
		{ 0x008A, 0xFF79, 0x0000, 0x010C, 0x010E },
		{ 0xFFEB, 0xFF76, 0xFF92, 0x0000, 0x0104 },
		{ 0xFF60, 0x000C, 0x0000, 0x0000, 0x00C8 },
		{ 0xFFB1, 0x0054, 0x0000, 0x0000, 0x019A },
		{ 0x0038, 0x000C, 0x0000, 0x0000, 0x00D2 },
		{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0280 },
		{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000 },
		{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000 },
		{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000 },
		{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000 },
	},
};

u8 D_8013D3CC_14C37C[] = {
	0x00, 0x12, 0x21, 0x2B, 0x37, 0x00, 0x00, 0x00,
};

MapStage D_8013D3D4_14C384[] = {
	{ 0xDC, 0xD3, 0x08, 0xED },
	{ 0xD8, 0xC2, 0x08, 0xEE },
	{ 0xBE, 0xA5, 0x08, 0xEF },
	{ 0xD1, 0xA8, 0x14, 0xF0 },
	{ 0xAD, 0xCB, 0x0E, 0xF1 },
	{ 0xB0, 0xA5, 0x08, 0xF2 },
	{ 0xA1, 0xFB, 0x08, 0xF3 },
	{ 0x9F, 0x18, 0x08, 0xF4 },
	{ 0xE0, 0x35, 0x08, 0xF5 },
	{ 0xB8, 0x65, 0x08, 0xF6 },
	{ 0xA3, 0x61, 0x08, 0xF7 },
	{ 0xF3, 0x2D, 0x08, 0xF8 },
	{ 0x4B, 0xFA, 0x08, 0xF9 },
	{ 0x2E, 0xE0, 0x08, 0xFA },
	{ 0x4A, 0x9F, 0x10, 0xFB },
	{ 0x27, 0xC0, 0x08, 0xFC },
	{ 0x5E, 0x4D, 0x08, 0xFD },
	{ 0x00, 0x00, 0x14, 0xFE },
	{ 0xF1, 0x42, 0x08, 0xF0 },
	{ 0x0A, 0x33, 0x14, 0xF1 },
	{ 0x21, 0x60, 0x08, 0xF2 },
	{ 0x5A, 0x5F, 0x14, 0xF3 },
	{ 0x41, 0x12, 0x14, 0xF4 },
	{ 0x49, 0x12, 0x08, 0xF5 },
	{ 0x5D, 0x0E, 0x08, 0xF6 },
	{ 0x54, 0xE0, 0x00, 0xF7 },
	{ 0x3E, 0xDD, 0x06, 0xF8 },
	{ 0x2B, 0xA4, 0x10, 0xF9 },
	{ 0xE2, 0xC0, 0x08, 0xFA },
	{ 0x9C, 0xDB, 0x10, 0xFB },
	{ 0x38, 0x14, 0x08, 0xFC },
	{ 0xCB, 0x68, 0x08, 0xFD },
	{ 0xFF, 0x09, 0x0C, 0xFE },
	{ 0xB6, 0x33, 0x00, 0xF0 },
	{ 0xA1, 0x09, 0x08, 0xF1 },
	{ 0xC5, 0x66, 0x08, 0xF2 },
	{ 0x12, 0xC0, 0x10, 0xF3 },
	{ 0x4C, 0xC0, 0x08, 0xF4 },
	{ 0x0E, 0xDF, 0x08, 0xF5 },
	{ 0x45, 0x13, 0x14, 0xF6 },
	{ 0x2A, 0x5F, 0x08, 0xF7 },
	{ 0x58, 0x57, 0x18, 0xF8 },
	{ 0x04, 0x03, 0x0C, 0xF9 },
	{ 0x38, 0x5E, 0x00, 0xF0 },
	{ 0x64, 0xAD, 0x10, 0xF1 },
	{ 0x29, 0x2B, 0x08, 0xF2 },
	{ 0xA8, 0x34, 0x14, 0xF3 },
	{ 0xD7, 0x2E, 0x08, 0xF4 },
	{ 0xAD, 0xF9, 0x00, 0xF5 },
	{ 0xCD, 0xF2, 0x08, 0xF6 },
	{ 0xF2, 0xBC, 0x14, 0xF7 },
	{ 0xA8, 0x97, 0x14, 0xF8 },
	{ 0x08, 0xAC, 0x08, 0xF9 },
	{ 0x38, 0x5E, 0x08, 0xFA },
	{ 0x17, 0xFC, 0x0C, 0xFB },
	{ 0x62, 0x69, 0x00, 0xF4 },
	{ 0x02, 0x5C, 0x10, 0xF5 },
	{ 0xEF, 0x01, 0x00, 0xF6 },
	{ 0xC1, 0x00, 0x10, 0xF7 },
	{ 0xC1, 0x00, 0x00, 0xF8 },
	{ 0xF5, 0x00, 0x0C, 0xF9 },
	{ 0x00, 0x00, 0x00, 0xFA },
};

u8 D_8013D4CC_14C47C[] = {
	0x05, 0x05, 0x8A, 0xA0, 0x05, 0x05, 0x8C, 0xA0, 0x05, 0x05, 0x8E, 0xA0, 0x05, 0x05, 0x90, 0xA0,
	0x05, 0x05, 0x92, 0xA0, 0x05, 0x05, 0x94, 0xA0, 0x05, 0x05, 0x96, 0xA0,
};

u8 D_8013D4E8_14C498[] = {
	0x05, 0x05, 0x98, 0xA0, 0x05, 0x05, 0x5C, 0xA0, 0x05, 0x05, 0x5E, 0xA0, 0x05, 0x05, 0x60, 0xA0,
	0x05, 0x05, 0x62, 0xA0, 0x05, 0x05, 0x64, 0xA0, 0x05, 0x05, 0x66, 0xA0, 0x05, 0x05, 0x68, 0xA0,
	0x05, 0x05, 0x6A, 0xA0,
};

u16 D_8013D50C_14C4BC = 0;
s16 D_8013D510_14C4C0 = 0x0000;
Unk80052B40 D_8013D514_14C4C4 = { 0, 0, 0x4000 };
Unk80052B40 D_8013D51C_14C4CC = { 8, 8, 8 };

s32 func_800959F0_A49A0(u16 red, u16 green, u16 blue) {
	red = red < 0x1F ? red : 0x1F;
	green = green < 0x1F ? green : 0x1F;
	blue = blue < 0x3F ? blue : 0x3F;
	return ((red << 0xB) + (green << 6) + (blue & 0x3F)) & 0xFFFF;
}

s16 func_80095A6C_A4A1C(s16 arg0, s16 arg1, u16 arg2)
{
	D_801FEA30_Row **new_var;
	s32 r;
	s16 nx;
	s16 ny;
	s16 temp;
	r = sqrtf((arg0 * arg0) + (arg1 * arg1));
	if (r >= 2)
	{
		nx = arg0 + (arg0 * ((f32)(3.0 / r)));
		ny = arg1 + (arg1 * ((f32)(3.0 / r)));
		new_var = &terrainHeightmap;
		if (nx < -0x80)
		{
			nx = -0x80;
		}
		if (ny < -0x80)
		{
			ny = -0x80;
		}
		if (nx >= 0x80)
		{
			nx = 0x7F;
		}
		if (ny >= 0x80)
		{
			ny = 0x7F;
		}
		temp = ((*((u16 *)(*new_var + ny) + nx)) & 0x3F) - arg2;
		return temp;
	}
	return 0;
}

void func_80095BD4_A4B84(int arg0, unsigned char arg1, unsigned char arg2, unsigned char arg3)
{
	gDPPipeSync(displayListCursor++);
	gDPSetCycleType(displayListCursor++, 3 << 20);
	gDPSetColorImage(displayListCursor++, 0, G_IM_SIZ_16b, 320, K0_TO_PHYS(arg0));
	gDPSetFillColor(displayListCursor++, (GPACK_RGBA5551(arg1, arg2, arg3, 1) << 16) | GPACK_RGBA5551(arg1, arg2, arg3, 1));
	gDPPipeSync(displayListCursor++);
	gDPFillRectangle(displayListCursor++, 0, 0, displayWidth - 1, screenHeight - 1); 
	gDPSetCycleType(displayListCursor++, 0 << 20);
	gDPPipeSync(displayListCursor++);
}

// draws vehicle triangle icons on map
void func_80095D4C_A4CFC(s16 x, s16 y, u8 red, u8 green, u8 blue)
{
	Vtx_t *vtx1;
	Vtx_t *firstVertex;
	Vtx_t *rightVertex = NULL;
	Vtx_t *vtx0 = NULL;
	Vtx_t *vtx2 = NULL;
	s16 zero;

	if ((red != blue) || (green != 0)) {
		if ((((u8 (*)[64])texBlockMap)[((y >> 8) + 0x80) >> 2][((x >> 8) + 0x80) >> 2] & 0xF0) == 0) {
			return;
		}
	}

	vtx0 = &vertexCursor->v;
	x >>= 5;
	y = (0xFF - y) >> 5;
	vtx0->ob[0] = x - 7;
	vertexCursor++;
	vtx0->ob[1] = y - 0xE;
	vtx0->ob[2] = 0;
	vtx0->tc[0] = 0x400;
	vtx0->tc[1] = 0x400;

	vtx1 = &vertexCursor->v;
	vtx1->ob[0] = x + 7;
	vertexCursor++;
	vtx1->ob[1] = y - 0xE;
	zero = 0;
	vtx1->ob[2] = zero;
	vtx1->tc[zero] = 0x400;
	vtx1->tc[1] = zero;

	if (vtx2 == NULL) {
		vtx2 = &vertexCursor->v;
	}
	vtx2->ob[zero] = x;
	vertexCursor++;
	vtx2->ob[1] = y;
	vtx2->ob[2] = 0;
	vtx2->tc[zero] = zero;
	vtx2->tc[1] = 0x400;

	if (rightVertex == NULL) {
		rightVertex = vtx1;
	}
	vtx0->flag = (rightVertex->flag = (vtx2->flag = zero));
	vtx2->cn[0] = red;
	vtx1->cn[zero] = red;
	firstVertex = 0;
	if (!firstVertex) {
		firstVertex = vtx0;
	}
	vtx0->cn[0] = red;
	vtx0->cn[1] = (vtx1->cn[1] = (vtx2->cn[1] = green));
	vtx0->cn[2] = (vtx1->cn[2] = (vtx2->cn[2] = blue));
	vtx0->cn[3] = vtx1->cn[3] = vtx2->cn[3] = 0xFF;

	gSPVertex(displayListCursor++, K0_TO_PHYS(firstVertex), 3, 0);
	/* Keep the display-list cursor and first packet in the target registers. */
	if (green) {}
	if (red) {}
	gSP1Triangle(displayListCursor++, 0, 1, 2, 0);
	gDPPipeSync(displayListCursor++);
}

void func_80095F08_A4EB8(void) {
	s16* dst;
	u32 r0, r1;
	s16 tileType;
	s16 intensity;
	u16 height;
	s32 x;
	s32 y;
	s32 levelLimit;
	u32 i;

	s32 maskX;
	u32 outColor;
	s16 mapDark;
	s32 level4XMin;
	s32 level4YMin;
	s32 level4XMax;
	s32 level4YMax;
	s32 colorBase;
	f32 f30;
	f64 f28;
	f64 f26;
	f64 f24;
	f64 f22;

	dst = (s16*) D_8006AA6C;
	x = -0x80;
	y = -0x80;
	levelLimit = (waterLevel >> 5) & 0xFFFF;

	if (currentLevel == LEVEL_SIBERIA) {
		level4XMin = D_80147C30_156BE0[3][2].main.minX >> 8;
		level4XMax = D_80147C30_156BE0[3][2].main.maxX >> 8;
		level4YMin = D_80147C30_156BE0[3][2].main.minZ >> 8;
		level4YMax = D_80147C30_156BE0[3][2].main.maxZ >> 8;
	}

	i = levelLimit * 0 + 0x10000;
	if (i--) {
		i = (i & 0) + 0xFFFF;
		f30 = D_801424A8_151458[0];
		f28 = D_801424B0_151460[0];
		f26 = D_801424B8_151468[0];
		f24 = D_801424C0_151470[0];
		f22 = D_801424C8_151478[0];
		if (f26) {} if (f22) {}
		colorBase = 0x100;

		do {

			if (currentLevel == LEVEL_SIBERIA) {
				if ((x >= level4XMin) && (x < level4XMax) && (y >= level4YMin) && (y < level4YMax)) {
					levelLimit = 0x20;
				} else {
					levelLimit = 6;
				}
			}



			if (terrainHeightmap[y].objects[x].flag11) {
				u8 (*specialRow)[64];
				specialRow = &((u8 (*)[64])texBlockMap)[(y + 0x80) >> 2];
				outColor = ((*specialRow)[(x + 0x80) >> 2] & 0xF0) ? 0xFFDF : 0;
			} else {
				height = terrainHeightmap[y].objects[x].height;
				if (height < levelLimit) {
					u32 dist; f32 ratio; f32 ySquare;
					ySquare = (f32)(y * y);
					r1 = func_800038E0_44E0();
					r0 = r1 & 0xFF;
					r1 = (r1 & 0xFF00) >> 8;
					ratio = (f32) ((r0 + f22) / (r1 + f22));
					dist = (u32) ((f32) (x * x) * ratio) + (u32) (ySquare * ratio); if (dist < 0x14) {
						intensity = (s16) f26;
					} else {
						intensity = (s16) (f28 / dist);
					}

					if (intensity >= 0x12D) {
						intensity = 0x12C;
					}


					outColor = func_800959F0_A49A0((u16)(((intensity >> 3) * 0x10) >> 9), (u16)(((intensity >> 3) * 0x10) >> 9), (s16)((((intensity >> 2) * 0x10) + (intensity * 0xF0)) >> 9)) & 0xFFFF;
				} else {
					u8 (*maskRow)[64];
					maskRow = &((u8 (*)[64])texBlockMap)[(y + 0x80) >> 2];
					maskX = x + 0x80;
					if (terrainHeightmap[y].objects[x].terrainObject) {
						tileType = terrainHeightmap[y].objects[x].terrainType;
						if ((terrainHeightmap[y].objects[x].flag10 == 1) && (((tileType >= 4) && (tileType < 0xC)) || (tileType == 0xD))) {
							outColor = ((*maskRow)[maskX >> 2] & 0xF0) ? 0x528A : 0;
						} else {
							outColor = ((*maskRow)[maskX >> 2] & 0xF0) ? 0x8410 : 0;
						}
					} else {
						u32 ax; f32 ratio; f32 ySquare;
						u32 ay;
						ySquare = (f32)(y * y);
						r1 = func_800038E0_44E0();
						r0 = r1 & 0xFF;
						r1 = (r1 & 0xFF00) >> 8;
						ratio = (f32) ((r0 + f24) / (r1 + f24));

						ax = (u32) (((f32) (x * x) * ratio) + f30);
						ay = (u32) ((ySquare * ratio) + f30);
						if ((ax | ay) != 0) {
							intensity = (s16) (D_801424D0_151480[0] / (ax + ay));
						} else {
							intensity = (s16) D_801424D8_151488[0];
						}

						intensity += func_80095A6C_A4A1C(x, y, height);
						if (intensity < 0) {
							intensity = 0;
						}

						mapDark = (*maskRow)[maskX >> 2] & 0xF0;
						outColor = func_800959F0_A49A0((u16)((intensity * ((colorBase - mapDark) + (mapDark >> 2))) >> 8),
						intensity,
						(u16)((intensity * (0x100 - mapDark)) >> 7)) & 0xFFFF;
					}
				}
			}

			x += 1;
			*dst = outColor;
			dst++;

			if (!((x + 0x80) & 0x1F)) {
				y += 1;
				x -= 0x20;
				if (!((y + 0x80) & 0x1F)) {
					x += 0x20;
					y -= 0x20;
					if (x >= 0x80) {
						x = -0x80;
						y += 0x20;
					}
				}
			}
		} while (i--);
	}
}


void func_800966EC_A569C(OrbitCam *arg0, s16 arg1, s16 arg2, f32 arg3, s16 arg4) {
	Vtx_t *vtx0;
	Vtx_t *vtx1;
	Vtx_t *vtx2;
	Vtx_t *vtx3;
	s16 wave;
#ifndef BH_F3DEX3
	MapMarkerScratch *scratch;
#endif
	s32 absWave;
	s16 trig = 0;
	s32 mode;

	vtx0 = &vertexCursor->v;
	vertexCursor++;
	vtx1 = &vertexCursor->v;
	vertexCursor++;
	vtx2 = &vertexCursor->v;
	vertexCursor++;
	vtx3 = &vertexCursor->v;
	vertexCursor++;

	if (arg3 == 0.0f) {
		return;
	}

	arg1 >>= 5;
	arg2 >>= 5;
	arg3 *= 8.0f;

	mode = arg4;
	if (mode != 1) {
		mode += mode * 0;
	}
	if (mode) {}

	vtx1->ob[1] = -arg3;
	vtx0->ob[1] = -arg3;
	vtx2->ob[0] = -arg3;
	vtx0->ob[0] = -arg3;
	vtx3->ob[1] = arg3;
	vtx2->ob[1] = arg3;
	vtx3->ob[0] = arg3;
	vtx1->ob[0] = arg3;
	vtx0->ob[2] = vtx1->ob[2] = vtx2->ob[2] = vtx3->ob[2] = 0;

	switch (arg4) {
	case 4:
		wave = (((((f32) arg0->distance / 850.0f) * ((f32)sins(D_8013D50C_14C4BC) * (1.0 / 32768.0))) * 200.0));
		trig = coss(-D_80052B34->facing);
		if (wave >= 0) {
			absWave = wave;
		} else {
			absWave = -wave;
		}
		D_80052B40.unk0 = (arg1 - (((f32) absWave + arg3) * ((f32)trig * (1.0 / 32768.0))));

		trig = sins(-D_80052B34->facing);
		if (wave >= 0) {
			absWave = wave;
		} else {
			absWave = -wave;
		}

		D_80052B40.unk4 = 0;
		D_80052B48.unk0 = 0;
		D_80052B40.unk2 = (-arg2 - (((f32) absWave + arg3) * ((f32)trig * (1.0 / 32768.0))));
		D_80052B48.unk2 = (-0x4000 - D_80052B34->facing);
		D_80052B48.unk4 = 0;
		func_800039D0_45D0(&D_80052B40, (Unk80052B40 *)&D_80052B48, NULL, matrixCursor);
		D_8013D50C = (s16)D_8013D50C_14C4BC + 0x300;
		break;
	default:
		D_80052B40.unk0 = arg1;
		D_80052B40.unk2 = -arg2;
		D_80052B40.unk4 = 0;
		func_800039D0_45D0(&D_80052B40, NULL, NULL, matrixCursor);
	}

	gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_PUSH | G_MTX_MUL | G_MTX_MODELVIEW);

	vtx0->tc[0] = vtx2->tc[0] = vtx2->tc[1] = vtx3->tc[1] = 0;
	vtx0->tc[1] = vtx3->tc[0] = vtx1->tc[0] = vtx1->tc[1] = 0x800;

	gDPPipeSync(displayListCursor++);
#ifdef BH_F3DEX3
	gDPSetRenderMode(displayListCursor++,
	                 IM_RD | CVG_DST_FULL | FORCE_BL | GBL_c1(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_1MA),
	                 GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_1MA));
#else
	scratch = (MapMarkerScratch *)displayListCursor++; scratch->command[0] = (s32)0xB900031D; scratch->command[1] = 0x00504240;
#endif
	gSPVertex(displayListCursor++, K0_TO_PHYS(vtx0), 4, 0);
	gSP2Triangles(displayListCursor++, 0, 1, 2, 0, 2, 1, 3, 0);
	gDPPipeSync(displayListCursor++);
	gDPSetRenderMode(displayListCursor++, G_RM_AA_OPA_SURF, G_RM_AA_OPA_SURF2);
	gSPPopMatrix(displayListCursor++, G_MTX_MODELVIEW);
}

// Draw the shield wall around each linked group of points.
void func_80096BC4_A5B74(s16 arg0, s16 arg1)
{
	const ShieldWallLink *tile;
	const ShieldWallPoint *left;
	const ShieldWallPoint *right;
	Vtx *v0;
	Vtx *v1;
	Vtx *v2;
	Vtx *v3;
	s16 selectedGroup;
	s32 remaining;
	s32 tileCount;
	s32 phase;
	s16 redPhase;
	s16 bluePhase;
	s16 alpha;
	s16 coord;
	s32 period = 0x200;
	s32 invalidIndex = 0;
	const ShieldWallPoint (*wallPoints)[48] = &D_801475F0_1565A0[1];
	s16 height = 8;
	s32 maxChannel = 0x100;

	tile = D_801479B0_156960[currentLevel - 1];
	selectedGroup = func_800B0F20_BFED0(arg0, -arg1);
	remaining = 32;

	gDPPipeSync(displayListCursor++);
	gSPSetGeometryMode(displayListCursor++, G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH);
	gSPClearGeometryMode(displayListCursor++, G_CULL_BOTH | G_FOG | G_LIGHTING);
	gDPSetCycleType(displayListCursor++, G_CYC_1CYCLE);
	gDPSetCombineMode(displayListCursor++, G_CC_SHADE, G_CC_SHADE);
	gDPSetRenderMode(displayListCursor++, G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2);
	gSPTexture(displayListCursor++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_OFF);
	gDPSetTexturePersp(displayListCursor++, G_TP_NONE);
	gDPSetTextureLUT(displayListCursor++, G_TT_NONE);
	gDPPipeSync(displayListCursor++);

	tileCount = remaining--;
	// Keep the green limit in a register and the blue divisor immediate.
	--maxChannel;
	// Scale the wall height to vertex units.
	height *= 8;
	if (tileCount) {
		--wallPoints; --invalidIndex; --period; do {
			const ShieldWallLink *link = tile;

			if (link->startIdx != invalidIndex) {
				left = &wallPoints[currentLevel - 1][link->startIdx];
				right = &wallPoints[currentLevel - 1][link->endIdx];
				v0 = vertexCursor++;
				v1 = vertexCursor++;
				v2 = vertexCursor++;
				v3 = vertexCursor++;

				coord = left->x * 8;
				v1->v.ob[0] = coord;
				v0->v.ob[0] = coord;
				coord = -left->z * 8;
				v1->v.ob[1] = coord;
				v0->v.ob[1] = coord;
				coord = right->x * 8;
				v3->v.ob[0] = coord;
				v2->v.ob[0] = coord;
				coord = -right->z * 8;
				v3->v.ob[1] = coord;
				v2->v.ob[2] = 0;
				v2->v.ob[1] = coord;
				v0->v.ob[2] = v2->v.ob[2];
				v3->v.ob[2] = height;
				v1->v.ob[2] = v3->v.ob[2];

				if (((link - D_801479B0_156960[currentLevel - 1]) >> 3) == selectedGroup) {
					phase = D_8013D510_14C4C0 * 16;
					redPhase = coord = phase % period;
					bluePhase = (phase + 0x200) % 0x1FF;
					/* The zero terms and single-pass block preserve IDO phase lifetimes. */
					coord = ((redPhase >= 0x100) + bluePhase * 0) ? period - redPhase : coord;
					v0->v.cn[0] = v1->v.cn[0] = v2->v.cn[0] = v3->v.cn[0] = coord;
					coord = maxChannel - coord + redPhase * 0;
					v0->v.cn[1] = v1->v.cn[1] = v2->v.cn[1] = v3->v.cn[1] = coord;

					coord = (phase + 0x200) % 0x1FF;
					do {
						if (bluePhase >= 0x100) {
							coord = period - bluePhase;
						}
					} while (0);
					v0->v.cn[2] = v1->v.cn[2] = v2->v.cn[2] = v3->v.cn[2] = coord;
					alpha = 0xFF;
				} else {
					v0->v.cn[0] = v1->v.cn[0] = v2->v.cn[0] = v3->v.cn[0] = 0x8C;
					v0->v.cn[1] = v1->v.cn[1] = v2->v.cn[1] = v3->v.cn[1] = 0xBE;
					v0->v.cn[2] = v1->v.cn[2] = v2->v.cn[2] = v3->v.cn[2] = 0xFF;
					alpha = 0x46;
				}
				v0->v.cn[3] = v2->v.cn[3] = alpha;
				v1->v.cn[3] = v3->v.cn[3] = 0;
				gSPVertex(displayListCursor++, K0_TO_PHYS(v0), 4, 0);
				gSP2Triangles(displayListCursor++, 0, 1, 2, 0, 3, 1, 2, 0);
			}
			tile++;
		} while (remaining--);
	}

	gSPTexture(displayListCursor++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
	gSPSetGeometryMode(displayListCursor++, G_CULL_BACK);
	D_8013D510 = D_8013D510_14C4C0 + 1;
	gDPPipeSync(displayListCursor++);
}


void func_800970C0_A6070(void)
{
	Vtx *vtx0;
	Vtx *vtx1;
	Vtx *vtx2;
	Vtx *vtx3;
	u32 col;
	u32 row;
	int new_var;
	int x0;
	u32 x1;
	s32 y0;
	s32 y1;
	Gfx *gfx;
	gDPPipeSync(displayListCursor++);
	gSPClearGeometryMode(displayListCursor++, G_ZBUFFER | G_CULL_BOTH | G_LIGHTING);
	gDPSetRenderMode(displayListCursor++, (((((((0x8 | 0x40) | 0) | 0) | 0x2000) | (0 << 30)) | (0 << 26)) | (1 << 22)) | (1 << 18), (((((((0x8 | 0x40) | 0) | 0) | 0x2000) | (0 << 28)) | (0 << 24)) | (1 << 20)) | (1 << 16));
	gDPSetCombineMode(displayListCursor++, G_CC_DECALRGBA, G_CC_DECALRGBA);
	gSPTexture(displayListCursor++, 0x8000, 0x8000, 0, 0, 1);
	gDPSetTexturePersp(displayListCursor++, 1 << 19);
	gDPSetColorDither(displayListCursor++, 2 << 6);
	new_var = -0x20;
	gDPSetTextureFilter(displayListCursor++, 2 << 12);
	for (row = 0; row < 8; row++)
	{
		y1 = -((row - 4) << 8);
		y0 = y1;
		y0 = y0 - 0x100;
		for (col = 0; col < 8; col++)
		{
			x1 = col - 4;
			x0 = x1 << 8;
			x1 = x0 + 0x100;
			vtx0 = vertexCursor++;
			vtx1 = vertexCursor++;
			vtx2 = vertexCursor++;
			vtx3 = vertexCursor++;
			vtx0->v.ob[0] = x0;
			vtx0->v.ob[1] = y0;
			vtx0->v.ob[2] = 0;
			vtx1->v.ob[0] = x1;
			vtx1->v.ob[1] = y0;
			vtx1->v.ob[2] = 0;
			vtx2->v.ob[0] = x0;
			vtx2->v.ob[1] = y1;
			vtx2->v.ob[2] = 0;
			vtx3->v.ob[0] = x1;
			vtx3->v.ob[1] = y1;
			vtx3->v.ob[2] = 0;
			vtx0->v.tc[0] = new_var;
			vtx0->v.tc[1] = 0x7E0;
			vtx2->v.tc[0] = new_var;
			vtx2->v.tc[1] = new_var;
			vtx3->v.tc[0] = 0x7E0;
			vtx3->v.tc[1] = new_var;
			vtx1->v.tc[0] = 0x7E0;
			vtx1->v.tc[1] = 0x7E0;
			gfx = displayListCursor++;
			gDPSetTextureImage(gfx, 0, G_IM_SIZ_16b, 1, &((u16 *)D_8006AA6C)[((row << 3) + col) << 10]);
			gDPSetTile(displayListCursor++, 0, G_IM_SIZ_16b, 0, 0, 7, 0, 0x2, 0, 0, 0x2, 0, 0);
			gDPLoadSync(displayListCursor++);
			gDPLoadBlock(displayListCursor++, 7, 0, 0, 1023, (((1 << 11) + MAX(1, (32 * G_IM_SIZ_16b_BYTES) / 8)) - 1) / MAX(1, (32 * G_IM_SIZ_16b_BYTES) / 8));
			gDPPipeSync(displayListCursor++);
			gDPSetTile(displayListCursor++, 0, G_IM_SIZ_16b, 8, 0, 0, 0, 0x2, 0, 0, 0x2, 0, 0);
			gDPSetTileSize(displayListCursor++, 0, 0, 0, 124, 124);
			gSPVertex(gfx = displayListCursor++, ((u32)vtx0) & 0x1FFFFFFF, 4, 0);
			gSP1Triangle(gfx = displayListCursor++, 0, 1, 2, 0);
			gSP1Triangle(displayListCursor++, 2, 1, 3, 0);
		}
	}

	gDPPipeSync(displayListCursor++);
}

void func_80097444_A63F4(s16 arg0, s16 arg1) {
	Vtx_t *vtx0;
	Vtx_t *vtx1;
	Vtx_t *vtx2;
	Vtx_t *vtx3;

	s32 col;
	u32 row;
	s32 loopLimit;

	s32 xStep;
	s32 y;
	Unk80052B40 pos;
	Unk80052B40 base;
	s32 stepAbs;

	gDPPipeSync(displayListCursor++);
	gSPClearGeometryMode(displayListCursor++, G_ZBUFFER | G_CULL_BOTH | G_LIGHTING);
	gDPSetRenderMode(displayListCursor++, G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2);
	gDPSetCombineMode(displayListCursor++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
	gSPTexture(displayListCursor++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
	gDPSetTexturePersp(displayListCursor++, G_TP_PERSP);
	gDPSetColorDither(displayListCursor++, G_CD_NOISE);
	gDPSetTextureFilter(displayListCursor++, G_TF_BILERP);
	gDPSetPrimColor(displayListCursor++, 0, 0, 0xFF, 0, 0, 0x78);

	base.unk0 = 0;
	base.unk2 = arg0 + 0x4000;
	base.unk4 = arg1;

	for (row = 0; row < 9; row++) {
		if (row == 0) {
			loopLimit = 8;
			stepAbs = 4;
		} else {
			loopLimit = 1;
			stepAbs = 5;
		}

		y = ((4 - row) << 8) + 0x80;
		for (xStep = -stepAbs, col = 0; col < loopLimit; col++) {
			pos.unk0 = (xStep << 8) + 0x80;
			pos.unk2 = y;
			pos.unk4 = 0x32;

			func_800039D0_45D0(&pos, &base, NULL, (s32)matrixCursor);

			gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_PUSH | G_MTX_MUL | G_MTX_MODELVIEW);

			vtx0 = &vertexCursor->v;
			vertexCursor++;
			vtx1 = &vertexCursor->v;
			vertexCursor++;
			vtx2 = &vertexCursor->v;
			vertexCursor++;
			vtx3 = &vertexCursor->v;
			vertexCursor++;

			vtx0->ob[0] = -0x40;
			vtx0->ob[1] = -0x40;
			vtx0->ob[2] = 0;
			vtx1->ob[0] = 0x40;
			vtx1->ob[1] = -0x40;
			vtx1->ob[2] = 0;
			vtx2->ob[0] = -0x40;
			vtx2->ob[1] = 0x40;
			vtx2->ob[2] = 0;
			vtx3->ob[0] = 0x40;
			vtx3->ob[1] = 0x40;
			vtx3->ob[2] = 0;

			vtx0->tc[0] = -0x20;
			vtx0->tc[1] = 0x07E0;
			vtx2->tc[0] = -0x20;
			vtx2->tc[1] = -0x20;
			vtx3->tc[0] = 0x07E0;
			vtx3->tc[1] = -0x20;
			vtx1->tc[0] = 0x07E0;
			vtx1->tc[1] = 0x07E0;

			if (row == 0) {
				gDPLoadTextureBlock_4b(displayListCursor++, K0_TO_PHYS(((u32 *) D_8013D4CC_14C47C)[col]), G_IM_FMT_IA, 32, 32, 0, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
			} else {
				gDPLoadTextureBlock_4b(displayListCursor++, K0_TO_PHYS(((u32 *) D_8013D4E8_14C498)[row]), G_IM_FMT_IA, 32, 32, 0, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
			}

			gSPVertex(displayListCursor++, K0_TO_PHYS(vtx0), 4, 0);
			gSP1Triangle(displayListCursor++, 0, 1, 2, 0);
			gSP1Triangle(displayListCursor++, 2, 1, 3, 0);
			gSPPopMatrix(displayListCursor++, G_MTX_MODELVIEW);

			xStep++;
		}
	}

	gDPPipeSync(displayListCursor++);
}

// draw 3d adam on map
void func_80097994_A6944(void) {
	s32 translation[3];
	s16 mapPos[3];
	u16 scale[3];

	func_8000C790_D390(D_80157600.channels, (s16 *)D_8013D1B0_14C160, 0x10);

	translation[0] = 0;
	translation[2] = 0;
	translation[1] = (s32)(D_80157600.channels[0].posY * 65536.0f);
	mapPos[0] = D_80157600.channels[0].unk2 << 3;
	mapPos[1] = D_80157600.channels[0].unk4 << 3;
	mapPos[2] = D_80157600.channels[0].unk0 << 3;

	func_8000C81C_D41C(translation, mapPos, NULL, matrixCursor);

	gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_NOPUSH | G_MTX_MUL | G_MTX_MODELVIEW);
	gSPSegment(displayListCursor++, 0x06, func_80011FAC_12BAC(&D_1001B50));
	gSPSegment(displayListCursor++, 0x07, K0_TO_PHYS(matrixCursor));

	func_8000CC3C_D83C(D_80157600.channels, 0x10);

	{
		Mtx *matrix;
		scale[2] = 0x100;
		scale[1] = scale[2] & 0xFFFF;
		scale[0] = scale[2];
		matrix = matrixCursor;
		matrixCursor++;

		func_800039D0_45D0(NULL, NULL, (Unk80052B40 *)scale, (s32)matrix);
	}

	gSPDisplayList(displayListCursor++, K0_TO_PHYS(&D_10031E0));
	gDPPipeSync(displayListCursor++);
	gDPSetTextureLUT(displayListCursor++, G_TT_NONE);
}

// related to drawing 3d vehicles
void func_80097B74_A6B24(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4) {

	gSPLookAt(displayListCursor++, &D_801592A0);
	gDPPipeSync(displayListCursor++);
	gSPSetGeometryMode(displayListCursor++, G_CULL_BACK);

	if (currentLevel != LEVEL_JAVA || vehicleInstances[arg0].typeIndex != VEHICLE_JAVA_ZERO_STATIC) {
		func_80101EF4_110EA4(vehicleInstances[arg0].typeIndex, arg1, arg2, arg3, 0, 0x4000, (s32)arg4);
	}
}

void func_80097CB4_A6C64(OrbitCam *arg0, OrbitCam *arg1, OrbitCam *arg2, f32 arg3)
{
	s32 absDiff;
	arg2->distance = arg0->distance + ((s16)((arg1->distance - arg0->distance) * arg3));
	absDiff = (((arg1->yaw - arg0->yaw) >= 0) ? (arg1->yaw - arg0->yaw) : -(arg1->yaw - arg0->yaw));

	if (absDiff > 0x8000)
	{
		if (arg0->yaw < arg1->yaw)
		{
			arg2->yaw = arg0->yaw - ((s16)(((arg0->yaw - arg1->yaw) + 0xFFFF) * arg3));
		}
		else
		{
			arg2->yaw = arg0->yaw + ((s16)(((arg1->yaw - arg0->yaw) + 0xFFFF) * arg3));
		}
	}
	else
	{
		arg2->yaw = arg0->yaw + ((s16)((arg1->yaw - arg0->yaw) * arg3));
	}
	arg2->pitch = arg0->pitch + ((s16)((arg1->pitch - arg0->pitch) * arg3));
	arg2->targetX = arg0->targetX + ((arg1->targetX - arg0->targetX) * arg3);
	arg2->targetY = arg0->targetY + ((arg1->targetY - arg0->targetY) * arg3);
	arg2->targetZ = arg0->targetZ + ((arg1->targetZ - arg0->targetZ) * arg3);
}

static f32 mapEyeY;
static f32 mapEyeZ;

// US func_80097E1C_A6DCC (src: GUESS, medium)
// EU func_80097E4C_A792C
void SetupMapCameraMatrices(OrbitCam *cam) {
	u16 perspNorm;
	Gfx *normalize, *projection0, *projection1, *view0, *view1, *model0, *model1;
	s16 temp;

	temp = coss(cam->yaw);
	D_8014ED0C = (f32)(((((f32)sins(cam->pitch) * (1.0 / 32768.0)) * ((f32)temp * (1.0 / 32768.0))) * cam->distance) + cam->targetX);

	temp = sins(cam->yaw);
	mapEyeY = (f32)(((((f32)sins(cam->pitch) * (1.0 / 32768.0)) * ((f32)temp * (1.0 / 32768.0))) * cam->distance) + cam->targetY);

	mapEyeZ = (f32)((((f32)coss(cam->pitch) * (1.0 / 32768.0)) * cam->distance));

	guPerspective(matrixCursor, &perspNorm, (f32)D_80149404, 1.0f, 25.0f, 2000.0f, 1.0f);
#ifdef BH_F3DEX3
	gSPPerspNormalize(normalize = displayListCursor++, perspNorm);
	gSPMatrix(projection0 = displayListCursor++, K0_TO_PHYS(matrixCursor), G_MTX_LOAD | G_MTX_PROJECTION | G_MTX_NOPUSH);
	gSPMatrix(projection1 = D_8005BB30++, K0_TO_PHYS(matrixCursor++), G_MTX_LOAD | G_MTX_PROJECTION | G_MTX_NOPUSH);
#else
	normalize = displayListCursor++; normalize->words.w0 = 0xBC00000E; normalize->words.w1 = (u32)&perspNorm;
	projection0 = displayListCursor++; projection0->words.w0 = 0x01030040; projection0->words.w1 = K0_TO_PHYS(matrixCursor);
	projection1 = D_8005BB30++; projection1->words.w0 = 0x01030040; projection1->words.w1 = K0_TO_PHYS(matrixCursor++);
#endif

	guLookAt(matrixCursor, D_8014ED0C, mapEyeY, mapEyeZ, cam->targetX, cam->targetY, cam->targetZ, 0.0f, 0.0f, 1.0f);
#ifdef BH_F3DEX3
	gSPMatrix(view0 = displayListCursor++, K0_TO_PHYS(matrixCursor), G_MTX_MUL | G_MTX_PROJECTION | G_MTX_NOPUSH);
	gSPMatrix(view1 = D_8005BB30++, K0_TO_PHYS(matrixCursor++), G_MTX_MUL | G_MTX_PROJECTION | G_MTX_NOPUSH);
	gSPMatrix(model0 = displayListCursor++, K0_TO_PHYS(&D_80031160), G_MTX_LOAD | G_MTX_MODELVIEW | G_MTX_NOPUSH);
	gSPMatrix(model1 = D_8005BB30++, K0_TO_PHYS(&D_80031160), G_MTX_LOAD | G_MTX_MODELVIEW | G_MTX_NOPUSH);
#else
	view0 = displayListCursor++; view0->words.w0 = 0x01010040; view0->words.w1 = K0_TO_PHYS(matrixCursor);
	view1 = D_8005BB30++; view1->words.w0 = 0x01010040; view1->words.w1 = K0_TO_PHYS(matrixCursor++);
	model0 = displayListCursor++; model0->words.w0 = 0x01020040; model0->words.w1 = K0_TO_PHYS(&D_80031160);
	model1 = D_8005BB30++; model1->words.w0 = 0x01020040; model1->words.w1 = K0_TO_PHYS(&D_80031160);
#endif
}

void func_8009811C_A70CC(void)
{
  s32 var_a2;
  f32 temp_f2;
  static f32 D_8014ED18;
  static f32 D_8014ED1C;
  static f32 D_8014ED20;
  static f32 D_8014ED24;
  static f32 D_8014ED28;
  static u8 D_8014ED2C[1];
  static u8 D_8014ED2D;
  static s16 D_8014ED2E;
  static s16 D_8014ED30;
  static s16 D_8014ED32;
  static s32 D_8014ED34;
  static s16 D_8014ED38;
  static Unk80146688 *D_8013D524_14C4D4 = NULL;
  static Unk80146688 *D_8013D528_14C4D8 = NULL;
  static u32 D_8013D52C_14C4DC = 0xFFFFFFFF;
  static u32 D_8013D530_14C4E0 = 0xFFFFFFFF;
  static s16 D_8013D534_14C4E4 = 0;
  static u32 D_8013D538_14C4E8[2] = { 0x00000000, 0x00000000 };
  OrbitCam overviewCamera;
  OrbitCam playerCamera;
  OrbitCam stageMarkerCamera;
  OrbitCam stageCameras[5];
  OrbitCam interpolatedCamera;
  union { const Unk14C280Entry *bounds; Unk80146688 *zone; } mapRecord;
  struct MapCameraPair
  {
    OrbitCam *destination;
    OrbitCam *source;
  } transition;
  s32 framesRemaining;
  struct MapCameraPair *cameraTransition = &transition;
  union { u16 *texels; AlienInstance *alien; VehicleInstance *vehicle; } mapObject;
  u8 *mapMode;
  Unk80146688 *selectedZone;
  OrbitCam *activeCamera;
  OrbitCam *nextCamera;
  f32 var_f12;
  f64 temp_f0_3;
  f64 temp_f22;
  s32 temp_v0;
  u32 mapFlags;
  s32 markerPulse;
  s16 one;
  Unk80052B40 vec2DC;
  Unk80052B40 vec2D4;
  Unk80052B40 vec2CC;
  f32 sp2C8;
  s32 temp_t3;
  f32 panX;
  f32 panY;
  f32 blend;
  Unk80052B40 sp2B0;
  s32 revealFrame;
  Unk80052B40 sp2A4;
  s32 var_t0;
  s32 sp2A0;
  s32 mapIndex;
  s32 var_a1;
  struct 
  {
    f32 y;
    f32 x;
  } proposed;
  s32 mapCursor;
  union {
    s32 state;
    u32 bits;
  } mapLock;
  s16 boundsY;
  s8 zoneCount;
  u8 markerBrightness;
  s32 sp27C;
  s32 boundsX;
  s32 temp_a1;
  union { s32 distance; Unk80146688 *zone; } scan;
  s32 cameraExtent;
  s32 index;
  s32 mapDelta;
  framesRemaining = 110;
  one = 1;
  selectedZone = NULL;
  markerPulse = 0;
  sp2B0 = D_8013D514_14C4C4;
  revealFrame = 0;
  sp2A4 = D_8013D51C_14C4CC;
  mapFlags = 0;
  D_8004D14C = 0;
  D_8014ED00 = -1;
  mapRecord.bounds = &D_8013D2D0_14C280.entries[((currentLevel * 5) + currentShieldWallIndex) - 5];
  sp27C = 0;
  overviewCamera.distance = mapRecord.bounds->unk8;
  overviewCamera.pitch = 0x384;
  overviewCamera.yaw = -0x4000;
  overviewCamera.targetZ = 0.0f;
  if (D_8014ED04 != 0x186A0)
  {
    mapFlags = 0x20;
  }
  cameraExtent = mapRecord.bounds->unk4;
  if ((cameraExtent > 0) || (mapRecord.bounds->unk6 > 0))
  {
    if (cameraExtent > 0)
    {
      boundsX = mapRecord.bounds->unk0;
      sp2A0 = (D_80052B34->positionX >> 7) - boundsX;
      temp_t3 = MIN(sp2A0, cameraExtent);
      overviewCamera.targetX = ((temp_t3 < 0) ? (0) : ((mapDelta = MIN(sp2A0, cameraExtent)), mapDelta)) + boundsX;
      overviewCamera.targetY = mapRecord.bounds->unk2;
    }
    else
    {
      sp2A0 = ((-D_80052B34->positionZ) >> 7) - mapRecord.bounds->unk2;
      overviewCamera.targetX = mapRecord.bounds->unk0;
      cameraExtent = mapRecord.bounds->unk6;
      temp_t3 = MIN(sp2A0, cameraExtent);
      overviewCamera.targetY = ((temp_t3 < 0) ? (0) : ((mapDelta = MIN(sp2A0, cameraExtent)), mapDelta)) + mapRecord.bounds->unk2;
    }
  }
  else
  {
    overviewCamera.targetX = mapRecord.bounds->unk0;
    overviewCamera.targetY = mapRecord.bounds->unk2;
  }
  playerCamera.distance = 0x50;
  playerCamera.yaw = 0x8000 - D_80052B34->facing;
  playerCamera.pitch = 0x2710;
  activeCamera = &playerCamera;
  playerCamera.targetX = D_80052B34->positionX >> 7;
  playerCamera.targetY = (-D_80052B34->positionZ) >> 7;
  playerCamera.targetZ = 0.0f;
  stageMarkerCamera = overviewCamera;
  stageMarkerCamera.distance = 0x154;
  for (mapCursor = 0; mapCursor < 5; mapCursor++)
  {
    mapRecord.bounds = &D_8013D2D0_14C280.entries[((currentLevel * 5) + mapCursor) - 5];
    stageCameras[mapCursor].distance = mapRecord.bounds->unk8;
    stageCameras[mapCursor].pitch = 0x384;
    stageCameras[mapCursor].yaw = -0x4000;
    stageCameras[mapCursor].targetX = mapRecord.bounds->unk0;
    stageCameras[mapCursor].targetY = mapRecord.bounds->unk2;
    stageCameras[mapCursor].targetZ = 0.0f;
  }

  D_8014ED0C = 0.0f;
  var_f12 = overviewCamera.distance;
  mapEyeY = overviewCamera.targetY - var_f12;
  mapEyeZ = var_f12 + overviewCamera.targetZ;
  D_8014ED2D = 1;
  D_8014ED2C[0] = 1;
  D_8014ED28 = 0.0f;
  D_8014ED30 = -1;
  D_8014ED1C = 0.0f;
  D_8014ED18 = 0.0f;
  D_8014ED34 = 1;
  D_8014ED2E = 0x3FFF;
  D_8014ED32 = 0;
  EndAndSubmitDisplayList();
  BeginDisplayList();
  func_80095F08_A4EB8();
  EndAndSubmitDisplayList();
  BeginDisplayList();
  CopyFramebuffer(D_8005BB48[D_80031B84_32784], D_8005BB48[1 - D_80031B84_32784]);
  EndAndSubmitDisplayList();
  setProjectionDimensions(displayWidth, screenHeight);
  setGameplayResolution();
  func_8000E4C4_F0C4(0);
  mapLock.state = 1;
  ClearTextBuffer();
  if (D_8014ED00 != 0x18)
  {
    mapFlags |= 1;
  }
  temp_f22 = 0.1;
  while (1)
  {
    var_a1 = framesRemaining;
    if (var_a1 == 0) {}
    if (var_a1 == 1)
    {
      D_80052ACC = 1;
      D_8014ED2C[0] = 3;
      interpolatedCamera.distance = playerCamera.distance;
      interpolatedCamera.yaw = playerCamera.yaw;
      interpolatedCamera.pitch = playerCamera.pitch;
      cameraTransition->source = &playerCamera;
      cameraTransition->destination = &stageMarkerCamera;
      D_8004802C = 1;
      activeCamera = &interpolatedCamera;
      interpolatedCamera.targetX = playerCamera.targetX;
      interpolatedCamera.targetY = playerCamera.targetY;
      interpolatedCamera.targetZ = playerCamera.targetZ;
      sp2A0 = (D_8013D3CC_14C37C[currentLevel - 1] + currentObjective) & 0xFF;
      D_8014ED2E = 0; PlayDialogue(D_8013D3D4_14C384[sp2A0].music);
    }
    if (var_a1 == 0)
    {
      ClearTextBuffer();
      if (activeCamera == (&interpolatedCamera))
      {
        boundsY = sins(D_8014ED2E);
        nextCamera = cameraTransition->destination;
        func_80097CB4_A6C64(cameraTransition->source, nextCamera, &interpolatedCamera, ((f32) boundsY) * (1.0 / 32768.0));
        if ((D_8014ED2E += 0x200) >= 0x3FFF)
        {
          activeCamera = nextCamera;
          if (nextCamera == (&overviewCamera))
          {
            mapLock.state = 0;
          }
        }
        temp_a1 = D_8014ED2C[0];
        if (temp_a1 == 3)
        {
          temp_a1 = (((f32) D_8014ED2E) / 16384) * 500.0;
          func_80014208_14E08(D_8014ED38, temp_a1, 0x40);
        }
        else
        {
          if (one == temp_a1)
          {
            temp_a1 = (1.0 - (((f32) D_8014ED2E) / 16384)) * 500.0;
            func_80014208_14E08(D_8014ED38, temp_a1, 0x40);
          }
        }
      }
      else
      {
        func_80015860_16460(D_8014ED38);
        if ((isButtonNewlyPressed(0, 0x20U) != 0) && (currentLevel < LEVEL_COMET))
        {
          interpolatedCamera.distance = activeCamera->distance;
          interpolatedCamera.yaw = activeCamera->yaw;
          interpolatedCamera.pitch = activeCamera->pitch;
          interpolatedCamera.targetX = activeCamera->targetX;
          interpolatedCamera.targetY = activeCamera->targetY;
          interpolatedCamera.targetZ = activeCamera->targetZ;
          D_8014ED34 = 0;
          D_8014ED2D = D_8014ED2C[0];
          D_8014ED30 = D_8014ED30 + 1;
          cameraTransition->source = activeCamera;
          activeCamera = &interpolatedCamera;
          selectedZone = NULL;
          mapLock.state = 1;
          D_8014ED2E = 0;
          PlaySound2D(0x3C);
          if ((D_8014ED30 == 5) || (D_8013D2D0_14C280.entries[((currentLevel * 5) + D_8014ED30) - 5].unk8 == 0))
          {
            D_8014ED30 = -1;
            cameraTransition->destination = &overviewCamera;
            D_8014ED2C[0] = 0;
          }
          else
          {
            cameraTransition->destination = &stageCameras[D_8014ED30];
            D_8014ED2C[0] = 2;
          }
        }
        if (currentControllerStates->button & 0x10)
        {
          temp_a1 = D_8014ED2C[0];
        }
        else
        {
          temp_a1 = D_8014ED2C[0];
          if ((temp_a1 == 0) || (temp_a1 == 2))
          {
            sp2A0 = activeCamera->distance * 2;
            panX = (currentControllerStates->stick_x * sp2A0) / 4000.0;
            panY = (currentControllerStates->stick_y * sp2A0) / 4000.0;
            sp2C8 = ((f32) coss(activeCamera->yaw)) * (1.0 / 32768.0);
            var_f12 = ((f32) sins(activeCamera->yaw)) * (1.0 / 32768.0);
            temp_f2 = activeCamera->targetX;
            temp_a1 = D_8014ED2C[0];
            proposed.x = temp_f2 - ((var_f12 * panX) - (sp2C8 * panY));
            var_f12 = (sp2C8 * panX) - (var_f12 * panY);
            proposed.y = activeCamera->targetY + var_f12;
            if (temp_a1 == 0)
            {
              sp2C8 = proposed.y;
              activeCamera->targetX = proposed.x;
              activeCamera->targetY = sp2C8;
              if ((mapLock.state == 1) && ((((currentControllerStates[0].stick_x < (-1)) || (currentControllerStates[0].stick_x >= 2)) || (currentControllerStates[0].stick_y < (-1))) || (currentControllerStates[0].stick_y >= 2)))
              {
                mapLock.state = 0;
              }
            }
            else
            {
              sp2C8 = proposed.y;
              mapRecord.bounds = &D_8013D2D0_14C280.entries[((currentLevel * 5) + D_8014ED30) - 5];
              scan.distance = (boundsX = mapRecord.bounds->unk0) + mapRecord.bounds->unk4;
              if ((((temp_t3 = MIN(boundsX, scan.distance)), (temp_t3 <= temp_f2)) && (temp_f2 <= ((mapDelta = MAX(boundsX, scan.distance)), mapDelta))) ? (1) : (0))
              {
                boundsY = mapRecord.bounds->unk2;
                temp_v0 = boundsY + mapRecord.bounds->unk6;
                sp2A0 = MIN(boundsY, temp_v0);
                sp2A0 = ((sp2A0 <= activeCamera->targetY) && ((sp2A0 = MAX(boundsY, temp_v0)), (activeCamera->targetY <= sp2A0))) ? (1) : (0);
                if (sp2A0)
                {
                  if ((((temp_t3 = MIN(boundsX, scan.distance)), (temp_t3 <= proposed.x)) && (proposed.x <= ((mapDelta = MAX(boundsX, scan.distance)), mapDelta))) ? (1) : (0))
                  {
                    activeCamera->targetX = proposed.x;
                    temp_v0 = mapRecord.bounds->unk6 + (boundsY = mapRecord.bounds->unk2);
                  }
                  if ((((temp_t3 = MIN(boundsY, temp_v0)), (temp_t3 <= sp2C8)) && (sp2C8 <= ((mapDelta = MAX(boundsY, temp_v0)), mapDelta))) ? (1) : (0))
                  {
                    activeCamera->targetY = sp2C8;
                  }
                }
              }
            }
          }
        }
        if ((temp_a1 != 2) && (temp_a1 != 3))
        {
          if (currentControllerStates->button & 8)
          {
            activeCamera->distance -= 0xF;
          }
          if (currentControllerStates->button & 4)
          {
            activeCamera->distance += 0xF;
          }
        }
        if ((temp_f2 = activeCamera->targetX) < (-256.0f))
        {
          activeCamera->targetX = -256.0f;
        }
        if ((temp_f2 = activeCamera->targetX) > 256.0f)
        {
          activeCamera->targetX = 256.0f;
        }
        if (activeCamera->targetY < (-256.0f))
        {
          activeCamera->targetY = -256.0f;
        }
        if (activeCamera->targetY > 256.0f)
        {
          activeCamera->targetY = 256.0f;
        }
        if (activeCamera == (&overviewCamera))
        {
          sp2A0 = activeCamera->distance;
          if (MIN(0x352, sp2A0) < 0x78)
          {
            activeCamera->distance = 0x78;
          }
          else
          {
            temp_t3 = MIN(0x352, sp2A0);
            activeCamera->distance = temp_t3;
          }
        }
        if (activeCamera == (&playerCamera))
        {
          sp2A0 = activeCamera->distance;
          if (MIN(0x12C, sp2A0) < 0x50)
          {
            activeCamera->distance = 0x50;
          }
          else
          {
            temp_t3 = MIN(0x12C, sp2A0);
            activeCamera->distance = temp_t3;
          }
        }
        mapMode = D_8014ED2C;
        if ((isButtonNewlyPressed(0, 0x8000U) != 0) && ((temp_a1 = mapMode[0]) != 2))
        {
          D_8014ED2D = D_8014ED2C[0];
          if (one == D_8014ED2C[0])
          {
            D_8014ED2C[0] = 3;
          }
          else
            if (temp_a1 == 0)
          {
            D_8014ED2C[0] = 1;
          }
          else
          {
            D_8014ED2C[0] = 0;
          }
          PlaySound2D(0xC3);
          interpolatedCamera.distance = activeCamera->distance;
          temp_a1 = D_8014ED2C[0];
          interpolatedCamera.yaw = activeCamera->yaw;
          interpolatedCamera.pitch = activeCamera->pitch;
          interpolatedCamera.targetX = activeCamera->targetX;
          interpolatedCamera.targetY = activeCamera->targetY;
          interpolatedCamera.targetZ = activeCamera->targetZ;
          cameraTransition->source = activeCamera;
          activeCamera = &interpolatedCamera;
          D_8014ED2E = 0;
          if (temp_a1 == 0)
          {
            mapLock.bits = 1U; cameraTransition->destination = &overviewCamera;
            selectedZone = NULL;
            func_80018D14_19914();
            D_8014ED34 = 1;
            D_8013D528_14C4D8 = 0;
            D_8004802C = 0;
          }
          else
            if (one == temp_a1)
          {
            cameraTransition->destination = &playerCamera;
            func_80018D14_19914();
            D_8014ED34 = 0;
            D_8013D528_14C4D8 = selectedZone;
            selectedZone = NULL;
            D_8014ED1C = D_8014ED18;
            D_8014ED18 = 0.0f;
            D_8004802C = 0;
          }
          else
          {
            cameraTransition->destination = &stageMarkerCamera;
            D_8014ED34 = 0;
            D_8013D528_14C4D8 = selectedZone;
            D_8014ED1C = D_8014ED18;
            selectedZone = NULL;
            D_8014ED18 = 0.0f;
            sp2A0 = (D_8013D3CC_14C37C[currentLevel - 1] + currentObjective) & 0xFF;
            PlayDialogue(D_8013D3D4_14C384[sp2A0].music);
            D_8004802C = 1;
          }
        }
      }
    }
    if (((isButtonNewlyPressed(0, 0x10U) != 0) && (mapFlags & 4)) && (D_8014ED2C[0] == 0))
    {
      if (mapFlags & 0x20)
      {
        D_8014ED04 = 0x186A0;
        mapFlags &= ~0x20;
      }
      else
      {
        D_8014ED04 = ((s16) ((s32) activeCamera->targetX)) * 128;
        D_8014ED08 = ((s16) ((s32) (-activeCamera->targetY))) * 128;
        mapFlags |= 0x20;
      }
      PlaySound2D(0x14F);
    }
    BeginDisplayList();
    if (framesRemaining < 0x32)
    {
      gSPDisplayList(displayListCursor++, ((u32) D_800311A8) & 0x1FFFFFFF);
      gDPPipeSync(displayListCursor++);
      gDPSetCycleType(displayListCursor++, G_CYC_FILL);
      gDPSetColorImage(displayListCursor++, 0, G_IM_SIZ_16b, 320, (u32) (&zBufferPhysical));
      gDPSetFillColor(displayListCursor++, 0xFFFCFFFC);
      gDPFillRectangle(displayListCursor++, 0, 0, displayWidth - 1, screenHeight - 1);
      gDPSetCycleType(displayListCursor++, G_CYC_1CYCLE);
      gDPPipeSync(displayListCursor++);
      gDPSetDepthImage(displayListCursor++, (u32) (&zBufferPhysical));
    }
    func_80095BD4_A4B84(D_8005BB48[D_80031B84_32784], 0x28U, 0xFU, 0x1AU);
    SetupMapCameraMatrices(activeCamera);
    sp2A0 = revealFrame;
    if (sp2A0 >= 0x10)
    {
      if (sp2A0 < 0x20)
      {
        if (revealFrame) { }
        var_a2 = sp2A0 - 16;
        sp2A0 = var_a2 << 4;
        D_80052B50.unk0 = sp2A0;
        D_80052B50.unk2 = sp2A0;
        D_80052B50.unk4 = sp2A0;
        func_800039D0_45D0(NULL, NULL, &D_80052B50, matrixCursor);
        gSPMatrix(displayListCursor++, ((u32) (matrixCursor++)) & 0x1FFFFFFF, (G_MTX_NOPUSH | G_MTX_MUL) | G_MTX_MODELVIEW);
      }
      func_800970C0_A6070();
    }
    if ((revealFrame >= 0x20) && (revealFrame < 0x61))
    {
      var_a1 = revealFrame - 0x20;
      var_t0 = var_a1 >> 3;
      mapCursor = var_a1 & 7;
      mapIndex = 8;
      while (mapIndex--)
      {
        mapObject.texels = &(&(&((u16 *) D_8006AA6C)[mapIndex << 13])[var_t0 * 1024])[mapCursor * 4];
        mapObject.texels[0] |= 0x7800;
        mapObject.texels[1] |= 0x7800;
        mapObject.texels = &mapObject.texels[3];
        mapObject.texels[-1] |= 0x7800;
        mapObject.texels[0] |= 0x7800;
      }

      mapIndex = 8;
      while (mapIndex--)
      {
        mapObject.texels = &(&(&((u16 *) D_8006AA6C)[mapIndex << 10])[var_t0 * 8192])[mapCursor * (4 * 32)];
        mapObject.texels[0] |= 0x7800;
        mapObject.texels[32] |= 0x7800;
        mapObject.texels = &mapObject.texels[3 * 32];
        mapObject.texels[-32] |= 0x7800;
        mapObject.texels[0] |= 0x7800;
      }

    }
    if (framesRemaining == 0 && activeCamera == &overviewCamera && mapLock.state == 0)
    {
      boundsX = 0x40;
      zoneCount = D_80146680_155630[currentLevel - 1];
      if (zoneCount > 0)
      {
        scan.zone = D_80146688_155638[currentLevel - 1];
        temp_v0 = 0;
        var_t0 = zoneCount * (s32) sizeof(*scan.zone);
        do
        {
          /* IDO 5.3 needs this expression to keep the current zone and the advancing cursor in separate registers. */
          mapRecord.zone = ((activeCamera ? 0 : 0) || 0) ? NULL : scan.zone;
          sp2A0 = !activeCamera->distance;
          sp2A0 = !activeCamera->yaw;
          sp2A0 = !D_80052B34->positionX;
          sp2A0 = !currentLevel;
          temp_a1 = mapRecord.zone->unk0 - activeCamera->targetX / 2;
          mapDelta = mapRecord.zone->unk1 + activeCamera->targetY / 2;
          temp_t3 = MAX(temp_a1, -temp_a1);
          var_a2 = (temp_t3 > MAX(mapDelta, -mapDelta)) ? ((mapDelta = MAX(temp_a1, -temp_a1)), mapDelta) : MAX(mapDelta, -mapDelta);
          if (var_a2 < boundsX)
          {
            boundsX = var_a2;
            selectedZone = mapRecord.zone;
          }
          temp_v0 += (s32) sizeof(*scan.zone);
          scan.zone++;
        }
        while (temp_v0 < var_t0);
      }
      if (boundsX) { }
      if (selectedZone != D_8013D524_14C4D4)
      {
        D_8013D528_14C4D8 = D_8013D524_14C4D4;
        D_8014ED1C = D_8014ED18;
        D_8014ED18 = 0.0f;
      }
      if (boundsX) { }
      D_8013D524_14C4D4 = selectedZone;
    }
    if (framesRemaining == 0)
    {
      if (D_8014ED34 == 1)
      {
        D_8014ED32 = MAX(0, D_8014ED32 - 4);
      }
      else
      {
        D_8014ED32 = MIN(0x3C, D_8014ED32 + 4);
      }
      if (((D_8014ED34 == 0) && (D_8014ED32 == 0x3C)) && ((D_8014ED2C[0] == 2) || (D_8014ED2D == 2)))
      {
        D_8014ED34 = 1;
      }
      if (D_8014ED34 == 0)
      {
        drawText("%Y", D_8014ED32 * 4);
      }
      else
      {
        drawText("%Y", D_8014ED32 * 4);
      }
      if (((D_8014ED2D == 2) || (D_8014ED34 != 0)) && ((D_8014ED2C[0] == 2) || ((D_8014ED2D == 2) && (D_8014ED34 == 0))))
      {
        drawText("%C%a", 0, 0xFF, 0xE1, 0xFF);
        if (D_8014ED30 == (-1))
        {
          drawText("%@%s", 0x80, 8, "Generator Stage");
        }
        else
          if (1 == D_8014ED34)
        {
          mapIndex = D_8014ED30;
          if ((mapIndex == 4) || (D_8013D2D0_14C280.entries[((currentLevel * 5) + mapIndex) - 4].unk8 == 0))
          {
            drawText("%@%s", 0x80, 8, "Generator Stage");
          }
          else
          {
            drawText("%@%s%d", 0x80, 8, "Stage ", D_8014ED30 + 1);
          }
        }
        else
        {
          drawText("%@%s%d", 0x80, 8, "Stage ", D_8014ED30);
        }
      }
      else
        if ((D_8013D528_14C4D8 != 0) && ((D_8014ED1C > 0.0f) || (one == D_8014ED2C[0])))
      {
        switch (D_8013D528_14C4D8->unk3)
        {
          case 0:
            drawText("%C", 0xFF, 0xFF, 0);
            temp_a1 = D_8014ED2C[0];
            break;

          case 1:
            drawText("%C", 0xFF, 0xFF, 0xFF);
            temp_a1 = D_8014ED2C[0];
            break;

          case 2:
            drawText("%C", 0xFF, 0, 0);
            temp_a1 = D_8014ED2C[0];
            break;

          default:
            temp_a1 = D_8014ED2C[0];
            break;

        }

        if (one == temp_a1)
        {
          drawText("%a", 0xFF);
        }
        else
        {
          drawText("%a", (s32) (D_8014ED1C * 255.0f));
        }
        drawText("%@%s", 0x80, 8, D_8013D528_14C4D8->name);
      }
      else
        if (selectedZone != NULL)
      {
        switch (selectedZone->unk3)
        {
          case 0:
            drawText("%C", 0xFF, 0xFF, 0);
            break;

          case 1:
            drawText("%C", 0xFF, 0xFF, 0xFF);
            break;

          case 2:
            drawText("%C", 0xFF, 0, 0);
            break;

        }

        if ((s16)framesRemaining) {}
        drawText("%a", (s32) (D_8014ED18 * 255.0f));
        drawText("%@%s", 0x80, 8, selectedZone->name);
      }
    }
    var_a1 = framesRemaining;
    if (var_a1 < 0x32)
    {
      func_80097444_A63F4(activeCamera->yaw, activeCamera->pitch);
    }
    if (var_a1 == 0)
    {
      mapFlags |= 4;
      if ((selectedZone != NULL) || (D_8013D528_14C4D8 != NULL))
      {
        gDPLoadTextureBlock_4b(displayListCursor++, (u32) D_1010A80, 4, 32, 32, 0, 0 | 0x2, 0 | 0x2, 0, 0, 0, 0);
        gDPSetCombineLERP(displayListCursor++, 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0);
        gDPSetRenderMode(displayListCursor++, G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2);
        if (selectedZone != NULL)
        {
          if (0.0f == D_8014ED1C)
          {
            temp_f0_3 = D_8014ED18 + temp_f22;
            D_8014ED18 = (temp_f0_3 < 1.0) ? (temp_f0_3) : (1.0);
          }
          if (D_8014ED18 == 0.5)
          {
            PlaySound2D(0x91);
          }
          switch (selectedZone->unk3)
          {
            case 0:
              gDPSetPrimColor(displayListCursor++, 0, 0, 0xFF, 0xFF, 0x00, 0x96);
              break;

            case 1:
              gDPSetPrimColor(displayListCursor++, 0, 0, 0xFF, 0xFF, 0xFF, 0x96);
              break;

            case 2:
              gDPSetPrimColor(displayListCursor++, 0, 0, 0xFF, 0x00, 0x00, 0x96);
              break;

          }

          func_800966EC_A569C(NULL, selectedZone->unk0 * 256, selectedZone->unk1 * 256, selectedZone->unk2 * D_8014ED18, 1);
        }
        if ((D_8013D528_14C4D8 != 0) && (D_8014ED1C > 0.0f))
        {
          temp_f0_3 = D_8014ED1C;
          D_8014ED1C = (temp_f22 < temp_f0_3) ? (temp_f0_3 - temp_f22) : (0.0);
          switch (D_8013D528_14C4D8->unk3)
          {
            case 0:
              gDPSetPrimColor(displayListCursor++, 0, 0, 0xFF, 0xFF, 0x00, 0x96);
              break;

            case 1:
              gDPSetPrimColor(displayListCursor++, 0, 0, 0xFF, 0xFF, 0xFF, 0x96);
              break;

            case 2:
              gDPSetPrimColor(displayListCursor++, 0, 0, 0xFF, 0x00, 0x00, 0x96);
              break;

          }

          func_800966EC_A569C(NULL, D_8013D528_14C4D8->unk0 * 256, D_8013D528_14C4D8->unk1 * 256, D_8013D528_14C4D8->unk2 * D_8014ED1C, 1);
        }
      }
    }
    {
      gDPPipeSync(displayListCursor++);
      gDPSetCombineMode(displayListCursor++, G_CC_SHADE, G_CC_SHADE);
      var_a1 = 0xFF;
      while (var_a1--)
      {
        mapObject.alien = &alienInstances[var_a1];
        if ((((mapObject.alien->typeIndex >= ALIEN_HCU) && (mapObject.alien->hitPoints > 0)) && (mapObject.alien->typeIndex != ALIEN_PROCESSOR)) && (mapObject.alien->typeIndex != ALIEN_SHIELD_GENERATOR))
        {
          func_80095D4C_A4CFC(mapObject.alien->positionX, mapObject.alien->positionZ, 0xE6, 0xF, 0xF);
        }
      }

      var_a1 = D_80158FD8;
      if (var_a1--)
      {
        do
        {
          temp_a1 = D_80158E80[var_a1];
          temp_a1 &= 0xFF;
          mapObject.vehicle = &vehicleInstances[temp_a1];
          if ((D_80052B34 != mapObject.vehicle) && ((currentLevel != LEVEL_GREECE) || (mapObject.vehicle->typeIndex != VEHICLE_GREECE_SAPWORTH_CAMEL_STATIC)))
          {
            func_80095D4C_A4CFC(mapObject.vehicle->positionX, mapObject.vehicle->positionZ, 0xF, 0xE6, 0xF);
          }
        }
        while (var_a1--);
      }
      if (framesRemaining < 0x32)
      {
        var_f12 = ((((f32) coss(D_8013D534_14C4E4)) * (1.0 / 32768.0)) + 1.0) * 128.0;
        gDPSetPrimColor(displayListCursor++, 0, 0, 0xFF, var_f12, var_f12, 0xFF);
        gDPSetTextureLUT(displayListCursor++, G_TT_NONE);
        gDPSetCombineMode(displayListCursor++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
        gDPSetRenderMode(displayListCursor++, G_RM_AA_OPA_SURF, G_RM_AA_OPA_SURF2);
        gDPSetAlphaCompare(displayListCursor++, G_AC_NONE);
        mapIndex = D_8014D509; temp_a1 = D_8014D50A;
        D_8013D534_14C4E4 = D_8013D534_14C4E4 + 0x800;
        if (mapIndex < temp_a1)
        {
          do
          {
            index = D_8014D408[mapIndex];
            if (!(alienInstances[index].flags & ALIEN_FLAG_DEAD))
            {
              switch (alienInstances[index].typeIndex)
              {
                case ALIEN_DRONE_KING:
                  gDPLoadTextureBlock_4b(displayListCursor++, (u32) D_50323B0, 3, 32, 32, 0, 0 | 0x2, 0 | 0x2, 0, 0, 0, 0);
                  func_800966EC_A569C(NULL, alienInstances[index].positionX, alienInstances[index].positionZ, 4.0f, 1);
                  temp_a1 = D_8014D50A;
                  break;

                case ALIEN_PROCESSOR:
                  gDPLoadTextureBlock_4b(displayListCursor++, (u32) D_50323B0, 3, 32, 32, 0, 0 | 0x2, 0 | 0x2, 0, 0, 0, 0);
                  func_800966EC_A569C(NULL, alienInstances[index].positionX, alienInstances[index].positionZ, 4.0f, 1);
                  temp_a1 = D_8014D50A;
                  break;

                case ALIEN_SHIELD_GENERATOR:
                  gDPLoadTextureBlock_4b(displayListCursor++, (u32) D_50325B0, 3, 32, 32, 0, 0 | 0x2, 0 | 0x2, 0, 0, 0, 0);
                  func_800966EC_A569C(NULL, alienInstances[index].positionX, alienInstances[index].positionZ, 4.0f, 1);
                  temp_a1 = D_8014D50A;
                  break;

              }

            }
            mapIndex += 1;
          }
          while (mapIndex < temp_a1);
        }
      }
      gDPSetCombineMode(displayListCursor++, G_CC_SHADE, G_CC_SHADE);
      markerBrightness = markerPulse / 40;
      func_80095D4C_A4CFC(D_80052B34->positionX, D_80052B34->positionZ, markerBrightness, markerBrightness, markerBrightness);
      if (mapFlags & 0x20)
      {
        func_80095D4C_A4CFC(D_8014ED06, (s16)D_8014ED08, markerBrightness, 0, markerBrightness);
      }
    }
    if (framesRemaining < 0x32)
    {
      var_a1 = D_80158FD8;
      boundsX = 0x7FFFFFFF;
      var_t0 = -1;
      if (((activeCamera == (&overviewCamera)) && (activeCamera->distance < 0x12C)) && (var_a1 >= 2))
      {
        do
        {
          index = D_80158E80[var_a1 - 1];
          temp_a1 = vehicleInstances[index].positionZ;
          mapDelta = vehicleInstances[index].positionX;
          var_a1 -= 1;
          if (texBlockMap[((((temp_a1 >> 8) + 0x80) >> 2) << 6) + (((mapDelta >> 8) + 0x80) >> 2)] & 0xF0)
          {
            var_a2 = SQ((temp_a1 >> 7) + activeCamera->targetY) + SQ((mapDelta >> 7) - activeCamera->targetX);
            if (((D_80052B34 != (&vehicleInstances[index])) && (var_a2 < boundsX)) && ((currentLevel != LEVEL_GREECE) || (vehicleInstances[index].typeIndex != VEHICLE_GREECE_SAPWORTH_CAMEL_STATIC)))
            {
              boundsX = var_a2;
              var_t0 = index;
            }
          }
        }
        while (var_a1 >= 2);
      }
      sp2A0 = activeCamera->distance;
      if (var_t0 != D_8013D530_14C4E0)
      {
        D_8013D52C_14C4DC = D_8013D530_14C4E0;
        D_8014ED24 = D_8014ED20;
        D_8014ED20 = 0.0f;
      }
      if ((sp2A0 >= 0x12C) && (var_t0 != (-1)))
      {
        D_8013D52C_14C4DC = var_t0;
        D_8014ED24 = D_8014ED20;
        var_t0 = -1;
      }
      D_8013D530_14C4E0 = var_t0;
      gDPPipeSync(displayListCursor++);
      gSPSetGeometryMode(displayListCursor++, G_ZBUFFER | G_SHADE | G_FOG | G_SHADING_SMOOTH);
      gSPClearGeometryMode(displayListCursor++, G_CULL_BOTH | G_LIGHTING);
      gDPSetCycleType(displayListCursor++, G_CYC_2CYCLE);
      gDPSetRenderMode(displayListCursor++, G_RM_FOG_SHADE_A, G_RM_AA_ZB_OPA_SURF2);
      gDPSetTexturePersp(displayListCursor++, G_TP_PERSP);
      gDPSetFogColor(displayListCursor++, 0, 0, 0, 0xFF);
      gSPFogFactor(displayListCursor++, 0x1900, 0xE800);
      gMoveWd(displayListCursor++, G_MW_LIGHTCOL, G_MWO_aLIGHT_1, -1U);
      gMoveWd(displayListCursor++, G_MW_LIGHTCOL, G_MWO_bLIGHT_1,
          -1U);
      gSPLightColor(displayListCursor++, LIGHT_2, 0x808080FF);
      gDPSetTextureLUT(displayListCursor++, G_TT_RGBA16);
      gDPSetAlphaCompare(displayListCursor++, G_AC_NONE);
      gDPPipeSync(displayListCursor++);
      if (var_t0 != (-1))
      {
        D_8014ED20 = MIN(1, D_8014ED20 + temp_f22);
        sp2A0 = var_t0;
        mapCursor = (s32) (D_8014ED20 * 256.0);
        vec2DC.unk0 = vec2DC.unk2 = vec2DC.unk4 = mapCursor;
        func_800039D0_45D0(NULL, NULL, &vec2DC, matrixCursor);
        gSPMatrix(displayListCursor++, ((u32) (matrixCursor++)) & 0x1FFFFFFF, (G_MTX_NOPUSH | G_MTX_MUL) | G_MTX_PROJECTION);
        if (temp_f22 <= D_8014ED20)
        {
          func_80097B74_A6B24(sp2A0, (s32) ((vehicleInstances[sp2A0].positionX >> 5) / D_8014ED20), (s32) ((-(vehicleInstances[sp2A0].positionZ >> 5)) / D_8014ED20), 0, 0x4000 - vehicleInstances[sp2A0].facing);
        }
        SetupMapCameraMatrices(activeCamera);
      }
      if (D_8013D52C_14C4DC != (-1U))
      {
        D_8014ED24 = (D_8014ED24 < temp_f22) ? (0.0) : (D_8014ED24 - temp_f22);
        if (temp_f22 <= D_8014ED24)
        {
          mapCursor = (s32) (D_8014ED24 * 256.0);
          vec2DC.unk0 = vec2DC.unk2 = vec2DC.unk4 = mapCursor;
          func_800039D0_45D0(NULL, NULL, &vec2DC, matrixCursor);
          gSPMatrix(displayListCursor++, ((u32) (matrixCursor++)) & 0x1FFFFFFF, (G_MTX_NOPUSH | G_MTX_MUL) | G_MTX_PROJECTION);
          func_80097B74_A6B24(D_8013D52C_14C4DC, (s32) ((vehicleInstances[D_8013D52C_14C4DC].positionX >> 5) / D_8014ED24), (s32) ((-(vehicleInstances[D_8013D52C_14C4DC].positionZ >> 5)) / D_8014ED24), 0, 0x4000 - vehicleInstances[D_8013D52C_14C4DC].facing);
          SetupMapCameraMatrices(activeCamera);
        }
      }
      sp2A0 = activeCamera->distance;
      temp_a1 = D_8014ED2C[0];
      if (sp2A0 >= 0x12C)
      {
        D_8014ED28 = (D_8014ED28 < temp_f22) ? (0.0) : (D_8014ED28 - temp_f22);
      }
      if (sp2A0 < 0x12C)
      {
        D_8014ED28 = MIN(1, D_8014ED28 + temp_f22);
      }
      if ((one == temp_a1) || (D_8014ED2D == 1))
      {
        if (activeCamera == (&playerCamera))
        {
          blend = 1.0f;
        }
        else
          if (activeCamera == (&interpolatedCamera))
        {
          if (one == temp_a1)
          {
            if (D_8014ED2E >= 0x2001)
            {
              blend = ((f32) (D_8014ED2E - 0x2000)) / 8192;
            }
            else
            {
              blend = 0.0f;
            }
          }
          else
            if (D_8014ED2E < 0x2000)
          {
            blend = ((f32) (0x2000 - D_8014ED2E)) / 8192;
          }
          else
          {
            blend = 0.0f;
          }
        }
        if (D_80052B34->typeIndex == VEHICLE_ADAM)
        {
          vec2D4.unk0 = D_80052B34->positionX >> 7;
          vec2D4.unk2 = (-D_80052B34->positionZ) >> 7;
          mapCursor = (s32) (12.0f * blend);
          vec2D4.unk4 = (s32) (7.0f * blend);
          vec2CC.unk0 = 0x4000 - D_80052B34->facing;
          vec2CC.unk2 = 0;
          vec2CC.unk4 = 0;
          vec2DC.unk4 = mapCursor;
          vec2DC.unk2 = mapCursor;
          vec2DC.unk0 = mapCursor;
          func_800039D0_45D0(&vec2D4, &sp2B0, NULL, matrixCursor);
          gSPMatrix(displayListCursor++, ((u32) (matrixCursor++)) & 0x1FFFFFFF, (G_MTX_NOPUSH | G_MTX_LOAD) | G_MTX_MODELVIEW);
          func_800039D0_45D0(NULL, &vec2CC, &vec2DC, matrixCursor);
          gSPMatrix(displayListCursor++, ((u32) (matrixCursor++)) & 0x1FFFFFFF, (G_MTX_NOPUSH | G_MTX_MUL) | G_MTX_MODELVIEW);
          gSPSetGeometryMode(displayListCursor++, G_LIGHTING);
          if ((blend > 0.0f) && ((activeCamera == (&playerCamera)) || (activeCamera == (&interpolatedCamera))))
          {
            func_80097994_A6944();
          }
        }
        else
        {
          
          mapCursor = (s32) (blend * 256.0);
          vec2DC.unk0 = vec2DC.unk2 = vec2DC.unk4 = mapCursor;
                    
          func_800039D0_45D0(NULL, NULL, &vec2DC, matrixCursor);
          gSPMatrix(displayListCursor++, ((u32) (matrixCursor++)) & 0x1FFFFFFF, (G_MTX_NOPUSH | G_MTX_MUL) | G_MTX_PROJECTION);
          if (blend > 0.0f)
          {
            func_80097B74_A6B24(D_80052B34 - vehicleInstances, (s32) ((D_80052B34->positionX >> 5) / blend), (s32) (((-D_80052B34->positionZ) >> 5) / blend), 0, 0x4000 - D_80052B34->facing);
          }
        }
      }
    }
    if (framesRemaining < 0x32)
    {
      SetupMapCameraMatrices(activeCamera);
      func_80096BC4_A5B74(((s16) ((s32) activeCamera->targetX)) * 128, ((s16) ((s32) activeCamera->targetY)) * 128);
      gDPLoadTLUT_pal16(displayListCursor++, 0, (u32) D_5032390);
      gDPLoadTextureBlock_4b(displayListCursor++, (u32) D_5032190, 2, 32, 32, 0, 0 | 0x2, 0 | 0x2, 0, 0, 0, 0);
      gDPSetTextureLUT(displayListCursor++, G_TT_RGBA16);
      gDPSetTexturePersp(displayListCursor++, G_TP_PERSP);
      gDPSetCombineMode(displayListCursor++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
      gDPSetPrimColor(displayListCursor++, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF);
      gDPSetRenderMode(displayListCursor++, G_RM_AA_OPA_SURF, G_RM_AA_OPA_SURF2);
      if (D_8014ED2C[0] != 3)
      {
        func_800966EC_A569C(activeCamera, D_80052B34->positionX, D_80052B34->positionZ, activeCamera->distance * 0.02, 4);
      }
      gDPSetTextureLUT(displayListCursor++, G_TT_NONE);
    }
    if (D_8014ED2C[0] == 3)
    {
      gDPLoadTextureBlock_4b(displayListCursor++, (u32) D_1010A80, 4, 32, 32, 0, 0 | 0x2, 0 | 0x2, 0, 0, 0, 0);
      gDPSetCombineLERP(displayListCursor++, 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0);
      gDPSetRenderMode(displayListCursor++, G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2);
      gDPSetPrimColor(displayListCursor++, 0, 0, 0x80, 0xFF, 0xFF, 0xC8);
      sp2A0 = (D_8013D3CC_14C37C[currentLevel - 1] + currentObjective) & 0xFF;
      func_800966EC_A569C(activeCamera, D_8013D3D4_14C384[sp2A0].x * 256, D_8013D3D4_14C384[sp2A0].z * 256, D_8013D3D4_14C384[sp2A0].size, 1);
      stageMarkerCamera.targetX = D_8013D3D4_14C384[sp2A0].x * 2;
      stageMarkerCamera.targetY = ((-D_8013D3D4_14C384[sp2A0].z) * 2) - 0x2E;
    }
    if (framesRemaining == 0)
    {
      gDPSetPrimColor(displayListCursor++, 0, 0, 0xA0, 0x00, 0xA0, 0xAA);
      if (((D_8014ED2D == 2) || (D_8014ED34 != 0)) && ((D_8014ED2C[0] == 2) || ((D_8014ED2D == 2) && (D_8014ED34 == 0))))
      {
        if (D_8014ED30 == (-1))
        {
          mapCursor = func_8000A2B8_AEB8("Generator Stage", 0) + 0x20;
        }
        else
          if (D_8014ED34 == 1)
        {
          mapIndex = D_8014ED30;
          if ((mapIndex == 4) || (D_8013D2D0_14C280.entries[((currentLevel * 5) + mapIndex) - 4].unk8 == 0))
          {
            mapCursor = func_8000A2B8_AEB8("Generator Stage", 0) + 0x20;
          }
          else
          {
            mapCursor = func_8000A2B8_AEB8("Stage 2", 0) + 0x20;
          }
        }
        else
        {
          mapCursor = func_8000A2B8_AEB8("Stage 2", 0) + 0x20;
        }
        var_a1 = mapCursor >> 1;
        var_t0 = D_8014ED32;
        func_800092B8_9EB8(((((s32) displayWidth) / 2) - var_a1) << 2, (var_t0 + 0xAE) << 2, (mapDelta = ((((s32) displayWidth) / 2) + var_a1) << 2), (var_t0 + 0xD4) << 2, 2U);
      }
      else
      {
        if (D_8013D528_14C4D8 != 0)
        {
          mapCursor = func_8000A2B8_AEB8(D_8013D528_14C4D8->name, 0) + 0x20;
        }
        else
        {
          mapCursor = 0;
        }
        if (selectedZone != NULL)
        {
          var_a1 = activeCamera->distance;
          temp_t3 = func_8000A2B8_AEB8(selectedZone->name, 0);
          temp_a1 = D_8014ED2C[0];
          temp_t3 = temp_t3 + 0x20 + var_a1 * 0;
        }
        else
        {
          temp_a1 = D_8014ED2C[0];
          temp_t3 = 0;
        }
        if (one == temp_a1)
        {
          temp_t3 = mapCursor;
        }
        if ((D_8014ED1C > 0.0f) || (one == temp_a1))
        {
          if ((mapCursor < temp_t3) || (temp_t3 == 0))
          {
            mapCursor = ((s32) ((1.0 - D_8014ED1C) * ((f32) (temp_t3 - mapCursor)))) + mapCursor;
          }
          if ((D_8013D528_14C4D8 != 0) && (mapCursor > 0))
          {
            var_a1 = mapCursor >> 1;
            var_t0 = D_8014ED32;
            func_800092B8_9EB8((((((s32) displayWidth) / 2) - var_a1) - 5) << 2, (var_t0 + 0xAE) << 2, (mapDelta = ((((s32) displayWidth) / 2) + var_a1) << 2), (var_t0 + 0xD4) << 2, 2U);
          }
        }
        else
        {
          if (temp_t3 < mapCursor)
          {
            temp_t3 = ((s32) ((1.0 - D_8014ED18) * ((f32) (mapCursor - temp_t3)))) + temp_t3;
          }
          if ((selectedZone != NULL) && (temp_t3 > 0))
          {
            var_a1 = temp_t3 >> 1;
            var_t0 = D_8014ED32;
            func_800092B8_9EB8((((((s32) displayWidth) / 2) - var_a1) - 5) << 2, (var_t0 + 0xAE) << 2, (mapDelta = ((((s32) displayWidth) / 2) + var_a1) << 2), (var_t0 + 0xD4) << 2, 2U);
          }
        }
      }
    }
    markerPulse += 0x190;
    gDPPipeSync(displayListCursor++);
    gDPSetTextureLUT(displayListCursor++, G_TT_NONE);
    gDPSetCycleType(displayListCursor++, G_CYC_1CYCLE);
    if (sp27C == 0)
    {
      gDPSetCombineMode(displayListCursor++, G_CC_DECALRGBA, G_CC_DECALRGBA);
      sp27C = DrawFramebufferTransition();
    }
    func_80018AEC_196EC(0x1E, 0x1E, 0x64);
    if ((activeCamera == (&stageMarkerCamera)) && (func_80018A58_19658() != 0))
    {
      D_80053BF8 = 0x7F;
      D_80053BF0 = 0x7F;
      D_80053BFA = 0xC8;
      D_80053BF2 = 0xC8;
      D_80053BFC = 0xDC;
      D_80053BF4 = 0xDC;
      D_80053BF6 = 0;
      D_80053BFE = 0xFF;
      gDPPipeSync(displayListCursor++);
      UpdateDialogue();
    }
    func_8000B044_BC44();
    EndAndSubmitDisplayList();
    if (framesRemaining != 0)
    {
      framesRemaining -= 1;
    }
    revealFrame += 1;
    D_80052AD8++;
    if (isButtonNewlyPressed(0, 0x5000))
    {
      if (D_8014ED2C[0] == 3)
      {
        func_80018D58_19958();
      }
      pauseMenuAlpha = 0;
      break;
    }
  }

  ClearTextBuffer();
  func_800056A8_62A8();
  func_800056A8_62A8();
  if ((D_80052ACA == GAME_PHASE_BOSS) && (currentLevel != LEVEL_COMET))
  {
    func_80011D6C_1296C(6);
  }
  else
  {
    func_80011D6C_1296C((u8)currentLevel);
  }
  BeginDisplayList();
  D_80052ACC = 0;
  gameplayMode = GAMEPLAY_MODE_NORMAL;
  PlayNextOutsideMusic();
}

const f32 D_801424A8_151458[1] = { 7000.0f };
const f64 D_801424B0_151460[1] = { 220000 };
const f64 D_801424B8_151468[1] = { 300 };
const f64 D_801424C0_151470[1] = { 2345 };
const f64 D_801424C8_151478[1] = { 2145 };
const f64 D_801424D0_151480[1] = { 162144 };
const f64 D_801424D8_151488[1] = { 32767 };
