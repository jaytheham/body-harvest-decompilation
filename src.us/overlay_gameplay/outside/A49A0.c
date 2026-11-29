#define GAME_OSSETTIME_IMPL
#include <ultra64.h>
#include "common.h"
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
		D_801423B0_151360, D_801423BC_15136C, D_801423C4_151374,
		D_801423CC_15137C, D_801423D4_151384, D_801423DC_15138C,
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
Unk80146688 *D_8013D524_14C4D4 = NULL;
Unk80146688 *D_8013D528_14C4D8 = NULL;
u32 D_8013D52C_14C4DC = 0xFFFFFFFF;
u32 D_8013D530_14C4E0 = 0xFFFFFFFF;
s16 D_8013D534_14C4E4 = 0;
u32 D_8013D538_14C4E8[2] = { 0x00000000, 0x00000000 };

const char D_801423B0_151360[] = "Frontend";
const char D_801423BC_15136C[] = "Greece";
const char D_801423C4_151374[] = "Java";
const char D_801423CC_15137C[] = "America";
const char D_801423D4_151384[] = "Siberia";
const char D_801423DC_15138C[] = "Alien";
const char D_801423E4_151394[] = "%Y";
const char D_801423E8_151398[] = "%Y";
const char D_801423EC_15139C[] = "%C%a";
const char D_801423F4_1513A4[] = "%@%s";
const char D_801423FC_1513AC[] = "Generator Stage";
const char D_8014240C_1513BC[] = "%@%s";
const char D_80142414_1513C4[] = "Generator Stage";
const char D_80142424_1513D4[] = "%@%s%d";
const char D_8014242C_1513DC[] = "Stage ";
const char D_80142434_1513E4[] = "%@%s%d";
const char D_8014243C_1513EC[] = "Stage ";
const char D_80142444_1513F4[] = "%C";
const char D_80142448_1513F8[] = "%C";
const char D_8014244C_1513FC[] = "%C";
const char D_80142450_151400[] = "%a";
const char D_80142454_151404[] = "%a";
const char D_80142458_151408[] = "%@%s";
const char D_80142460_151410[] = "%C";
const char D_80142464_151414[] = "%C";
const char D_80142468_151418[] = "%C";
const char D_8014246C_15141C[] = "%a";
const char D_80142470_151420[] = "%@%s";
const char D_80142478_151428[] = "Generator Stage";
const char D_80142488_151438[] = "Generator Stage";
const char D_80142498_151448[] = "Stage 2";
const char D_801424A0_151450[] = "Stage 2";
const f32 D_801424A8_151458[1] = { 7000.0f };
const f64 D_801424B0_151460[1] = { 220000 };
const f64 D_801424B8_151468[1] = { 300 };
const f64 D_801424C0_151470[1] = { 2345 };
const f64 D_801424C8_151478[1] = { 2145 };
const f64 D_801424D0_151480[1] = { 162144 };
const f64 D_801424D8_151488[1] = { 32767 };
const f32 D_801424E0_151490[1] = { 850.0f };

