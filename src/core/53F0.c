#include <ultra64.h>
#include "common.h"
#include "core/linker_symbols.h"
#include "core/terrain_lookup.h"
#include "libultra/initialize.h"
#include "linker/rom_assets.h"
#include "linker/segmented_assets.h"
#include "overlay_gameplay/outside/linker_symbols.h"
#include "core/17EE0.h"
#include "core/AD60.h"
#include "core/E830.h"
#include "overlay_gameplay/entry.h"
#include "core/loader.h"
#include "core/FD80.h"
#include "core/53F0.h"
#include "core/1B100.h"
#include "core/12C80.h"
#include "core/1050.h"

/* Defined here for codegen (IDO shares a %hi across a variable's offsets only when it is
 * defined in the same file); commons.c and commons_2.c hold them. Made common symbols before linking
 * (common_symbols.txt), as the original link had them. */
BitFlags64 D_8004DC48;
Flags2x32 D_8004DC50;
u8 weaponSlots[7];

s16 languageIndex = 0;    // Language (US D_800313D0_31FD0) (src: GUESS, high)
s32 viRetraceCount = 0;
s16 D_800313D8 = 0;
s16 D_800313DC = 0;
s16 D_800313E0 = 0;
s16 D_800313E4_31FE4 = 0;
u8 D_800313E8_31FE8 = 0x5A;
u8 D_800313EC_31FEC = 0x50;
u8 D_800313F0_31FF0 = 0x50;
u8 D_800313F4_31FF4 = 0x80;
s16 D_800313F8_31FF8 = 0x03CF;
s16 D_800313FC_31FFC = 0x03E8;


// US func_800047F0_53F0 (src: GUESS, high)
f32 SquareF32(f32 arg0) {
	return arg0 * arg0;
}

// US func_800047FC_53FC (src: GUESS, high)
s32 SquareS16(s16 arg0) {
	return arg0 * arg0;
}

// US func_80004818_5418
// in this func "tiles" should be understood as dividing the level into a 256x256 2d grid. height is not a factor.
// other funcs may use a different convention- example TerrainObjects divide the level into 64x64 "cells"
s32 IsPlayerWithinXTilesOf(s8 arg0, s8 arg1, u8 arg2) {
	s8 x = (s8)(currentPlayerVehicle->positionX >> 8);
	s8 z = (s8)(currentPlayerVehicle->positionZ >> 8);
	s32 dx, dz, abs_dx, abs_dz;

	dx = x - arg0;
	if (dx >= 0) {
		abs_dx = dx;
	} else {
		abs_dx = -dx;
	}
	if (abs_dx < arg2) {
		dz = z - arg1;
		if (dz >= 0) {
			abs_dz = dz;
		} else {
			abs_dz = -dz;
		}
		if (abs_dz < arg2) {
			return 1;
		}
	}
	return 0;
}

void func_800048B8_54B8(void)
{
	s32 i;
	for (i = 0; i < ARRAY_COUNT(D_80047970); i++) {
		D_80047970[i] = 0;
	}
}

void func_800048E8_54E8(void)
{
	s32 i;
	for (i = 0; i < (sizeof(D_80047F40) / sizeof(D_80047F40[0])); i++)
	{
		D_80047F40[i] = 0;
	}
}

void func_80004918_5518(void)
{
	s32 i;
	for (i = 0; i < (sizeof(D_80047D40) / sizeof(D_80047D40[0])); i++)
	{
		D_80047D40[i] = 0;
	}
}

void func_80004948_5548(void) {
	u16 temp_v0;

	temp_v0 = (&D_80047748)[skyBackDrop];
	D_80047740.unk0 = (s8) ((s32) (temp_v0 & 0xF800) >> 8);
	D_80047740.unk1 = (s8) ((s32) (temp_v0 & 0x7C0) >> 3);
	D_80047740.unk2 = (s8) ((temp_v0 & 0x3E) * 4);
	temp_v0 = (&D_80047748)[D_802D48CF];
	D_8004773C.unk0 = (s8) ((s32) (temp_v0 & 0xF800) >> 8);
	D_8004773C.unk1 = (s8) ((s32) (temp_v0 & 0x7C0) >> 3);
	D_8004773C.unk2 = (s8) ((temp_v0 & 0x3E) * 4);
}

void func_800049D4_55D4(u16 arg0, u16 arg1) {
	D_80047740.unk0 = (s8) ((s32) (arg0 & 0xF800) >> 8);
	D_80047740.unk1 = (s8) ((s32) (arg0 & 0x7C0) >> 3);
	D_80047740.unk2 = (s8) ((arg0 & 0x3E) * 4);
	D_8004773C.unk0 = (s8) ((s32) (arg1 & 0xF800) >> 8);
	D_8004773C.unk1 = (s8) ((s32) (arg1 & 0x7C0) >> 3);
	D_8004773C.unk2 = (s8) ((arg1 & 0x3E) * 4);
}

void func_80004A38_5638(u8 arg0, s8 *arg1, s8 *arg2, s8 *arg3) {
	if ((currentLevel == LEVEL_JAVA) && (func_8000726C_7E6C(0x21) == 0)) {
		*arg1 = 0xC;
		*arg2 = 0xC;
		*arg3 = 0xA;
		return;
	}
	*arg1 = (s8) ((s32) (((u16 *)&skyBackDropCMAP)[arg0] & 0xF800) >> 0xB);
	*arg2 = (s8) ((s32) (((u16 *)&skyBackDropCMAP)[arg0] & 0x7C0) >> 6);
	*arg3 = (s8) ((s32) (((u16 *)&skyBackDropCMAP)[arg0] & 0x3E) >> 1);
}

void func_80004AEC_56EC(void)
{
	s16 temp_t9;
	u16 temp_v1;
	u8 sp3B;
	u8 sp3A;
	u8 sp39;
	s16 i;
	if (currentLevel == LEVEL_JAVA)
	{
		for (i = 0; i < 0x100; i++)
		{
			func_80004A38_5638(i, &sp3B, &sp3A, &sp39);
			temp_t9 = ((s16) (sp3B << 11)) + (sp3A << 6);
			temp_t9 = temp_t9 + (sp39 * 2);
			((u16 *) (&D_802D4AD0))[i] = temp_t9;
			((u16 *) (&D_80047748))[i] = temp_t9;
		}
	}
	else
	{
		for (i = 0; i < 0x100; i++)
		{
			temp_v1 = ((u16 *) (&skyBackDropCMAP))[i];
			((u16 *) (&D_802D4AD0))[i] = temp_v1;
			((u16 *) (&D_80047748))[i] = temp_v1;
		}
	}
	func_80004948_5548();
	leoInitUnit_atten();
}

void leoInitUnit_atten(void) {
	leomecha_bss_0004 = 1;
}

void func_80004C34_5834(void) {
	s16 var_v0;

	if (leomecha_bss_0004 != 0) {
		for (var_v0 = 0; var_v0 < 0x100; var_v0++) {
			((u16 *)&D_80047748)[var_v0] = ((u16 *)&D_802D4AD0)[var_v0];
		}
		leomecha_bss_0004 = 0;
	}
}

void func_80004C8C_588C(void) {
	gSPSegment(displayListCursor++, 0x02, K0_TO_PHYS(D_8005BB20));
}

void func_80004CC8_58C8(void) {
	gSPViewport(displayListCursor++, OS_PHYSICAL_TO_K0(currentViewport));
	gSPClearGeometryMode(displayListCursor++, 0xFFFFFFFF);
	gSPSetGeometryMode(displayListCursor++, G_SHADE | G_SHADING_SMOOTH);
}

void func_80004D38_5938(void) {
	gSPDisplayList(displayListCursor++, K0_TO_PHYS(D_80031260));
	gDPSetScissor(displayListCursor++, G_SC_NON_INTERLACE, 0, 0, displayWidth, screenHeight);
}

void func_80004DDC_59DC(u8 arg0, u8 arg1, u8 arg2, s32 arg3, s32 arg4) {
	if (arg3 < 0) {
		arg3 = 0;
	}
	if (screenHeight < arg4) {
		arg4 = screenHeight;
	}

	gDPPipeSync(displayListCursor++);
	gDPSetCycleType(displayListCursor++, G_CYC_FILL);
	gDPSetColorImage(displayListCursor++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 320, K0_TO_PHYS(D_8005BB48[D_80031B84_32784]));
	gDPSetFillColor(displayListCursor++, ((((arg0 << 8) & 0xF800) | ((arg1 * 8) & 0x7C0) | (((s32)arg2 >> 2) & 0x3E) | 1) << 16) | (((arg0 << 8) & 0xF800) | ((arg1 * 8) & 0x7C0) | (((s32)arg2 >> 2) & 0x3E) | 1));
	gDPPipeSync(displayListCursor++);
	gDPFillRectangle(displayListCursor++, 0, arg3, displayWidth - 1, arg4);
	gDPSetCycleType(displayListCursor++, G_CYC_1CYCLE);
	gDPPipeSync(displayListCursor++);
}