#ifndef NON_MATCHING
const f64 D_801424E8_151498[1] = { 0.1 };
const f64 D_801424F0_1514A0[1] = { 500 };
const f64 D_801424F8_1514A8[1] = { 500 };
const f64 D_80142500_1514B0[1] = { 4000 };
const f64 D_80142508_1514B8[1] = { 0.02 };
#endif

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
		new_var = &D_80052A94;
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
	gDPPipeSync(D_8005BB2C++);
	gDPSetCycleType(D_8005BB2C++, 3 << 20);
	gDPSetColorImage(D_8005BB2C++, 0, G_IM_SIZ_16b, 320, K0_TO_PHYS(arg0));
	gDPSetFillColor(D_8005BB2C++, (GPACK_RGBA5551(arg1, arg2, arg3, 1) << 16) | GPACK_RGBA5551(arg1, arg2, arg3, 1));
	gDPPipeSync(D_8005BB2C++);
	gDPFillRectangle(D_8005BB2C++, 0, 0, D_80068084 - 1, D_80068088 - 1); 
	gDPSetCycleType(D_8005BB2C++, 0 << 20);
	gDPPipeSync(D_8005BB2C++);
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
		if ((((u8 (*)[64])D_8021EA30)[((y >> 8) + 0x80) >> 2][((x >> 8) + 0x80) >> 2] & 0xF0) == 0) {
			return;
		}
	}

	vtx0 = &D_8005BB34->v;
	x >>= 5;
	y = (0xFF - y) >> 5;
	vtx0->ob[0] = x - 7;
	D_8005BB34++;
	vtx0->ob[1] = y - 0xE;
	vtx0->ob[2] = 0;
	vtx0->tc[0] = 0x400;
	vtx0->tc[1] = 0x400;

	vtx1 = &D_8005BB34->v;
	vtx1->ob[0] = x + 7;
	D_8005BB34++;
	vtx1->ob[1] = y - 0xE;
	zero = 0;
	vtx1->ob[2] = zero;
	vtx1->tc[zero] = 0x400;
	vtx1->tc[1] = zero;

	if (vtx2 == NULL) {
		vtx2 = &D_8005BB34->v;
	}
	vtx2->ob[zero] = x;
	D_8005BB34++;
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

	gSPVertex(D_8005BB2C++, K0_TO_PHYS(firstVertex), 3, 0);
	/* Keep the display-list cursor and first packet in the target registers. */
	if (green) {}
	if (red) {}
	gSP1Triangle(D_8005BB2C++, 0, 1, 2, 0);
	gDPPipeSync(D_8005BB2C++);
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
	levelLimit = (D_80222A70 >> 5) & 0xFFFF;

	if (currentLevel == 4) {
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

			if (currentLevel == 4) {
				if ((x >= level4XMin) && (x < level4XMax) && (y >= level4YMin) && (y < level4YMax)) {
					levelLimit = 0x20;
				} else {
					levelLimit = 6;
				}
			}



			if (D_80052A94[y].objects[x].flag11) {
				u8 (*specialRow)[64];
				specialRow = &((u8 (*)[64])D_8021EA30)[(y + 0x80) >> 2];
				outColor = ((*specialRow)[(x + 0x80) >> 2] & 0xF0) ? 0xFFDF : 0;
			} else {
				height = D_80052A94[y].objects[x].height;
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
					maskRow = &((u8 (*)[64])D_8021EA30)[(y + 0x80) >> 2];
					maskX = x + 0x80;
					if (D_80052A94[y].objects[x].terrainObject) {
						tileType = D_80052A94[y].objects[x].terrainType;
						if ((D_80052A94[y].objects[x].flag10 == 1) && (((tileType >= 4) && (tileType < 0xC)) || (tileType == 0xD))) {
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
	MapMarkerScratch *scratch;
	s32 absWave;
	s16 trig = 0;
	s32 mode;

	vtx0 = &D_8005BB34->v;
	D_8005BB34++;
	vtx1 = &D_8005BB34->v;
	D_8005BB34++;
	vtx2 = &D_8005BB34->v;
	D_8005BB34++;
	vtx3 = &D_8005BB34->v;
	D_8005BB34++;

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
		wave = (((((f32) arg0->distance / D_801424E0_151490[0]) * ((f32)sins(D_8013D50C_14C4BC) / 32768.0)) * 200.0));
		trig = coss(-D_80052B34->unk6);
		if (wave >= 0) {
			absWave = wave;
		} else {
			absWave = -wave;
		}
		D_80052B40.unk0 = (arg1 - (((f32) absWave + arg3) * ((f32)trig / 32768.0)));

		trig = sins(-D_80052B34->unk6);
		if (wave >= 0) {
			absWave = wave;
		} else {
			absWave = -wave;
		}

		D_80052B40.unk4 = 0;
		D_80052B48.unk0 = 0;
		D_80052B40.unk2 = (-arg2 - (((f32) absWave + arg3) * ((f32)trig / 32768.0)));
		D_80052B48.unk2 = (-0x4000 - D_80052B34->unk6);
		D_80052B48.unk4 = 0;
		func_800039D0_45D0(&D_80052B40, (Unk80052B40 *)&D_80052B48, NULL, D_8005BB38);
		D_8013D50C = (s16)D_8013D50C_14C4BC + 0x300;
		break;
	default:
		D_80052B40.unk0 = arg1;
		D_80052B40.unk2 = -arg2;
		D_80052B40.unk4 = 0;
		func_800039D0_45D0(&D_80052B40, NULL, NULL, D_8005BB38);
	}

	gSPMatrix(D_8005BB2C++, K0_TO_PHYS(D_8005BB38++), G_MTX_PUSH | G_MTX_MUL | G_MTX_MODELVIEW);

	vtx0->tc[0] = vtx2->tc[0] = vtx2->tc[1] = vtx3->tc[1] = 0;
	vtx0->tc[1] = vtx3->tc[0] = vtx1->tc[0] = vtx1->tc[1] = 0x800;

	gDPPipeSync(D_8005BB2C++);
	scratch = (MapMarkerScratch *)D_8005BB2C++; scratch->command[0] = (s32)0xB900031D; scratch->command[1] = 0x00504240;
	gSPVertex(D_8005BB2C++, K0_TO_PHYS(vtx0), 4, 0);
	gSP2Triangles(D_8005BB2C++, 0, 1, 2, 0, 2, 1, 3, 0);
	gDPPipeSync(D_8005BB2C++);
	gDPSetRenderMode(D_8005BB2C++, G_RM_AA_OPA_SURF, G_RM_AA_OPA_SURF2);
	gSPPopMatrix(D_8005BB2C++, G_MTX_MODELVIEW);
}

// AI - Fills D_8005BB34 with 0x20 tile quads
#ifdef NON_MATCHING
void func_80096BC4_A5B74(s16 arg0, s16 arg1)
{
  const ShieldWallLink *tile;
  Vtx *v0;
  Vtx *v1;
  Vtx *v2;
  Vtx *v3;
  s32 selectedGroup;
  s32 remaining;
  u32 color0;
  s8 activeGreen;
  s32 maxColor;
  s16 height;
  s16 rightX;
  s16 pointCoord;
  s16 lowerHeight;
  s16 alpha0;
  s32 rawRed;
  s16 redCheck;
  s16 blueCheck;
  s16 bright;
  s32 modBase;
  
  tile = D_801479B0_156960[currentLevel - 1];
  selectedGroup = func_800B0F20_BFED0(arg0, -arg1);
  remaining = 0x20;
  bright = 0;
  if (selectedGroup) {}
  modBase = 0x1FF + selectedGroup * 0;

    
  gDPPipeSync(D_8005BB2C++);
  gSPSetGeometryMode(D_8005BB2C++, (0x00000001 | 0x00000004) | 0x00000200);
  gSPClearGeometryMode(D_8005BB2C++, (0x00003000 | 0x00010000) | 0x00020000);
  gDPSetCycleType(D_8005BB2C++, 0 << 20);
  gDPSetCombineMode(D_8005BB2C++, G_CC_SHADE, G_CC_SHADE);
  gDPSetRenderMode(D_8005BB2C++, ((((((((0x8 | 0x40) | 0x100) | 0x80) | 0x4000) | 0) | (0 << 30)) | (0 << 26)) | (1 << 22)) | (0 << 18), ((((((((0x8 | 0x40) | 0x100) | 0x80) | 0x4000) | 0) | (0 << 28)) | (0 << 24)) | (1 << 20)) | (0 << 16));
  gSPTexture(D_8005BB2C++, 0x8000, 0x8000, 0, 0, 0);
  gDPSetTexturePersp(D_8005BB2C++, 0 << 19);
  gDPSetTextureLUT(D_8005BB2C++, 0 << 14);
  gDPPipeSync(D_8005BB2C++);
    
  while (remaining--)
  {
    ShieldWallPoint *left;

    if (((u32)tile) | modBase) {}
    if (tile->startIdx != -1)
    {
      remaining = remaining;
      remaining = remaining;
      remaining = remaining;
      remaining = remaining;
      remaining = remaining;
      remaining = remaining;
      left = &D_801475F0_1565A0[currentLevel - 1][tile->startIdx];
      rightData.point = &D_801475F0_1565A0[currentLevel - 1][tile->endIdx];
      v0 = D_8005BB34++;
      v1 = D_8005BB34++;
      v2 = D_8005BB34++;
      v3 = D_8005BB34++;
      
      rightX = left->x;
      rightX *= 8;
      v1->v.ob[0] = rightX;
      v0->v.ob[0] = rightX;
        
      rightX = left->z;
      rightX = -rightX * 8;
      v1->v.ob[1] = rightX;
      v0->v.ob[1] = rightX;
        
      rightX = rightData.point[0].x;
      color0 = 0x8C + rightX * 0; 
      rightX = rightX * 8;
      v3->v.ob[0] = rightX;
      v2->v.ob[0] = rightX;
      
        rightX = rightData.point->z;
      rightX = (s16)(-rightX * 8);
      v3->v.ob[1] = rightX;

      v2->v.ob[2] = 0;
      
      bright = selectedGroup + bright * 0;
      v2->v.ob[1] = rightX;
      v0->v.ob[2] = v2->v.ob[2];
      v3->v.ob[2] = 0x40;
      v1->v.ob[2] = v3->v.ob[2];

      if (((tile - D_801479B0_156960[currentLevel - 1]) >> 3) == bright)
      {
        color0 = D_8013D510_14C4C0;
        color0 *= 16;
        rawRed = (s32)color0 % modBase;
        color0 +=rawRed&0; rightData.phase = (rightData.phase & 0) + ((s32)color0+512)%511;
        redCheck = rawRed;
        alpha0 = rawRed;
        blueCheck = rightData.phase;
        bright = 0xFF + redCheck*0 + blueCheck*0; 
        if (redCheck >= 0x100)
        {
          alpha0 = modBase - redCheck;
        }
        v3->n.n[0] = alpha0;
        v2->n.n[0] = alpha0;
        v1->n.n[0] = alpha0;
        v0->n.n[0] = alpha0;
        color0 = v3->n.n[1] = 0xFF - alpha0;
        v2->n.n[1] = color0;
        v1->n.n[1] = color0;
        v0->n.n[1] = color0;
        alpha0 = (s16) rightData.phase;
        if (blueCheck >= 0x100)
        {
          alpha0 = modBase - blueCheck;
        }
        v0->v.cn[2] = v1->v.cn[2] = v2->v.cn[2] = v3->v.cn[2] = alpha0;
      }
      else
      {
        v0->v.cn[0] = v1->v.cn[0] = v2->v.cn[0] = v3->v.cn[0] = color0;
                
        color0 = 0xBE + (color0 & 0); 
        v0->v.cn[1] = v1->v.cn[1] = v2->v.cn[1] = v3->v.cn[1] = color0;
        
        color0 = 0xFF + (color0 & 0); 
        v0->v.cn[2] = v1->v.cn[2] = v2->v.cn[2] = v3->v.cn[2] = color0;
        bright = 0x46; 
      }
      v0->v.cn[3] = v2->v.cn[3] = bright;
      v1->v.cn[3] = v3->v.cn[3] = 0;
      gSPVertex(D_8005BB2C++, ((u32) v0) & 0x1FFFFFFF, 4, 0);
      gSP2Triangles(D_8005BB2C++, 0, 1, 2, 0, 3, 1, 2, 0);
    }
    tile++;
  }

  if (((selectedGroup ^ 1) == -1) | ((selectedGroup ^ 2) == -1) | ((ShieldWallPoint (*)[48])(selectedGroup ^ 1) == D_801475F0_1565A0) | ((ShieldWallPoint (*)[48])(selectedGroup ^ 2) == D_801475F0_1565A0) | ((selectedGroup ^ 1) == 0x40) | ((selectedGroup ^ 2) == 0x40) | ((selectedGroup ^ 1) == 0xFF) | ((selectedGroup ^ 2) == 0xFF)) {}
  gSPTexture(D_8005BB2C++, 0x8000, 0x8000, 0, 0, 1);
  gSPSetGeometryMode(D_8005BB2C++, 0x00002000);
  D_8013D510 = D_8013D510_14C4C0 + 1;
  gDPPipeSync(D_8005BB2C++);
}
#else
#pragma GLOBAL_ASM("asm/nonmatchings/overlay_gameplay/outside/A49A0/func_80096BC4_A5B74.s")
#endif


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
	gDPPipeSync(D_8005BB2C++);
	gSPClearGeometryMode(D_8005BB2C++, (0x00000001 | 0x00003000) | 0x00020000);
	gDPSetRenderMode(D_8005BB2C++, (((((((0x8 | 0x40) | 0) | 0) | 0x2000) | (0 << 30)) | (0 << 26)) | (1 << 22)) | (1 << 18), (((((((0x8 | 0x40) | 0) | 0) | 0x2000) | (0 << 28)) | (0 << 24)) | (1 << 20)) | (1 << 16));
	gDPSetCombineMode(D_8005BB2C++, G_CC_DECALRGBA, G_CC_DECALRGBA);
	gSPTexture(D_8005BB2C++, 0x8000, 0x8000, 0, 0, 1);
	gDPSetTexturePersp(D_8005BB2C++, 1 << 19);
	gDPSetColorDither(D_8005BB2C++, 2 << 6);
	new_var = -0x20;
	gDPSetTextureFilter(D_8005BB2C++, 2 << 12);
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
			vtx0 = D_8005BB34++;
			vtx1 = D_8005BB34++;
			vtx2 = D_8005BB34++;
			vtx3 = D_8005BB34++;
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
			gfx = D_8005BB2C++;
			gDPSetTextureImage(gfx, 0, G_IM_SIZ_16b, 1, &((u16 *)D_8006AA6C)[((row << 3) + col) << 10]);
			gDPSetTile(D_8005BB2C++, 0, G_IM_SIZ_16b, 0, 0, 7, 0, 0x2, 0, 0, 0x2, 0, 0);
			gDPLoadSync(D_8005BB2C++);
			gDPLoadBlock(D_8005BB2C++, 7, 0, 0, 1023, (((1 << 11) + MAX(1, (32 * G_IM_SIZ_16b_BYTES) / 8)) - 1) / MAX(1, (32 * G_IM_SIZ_16b_BYTES) / 8));
			gDPPipeSync(D_8005BB2C++);
			gDPSetTile(D_8005BB2C++, 0, G_IM_SIZ_16b, 8, 0, 0, 0, 0x2, 0, 0, 0x2, 0, 0);
			gDPSetTileSize(D_8005BB2C++, 0, 0, 0, 124, 124);
			gSPVertex(gfx = D_8005BB2C++, ((u32)vtx0) & 0x1FFFFFFF, 4, 0);
			gSP1Triangle(gfx = D_8005BB2C++, 0, 1, 2, 0);
			gSP1Triangle(D_8005BB2C++, 2, 1, 3, 0);
		}
	}

	gDPPipeSync(D_8005BB2C++);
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

	gDPPipeSync(D_8005BB2C++);
	gSPClearGeometryMode(D_8005BB2C++, G_ZBUFFER | G_CULL_BOTH | G_LIGHTING);
	gDPSetRenderMode(D_8005BB2C++, G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2);
	gDPSetCombineMode(D_8005BB2C++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
	gSPTexture(D_8005BB2C++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
	gDPSetTexturePersp(D_8005BB2C++, G_TP_PERSP);
	gDPSetColorDither(D_8005BB2C++, G_CD_NOISE);
	gDPSetTextureFilter(D_8005BB2C++, G_TF_BILERP);
	gDPSetPrimColor(D_8005BB2C++, 0, 0, 0xFF, 0, 0, 0x78);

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

			func_800039D0_45D0(&pos, &base, NULL, (s32)D_8005BB38);

			gSPMatrix(D_8005BB2C++, K0_TO_PHYS(D_8005BB38++), G_MTX_PUSH | G_MTX_MUL | G_MTX_MODELVIEW);

			vtx0 = &D_8005BB34->v;
			D_8005BB34++;
			vtx1 = &D_8005BB34->v;
			D_8005BB34++;
			vtx2 = &D_8005BB34->v;
			D_8005BB34++;
			vtx3 = &D_8005BB34->v;
			D_8005BB34++;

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
				gDPLoadTextureBlock_4b(D_8005BB2C++, K0_TO_PHYS(((u32 *) D_8013D4CC_14C47C)[col]), G_IM_FMT_IA, 32, 32, 0, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
			} else {
				gDPLoadTextureBlock_4b(D_8005BB2C++, K0_TO_PHYS(((u32 *) D_8013D4E8_14C498)[row]), G_IM_FMT_IA, 32, 32, 0, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
			}

			gSPVertex(D_8005BB2C++, K0_TO_PHYS(vtx0), 4, 0);
			gSP1Triangle(D_8005BB2C++, 0, 1, 2, 0);
			gSP1Triangle(D_8005BB2C++, 2, 1, 3, 0);
			gSPPopMatrix(D_8005BB2C++, G_MTX_MODELVIEW);

			xStep++;
		}
	}

	gDPPipeSync(D_8005BB2C++);
}

// draw 3d adam on map
void func_80097994_A6944(void) {
	s32 translation[3];
	s16 mapPos[3];
	u16 scale[3];

	func_8000C790_D390(&D_80157600, (s16 *)D_8013D1B0_14C160, 0x10);

	translation[0] = 0;
	translation[2] = 0;
	translation[1] = (s32)(D_80157600.unkC * 65536.0f);
	mapPos[0] = D_80157600.unk2 << 3;
	mapPos[1] = D_80157600.unk4 << 3;
	mapPos[2] = D_80157600.unk0 << 3;

	func_8000C81C_D41C(translation, mapPos, NULL, D_8005BB38);

	gSPMatrix(D_8005BB2C++, K0_TO_PHYS(D_8005BB38++), G_MTX_NOPUSH | G_MTX_MUL | G_MTX_MODELVIEW);
	gSPSegment(D_8005BB2C++, 0x06, func_80011FAC_12BAC(&D_1001B50));
	gSPSegment(D_8005BB2C++, 0x07, K0_TO_PHYS(D_8005BB38));

	func_8000CC3C_D83C(&D_80157600, 0x10);

	{
		Mtx *matrix;
		scale[2] = 0x100;
		scale[1] = scale[2] & 0xFFFF;
		scale[0] = scale[2];
		matrix = D_8005BB38;
		D_8005BB38++;

		func_800039D0_45D0(NULL, NULL, (Unk80052B40 *)scale, (s32)matrix);
	}

	gSPDisplayList(D_8005BB2C++, K0_TO_PHYS(&D_10031E0));
	gDPPipeSync(D_8005BB2C++);
	gDPSetTextureLUT(D_8005BB2C++, G_TT_NONE);
}