void func_80004F64_5B64(void) {
	gDPPipeSync(displayListCursor++);
	gDPSetCycleType(displayListCursor++, G_CYC_FILL);
	gDPSetColorImage(displayListCursor++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 320, &zBufferPhysical);
	gDPSetFillColor(displayListCursor++, 0xFFFCFFFC);
	gDPFillRectangle(displayListCursor++, 0, 0, displayWidth - 1, screenHeight - 1);
	gDPSetCycleType(displayListCursor++, G_CYC_1CYCLE);
	gDPPipeSync(displayListCursor++);
}

// US func_8000505C_5C5C (src: GUESS, medium)
// EU func_8000505C_5C5C
void EndAndSubmitDisplayList(void) {
	gDPFullSync(displayListCursor++);
	gSPEndDisplayList(displayListCursor++);
	osSendMesg(&displayListDoneMesgQueue, &D_800314CC_320CC, 1);
}

// US func_800050C4_5CC4 (src: GUESS, medium)
// EU func_800050C4_5CC4
void BeginDisplayList(void) {
	osRecvMesg(&frameStartMesgQueue, &D_80068038, OS_MESG_BLOCK);
	func_80011E14_12A14((u8)currentLevel);
	func_80004CC8_58C8();
	func_80004D38_5938();
}

void func_80005110_5D10(s16 arg0, s16 arg1, u8 arg2, u8 arg3, u8 arg4) {
	u8 alpha = 0xFF;
	vertexCursor[0].v.ob[0] = -arg0 / 2;
	vertexCursor[0].v.ob[1] = -arg1 / 2;
	vertexCursor[0].v.ob[2] = 0;
	vertexCursor[0].v.flag = 0;
	vertexCursor[0].v.tc[0] = D_800313E4_31FE4 + 0x40;
	vertexCursor[0].v.tc[1] = D_800313E4_31FE4 + 0x40;
	vertexCursor[0].v.cn[0] = arg2;
	vertexCursor[0].v.cn[1] = arg3;
	vertexCursor[0].v.cn[2] = arg4;
	vertexCursor[0].v.cn[3] = alpha;
	vertexCursor[1].v.ob[0] = arg0 / 2;
	vertexCursor[1].v.ob[1] = -arg1 / 2;
	vertexCursor[1].v.ob[2] = 0;
	vertexCursor[1].v.flag = 0;
	vertexCursor[1].v.tc[0] = D_800313E4_31FE4 + 0xFC0;
	vertexCursor[1].v.tc[1] = D_800313E4_31FE4 + 0x40;
	vertexCursor[1].v.cn[0] = arg2;
	vertexCursor[1].v.cn[1] = arg3;
	vertexCursor[1].v.cn[2] = arg4;
	vertexCursor[1].v.cn[3] = alpha;
	vertexCursor[2].v.ob[0] = -arg0 / 2;
	vertexCursor[2].v.ob[1] = arg1 / 2;
	vertexCursor[2].v.ob[2] = 0;
	vertexCursor[2].v.flag = 0;
	vertexCursor[2].v.tc[0] = D_800313E4_31FE4 + 0x40;
	vertexCursor[2].v.tc[1] = D_800313E4_31FE4 + 0xFC0;
	vertexCursor[2].v.cn[0] = arg2;
	vertexCursor[2].v.cn[1] = arg3;
	vertexCursor[2].v.cn[2] = arg4;
	vertexCursor[2].v.cn[3] = alpha;
	vertexCursor[3].v.ob[0] = arg0 / 2;
	vertexCursor[3].v.ob[1] = arg1 / 2;
	vertexCursor[3].v.ob[2] = 0;
	vertexCursor[3].v.flag = 0;
	vertexCursor[3].v.tc[0] = D_800313E4_31FE4 + 0xFC0;
	vertexCursor[3].v.tc[1] = D_800313E4_31FE4 + 0xFC0;
	vertexCursor[3].v.cn[0] = arg2;
	vertexCursor[3].v.cn[1] = arg3;
	vertexCursor[3].v.cn[2] = arg4;
	vertexCursor[3].v.cn[3] = alpha;
	gSPVertex(displayListCursor++, OS_PHYSICAL_TO_K0(vertexCursor), 4, 0);
	gSP2Triangles(displayListCursor++, 0, 1, 2, 0, 1, 3, 2, 0);
	vertexCursor += 4;
}

void func_800053A0_5FA0(s16 arg0, s16 arg1, u16 arg2, u16 arg3, u8 arg4) {
	Unk80052B40 sp60;
	Unk80052B40 sp58;

	sp60 = D_800315C4_321C4;
	sp58 = D_800315CC_321CC;
	sp60.unk0 = arg0;
	sp60.unk2 = arg1;
	sp58.unk0 = arg2;
	sp58.unk2 = arg3;
	guOrtho(matrixCursor, 0.0f, 320.0f, 240.0f, 0.0f, -10000.0f, 10000.0f, 1.0f);
	gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_PROJECTION);
	gSPClearGeometryMode(displayListCursor++, G_ZBUFFER | G_CULL_BACK | G_FOG | G_LIGHTING);
	gDPPipeSync(displayListCursor++);
	gDPSetCycleType(displayListCursor++, G_CYC_1CYCLE);
	gDPSetTextureLUT(displayListCursor++, G_TT_NONE);
	gDPSetCombineMode(displayListCursor++, G_CC_PRIMITIVE, G_CC_PRIMITIVE);
	gDPSetPrimColor(displayListCursor++, 0, 0, 0x1E, 0x1E, 0x1E, arg4 * 2);
	gDPSetRenderMode(displayListCursor++, G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2);
	gDPPipeSync(displayListCursor++);
	func_800039D0_45D0(&sp60, 0, &sp58, matrixCursor);
	gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
	func_80005110_5D10(0x3C, 0x3C, 0x1E, 0x1E, 0x1E);
	gDPPipeSync(displayListCursor++);
}

void func_80005654_6254(u8 arg0, u8 arg1, u8 arg2) {
	BeginDisplayList();
	func_80004DDC_59DC(arg0, arg1, arg2, 0, screenHeight - 1);
	EndAndSubmitDisplayList();
}

void func_800056A8_62A8(void) {
	func_80005654_6254(0, 0, 0);
}

// US func_800056D0_62D0
s32 GetTerrainSurfaceType(s16 arg0, s16 arg1) {
	u16 *p;

	p = (u16 *)((u8 *)terrainHeightmap + ((arg1 >> 8) << 9) + ((arg0 >> 8) << 1));
	return ((u32)*p >> 0xF) ? 0 : D_8003E460_3F060[(((u32)*p << 0x16) >> 0x1C) | (((D_8021F250[((arg1 >> 10) << 6) + (arg0 >> 10)] & 0xF) + (currentLevel * 0xC) - 0xC) << 4)];
}

s32 leomecha_bss_0004 = 0;
f32 D_80031404 = 1.0f;
s32 D_80031408 = 0;
f32 D_8003140C = 0.0f;
s32 D_80031410 = 0;
s32 D_80031414 = 0;
f32 D_80031418 = 1.8f;
f32 D_8003141C = 0.6f; // Fraction of damage to Adam in easy mode
s32 gameState = 0x7B; // (US D_80031420) (src: EXE, high)
s32 D_80031424[] = {0, 0, 1, 2, 3, 4, 0x29, 0x4B, 0x4F, 0x14, 0};

s32 D_80031450_32050 = 0;
s32 D_80031454 = 0;
s32 D_80031458[] = {0x69, 0x6A, 0x6D, 0x6B, 0x6C, 0x05, 0x05};
s32 D_80031474[] = {0, 5, 6, 7, 8, 9, 10, 11, 12, 13, 20, 0, 1, 9, 21, 22, 23, 24, 0, 0};
s8 D_800314C4 = 0x19; // Number humans killed to end game?
s32 D_800314C8_320C8 = 0;
OSMesg D_800314CC_320CC = 1;

Vp D_800314D0_320D0[] = {
	640, 480, 511, 0, 640, 480, 511, 0,
	640, 320, 511, 0, 640, 480, 511, 0
};

u8 *levelNamesEnglish[] = { // (US D_800314F0_320F0) (src: GUESS, high)
	(u8 *)"Frontend",
	(u8 *)"Greece",
	(u8 *)"Java",
	(u8 *)"America",
	(u8 *)"Siberia",
	(u8 *)"Comet",
};

u8 *levelNamesFrench[] = { // (US D_80031508_32108) (src: GUESS, high)
	(u8 *)"Frontend",
	(u8 *)"Gr\350ce",
	(u8 *)"Java",
	(u8 *)"USA",
	(u8 *)"Sib\351rie",
	(u8 *)"Com\350te",
};

u8 *levelNamesGerman[] = { // (US D_80031520_32120) (src: GUESS, high)
	(u8 *)"Frontend",
	(u8 *)"Griechenland",
	(u8 *)"Java",
	(u8 *)"Amerika",
	(u8 *)"Sibirien",
	(u8 *)"Komet",
};

u8 *levelNumberStrings[] = { // (US D_80031538_32138) (src: GUESS, high)
	(u8 *)"-1-",
	(u8 *)"-2-",
	(u8 *)"-3-",
	(u8 *)"-4-",
	(u8 *)"-5-",
};

BeaconEntry beaconTable[5][6] = {
	{{  -97,   -7, 0x00, 0x00 }, {  -12,   40, 0x00, 0x00 }, {   97,   77, 0x00, 0x00 }, {  -93,   -8, 0x00, 0x00 }, {  -93,   -7, 0x00, 0x00 }, {  -92,   -6, 0x00, 0x00 }},
	{{   33,   95, 0x00, 0x00 }, {   94,   15, 0x00, 0x00 }, {  -32,  -63, 0x00, 0x00 }, {  -53,  103, 0x00, 0x00 }, {  -93,   -7, 0x00, 0x00 }, {  -92,   -6, 0x00, 0x00 }},
	{{  -60,  100, 0x00, 0x00 }, {   15,  -35, 0x00, 0x00 }, {   44,   94, 0x00, 0x00 }, {  -93,   -8, 0x00, 0x00 }, {  -93,   -7, 0x00, 0x00 }, {  -92,   -6, 0x00, 0x00 }},
	{{   40,   44, 0x00, 0x00 }, {  -47,   46, 0x00, 0x00 }, {  -76,   23, 0x00, 0x00 }, {    7,  -84, 0x00, 0x00 }, {  -93,   -7, 0x00, 0x00 }, {  -92,   -6, 0x00, 0x00 }},
	{{  -97,   -7, 0x00, 0x00 }, {  -97,   -8, 0x00, 0x00 }, {  -94,   -6, 0x00, 0x00 }, {  -93,   -8, 0x00, 0x00 }, {  -93,   -7, 0x00, 0x00 }, {  -92,   -6, 0x00, 0x00 }},
};

Unk80052B40 D_800315C4_321C4 = { 0, 0, 0 };
Unk80052B40 D_800315CC_321CC = { 0, 0, 0x100 };

// US func_8000577C_637C (src: GUESS, medium)
// EU func_8000577C_637C
void SetRainbowTextColor(void) {
	static s32 textColorPhase = 0;
	s32 phase;

	textColorPhase += 10;
	if (textColorPhase >= 300) {
		textColorPhase = 0;
	}
	phase = textColorPhase % 300;
	if (phase < 100) {
		drawText("%C", 250 - textColorPhase, textColorPhase + 150, 150);
		return;
	}
	if (phase < 200) {
		drawText("%C", 150, 350 - textColorPhase, textColorPhase + 50);
		return;
	}
	drawText("%C", textColorPhase - 50, 150, 450 - textColorPhase);
}

Vtx D_800315D8_321D8[] = {
	{ {{ -1, -1, 0 }, 0, { 0, 0 }, { 0, 0, 0, 0xFF }} },
	{ {{ -1,  1, 0 }, 0, { 0, 2048 }, { 0, 0, 0, 0xFF }} },
	{ {{  1, -1, 0 }, 0, { 2048, 0 }, { 0, 0, 0, 0xFF }} },
	{ {{  1,  1, 0 }, 0, { 2048, 2048 }, { 0, 0, 0, 0xFF }} },
};

f32 D_80031618_32218 = 1.5f;
s32 D_8003161C_3221C = -150;

Unk80031620 D_80031620_32220[] = {
	{ 0xD5, 0xE5, 0xF0, 0x00 },
	{ 0x5F, 0x5E, 0x4F, 0x00 },
	{ 0xFF, 0xA0, 0x27, 0x00 },
	{ 0x95, 0x99, 0x8F, 0x00 },
	{ 0x2A, 0x03, 0x00, 0x00 },
};

/* Fog near/far pair for each level: [(currentLevel - 1) * 2] is near, [+ 1] is far.
 * Kept as a flat s16 array: a struct or [5][2] array lets IDO fold the "- 1" into
 * the load offset, which doesn't match. */
s16 D_80031634_32234[10] = {
	986, 993, /* Greece */
	968, 992, /* Java */
	986, 996, /* America */
	980, 995, /* Siberia */
	988, 992, /* Comet */
};

// US func_80005844_6444 (src: GUESS, medium)
// EU func_80005844_6444
void DrawFullScreenColorQuad(u8 arg0, u8 arg1, u8 arg2, u8 arg3) {
	guOrtho(matrixCursor, -1.0f, 1.0f, -1.0f, 1.0f, -10.0f, 10.0f, 1.0f);
	gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_PUSH | G_MTX_LOAD | G_MTX_PROJECTION);
	guLookAt(matrixCursor, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f);
	gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_PUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
	gDPPipeSync(displayListCursor++);
	gDPSetRenderMode(displayListCursor++, G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2);
	gSPClearGeometryMode(displayListCursor++, G_ZBUFFER | G_LIGHTING);
	gDPSetCombineMode(displayListCursor++, G_CC_PRIMITIVE, G_CC_PRIMITIVE);
	gDPSetPrimColor(displayListCursor++, 0, 0, arg0, arg1, arg2, arg3);
	gSPTexture(displayListCursor++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_OFF);
	gSPVertex(displayListCursor++, K0_TO_PHYS(D_800315D8_321D8), 4, 0);
	gSP1Triangle(displayListCursor++, 0, 2, 1, 0);
	gSP1Triangle(displayListCursor++, 1, 2, 3, 0);
	gSPPopMatrix(displayListCursor++, G_MTX_PROJECTION);
	gSPPopMatrix(displayListCursor++, G_MTX_MODELVIEW);
}

// US func_80005AEC_66EC (src: GUESS, medium)
// EU func_80005AEC_66EC
void StartScreenFadeOut(u8 arg0, u8 arg1, u8 arg2, u8 arg3) {
	D_80047734 = 1;
	D_80047738 = arg0;
	D_80047739 = arg1;
	D_8004773A = arg2;
	D_80047730 = 0x40;
}

// US func_80005B30_6730 (src: GUESS, medium)
// EU func_80005B30_6730
s32 UpdateScreenFadeOut(void) {
	if (D_80047734 != 0) {
		D_8004772C = D_8004772C + D_80047730;
		if (D_8004772C >= 0x100) {
			D_8004772C = 0xFF;
			D_80047734 = 0;
			return 1;
		}
	}
	return 0;
}

// US func_80005B84_6784 (src: GUESS, medium)
// EU func_80005B84_6784
void DrawScreenFade(void) {
	if (D_80047734 != 0) {
		DrawFullScreenColorQuad(D_80047738, D_80047739, D_8004773A, (u8)D_8004772C);
		func_8001593C_1653C((void *)((0xFF - D_8004772C) << 7));
		return;
	}
	if (D_8004772C != 0) {
		DrawFullScreenColorQuad(D_80047738, D_80047739, D_8004773A, (u8)D_8004772C);
		func_8001593C_1653C((void *)((0xFF - D_8004772C) << 7));
		D_8004772C = D_8004772C - D_80047730;
		if (D_8004772C <= 0) {
			D_8004772C = 0;
		}
	}
}