// related to drawing 3d vehicles
void func_80097B74_A6B24(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4) {

	gSPLookAt(D_8005BB2C++, &D_801592A0);
	gDPPipeSync(D_8005BB2C++);
	gSPSetGeometryMode(D_8005BB2C++, G_CULL_BACK);

	if (currentLevel != LEVEL_JAVA || vehicleInstances[arg0].unk1A != 0x12) {
		func_80101EF4_110EA4(vehicleInstances[arg0].unk1A, arg1, arg2, arg3, 0, 0x4000, (s32)arg4);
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

void func_80097E1C_A6DCC(OrbitCam *cam) {
	u16 perspNorm;
	Gfx *normalize, *projection0, *projection1, *view0, *view1, *model0, *model1;
	s16 temp;

	temp = coss(cam->yaw);
	D_8014ED0C = (f32)(((((f32)sins(cam->pitch) / 32768.0) * ((f32)temp / 32768.0)) * cam->distance) + cam->targetX);

	temp = sins(cam->yaw);
	D_8014ED10 = (f32)(((((f32)sins(cam->pitch) / 32768.0) * ((f32)temp / 32768.0)) * cam->distance) + cam->targetY);

	D_8014ED14 = (f32)((((f32)coss(cam->pitch) / 32768.0) * cam->distance));

	guPerspective(D_8005BB38, &perspNorm, (f32)D_80149404, 1.0f, 25.0f, 2000.0f, 1.0f);
	normalize = D_8005BB2C++; normalize->words.w0 = 0xBC00000E; normalize->words.w1 = (u32)&perspNorm;
	projection0 = D_8005BB2C++; projection0->words.w0 = 0x01030040; projection0->words.w1 = K0_TO_PHYS(D_8005BB38);
	projection1 = D_8005BB30++; projection1->words.w0 = 0x01030040; projection1->words.w1 = K0_TO_PHYS(D_8005BB38++);

	guLookAt(D_8005BB38, D_8014ED0C, D_8014ED10, D_8014ED14, cam->targetX, cam->targetY, cam->targetZ, 0.0f, 0.0f, 1.0f);
	view0 = D_8005BB2C++; view0->words.w0 = 0x01010040; view0->words.w1 = K0_TO_PHYS(D_8005BB38);
	view1 = D_8005BB30++; view1->words.w0 = 0x01010040; view1->words.w1 = K0_TO_PHYS(D_8005BB38++);
	model0 = D_8005BB2C++; model0->words.w0 = 0x01020040; model0->words.w1 = K0_TO_PHYS(&D_80031160);
	model1 = D_8005BB30++; model1->words.w0 = 0x01020040; model1->words.w1 = K0_TO_PHYS(&D_80031160);
}

#ifdef NON_MATCHING
void func_8009811C_A70CC(void)
{
  f32 temp_f0;
  f32 temp_f2;
  OrbitCam overviewCamera;
  OrbitCam playerCamera;
  OrbitCam stageMarkerCamera;
  OrbitCam stageCameras[5];
  OrbitCam interpolatedCamera;
  const Unk14C280Entry *cameraBounds;
  MapCameraTransition transition;
  MapCameraTransition *cameraTransition = &transition;
  AlienInstance *var_s0_4;
  Unk80146688 *var_t2;
  Unk80146688 *selectedZone;
  OrbitCam *activeCamera;
  OrbitCam *nextCamera;
  f32 var_f12;
  f64 temp_f0_3;
  f64 temp_f22;
  s32 temp_v0;
  u32 mapFlags;
  s32 markerPulse;
  Unk80052B40 vec2DC;
  Unk80052B40 vec2D4;
  Unk80052B40 vec2CC;
  f32 sp2C8;
  s32 temp_t3;
  f32 sp2C0;
  f32 sp2BC;
  f32 sp2B8;
  Unk80052B40 sp2B0;
  s32 revealFrame;
  Unk80052B40 sp2A4;
  s32 var_t0;
  s32 sp2A0;
  s32 var_t4;
  s32 var_a1;
  struct 
  {
    f32 y;
    f32 x;
  } proposed;
  s32 temp_v1;
  s32 mapLocked;
  s32 var_s1;
  s32 sp27C;
  s16 temp_a1;
  s16 temp_a2_2;
  s32 var_t3;
  s8 zoneCount;
  u8 markerBrightness;
  cameraTransition->framesRemaining = 110;
  selectedZone = NULL;
  markerPulse = 0;
  sp2B0 = D_8013D514_14C4C4;
  revealFrame = 0;
  sp2A4 = D_8013D51C_14C4CC;
  mapFlags = 0;
  D_8004D14C = 0;
  D_8014ED00 = -1;
  cameraBounds = &D_8013D2D0_14C280.entries[((currentLevel * 5) + D_80047F94) - 5];
  sp27C = 0;
  overviewCamera.distance = cameraBounds->unk8;
  overviewCamera.pitch = 0x384;
  overviewCamera.yaw = -0x4000;
  overviewCamera.targetZ = 0.0f;
  if (D_8014ED04 != 0x186A0)
  {
    mapFlags = 0x20;
  }
  if ((cameraBounds->unk4 > 0) || (cameraBounds->unk6 > 0))
  {
    if (cameraBounds->unk4 > 0)
    {
      var_t3 = cameraBounds->unk0;
      sp2A0 = (D_80052B34->unk0 >> 7) - var_t3;
      temp_t3 = MIN(sp2A0, cameraBounds->unk4);
      overviewCamera.targetX = ((temp_t3 < 0) ? (0) : (MIN(sp2A0, cameraBounds->unk4))) + var_t3;
      overviewCamera.targetY = cameraBounds->unk2;
    }
    else
    {
      sp2A0 = ((-D_80052B34->unk4) >> 7) - cameraBounds->unk2;
      overviewCamera.targetX = cameraBounds->unk0;
      temp_t3 = MIN(sp2A0, cameraBounds->unk6);
      overviewCamera.targetY = ((temp_t3 < 0) ? (0) : (MIN(sp2A0, cameraBounds->unk6))) + cameraBounds->unk2;
    }
  }
  else
  {
    overviewCamera.targetX = cameraBounds->unk0;
    overviewCamera.targetY = cameraBounds->unk2;
  }
  playerCamera.distance = 0x50;
  playerCamera.yaw = 0x8000 - D_80052B34->unk6;
  playerCamera.pitch = 0x2710;
  activeCamera = &playerCamera;
  playerCamera.targetX = D_80052B34->unk0 >> 7;
  playerCamera.targetY = (-D_80052B34->unk4) >> 7;
  playerCamera.targetZ = 0.0f;
  stageMarkerCamera = overviewCamera;
  stageMarkerCamera.distance = 0x154;
  for (temp_v1 = 0; temp_v1 < 5; temp_v1++)
  {
    cameraBounds = &D_8013D2D0_14C280.entries[((currentLevel * 5) + temp_v1) - 5];
    stageCameras[temp_v1].distance = cameraBounds->unk8;
    stageCameras[temp_v1].pitch = 0x384;
    stageCameras[temp_v1].yaw = -0x4000;
    stageCameras[temp_v1].targetX = cameraBounds->unk0;
    stageCameras[temp_v1].targetY = cameraBounds->unk2;
    stageCameras[temp_v1].targetZ = 0.0f;
  }

  D_8014ED0C = 0.0f;
  temp_f0 = overviewCamera.distance;
  D_8014ED10 = overviewCamera.targetY - temp_f0;
  D_8014ED14 = temp_f0 + overviewCamera.targetZ;
  D_8014ED2D = 1;
  D_8014ED2C = 1;
  D_8014ED28 = 0.0f;
  D_8014ED30 = -1;
  D_8014ED1C = 0.0f;
  D_8014ED18 = 0.0f;
  D_8014ED34 = 1;
  D_8014ED2E = 0x3FFF;
  D_8014ED32 = 0;
  func_8000505C_5C5C();
  func_800050C4_5CC4();
  func_80095F08_A4EB8();
  func_8000505C_5C5C();
  func_800050C4_5CC4();
  func_8000DC9C_E89C(D_8005BB48[D_80031B84_32784], D_8005BB48[1 - D_80031B84_32784]);
  func_8000505C_5C5C();
  osSetTime(D_80068084, D_80068088);
  setGameplayResolution();
  func_8000E4C4_F0C4(0);
  mapLocked = 1;
  func_8000AFDC_BBDC();
  temp_a1 = D_8014ED00;
  if (temp_a1 != 0x18)
  {
    mapFlags |= 1;
  }
  temp_f22 = 0.1;
  while (1)
  {
    var_a1 = cameraTransition->framesRemaining;
    if (var_a1 == 1)
    {
      D_80052ACC = 1;
      D_8014ED2C = 3;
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
      sp2A0 = (D_8013D3CC_14C37C[currentLevel - 1] + D_80048030) & 0xFF;
      func_80018D7C_1997C((D_8014ED2E = 0, D_8013D3D4_14C384[sp2A0].music));
    }
    if (var_a1 == 0)
    {
      func_8000AFDC_BBDC();
      if (activeCamera == (&interpolatedCamera))
      {
        s16 sine;
        temp_a2_2 = D_8014ED2E;
        sine = sins(temp_a2_2);
        nextCamera = cameraTransition->destination;
        func_80097CB4_A6C64(cameraTransition->source, nextCamera, &interpolatedCamera, ((f32) sine) / 32768.0);
        temp_a2_2 = D_8014ED2E;
        if ((temp_a2_2 += 0x200) >= 0x3FFF)
        {
          activeCamera = nextCamera;
          if (nextCamera == (&overviewCamera))
          {
            mapLocked = 0;
          }
        }
        temp_v0 = D_8014ED2C;
        if (temp_v0 == 3)
        {
          temp_a1 = (((f32) temp_a2_2) / 16384) * 500.0;
          if (temp_a1 < 0)
          {
          }
          D_8014ED2E = temp_a2_2;
          func_80014208_14E08(D_8014ED38, temp_a1, 0x40);
        }
        else
        {
          D_8014ED2E = temp_a2_2;
          if (temp_v0 == 1)
          {
            temp_a1 = (1.0 - (((f32) temp_a2_2) / 16384)) * 500.0;
            if (temp_a1 < 0)
            {
            }
            D_8014ED2E_Write = temp_a2_2;
            func_80014208_14E08(D_8014ED38, temp_a1, 0x40);
          }
        }
      }
      else
      {
        f32 oldY;
        func_80015860_16460(D_8014ED38);
        if ((isButtonNewlyPressed(0, 0x20U) != 0) && (currentLevel < 5))
        {
          interpolatedCamera.distance = activeCamera->distance;
          interpolatedCamera.yaw = activeCamera->yaw;
          interpolatedCamera.pitch = activeCamera->pitch;
          interpolatedCamera.targetX = activeCamera->targetX;
          interpolatedCamera.targetY = activeCamera->targetY;
          interpolatedCamera.targetZ = activeCamera->targetZ;
          D_8014ED34 = 0;
          var_t3 = D_8014ED30_Select + 1;
          D_8014ED2D = D_8014ED2C;
          D_8014ED30 = var_t3;
          cameraTransition->source = activeCamera;
          activeCamera = &interpolatedCamera;
          selectedZone = NULL;
          mapLocked = 1;
          D_8014ED2E = 0;
          func_800153D8_15FD8(0x3C);
          if ((D_8014ED30 == 5) || (D_8013D2D0_14C280.entries[(D_8014ED30 + (currentLevel * 5)) - 5].unk8 == 0))
          {
            D_8014ED30 = -1;
            cameraTransition->destination = &overviewCamera;
            D_8014ED2C = 0;
          }
          else
          {
            cameraTransition->destination = &stageCameras[D_8014ED30_Label];
            D_8014ED2C = 2;
          }
        }
        if (currentControllerStates->button & 0x10)
        {
          var_a1 = D_8014ED2C;
        }
        else
        {
          var_a1 = D_8014ED2C;
          if ((var_a1 == 0) || (var_a1 == 2))
          {
            sp2A0 = activeCamera->distance * 2;
            sp2C0 = (currentControllerStates->stick_x * sp2A0) / 4000.0;
            sp2BC = (currentControllerStates->stick_y * sp2A0) / 4000.0;
            sp2C8 = ((f32) coss(activeCamera->yaw)) / 32768.0;
            temp_f0 = ((f32) sins(activeCamera->yaw)) / 32768.0;
            temp_f2 = activeCamera->targetX;
            oldY = activeCamera->targetY;
            var_a1 = D_8014ED2C;
            proposed.x = temp_f2 - ((temp_f0 * sp2C0) - (sp2C8 * sp2BC));
            var_f12 = (sp2C8 * sp2C0) - (temp_f0 * sp2BC);
            proposed.y = oldY + var_f12;
            if (var_a1 == 0)
            {
              sp2C8 = proposed.y;
              activeCamera->targetX = proposed.x;
              activeCamera->targetY = sp2C8;
              if ((mapLocked == 1) && ((((currentControllerStates[0].stick_x < (-1)) || (currentControllerStates[0].stick_x >= 2)) || (currentControllerStates[0].stick_y < (-1))) || (currentControllerStates[0].stick_y >= 2)))
              {
                mapLocked = 0;
              }
            }
            else
            {
              sp2C8 = proposed.y;
              cameraBounds = &D_8013D2D0_14C280.entries[((currentLevel * 5) + D_8014ED30) - 5];
              temp_t3 = cameraBounds->unk0;
              var_t3 = cameraBounds->unk4;
              var_t3 += temp_t3;
              temp_v0 = ((MIN(var_t3, temp_t3) <= temp_f2) && (temp_f2 <= MAX(var_t3, temp_t3))) ? (1) : (0);
              if (temp_v0)
              {
                var_t4 = cameraBounds->unk2;
                var_t0 = var_t4 + cameraBounds->unk6;
                temp_v0 = ((MIN(var_t4, var_t0) <= oldY) && (oldY <= MAX(var_t4, var_t0))) ? (1) : (0);
                if (temp_v0)
                {
                  temp_v0 = ((MIN(var_t3, temp_t3) <= proposed.x) && (proposed.x <= MAX(var_t3, temp_t3))) ? (1) : (0);
                  if (temp_v0)
                  {
                    activeCamera->targetX = proposed.x;
                    var_t0 = cameraBounds->unk6;
                    var_t4 = cameraBounds->unk2;
                    var_t0 = var_t4 + var_t0;
                  }
                  temp_v0 = ((MIN(var_t4, var_t0) <= sp2C8) && (sp2C8 <= MAX(var_t4, var_t0))) ? (1) : (0);
                  if (temp_v0)
                  {
                    activeCamera->targetY = sp2C8;
                  }
                }
              }
            }
          }
        }
        if ((var_a1 != 2) && (var_a1 != 3))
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
        if ((oldY = activeCamera->targetY) < (-256.0f))
        {
          activeCamera->targetY = -256.0f;
        }
        if ((oldY = activeCamera->targetY) > 256.0f)
        {
          activeCamera->targetY = 256.0f;
        }
        if (activeCamera == (&overviewCamera))
        {
          var_t3 = activeCamera->distance;
          activeCamera->distance = MAX(0x78, MIN(0x352, var_t3));
        }
        if (activeCamera == (&playerCamera))
        {
          var_t3 = activeCamera->distance;
          activeCamera->distance = MAX(0x50, MIN(0x12C, var_t3));
        }
        if ((isButtonNewlyPressed(0, 0x8000U) != 0) && (D_8014ED2C != 2))
        {
          D_8014ED2D = D_8014ED2C;
          if (D_8014ED2C == 1)
          {
            D_8014ED2C = 3;
          }
          else
            if (D_8014ED2C == 0)
          {
            D_8014ED2C = 1;
          }
          else
          {
            D_8014ED2C = 0;
          }
          func_800153D8_15FD8(0xC3);
          interpolatedCamera.distance = activeCamera->distance;
          temp_v0 = D_8014ED2C;
          interpolatedCamera.yaw = activeCamera->yaw;
          interpolatedCamera.pitch = activeCamera->pitch;
          interpolatedCamera.targetX = activeCamera->targetX;
          interpolatedCamera.targetY = activeCamera->targetY;
          interpolatedCamera.targetZ = activeCamera->targetZ;
          cameraTransition->source = activeCamera;
          activeCamera = &interpolatedCamera;
          D_8014ED2E = 0;
          if (temp_v0 == 0)
          {
            cameraTransition->destination = &overviewCamera;
            mapLocked = 1;
            selectedZone = NULL;
            func_80018D14_19914();
            D_8014ED34 = mapLocked;
            D_8013D528_14C4D8 = 0;
            D_8004802C = 0;
          }
          else
            if (temp_v0 == 1)
          {
            cameraTransition->destination = &playerCamera;
            func_80018D14_19914();
            D_8014ED34 = 0;
            D_8013D528_14C4D8 = selectedZone;
            selectedZone = NULL;
            D_8014ED1C = D_8014ED18_Marker;
            D_8014ED18 = 0.0f;
            D_8004802C = 0;
          }
          else
          {
            cameraTransition->destination = &stageMarkerCamera;
            D_8014ED34 = 0;
            D_8013D528_14C4D8 = selectedZone;
            D_8014ED1C = D_8014ED18_Marker;
            selectedZone = NULL;
            D_8014ED18 = 0.0f;
            func_80018D7C_1997C(D_8013D3D4_14C384[(D_8013D3CC_14C37C[currentLevel - 1] + D_80048030) & 0xFF].music);
            D_8004802C = 1;
          }
        }
      }
    }
    if (((isButtonNewlyPressed(0, 0x10U) != 0) && (mapFlags & 4)) && (D_8014ED2C == 0))
    {
      if (mapFlags & 0x20)
      {
        D_8014ED04 = 0x186A0;
        mapFlags &= ~0x20;
      }
      else
      {
        temp_v1 = (s16) ((s32) activeCamera->targetX);
        D_8014ED04 = temp_v1 * 128;
        D_8014ED08 = ((s16) ((s32) (-activeCamera->targetY))) * 128;
        mapFlags |= 0x20;
      }
      func_800153D8_15FD8(0x14F);
    }
    func_800050C4_5CC4();
    if (cameraTransition->framesRemaining < 0x32)
    {
      gSPDisplayList(D_8005BB2C++, ((u32) D_800311A8) & 0x1FFFFFFF);
      gDPPipeSync(D_8005BB2C++);
      gDPSetCycleType(D_8005BB2C++, 3 << 20);
      gDPSetColorImage(D_8005BB2C++, 0, G_IM_SIZ_16b, 320, (u32) (&D_3DA800));
      gDPSetFillColor(D_8005BB2C++, 0xFFFCFFFC);
      gDPFillRectangle(D_8005BB2C++, 0, 0, D_80068084 - 1, D_80068088 - 1);
      gDPSetCycleType(D_8005BB2C++, 0 << 20);
      gDPPipeSync(D_8005BB2C++);
      gDPSetDepthImage(D_8005BB2C++, (u32) (&D_3DA800));
    }
    func_80095BD4_A4B84(D_8005BB48[D_80031B84_32784], 0x28U, 0xFU, 0x1AU);
    func_80097E1C_A6DCC(activeCamera);
    var_s1 = revealFrame;
    if (var_s1 >= 0x10)
    {
      if (var_s1 < 0x20)
      {
        var_s1 -= 0x10;
        temp_v1 = var_s1 << 4;
        D_80052B50.unk0 = temp_v1;
        D_80052B50.unk2 = temp_v1;
        D_80052B50.unk4 = temp_v1;
        func_800039D0_45D0(NULL, NULL, &D_80052B50, D_8005BB38);
        gSPMatrix(D_8005BB2C++, ((u32) (D_8005BB38++)) & 0x1FFFFFFF, (G_MTX_NOPUSH | G_MTX_MUL) | G_MTX_MODELVIEW);
      }
      func_800970C0_A6070();
    }
    if ((revealFrame >= 0x20) && (revealFrame < 0x61))
    {
      u16 *row;
      var_s1 = revealFrame - 0x20;
      var_t0 = var_s1 >> 3;
      temp_v1 = var_s1 & 7;
      var_a1 = 8;
      while (var_a1--)
      {
        row = &((u16 *) (&((u8 *) D_8006AA6C)[var_a1 << 14]))[var_t0 * 1024];
        row = &row[temp_v1 * 4];
        row[0] |= 0x7800;
        row[1] |= 0x7800;
        row = &row[3];
        row[-1] |= 0x7800;
        row[0] |= 0x7800;
      }

      var_a1 = 8;
      while (var_a1--)
      {
        row = &((u16 *) (&((u8 *) D_8006AA6C)[var_a1 << 11]))[var_t0 * 8192];
        row = &row[temp_v1 * (4 * 32)];
        row[0] |= 0x7800;
        row[32] |= 0x7800;
        row = &row[3 * 32];
        row[-32] |= 0x7800;
        row[0] |= 0x7800;
      }

    }
    if (((cameraTransition->framesRemaining == 0) && (activeCamera == (&overviewCamera))) && (mapLocked == 0))
    {
      var_t3 = 0x40;
      zoneCount = D_8014667F_15562F[currentLevel];
      if (zoneCount > 0)
      {
        var_t2 = &D_80146688_155638[currentLevel - 1][0];
        var_t0 = 0;
        do
        {
          Unk80146688 *candidate = var_t2;
          temp_t3 = (s32) (var_t2->unk0 - (activeCamera->targetX / 2));
          var_t4 = (s32) (var_t2->unk1 + (activeCamera->targetY / 2));
          temp_v1 = MAX(MAX(temp_t3, -temp_t3), MAX(var_t4, -var_t4));
          if (temp_v1 < var_t3)
          {
            var_t3 = temp_v1;
            selectedZone = candidate;
          }
          var_t0 += 0x10;
          var_t2 = &candidate[1];
        }
        while (var_t0 < (zoneCount * 0x10));
      }
      if (selectedZone != D_8013D524_14C4D4)
      {
        D_8013D528_14C4D8 = D_8013D524_14C4D4;
        D_8014ED1C = D_8014ED18_Marker;
        D_8014ED18 = 0.0f;
      }
      D_8013D524_14C4D4 = selectedZone;
    }
    if (cameraTransition->framesRemaining == 0)
    {
      if ((*((s32 *) (&D_8014ED34))) == 1)
      {
        temp_a1 = MAX(0, D_8014ED32 - 4);
      }
      else
      {
        temp_a1 = MIN(0x3C, D_8014ED32 + 4);
      }
      if (((D_8014ED34 == 0) && (temp_a1 == 0x3C)) && ((D_8014ED2C == 2) || (D_8014ED2D == 2)))
      {
        *((s32 *) (&D_8014ED34)) = 1;
      }
      if ((*((s32 *) (&D_8014ED34))) == 0)
      {
        D_8014ED32 = temp_a1;
        drawText(D_801423E4_151394, temp_a1 * 4);
      }
      else
      {
        D_8014ED32 = temp_a1;
        drawText(D_801423E8_151398, temp_a1 * 4);
      }
      if (((D_8014ED2D == 2) || (D_8014ED34 != 0)) && ((D_8014ED2C == 2) || ((D_8014ED2D == 2) && (D_8014ED34 == 0))))
      {
        drawText(D_801423EC_15139C, 0, 0xFF, 0xE1, 0xFF);
        if (D_8014ED30 == (-1))
        {
          drawText(D_801423F4_1513A4, 0x80, 8, D_801423FC_1513AC);
        }
        else
          if (((s32) D_8014ED34) == 1)
        {
          var_t3 = D_8014ED30_Select;
          if ((var_t3 == 4) || (D_8013D2A6_14C256[(((temp_v0 = (currentLevel << 2) + currentLevel, (s32) ((((u32) temp_v0) << 2) + ((u32) temp_v0)))) + (var_t3 * 5)) + 5] == 0))
          {
            drawText(D_8014240C_1513BC, 0x80, 8, D_80142414_1513C4);
          }
          else
          {
            drawText(D_80142424_1513D4, 0x80, 8, D_8014242C_1513DC, D_8014ED30_Label + 1);
          }
        }
        else
        {
          drawText(D_80142434_1513E4, 0x80, 8, D_8014243C_1513EC, D_8014ED30_Label);
        }
      }
      else
        if ((D_8013D528_14C4D8 != 0) && ((D_8014ED1C > 0.0f) || (D_8014ED2C == 1)))
      {
        switch (D_8013D528_14C4D8_Color->unk3)
        {
          case 0:
            drawText(D_80142444_1513F4, 0xFF, 0xFF, 0);
            break;

          case 1:
            drawText(D_80142448_1513F8, 0xFF, 0xFF, 0xFF);
            break;

          case 2:
            drawText(D_8014244C_1513FC, 0xFF, 0, 0);
            break;

        }

        if (D_8014ED2C == 1)
        {
          drawText(D_80142450_151400, 0xFF);
        }
        else
        {
          drawText(D_80142454_151404, (s32) (D_8014ED1C * 255.0f));
        }
        drawText(D_80142458_151408, 0x80, 8, D_8013D528_14C4D8->name);
      }
      else
        if (selectedZone != NULL)
      {
        switch (selectedZone->unk3)
        {
          case 0:
            drawText(D_80142460_151410, 0xFF, 0xFF, 0);
            break;

          case 1:
            drawText(D_80142464_151414, 0xFF, 0xFF, 0xFF);
            break;

          case 2:
            drawText(D_80142468_151418, 0xFF, 0, 0);
            break;

        }

        drawText(D_8014246C_15141C, (s32) (D_8014ED18 * 255.0f));
        drawText(D_80142470_151420, 0x80, 8, selectedZone->name);
      }
    }
    var_a1 = cameraTransition->framesRemaining;
    if (var_a1 < 0x32)
    {
      func_80097444_A63F4(activeCamera->yaw, activeCamera->pitch);
    }
    if (var_a1 == 0)
    {
      mapFlags |= 4;
      if ((selectedZone != NULL) || (D_8013D528_14C4D8 != NULL))
      {
        gDPLoadTextureBlock_4b(D_8005BB2C++, (u32) D_1010A80, 4, 32, 32, 0, 0 | 0x2, 0 | 0x2, 0, 0, 0, 0);
        gDPSetCombineLERP(D_8005BB2C++, 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0);
        gDPSetRenderMode(D_8005BB2C++, ((((((((0x8 | 0x40) | 0x100) | 0x80) | 0x4000) | 0) | (0 << 30)) | (0 << 26)) | (1 << 22)) | (0 << 18), ((((((((0x8 | 0x40) | 0x100) | 0x80) | 0x4000) | 0) | (0 << 28)) | (0 << 24)) | (1 << 20)) | (0 << 16));
        if (selectedZone != NULL)
        {
          if (0.0f == D_8014ED1C)
          {
            temp_f0_3 = D_8014ED18 + temp_f22;
            D_8014ED18 = (temp_f0_3 < 1.0) ? (temp_f0_3) : (1.0);
          }
          if (D_8014ED18 == 0.5)
          {
            func_800153D8_15FD8(0x91);
          }
          switch (selectedZone->unk3)
          {
            case 0:
              gDPSetPrimColor(D_8005BB2C++, 0, 0, 0xFF, 0xFF, 0x00, 0x96);
              break;

            case 1:
              gDPSetPrimColor(D_8005BB2C++, 0, 0, 0xFF, 0xFF, 0xFF, 0x96);
              break;

            case 2:
              gDPSetPrimColor(D_8005BB2C++, 0, 0, 0xFF, 0x00, 0x00, 0x96);
              break;

          }

          func_800966EC_A569C(NULL, selectedZone->unk0 * 256, selectedZone->unk1 * 256, selectedZone->unk2 * D_8014ED18_Marker, 1);
        }
        if ((D_8013D528_14C4D8 != 0) && (D_8014ED1C > 0.0f))
        {
          temp_f0_3 = D_8014ED1C;
          D_8014ED1C = (temp_f22 < temp_f0_3) ? (temp_f0_3 - temp_f22) : (0.0);
          switch (D_8013D528_14C4D8_Color->unk3)
          {
            case 0:
              gDPSetPrimColor(D_8005BB2C++, 0, 0, 0xFF, 0xFF, 0x00, 0x96);
              break;

            case 1:
              gDPSetPrimColor(D_8005BB2C++, 0, 0, 0xFF, 0xFF, 0xFF, 0x96);
              break;

            case 2:
              gDPSetPrimColor(D_8005BB2C++, 0, 0, 0xFF, 0x00, 0x00, 0x96);
              break;

          }

          var_t3 = D_8013D528_14C4D8_Label->unk0 * 256;
          func_800966EC_A569C(NULL, var_t3, (s16) (D_8013D528_14C4D8_Label->unk1 * 256), D_8013D528_14C4D8_Label->unk2 * D_8014ED1C, 1);
        }
      }
    }
    {
      gDPPipeSync(D_8005BB2C++);
      gDPSetCombineMode(D_8005BB2C++, G_CC_SHADE, G_CC_SHADE);
      var_s1 = 0xFF;
      while (var_s1--)
      {
        var_s0_4 = &alienInstances[var_s1];
        if ((((var_s0_4->typeIndex >= 2) && (var_s0_4->hitPoints > 0)) && (var_s0_4->typeIndex != 0x1A)) && (var_s0_4->typeIndex != 0x18))
        {
          func_80095D4C_A4CFC(var_s0_4->unk0, var_s0_4->unk4, 0xE6, 0xF, 0xF);
        }
      }

      var_s1 = D_80158FD8;
      if (var_s1--)
      {
        do
        {
          const VehicleInstance *vehicle;
          temp_t3 = D_80158E80[var_s1];
          temp_t3 &= 0xFF;
          vehicle = &vehicleInstances[temp_t3];
          if ((D_80052B34 != vehicle) && ((currentLevel != LEVEL_GREECE) || (vehicle->unk1A != 0x12)))
          {
            func_80095D4C_A4CFC(vehicle->unk0, vehicle->unk4, 0xF, 0xE6, 0xF);
          }
        }
        while (var_s1--);
      }
      if (cameraTransition->framesRemaining < 0x32)
      {
        temp_f0 = ((((f32) coss(D_8013D534_14C4E4)) / 32768.0) + 1.0) * 128.0;
        gDPSetPrimColor(D_8005BB2C++, 0, 0, 0xFF, temp_f0, temp_f0, 0xFF);
        gDPSetTextureLUT(D_8005BB2C++, 0 << 14);
        gDPSetCombineMode(D_8005BB2C++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
        do
        {
          gDPSetRenderMode(D_8005BB2C++, (((((((0x8 | 0x40) | 0) | 0) | 0x2000) | (0 << 30)) | (0 << 26)) | (1 << 22)) | (1 << 18), (((((((0x8 | 0x40) | 0) | 0) | 0x2000) | (0 << 28)) | (0 << 24)) | (1 << 20)) | (1 << 16));
        }
        while (0);
        gDPSetAlphaCompare(D_8005BB2C++, G_AC_NONE);
        temp_t3 = D_8014D50A;
        var_t4 = D_8014D509;
        D_8013D534_14C4E4_Update = D_8013D534_14C4E4 + 0x800;
        if (var_t4 < temp_t3)
        {
          do
          {
            temp_v0 = D_8014D408[var_t4];
            if (!(alienInstances[temp_v0].unk20 & ALIEN_FLAG_UNKL))
            {
              switch (alienInstances[temp_v0].typeIndex)
              {
                case 25:
                  gDPLoadTextureBlock_4b(D_8005BB2C++, (u32) D_50323B0, 3, 32, 32, 0, 0 | 0x2, 0 | 0x2, 0, 0, 0, 0);
                  func_800966EC_A569C(NULL, alienInstances[temp_v0].unk0, alienInstances[temp_v0].unk4, 4.0f, 1);
                  temp_t3 = D_8014D50A;
                  break;

                case 26:
                  gDPLoadTextureBlock_4b(D_8005BB2C++, (u32) D_50323B0, 3, 32, 32, 0, 0 | 0x2, 0 | 0x2, 0, 0, 0, 0);
                  func_800966EC_A569C(NULL, alienInstances[temp_v0].unk0, alienInstances[temp_v0].unk4, 4.0f, 1);
                  temp_t3 = D_8014D50A;
                  break;

                case 24:
                  gDPLoadTextureBlock_4b(D_8005BB2C++, (u32) D_50325B0, 3, 32, 32, 0, 0 | 0x2, 0 | 0x2, 0, 0, 0, 0);
                  func_800966EC_A569C(NULL, alienInstances[temp_v0].unk0, alienInstances[temp_v0].unk4, 4.0f, 1);
                  temp_t3 = D_8014D50A;
                  break;

              }

            }
            var_t4 += 1;
          }
          while (var_t4 < temp_t3);
        }
      }
      gDPSetCombineMode(D_8005BB2C++, G_CC_SHADE, G_CC_SHADE);
      markerBrightness = markerPulse / 40;
      func_80095D4C_A4CFC(D_80052B34->unk0, D_80052B34->unk4, markerBrightness, markerBrightness, markerBrightness);
      if (mapFlags & 0x20)
      {
        func_80095D4C_A4CFC(D_8014ED06, D_8014ED0A, markerBrightness, 0, markerBrightness);
      }
    }
    if (cameraTransition->framesRemaining < 0x32)
    {
      var_s1 = D_80158FD8;
      var_t3 = 0x7FFFFFFF;
      var_t0 = -1;
      if (((activeCamera == (&overviewCamera)) && (activeCamera->distance < 0x12C)) && (var_s1 >= 2))
      {
        do
        {
          temp_v0 = D_80158E80[var_s1 - 1];
          temp_a2_2 = vehicleInstances[temp_v0].unk4;
          temp_a1 = vehicleInstances[temp_v0].unk0;
          var_s1 -= 1;
          if (D_8021EA30[((((temp_a2_2 >> 8) + 0x80) >> 2) << 6) + (((temp_a1 >> 8) + 0x80) >> 2)] & 0xF0)
          {
            temp_f0 = (temp_a2_2 >> 7) + activeCamera->targetY;
            temp_f2 = (temp_a1 >> 7) - activeCamera->targetX;
            temp_f0 *= temp_f0;
            temp_f2 *= temp_f2;
            temp_f0 += temp_f2;
            temp_v1 = (s32) temp_f0;
            if (temp_v1 < 0)
            {
            }
            if (((D_80052B34 != (&vehicleInstances[temp_v0])) && (temp_v1 < var_t3)) && ((currentLevel != LEVEL_GREECE) || (vehicleInstances[temp_v0].unk1A != 0x12)))
            {
              var_t3 = temp_v1;
              var_t0 = temp_v0;
            }
          }
        }
        while (var_s1 >= 2);
      }
      temp_v0 = activeCamera->distance;
      if (var_t0 != D_8013D530_14C4E0)
      {
        var_f12 = D_8014ED20_Transition;
        D_8013D52C_14C4DC = D_8013D530_14C4E0;
        D_8014ED20 = 0.0f;
        D_8014ED24 = var_f12;
      }
      temp_f2 = D_8014ED20;
      var_f12 = D_8014ED24;
      if ((temp_v0 >= 0x12C) && (var_t0 != (-1)))
      {
        D_8013D52C_14C4DC = var_t0;
        var_f12 = temp_f2;
        var_t0 = -1;
      }
      gDPPipeSync(D_8005BB2C++);
      gSPSetGeometryMode(D_8005BB2C++, ((0x00000001 | 0x00000004) | 0x00010000) | 0x00000200);
      gSPClearGeometryMode(D_8005BB2C++, 0x00003000 | 0x00020000);
      gDPSetCycleType(D_8005BB2C++, 1 << 20);
      gDPSetRenderMode(D_8005BB2C++, (((3 << 30) | (2 << 26)) | (0 << 22)) | (0 << 18), (((((((((0x8 | 0x10) | 0x20) | 0x40) | 0) | 0) | 0x2000) | (0 << 28)) | (0 << 24)) | (1 << 20)) | (1 << 16));
      gDPSetTexturePersp(D_8005BB2C++, 1 << 19);
      gDPSetFogColor(D_8005BB2C++, 0, 0, 0, 0xFF);
      gSPFogFactor(D_8005BB2C++, 0x1900, 0xE800);
      {
        Gfx *_g = (Gfx *) (D_8005BB2C++);
        _g->words.w0 = (((unsigned int) ((((unsigned int) ((-65) - 3)) & ((0x01 << 8) - 1)) << 24)) | ((unsigned int) ((((unsigned int) G_MWO_aLIGHT_1) & ((0x01 << 16) - 1)) << 8))) | ((unsigned int) ((((unsigned int) 0x0a) & ((0x01 << 8) - 1)) << 0));
        _g->words.w1 = (unsigned int) (-1U);
      }
      ;
      {
        Gfx *_g = (Gfx *) (D_8005BB2C++);
        _g->words.w0 = (((unsigned int) ((((unsigned int) ((-65) - 3)) & ((0x01 << 8) - 1)) << 24)) | ((unsigned int) ((((unsigned int) G_MWO_bLIGHT_1) & ((0x01 << 16) - 1)) << 8))) | ((unsigned int) ((((unsigned int) 0x0a) & ((0x01 << 8) - 1)) << 0));
        _g->words.w1 = (unsigned int) ((D_8013D530_14C4E0 = var_t0, -1U));
      }
      ;
      gSPLightColor(D_8005BB2C++, LIGHT_2, 0x808080FF);
      gDPSetTextureLUT(D_8005BB2C++, 2 << 14);
      gDPSetAlphaCompare(D_8005BB2C++, G_AC_NONE);
      gDPPipeSync(D_8005BB2C++);
      D_8014ED20 = temp_f2;
      D_8014ED24 = var_f12;
      if (var_t0 != (-1))
      {
        temp_f2 = MIN(1, temp_f2 + temp_f22);
        sp2A0 = var_t0;
        temp_v1 = (s32) (temp_f2 * 256.0);
        vec2DC.unk4 = temp_v1;
        vec2DC.unk2 = temp_v1;
        vec2DC.unk0 = temp_v1;
        D_8014ED20 = temp_f2, func_800039D0_45D0(NULL, NULL, &vec2DC, D_8005BB38);
        temp_f2 = D_8014ED20;
        gSPMatrix(D_8005BB2C++, ((u32) (D_8005BB38++)) & 0x1FFFFFFF, (G_MTX_NOPUSH | G_MTX_MUL) | G_MTX_PROJECTION);
        if (temp_f22 <= temp_f2)
        {
          D_8014ED20 = temp_f2, func_80097B74_A6B24(sp2A0, (s32) ((vehicleInstances[sp2A0].unk0 >> 5) / temp_f2), (s32) ((-(vehicleInstances[sp2A0].unk4 >> 5)) / temp_f2), 0, 0x4000 - vehicleInstances[sp2A0].unk6);
        }
        func_80097E1C_A6DCC(activeCamera);
      }
      var_f12 = D_8014ED24;
      if (D_8013D52C_14C4DC != (-1U))
      {
        temp_f0_3 = var_f12;
        var_f12 = (temp_f0_3 < temp_f22) ? (0.0) : (temp_f0_3 - temp_f22);
        temp_f0_3 = var_f12;
        D_8014ED24 = var_f12;
        if (temp_f22 <= temp_f0_3)
        {
          temp_v1 = (s32) (temp_f0_3 * 256.0);
          vec2DC.unk4 = temp_v1;
          vec2DC.unk2 = temp_v1;
          vec2DC.unk0 = temp_v1;
          func_800039D0_45D0(NULL, NULL, &vec2DC, D_8005BB38);
          var_f12 = D_8014ED24;
          gSPMatrix(D_8005BB2C++, ((u32) (D_8005BB38++)) & 0x1FFFFFFF, (G_MTX_NOPUSH | G_MTX_MUL) | G_MTX_PROJECTION);
          func_80097B74_A6B24(D_8013D52E_14C4DE, (s32) ((vehicleInstances[D_8013D52C_14C4DC].unk0 >> 5) / var_f12), (s32) ((-(vehicleInstances[D_8013D52C_14C4DC].unk4 >> 5)) / var_f12), 0, 0x4000 - vehicleInstances[D_8013D52C_14C4DC].unk6);
          func_80097E1C_A6DCC(activeCamera);
        }
      }
      temp_v0 = activeCamera->distance;
      temp_t3 = D_8014ED2C;
      if (temp_v0 >= 0x12C)
      {
        temp_f0_3 = D_8014ED28;
        D_8014ED28 = (temp_f0_3 < temp_f22) ? (0.0) : (temp_f0_3 - temp_f22);
      }
      if (temp_v0 < 0x12C)
      {
        D_8014ED28 = MIN(1, D_8014ED28 + temp_f22);
      }
      if ((temp_t3 == 1) || (D_8014ED2D == 1))
      {
        if (activeCamera == (&playerCamera))
        {
          sp2B8 = 1.0f;
        }
        else
          if (activeCamera == (&interpolatedCamera))
        {
          if (temp_t3 == 1)
          {
            temp_a2_2 = D_8014ED2E;
            if (temp_a2_2 >= 0x2001)
            {
              sp2B8 = ((f32) (temp_a2_2 - 0x2000)) / 8192;
              D_8014ED2E = temp_a2_2;
            }
            else
            {
              sp2B8 = 0.0f;
            }
          }
          else
            if ((temp_a2_2 = D_8014ED2E) < 0x2000)
          {
            sp2B8 = ((f32) (0x2000 - temp_a2_2)) / 8192;
            D_8014ED2E = temp_a2_2;
          }
          else
          {
            sp2B8 = 0.0f;
          }
        }
        if (D_80052B34->unk1A == 0)
        {
          vec2D4.unk0 = D_80052B34->unk0 >> 7;
          vec2D4.unk2 = (-D_80052B34->unk4) >> 7;
          temp_v1 = (s32) (12.0f * sp2B8);
          vec2D4.unk4 = (s32) (7.0f * sp2B8);
          vec2CC.unk0 = 0x4000 - D_80052B34->unk6;
          vec2CC.unk2 = 0;
          vec2CC.unk4 = 0;
          vec2DC.unk4 = temp_v1;
          vec2DC.unk2 = temp_v1;
          vec2DC.unk0 = temp_v1;
          func_800039D0_45D0(&vec2D4, &sp2B0, NULL, D_8005BB38);
          gSPMatrix(D_8005BB2C++, ((u32) (D_8005BB38++)) & 0x1FFFFFFF, (G_MTX_NOPUSH | G_MTX_LOAD) | G_MTX_MODELVIEW);
          func_800039D0_45D0(NULL, &vec2CC, &vec2DC, D_8005BB38);
          gSPMatrix(D_8005BB2C++, ((u32) (D_8005BB38++)) & 0x1FFFFFFF, (G_MTX_NOPUSH | G_MTX_MUL) | G_MTX_MODELVIEW);
          gSPSetGeometryMode(D_8005BB2C++, 0x00020000);
          if ((sp2B8 > 0.0f) && ((activeCamera == (&playerCamera)) || (activeCamera == (&interpolatedCamera))))
          {
            func_80097994_A6944();
          }
        }
        else
        {
          
          vec2DC.unk0 = vec2DC.unk2 = vec2DC.unk4 = (s32) (sp2B8 * 256.0);
                    
          func_800039D0_45D0(NULL, NULL, &vec2DC, D_8005BB38);
          gSPMatrix(D_8005BB2C++, ((u32) (D_8005BB38++)) & 0x1FFFFFFF, (G_MTX_NOPUSH | G_MTX_MUL) | G_MTX_PROJECTION);
          if (sp2B8 > 0.0f)
          {
            func_80097B74_A6B24(D_80052B34 - vehicleInstances, (s32) ((D_80052B34->unk0 >> 5) / sp2B8), (s32) (((-D_80052B34->unk4) >> 5) / sp2B8), 0, 0x4000 - D_80052B34->unk6);
          }
        }
      }
    }
    if (cameraTransition->framesRemaining < 0x32)
    {
      func_80097E1C_A6DCC(activeCamera);
      func_80096BC4_A5B74(((s16) ((s32) activeCamera->targetX)) * 128, ((s16) ((s32) activeCamera->targetY)) * 128);
      gDPLoadTLUT_pal16(D_8005BB2C++, 0, (u32) D_5032390);
      gDPLoadTextureBlock_4b(D_8005BB2C++, (u32) D_5032190, 2, 32, 32, 0, 0 | 0x2, 0 | 0x2, 0, 0, 0, 0);
      gDPSetTextureLUT(D_8005BB2C++, 2 << 14);
      gDPSetTexturePersp(D_8005BB2C++, 1 << 19);
      gDPSetCombineMode(D_8005BB2C++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
      gDPSetPrimColor(D_8005BB2C++, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF);
      gDPSetRenderMode(D_8005BB2C++, (((((((0x8 | 0x40) | 0) | 0) | 0x2000) | (0 << 30)) | (0 << 26)) | (1 << 22)) | (1 << 18), (((((((0x8 | 0x40) | 0) | 0) | 0x2000) | (0 << 28)) | (0 << 24)) | (1 << 20)) | (1 << 16));
      if (D_8014ED2C != 3)
      {
        func_800966EC_A569C(activeCamera, D_80052B34->unk0, D_80052B34->unk4, activeCamera->distance * 0.02, 4);
      }
      gDPSetTextureLUT(D_8005BB2C++, 0 << 14);
    }
    if (D_8014ED2C == 3)
    {
      gDPLoadTextureBlock_4b(D_8005BB2C++, (u32) D_1010A80, 4, 32, 32, 0, 0 | 0x2, 0 | 0x2, 0, 0, 0, 0);
      gDPSetCombineLERP(D_8005BB2C++, 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0);
      gDPSetRenderMode(D_8005BB2C++, ((((((((0x8 | 0x40) | 0x100) | 0x80) | 0x4000) | 0) | (0 << 30)) | (0 << 26)) | (1 << 22)) | (0 << 18), ((((((((0x8 | 0x40) | 0x100) | 0x80) | 0x4000) | 0) | (0 << 28)) | (0 << 24)) | (1 << 20)) | (0 << 16));
      gDPSetPrimColor(D_8005BB2C++, 0, 0, 0x80, 0xFF, 0xFF, 0xC8);
      sp2A0 = (D_8013D3CC_14C37C[currentLevel - 1] + D_80048030) & 0xFF;
      func_800966EC_A569C(activeCamera, D_8013D3D4_14C384[sp2A0].x * 256, D_8013D3D4_14C384[sp2A0].z * 256, D_8013D3D4_14C384[sp2A0].size, 1);
      temp_f0 = D_8013D3D4_14C384[sp2A0].x * 2;
      temp_f2 = ((-D_8013D3D4_14C384[sp2A0].z) * 2) - 0x2E;
      stageMarkerCamera.targetX = temp_f0;
      stageMarkerCamera.targetY = temp_f2;
    }
    if (cameraTransition->framesRemaining == 0)
    {
      gDPSetPrimColor(D_8005BB2C++, 0, 0, 0xA0, 0x00, 0xA0, 0xAA);
      if (((D_8014ED2D == 2) || (D_8014ED34 != 0)) && ((D_8014ED2C == 2) || ((D_8014ED2D == 2) && (D_8014ED34 == 0))))
      {
        if (D_8014ED30 == (-1))
        {
          temp_v1 = func_8000A2B8_AEB8(D_80142478_151428, 0) + 0x20;
        }
        else
          if (((s32) D_8014ED34) == 1)
        {
          var_t3 = D_8014ED30_Label;
          if ((var_t3 == 4) || (D_8013D2A6_14C256[(((temp_v0 = (currentLevel << 2) + currentLevel, (s32) ((((u32) temp_v0) << 2) + ((u32) temp_v0)))) + (var_t3 * 5)) + 5] == 0))
          {
            temp_v1 = func_8000A2B8_AEB8(D_80142488_151438, 0) + 0x20;
          }
          else
          {
            temp_v1 = func_8000A2B8_AEB8(D_80142498_151448, 0) + 0x20;
          }
        }
        else
        {
          temp_v1 = func_8000A2B8_AEB8(D_801424A0_151450, 0) + 0x20;
        }
        var_a1 = temp_v1 >> 1;
        var_t0 = D_8014ED32;
        func_800092B8_9EB8(((((s32) D_80068084) / 2) - var_a1) << 2, (var_t0 + 0xAE) << 2, ((((s32) D_80068084) / 2) + var_a1) << 2, (var_t0 + 0xD4) << 2, 2U);
      }
      else
      {
        if (D_8013D528_14C4D8 != 0)
        {
          temp_v1 = func_8000A2B8_AEB8(D_8013D528_14C4D8->name, 0) + 0x20;
        }
        else
        {
          temp_v1 = 0;
        }
        if (selectedZone != NULL)
        {
          var_s1 = func_8000A2B8_AEB8(selectedZone->name, 0) + 0x20;
        }
        else
        {
          var_s1 = 0;
        }
        temp_t3 = var_s1;
        if (D_8014ED2C == 1)
        {
          temp_t3 = temp_v1;
        }
        if ((D_8014ED1C > 0.0f) || (D_8014ED2C == 1))
        {
          if ((temp_v1 < temp_t3) || (temp_t3 == 0))
          {
            temp_v1 = ((s32) ((1.0 - D_8014ED1C_Label) * ((f32) (temp_t3 - temp_v1)))) + temp_v1;
          }
          if ((D_8013D528_14C4D8_Label != 0) && (temp_v1 > 0))
          {
            var_a1 = temp_v1 >> 1;
            var_t0 = D_8014ED32;
            func_800092B8_9EB8((((((s32) D_80068084) / 2) - var_a1) - 5) << 2, (var_t0 + 0xAE) << 2, ((((s32) D_80068084) / 2) + var_a1) << 2, (var_t0 + 0xD4) << 2, 2U);
          }
        }
        else
        {
          if (temp_t3 < temp_v1)
          {
            temp_t3 = ((s32) ((1.0 - D_8014ED18) * ((f32) (temp_v1 - temp_t3)))) + temp_t3;
          }
          if ((selectedZone != NULL) && (temp_t3 > 0))
          {
            var_a1 = temp_t3 >> 1;
            var_t0 = D_8014ED32;
            func_800092B8_9EB8((((((s32) D_80068084) / 2) - var_a1) - 5) << 2, (var_t0 + 0xAE) << 2, ((((s32) D_80068084) / 2) + var_a1) << 2, (var_t0 + 0xD4) << 2, 2U);
          }
        }
      }
    }
    markerPulse += 0x190;
    gDPPipeSync(D_8005BB2C++);
    gDPSetTextureLUT(D_8005BB2C++, 0 << 14);
    gDPSetCycleType(D_8005BB2C++, 0 << 20);
    if (sp27C == 0)
    {
      gDPSetCombineMode(D_8005BB2C++, G_CC_DECALRGBA, G_CC_DECALRGBA);
      sp27C = func_8000E53C_F13C();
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
      gDPPipeSync(D_8005BB2C++);
      func_80017CA4_188A4();
    }
    func_8000B044_BC44();
    func_8000505C_5C5C();
    var_a1 = cameraTransition->framesRemaining;
    if (var_a1 != 0)
    {
      var_a1 -= 1;
    }
    revealFrame += 1;
    D_80052AD8++;
    if (isButtonNewlyPressed(0, 0x5000))
    {
      if (D_8014ED2C == 3)
      {
        func_80018D58_19958();
      }
      D_8014ED56 = 0;
      break;
    }
    cameraTransition->framesRemaining = var_a1;
  }

  func_8000AFDC_BBDC();
  func_800056A8_62A8();
  func_800056A8_62A8();
  if ((D_80052ACA == 2) && (currentLevel != LEVEL_COMET))
  {
    func_80011D6C_1296C(6);
  }
  else
  {
    func_80011D6C_1296C(D_80047F93);
  }
  func_800050C4_5CC4();
  D_80052ACC = 0;
  gameplayMode = GAMEPLAY_MODE_NORMAL;
  func_80013324_13F24();
}
#else
#pragma GLOBAL_ASM("asm/nonmatchings/overlay_gameplay/outside/A49A0/func_8009811C_A70CC.s")
#endif