void func_80005C5C_685C(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, f32 arg8, f32 arg9, u16 *arg10) {
	s32 textureOffset;
	s32 textureS;
	f32 tileWidth;
	f32 left;
	f32 top;
	f32 right;
	const s32 columns = ((arg6 - 1) / 32) + 1;
	const s32 rows = ((arg7 - 1) / 32) + 1;
	f32 bottom;
	s32 row;
	s32 column;
	f32 tileHeight;

	tileWidth = 32.0f * arg8;
	tileHeight = 32.0f * arg9;

	guOrtho(matrixCursor, 0.0f, 160.0f, 120.0f, 0.0f, -10000.0f, 10000.0f, 1.0f);
	gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_PROJECTION);
	guRotate(matrixCursor, 0.0f, 1.0f, 0.0f, 0.0f);
	gSPMatrix(displayListCursor++, OS_PHYSICAL_TO_K0(matrixCursor++), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
	gDPPipeSync(displayListCursor++);

	if (arg10 != NULL) {
		gDPSetTextureLUT(displayListCursor++, G_TT_RGBA16);
		if (arg3 == 8) {
			gDPLoadTLUT_pal256(displayListCursor++, arg10);
		} else {
			gDPLoadTLUT_pal16(displayListCursor++, 0, arg10);
		}
	}

	gDPLoadSync(displayListCursor++);
	gDPSetCycleType(displayListCursor++, G_CYC_1CYCLE);
	gDPSetTexturePersp(displayListCursor++, G_TP_NONE);
	gSPTexture(displayListCursor++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
	gDPSetCombineMode(displayListCursor++, G_CC_DECALRGBA, G_CC_DECALRGBA);

	for (row = 0; row < rows; row++) {
		for (column = 0; column < columns; column++) {
			s32 textureT;

			left = arg4;
			left += column * tileWidth;
			top = arg5 + row * tileHeight;
			right = left + tileWidth;
			bottom = top + tileHeight;
			textureS = 0;
			textureT = 0;
			if (right <= 0.0f || bottom <= 0.0f || 319.0f < left || 319.0f < top) {
				continue;
			}

			textureOffset = ((row * columns) + column) * ((arg3 * 1024) / 8);
			gDPSetTextureImage(displayListCursor++, arg1, arg2, 1, &arg0[textureOffset]);
			gDPTileSync(displayListCursor++);
			gDPSetTile(displayListCursor++, arg1, arg2, 0, 0, G_TX_RENDERTILE, 0, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOLOD);
			gDPLoadSync(displayListCursor++);
			gDPLoadBlock(displayListCursor++, G_TX_RENDERTILE, 0, 0, 1023, 0x1000 / arg3);
			gDPTileSync(displayListCursor++);
			gDPSetTile(displayListCursor++, arg1, arg2, ((((arg3 * 32) / 8) + 7) >> 3), 0, G_TX_RENDERTILE, 0, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOLOD);
			gDPSetTileSize(displayListCursor++, G_TX_RENDERTILE, 0, 0, 0x7C, 0x7C);
			if (left < 0.0f) {
				textureS = (s32)(-left / arg8) << 5;
				left = 0.0f;
			}
			if (319.0f < right) {
				right = 319.0f;
			}
			if (top < 0.0f) {
				textureT = (s32)(-top / arg9) << 5;
				top = 0.0f;
			}
			if (319.0f < bottom) {
				bottom = 319.0f;
			}
			{
				Gfx *gfx = displayListCursor++;

				gfx->words.w0 = _SHIFTL(G_TEXRECT, 24, 8) | _SHIFTL((s32)right * 4, 12, 12) | _SHIFTL((s32)bottom * 4, 0, 12);
				gfx->words.w1 = _SHIFTL(G_TX_RENDERTILE, 24, 3) | _SHIFTL((s32)left * 4, 12, 12) | _SHIFTL((s32)top * 4, 0, 12);
				gfx = displayListCursor++;
				gfx->words.w0 = _SHIFTL(G_RDPHALF_1, 24, 8);
				gfx->words.w1 = _SHIFTL(textureS, 16, 16) | _SHIFTL(textureT, 0, 16);
				gImmp1(displayListCursor++, G_RDPHALF_2, (_SHIFTL((s32)((1.0f / (tileWidth / 32)) * 1024.0f), 16, 16) | _SHIFTL((s32)((1.0f / (tileHeight / 32)) * 1024.0f), 0, 16)));
			}
		}
	}

	gDPPipeSync(displayListCursor++);
	gDPSetCycleType(displayListCursor++, G_CYC_1CYCLE);
	gDPSetTexturePersp(displayListCursor++, G_TP_PERSP);
	gSPTexture(displayListCursor++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_OFF);
	gDPSetCombineMode(displayListCursor++, G_CC_SHADE, G_CC_SHADE);
}

// US func_80006520_7120 (src: GUESS, medium)
// EU func_80006520_7120
s16 LerpS16(s16 arg0, s16 arg1, u16 arg2) {
	f64 var_f6;

	var_f6 = (u32)arg2;
	return (s16) (s32) ((f32) arg0 + ((f32) (arg1 - arg0) * (f32) (var_f6 / 65535.0)));
}

s16 func_800065A4_71A4(s16 arg0, s16 arg1, u16 arg2)
{
	s32 sins_val = sins(((short) ((s32) arg2 >> 1)) - 0x4000);
	return (f32) arg0 + ((arg1 - arg0) * ((f32) ((((f32) sins_val / 32768.0) * 0.5f) + 0.5)));
}

s16 func_80006654_7254(s16 arg0, s16 arg1, u16 arg2) {
	s32 diff = arg1 - arg0;
	f32 temp_f0 = (f32)(((f32)sins(((s32)arg2 >> 1) - 0x4000) / 32768.0) + 1.0);
	if ((s32)arg2 < 0x8000) {
		return (s16)(s32)((f32)arg0 + (f32)diff * temp_f0);
	}
	return arg1;
}

s16 func_80006710_7310(s16 arg0, s16 arg1, u16 arg2) {
	s32 sins_val = sins((arg2 >> 2) + 0xC000);
	return (s16) (s32) ((f32) arg0 + ((f32) (arg1 - arg0) * (f32) (((f32) sins_val / 32768.0) + 1.0)));
}

s16 func_800067B4_73B4(s16 arg0, s16 arg1, u16 arg2, s16 arg3, s16 arg4)
{
	f32 sins_if;
	f32 temp_f0;
	temp_f0 = (f32)(arg1 - arg0);
	if (arg2 < 0x4001)
	{
		sins_if = sins(arg2 - 0x4000);
		return (arg0 + (temp_f0 * ((f32)((sins_if / 32768.0) + 1.0))));
	}

	sins_if = (((((f32)sins((((arg2 - 0x4000) * 1.5) - 16384.0))) / 32768.0) + 1.0) * 0.5);
	return (arg1 + (arg4 * (sins_if * (((f32)sins(arg2 * arg3)) / 32768.0))));
}

void func_800069FC_75FC(void)
{
	s32 sp44;
	f32 temp_f0;
	f32 var_f0;
	s32 temp_f4;
	s32 temp_v1;
	if ((currentLevel == LEVEL_JAVA) && (func_8000726C_7E6C(0x1E) == 0))
	{
		func_80004DDC_59DC(D_8004773C.unk0, D_8004773C.unk1, D_8004773C.unk2, 0, screenHeight - 1);
		return;
	}
	sp44 = ((s32)((((s32)((D_80047964 * 2) & 0xFFFF)) >> 2) * 0x140)) / 8192;
	if (currentPlayerVehicle != NULL)
	{
		var_f0 = (f32)currentPlayerVehicle->positionY;
	}
	else
	{
		var_f0 = 0.0f;
	}
	temp_f4 = (s32)(((f32)((((s16)D_8004794E) / 36) + D_8003161C_3221C)) + (var_f0 / 15.0f));
	if (temp_f4 >= 2)
	{
		func_80004DDC_59DC(D_80047740.unk0, D_80047740.unk1, D_80047740.unk2, 0, temp_f4 - 1);
	}
	temp_v1 = screenHeight - 1;
	temp_f0 = (f32)temp_f4;
	temp_f0 += 128.0f * D_80031618_32218;

	if (temp_f0 < ((f32)temp_v1))
	{
		func_80004DDC_59DC(D_8004773C.unk0, D_8004773C.unk1, D_8004773C.unk2, (s32)temp_f0, temp_v1);
		if (currentLevel)
		{
		}
	}
	func_80005C5C_685C(&skyBackDrop, 2, 1, 8, sp44, temp_f4, 0x140, 0x80, 2.0f, D_80031618_32218, &D_80047748);
	func_80005C5C_685C(&skyBackDrop, 2, 1, 8, sp44 - 0x280, temp_f4, 0x140, 0x80, 2.0f, D_80031618_32218, NULL);
}

void func_80006C4C_784C(void) {
	gDPSetCycleType(displayListCursor++, G_CYC_FILL);
	gDPSetFillColor(displayListCursor++, 0);
	gDPPipeSync(displayListCursor++);
	gDPFillRectangle(displayListCursor++, 0, 0, displayWidth - 1, 0x24);
	gDPFillRectangle(displayListCursor++, 0, screenHeight - 0x26, displayWidth - 1, screenHeight - 1);
	gDPPipeSync(displayListCursor++);
	gDPSetCycleType(displayListCursor++, G_CYC_1CYCLE);
}

void setFullResolution(void) {
	setVideoInterfaceXSize(0x140);
	setVideoInterfaceYSize(0xF0);
}

void setGameplayResolution(void) {
	setVideoInterfaceXSize(0x130);
	setVideoInterfaceYSize(0xE6);
}

// AI - Requests a gameplay/frontend mode transition by setting D_80052AC8 (2=level complete) once a transition is pending.
void func_80006DAC_79AC(s32 arg0, s32 arg1) {
	if (D_80052AD0 != 0) {
		D_80052AD4 = arg0;
		D_80052AD0 = 0;
		transitionRequest = arg1;
	}
}

// AI - Gameplay→frontend transition driver
// US func_80006DDC_79DC (src: GUESS, medium)
// EU func_80006DDC_79DC
void LoadAndPlayLevels(void) {
	s32 pad0;
	s32 pad1;
	s32 pad2;
	s32 pad3;
	void (*loadLevelCallback)(void *);
	u32 var_s3;

	loadLevelCallback = (void (*)(void *)) loadLevel;
	D_80052ACA = GAME_PHASE_LEVEL_LOADING;
	var_s3 = 0;
	gameplayMode = GAMEPLAY_MODE_LOADING_LEVEL;
	func_800056A8_62A8();
	func_800056A8_62A8();
	StartLoadingThread(loadLevelCallback);
	while (destroyThreadIfMessageInQueue() == 0) {
		BeginDisplayList();
		EndAndSubmitDisplayList();
	}
	// PAL needs a while loop to keep loop-invariant addresses out of saved registers.
#if defined(VERSION_EU)
	while (var_s3 == 0) {
#else
	do {
#endif
		D_80052ACA = NORMAL_GAMEPLAY;
		pad0 = currentLevel - 1;
		D_800313E8_31FE8 = D_80031620_32220[pad0].unk0;
		D_80047743 = D_800313E8_31FE8;
		D_800313EC_31FEC = D_80031620_32220[pad0].unk1;
		D_80047744 = D_800313EC_31FEC;
		D_800313F0_31FF0 = D_80031620_32220[pad0].unk2;
		D_80047745 = D_800313F0_31FF0;
		D_800313F4_31FF4 = D_80031620_32220[pad0].unk3;
		D_800313F8_31FF8 = D_80031634_32234[pad0 * 2];
		D_800313FC_31FFC = D_80031634_32234[pad0 * 2 + 1];
		D_80047964 = 0x53C5;
		D_8004794E = 0xCCF;
		D_80047960 = 244.0f;
		setGameplayResolution();
		func_80070270(8);
		D_800313C8 = 0;
		__osInitialize_emu();
		switch (transitionRequest) {
		case 1:
			var_s3 = 1;
			func_800056A8_62A8();
			func_800056A8_62A8();
			LoadFrontendModels();
			loadFrontendData();
			setFullResolution();
			D_80052AE8.unk30 = 0;
			D_80052AE8.unk40 = 3;
			break;
		// End of level, go to next level or end game
		case 2:
			if (currentLevel == LEVEL_COMET
#if defined(VERSION_EU)
				|| (currentLevel == LEVEL_AMERICA && (gameInfoFlags & 0x80) != 0)
#endif
			) {
				SetMusicVolumeLevel(3);
				func_800056A8_62A8();
				func_800056A8_62A8();
			} else {
				func_80005654_6254(0xFF, 0xFF, 0xFF);
				func_80005654_6254(0xFF, 0xFF, 0xFF);
			}
			LoadFrontendModels();
			loadFrontendData();
			setGameplayResolution();
			D_80052A98[currentLevel - 1].score = D_80052B2C->unk30;
			D_80052A98[currentLevel - 1].humansKilled = D_8004816A;
			D_80052A98[currentLevel - 1].secondsElapsed = D_80052A90 / 1000U;
			if (levelsCompleted < currentLevel) {
				levelsCompleted = currentLevel;
			}
#if defined(VERSION_EU)
			if (currentLevel == LEVEL_AMERICA && (gameInfoFlags & 0x80) != 0) {
				D_800476A0 = 1;
				var_s3 = 1;
				setFullResolution();
				func_80070270(0xD);
			} else
#endif
			if (currentLevel == LEVEL_COMET) {
				D_800476A0 = 1;
				var_s3 = 1;
				setFullResolution();
				func_80070270(6); // Show end game cutscene + credits
			} else {
				currentLevel += 1;
				func_80007570_8170();
				D_800476A0 = 1;
				func_80070270(2);
				func_80005654_6254(0xFF, 0xFF, 0xFF);
				func_80005654_6254(0xFF, 0xFF, 0xFF);
				StartLoadingThread(loadLevelCallback);
				while (destroyThreadIfMessageInQueue() == 0) {
					BeginDisplayList();
					EndAndSubmitDisplayList();
				}
			}
			break;
		case 0:
			var_s3 = 1;
			BeginDisplayList();
			EndAndSubmitDisplayList();
			BeginDisplayList();
			EndAndSubmitDisplayList();
			LoadFrontendModels();
			loadFrontendData();
			if (showDemoText != 1) {
				func_80070270(3);
				setFullResolution();
				func_80070270(5);
			}
			setFullResolution();
			D_80052AE8.unk30 = 0;
			D_80052AE8.unk40 = 3;
			break;
		}
#if defined(VERSION_EU)
	}
#else
	} while (var_s3 == 0);
#endif
	D_80068080 = 4;
}

// US func_800071D8_7DD8 (src: GUESS, medium)
// EU func_80007210_7E10
void RunInsideGameplay(void) {
	EndAndSubmitDisplayList();
	func_800056A8_62A8();
	func_800056A8_62A8();
	setFullResolution();
	func_800117D8_123D8();
	func_80070270(0);
	if (gameplayMode != GAMEPLAY_MODE_LEVEL_MAP &&
		gameplayMode != GAMEPLAY_MODE_INVENTORY && D_80052AD0 != 0) {
		setGameplayResolution();
	}
	LoadOutsideGameplayOverlay();
	func_80011D6C_1296C((u8)currentLevel);
	BeginDisplayList();
}

// Test if "key" is set in the bitfield
s32 func_8000726C_7E6C(u64 key) {
	return ((1LL << key) & D_8004DC48.unk0) != 0;
}

void func_800072CC_7ECC(u64 arg0) {
	if (arg0 == 0x41) {
		if (currentLevel != LEVEL_COMET) {
			warpPointNumber = 5;
		}
		gameInfoFlags |= 1;
		D_80052A98[currentLevel - 1].score = D_80052B2C->unk30;
		D_80052A98[currentLevel - 1].humansKilled = D_8004816A;
		D_80052A98[currentLevel - 1].secondsElapsed = D_80052A90 / 1000U;
		D_800476A0 = 1;
		QueueMessage(2);
		return;
	}
	D_8004DC48.unk0 |= 1ULL << arg0;
}

void func_800073B8_7FB8(u64 arg0) {
	u64 temp_ret;
	temp_ret = __ll_lshift(1, arg0);
	D_8004DC48.unk0 &= ~temp_ret;
}

// US func_80007410_8010
void EnqueueCallback(void *arg0) {
	s32 i;
	s32 temp;

	i = 4;
	while (i--) {
		if (callbackFunctions[i] == (s32)arg0) {
			return;
		}
	}

	i = 3;
	if (D_8004DC74 != 0) {
		for (;;) {
			temp = i;
			i = temp - 1;
			if (temp == 0) {
				break;
			}
			if (callbackFunctions[i] != 0) {
				continue;
			}
			break;
		}
	}

	if (i == -1) {
		osSyncPrintf("**** ERROR: ALWAYS FUNCTION LIST OVERFLOW ****\n");
		return;
	}
	callbackFunctions[i] = (s32)arg0;
}

// US func_800074BC_80BC
void DequeueCallback(void *arg0) {
	s32 i = 4;
	while (i--) {
		if (arg0 == (void *)callbackFunctions[i]) {
			callbackFunctions[i] = 0;
			return;
		}
	}
}

// US func_800074F4_80F4 (src: GUESS, high)
// EU func_8000752C_812C
void RunQueuedCallbacks(void) {
	s32 i = 4;
	while (i--) {
		if (callbackFunctions[i] != 0) {
			((void (*)(void))callbackFunctions[i])();
		}
	}
}

// ClearCallbackQueue - called during level initialization
void func_80007548_8148(void)
{
	s32 i = 4;
	while (i--)
	{
		callbackFunctions[i] = 0;
	}
}

// Clear state in preparation for a new level
void func_80007570_8170(void)
{
	s32 temp;
	s32 i;
	beaconsDeployed = 0;
	warpPointNumber = 0;
	currentShieldWallIndex = 0;
	weaponSlots[0] = 2;
	for (i = 1; i < 7; i++)
	{
		weaponSlots[i] = 0;
	}

	D_8004DC48.unk0 = 1;
	D_8004DC50.flags = 0;

	D_80052A90 = 0;
	missionCompleteSet = 0;
	D_8004D150 = 0;
	missionFailSet = 0;
	currentObjective = 0;
	D_8004DC5C = 0;
	temp = D_80048028 >> ((currentLevel * 3) + 0x1D);
	if (temp & 1)
	{
		D_8004DC5C++;
	}
	if (temp & 2)
	{
		D_8004DC5C += 1;
	}
	if (temp & 4)
	{
		D_8004DC5C += 1;
	}
	D_80052A98[currentLevel - 1].score = 0;
	D_80052A98[currentLevel - 1].humansKilled = 0;
	D_80052A98[currentLevel - 1].secondsElapsed = 0;
}

// US func_80007690_8290 (src: GUESS, high)
// EU func_800076C8_82C8
void IncrementObjective(void) {
	currentObjective = currentObjective + 1;
	osSyncPrintf("Increment objective %d\n", currentObjective);
	QueueMessage(1);
}

// US func_800076D4_82D4
void SetObjective(s32 arg0) {
	osSyncPrintf("Set objective %d\n", arg0);
	if (currentObjective < arg0) {
		currentObjective = (u8) arg0;
		QueueMessage(1);
	}
}

void func_80007728_8328(u8 *arg0, s16 *arg1, s16 *arg2) {
	while (1) {
		switch (arg0[0]) {
		case 0x98:
			*arg1 = currentPlayerVehicle->positionX;
			*arg2 = currentPlayerVehicle->positionZ;
			return;
		case 0x9A:
			*arg1 = vehicleInstances[arg0[1]].positionX;
			*arg2 = vehicleInstances[arg0[1]].positionZ;
			return;
		case 0x9B:
			*arg1 = alienInstances[D_8004D160[arg0[1] * 2 + 1]].positionX;
			*arg2 = alienInstances[D_8004D160[arg0[1] * 2 + 1]].positionZ;
			return;
		case 0x99:
			*arg1 = buildingInstances[arg0[1]].xCoord;
			*arg2 = buildingInstances[arg0[1]].zCoord;
			return;
		case 0xAD:
			*arg1 = arg0[1] << 8;
			*arg2 = arg0[2] << 8;
			return;
		case 0xAF:
			arg0 = &D_8004D180[arg0[1]].opcode;
			continue;
		}
		break;
	}
}

u8 func_8000789C_849C(s32 arg0)
{
	u8 *new_var;
	s32 *new_var2;
	new_var2 = &arg0;
	new_var = D_80048038;
	return new_var[(s16)(*new_var2)];
}

s32 func_800078B8_84B8(s32 arg0, s32 *arg1) {
	return *arg1 & (1 << arg0);
}

void func_800078CC_84CC(s32 arg0, s32 *arg1) {
	*arg1 |= 1 << arg0;
}

void func_800078E4_84E4(s32 arg0, s32 *arg1) {
	*arg1 &= ~(1 << arg0);
}

// US func_80007900_8500 (src: GUESS, high)
// EU func_80007938_8538
void PrintGameConditionObject(u8 *arg0) {
	switch (arg0[0]) {
		case 0x98:
			osSyncPrintf(" player");
			break;
		case 0x9A:
			osSyncPrintf(" vehicle %d", arg0[1]);
			break;
		case 0x9B:
			osSyncPrintf(" character %d", arg0[1]);
			break;
		case 0x99:
			osSyncPrintf(" building %d (%d,%d)", arg0[1], buildingInstances[arg0[1]].xCoord, buildingInstances[arg0[1]].zCoord);
			break;
		case 0xAD:
			osSyncPrintf(" location (%d,%d)", arg0[1], arg0[2]);
			break;
		case 0xAF:
			osSyncPrintf(" random object %d (", arg0[1]);
			PrintGameConditionObject(&D_8004D180[arg0[1]].opcode);
			osSyncPrintf(" )");
			break;
		default:
			break;
	}
}

// US func_80007A20_8620 (src: GUESS, high)
// EU func_80007A58_8658
void PrintGameCondition(u8 *arg0) {
	switch (arg0[8]) {
		case 0xB3:
			osSyncPrintf(" it's always so");
			break;
		case 0xB2:
			osSyncPrintf(" it's never so");
			break;
		case 0x89:
			PrintGameConditionObject(arg0);
			osSyncPrintf(" is less than %d tiles from", arg0[6]);
			PrintGameConditionObject(&arg0[3]);
			break;
		case 0x8A:
			PrintGameConditionObject(arg0);
			osSyncPrintf(" is less than %d tiles from", arg0[6]);
			PrintGameConditionObject(&arg0[3]);
			break;
		case 0x8C:
			PrintGameConditionObject(arg0);
			osSyncPrintf(" is damaged");
			break;
		case 0x8D:
			PrintGameConditionObject(arg0);
			osSyncPrintf(" is not damaged");
			break;
		case 0xB1:
			PrintGameConditionObject(arg0);
			osSyncPrintf(" is not burning");
			break;
		case 0x8E:
			PrintGameConditionObject(arg0);
			osSyncPrintf(" is destroyed");
			break;
		case 0x8F:
			PrintGameConditionObject(arg0);
			osSyncPrintf(" is not destroyed");
			break;
		case 0x91:
			PrintGameConditionObject(arg0);
			osSyncPrintf(" is inside");
			PrintGameConditionObject(&arg0[3]);
			break;
		case 0x92:
			PrintGameConditionObject(arg0);
			osSyncPrintf(" is not inside");
			PrintGameConditionObject(&arg0[3]);
			break;
		case 0x95:
			osSyncPrintf(" mission %d has been completed", arg0[6]);
			break;
		case 0x96:
			osSyncPrintf(" mission %d has been failed", arg0[6]);
			break;
		case 0xAA:
			osSyncPrintf(" wave %d has mutated", arg0[6]);
			break;
		case 0xAB:
			osSyncPrintf(" wave %d has been destroyed", arg0[6]);
			break;
		case 0xA6:
			osSyncPrintf(" timer %d is less than %d seconds", arg0[6], arg0[7]);
			break;
		case 0xA7:
			osSyncPrintf(" timer %d is more than %d seconds", arg0[6], arg0[7]);
			break;
		case 0xB9:
			osSyncPrintf(" player has key %d", arg0[6]);
			break;
		case 0xBA:
			osSyncPrintf(" player doesn't have key %d", arg0[6]);
			break;
		default:
			break;
	}
}

// US func_80007C78_8878 (src: GUESS, high)
// EU func_80007CB0_88B0
void PrintConditionReasons(u8 *arg0) {
	s32 i;
	u8 *ptr;

	i = arg0[3];
	ptr = D_8004D348[arg0[2]];
	osSyncPrintf(" because");
	if (i--) {
		do {
			u8 *p = ptr;
			ptr += 9;
			PrintGameCondition(p);
			if (i >= 2) {
				osSyncPrintf(",");
			}
			if (i == 1) {
				osSyncPrintf(" and");
			}
		} while (i--);
	}
	osSyncPrintf("\n");
}

s32 func_80007D44_8944(u8 *arg0) {
	s16 sp1E;
	s16 sp1C;
	s16 sp1A;
	s16 sp18;

	func_80007728_8328(arg0, &sp1E, &sp1C);
	func_80007728_8328(&arg0[3], &sp1A, &sp18);
	sp1E = (s16)(sp1E >> 8);
	sp1C = (s16)(sp1C >> 8);
	sp1A = (s16)(sp1A >> 8);
	sp18 = (s16)(sp18 >> 8);
	return (sp1E - sp1A) * (sp1E - sp1A) + (sp1C - sp18) * (sp1C - sp18);
}

s32 func_80007DE0_89E0(u8 *arg0) {
	while (1) {
		switch (arg0[0]) {
		case 0x98:
			return currentPlayerVehicle->hitPoints < vehicleTypes[currentPlayerVehicle->typeIndex].hitPoints;
		case 0x9A: {
			VehicleInstance *vi = &vehicleInstances[arg0[1]];
			return vi->hitPoints < vehicleTypes[vi->typeIndex].hitPoints;
		}
		case 0x99: {
			BuildingInstance *bi = &buildingInstances[arg0[1]];
			return bi->hitPoints < buildingTypes[bi->buildingType].maxHitPoints;
		}
		case 0x9B: {
			AlienInstance *alien = &alienInstances[D_8004D161[arg0[1] * 2]];
			if (alien->flags & ALIEN_FLAG_DEAD) {
				return 1;
			}
			return alien->hitPoints < alienTypes[alien->typeIndex].healthMeterSize;
		}
		case 0xAF:
			arg0 = &D_8004D180[arg0[1]].opcode;
			continue;
		}
		break;
	}
}

s32 func_80007F60_8B60(u8 *arg0) {
	while (1) {
		switch (arg0[0]) {
		case 0x98:
			return currentPlayerVehicle->hitPoints < 1;
		case 0x9A:
			return vehicleInstances[arg0[1]].hitPoints < 1;
		case 0x9B:
			if (alienInstances[D_8004D161[arg0[1] * 2]].flags & ALIEN_FLAG_DEAD) {
				return 1;
			}
			return alienInstances[D_8004D161[arg0[1] * 2]].hitPoints < 1;
		case 0x99: {
			BuildingInstance *bi = &buildingInstances[arg0[1]];
			return (s8)bi->hitPoints < 1;
		}
		case 0xAF:
			arg0 = &D_8004D180[arg0[1]].opcode;
			continue;
		}
		break;
	}
}

int func_8000807C_8C7C(u8 *arg0, u8 *arg1)
{
	while (1)
	{
		switch (((volatile u8 *)arg0)[0])
		{
		case 0x98:
			switch (arg1[0])
			{
			case 0x9A:
				return currentPlayerVehicle == &vehicleInstances[arg1[1]];
			case 0xAF:
				arg1 = &D_8004D180[arg1[1]].opcode;
				continue;
			case 0x99:
				return D_80052540 == arg1[1];
			}
		case 0x9B:
			switch (arg1[0])
			{
			case 0x99:
				return arg0[1] == ((buildingInstances[arg1[1]].packedFlags << 26) >> 28);
			case 0xAF:
				arg1 = &D_8004D180[arg1[1]].opcode;
				continue;
			}
		case 0xAF:
			arg0 = &D_8004D180[arg0[1]].opcode;
			continue;
		}
		break;
	}
}

int func_800081D4_8DD4(u8 *arg0) {
	switch (arg0[8]) {
	case 0xB3:
		return 1;
	case 0xB2:
		return 0;
	case 0x89:
		return func_80007D44_8944(arg0) < arg0[6] * arg0[6] * 2;
	case 0x8A:
		return func_80007D44_8944(arg0) >= arg0[6] * arg0[6] * 2;
	case 0x8C:
		return func_80007DE0_89E0(arg0);
	case 0x8D:
		return func_80007DE0_89E0(arg0) == 0;
	case 0xB5:
		return (buildingInstances[arg0[1]].statusFlags & 0x10) == 0x10;
	case 0xB1:
		return (buildingInstances[arg0[1]].statusFlags & 0x10) != 0x10 || (buildingInstances[arg0[1]].statusFlags & 1) != 1;
	case 0x8E:
		return func_80007F60_8B60(arg0);
	case 0x8F:
		return func_80007F60_8B60(arg0) == 0;
	case 0x91:
		return func_8000807C_8C7C(arg0, &arg0[3]);
	case 0x92:
		return func_8000807C_8C7C(arg0, &arg0[3]) == 0;
	case 0x95:
		return func_800078B8_84B8(arg0[6], &missionCompleteSet) != 0;
	case 0x96:
		return func_800078B8_84B8(arg0[6], &missionFailSet) != 0;
	case 0xAA:
		return func_8000789C_849C(arg0[6]) == 2;
	case 0xAB:
		return func_8000789C_849C(arg0[6]) == 3;
	case 0xA6:
		if (arg0[6] == 1) {
			D_8004D1C0 = arg0[7] - D_8004D1B0[arg0[6]];
		}
		return D_8004D1B0[arg0[6]] < arg0[7];
	case 0xA7:
		if (arg0[6] == 1) {
			D_8004D1C0 = arg0[7] - D_8004D1B0[arg0[6]];
		}
		return D_8004D1B0[arg0[6]] >= arg0[7];
	case 0xB9:
		return func_8000726C_7E6C(arg0[6]);
	case 0xBA:
		return func_8000726C_7E6C(arg0[6]) == 0;
	}
}

// US func_80008478_9078 (src: GUESS, high)
// EU func_800084B0_90B0
s32 IsCutsceneDue(void) {
	if ((currentLevel == LEVEL_GREECE) && (func_8000726C_7E6C(0xB) != 0) && (D_80052554 >= 0x401)) {
		return 1;
	}
	osSyncPrintf("checkin for cutscenes\n");
	if ((currentLevel == LEVEL_AMERICA) && (func_8000726C_7E6C(0x31) != 0) && (func_8000726C_7E6C(0x26) == 0)) {
		return 1;
	}
	return 0;
}

// US func_8000851C_911C (src: GUESS, high)
// EU func_80008554_9154
u8 GetCharacterDialogueResponse(s16 arg0) {
	u8 *entry;
	u8 *item;
	s32 count;
	s32 i;

	entry = (u8 *)D_8004D1C8;
	i = 0x40;
	while (i--) {
		if (entry[0] != 0 && entry[1] == arg0) {
			count = entry[3];
			item = D_8004D348[entry[2]];
			if (count--) {
				loop_1:
				{
					u8 *cur = item;

					item += 9;
					if (func_800081D4_8DD4(cur) == 0) {
						goto next;
					}
				}
				if (count != 0) {
					goto loop_1_check;
				}
				item = D_8004D348[entry[2]];
				count = entry[3];
				osSyncPrintf("Playing dialog %d because", entry[4] + 1);
				if (count--) {
					do {
						u8 *cur2 = item;
						item += 9;
						PrintGameCondition(cur2);
					} while (count--);
				}
				osSyncPrintf("\n");
				return entry[4];
				loop_1_check:
				if (count--) {
					goto loop_1;
				}
			}
		}
next:
		entry += 6;
	}
	osSyncPrintf("**** ERROR: Character %d has no valid responses ****\n", arg0);
	return 1;
}

void guess_checkMissions(void) {
	s32 index;
	s32 count;
	MissionGameCondition *item;
	MissionCondEntry *entry;
	u32 pending;

	entry = D_8004D1C8;
	pending = 0;
	if (D_8004DC60 == 0) {
		index = 0x40;
		while (index--) {
			if (!((1 << index) & D_8004DC50.flags) && entry->unk0 != 0 && entry->unk1 >= 0x46) {
				count = entry->unk3;
				item = &D_8004D348[entry->unk2];
				if (count--) {
					do {
						if (func_800081D4_8DD4(*item++) == 0) {
							break;
						}
						if (count == 0) {
							switch (D_8004DC40) {
							case -1:
								osSyncPrintf("Daisy message %d will be played in %d seconds because", entry->dialogueIndex + 1, entry->delaySeconds);
								pending = 1;
								count = entry->unk3;
								item = &D_8004D348[entry->unk2];
								if (count--) {
									do {
										PrintGameCondition(*item++);
										switch (count) {
										case 1:
											osSyncPrintf(" and");
											break;
										case 0:
											osSyncPrintf(".\n");
											break;
										default:
											osSyncPrintf(",");
											break;
										}
									} while (count--);
								}
								D_8004DC40 = entry->delaySeconds * 0x1E;
								continue;
							case 0:
								osSyncPrintf("Playing daisy message %d\n", entry->dialogueIndex + 1);
								PlayDialogue(entry->dialogueIndex);
								D_8004D348[entry->unk2][8] = 0xB2;
								D_8004DC40 = -1;
								entry->unk0 = 0;
								D_8004DC50.flags |= (1 << index);
								continue;
							}
							pending = 1;
							D_8004DC40--;
						}
					} while (count--);
				}
			}
			entry++;
		}
		if (D_8004DC40 != -1 && pending == 0) {
			osSyncPrintf("Pending daisy message is no longer valid.\n");
			D_8004DC40 = -1;
		}
	}
}

void debug_drawTimingGraphBars(void)
{
	s32 var_a1;
	s32 var_a2;
	if (D_80047720 != 0)
	{
		gDPPipeSync(displayListCursor++);
		gDPSetCycleType(displayListCursor++, 3 << 20);
		gDPSetRenderMode(displayListCursor++, FORCE_BL | G_RM_PASS, FORCE_BL | GBL_c2(G_BL_CLR_IN, G_BL_0, G_BL_CLR_IN, G_BL_1));
		gDPSetFillColor(displayListCursor++, 0xFFFFFFFF);
		var_a1 = 5;
		var_a2 = 0x110;
		do
		{
			gDPFillRectangle(displayListCursor++, var_a2, 192, var_a2, 208);
			var_a2 -= 0x30;
		} while (var_a1--);
		gDPPipeSync(displayListCursor++);
		gDPSetFillColor(displayListCursor++, 0x3E003E);

		gDPFillRectangle(displayListCursor++, 32, 194, (((cpuFramePrepTime * 1000000LL) / osClockRate / 347) + 32), 199);
		gDPPipeSync(displayListCursor++);
		gDPSetFillColor(displayListCursor++, 0xF800F800);

		gDPFillRectangle(displayListCursor++, 32, 200, (((gfxTaskLatency * 1000000LL) / osClockRate / 347) + 32), 205);
		gDPPipeSync(displayListCursor++);
		gDPSetCycleType(displayListCursor++, 0 << 20);
		gSPSetGeometryMode(displayListCursor++, 0x00000001);
		gDPSetRenderMode(displayListCursor++, G_RM_AA_ZB_OPA_SURF, G_RM_AA_ZB_OPA_SURF2);
	}
}

void func_80008C18_9818(void)
{
	s32 count = 0x10;
	while (count--)
	{
		D_80047F60[count] = -1;
	}
}

// US func_80008C44_9844 (src: GUESS, high)
// EU func_80008C7C_987C
s32 QueueDelayedPowerUp(s32 arg0) {
	s16 *v1 = &D_80047F7E;
	s32 a1 = 0x10;
	while (a1--) {
		if (*v1 == -1) {
			*v1 = arg0;
			osSyncPrintf("Remember to give power up %d\n", arg0);
			break;
		}
		v1--;
	}
}

void func_80008CA8_98A8(int arg0) {
	Unk80052B40 sp;
	static u16 frame = 0;
	s32 pad;
	Gfx *primitive;

	guOrtho(matrixCursor, 0.0f, 320.0f, 240.0f, 0.0f, -10000.0f, 10000.0f, 1.0f);
	gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_PROJECTION);
	sp.unk0 = 0xA0;
	sp.unk2 = 0x78;
	sp.unk4 = 0;
	func_800039D0_45D0(&sp, 0, 0, matrixCursor);
	gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
	gDPTileSync(displayListCursor++);
	gDPSetTexturePersp(displayListCursor++, G_TP_PERSP);
	gDPSetRenderMode(displayListCursor++, G_RM_OPA_SURF, G_RM_OPA_SURF2);
	gSPClearGeometryMode(displayListCursor++, G_CULL_BOTH);
	gSPSetGeometryMode(displayListCursor++, G_LIGHTING);
	{
		Gfx *packet = displayListCursor++;
		packet->words.w0 = 0xFB000000;
		packet->words.w1 = _SHIFTL(((0x32 - ((frame / 5) % 100)) >= 0 ? (0x32 - ((frame / 5) % 100)) : -(0x32 - ((frame / 5) % 100))) + 0x1E, 24, 8) | _SHIFTL(((0x1E - ((frame / 4) % 60)) >= 0 ? (0x1E - ((frame / 4) % 60)) : -(0x1E - ((frame / 4) % 60))) + 0x19, 16, 8) | _SHIFTL((0x14 - ((frame / 10) % 20) >= 0 ? 0x14 - ((frame / 10) % 20) : -(0x14 - ((frame / 10) % 20))) + 0x14, 8, 8) | 0xFF;
	}
	if (!arg0) {
		primitive = displayListCursor++;
		primitive->words.w0 = 0xFA00FFFF;
		primitive->words.w1 = _SHIFTL(((0x1E - ((frame / 4) % 60)) >= 0 ? (0x1E - ((frame / 4) % 60)) : -(0x1E - ((frame / 4) % 60))) + 0x23, 24, 8) | _SHIFTL((0x14 - ((frame / 4) % 40) >= 0 ? 0x14 - ((frame / 4) % 40) : -(0x14 - ((frame / 4) % 40))) + 0x1E, 16, 8) | _SHIFTL(((0x32 - ((frame / 5) % 100)) >= 0 ? (0x32 - ((frame / 5) % 100)) : -(0x32 - ((frame / 5) % 100))) + 0x28, 8, 8) | 0xFF;
	} else {
		primitive = displayListCursor++;
		primitive->words.w0 = 0xFA00FFFF;
		primitive->words.w1 = _SHIFTL(((0x32 - ((frame / 5) % 100)) >= 0 ? (0x32 - ((frame / 5) % 100)) : -(0x32 - ((frame / 5) % 100))) + 0x8C, 24, 8) | _SHIFTL((0x1E - ((frame / 4) % 60) >= 0 ? 0x1E - ((frame / 4) % 60) : -(0x1E - ((frame / 4) % 60))) + 0x23, 16, 8) | _SHIFTL((0x14 - ((frame / 4) % 40) >= 0 ? 0x14 - ((frame / 4) % 40) : -(0x14 - ((frame / 4) % 40))) + 0x1E, 8, 8) | 0xFF;
	}
	gSPTexture(displayListCursor++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
	gDPPipeSync(displayListCursor++);
	gDPSetCombineMode(displayListCursor++, G_CC_BLENDPE, G_CC_BLENDPE);
	gDPSetTextureLUT(displayListCursor++, G_TT_NONE);
	gDPSetTextureFilter(displayListCursor++, G_TF_BILERP);
	gDPLoadTextureBlock(displayListCursor++, K0_TO_PHYS(D_1003990[((frame / 5) % 8) * 16]), G_IM_FMT_IA, G_IM_SIZ_8b, 16, 16, 0, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, 4, 4, G_TX_NOLOD, G_TX_NOLOD);
	gDPPipeSync(displayListCursor++);
	D_800313E4_31FE4 += 1;
	if (D_800313E4_31FE4 == 0x400) {
		D_800313E4_31FE4 = 0;
	}
	func_80005110_5D10(0x140, 0xF0, 0xFF, 0xFF, 0xFF);
	if (++frame >= 0xFA1) {
		frame = 0;
	}
}

void func_800092B8_9EB8(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u8 arg4) {
	u8 *texture;
	s32 textureSpanX;
	s32 textureSpanY;
	u8 *overlayTexture;
	s16 midX;
	s16 midY;
	s32 stepX;
	s32 stepY;

	midX = (arg0 + arg2) >> 1;
	midY = (arg1 + arg3) >> 1;
	switch (arg4) {
	case 0:
		texture = D_1011C80;
		textureSpanX = (arg2 - arg0) * 4;
		textureSpanY = (arg3 - arg1) * 4;
		stepX = stepY = 0x400;
		break;

	case 1:
		texture = D_1010C80;
		textureSpanX = (arg2 - arg0) * 4;
		textureSpanY = (arg3 - arg1) * 4;
		stepX = stepY = 0x400;
		break;

	case 2:
		texture = D_1010C80;
		textureSpanX = (arg2 - arg0) * 4;
		textureSpanY = (arg3 - arg1) * 4;
		stepX = stepY = 0x400;
		break;

	case 3:
		texture = D_1011C80;
		textureSpanX = (arg2 - arg0) * 8;
		textureSpanY = (arg3 - arg1) * 8;
		stepX = stepY = 0x800;
		break;

	default:
		texture = D_1011C80;
	}

	if ((arg3 - arg1) >= 0x24U) {
		texture = D_1011C80;
	}

	gDPSetRenderMode(displayListCursor++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
	gDPSetCombineMode(displayListCursor++, G_CC_DECALRGBA, G_CC_DECALRGBA);
	gDPSetTextureLUT(displayListCursor++, G_TT_NONE);
	gDPSetTexturePersp(displayListCursor++, G_TP_NONE);
	gDPLoadTextureBlock(displayListCursor++, texture, G_IM_FMT_RGBA, G_IM_SIZ_32b, 16, 16, 0, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
	gSPTextureRectangle(displayListCursor++, arg0, arg1, midX, midY, G_TX_RENDERTILE, 0, 0, stepX, stepY);
	gDPLoadTextureBlock(displayListCursor++, &texture[0x400], G_IM_FMT_RGBA, G_IM_SIZ_32b, 16, 16, 0, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
	gSPTextureRectangle(displayListCursor++, midX, arg1, arg2, midY, G_TX_RENDERTILE, textureSpanX, 0, -stepX, stepY);
	gDPLoadTextureBlock(displayListCursor++, &texture[0x800], G_IM_FMT_RGBA, G_IM_SIZ_32b, 16, 16, 0, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
	gSPTextureRectangle(displayListCursor++, arg0, midY, midX, arg3, G_TX_RENDERTILE, 0, textureSpanY, stepX, -stepY);
	gDPLoadTextureBlock(displayListCursor++, &texture[0xC00], G_IM_FMT_RGBA, G_IM_SIZ_32b, 16, 16, 0, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
	gSPTextureRectangle(displayListCursor++, midX, midY, arg2, arg3, G_TX_RENDERTILE, textureSpanX, textureSpanY, -stepX, -stepY);
	gDPPipeSync(displayListCursor++);

	if ((arg4 == 2) || (arg4 == 0) || (arg4 == 3)) {

		gDPSetRenderMode(displayListCursor++, G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2);
		gDPSetCombineLERP(displayListCursor++, 0, 0, 0, PRIMITIVE, PRIMITIVE, 0, TEXEL0, 0, 0, 0, 0, PRIMITIVE, PRIMITIVE, 0, TEXEL0, 0);

		if ((arg4 == 0) || ((arg3 - arg1) >= 0x24U)) {
			overlayTexture = D_1013080;
		} else {
			overlayTexture = D_1012C80;
		}

		gDPSetTextureLUT(displayListCursor++, G_TT_NONE);
		gDPLoadTextureBlock(displayListCursor++, overlayTexture, G_IM_FMT_I, G_IM_SIZ_8b, 16, 16, 0, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
		gSPTextureRectangle(displayListCursor++, arg0, arg1, midX, midY, G_TX_RENDERTILE, 0, 0, stepX, stepY);
		gDPLoadTextureBlock(displayListCursor++, &overlayTexture[0x100], G_IM_FMT_I, G_IM_SIZ_8b, 16, 16, 0, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
		gSPTextureRectangle(displayListCursor++, midX, arg1, arg2, midY, G_TX_RENDERTILE, textureSpanX, 0, -stepX, stepY);
		gDPLoadTextureBlock(displayListCursor++, &overlayTexture[0x200], G_IM_FMT_I, G_IM_SIZ_8b, 16, 16, 0, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
		gSPTextureRectangle(displayListCursor++, arg0, midY, midX, arg3, G_TX_RENDERTILE, 0, textureSpanY, stepX, -stepY);
		gDPLoadTextureBlock(displayListCursor++, &overlayTexture[0x300], G_IM_FMT_I, G_IM_SIZ_8b, 16, 16, 0, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
		gSPTextureRectangle(displayListCursor++, midX, midY, arg2, arg3, G_TX_RENDERTILE, textureSpanX, textureSpanY, -stepX, -stepY);
		gDPPipeSync(displayListCursor++);
	}
}

s32 func_80009F18_AB18(s32 arg0) {
	s32 sp1C;

	EndAndSubmitDisplayList();
	BeginDisplayList();
	CopyFramebuffer(*(s32*)((u8*)D_8005BB48 + D_80031B84_32784 * 4), *(s32*)((u8*)D_8005BB4C + (-(D_80031B84_32784 * 4))));
	EndAndSubmitDisplayList();
	BeginDisplayList();
	setProjectionDimensions(displayWidth, screenHeight);
	func_8000E4C4_F0C4(1);
	EndAndSubmitDisplayList();
	setFullResolution();
	LoadFrontendModels();
	loadFrontendData();
	if (arg0 != 0) {
		sp1C = func_80070270(9);
	} else {
		sp1C = func_80070270(0xE);
	}
	func_800056A8_62A8();
	func_800056A8_62A8();
	setGameplayResolution();
	LoadOutsideGameplayOverlay();
	func_80011D6C_1296C((u8)currentLevel);
	gameplayMode = GAMEPLAY_MODE_NORMAL;
	BeginDisplayList();
	return sp1C;
}

s32 guess_displayInventory(void) {
	s32 sp1C;

	EndAndSubmitDisplayList();
	BeginDisplayList();
	CopyFramebuffer(*(s32*)((u8*)D_8005BB48 + D_80031B84_32784 * 4), *(s32*)((u8*)D_8005BB4C + (-(D_80031B84_32784 * 4))));
	ClearTextBuffer();
	EndAndSubmitDisplayList();
	BeginDisplayList();
	setProjectionDimensions(displayWidth, screenHeight);
	func_8000E4C4_F0C4(1);
	EndAndSubmitDisplayList();
	LoadFrontendModels();
	loadFrontendData();
	setFullResolution();
	sp1C = func_80070270(0xB);
	func_800056A8_62A8();
	func_800056A8_62A8();
	setGameplayResolution();
	LoadOutsideGameplayOverlay();
	if (D_80052ACA == GAME_PHASE_BOSS && currentLevel != LEVEL_COMET) {
		func_80011D6C_1296C(6);
	} else {
		func_80011D6C_1296C((u8)currentLevel);
	}
	gameplayMode = GAMEPLAY_MODE_NORMAL;
	BeginDisplayList();
	PlayNextOutsideMusic();
	return sp1C;
}
