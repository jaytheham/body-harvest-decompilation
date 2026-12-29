#include <ultra64.h>
#include "common.h"
#include "core/animation_channels.h"
#include "core/linker_symbols.h"
#include "linker/segmented_assets.h"
#include "overlay_gameplay/outside/101840.h"
#include "overlay_gameplay/outside/linker_symbols.h"
#include "overlay_gameplay/outside/108BF0.h"
#include "overlay_gameplay/outside/1312D0.h"
#include "overlay_gameplay/outside/884C0.h"
#include "overlay_gameplay/outside/AE0E0.h"
#include "overlay_gameplay/outside/BF9C0.h"
#include "overlay_gameplay/outside/buildingPropertyData.h"
#include "overlay_gameplay/outside/buildings.h"
#include "overlay_gameplay/outside/CFE30.h"
#include "overlay_gameplay/outside/7F220.h"
#include "overlay_gameplay/outside/145D70.h"
#include "overlay_gameplay/outside/148000.h"
#include "overlay_gameplay/outside/1416E0.h"
#include "overlay_gameplay/outside/F9230.h"
#include "core/53F0.h"
#include "core/12C80.h"
#include "core/1050.h"

static void ModClearPlasmaBolts(void);

/* Defined here for codegen (IDO shares a %hi across a variable's offsets only when it is
 * defined in the same file); bss_8014F820.c holds the variable. Made common symbols before linking
 * (common_symbols.txt), as the original link had them. */
Vec3f D_80153BB8;

#pragma weak func_800DDE1C_ECDCC_S32 = SetGenericFlatEffectAlpha

VehicleSpawnOffset D_8013DB10_14CAC0[4][23] = {
	/* Greece */
	{
		{ 0x00, 0x00, 0x00, 0x00 },
		{ 0x03, 0x0A, 0x00, 0x19 },
		{ 0x18, 0x11, 0x00, 0x19 },
		{ 0x18, 0x11, 0x00, 0x19 },
		{ 0x13, 0x2B, 0x00, 0x19 },
		{ 0x22, 0x1C, 0x00, 0x19 },
		{ 0x23, 0x20, 0x00, 0x19 },
		{ 0xDF, 0x1E, 0x00, 0x19 },
		{ 0xE3, 0x19, 0x00, 0x19 },
		{ 0x1C, 0x1E, 0x00, 0x19 },
		{ 0x16, 0x1A, 0x00, 0x19 },
		{ 0x17, 0x15, 0x00, 0x19 },
		{ 0x23, 0x1E, 0x00, 0x19 },
		{ 0x1B, 0x19, 0x00, 0x19 },
		{ 0x0F, 0x17, 0x00, 0x19 },
		{ 0x18, 0x22, 0x00, 0x19 },
		{ 0x01, 0x41, 0x00, 0x19 },
		{ 0x00, 0x28, 0x00, 0x19 },
		{ 0x00, 0x00, 0x00, 0x00 },
		{ 0x00, 0x00, 0x00, 0x00 },
		{ 0x00, 0x00, 0x00, 0x00 },
		{ 0x00, 0x00, 0x00, 0x00 },
		{ 0x00, 0x00, 0x00, 0x00 },
	},
	/* Java */
	{
		{ 0x00, 0x00, 0x00, 0x00 },
		{ 0x00, 0x5D, 0x00, 0x28 },
		{ 0xE8, 0x1D, 0x00, 0x19 },
		{ 0xE2, 0x23, 0x00, 0x19 },
		{ 0x44, 0x28, 0x58, 0x23 },
		{ 0x0F, 0x00, 0x00, 0x19 },
		{ 0x24, 0x23, 0x00, 0x19 },
		{ 0xD8, 0x22, 0x23, 0x19 },
		{ 0xDA, 0x21, 0x21, 0x19 },
		{ 0x15, 0x17, 0x00, 0x19 },
		{ 0x9D, 0x62, 0x00, 0x2D },
		{ 0x12, 0x1C, 0x00, 0x19 },
		{ 0x99, 0x3C, 0x2A, 0x23 },
		{ 0x31, 0x21, 0x53, 0x1F },
		{ 0xDA, 0x1F, 0x1E, 0x19 },
		{ 0x2D, 0x2D, 0x00, 0x19 },
		{ 0xB6, 0x7D, 0x00, 0x28 },
		{ 0x3F, 0x27, 0x00, 0x1E },
		{ 0x00, 0x00, 0x00, 0x19 },
		{ 0x00, 0x00, 0x00, 0x00 },
		{ 0x00, 0x00, 0x00, 0x00 },
		{ 0x00, 0x00, 0x00, 0x00 },
		{ 0x00, 0x00, 0x00, 0x00 },
	},
	/* America */
	{
		{ 0x00, 0x00, 0x00, 0x00 },
		{ 0xDA, 0x17, 0x00, 0x14 },
		{ 0xE2, 0x24, 0x06, 0x0F },
		{ 0x28, 0x18, 0x00, 0x14 },
		{ 0x18, 0x18, 0x00, 0x14 },
		{ 0x24, 0x18, 0x00, 0x14 },
		{ 0x35, 0x13, 0x00, 0x19 },
		{ 0xF6, 0x34, 0x00, 0x19 },
		{ 0xFC, 0x18, 0x00, 0x19 },
		{ 0x9E, 0x00, 0x00, 0x32 },
		{ 0xD3, 0x00, 0x00, 0x19 },
		{ 0xC4, 0x00, 0x00, 0x19 },
		{ 0xC9, 0x19, 0x19, 0x14 },
		{ 0x00, 0x00, 0x00, 0x00 },
		{ 0xC9, 0x1E, 0x19, 0x19 },
		{ 0x32, 0x13, 0x00, 0x19 },
		{ 0x3A, 0x2E, 0x1F, 0x19 },
		{ 0x00, 0x00, 0x00, 0x00 },
		{ 0x1E, 0x00, 0x00, 0x00 },
		{ 0x1E, 0x00, 0x00, 0x00 },
		{ 0x00, 0x00, 0x00, 0x00 },
		{ 0x00, 0x00, 0x00, 0x00 },
		{ 0x00, 0x00, 0x00, 0x00 },
	},
	/* Siberia */
	{
		{ 0x00, 0x00, 0x00, 0x00 },
		{ 0xBE, 0x19, 0x15, 0x14 },
		{ 0x09, 0x32, 0x14, 0x14 },
		{ 0x00, 0x00, 0x00, 0x00 },
		{ 0xC6, 0x25, 0x00, 0x32 },
		{ 0xB2, 0x3C, 0x2F, 0x00 },
		{ 0xD3, 0x44, 0x1A, 0x19 },
		{ 0x83, 0x19, 0x18, 0x19 },
		{ 0x00, 0x18, 0x1E, 0x19 },
		{ 0x00, 0x3C, 0x00, 0x19 },
		{ 0x0B, 0x2D, 0x10, 0x19 },
		{ 0x25, 0x14, 0x00, 0x19 },
		{ 0x2F, 0x1B, 0x00, 0x19 },
		{ 0xCB, 0x2E, 0x3A, 0x19 },
		{ 0x1E, 0x00, 0x00, 0x00 },
		{ 0x1E, 0x00, 0x00, 0x00 },
		{ 0x16, 0x37, 0x38, 0x19 },
		{ 0x44, 0x5B, 0x01, 0x28 },
		{ 0x1E, 0x00, 0x00, 0x00 },
		{ 0x1E, 0x00, 0x00, 0x00 },
		{ 0x00, 0x00, 0x00, 0x00 },
		{ 0x00, 0x00, 0x00, 0x00 },
		{ 0x00, 0x00, 0x00, 0x00 },
	},
};
/* Mod: icon of the shield pickup, which had none: a shield on a blue ball. 32 x 32, CI8, with the palette of the other
 * pickup icons (D_1010880). u64 as textures must be 8 byte aligned. */
static u64 modShieldPickupIcon[32 * 4] = {
	0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFFFFFBBBBULL, 0xBBBBFFFFFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL,
	0xFFFFFFFFFFFFFFFFULL, 0xFFFFBBBBBBBBBBBBULL, 0xBBBBBBBBBBBBFFFFULL, 0xFFFFFFFFFFFFFFFFULL,
	0xFFFFFFFFFFFFFFFFULL, 0xBBBBBBBBB8B8B8B8ULL, 0xB8B8B8B8BBBBBBBBULL, 0xFFFFFFFFFFFFFFFFULL,
	0xFFFFFFFFFFFFFFBBULL, 0xBBBBB8B8B8B8B8B8ULL, 0xB8B8B8B8B8B8BBBBULL, 0xBBFFFFFFFFFFFFFFULL,
	0xFFFFFFFFFFFFBBBBULL, 0xB8B8B8B8B8B8B8B8ULL, 0xB8B8B8B8B8B8B8B8ULL, 0xBBBBFFFFFFFFFFFFULL,
	0xFFFFFFFFFFBBBBB8ULL, 0xB8B8B8B8B8B8B8B8ULL, 0xB8B8B8B8B8B8B8B8ULL, 0xB8BBBBFFFFFFFFFFULL,
	0xFFFFFFFFBBBBB8E1ULL, 0x0000000000000000ULL, 0x0000000000000000ULL, 0xE1B8BBBBFFFFFFFFULL,
	0xFFFFFFBBBBB8B8E1ULL, 0x0000000000000000ULL, 0x0000000000000000ULL, 0xE1B8B8BBBBFFFFFFULL,
	0xFFFFBBBBB8B8B8E1ULL, 0x0003E1E1E1E1E1E1ULL, 0xC3C3C3C3C3C3C500ULL, 0xE1B8B8B8BBBBFFFFULL,
	0xFFFFBBBBB8B8B8E1ULL, 0x00E1D5D5D5D5D5D5ULL, 0xBFBFBFBFBFBFC300ULL, 0xE1B8B8B8BBBBFFFFULL,
	0xFFBBBBB8B8B8B8E1ULL, 0x00E1D5D5D5D5D5D5ULL, 0xBFBFBFBFBFBFC300ULL, 0xE1B8B8B8B8BBBBFFULL,
	0xFFBBBBB8B8B8B8E1ULL, 0x00E1D5D5D5D5D5D5ULL, 0xBFBFBFBFBFBFC300ULL, 0xE1B8B8B8B8BBBBFFULL,
	0xFFBBB8B8B8B8B8E1ULL, 0x00E1D5D5D5D5D5D5ULL, 0xBFBFBFBFBFBFC300ULL, 0xE1B8B8B8B8B8BBFFULL,
	0xFFBBB8B8B8B8B8E1ULL, 0x00E1D5D5D5D5D5D5ULL, 0xBFBFBFBFBFBFC300ULL, 0xE1B8B8B8B8B8BBFFULL,
	0xBBBBB8B8B8B8B8E1ULL, 0x00E1D5D5D5D5D5D5ULL, 0xBFBFBFBFBFBFC300ULL, 0xE1B8B8B8B8B8BBBBULL,
	0xBBBBB8B8B8B8B8E1ULL, 0x00E1D5D5D5D5D5D5ULL, 0xBFBFBFBFBFBFC300ULL, 0xE1B8B8B8B8B8BBBBULL,
	0xBBBBB8B8B8B8B8E1ULL, 0x00E1D5D5D5D5D5D5ULL, 0xBFBFBFBFBFBFC300ULL, 0xE1B8B8B8B8B8BBBBULL,
	0xBBBBB8B8B8B8B8C3ULL, 0x00E1D5D5D5D5D5D5ULL, 0xBFBFBFBFBFBFC300ULL, 0xC3B8B8B8B8B8BBBBULL,
	0xFFBBB8B8B8B8B8BEULL, 0x0001D5D5D5D5D5D5ULL, 0xBFBFBFBFBFBFE100ULL, 0xBEB8B8B8B8B8BBFFULL,
	0xFFBBB8B8B8B8B8C9ULL, 0x0000D5D5D5D5D5D5ULL, 0xBFBFBFBFBFBF0100ULL, 0xC9B8B8B8B8B8BBFFULL,
	0xFFBBBBB8B8B8B8B8ULL, 0x0200E1D5D5D5D5D5ULL, 0xBFBFBFBFBFC30002ULL, 0xB8B8B8B8B8BBBBFFULL,
	0xFFBBBBB8B8B8B8B8ULL, 0xBE0000D5D5D5D5D5ULL, 0xBFBFBFBFBF0100BEULL, 0xB8B8B8B8B8BBBBFFULL,
	0xFFFFBBBBB8B8B8B8ULL, 0xB8020001D5D5D5D5ULL, 0xBFBFBFBF020002B8ULL, 0xB8B8B8B8BBBBFFFFULL,
	0xFFFFBBBBB8B8B8B8ULL, 0xB8C9000001E1D5D5ULL, 0xBFBFC3020000C9B8ULL, 0xB8B8B8B8BBBBFFFFULL,
	0xFFFFFFBBBBB8B8B8ULL, 0xB8B8C10000000101ULL, 0xE102000000C1B8B8ULL, 0xB8B8B8BBBBFFFFFFULL,
	0xFFFFFFFFBBBBB8B8ULL, 0xB8B8B8C902000000ULL, 0x00000002C9B8B8B8ULL, 0xB8B8BBBBFFFFFFFFULL,
	0xFFFFFFFFFFBBBBB8ULL, 0xB8B8B8B8B8C1E1E1ULL, 0xE1E1C1B8B8B8B8B8ULL, 0xB8BBBBFFFFFFFFFFULL,
	0xFFFFFFFFFFFFBBBBULL, 0xB8B8B8B8B8B8B8B8ULL, 0xB8B8B8B8B8B8B8B8ULL, 0xBBBBFFFFFFFFFFFFULL,
	0xFFFFFFFFFFFFFFBBULL, 0xBBBBB8B8B8B8B8B8ULL, 0xB8B8B8B8B8B8BBBBULL, 0xBBFFFFFFFFFFFFFFULL,
	0xFFFFFFFFFFFFFFFFULL, 0xBBBBBBBBB8B8B8B8ULL, 0xB8B8B8B8BBBBBBBBULL, 0xFFFFFFFFFFFFFFFFULL,
	0xFFFFFFFFFFFFFFFFULL, 0xFFFFBBBBBBBBBBBBULL, 0xBBBBBBBBBBBBFFFFULL, 0xFFFFFFFFFFFFFFFFULL,
	0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFFFFFBBBBULL, 0xBBBBFFFFFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL,
};

/* Mod: ammo icons from the chests in buildings, whose own copies are in the inside overlay. The s64 has them aligned to 8
 * bytes, as textures must be. */
static struct {
	u8 icons[3][0x400];
	s64 align;
} modAmmoPickupIcons = { {
	{
#include "overlay_gameplay/pickup_icons/shotgun_shells.inc.h"
	},
	{
#include "overlay_gameplay/pickup_icons/machine_gun_ammo.inc.h"
	},
	{
#include "overlay_gameplay/pickup_icons/rifle_ammo.inc.h"
	},
}, 0 };

u32 D_8013DC80_14CC30[28] = {
	0x00000000, 0x0100F080, 0x00000000, 0x00000000,
	0x00000000, 0x00000000, 0x00000000, 0x00000000,
	0x00000000, 0x00000000, (u32)modShieldPickupIcon, 0x01010480,
	(u32)modAmmoPickupIcons.icons[0], 0x00000000, 0x00000000, 0x00000000,
	0x0100EC80, (u32)modAmmoPickupIcons.icons[1], (u32)modAmmoPickupIcons.icons[2], 0x00000000,
	0x00000000, 0x0100F480, 0x0100F480, 0x01010080,
	0x0100FC80, 0x0100F880, 0x0100F880, 0x01010480,
};
u32 D_8013DCF0_14CCA0[0xA] = {
	0x05059CA0, 0x05058AA0, 0x05058CA0, 0x05058EA0, 0x050590A0,
	0x050592A0, 0x050594A0, 0x050596A0, 0x050598A0, 0x05059AA0,
};
u8 D_8013DD18_14CCC8[0x08] = {
	0x0A, 0x0A, 0x1E, 0x08, 0x08, 0x0A, 0x0A, 0x00,
};
u32 D_8013DD20_14CCD0[8] = {
	0x050357F0, 0x05035218, 0x05035018, 0x05035430, 0x05035510, 0x050352C8, 0x050356D8, 0x050350B8
};
Unk800E0F4CEntry D_8013DD40_14CCF0[28] = {
	{ 5, 5, 5, 0, 1, 0, 0, 0, 0, 0, 64, 1, 1 },
	{ 5, 5, 5, 0, 1, 0, 0, 0, 0, 0, 64, 1, 1 },
	{ 5, 5, 5, 0, 1, 0, 0, 0, 0, 0, 64, 1, 1 },
	{ 5, 5, 5, 0, 1, 0, 0, 0, 0, 0, 64, 1, 1 },
	{ 5, 5, 5, 0, 1, 0, 0, 0, 0, 0, 64, 1, 1 },
	{ 5, 5, 5, 0, 1, 0, 0, 0, 0, 0, 64, 1, 1 },
	{ 10, 10, 10, 0, 3, 0, 0, 0, 10, 0, 64, 1, 1 },
	{ 10, 10, 10, 0, 3, 0, 0, 0, 10, 0, 64, 1, 1 },
	{ 10, 10, 10, 0, 3, 0, 0, 0, 10, 0, 64, 1, 1 },
	{ 10, 10, 10, 0, 3, 0, 0, 0, 10, 0, 64, 1, 1 },
	{ 10, 10, 10, 0, 3, 0, 0, 0, 10, 0, 64, 1, 1 },
	{ 10, 10, 10, 0, 3, 0, 0, 0, 10, 0, 64, 1, 1 },
	{ 15, 15, 15, 0, 3, 0, 0, 0, 5, 0, 28, 1, 1 },
	{ 15, 15, 15, 0, 4, 0, 0, 0, 5, 0, 28, 1, 1 },
	{ 15, 15, 15, 0, 3, 0, 0, 0, 5, 0, 28, 1, 1 },
	{ 15, 15, 15, 0, 3, 0, 0, 0, 5, 0, 28, 1, 1 },
	{ 15, 15, 15, 0, 3, 0, 0, 0, 5, 0, 28, 1, 1 },
	{ 15, 15, 15, 0, 3, 0, 0, 0, 5, 0, 28, 1, 1 },
	{ 25, 25, 25, 0, 4, 5, 2, 0, 25, 0, 32, 1, 1 },
	{ 40, 40, 40, 0, 8, 30, 10, 0, 50, 0, 36, 100, 3 },
	{ 65, 65, 65, 10, 10, 50, 20, 0, 75, 0, 40, 150, 8 },
	{ 90, 90, 90, 16, 16, 75, 30, 0, 100, 0, 44, 200, 12 },
	{ 127, 127, 127, 32, 32, 100, 40, 0, 150, 0, 48, 300, 15 },
	{ 127, 127, 127, 32, 32, 255, 40, 0, 200, 0, 48, 300, 15 },
	{ 70, 70, 70, 12, 20, 0, 15, 0, 60, 0, 40, 250, 10 },
	{ 220, 220, 220, 32, 32, 255, 50, 0, 125, 0, 48, 300, 20 },
	{ 65, 65, 65, 10, 10, 50, 20, 0, 75, 0, 20, 150, 1 },
	{ 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
};
s32 D_8013DF00_14CEB0[32] = {
	1000, 1000, 1800, 3400, 5200, 7600, 10700, 13100,
	15400, 16900, 18500, 19200, 20100, 20400, 20600, 20500,
	20100, 19300, 18300, 17100, 15900, 14400, 13000, 11200,
	9600, 8000, 6100, 4200, 3100, 2000, 1300, 1200,
};
EffectRgb D_8013DF80_14CF30 = { 0xB4, 0xFF, 0x32 };
u8 D_8013DF84_14CF34[0x0C] = {
	0xFF, 0xFF, 0x00, 0x46, 0x00, 0x00, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00,
};
u8 D_8013DF90_14CF40[4][3] = {
	{ 0xFF, 0xFF, 0xFF },
	{ 0x32, 0x28, 0x8C },
	{ 0x64, 0x64, 0x82 },
	{ 0x1E, 0x14, 0x64 },
};
u8 D_8013DF9C_14CF4C[4][3] = {
	{ 0xFF, 0xB4, 0xB4 },
	{ 0x96, 0x28, 0x28 },
	{ 0x82, 0x64, 0x64 },
	{ 0x64, 0x14, 0x1E },
};
u8 D_8013DFA8_14CF58[4][3] = {
	{ 0xFA, 0xA0, 0xA0 },
	{ 0xA0, 0xFA, 0xA0 },
	{ 0xA0, 0xA0, 0xFA },
	{ 0x00, 0x00, 0x00 },
};
f32 D_8013DFB4_14CF64[6] = {
	0.8f, 1.5f, 2.0f, 1.0f, 2.25f, 3.5f,
};
f32 D_8013DFCC_14CF7C[6] = {
	0.75f, 1.5f, 2.5f, 3.3f, 4.25f, 6.0f,
};
u8 D_8013DFE4_14CF94[0x10] = {
	0xFA, 0x64, 0xFA, 0x64, 0xFA, 0x64, 0x64, 0x64, 0xFA, 0xFA, 0x64, 0x64, 0xFA, 0xFA, 0xFA, 0x00,
};
EffectParticleConfig D_8013DFF4_14CFA4[15] = {
	{ 0x10, 0x00, 0x00, 0x0F, 0x00, 0x01, 0x10, 0x10 },
	{ 0x01, 0x05, 0x00, 0x3C, 0x00, 0x00, 0x20, 0x20 },
	{ 0x01, 0x03, 0x02, 0x0A, 0x00, 0x00, 0x20, 0x20 },
	{ 0x01, 0x03, 0x02, 0x0A, 0x00, 0x00, 0x20, 0x20 },
	{ 0x01, 0x06, 0x00, 0x02, 0x02, 0x00, 0x20, 0x20 },
	{ 0x01, 0x04, 0x00, 0x03, 0x02, 0x00, 0x20, 0x20 },
	{ 0x01, 0x0A, 0x00, 0x03, 0x02, 0x00, 0x20, 0x20 },
	{ 0x01, 0x00, 0x00, 0x63, 0x00, 0x00, 0x20, 0x20 },
	{ 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x20, 0x20 },
	{ 0x08, 0x00, 0x00, 0x05, 0x00, 0x00, 0x20, 0x20 },
	{ 0x01, 0x0E, 0x0C, 0x06, 0x00, 0x00, 0x20, 0x20 },
	{ 0x01, 0x0A, 0x0B, 0x08, 0x00, 0x00, 0x20, 0x20 },
	{ 0x01, 0x05, 0x06, 0x07, 0x00, 0x00, 0x20, 0x20 },
	{ 0x08, 0x05, 0x00, 0x0A, 0x00, 0x00, 0x20, 0x20 },
	{ 0x10, 0x03, 0x00, 0x10, 0x00, 0x00, 0x20, 0x20 },
};
u8 D_8013E06C_14D01C[0x3C] = {
	0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xC8, 0x96, 0x64, 0xFF, 0xC8, 0xC8, 0xC8, 0xFF,
	0xC8, 0xC8, 0xF0, 0xFF, 0xF0, 0xF0, 0xF0, 0xFF, 0xFF, 0xFF, 0xFF, 0x87, 0xFF, 0xFF, 0xFF, 0x96,
	0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xB4, 0x46, 0x46, 0x46, 0xC8,
	0x5A, 0x5A, 0x5A, 0xAF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xE6, 0x32, 0xFF,
};
u8 D_8013E0A8_14D058[0x18] = {
	0xFF, 0xFF, 0xFF, 0xFF, 0xF0, 0x64, 0xFF, 0xE6, 0x32, 0xFF, 0xC8, 0x1E, 0xF0, 0xC8, 0x1E, 0xF0,
	0x64, 0x1E, 0xA0, 0x4B, 0x28, 0x64, 0x32, 0x32,
};
u32 D_8013E0C0_14D070[15] = {
	0x05033FA0, 0x0100D800, 0x0100E080, 0x0100E080, 0x0100E280, 0x0100E080, 0x0100E280, 0x0100D800, 0x0100C700, 0x0100C700, 0x0100E080, 0x0100E080, 0x0100E080, 0x0100C700, 0x050474F0
};
EffectColorPalette D_8013E0FC_14D0AC = { { 0xFF323264, 0x0000FF32, 0x32640000 } };
RingPaletteTable D_8013E108_14D0B8 = {{
	0xFF, 0xFF, 0x00, 0xFF, 0xE6, 0x96, 0x3C, 0xFF, 0xAA, 0xE6, 0xFF, 0x8C, 0x5A, 0xB4, 0xDC, 0xB4,
	0x78, 0xBE, 0xFF, 0x78, 0x28, 0x6E, 0xB4, 0xA0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x06, 0x00, 0x07, 0x00, 0x06, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x50, 0x48, 0x00, 0x00, 0x00, 0xFC, 0x01, 0x33, 0x00, 0xFC, 0x20, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x15, 0xE5, 0x00, 0x00, 0x00, 0x28, 0x00, 0x28,
	0x00, 0x28, 0x18, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x1F, 0x00, 0x1F, 0x00, 0x1F, 0x00, 0x00, 0x00, 0x00, 0x00, 0x82, 0x00, 0x00, 0x00, 0x00,
	0x40, 0x12, 0x00, 0x00, 0x00, 0xC5, 0x00, 0xC5, 0x00, 0xC5, 0x20, 0x00, 0x00, 0x00, 0x00, 0x05,
	0x00, 0x00, 0x00, 0x00, 0x11, 0x79, 0x00, 0x00, 0x00, 0x28, 0x00, 0x28, 0x00, 0x28, 0x18, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0C, 0x00, 0x0C,
	0x00, 0x0C, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x01, 0xC1, 0x01, 0xC1, 0x01, 0xC1, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0xFE, 0xFA, 0xFE, 0xFA, 0xFE, 0xFA, 0x05, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x24, 0xD5, 0x00, 0x00, 0x00, 0xBB, 0x00, 0xBB, 0x00, 0xBB, 0x0B, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x24, 0xD5, 0x00, 0x00, 0xFF, 0x94, 0xFF, 0x94,
	0xFF, 0x94, 0x0E, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0D, 0x65, 0x00, 0x00,
	0xFF, 0xD8, 0xFF, 0xD8, 0xFF, 0xD8, 0x18, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x07, 0x00, 0x07, 0x00, 0x07, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x04, 0xBC, 0x04, 0xBC, 0x04, 0xBC, 0x16, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x22, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x0E, 0x00, 0x0E, 0x00, 0x0E, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x05, 0x69, 0x05, 0x69, 0x05, 0x69, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFA, 0xBE, 0xFA, 0xBE, 0xFA, 0xBE, 0x01, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x5B, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x05, 0x03, 0x05, 0x03, 0x05, 0x0C, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x22, 0x00,
}};
u8 D_8013E2EC_14D29C[0x08] = {
	0x03, 0x03, 0x06, 0x03, 0x08, 0x00, 0x00, 0x00,
};
s32 D_8013E2F4_14D2A4[5] = {
	(s32)&D_8013E108_14D0B8.bytes[0x18],
	(s32)&D_8013E108_14D0B8.bytes[0x54],
	(s32)&D_8013E108_14D0B8.bytes[0x90],
	(s32)&D_8013E108_14D0B8.bytes[0x108],
	(s32)&D_8013E108_14D0B8.bytes[0x144],
};
s32 D_8013E308_14D2B8[5] = {
	0x0504B770,
	0x0504BA60,
	0x0504BC98,
	0x0504BE10,
	0x0504BF68,
};
u8 D_8013E31C_14D2CC[0x08] = {
	0xFF, 0xDA, 0x0C, 0x96, 0x62, 0x32, 0x00, 0x00,
};
u8 D_8013E324_14D2D4[0x0C] = {
	0xFF, 0xFF, 0xFF, 0x64, 0x00, 0x00, 0x64, 0xFF, 0x00, 0x00, 0x00, 0x00,
};
EffectRgb D_8013E330_14D2E0[6] = {
	{0xFF, 0xC3, 0xC3},
	{0xFF, 0xDC, 0xAA},
	{0xFF, 0xDC, 0x78},
	{0xC3, 0xFF, 0xC3},
	{0xC3, 0xDC, 0xFF},
	{0xFF, 0x87, 0xFF},
};
u8 D_8013E344_14D2F4 = 0;
u8 D_8013E348_14D2F8[10][6] = {
	{0xFA, 0xFF, 0x00, 0x8C, 0x00, 0x00},
	{0xFF, 0xFF, 0x19, 0x39, 0x17, 0x66},
	{0xFF, 0xC0, 0xA5, 0xF4, 0x17, 0x66},
	{0xFF, 0xFF, 0x00, 0xFF, 0x00, 0x00},
	{0x26, 0x90, 0x80, 0xFF, 0xFF, 0xFF},
	{0xA0, 0x90, 0x2A, 0xFF, 0xFF, 0xFF},
	{0x92, 0xFE, 0x1C, 0x00, 0x07, 0x42},
	{0x92, 0xFD, 0x78, 0x00, 0x07, 0x66},
	{0xB0, 0xDB, 0x7A, 0xC4, 0x07, 0x15},
	{0xB0, 0xFF, 0xED, 0xC4, 0x07, 0x15},
};
u8 D_8013E384_14D334[10][6] = {
	{0xE6, 0x3E, 0x04, 0x19, 0x2A, 0x54},
	{0x61, 0x8C, 0x70, 0x12, 0x2C, 0xC9},
	{0x00, 0x79, 0xE9, 0xFF, 0x00, 0x00},
	{0xF5, 0x81, 0xB0, 0x12, 0x1B, 0x8E},
	{0x00, 0x77, 0xE8, 0xFF, 0xFF, 0x00},
	{0xA0, 0x03, 0xF4, 0x00, 0x03, 0x0C},
	{0xFA, 0x1F, 0x16, 0x70, 0x34, 0xB9},
	{0x2A, 0xEA, 0x08, 0x6A, 0x72, 0x15},
	{0xFF, 0xEF, 0x08, 0xFF, 0x22, 0x71},
	{0x12, 0xEF, 0x08, 0xFD, 0x22, 0x71},
};
/* Alien blood colour for each level, indexed by currentLevel - 1 */
EffectRgb D_8013E3C0_14D370[5] = {
	{ 0x00, 0xB4, 0x00 }, /* Greece */
	{ 0xD2, 0x73, 0x1E }, /* Java */
	{ 0x82, 0x00, 0x78 }, /* America */
	{ 0x32, 0x14, 0x3C }, /* Siberia */
	{ 0x32, 0x14, 0x3C }, /* Comet */
};
u8 D_8013E3D0_14D380[0x0C] = {
	0xFF, 0xFF, 0xFA, 0xFF, 0xA0, 0x96, 0xFA, 0x6E, 0x28, 0x82, 0x32, 0x28,
};
u8 D_8013E3DC_14D38C[0x0C] = {
	0xFF, 0xFF, 0xFF, 0xFF, 0xEB, 0xFF, 0xDC, 0x1E, 0x64, 0x64, 0x28, 0xDC,
};
EffectColorPalette D_8013E3E8_14D398 = { { 0xF0FFFA64, 0xFFF000E6, 0x9600C864 } };

// US func_800C0E80_CFE30 (src: GUESS, high)
void MultiplyOutsideMatrixWithVec3f(f32 *mat, f32 *vec, f32 *out) {
	out[0] = vec[0] * mat[0] + vec[1] * mat[3] + vec[2] * mat[6];
	out[1] = vec[0] * mat[1] + vec[1] * mat[4] + vec[2] * mat[7];
	out[2] = vec[0] * mat[2] + vec[1] * mat[5] + vec[2] * mat[8];
}

// US func_800C0F14_CFEC4 (src: GUESS, high)
void GetOutsideVec3fCrossProduct(Vec3f *arg0, Vec3f *arg1, Vec3f *arg2) {
	arg2->x = (arg0->y * arg1->z) - (arg0->z * arg1->y);
	arg2->y = (arg0->z * arg1->x) - (arg0->x * arg1->z);
	arg2->z = (arg0->x * arg1->y) - (arg0->y * arg1->x);
}

// US func_800C0F84_CFF34 (src: GUESS, high)
void DivideOutsideVec3fByScalar(f32 arg0, Vec3f *arg1, Vec3f *arg2) {
	arg2->x = arg1->x / arg0;
	arg2->y = arg1->y / arg0;
	arg2->z = arg1->z / arg0;
}

// US func_800C0FAC_CFF5C (src: GUESS, high)
f32 GetOutsideVec3fSquaredMagnitude(Vec3f *arg0) {
	return (arg0->x * arg0->x) + (arg0->y * arg0->y) + (arg0->z * arg0->z);
}

// US func_800C0FD4_CFF84 (src: GUESS, high)
f32 GetOutsideVec3fMagnitude(Vec3f *arg0) {
	f32 temp_f0;
	f32 var_f12;

	temp_f0 = GetOutsideVec3fSquaredMagnitude(arg0);
	var_f12 = temp_f0;
	if ((f64) temp_f0 != 0.0) {
		var_f12 = sqrtf(var_f12);
	}
	return var_f12;
}

// US func_800C1024_CFFD4 (src: GUESS, high)
void NormalizeOutsideVec3f(Vec3f *arg0, Vec3f *arg1) {
	f32 temp_f0;

	temp_f0 = GetOutsideVec3fMagnitude(arg0);
	if ((f64) temp_f0 == 0.0) {
		*arg1 = *arg0;
		return;
	}
	DivideOutsideVec3fByScalar(temp_f0, arg0, arg1);
}

// US func_800C1090_D0040 (src: GUESS, high)
f32 GetOutsideDotProductVec3f(Vec3f *arg0, Vec3f *arg1) {
	return (arg0->x * arg1->x) + (arg0->y * arg1->y) + (arg0->z * arg1->z);
}

// US func_800C10C0_D0070 (src: GUESS, high)
void SubtractOutsideVec3f(Vec3f *arg0, Vec3f *arg1, Vec3f *arg2) {
	arg2->x = arg0->x - arg1->x;
	arg2->y = arg0->y - arg1->y;
	arg2->z = arg0->z - arg1->z;
}

// US func_800C10F4_D00A4 (src: GUESS, high)
void AddOutsideVec3f(Vec3f *arg0, Vec3f *arg1, Vec3f *arg2) {
	arg2->x = arg0->x + arg1->x;
	arg2->y = arg0->y + arg1->y;
	arg2->z = arg0->z + arg1->z;
}

// US func_800C1128_D00D8 (src: GUESS, high)
void MultiplyOutsideVec3fByScalar(f32 arg0, Vec3f *arg1, Vec3f *arg2) {
	arg2->x = arg1->x * arg0;
	arg2->y = arg1->y * arg0;
	arg2->z = arg1->z * arg0;
}

// US func_800C1150_D0100 (src: GUESS, medium)
void ComputeOutsideBillboardAxes(void) {
	f32 sp58[4][4];
	f32 sp34[3][3];
	s16 var_a1;
	s16 var_v0;
	f32 spvec[3];

	guMtxL2F(sp58, (Mtx *)(D_8005BB20 + 0x200));
	for (var_a1 = 0; var_a1 < 3; var_a1++) {
		for (var_v0 = 0; var_v0 < 3; var_v0++) {
			sp34[var_a1][var_v0] = sp58[var_v0][var_a1];
		}
	}
	spvec[0] = -0.5f;
	spvec[1] = 0.5f;
	spvec[2] = 0.0f;
	MultiplyOutsideMatrixWithVec3f((f32 *)sp34, spvec, (f32 *)&D_80153AB8);
	spvec[0] = -spvec[0];
	MultiplyOutsideMatrixWithVec3f((f32 *)sp34, spvec, (f32 *)&D_80153AB8.right);
	GetOutsideVec3fCrossProduct(&D_80153AB8.up, &D_80153AB8.right, &D_80153AD0);
	NormalizeOutsideVec3f(&D_80153AD0, &D_80153AD0);
}

void func_800C1268_D0218(f32 arg0, f32 arg1, f32 arg2) { D_80153BA0.x = arg0; D_80153BA0.y = arg1; D_80153BA0.z = arg2; }

// US func_800C1288_D0238 (src: GUESS, medium)
void CreateEffectInSlot(u8 arg0, u8 arg1, s32 arg2) {
	u8 var_v0;

	if (arg0 < 0x1E) {
		D_80154088[arg0].unk1 = 0;
		D_80154088[arg0].type = arg1;
		if (arg2 != 0) {
			D_80154088[arg0].unk1 |= 8;
		}
		D_80154088[arg0].numUints = 0;
		D_80154088[arg0].unk6 = -6;
		D_80154088[arg0].unk8 = -6;
		D_80154088[arg0].unkA = -6;
		D_80154304++;
		D_8015430C = 0x1E;
		var_v0 = arg0;
		if (arg0 < 0x1E) {
			do {
				if (D_80154088[var_v0].type == 0xFA) {
					D_8015430C = var_v0;
					var_v0 = 0x1E;
				}
				var_v0++;
			} while (var_v0 < 0x1E);
		}
	}
}

// US func_800C1384_D0334 (src: GUESS, high)
// EU func_800C13B4_D0E94
void FreeEffect(u8 arg0) {
	if (D_80154088[arg0].type == EFFECT_TYPE_FREE) {
		return;
	}
	D_80154088[arg0].type = 0xFA;
	D_80154088[arg0].unk1 = 0;
	D_80154304--;
	if (arg0 < D_8015430C) {
		D_8015430C = arg0;
	}
}

// US func_800C1418_D03C8 (src: GUESS, high)
// EU func_800C1448_D0F28
void FreeAllEffectUnits(u8 arg0, s32 arg1)
{
	EffectSlot *entry;
	if (arg1 != 0)
	{
		entry = &D_801541F8[arg0];
	}
	else
	{
		entry = &D_80154088[arg0];
	}
	if (entry->type == 0xFA)
	{
		return;
	}
	while (entry->numUints > 0)
	{
		FreeEffectUnit(entry->unk6, arg0, arg1);
	}
}

// US func_800C14D4_D0484 (src: GUESS, high)
// EU func_800C1504_D0FE4
u8 AllocateDynamicEffect(u8 arg0) {
	u8 temp_slot;
	u8 result_slot;
	s32 temp;

	if (arg0 >= 0xA) {
		temp = 1;
	} else {
		temp = 0;
	}

	if (temp != 0) {
		return 0xFB;
	}

	if (D_80154304 >= 0x1E) {
		temp_slot = 0xFB;
	} else {
		temp_slot = D_8015430C;
		CreateEffectInSlot(temp_slot, arg0, 0);
	}
	result_slot = temp_slot;
	return result_slot;
}

u8 func_800C1598_D0548(u8 arg0) {
	return AllocateDynamicEffect(arg0);
}

// US func_800C15C0_D0570 (src: GUESS, high)
// EU func_800C15F0_D10D0
void CreateEffectUnit(u8 arg0, s32 arg1, s16 arg2, s32 arg3) {
	Unk80154318Entry *unit;
	EffectSlot *entry;
	s16 i;

	if ((arg2 >= 0) && (arg2 < 0x190)) {
		unit = &effectUnits[arg2];
		unit->unk0 = 1;
		if (arg3 != 0) {
			unit->unk0 |= 2;
		}
		unit->unk1 = arg0;
		unit->unk2 = 1;
		unit->unk4 = -5;

		if (arg1 != 0) {
			entry = &D_801541F8[arg0];
		} else {
			entry = &D_80154088[arg0];
		}

		if (entry->numUints == 0) {
			entry->unk6 = arg2;
					unit->unk6 = -4;
		} else {
					unit->unk6 = entry->unk8;
			effectUnits[entry->unk8].unk4 = arg2;
		}

		entry->unk8 = arg2;
		entry->numUints++;
		D_8015430E++;
		D_80154310 = 0x190;

		for (i = arg2 + 1; i < 0x190; i++) {
			if (!(effectUnits[i].unk0 & 1)) {
				D_80154310 = i;
				break;
			}
		}

		if (D_8015430E < 0xFA) {
			D_80156ED8 = 0;
		} else if (D_8015430E < 0x15E) {
			D_80156ED8 = 1;
		} else {
			D_80156ED8 = 2;
		}
		return;
	}

}

// AI - Allocate effect slot
// US func_800C17B4_D0764 (src: GUESS, high)
// EU func_800C17E4_D12C4
s16 AllocateEffectUnit(u8 arg0, s32 arg1) {
	s16 var_a2;

	if (D_8015430E >= 0x190) {
		if (arg1 != 0) {
			var_a2 = -3;
		} else {
			var_a2 = -3;
		}
	} else {
		var_a2 = D_80154310;
		CreateEffectUnit(arg0, arg1, var_a2, 0);
	}
	return var_a2;
}

// AI - Request effect slot
s16 func_800C18D0_D0880(u8 arg0) {
	return AllocateEffectUnit(arg0, 0);
}

// US func_800C18FC_D08AC (src: GUESS, high)
// EU func_800C192C_D140C
s16 AllocateTripleEffectUnit(u8 arg0, s32 arg1)
{
	s16 temp_v0;
	s16 temp_v0_2;
	temp_v0 = AllocateEffectUnit(arg0, arg1);
	if (temp_v0 != (-3))
	{
		temp_v0_2 = AllocateEffectUnit(arg0, arg1);
		if (temp_v0_2 == (-3))
		{
			FreeEffectUnit(temp_v0, arg0, arg1);
			temp_v0 = -3;
		}
		else if (AllocateEffectUnit(arg0, arg1) == (-3))
		{
			FreeEffectUnit(temp_v0, arg0, arg1);
			FreeEffectUnit(temp_v0_2, arg0, arg1);
			temp_v0 = -3;
		}
	}
	return temp_v0;
}

// US func_800C19D4_D0984 (src: GUESS, high)
// EU func_800C1A04_D14E4
s16 AllocateDoubleEffectUnit(u8 arg0, s32 arg1) {
	s16 var_a3;

	var_a3 = AllocateEffectUnit(arg0, arg1);
	if (var_a3 != -3) {
		if (AllocateEffectUnit(arg0, arg1) == -3) {
			FreeEffectUnit(var_a3, arg0, arg1);
			var_a3 = -3;
		}
	}
	return var_a3;
}

// US func_800C1A4C_D09FC (src: GUESS, high)
// EU func_800C1A7C_D155C
void FreeEffectUnit(s16 arg0, u8 arg1, s32 arg2) {
	typedef struct {
		u8 unk0;
		u8 unk1;
		s16 unk2;
		s16 unk4;
		s16 unk6;
	} Unk80154318Link;

	Unk80154318Entry* unit;
	EffectSlot* effect;
	if ((arg0 < 0) || (arg0 >= 0x190)) {
		return;
	}

	unit = &effectUnits[arg0];
	if ((unit->unk0 & 1) == 0) {
		return;
	}

	if (arg2 != 0) {
		effect = &D_801541F8[arg1];
	} else {
		effect = &D_80154088[arg1];
	}

	switch (effect->numUints) {
		case 0:
			effect->unk6 = -6;
			effect->unk8 = -6;
			return;

		case 1:
			effect->unk6 = -6;
			effect->unk8 = -6;
			break;

		case 2:
			if (((Unk80154318Link*) unit)->unk6 == -4) {
				effect->unk6 = unit->unk4;
				((Unk80154318Link*) &effectUnits[effect->unk6])->unk6 = -4;
				((Unk80154318Link*) &effectUnits[effect->unk6])->unk4 = -5;
			} else if (unit->unk4 == -5) {
				effect->unk8 = ((Unk80154318Link*) unit)->unk6;
				((Unk80154318Link*) &effectUnits[effect->unk6])->unk6 = -4;
				((Unk80154318Link*) &effectUnits[effect->unk6])->unk4 = -5;
			}
			break;

		default:
			if (((Unk80154318Link*) unit)->unk6 == -4) {
				effect->unk6 = unit->unk4;
				((Unk80154318Link*) &effectUnits[unit->unk4])->unk6 = -4;
			} else if (unit->unk4 == -5) {
				effect->unk8 = ((Unk80154318Link*) unit)->unk6;
				((Unk80154318Link*) &effectUnits[((Unk80154318Link*) unit)->unk6])->unk4 = -5;
			} else {
				((Unk80154318Link*) &effectUnits[unit->unk4])->unk6 = ((Unk80154318Link*) unit)->unk6;
				((Unk80154318Link*) &effectUnits[((Unk80154318Link*) unit)->unk6])->unk4 = unit->unk4;
			}
			break;
	}

	unit->unk0 = 0;
	unit->unk1 = 0xFF;
	effect->numUints--;
	D_8015430E--;
	if (arg0 < D_80154310) {
		D_80154310 = arg0;
	}
}

// US func_800C1D40_D0CF0 (src: GUESS, high)
// EU func_800C1D70_D1850
void FreeTripleEffectUnit(s16 arg0, u8 arg1, s32 arg2)
{
	s16 sp1E;
	if ((arg0 >= 0) && (arg0 < 0x190) && (arg1 < 0x1E) && (effectUnits[arg0].unk0 & 1))
	{
		sp1E = effectUnits[arg0].unk4;
		FreeEffectUnit(arg0 & 0xFFFFFFFFu, arg1, arg2);
		arg0 = effectUnits[sp1E].unk4;
		if (1)
		{
		}
		FreeEffectUnit(sp1E, arg1, arg2);
		FreeEffectUnit(arg0, arg1, arg2);
		return;
	}
}

// US func_800C1E24_D0DD4 (src: GUESS, high)
// EU func_800C1E54_D1934
void FreeDoubleEffectUnit(s16 arg0, u8 arg1, s32 arg2)
{
	s16 sp1E;
	u8 sp27;

	if ((arg0 >= 0) && (arg0 < 0x190) && (arg1 < 0x1E) && (effectUnits[arg0].unk0 & 1))
	{
		sp1E = effectUnits[arg0].unk4;
		sp27 = arg1;
		FreeEffectUnit(arg0, arg1, arg2);
		FreeEffectUnit(sp1E, sp27, arg2);
		return;
	}
}

// US (func_800C1ECC_D0E7C)
void CreateSmokePuffEffect(s16 arg0, s16 arg1, s16 arg2, u8 arg3, u8 arg4) {
	SmokePuffState *puff;
	s16 sp42;
	if (arg3 < 0x1E) {
		if (D_80154088[arg3].type == 0) {
			if ((D_80156ED8 != 1) || ((func_800038E0_44E0() % 9) < 6)) {
				if ((D_80156ED8 != 2) || ((func_800038E0_44E0() % 9) < 3)) {
					sp42 = func_800C18D0_D0880(arg3);
					
					if (sp42 != -3) {
						puff = &effectUnits[sp42].smokePuff;
						if ((arg4 == 0) || (arg4 == 2)) {
							effectUnits[sp42].unk2 = (func_800038E0_44E0() % 12) + 0x10;
							puff = &effectUnits[sp42].smokePuff;
							puff->position[0] = (func_800038E0_44E0() % 13) + arg0 - 6;
							puff->position[1] = (func_800038E0_44E0() % 19) + arg1 - 9;
							puff->position[2] = (func_800038E0_44E0() % 13) + arg2 - 6;
							puff->color[0] = 0xF5;
							puff->color[1] = 0xF5;
							puff->color[2] = 0xF5;
							puff->opacity = 0xFF;
							if (arg4 == 0) {
								func_80137368_146318(puff->position[0], puff->position[1], puff->position[2], 4, arg3);
							}
						} else if (arg4 == 1) {
							effectUnits[sp42].unk2 = (func_800038E0_44E0() % 20) + 0x14;
							puff = &effectUnits[sp42].smokePuff;
							puff->position[0] = (func_800038E0_44E0() % 20) + arg0 - 0xA;
							puff->position[1] = (func_800038E0_44E0() % 20) + arg1 - 0xA;
							puff->position[2] = (func_800038E0_44E0() % 20) + arg2 - 0xA;
							puff->color[0] = (func_800038E0_44E0() % 100) + 0x82;
							puff->color[1] = (func_800038E0_44E0() % 100) + 0x82;
							puff->color[2] = (func_800038E0_44E0() % 100) + 0x82;
							puff->opacity = 0xFF;
							func_80137368_146318(puff->position[0], puff->position[1], puff->position[2], 5, arg3);
						}
						effectUnits[sp42].smokePuff.kind = arg4;
						D_80154088[arg3].unkA = sp42;
					}
					
				}
			}
		}
	}
}

s32 func_800C21F0_D11A0(s16 arg0, s16 arg1, s16 arg2, u8 arg3)
{
  u8 sp27;
  sp27 = func_800C1598_D0548(0);
  if (sp27 != 0xFB)
  {
	D_80154088[sp27].unk1 |= 1;
	CreateSmokePuffEffect(arg0, arg1, arg2, sp27, arg3);
  }
  return sp27;
}

s32 func_800C2274_D1224(s16 arg0, s16 arg1, s16 arg2, u8 arg3) {
	s32 temp_v0;
	s32 temp_v1;

	temp_v0 = func_800C21F0_D11A0(arg0, arg1, arg2, arg3);
	temp_v1 = temp_v0 & 0xFF;
	if (temp_v0 != 0xFB) {
		D_80154088[temp_v0].unk1 = 1;
	}
	return temp_v1;
}

// effect type 1
// US func_800C22EC_D129C (src: GUESS, high)
void UpdateSmokeTrailEffect(u8 arg0) {
	s16 unitId;
	s16 nextUnit;
	EffectParticlePayload* motion;

	unitId = D_80154088[arg0].unk6;

	if ((arg0 == 0xFB) || (D_80154088[arg0].type == 0xFA)) {
		return;
	}

	if ((unitId == -5) || (unitId == -6)) {
		FreeAllEffectUnits(arg0, 0);
		FreeEffect(arg0);
		return;
	}

	if (unitId != -5) {
		if (D_80154088[arg0].numUints > 0) {
		do {
			motion = (EffectParticlePayload*)&effectUnits[unitId].unk8;
			if (effectUnits[unitId].unk11 < 0x14) {
				nextUnit = effectUnits[unitId].unk4;
				KillSmokePuffUnit(unitId, arg0);
				unitId = nextUnit;
			} else {
				if (motion->unkA == 1) {
					motion->unk2 -= (func_800038E0_44E0() % 3) + 3;
					motion->unk9 -= 15;
					effectUnits[unitId].unk2 -= (func_800038E0_44E0() % 2) + 2;
				} else {
					motion->unk2 += 1;
					motion->unk6 = ((u8)motion->unk6) - 6;
					motion->unk7 = ((u8)motion->unk7) - 6;
					motion->unk8 = ((u8)motion->unk8) - 6;
					motion->unk9 -= 25;
					effectUnits[unitId].unk2 += (func_800038E0_44E0() % 5) + 5;
				}

				unitId = effectUnits[unitId].unk4;
			}

			if (unitId == -5) {
				break;
			}
			} while (D_80154088[arg0].numUints > 0);
		}
	}
}

// Kill smoke puff unit?
// US func_800C2554_D1504 (src: GUESS, high)
// EU func_800C2584_D2064
void KillSmokePuffUnit(s16 arg0, u8 arg1) {
	if (arg1 >= 0x1E || D_80154088[arg1].type != 0) {
		return;
	}
	if (arg0 == D_80154088[arg1].unkA) {
		FreeAllEffectUnits(arg1, 0);
		FreeEffect(arg1);
		return;
	}
	FreeEffectUnit(arg0, arg1, 0);
}

void func_800C25F8_D15A8(u8 arg0) {
	EffectSlot *effect;
	Unk80154318Entry *entry;
	Vec3f delta;
	f32 dot;
	s16 unitId;
	s16 nextId;
	s16 i;
	s32 texType;

	D_80153BCD = 0x20;
	D_80153BCE = 0x20;
	effect = &D_80154088[arg0];

	gDPPipeSync(displayListCursor++);

	texType = ((SmokePuffState *)(s32)effectUnits[D_80154088[arg0].unk6].payload)->kind;
	if ((texType == 0) || (texType == 2)) {
		gDPSetCombineMode(displayListCursor++, G_CC_MODULATEIA, G_CC_MODULATEIA);
		gDPLoadTextureBlock_4b(displayListCursor++, K0_TO_PHYS(D_100E080), G_IM_FMT_I, 32, 32, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
	} else if (texType == 1) {
		gDPSetCombineLERP(displayListCursor++, 0, 0, 0, SHADE, TEXEL0, 0, SHADE, 0, 0, 0, 0, SHADE, TEXEL0, 0, SHADE, 0);
		gDPLoadTextureBlock_4b(displayListCursor++, K0_TO_PHYS(D_100D800), G_IM_FMT_I, 32, 32, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
	}

	gDPPipeSync(displayListCursor++);

	if (effect->numUints >= 2) {
		unitId = effect->unk8;
		entry = &effectUnits[unitId];
		nextId = entry->unk6;
		delta.x = effectUnits[unitId].unk8 - effectUnits[nextId].unk8;
		delta.y = effectUnits[unitId].unkA - effectUnits[nextId].unkA;
		delta.z = effectUnits[unitId].unkC - effectUnits[nextId].unkC;
		dot = GetOutsideDotProductVec3f(&D_80153AD0, &delta);
	} else {
		dot = 1.0f;
	}

	if (dot < 0.0f) {
		unitId = D_80154088[arg0].unk6;
	} else {
		unitId = D_80154088[arg0].unk8;
	}

	i = 0;
	if (D_80154088[arg0].numUints > 0) {
		do {
			entry = &effectUnits[unitId];
			D_80153BB8.x = entry->unk8;
			D_80153BB8.y = entry->unkA;
			D_80153BB8.z = entry->unkC;
			D_80153BC4 = &entry->unkE;
			D_80153BC8 = entry->unk2;
			D_80153BCC = entry->unk11;
			func_800DB350_EA300();
			D_80156EDA += 4;

			if ((D_80154088[arg0].unk1 & 2) && (i < (D_80154088[arg0].numUints - 1))) {
				if (dot < 0.0f) {
					nextId = effectUnits[unitId].unk4;
				} else {
					nextId = effectUnits[unitId].unk6;
				}

				entry = &effectUnits[nextId];
				D_80153BB8.x = (entry->unk8 + D_80153BB8.x) * 0.5;
				D_80153BB8.y = (entry->unkA + D_80153BB8.y) * 0.5;
				D_80153BB8.z = (entry->unkC + D_80153BB8.z) * 0.5;
				D_80153BC4 = &entry->unkE;
				D_80153BC8 = entry->unk2;
				D_80153BCC = entry->unk11;
				func_800DB350_EA300();
				D_80156EDA += 4;
			}

			i++;
			if (dot < 0.0f) {
				unitId = effectUnits[unitId].unk4;
			} else {
				unitId = effectUnits[unitId].unk6;
			}
		} while (i < D_80154088[arg0].numUints);
	}
}

void func_800C2B90_D1B40(u8 arg0, u8 arg1) {
	u8 *arg1Ptr;
	s16 slot;
	s8 *p;
	if ((arg0 == 0xFB) || (D_80156ED8 == 2)) {
		return;
	}

	slot = AllocateEffectUnit(arg0, 0);
	if (slot == -3) {
		return;
	}

	p = (s8 *)&effectUnits[slot].unk8;
	arg1Ptr = &arg1;
	p[1] = func_800038E0_44E0() % 4;
	p[2] = (func_800038E0_44E0() % 10) + 1;
	p[3] = (func_800038E0_44E0() % 8) + 8;
	if ((func_800038E0_44E0() % 2) == 1) {
		p[3] = -p[3];
	}

	p[4] = (func_800038E0_44E0() % 15) + 10;
	if ((*arg1Ptr >= 0x1A) && ((func_800038E0_44E0() % 2) == 1)) {
		p[4] = -p[4];
	}

	p[0] = *arg1Ptr;
	p[5] = (func_800038E0_44E0() % 200) + 0x19;
	p[6] = (func_800038E0_44E0() % 20) - 10;
	if (p[6] < 0) {
		p[6] -= 5;
	} else {
		p[6] += 5;
	}
}

// Create new photon effect?
// US func_800C2D50_D1D00 (src: GUESS, high)
// EU func_800C2D80_D2860
s32 CreatePhotonEffect(s16 arg0, s16 arg1, s16 arg2, u8 arg3, u8 arg4, u8 arg5) {
	s16 unitId;
	u8 effectId;
	u8 i;
	s16 posX = arg0;
	s16 posY = arg1;
	s16 posZ = arg2;
	u8* color;

	if (arg3 == 0) {
		return 0xFB;
	}

	effectId = func_800C1598_D0548(1);
	if (effectId != 0xFB) {
		unitId = func_800C18D0_D0880(effectId);
		if (unitId == -3) {
			FreeEffect(effectId);
			effectId = 0xFB;
		} else {
			D_80154088[effectId].unkA = unitId;
			D_80154088[effectId].unk1 |= 1;
			color = &D_8013DFE4_14CF94[arg4 * 3];

			effectUnits[unitId].unk2 = arg3;
			effectUnits[unitId].unk8 = posX;
			effectUnits[unitId].unkA = posY;
			effectUnits[unitId].unkC = posZ;
			effectUnits[unitId].unkE = color[0];
			effectUnits[unitId].unkF = color[1];
			effectUnits[unitId].unk10 = color[2];
			effectUnits[unitId].unk11 = arg5;

			for (i = 0; i < 8; i++) {
				func_800C2B90_D1B40(effectId, func_800038E0_44E0() % 0xE6);
			}
		}
	}

	return effectId;
}

// effect type 2
void func_800C2EE4_D1E94(u8 arg0) {
	s16 currentUnitId;
	s16 nextUnitId;
	u8 *root;
	u8 *p;

	currentUnitId = D_80154088[arg0].unkA;
	if (currentUnitId == -6) {
		FreeEffect(arg0);
		return;
	}

	root = (u8 *)&effectUnits[currentUnitId].unk8;
	currentUnitId = effectUnits[currentUnitId].unk4;
	if (currentUnitId == -5 || currentUnitId == -6) {
		FreeAllEffectUnits(arg0, 0);
		FreeEffect(arg0);
		return;
	}

	while (currentUnitId != -5 && currentUnitId != -6) {
		p = (u8 *)&effectUnits[currentUnitId].unk8;

		if (((s8 *)p)[4] < 0 && p[0] < 0x19) {
			if (root[9] == 2) {
				nextUnitId = effectUnits[currentUnitId].unk4;
				if (D_80154088[arg0].numUints < 3) {
					FreeAllEffectUnits(arg0, 0);
					FreeEffect(arg0);
					return;
				}
				FreeEffectUnit(currentUnitId, arg0, 0);
				currentUnitId = nextUnitId;
			} else {
				nextUnitId = effectUnits[currentUnitId].unk4;
				FreeEffectUnit(currentUnitId, arg0, 0);
				func_800C2B90_D1B40(arg0, 0);
				currentUnitId = nextUnitId;
			}
		} else {
			if (((s8 *)p)[3] > 0) {
				if (p[2] < 0xE5) {
					p[2] += ((s8 *)p)[3];
				} else {
					p[2] = 1;
					((s8 *)p)[1] += 1;
					if (((s8 *)p)[1] >= 4) {
						((s8 *)p)[1] = 0;
					}
				}
			} else if (p[2] >= 0x11) {
				p[2] += ((s8 *)p)[3];
			} else {
				p[2] = 0xE5;
				((s8 *)p)[1] -= 1;
				if (((s8 *)p)[1] < 0) {
					((s8 *)p)[1] = 3;
				}
			}

			if (((s8 *)p)[4] > 0 && p[0] >= 0xE6) {
				((s8 *)p)[4] = -((s8 *)p)[4];
			}

			p[0] += ((s8 *)p)[4];
			p[5] += ((s8 *)p)[6];
			if (((s8 *)p)[6] > 0) {
				if (p[5] >= 0xF4) {
					((s8 *)p)[6] = -((s8 *)p)[6];
				}
			} else if (p[5] < 0xC) {
				((s8 *)p)[6] = -((s8 *)p)[6];
			}

			currentUnitId = effectUnits[currentUnitId].unk4;
		}
	}
}

// Update photon effect?
// US func_800C31AC_D215C (src: GUESS, high)
void UpdatePhotonEffect(s16 arg0, s16 arg1, s16 arg2, u8 arg3) {
	EffectParticlePayload *sub;

	if (arg3 >= 0x1E || D_80154088[arg3].type != 1 || D_80154088[arg3].type == 0xFA
		|| !(effectUnits[D_80154088[arg3].unkA].unk0 & 1)) {
		return;
	}
	sub = (EffectParticlePayload *)&effectUnits[D_80154088[arg3].unkA].unk8;
	sub->unk0 = arg0;
	sub->unk2 = arg1;
	sub->unk4 = arg2;
	func_80137368_146318(arg0, arg1, arg2, 0, D_80154088[arg3].unkA);
}

// Kill photon effect?
// US func_800C3288_D2238 (src: GUESS, high)
// EU func_800C32B8_D2D98
void KillPhotonEffect(u8 arg0) {
	if (arg0 >= 0x1E || D_80154088[arg0].type != 1) {
		return;
	}
	FreeAllEffectUnits(arg0, 0);
	FreeEffect(arg0);
}

void func_800C3300_D22B0(u8 arg0) {
	EffectSlot *effect;
	Unk80154318Entry *entry;
	PhotonEmitterState *baseSub;
	PhotonRingState *sub;
	Vec3f left;
	Vec3f right;
	Vec3f point0;
	Vec3f point1;
	Vec3f basePos;
	s32 headIndex;
	f32 distX;
	f32 distY;
	f32 distZ;
	Vec3f inner;
	Vec3f outer;
	f32 stepScale;
	f32 finalScale;
	f32 distBias;
	u8 count;
	s8 mode;

	effect = &D_80154088[arg0];
	headIndex = effect->unkA;
	entry = &effectUnits[headIndex];
	baseSub = &entry->photonEmitter;
	count = effect->numUints - 1;

	if (func_800B93AC_C835C(entry->unk8, entry->unkC, (u16)(entry->unk2 * 4), (s16)(D_80047954 * 4), (s32)(D_8004795C * 4),
			0x4000 - cameraViewYaw) != 0) {
		basePos.x = baseSub->position[0];
		basePos.y = baseSub->position[1];
		basePos.z = baseSub->position[2];

		distX = basePos.x - (D_80153BA0.x * 4);
		distY = basePos.y - (D_80153BA0.y * 4);

		distBias = sqrtf((distX * distX) + (distY * distY) + ((basePos.z - (D_80153BA0.z * 4)) * (basePos.z - (D_80153BA0.z * 4))));

		if (baseSub->mode == 0) {
			func_800DC5B8_EB568(&basePos, distBias, -1, -1);
		}

		distBias = (distBias / 4) + 800.0;

		gDPPipeSync(displayListCursor++);
		gSPClearGeometryMode(displayListCursor++, G_ZBUFFER);
		gDPSetRenderMode(displayListCursor++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
		gDPSetCombineLERP(displayListCursor++, 0, 0, 0, PRIMITIVE, 0, 0, 0, SHADE, 0, 0, 0, PRIMITIVE, 0, 0, 0, SHADE);
		gDPSetColor(displayListCursor++, G_SETPRIMCOLOR, _SHIFTL(baseSub->color[2], 8, 8) | (_SHIFTL(baseSub->color[1], 16, 8) | _SHIFTL(baseSub->color[0], 24, 8)));
		gDPPipeSync(displayListCursor++);

		if (count > 0) {

			do {
				headIndex = effectUnits[headIndex].unk4;
				sub = &effectUnits[headIndex].photonRing;

				distZ = distBias * ((f32)(u32)sub->extent * (1.0 * (1.0 / 256.0)));

				MultiplyOutsideVec3fByScalar(distZ, &D_80153AB8.up, &left);
				MultiplyOutsideVec3fByScalar(distZ, &D_80153AB8.right, &right);

				stepScale = (f32)(u32)sub->phase / 256;
				finalScale = (f32)(sub->phase + 10) / 256;
				mode = sub->quadrant;

				if (mode == 0) {
					AddOutsideVec3f(&basePos, &left, &point0);
					AddOutsideVec3f(&basePos, &right, &point1);
				} else if (mode == 1) {
					AddOutsideVec3f(&basePos, &right, &point0);
					SubtractOutsideVec3f(&basePos, &left, &point1);
				} else if (mode == 2) {
					SubtractOutsideVec3f(&basePos, &left, &point0);
					SubtractOutsideVec3f(&basePos, &right, &point1);
				} else {
					SubtractOutsideVec3f(&basePos, &right, &point0);
					AddOutsideVec3f(&basePos, &left, &point1);
				}

				inner.x = ((point1.x - point0.x) * stepScale) + point0.x;
				inner.y = ((point1.y - point0.y) * stepScale) + point0.y;
				inner.z = ((point1.z - point0.z) * stepScale) + point0.z;
				outer.x = ((point1.x - point0.x) * finalScale) + point0.x;
				outer.y = ((point1.y - point0.y) * finalScale) + point0.y;
				outer.z = ((point1.z - point0.z) * finalScale) + point0.z;

				vertexCursor->v.ob[0] = (s16)basePos.x;
				vertexCursor->v.ob[1] = (s16)basePos.y;
				vertexCursor->v.ob[2] = (s16)basePos.z;
				vertexCursor->v.flag = 0;
				vertexCursor->v.tc[0] = 0;
				vertexCursor->v.tc[1] = 0;
				vertexCursor->v.cn[0] = 0;
				vertexCursor->v.cn[1] = 0;
				vertexCursor->v.cn[2] = 0;
				vertexCursor->v.cn[3] = sub->opacity;
				vertexCursor++;

				vertexCursor->v.ob[0] = (s16)outer.x;
				vertexCursor->v.ob[1] = (s16)outer.y;
				vertexCursor->v.ob[2] = (s16)outer.z;
				vertexCursor->v.flag = 0;
				vertexCursor->v.tc[0] = 0;
				vertexCursor->v.tc[1] = 0;
				vertexCursor->v.cn[0] = 0;
				vertexCursor->v.cn[1] = 0;
				vertexCursor->v.cn[2] = 0;
				vertexCursor->v.cn[3] = 0x14;
				vertexCursor++;

				vertexCursor->v.ob[0] = (s16)inner.x;
				vertexCursor->v.ob[1] = (s16)inner.y;
				vertexCursor->v.ob[2] = (s16)inner.z;
				vertexCursor->v.flag = 0;
				vertexCursor->v.tc[0] = 0;
				vertexCursor->v.tc[1] = 0;
				vertexCursor->v.cn[0] = 0;
				vertexCursor->v.cn[1] = 0;
				vertexCursor->v.cn[2] = 0;
				vertexCursor->v.cn[3] = 0x14;
				vertexCursor++;

				gDPPipeSync(displayListCursor++);
				gSPVertex(displayListCursor++, K0_TO_PHYS(&vertexCursor[-3]), 3, 0);
				gSP1Triangle(displayListCursor++, 0, 1, 2, 0);

				D_80156EDA += 3;
				count--;
			} while (count > 0);
		}

		gDPPipeSync(displayListCursor++);
		gDPSetCombineLERP(displayListCursor++, 0, 0, 0, SHADE, TEXEL0, 0, SHADE, 0, 0, 0, 0, SHADE, TEXEL0, 0, SHADE, 0);
		gDPLoadTextureBlock_4b(displayListCursor++, K0_TO_PHYS(D_100DE80), G_IM_FMT_I, 32, 32, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);

		if (baseSub->mode != 2) {
			func_800DC18C_EB13C(&basePos, baseSub->color, &D_80153B80,
				(u16)effectUnits[effect->unkA].unk2, 0xFF);
			D_80156EDA += 4;
		}

		gDPPipeSync(displayListCursor++);
		gSPSetGeometryMode(displayListCursor++, G_ZBUFFER);
		gDPSetRenderMode(displayListCursor++, G_RM_ZB_XLU_SURF, G_RM_ZB_XLU_SURF2);
		gDPPipeSync(displayListCursor++);
	}
}

// Create a small fire + smoke effect; MoveFireEffect takes the returned unit
// US func_800C3BD8_D2B88 (src: GUESS, high)
s16 StartFireEffect(s16 arg0, s16 arg1, s16 arg2, u16 arg3, u16 arg4, u8 arg5, u8 arg6, u8 arg7) {
	s16 slot;
	s32 linkedIndex;
	u16 color;
	u16 channel;
	u32 size;
	u16 lifeCheck;
	Unk80154318Entry *linkedEntry;
	Unk80154318Entry *entry;
	EffectFirePayload *entrySub;

	slot = AllocateDoubleEffectUnit(0xC, 1);
	if (slot != -3) {
		entry = &effectUnits[slot];
		entry->unk8 = arg0;
		entry->unkA = arg1;
		entry->unkC = arg2;

		channel = arg5;
		linkedIndex = entry->unk4;
		linkedEntry = &effectUnits[linkedIndex];
		linkedEntry->firePayload.control.phase = 0;

		entry->unkE = arg5;
		entry->unkF = arg6;
		entry->unk10 = arg7;

		size = arg3;
		if (arg3 < 0x10) {
			size = 0x10;
		}

		lifeCheck = arg4;
		if (arg4 < 0x12) {
			arg4 = 0x12;
			lifeCheck = 0x12;
		}

		if (lifeCheck == 0xFFFF) {
			entry->unk2 = size;
		} else {
			entry->unk2 = (s32)size / 8;
		}

		entrySub = (EffectFirePayload *)(s32)effectUnits[linkedIndex].payload;
		entrySub->control.sizeDelta = size;
		entrySub->control.life = arg4;
		entrySub->control.growthFrames = 8;

		entrySub = &entry->firePayload;

		color = (u8)(channel / 2) + channel;
		if (color >= 0x100) {
			color = 0xFF;
		}
		entrySub->visual.highlight[0] = color;

		channel = arg6;
		color = (u8)(channel / 2) + channel;
		if (color >= 0x100) {
			color = 0xFF;
		}
		entrySub->visual.highlight[1] = color;

		channel = arg7;
		color = (u8)(channel / 2) + channel;
		if (color >= 0x100) {
			color = 0xFF;
		}
		entrySub->visual.highlight[2] = color;
	}

	return slot;
}


// Move fire effect?
// US func_800C3D88_D2D38 (src: GUESS, high)
void MoveFireEffect(s16 arg0, s16 arg1, s16 arg2, s16 arg3) {
	Unk80154318Entry *entry;
	if (arg3 != -3) {
		entry = &effectUnits[arg3];
		if ((entry->unk0 & 1) && (entry->unk1 == 0xC)) {
			entry->unk8 = arg0;
			entry->unkA = arg1;
			entry->unkC = arg2;
			return;
		}
	}
}

void func_800C3E2C_D2DDC(void) {
	Unk80154318Entry *entry;
	EffectFirePayload *entrySub;
	Unk80154318Entry *linkedEntry;
	EffectFirePayload *linkedSub;
	s16 idx;
	s16 next;
	s32 sizeQuarter;
	s32 randA;
	s32 randB;
	s32 temp;
	s32 linkedIndex;
	u8 color;

	idx = D_8015428E;
	if ((idx == -5) || (idx == -6)) {
		FreeAllEffectUnits(0xC, 1);
		return;
	}

	if ((idx != -5) && (idx != -6)) {
		do {
			entry = &effectUnits[idx];
			entrySub = &entry->firePayload;
			linkedIndex = entry->unk4;
			linkedEntry = &effectUnits[linkedIndex];
			linkedSub = &linkedEntry->firePayload;
			linkedSub->control.phase++;
			if (linkedSub->control.phase == 0x10) {
				linkedSub->control.phase = 0;
			}

			if ((u32)(func_800038E0_44E0() % 8) < 1U) {
				randA = func_800038E0_44E0() & 0xFFFF;
				randB = func_800038E0_44E0() & 0xFFFF;
				temp = func_800038E0_44E0();
				sizeQuarter = effectUnits[idx].unk2 / 4;

				color = AllocateGenericFlatEffect(
					(s16)(((randA % effectUnits[idx].unk2) / 2) + entrySub->visual.position[0] - sizeQuarter),
					(s16)(entrySub->visual.position[1] + (randB % (effectUnits[idx].unk2 / 2))),
					(s16)(((temp % effectUnits[idx].unk2) / 2) + entrySub->visual.position[2] - sizeQuarter),
					0xC,
					sizeQuarter);

				randA = func_800038E0_44E0() & 0xFFFF;
				randB = func_800038E0_44E0() & 0xFFFF;
				temp = func_800038E0_44E0();
				SetGenericFlatEffectColor(
					color,
					(u8)((randA % 50) + 0x46),
					(u8)((randB % 50) + 0x46),
					(u8)((temp % 50) + 0x46));
			}

			func_80137368_146318(entrySub->visual.position[0], entrySub->visual.position[1], entrySub->visual.position[2], 1, idx);

			if (linkedSub->control.life != 0xFFFF) {
				if (linkedSub->control.growthFrames > 0) {
					effectUnits[idx].unk2 += linkedSub->control.sizeDelta / 8;
					entrySub->visual.position[1] += linkedSub->control.sizeDelta / 16;
					linkedSub->control.growthFrames--;
					(linkedSub->control.life)--;
					idx = linkedEntry->unk4;
				} else if (linkedSub->control.life >= 8) {
					(linkedSub->control.life)--;
					idx = linkedEntry->unk4;
				} else if (linkedSub->control.life == 0) {
					next = linkedEntry->unk4;
					FreeDoubleEffectUnit(idx, 0xC, 1);
					idx = next;
				} else {
					effectUnits[idx].unk2 -= linkedSub->control.sizeDelta / 8;
					entrySub->visual.position[1] -= linkedSub->control.sizeDelta / 16;
					(linkedSub->control.life)--;
					idx = linkedEntry->unk4;
				}
			} else {
				idx = linkedEntry->unk4;
			}
		} while ((idx != -5) && (idx != -6));
	}
}

void func_800C4274_D3224(void) {
	Vec3f spAC;
	Vec3f spA0;
	s16 unitId;
	s16 nextUnit;
	EffectParticlePayload *sub;
	Unk80154318Entry *entry;

	unitId = D_8015428E;
	gDPPipeSync(displayListCursor++);
	gDPSetCombineLERP(displayListCursor++, 0, 0, 0, SHADE, TEXEL0, 0, SHADE, 0, 0, 0, 0, SHADE, TEXEL0, 0, SHADE, 0);
	gDPPipeSync(displayListCursor++);

	if ((unitId != -5) && (unitId != -6)) {
		do {
			entry = &effectUnits[unitId];
			nextUnit = entry->unk4;
			sub = (EffectParticlePayload *)&entry->unk8;

			if (func_800B93AC_C835C(entry->unk8, entry->unkC, (u16)entry->unk2, (s16)(f32)(D_80047954 * 4.0f), (s32)(D_8004795C * 4.0f), 0x4000 - cameraViewYaw) != 0) {
				gDPPipeSync(displayListCursor++);
				gDPLoadTextureBlock_4b(displayListCursor++, K0_TO_PHYS(D_1007A70[((u8 *)&effectUnits[nextUnit].unkC)[0]]), G_IM_FMT_I, 32, 32, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
				gDPPipeSync(displayListCursor++);

				MultiplyOutsideVec3fByScalar((f32)entry->unk2, &D_80153AB8.up, &spAC);
				MultiplyOutsideVec3fByScalar((f32)entry->unk2, &D_80153AB8.right, &spA0);

				vertexCursor->v.ob[0] = (s16)((f32)sub->unk0 + spAC.x);
				vertexCursor->v.ob[1] = (s16)((f32)sub->unk2 + spAC.y);
				vertexCursor->v.ob[2] = (s16)((f32)sub->unk4 + spAC.z);
				vertexCursor->v.flag = 0;
				vertexCursor->v.tc[0] = 0;
				vertexCursor->v.tc[1] = 0;
				vertexCursor->v.cn[0] = ((u8 *)&sub->unk6)[0];
				vertexCursor->v.cn[1] = ((u8 *)&sub->unk6)[1];
				vertexCursor->v.cn[2] = ((u8 *)&sub->unk6)[2];
				vertexCursor->v.cn[3] = 0xFF;
				vertexCursor++;

				vertexCursor->v.ob[0] = (s16)((f32)sub->unk0 + spA0.x);
				vertexCursor->v.ob[1] = (s16)((f32)sub->unk2 + spA0.y);
				vertexCursor->v.ob[2] = (s16)((f32)sub->unk4 + spA0.z);
				vertexCursor->v.flag = 0;
				vertexCursor->v.tc[0] = 0x800;
				vertexCursor->v.tc[1] = 0;
				vertexCursor->v.cn[0] = ((u8 *)&sub->unk6)[0];
				vertexCursor->v.cn[1] = ((u8 *)&sub->unk6)[1];
				vertexCursor->v.cn[2] = ((u8 *)&sub->unk6)[2];
				vertexCursor->v.cn[3] = 0xFF;
				vertexCursor++;

				vertexCursor->v.ob[0] = (s16)((f32)sub->unk0 - spAC.x);
				vertexCursor->v.ob[1] = (s16)((f32)sub->unk2 - spAC.y);
				vertexCursor->v.ob[2] = (s16)((f32)sub->unk4 - spAC.z);
				vertexCursor->v.flag = 0;
				vertexCursor->v.tc[0] = 0x800;
				vertexCursor->v.tc[1] = 0x800;
				vertexCursor->v.cn[0] = ((u8 *)&sub->unk6)[3];
				vertexCursor->v.cn[1] = ((u8 *)&sub->unk6)[4];
				vertexCursor->v.cn[2] = ((u8 *)&sub->unk6)[5];
				vertexCursor->v.cn[3] = 0xFF;
				vertexCursor++;

				vertexCursor->v.ob[0] = (s16)((f32)sub->unk0 - spA0.x);
				vertexCursor->v.ob[1] = (s16)((f32)sub->unk2 - spA0.y);
				vertexCursor->v.ob[2] = (s16)((f32)sub->unk4 - spA0.z);
				vertexCursor->v.flag = 0;
				vertexCursor->v.tc[0] = 0;
				vertexCursor->v.tc[1] = 0x800;
				vertexCursor->v.cn[0] = ((u8 *)&sub->unk6)[3];
				vertexCursor->v.cn[1] = ((u8 *)&sub->unk6)[4];
				vertexCursor->v.cn[2] = ((u8 *)&sub->unk6)[5];
				vertexCursor->v.cn[3] = 0xFF;
				vertexCursor++;

				gSPVertex(displayListCursor++, K0_TO_PHYS(vertexCursor - 4), 4, 0);
				gSP2Triangles(displayListCursor++, 0, 1, 3, 0, 3, 1, 2, 0);
				D_80156EDA += 4;
			}

			unitId = effectUnits[nextUnit].unk4;
		} while ((unitId != -5) && (unitId != -6));
	}
}

void func_800C4900_D38B0(s16 arg0) {
	if (arg0 != -3) {
		FreeDoubleEffectUnit(arg0, 0xC, 1);
	}
}

// US (func_800C4938_D38E8)
void CreateShieldWallRippleEffect(s16 arg0, s16 arg1, s16 arg2, u8 arg3, u8 arg4) {
	s16 val;
	s16 idx;
	s32 mod;

	val = D_80156ED8;
	if (val == 1) {
		if (func_800038E0_44E0() % 10 < 5) {
			return;
		}
		val = D_80156ED8;
	}
	if (val == 2) {
		return;
	}
	idx = AllocateEffectUnit(0, 1);
	if (idx == -3) {
		return;
	}
	effectUnits[idx].unk2 = 0xF;
	effectUnits[idx].unk8 = arg0;
	effectUnits[idx].unkA = arg1;
	effectUnits[idx].unkC = arg2;
	effectUnits[idx].payload[10] = arg4;
	effectUnits[idx].payload[11] = arg3;
	mod = func_800038E0_44E0() % 3;
	((u8 *)(s32)effectUnits[idx].payload)[6] = D_8013DFA8_14CF58[(u32)(mod & 0xFF)][0];
	((u8 *)(s32)effectUnits[idx].payload)[7] = D_8013DFA8_14CF58[(u32)(mod & 0xFF)][1];
	((u8 *)(s32)effectUnits[idx].payload)[8] = D_8013DFA8_14CF58[(u32)(mod & 0xFF)][2];
	((u8 *)(s32)effectUnits[idx].payload)[9] = mod;
	func_801372B4_146264(arg0, arg1, arg2, 2);
}

s32 func_800C4A64_D3A14(u8 arg0, u8 arg1) {
	if (arg1 < arg0) {
		return -0xA;
	}
	if (arg0 < arg1) {
		return 0xA;
	}
	return 0;
}

void func_800C4AA0_D3A50(void) {
	s16 idx;
	s16 nextIdx;
	u8 *sub;

	idx = D_801541F8[0].unk6;
	if ((idx == -5) || (idx == -6)) {
		FreeAllEffectUnits(0, 1);
		return;
	}

	if ((idx != -5) && (idx != -6)) {
		do {
			sub = (u8 *)&effectUnits[idx].unk8;
			if (((u8 *)&effectUnits[idx].unk12)[0] < 4) {
				nextIdx = effectUnits[idx].unk4;
				FreeEffectUnit(idx, 0, 1);
				idx = nextIdx;
			} else {
				sub[0xA] -= 3;
				effectUnits[idx].unk2 += 8;
				sub[6] += func_800C4A64_D3A14(sub[6], D_8013DFA8_14CF58[sub[9]][0]);
				sub[7] += func_800C4A64_D3A14(sub[7], D_8013DFA8_14CF58[sub[9]][1]);
				sub[8] = func_800C4A64_D3A14(sub[8], D_8013DFA8_14CF58[sub[9]][2]) + sub[8];
				if ((sub[6] == D_8013DFA8_14CF58[sub[9]][0]) && (sub[7] == D_8013DFA8_14CF58[sub[9]][1]) && ((0, sub[8] & 0xFF) == D_8013DFA8_14CF58[sub[9]][2])) {
					sub[9] = func_800038E0_44E0() % 3;
				}
				idx = effectUnits[idx].unk4;
			}
		} while ((idx != -5) && (idx != -6));
	}
}

void func_800C4CB8_D3C68(void) {
	s16 index;

	D_80153BCD = 0x20;
	D_80153BCE = 0x20;

	gDPPipeSync(displayListCursor++);
	gDPSetCombineLERP(displayListCursor++, 0, 0, 0, SHADE, TEXEL0, 0, SHADE, 0, 0, 0, 0, SHADE, TEXEL0, 0, SHADE, 0);
	gDPPipeSync(displayListCursor++);
	gDPLoadTextureBlock_4b(displayListCursor++, K0_TO_PHYS(D_100E280), G_IM_FMT_I, 32, 32, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);

	index = D_801541F8[0].unk6;
	if ((index != -5) && (index != -6)) {
		do {
			D_80153BB8.x = (f32)effectUnits[index].unk8;
			D_80153BB8.y = (f32)effectUnits[index].unkA;
			D_80153BB8.z = (f32)effectUnits[index].unkC;
			D_80153BC4 = &effectUnits[index].unkE;
			D_80153BC8 = (f32)effectUnits[index].unk2;
			D_80153BCC = effectUnits[index].payload[10];

			if (effectUnits[index].payload[11] == 0) {
				func_800DB714_EA6C4();
			} else {
				func_800DBA9C_EAA4C();
			}

			index = effectUnits[index].unk4;
			D_80156EDA += 4;
		} while ((index != -5) && (index != -6));
	}
}

// Spark particle allocation.
// US func_800C4F48_D3EF8 (src: GUESS, high)
void SpawnSparkParticle(u8 arg0, Vec3f *arg1, u8 arg2, u8 arg3) {
	SparkEmitterState *effectUnit;
	SparkParticleState *newUnit;
	Vec3f velocity;
	s16 unitId;
	s16 offsetX;
	s16 offsetY;
	s16 offsetZ;

	effectUnit = (SparkEmitterState *)(s32)effectUnits[D_80154088[arg0].unk6].payload;
	unitId = AllocateEffectUnit(arg0, 0);
	if (unitId == -3) {
		return;
	}

	if (effectUnit->kind == 1) {
		newUnit = (SparkParticleState *)(s32)effectUnits[unitId].payload;
		newUnit->position[0] = effectUnit->position[0];
		newUnit->position[1] = effectUnit->position[1];
		newUnit->position[2] = effectUnit->position[2];

		velocity.x = (f32)((f32)(func_800038E0_44E0() % arg3) / 255.0);
		if ((func_800038E0_44E0() % 0x15) < 0xA) {
			velocity.x = 0.0f - velocity.x;
		}
		velocity.x += arg1->x;

		velocity.y = (f32)((f32)(func_800038E0_44E0() % arg3) / 255.0);
		if ((func_800038E0_44E0() % 0x15) < 0xA) {
			velocity.y = 0.0f - velocity.y;
		}
		velocity.y += arg1->y;

		velocity.z = (f32)((f32)(func_800038E0_44E0() % arg3) / 255.0);
		if ((func_800038E0_44E0() % 0x15) < 0xA) {
			velocity.z = 0.0f - velocity.z;
		}
		velocity.z += arg1->z;

		NormalizeOutsideVec3f(&velocity, &velocity);
		newUnit->velocity[0] = (f32)(arg2 / 4) * velocity.x;
		newUnit->velocity[1] = (f32)(arg2 / 4) * velocity.y;
		newUnit->velocity[2] = (f32)(arg2 / 4) * velocity.z;
		newUnit->opacity = 0xFF;
		newUnit->age = 0;
		return;
	}

	offsetX = (func_800038E0_44E0() % (effectUnit->radius * 2)) - effectUnit->radius;
	offsetY = (func_800038E0_44E0() % (effectUnit->radius * 2)) - effectUnit->radius;
	offsetZ = (func_800038E0_44E0() % (effectUnit->radius * 2)) - effectUnit->radius;
	newUnit = (SparkParticleState *)(s32)effectUnits[unitId].payload;
	newUnit->position[0] = effectUnit->position[0] + offsetX;
	newUnit->position[1] = effectUnit->position[1] + offsetY;
	newUnit->position[2] = effectUnit->position[2] + offsetZ;

	newUnit->velocity[0] = -(offsetX / effectUnit->lifetime);
	newUnit->velocity[1] = -(offsetY / effectUnit->lifetime);
	newUnit->velocity[2] = -(offsetZ / effectUnit->lifetime);
	newUnit->opacity = 0xC;
	newUnit->age = 0;
}


// Sparks jump outwards from a point, then fade out.
// US func_800C541C_D43CC (src: GUESS, high)
// EU func_800C544C_D4F2C
void CreateDirectionalSparksEffect(s16 arg0, s16 arg1, s16 arg2, s8 arg3, s8 arg4, s8 arg5, u8 arg6, u8 arg7, u8 arg8, u8 arg9, u8 arg10,
						 u8 arg11, u8 arg12) {
	u8 i;
	u8 effect;
	s32 spawnCount;
	Vec3f sp44;
	s16 idx;
	Unk80154318Entry *entry;
	i = arg8;
	if (i >= 0x29) {
		i = 0x28;
	}

	if ((D_80156ED8 == 1) || (D_80156ED8 == 2) || ((spawnCount = i), (0x230 - i) < ((((s32)D_8005BB30 - (s32)D_8005BB20) - 0xE380) >> 3))) {
		spawnCount = 0;
	}

	if ((spawnCount == 0) || (func_800B93AC_C835C(arg0, arg2, 0x96, (s16)(D_80047954 * 4.0f), (s32)(D_8004795C * 4.0f), 0x4000 - cameraViewYaw) == 0)) {
		return;
	}

	effect = AllocateDynamicEffect(2);
	if (effect == 0xFB) {
		return;
	}

	idx = AllocateEffectUnit(effect, 0);
	if (idx == -3) {
		FreeEffect(effect);
		return;
	}

	entry = &effectUnits[idx];

	D_80154088[effect].unk1 = D_80154088[effect].unk1;
	entry->unk2 = arg9;
	entry->sparkEmitter.position[1] = arg1;
	entry->sparkEmitter.color[0] = arg10;
	entry->sparkEmitter.color[1] = arg11;
	entry->sparkEmitter.color[2] = arg12;

	/* Keep this store opaque to preserve the argument-load schedule. */
	((EffectSlot *)(s32)&D_80154088[effect])->unkA = idx;
	entry->sparkEmitter.position[0] = arg0;
	entry->sparkEmitter.position[2] = arg2;
	entry->sparkEmitter.kind = 1;

	sp44.x = arg3;
	sp44.y = arg4;
	sp44.z = arg5;
	NormalizeOutsideVec3f(&sp44, &sp44);

	i = 0;
	while (i < spawnCount) {
		SpawnSparkParticle(effect, &sp44, arg6, arg7);
		i++;
	}
}

// Sparks move into a central point, then fade out.
// US func_800C56A4_D4654 (src: GUESS, high)
// EU func_800C56D4_D51B4
void CreateRadialSparksEffect(s16 arg0, s16 arg1, s16 arg2, s16 arg3, u8 arg4, u8 arg5, u8 arg6) {
	u8 i;
	u8 effect;
	u8 count;
	s16 unitId;
	s32 allocation;

	if (D_80156ED9 == 2) {
		return;
	}

	count = arg5;
	if (count >= 0x29) {
		count = 0x28;
	}

	if ((D_80156ED8 == 1) || (D_80156ED8 == 2)) {
		count = 0;
	}

	if (count == 0) {
		return;
	}
	if (func_800B93AC_C835C(arg0, arg2, (u16)arg3, (s16)(D_80047954 * 4.0f), (s32)(D_8004795C * 4.0f), 0x4000 - cameraViewYaw) == 0) {
		return;
	}

	effect = AllocateDynamicEffect(2);
	if (effect == 0xFB) {
		return;
	}

	allocation = AllocateEffectUnit(effect, 0);
	unitId = allocation;
	if (allocation == -3) {
		FreeEffect(effect);
		return;
	}

	D_80154088[effect].unkA = unitId;
	D_80154088[effect].unk1 = D_80154088[effect].unk1;

	effectUnits[unitId].sparkEmitter.color[0] = 0xFF;
	effectUnits[unitId].sparkEmitter.color[1] = 0xFF;
	effectUnits[unitId].sparkEmitter.color[2] = 0xFF;

	effectUnits[unitId].unk2 = arg6;
	effectUnits[unitId].sparkEmitter.position[0] = arg0;
	effectUnits[unitId].sparkEmitter.position[1] = arg1;
	effectUnits[unitId].sparkEmitter.position[2] = arg2;
	effectUnits[unitId].sparkEmitter.radius = arg3;

	effectUnits[unitId].sparkEmitter.kind = (i = 0) + 2;
	effectUnits[unitId].sparkEmitter.lifetime = arg4;
	while (i < count) {
		SpawnSparkParticle(effect, 0, 0, 0);
		i++;
	}
}


// effect type 0
// US func_800C5894_D4844 (src: GUESS, high)
void UpdateSparksEffect(u8 arg0) {
	EffectParticlePayload *particle;
	EffectParticlePayload *emitter;
	s16 nextOrGroundHeight;
	s16 unitId;
	s16 processed;
	u8 effectId;

	effectId = arg0;
	unitId = D_80154088[arg0].unk6;
	emitter = &effectUnits[unitId].ribbonState;
	unitId = effectUnits[unitId].unk4;
	processed = 0;
	if ((unitId == -5) || (unitId == -6)) {
		FreeAllEffectUnits(effectId, 0);
		FreeEffect(effectId);
		return;
	}
	if (1) {
		for (particle = &effectUnits[unitId].ribbonState; (unitId != -5) && (unitId != -6); particle = &effectUnits[unitId].ribbonState) {
			processed++;
			if (emitter->unkA == 2) {
				if (emitter->unk9 == 0) {
					FreeAllEffectUnits(effectId, 0);
					FreeEffect(effectId);
					return;
				}
				particle->unk6 = (emitter->unk0 - particle->unk0) / emitter->unk9;
				particle->unk7 = (emitter->unk2 - particle->unk2) / emitter->unk9;
				particle->unk8 = (emitter->unk4 - particle->unk4) / emitter->unk9;
				particle->unk0 += particle->unk6;
				particle->unk2 += particle->unk7;
				particle->unk4 += particle->unk8;
				if (particle->unk9 < 0xEB) {
					particle->unk9 += 0x14;
				}
				unitId = effectUnits[unitId].unk4;
				continue;
			} else {
				if ((particle->unk9 < 0xF) || !(waterLevel < particle->unk2)) {
					if (D_80154088[arg0].numUints < 3) {
						FreeAllEffectUnits(effectId, 0);
						FreeEffect(effectId);
						return;
					}
					nextOrGroundHeight = effectUnits[unitId].unk4;
					FreeEffectUnit(unitId, effectId, 0);
					unitId = nextOrGroundHeight;
					processed--;
					continue;
				} else {
					particle->unk0 += particle->unk6;
					particle->unk4 += particle->unk8;
					particle->unk2 += particle->unk7;
					nextOrGroundHeight = GetTerrainHeightFixed(particle->unk0, particle->unk4) >> 8;
					particle->unkA++;
					if (particle->unkA >= 0xB) {
						if (particle->unk9 - 0x14 < 0) {
							particle->unk9 = 0;
						} else {
							particle->unk9 -= 0x14;
						}
					}
					if (nextOrGroundHeight >= particle->unk2) {
						particle->unk2 = nextOrGroundHeight + 2;
						particle->unk7 = 0;
					}
					if (particle->unk7 >= -0x13) {
						particle->unk7--;
					} else {
						particle->unk7 = -0x14;
					}
				}
			}
			unitId = effectUnits[unitId].unk4;
		}
	}
	if (emitter->unkA == 2) {
		emitter->unk9--;
		emitter->unk6 = (func_800038E0_44E0() % 55) + 0xC8;
		emitter->unk7 = (func_800038E0_44E0() % 55) + 0xC8;
		emitter->unk8 = (func_800038E0_44E0() % 55) + 0xC8;
	}
}


void func_800C5D14_D4CC4(u8 arg0) {
	s16 index;
	Unk80154318Entry *entry;
	TrailParticleState *sub;
	s32 blue;
	Gfx *load;
	Vtx *batchStart;
	s32 vertexCount;
	u8 red;
	u8 green;

	index = effectUnits[D_80154088[arg0].unk6].unk4;
	sub = &effectUnits[D_80154088[arg0].unk6].trailParticle;

	if ((D_80156EDA < 0x1F5) && (D_80156ED9 != 2) && (D_80153B88 < 0x79)) {
		if (sub->color[0] == 0 && sub->color[1] == 0 && sub->color[2] == 0) {
			red = (func_800038E0_44E0() % 55) + 0xC8;
			green = (func_800038E0_44E0() % 55) + 0xC8;
			blue = ((func_800038E0_44E0() % 55) + 0xC8) & 0xFF;
		} else {
			red = sub->color[0];
			green = sub->color[1];
			blue = sub->color[2];
		}

		if (index != -5 && index != -6) {
			vertexCount = 0;
			do {
				if (vertexCount == 0) {
					load = D_8005BB30++;
					batchStart = vertexCursor;
				}
				entry = &effectUnits[index];
				CacheCreateLines(vertexCursor, 2 * sizeof(Vtx)); /* both written in full */
				vertexCursor->v.ob[0] = (s16)((f32)entry->unk8);
				vertexCursor->v.ob[1] = (s16)((f32)entry->unkA);
				vertexCursor->v.ob[2] = (s16)((f32)entry->unkC);
				vertexCursor->v.flag = 0;
				vertexCursor->v.tc[0] = 0;
				vertexCursor->v.tc[1] = 0;
				vertexCursor->v.cn[0] = red;
				vertexCursor->v.cn[1] = green;
				vertexCursor->v.cn[2] = blue;
				vertexCursor->v.cn[3] = entry->unk11;
				vertexCursor++;
				vertexCursor->v.ob[0] = (s16)((f32)(entry->unk8 - entry->ribbonState.unk6));
				vertexCursor->v.ob[1] = (s16)((f32)(entry->unkA - entry->ribbonState.unk7));
				vertexCursor->v.ob[2] = (s16)((f32)(entry->unkC - entry->ribbonState.unk8));
				vertexCursor->v.flag = 0;
				vertexCursor->v.tc[0] = 0;
				vertexCursor->v.tc[1] = 0;
				vertexCursor->v.cn[0] = red;
				vertexCursor->v.cn[1] = green;
				vertexCursor->v.cn[2] = blue;
				vertexCursor->v.cn[3] = 0x14;
				vertexCursor++;
				gSPLineW3D(D_8005BB30++, vertexCount, vertexCount + 1, entry->unk2, 0);
				vertexCount += 2;
				index = entry->unk4;
				if (vertexCount == 32 || index == -5 || index == -6) {
					gSPVertex(load, K0_TO_PHYS(batchStart), vertexCount, 0);
					vertexCount = 0;
				}
			} while (index != -5 && index != -6);
			gDPPipeSync(D_8005BB30++);
		}

		D_80156EDA += D_80154088[arg0].numUints * 2;
		D_80153B88 += D_80154088[arg0].numUints;
	}
}

s16 func_800C613C_D50EC(s16 arg0, s16 arg1, s16 arg2, u16 arg3, u8 *arg4) {
#define MOTION_STATE ((EffectInterpolationState *)((u32)motion & -1U))
	s32 linkedAddress;
	EffectInterpolationState *state;
	EffectInterpolationState *motion;
	s16 linkIndex;
	s16 shapeIndex;
	s16 unitId;
	u8 colors[0xC];

	unitId = AllocateTripleEffectUnit(1, 1);
	if (unitId != -3) {
		linkIndex = effectUnits[unitId].unk4;
		linkedAddress = (s32)&effectUnits[linkIndex];
		shapeIndex = ((Unk80154318Entry *)linkedAddress)->unk4;
		effectUnits[unitId].unk2 = arg3;

		if (arg4 == NULL) {
			func_800DFA98_EEA48((s8 (*)[3])colors);
			state = (EffectInterpolationState *)(s32)&effectUnits[unitId].interpolation;
			motion = (EffectInterpolationState *)(s32)&((Unk80154318Entry *)linkedAddress)->interpolation;
			// End the cached entry lifetime to preserve secondary-payload stores.
			linkedAddress = (s32)motion;
			if (MOTION_STATE) {}
			state->bytes[6] = colors[0];
			state->bytes[7] = colors[1];
			state->bytes[8] = colors[2];
			state->bytes[9] = colors[3];
			state->bytes[10] = colors[4];
			state->bytes[11] = colors[5];
			MOTION_STATE->bytes[0] = colors[6];
			MOTION_STATE->bytes[1] = colors[7];
			MOTION_STATE->bytes[2] = colors[8];
			MOTION_STATE->bytes[3] = colors[9];
			MOTION_STATE->bytes[4] = colors[10];
			MOTION_STATE->bytes[5] = colors[11];
		} else {
			state = (EffectInterpolationState *)(s32)&effectUnits[unitId].interpolation;
			motion = (EffectInterpolationState *)(s32)&((Unk80154318Entry *)linkedAddress)->interpolation; linkedAddress = (s32)motion;
			if (MOTION_STATE) {}
			state->bytes[6] = arg4[0];
			state->bytes[7] = arg4[1];
			state->bytes[8] = arg4[2];
			state->bytes[9] = arg4[3];
			state->bytes[10] = arg4[4];
			state->bytes[11] = arg4[5];
			MOTION_STATE->bytes[0] = arg4[6];
			MOTION_STATE->bytes[1] = arg4[7];
			MOTION_STATE->bytes[2] = arg4[8];
			MOTION_STATE->bytes[3] = arg4[9];
			MOTION_STATE->bytes[4] = arg4[10];
			MOTION_STATE->bytes[5] = arg4[11];
		}

		state = (EffectInterpolationState *)(s32)&effectUnits[unitId].interpolation;
		state->position[0] = arg0;
		state->position[1] = arg1;
		state->position[2] = arg2;
		state->bytes[12] = 0;
		MOTION_STATE->bytes[6] = func_800038E0_44E0() % 16;
		MOTION_STATE->bytes[7] = 0;
		MOTION_STATE->bytes[8] = func_800038E0_44E0() % 256;
		MOTION_STATE->bytes[9] = 0xFF;
		MOTION_STATE->bytes[10] = 0xFF;

		if (arg3 < 0x4B) {
			MOTION_STATE->bytes[11] = 3;
		} else if (arg3 < 0x96) {
			MOTION_STATE->bytes[11] = 2;
		} else {
			MOTION_STATE->bytes[11] = 1;
		}

		state = (EffectInterpolationState *)(s32)&effectUnits[shapeIndex].interpolation;
		state->size = 0;

		if ((func_800038E0_44E0() % 3) == 1) {
			state->bytes[2] = func_800038E0_44E0() % 40;
		} else {
			state->bytes[2] = 0;
		}

		if ((func_800038E0_44E0() % 3) == 1) {
			state->bytes[3] = func_800038E0_44E0() % 40;
		} else {
			state->bytes[3] = 0;
		}

		if ((func_800038E0_44E0() % 3) == 1) {
			state->bytes[4] = func_800038E0_44E0() % 40;
		} else {
			state->bytes[4] = 0;
		}

		if ((func_800038E0_44E0() % 2) == 1) {
			state->bytes[5] = func_800038E0_44E0() % 7;
		} else {
			state->bytes[5] = 0;
		}

		if ((func_800038E0_44E0() % 2) == 1) {
			state->bytes[6] = func_800038E0_44E0() % 7;
		} else {
			state->bytes[6] = 0;
		}

		if ((func_800038E0_44E0() % 2) == 1) {
			state->bytes[7] = func_800038E0_44E0() % 7;
		} else {
			state->bytes[7] = 0;
		}
	}

	return unitId;
}
#undef MOTION_STATE


void func_800C6558_D5508(void) {
	s16 idx;
	EffectInterpolationState *entryBytes;
	EffectInterpolationState *linkedBytes;
	EffectInterpolationState *nextBytes;
	s16 entryUnk4;
	s16 linkedIdx;
	s16 nextIdx;
	s32 age;
	u8 steps;

	idx = D_8015420A;
	if ((idx == -5) || (idx == -6)) {
		FreeAllEffectUnits(1, 1);
		return;
	}

	if (1) {
		if (1) {
			if (1) {
				while ((idx != -5) && (idx != -6)) {
					entryBytes = &effectUnits[idx].interpolation;
					entryUnk4 = effectUnits[idx].unk4;
					linkedBytes = &effectUnits[entryUnk4].interpolation;
					linkedIdx = effectUnits[entryUnk4].unk4;

					if (effectUnits[idx].unk14 >= (0x23 / effectUnits[entryUnk4].interpolation.bytes[0xB])) {
						nextIdx = effectUnits[linkedIdx].unk4;
						FreeTripleEffectUnit(idx, 1, 1);
						idx = nextIdx;
						continue;
					}

					age = entryBytes->bytes[0xC];
					nextBytes = &effectUnits[linkedIdx].interpolation;

					if (age == 0) {
						nextBytes->size = (func_800038E0_44E0() % 11) + 0x3C;
					} else if (age == 1) {
						nextBytes->size += (func_800038E0_44E0() % 11) + 0xF;
					} else if (age < (7 / linkedBytes->bytes[0xB])) {
						nextBytes->size += ((func_800038E0_44E0() % 5) + 5) * linkedBytes->bytes[0xB];
					} else if (age < (0xF / linkedBytes->bytes[0xB])) {
						nextBytes->size += ((func_800038E0_44E0() % 4) + 4) * linkedBytes->bytes[0xB];
						linkedBytes->bytes[0xA] -= ((func_800038E0_44E0() % 7) + 7) * linkedBytes->bytes[0xB];
					} else if (age < (0x18 / linkedBytes->bytes[0xB])) {
						nextBytes->size += ((func_800038E0_44E0() % 4) + 3) * linkedBytes->bytes[0xB];
						linkedBytes->bytes[9] -= ((func_800038E0_44E0() % 5) + 3) * linkedBytes->bytes[0xB];
						if ((linkedBytes->bytes[0xB] * 0xF) < linkedBytes->bytes[0xA]) {
							linkedBytes->bytes[0xA] -= ((func_800038E0_44E0() % 7) + 7) * linkedBytes->bytes[0xB];
						}
					} else if (age < (0x1C / linkedBytes->bytes[0xB])) {
						nextBytes->size += ((func_800038E0_44E0() % 3) + 2) * linkedBytes->bytes[0xB];
						linkedBytes->bytes[9] -= ((func_800038E0_44E0() % 5) + 3) * linkedBytes->bytes[0xB];
						if ((linkedBytes->bytes[0xB] * 0x19) < linkedBytes->bytes[0xA]) {
							linkedBytes->bytes[0xA] -= ((func_800038E0_44E0() % 14) + 0xC) * linkedBytes->bytes[0xB];
						}
					} else {
						nextBytes->size += ((func_800038E0_44E0() % 2) + 2) * linkedBytes->bytes[0xB];
						if ((linkedBytes->bytes[0xB] * 0x19) < linkedBytes->bytes[0xA]) {
							linkedBytes->bytes[0xA] -= ((func_800038E0_44E0() % 14) + 0xC) * linkedBytes->bytes[0xB];
						}
						if ((linkedBytes->bytes[0xB] * 0x25) < linkedBytes->bytes[9]) {
							linkedBytes->bytes[9] -= ((func_800038E0_44E0() % 15) + 0x16) * linkedBytes->bytes[0xB];
						}
					}

					age = entryBytes->bytes[0xC];
					if (age < 3) {
						;
					} else {
						steps = (0x23 / linkedBytes->bytes[0xB]) - age;
						entryBytes->bytes[6] = entryBytes->bytes[6] - ((entryBytes->bytes[6] - linkedBytes->bytes[0]) / steps);
						entryBytes->bytes[7] = entryBytes->bytes[7] - ((entryBytes->bytes[7] - linkedBytes->bytes[1]) / steps);
						entryBytes->bytes[8] = entryBytes->bytes[8] - ((entryBytes->bytes[8] - linkedBytes->bytes[2]) / steps);
						entryBytes->bytes[9] = entryBytes->bytes[9] - ((entryBytes->bytes[9] - linkedBytes->bytes[3]) / steps);
						entryBytes->bytes[0xA] = entryBytes->bytes[0xA] - ((entryBytes->bytes[0xA] - linkedBytes->bytes[4]) / steps);
						entryBytes->bytes[0xB] = entryBytes->bytes[0xB] - ((entryBytes->bytes[0xB] - linkedBytes->bytes[5]) / steps);
					}

					nextBytes->bytes[2] += nextBytes->bytes[5];
					nextBytes->bytes[3] += nextBytes->bytes[6];
					nextBytes->bytes[4] += nextBytes->bytes[7];
					linkedBytes->bytes[6]++;
					if (linkedBytes->bytes[6] == 0x10) {
						linkedBytes->bytes[6] = 0;
					}

					entryBytes->bytes[0xC]++;
					idx = effectUnits[linkedIdx].unk4;
				}
			}
		}
	}
}

void func_800C6D80_D5D30(void) {
	/* These shared payload layouts also serve the frontend interpolation renderer. */
	s32 pad; /* Preserve the transform-vector homes. */
	FrontendInterpolatedParticleShape *shape;
	Unk80154318Entry *motionEntry;
	Unk80154318Entry *shapeEntry;
	s16 shapeIndex;
	union {
		s16 array[3];
		Unk80052B40 value;
	} scale;
	s16 motionIndex;
	Unk80052B40 spin;
	Unk80052B40 rotation;
	Unk80052B40 position;
	s8 colors[3];
	s16 shadowPosition[2];
	f32 distance;
	f32 shadowFade;
	s16 shadowRadius;
	s16 effectIndex;

	effectIndex = D_8015420A;

	gDPPipeSync(displayListCursor++);
	gDPSetCycleType(displayListCursor++, G_CYC_2CYCLE);
	gSPClearGeometryMode(displayListCursor++, G_FOG);
	gDPPipeSync(displayListCursor++);
	gSPSetGeometryMode(displayListCursor++, G_ZBUFFER);
	gSPTexture(displayListCursor++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
	gDPSetTextureFilter(displayListCursor++, G_TF_BILERP);
	gDPSetColorDither(displayListCursor++, G_CD_MAGICSQ);
	gDPSetTexturePersp(displayListCursor++, G_TP_PERSP);
	gDPSetRenderMode(displayListCursor++, G_RM_PASS, G_RM_AA_ZB_XLU_SURF2);
	gDPSetTextureLUT(displayListCursor++, G_TT_NONE);
	gDPSetTextureLOD(displayListCursor++, G_TL_TILE);
	gDPSetCombineLERP(displayListCursor++, TEXEL0, 0, PRIMITIVE, 0, TEXEL0, 0, PRIMITIVE, 0, TEXEL0, 0, ENVIRONMENT,
					COMBINED, TEXEL0, 0, ENVIRONMENT, COMBINED);
	gDPPipeSync(displayListCursor++);

	if ((effectIndex == -6) || (effectIndex == -5)) {
		return;
	}

	do {
		motionIndex = effectUnits[effectIndex].unk4;
		motionEntry = &effectUnits[motionIndex];
		shapeIndex = motionEntry->unk4;
		shapeEntry = &effectUnits[shapeIndex];
		shape = (FrontendInterpolatedParticleShape *)&shapeEntry->interpolation;

		scale.array[0] = scale.array[1] = scale.array[2] = (s16)((f32)effectUnits[effectIndex].unk2 * ((f32)(u32)shapeEntry->interpolation.size * 0.03125) * 6.0);

		if (func_800B93AC_C835C(effectUnits[effectIndex].unk8, effectUnits[effectIndex].unkC, scale.value.unk0 & 0xFFFF, (s16)(s32)(D_80047954 * 4.0f),
								(s32)(D_8004795C * 4.0f), 0x4000 - cameraViewYaw) != 0) {

			scale.value.unk0 = (s16)(s32)((f32)(((f64)(f32)shape->scale[0] / 255.0) + 1.0) * (f32)scale.value.unk0);
			scale.value.unk2 = (s16)(s32)((f32)(((f64)(f32)shape->scale[1] / 255.0) + 1.0) * (f32)scale.value.unk2);

			scale.value.unk4 = (s16)(s32)((f32)(((f64)(f32)shape->scale[2] / 255.0) + 1.0) * (f32)scale.value.unk4);

			position.unk0 = ((FrontendInterpolatedParticleState *)(s32)&effectUnits[effectIndex].interpolation)->position[0];
			position.unk2 = ((FrontendInterpolatedParticleState *)(s32)&effectUnits[effectIndex].interpolation)->position[1];
			position.unk4 = ((FrontendInterpolatedParticleState *)(s32)&effectUnits[effectIndex].interpolation)->position[2];

			distance = ((D_80153BA0.x * 4.0f) - (f32)((FrontendInterpolatedParticleState *)(s32)&effectUnits[effectIndex].interpolation)->position[0]) * ((D_80153BA0.x * 4.0f) - (f32)((FrontendInterpolatedParticleState *)(s32)&effectUnits[effectIndex].interpolation)->position[0]);
			distance += (((D_80153BA0.z * 4.0f) - (f32)((FrontendInterpolatedParticleState *)(s32)&effectUnits[effectIndex].interpolation)->position[2]) * ((D_80153BA0.z * 4.0f) - (f32)((FrontendInterpolatedParticleState *)(s32)&effectUnits[effectIndex].interpolation)->position[2]));
			distance = sqrtf(distance);

			spin.unk0 = 0;
			spin.unk2 = (((FrontendInterpolatedParticleMotion *)((u32)&motionEntry->interpolation & -1))->rotation) << 8;
			spin.unk4 = 0;
			rotation.unk0 = Atan2s(D_80153B90.z, D_80153B90.x) + 0x8000;
			rotation.unk2Unsigned = 0x8000;
			rotation.unk4 = 0x4000 - Atan2s((D_80153BA0.y * 4.0f) - (f32)((FrontendInterpolatedParticleState *)(s32)&effectUnits[effectIndex].interpolation)->position[1], distance);

			if (((FrontendInterpolatedParticleState *)(s32)&effectUnits[effectIndex].interpolation)->age < 3) {
				gDPSetPrimColor(displayListCursor++, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF);
				gDPSetEnvColor(displayListCursor++, 0xFF, 0xFF, 0xFF, 0xFF);
			} else {
				gDPSetColor(displayListCursor++, G_SETPRIMCOLOR, (_SHIFTL(((FrontendInterpolatedParticleState *)(s32)&effectUnits[effectIndex].interpolation)->primitiveB, 8, 8) | (_SHIFTL(((FrontendInterpolatedParticleState *)(s32)&effectUnits[effectIndex].interpolation)->primitiveG, 16, 8) | _SHIFTL(((FrontendInterpolatedParticleState *)(s32)&effectUnits[effectIndex].interpolation)->primitiveR, 24, 8))) | _SHIFTL(((FrontendInterpolatedParticleMotion *)((u32)&motionEntry->interpolation & -1))->alpha, 0, 8));
				gDPSetColor(displayListCursor++, G_SETENVCOLOR, (_SHIFTL(((FrontendInterpolatedParticleState *)(s32)&effectUnits[effectIndex].interpolation)->environmentB, 8, 8) | (_SHIFTL(((FrontendInterpolatedParticleState *)(s32)&effectUnits[effectIndex].interpolation)->environmentG, 16, 8) | _SHIFTL(((FrontendInterpolatedParticleState *)(s32)&effectUnits[effectIndex].interpolation)->environmentR, 24, 8))) | _SHIFTL(((FrontendInterpolatedParticleMotion *)((u32)&motionEntry->interpolation & -1))->environmentAlpha, 0, 8));
			}

			gDPSetTextureImage(displayListCursor++, G_IM_FMT_I, G_IM_SIZ_16b, 1,
						  K0_TO_PHYS(&D_50474F0[(((FrontendInterpolatedParticleMotion *)((u32)&motionEntry->interpolation & -1))->textureFrame) << 9]));
			gDPSetTile(displayListCursor++, G_IM_FMT_I, G_IM_SIZ_16b, 0, 0x0000, 4, 0,
					   G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD,
					   G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);
			gDPLoadSync(displayListCursor++);
			gDPLoadBlock(displayListCursor++, 4, 0, 0, 255, 1024);
			gDPPipeSync(displayListCursor++);
			gDPSetTile(displayListCursor++, G_IM_FMT_I, G_IM_SIZ_4b, 2, 0x0000, G_TX_RENDERTILE, 0,
					   G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD,
					   G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);
			gDPSetTileSize(displayListCursor++, G_TX_RENDERTILE, 0, 0, (31 << 2), (31 << 2));

			gDPSetTextureImage(displayListCursor++, G_IM_FMT_I, G_IM_SIZ_16b, 1,
						  K0_TO_PHYS(&D_50494F0[(((FrontendInterpolatedParticleMotion *)((u32)&motionEntry->interpolation & -1))->textureFrame) << 9]));
			gDPSetTile(displayListCursor++, G_IM_FMT_I, G_IM_SIZ_16b, 0, 0x0040, 5, 0,
					   G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD,
					   G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);
			gDPLoadSync(displayListCursor++);
			gDPLoadBlock(displayListCursor++, 5, 0, 0, 255, 1024);
			gDPPipeSync(displayListCursor++);
			gDPSetTile(displayListCursor++, G_IM_FMT_I, G_IM_SIZ_4b, 2, 0x0040, 1, 0,
					   G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD,
					   G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);
			gDPSetTileSize(displayListCursor++, 1, 0, 0, (31 << 2), (31 << 2));

			matrixCursor++;
			func_800039D0_45D0(&position, &rotation, &scale.value, matrixCursor);
			gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_PUSH | G_MTX_MUL | G_MTX_MODELVIEW);

			func_800039D0_45D0(NULL, &spin, NULL, ++matrixCursor);
			gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_PUSH | G_MTX_MUL | G_MTX_MODELVIEW);

			gSPDisplayList(displayListCursor++, D_504B640);
			gSPPopMatrix(displayListCursor++, G_MTX_MODELVIEW);
			gSPPopMatrix(displayListCursor++, G_MTX_MODELVIEW);

			D_80156EDA += 0x15;
			if (effectUnits[effectIndex].unk2 >= 0x4C) {
				colors[0] = 0x7F;
				colors[1] = 0x6B;
				colors[2] = 0x5C;
				shadowPosition[0] = ((FrontendInterpolatedParticleState *)(s32)&effectUnits[effectIndex].interpolation)->position[0];
				shadowPosition[1] = ((FrontendInterpolatedParticleState *)(s32)&effectUnits[effectIndex].interpolation)->position[2];

				shadowRadius = effectUnits[effectIndex].unk2;
				if (shadowRadius >= 0x2E) {
					shadowFade = 1.0f;
					if (shadowRadius < 0x64) {
						shadowFade = (f32)shadowRadius / 128;
						shadowRadius = (((FrontendInterpolatedParticleState *)(s32)&effectUnits[effectIndex].interpolation)->age * 5) + 0x80;
					} else {
						shadowRadius = (((FrontendInterpolatedParticleState *)(s32)&effectUnits[effectIndex].interpolation)->age * 8) + (shadowRadius >> 1) + 0x80;
					}

					shadowFade = ((f32)(0x24 - ((FrontendInterpolatedParticleState *)(s32)&effectUnits[effectIndex].interpolation)->age) / 32) * shadowFade;
					colors[0] = (s8)(u32)(colors[0] * shadowFade);
					colors[1] = (s8)(u32)(colors[1] * shadowFade);
					colors[2] = (s8)(u32)(colors[2] * shadowFade);

					func_800B2354_C1304(&shadowPosition[0], &colors[0], shadowRadius, (((FrontendInterpolatedParticleState *)(s32)&effectUnits[effectIndex].interpolation)->age * 0x12) + 0x80);
				}
			}
		}

		effectIndex = shapeEntry->unk4;
	} while ((effectIndex != -6) && (effectIndex != -5));
}

// AI - Spawn a particle/effect entry at (arg0,arg1,arg2) from source effect arg4 with random colour/velocity

// US func_800C7924_D68D4 (src: GUESS, high)
// EU func_800C7954_D7434
s16 CreateExplosionChunk(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, u16 arg5, Gfx *arg6, u8 arg7) {
	s32 parentIndex;
	ChunkEffectState *chunk;
	ChunkMotionState *motion;
	Vec3f sp40;

	s16 pad;
	s16 idx;
	s16 padLink;
	s16 linkedIdx;

	if (D_80154214 >= 0x23) {
		return -3;
	}

	if (arg4 == -3) {
		return -3;
	}

	idx = AllocateTripleEffectUnit(2, 1);
	if (idx != -3) {

		parentIndex = effectUnits[idx].unk4;
		linkedIdx = effectUnits[parentIndex].unk4;

		effectUnits[idx].unk2 = arg3 * 4;
		effectUnits[idx].unk8 = arg0;
		effectUnits[idx].unkA = arg1;
		effectUnits[idx].unkC = arg2;

		chunk = &effectUnits[idx].chunkEffect;

		chunk->color[0] = (func_800038E0_44E0() % 80) + 0x14;
		chunk->color[1] = (func_800038E0_44E0() % 80) + 0x14;
		chunk->color[2] = (func_800038E0_44E0() % 80) + 0x14;

		effectUnits[parentIndex].displayList = arg6;

		arg5 = (func_800038E0_44E0() % 6) + (arg5 / 7) - 3;

		sp40.x = (f32)((func_800038E0_44E0() % 20) - 10);
		if ((func_800038E0_44E0() % 6) + 6 >= 0) {
			sp40.y = (f32)((func_800038E0_44E0() % 6) + 6);
		} else {
			sp40.y = (f32)(-6 - (func_800038E0_44E0() % 6));
		}
		sp40.z = (f32)((func_800038E0_44E0() % 20) - 10);

		if (arg6 == (Gfx *)&D_502D390) {
			sp40.x = sp40.x / 2;
			sp40.y = sp40.y / 2;
			sp40.z = sp40.z / 2;
		}

		NormalizeOutsideVec3f(&sp40, &sp40);
		motion = (ChunkMotionState *)(s32)&effectUnits[linkedIdx].chunkMotion;

		motion->velocity[0] = (u8)((s8)((f32)(u32)arg5 * sp40.x));
		motion->velocity[1] = (s16)((f32)(u32)arg5 * sp40.y) >= 0 ?
			(s16)((f32)(u32)arg5 * sp40.y) : -(s16)((f32)(u32)arg5 * sp40.y);
		motion->velocity[2] = (u8)((s8)((f32)(u32)arg5 * sp40.z));

		motion->rotation[0] = func_800038E0_44E0() % 0xFF;
		motion->rotation[1] = func_800038E0_44E0() % 0xFF;
		motion->rotation[2] = func_800038E0_44E0() % 0xFF;
		motion->angularVelocity[0] = (func_800038E0_44E0() % 20) - 10;
		motion->angularVelocity[1] = (func_800038E0_44E0() % 20) - 10;
		motion->angularVelocity[2] = (func_800038E0_44E0() % 20) - 10;

		if (arg7 == 0) {
			chunk->flags = 0;
		} else if (arg7 == 3) {
			chunk->flags = 0x10;
		} else {
			chunk->flags = 8;
		}

		if ((u8)(func_800038E0_44E0() % 100) < 0x28 || arg7 != 0) {
			chunk->flags |= 1;
		}

		if (arg7 != 0) {
			if ((s16)arg4 != -9) {
				chunk->effectId = CreateChunkTrailEffect(arg0, arg1, arg2, idx, (s16)arg4);
				if (chunk->effectId != 0xFB) {
					chunk->flags |= 4;
				}
				chunk->timer = 0;
			}
		} else if ((func_800038E0_44E0() % 100) >= 0x29) {
			chunk->effectId = CreateChunkTrailEffect(arg0, arg1, arg2, idx, (s16)arg4);
			if (chunk->effectId != 0xFC) {
				chunk->flags |= 4;
			}
			chunk->timer = 0;
		}

		if (arg7 == 2) {
			chunk->flags |= 0x80;
		}

	}
	return idx;
}

// US func_800C7E18_D6DC8 (src: GUESS, medium)
// EU func_800C7E48_D7928
void CreateBridgeExplosionChunks(void) {
	s16 effectIdx;
	s32 randomValue2;
	s32 randomValue;
	s32 i;

	for (i = 0; i < 12; i = (i + 1) & 0xFF) {
		randomValue = func_800038E0_44E0() & 0xFFFF;
		effectIdx = CreateExplosionChunk(0x4AFC, 0x348, -0x680, (randomValue % 50) + 100, -8, 100,
			((s32 *)D_8013DD20_14CCD0)[func_800038E0_44E0() % 8], 2);
		randomValue2 = func_800038E0_44E0() & 0xFFFF;
		randomValue = func_800038E0_44E0() & 0xFFFF;
		func_800C8184_D7134((randomValue2 % 30) - 15, (randomValue % 20) - 5, (func_800038E0_44E0() % 30) - 15, effectIdx);
		randomValue2 = func_800038E0_44E0() & 0xFFFF;
		randomValue = func_800038E0_44E0() & 0xFFFF;
		func_800C820C_D71BC((randomValue2 % 20) - 10, (randomValue % 20) - 10, (func_800038E0_44E0() % 20) - 10, effectIdx);
	}
}

void func_800C80F0_D70A0(u16 arg0, u16 arg1, u16 arg2, s16 arg3) {
	s8 *p;

	if (arg3 != -3) {
		p = (s8 *)&effectUnits[effectUnits[effectUnits[arg3].unk4].unk4].unk8;
		p[3] = (s8)(arg0 >> 8);
		p[4] = (s8)(arg1 >> 8);
		p[5] = (s8)(arg2 >> 8);
	}
}

void func_800C8184_D7134(s8 arg0, s8 arg1, s8 arg2, s16 arg3) {
	s8 *p;

	if (arg3 != -3) {
		p = (s8 *)&effectUnits[effectUnits[effectUnits[arg3].unk4].unk4].unk8;
		p[0] = arg0;
		p[1] = arg1;
		p[2] = arg2;
	}
}

void func_800C820C_D71BC(s8 arg0, s8 arg1, s8 arg2, s16 arg3) {
	s8 *p;

	if (arg3 != -3) {
		p = (s8 *)&effectUnits[effectUnits[effectUnits[arg3].unk4].unk4].unk8;
		p[6] = arg0;
		p[7] = arg1;
		p[8] = arg2;
	}
}

void func_800C8294_D7244(void) {
	Unk80154318Entry *next;
	s16 effectIdx;
	s16 linkedIndex;
	ChunkEffectState *entrySub;
	s16 motionIndex;
	s16 hitY;
	s32 nextIndex;
	ChunkMotionState *motion;
	EffectColorPalette sp84;

	effectIdx = D_80154216;
	sp84 = D_8013E0FC_14D0AC;

	if ((effectIdx == -5) || (effectIdx == -6)) {
		FreeAllEffectUnits(2, 1);
		return;
	}

	while ((effectIdx != -5) && (effectIdx != -6)) {
		linkedIndex = effectUnits[effectIdx].unk4;
		motionIndex = effectUnits[linkedIndex].unk4;
		next = &effectUnits[motionIndex];

		entrySub = &effectUnits[effectIdx].chunkEffect;
		motion = &next->chunkMotion;

		effectUnits[effectIdx].unk8 += motion->velocity[0];
		effectUnits[effectIdx].unkC += motion->velocity[2];
		effectUnits[effectIdx].unkA += motion->velocity[1];

		func_80137368_146318(effectUnits[effectIdx].unk8, effectUnits[effectIdx].unkA, effectUnits[effectIdx].unkC, 0xD, effectIdx);

		hitY = (s16)(GetTerrainHeightFixed(entrySub->position[0], entrySub->position[2]) >> 8);

		if (motion->velocity[1] >= -0x13) {
			motion->velocity[1]--;
		} else {
			motion->velocity[1] = -0x14;
		}

		motion->rotation[0] += motion->angularVelocity[0];
		motion->rotation[1] += motion->angularVelocity[1];
		motion->rotation[2] += motion->angularVelocity[2];

		if ((entrySub->flags & 4) && (entrySub->timer == 0)) {
			SpawnChunkTrailParticle(entrySub->position[0], entrySub->position[1], entrySub->position[2], entrySub->effectId);
		}

		entrySub->timer++;
		if (entrySub->timer == 3U) {
			entrySub->timer = 0;
		}

		if (waterLevel >= entrySub->position[1]) {
			if (entrySub->flags & 0x10) {
				func_800DEA08_ED9B8(entrySub->position[0], (s16)waterLevel, entrySub->position[2], 0xC8, 0xA, 8, 0x28, 0xDC, 0x96, 0x96,
					0x96);
				func_801371B8_146168(0, 0x16D, entrySub->position[0], (s16)waterLevel, entrySub->position[2], -1.0f);
			}

			func_800E0E9C_EFE4C(entrySub->position[0], entrySub->position[2], (u16)(effectUnits[effectIdx].unk2 >> 2));
			FreeTripleEffectUnit(effectIdx, 2, 1);
			effectIdx = next->unk4;
			continue;
		}

		if (hitY >= entrySub->position[1]) {
			if (entrySub->flags & 1) {
				if (entrySub->flags & 0x18) {
					if (effectUnits[linkedIndex].displayList == (Gfx *)&D_502D390) {
						if ((gameState & 3) == 3) {
							if ((gameState & 3) && (currentLevel == LEVEL_SIBERIA) &&
								((func_8000726C_7E6C((u64)0xB) == 0) || (func_8000726C_7E6C((u64)0xC) != 0))) {
								CreateSpurtEffect(entrySub->position[0], (s16)(GetTerrainHeightFixed(entrySub->position[0], entrySub->position[2]) >> 8),
									entrySub->position[2], 0, 0x7F, 0, 0x28, 5, 0x19, 0xFF, 0, 0xFF, 0, 0xFF);
							} else if ((gameState & 3) == 3) {
								func_800DF9C8_EE978(entrySub->position[0], entrySub->position[1], entrySub->position[2], 0x32, 0, &sp84);
								CreateSpurtEffect(entrySub->position[0], (s16)(GetTerrainHeightFixed(entrySub->position[0], entrySub->position[2]) >> 8),
									entrySub->position[2], 0, 0x7F, 0, 0x28, 5, 0x19, 0xFF, 0xFF, 0, 0, 0xFF);
							}

							func_80137130_1460E0((s32)entrySub, 0xF4, entrySub->position[0], entrySub->position[1], entrySub->position[2]);
							func_80137130_1460E0((s32)entrySub, 0xAD, entrySub->position[0], entrySub->position[1], entrySub->position[2]);
						}
					} else {
						func_800DF038_EDFE8(entrySub->position[0], entrySub->position[1], entrySub->position[2], (u16)(effectUnits[effectIdx].unk2 / 2), 0, 0);
					}
				} else {
					func_800DF038_EDFE8(entrySub->position[0], entrySub->position[1], entrySub->position[2], (u16)(effectUnits[effectIdx].unk2 / 6), 0, 0);
				}
			}

			nextIndex = next->unk4;
			FreeTripleEffectUnit(effectIdx, 2, 1);
			effectIdx = (s16)nextIndex;
		} else {
			effectIdx = next->unk4;
		}
	}
}

void func_800C8814_D77C4(void) {
	s16 effectIdx;
	s16 nextIdx;
	Unk80154318Entry *entry;
	Unk80154318Entry *linked;
	union { s16 array[3]; Unk80052B40 value; } scale;
	Unk80052B40 rotation;
	Unk80052B40 position;
	ChunkEffectState *entryState;
	ChunkMotionState *motion;
	s32 parentIndex;
	s32 pad2[1];
	s32 pad[5];

	effectIdx = D_80154216;
	if ((effectIdx != -6) && (effectIdx != -5)) {
		do {
			entry = &effectUnits[effectIdx];
			parentIndex = entry->unk4;

			nextIdx = effectUnits[parentIndex].unk4;
			linked = &effectUnits[parentIndex];
			scale.array[2] = entry->unk2; scale.array[1] = entry->unk2; scale.array[0] = entry->unk2;
			entryState = (ChunkEffectState *)(s32)entry->payload;

			if (func_800B93AC_C835C(entry->unk8, entry->unkC, (u16)scale.value.unk0, (s16)(D_80047954 * 4.0f),
				(s32)(D_8004795C * 4.0f), 0x4000 - cameraViewYaw) != 0) {

				gDPSetPrimColor(displayListCursor++, 0, 0, (u8)((EffectParticlePayload *)entryState)->unk6, (u8)((EffectParticlePayload *)entryState)->unk7, (u8)((EffectParticlePayload *)entryState)->unk8, 0xFF);

				position.unk0 = entryState->position[0];
				position.unk2 = entryState->position[1];
				position.unk4 = entryState->position[2];

				motion = (ChunkMotionState *)(s32)effectUnits[nextIdx].payload;
				rotation.unk0 = motion->rotation[0] << 8;
				rotation.unk2 = motion->rotation[1] << 8;
				rotation.unk4 = motion->rotation[2] << 8;

				if (!(entryState->flags & 8)) {
					gDPPipeSync(displayListCursor++);
					gDPSetCycleType(displayListCursor++, G_CYC_1CYCLE);
					gDPSetTextureLUT(displayListCursor++, G_TT_NONE);
					gSPDisplayList(displayListCursor++, D_800311D0);
					gDPSetCombineMode(displayListCursor++, G_CC_PRIMITIVE, G_CC_PRIMITIVE);
					gDPSetRenderMode(displayListCursor++, G_RM_AA_ZB_OPA_SURF, G_RM_AA_ZB_OPA_SURF2);
					gSPSetGeometryMode(displayListCursor++, G_LIGHTING);
					gDPPipeSync(displayListCursor++);
				} else {
					gDPPipeSync(displayListCursor++);
					gDPSetCycleType(displayListCursor++, G_CYC_2CYCLE);
					gDPSetTextureLUT(displayListCursor++, G_TT_RGBA16);
					gDPSetRenderMode(displayListCursor++, G_RM_FOG_SHADE_A, G_RM_AA_ZB_OPA_SURF2);
					gSPSetGeometryMode(displayListCursor++, G_ZBUFFER | G_FOG | G_LIGHTING);
					gDPSetCombineMode(displayListCursor++, G_CC_SHADE, G_CC_PASS2);
					if (!(entryState->flags & 0x80)) {
						gSPClearGeometryMode(displayListCursor++, G_LIGHTING);
					} else {
						gSPSetGeometryMode(displayListCursor++, G_LIGHTING);
					}
					gDPPipeSync(displayListCursor++);
				}

				func_800039D0_45D0(&position, &rotation, &scale.value, matrixCursor);

				gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_PUSH | G_MTX_MUL | G_MTX_MODELVIEW);
				gSPDisplayList(displayListCursor++, linked->displayList);
				gSPPopMatrix(displayListCursor++, G_MTX_MODELVIEW);
			}

			effectIdx = effectUnits[nextIdx].unk4;
		} while ((effectIdx != -6) && (effectIdx != -5));
	}
}

// US func_800C8C7C_D7C2C (src: GUESS, high)
u8 CreateChunkTrailEffect(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4) {
	s16 idx;
	u8 effect;
	Unk80154318Entry *source;

	if (arg4 == -3) {
		return 0xFB;
	}

	if ((effect = AllocateDynamicEffect(3)) != 0xFB) {
		if ((idx = AllocateEffectUnit(effect, 0)) == -3) {
			FreeEffect(effect);
			effect = 0xFB;
		} else {
			if (arg4 == -8) {
				effectUnits[idx].payload[6] = 0xC8;
				effectUnits[idx].payload[7] = 0xC8;
				effectUnits[idx].payload[8] = 0xC8;
				effectUnits[idx].payload[9] = 0x64;
				effectUnits[idx].payload[10] = 0x64;
				effectUnits[idx].payload[11] = 0x64;
			} else {
				source = &effectUnits[arg4];
				effectUnits[idx].payload[6] = source->payload[6];
				effectUnits[idx].payload[7] = source->payload[7];
				effectUnits[idx].payload[8] = source->payload[8];
				effectUnits[idx].payload[9] = effectUnits[source->unk4].payload[0];
				effectUnits[idx].payload[10] = effectUnits[source->unk4].payload[1];
				effectUnits[idx].payload[11] = effectUnits[source->unk4].payload[2];
			}

			effectUnits[idx].unk8 = arg0;
			effectUnits[idx].unkA = arg1;
			effectUnits[idx].unkC = arg2;
			D_80154088[effect].unk2 = arg3;
		}
	}

	return effect;
}

// US func_800C8E10_D7DC0 (src: GUESS, high)
void SpawnChunkTrailParticle(s16 arg0, s16 arg1, s16 arg2, u8 arg3)
{
	s16 idx;
	if (D_80156ED8 == 2)
	{
		if ((func_800038E0_44E0() % 10) < 5)
		{
			return;
		}
	}
	if (arg3 >= 0x1E)
	{
		return;
	}
	if (arg3 == 0xFB)
	{
		return;
	}

	if (D_80154088[arg3].type != 3)
	{
		return;
	}
	idx = AllocateEffectUnit(arg3, 0);
	if (idx == (-3))
	{
		return;
	}
	effectUnits[idx].unk8 = arg0;
	effectUnits[idx].unkA = arg1;
	effectUnits[idx].unkC = arg2;
	effectUnits[idx].unk2 = (func_800038E0_44E0() % 15) + 0x1E;
	effectUnits[idx].unk11 = 0xFA;
	effectUnits[idx].unkE = effectUnits[D_80154088[arg3].unk6].unkE;
	effectUnits[idx].unkF = effectUnits[D_80154088[arg3].unk6].unkF;
	effectUnits[idx].unk10 = effectUnits[D_80154088[arg3].unk6].unk10;
}

// effect type 3
// US func_800C8F5C_D7F0C (src: GUESS, high)
void UpdateChunkTrailEffect(u8 arg0) {
	EffectSlot *effect;
	Unk80154318Entry *entry;
	Unk80052B40 *source;
	TrailParticleState *sub;
	u8 *baseColor;
	u8 *bytes;
	s16 index;
	s16 nextIndex;
	s8 step;

	effect = &D_80154088[arg0];
	source = &effectUnits[effect->unk2].spatialVectors[0];
	index = effect->unk6;
	entry = &effectUnits[index];
	entry->unk8 = source->unk0;
	entry->unkA = source->unk2;
	entry->unkC = source->unk4;

	baseColor = entry->spurtVisual.shadowColor;
	index = entry->unk4;
	if ((index == -5) || (index == -6)) {
		FreeAllEffectUnits(arg0, 0);
		FreeEffect(arg0);
		return;
	}

	while ((index != -5) && (index != -6)) {
		entry = &effectUnits[index];
		sub = &entry->trailParticle;
		bytes = entry->payload;

		if (effectUnits[index].unk11 < 10) {
			nextIndex = effectUnits[index].unk4;
			FreeEffectUnit(index, arg0, 0);
			if (effect->numUints == 1) {
				FreeEffectUnit(effect->unk6, arg0, 0);
				FreeEffect(arg0);
				return;
			}
			index = nextIndex;
		} else {
			step = (s8)(0x23 - sub->age);
			if (step > 0) {
				sub->color[0] -= ((s32)sub->color[0] - baseColor[0]) / step;
				sub->color[1] -= ((s32)sub->color[1] - baseColor[1]) / step;
				sub->color[2] -= ((s32)sub->color[2] - baseColor[2]) / step;
			}

			sub->position[1] += (func_800038E0_44E0() % 2) + 1;
			effectUnits[index].unk2 += (func_800038E0_44E0() % 3) + 2;
			bytes[10]++;
			bytes[9] -= 9;
			index = effectUnits[index].unk4;
		}
	}
}

void func_800C927C_D822C(u8 arg0) {
	EffectSlot *effect;
	s16 index;

	effect = &D_80154088[arg0];
	index = effect->unk6;

	gDPPipeSync(displayListCursor++);
	gDPSetCombineLERP(displayListCursor++, 0, 0, 0, SHADE, TEXEL0, 0, SHADE, 0, 0, 0, 0, SHADE, TEXEL0, 0, SHADE, 0);
	gDPPipeSync(displayListCursor++);
	gDPLoadTextureBlock_4b(displayListCursor++, K0_TO_PHYS(D_100E080), G_IM_FMT_I, 32, 32, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
	D_80153BCD = 0x20;
	D_80153BCE = 0x20;
	index = effectUnits[index].unk4;

	if ((index != -5) && (index != -6)) {
		do {
			D_80153BB8.x = (f32)effectUnits[index].unk8;
			D_80153BB8.y = (f32)effectUnits[index].unkA;
			D_80153BB8.z = (f32)effectUnits[index].unkC;
			D_80153BC4 = &effectUnits[index].unkE;
			D_80153BC8 = (f32)effectUnits[index].unk2;
			D_80153BCC = effectUnits[index].unk11;
			func_800DB350_EA300();
			index = effectUnits[index].unk4;
		} while ((index != -5) && (index != -6));
	}

	D_80156EDA_Draw += effect->numUints * 4;
}

// US (func_800C9530_D84E0)
void CreateWaterSplashEffect(s16 arg0, s16 arg1, u16 arg2, u8 arg3, u8 arg4, u8 arg5, u8 arg6) {
	s32 pad;
	s16 sp1A;
	s16 temp_a2;
	Unk80154318Entry *entry;
	EffectParticlePayload *var_v0;

	if (D_80154220 < 0x41) {
		sp1A = AllocateEffectUnit(3, 1);
		if (sp1A != -3) {
			temp_a2 = GetTerrainHeightFixed(arg0, arg1) >> 8;
			entry = &effectUnits[sp1A];
			var_v0 = (EffectParticlePayload *)&entry->unk8;
			if (waterLevel >= temp_a2) {
				var_v0->unk2 = waterLevel + 1;
				var_v0->unkC = 1;
			} else {
				var_v0->unk2 = temp_a2;
				var_v0->unkC = 0;
			}
			var_v0->unk0 = arg0;
			var_v0->unk4 = arg1;
			var_v0->unkA = arg6;
			effectUnits[sp1A].unk2 = arg2;
			var_v0->unk6 = arg3;
			var_v0->unk7 = arg4;
			var_v0->unk8 = arg5;
			var_v0->unk9 = 0;
			var_v0->unkB = (s32)arg2 / 2;
			if (var_v0->unkB == 0) {
				var_v0->unkB = 1;
			}
		}
	}
}

void func_800C9668_D8618(void) {
	s16 var_s0;
	s16 temp_s1;
	u8 *p;

	var_s0 = D_80154222;
	if (var_s0 == -5 || var_s0 == -6) {
		FreeAllEffectUnits(3, 1);
		return;
	}
	while (var_s0 != -5 && var_s0 != -6) {
		p = (u8 *)&effectUnits[var_s0].unk8;
		if (p[10] < 9) {
			temp_s1 = effectUnits[var_s0].unk4;
			FreeEffectUnit(var_s0, 3, 1);
			var_s0 = temp_s1;
		} else {
			if (p[9] < 4) {
				effectUnits[var_s0].unk2 += p[11];
			}
			p[9] += 1;
			p[10] -= 7;
			var_s0 = effectUnits[var_s0].unk4;
		}
	}
}

// DrawNonZBufferedEffects?
void func_800C978C_D873C(void) {
#define WATER_SPLASH_PIPE_WORD ((u32)G_RDPPIPESYNC << 24)
#define WATER_SPLASH_STATE(index) ((WaterSplashState *)(s32)(s64)(s32)&effectUnits[(index)].waterSplash)
	s16 unitId;
	s16 height2;
	s16 height3;
	s16 height4;
	Unk80052B40 corner1;
	u8 toggle;
	Unk80052B40 corner2;
	Unk80052B40 corner3;
	Unk80052B40 corner4;
	Gfx *gfx;

	unitId = D_80154222;
	if (1) {}

	/* Keep the setup and cleanup pipe-sync word in the same saved register. */
	if ((unitId ^ (s32)WATER_SPLASH_PIPE_WORD) == (s32)WATER_SPLASH_PIPE_WORD) {}
	{
		gfx = displayListCursor++;
		gfx->words.w0 = WATER_SPLASH_PIPE_WORD;
		gfx->words.w1 = 0;
	}
	gSPClearGeometryMode(displayListCursor++, -1);
	gSPSetGeometryMode(displayListCursor++, G_SHADE);
	gDPSetCycleType(displayListCursor++, G_CYC_1CYCLE);
	gSPTexture(displayListCursor++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
	gDPSetTextureFilter(displayListCursor++, G_TF_BILERP);
	gDPSetColorDither(displayListCursor++, G_CD_MAGICSQ);
	gDPSetTexturePersp(displayListCursor++, G_TP_PERSP);
	gDPSetTextureLUT(displayListCursor++, G_TT_NONE);
	gDPSetCombineLERP(displayListCursor++, 0, 0, 0, SHADE, TEXEL0, 0, SHADE, 0, 0, 0, 0, SHADE, TEXEL0, 0, SHADE, 0);
	/* Load the 32-by-32 intensity texture, reusing the tile packet cursor. */
	{
		gDPSetTextureImage(displayListCursor++, G_IM_FMT_I, G_IM_SIZ_16b, 1, K0_TO_PHYS(D_100E080));
		gDPSetTile(displayListCursor++, G_IM_FMT_I, G_IM_SIZ_16b, 0, 0, G_TX_LOADTILE, 0,
			G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);
		gDPLoadSync(displayListCursor++);
		gDPLoadBlock(displayListCursor++, G_TX_LOADTILE, 0, 0, ((32 * 32 + 3) >> 2) - 1, CALC_DXT_4b(32));
		gDPPipeSync(displayListCursor++);
		gDPSetTile(gfx = displayListCursor++, G_IM_FMT_I, G_IM_SIZ_4b, (((32 >> 1) + 7) >> 3), 0, G_TX_RENDERTILE, 0,
			G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);
		gDPSetTileSize(gfx = displayListCursor++, G_TX_RENDERTILE, 0, 0, 31 << G_TEXTURE_IMAGE_FRAC, 31 << G_TEXTURE_IMAGE_FRAC);
	}
	{ gfx = displayListCursor++; gfx->words.w0 = WATER_SPLASH_PIPE_WORD; gfx->words.w1 = 0; }
	if (((s16)(unitId ^ 0) ^ (s32)WATER_SPLASH_PIPE_WORD) == (s32)WATER_SPLASH_PIPE_WORD) {}

	toggle = 0;

	if ((D_80156ED9 != 2) && (unitId != -6) && (unitId != -5)) {
		do {
			WaterSplashState *splash = (WaterSplashState *)(s32)(s64)(s32)&effectUnits[unitId].waterSplash;

			/* Keep IDO's loop region boundary. */
			if (1) {}

			if (((D_80156ED9 == 1) && (toggle == 0)) || (D_80156ED9 == 0)) {
				if ((func_800703B0_7F360(WATER_SPLASH_STATE(unitId)->position[0], WATER_SPLASH_STATE(unitId)->position[2]) != 0) &&
					(func_800B93AC_C835C(splash->position[0], splash->position[2],
						(u16)(((u16)effectUnits[unitId].unk2) ^ 0),
						(s16)(D_80047954 * 4.0f), (s32)(D_8004795C * 4.0f), 0x4000 - cameraViewYaw) != 0)) {
					if (splash->onWater == 1) {
						{ gfx = displayListCursor++; gfx->words.w0 = WATER_SPLASH_PIPE_WORD; gfx->words.w1 = 0; }
						gSPSetGeometryMode(displayListCursor++, G_ZBUFFER);
						gDPSetRenderMode(displayListCursor++, G_RM_ZB_XLU_SURF, G_RM_ZB_XLU_SURF2);
						gDPPipeSync(displayListCursor++);
					} else {
						gDPPipeSync(displayListCursor++);
						gSPClearGeometryMode(displayListCursor++, G_ZBUFFER);
						gDPSetRenderMode(displayListCursor++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
						gDPPipeSync(displayListCursor++);
						/* Keep the pipe-sync word live across this branch. */
						if (splash->onWater == WATER_SPLASH_PIPE_WORD) {}
					}

					/* Keep these corner coordinates in their original stack homes. */
					if (&corner3) {}
					if (&corner4) {}
					{
						s32 posX, negX, negZ;

						corner1.unk0 = WATER_SPLASH_STATE(unitId)->position[0] + effectUnits[unitId].unk2;
						posX = effectUnits[unitId].unk2 + WATER_SPLASH_STATE(unitId)->position[0];
						corner1.unk4 = WATER_SPLASH_STATE(unitId)->position[2] + effectUnits[unitId].unk2;
						corner2.unk0 = WATER_SPLASH_STATE(unitId)->position[0] - effectUnits[unitId].unk2;
						negX = WATER_SPLASH_STATE(unitId)->position[0] - effectUnits[unitId].unk2;
						corner2.unk4 = effectUnits[unitId].unk2 + WATER_SPLASH_STATE(unitId)->position[2];
						negZ = WATER_SPLASH_STATE(unitId)->position[2] - effectUnits[unitId].unk2;
						corner3.unk0 = negX;
						corner3.unk4 = negZ;
						corner4.unk0 = posX;
						corner4.unk4 = negZ;
					}

					if (splash->onWater == 1) {
						corner1.unk2 = waterLevel;
						height2 = waterLevel;
						height3 = waterLevel;
						height4 = waterLevel;
					} else {
						corner1.unk2 = (GetTerrainHeightFixed(corner1.unk0, corner1.unk4) >> 8) + 1;
						height2 = (GetTerrainHeightFixed(corner2.unk0, corner2.unk4) >> 8) + 1;
						height3 = (GetTerrainHeightFixed(corner3.unk0, corner3.unk4) >> 8) + 1;
						height4 = (GetTerrainHeightFixed(corner4.unk0, corner4.unk4) >> 8) + 1;
					}

					CacheCreateLines(vertexCursor, 5 * sizeof(Vtx)); /* all five written in full */
					vertexCursor->v.ob[0] = (f32)corner1.unk0;
					vertexCursor->v.ob[1] = (f32)corner1.unk2;
					vertexCursor->v.ob[2] = (f32)corner1.unk4;
					vertexCursor->v.flag = 0;
					vertexCursor->v.tc[0] = 0;
					vertexCursor->v.tc[1] = 0;
					vertexCursor->v.cn[0] = splash->color[0];
					vertexCursor->v.cn[1] = splash->color[1];
					vertexCursor->v.cn[2] = splash->color[2];
					vertexCursor->v.cn[3] = splash->opacity;
					vertexCursor++;

					vertexCursor->v.ob[0] = (f32)corner2.unk0;
					vertexCursor->v.ob[1] = (f32)height2;
					vertexCursor->v.ob[2] = (f32)corner2.unk4;
					vertexCursor->v.flag = 0;
					vertexCursor->v.tc[0] = 0x800;
					vertexCursor->v.tc[1] = 0;
					vertexCursor->v.cn[0] = splash->color[0];
					vertexCursor->v.cn[1] = splash->color[1];
					vertexCursor->v.cn[2] = splash->color[2];
					vertexCursor->v.cn[3] = splash->opacity;
					vertexCursor++;

					vertexCursor->v.ob[0] = (f32)corner3.unk0;
					vertexCursor->v.ob[1] = (f32)height3;
					vertexCursor->v.ob[2] = (f32)corner3.unk4;
					vertexCursor->v.flag = 0;
					vertexCursor->v.tc[0] = 0x800;
					vertexCursor->v.tc[1] = 0x800;
					vertexCursor->v.cn[0] = splash->color[0];
					vertexCursor->v.cn[1] = splash->color[1];
					vertexCursor->v.cn[2] = splash->color[2];
					vertexCursor->v.cn[3] = splash->opacity;
					vertexCursor++;

					vertexCursor->v.ob[0] = (f32)corner4.unk0;
					vertexCursor->v.ob[1] = (f32)height4;
					vertexCursor->v.ob[2] = (f32)corner4.unk4;
					vertexCursor->v.flag = 0;
					vertexCursor->v.tc[0] = 0;
					vertexCursor->v.tc[1] = 0x800;
					vertexCursor->v.cn[0] = splash->color[0];
					vertexCursor->v.cn[1] = splash->color[1];
					vertexCursor->v.cn[2] = splash->color[2];
					vertexCursor->v.cn[3] = splash->opacity;
					vertexCursor++;

					vertexCursor->v.ob[0] = (f32)splash->position[0];
					vertexCursor->v.ob[1] = (f32)splash->position[1];
					vertexCursor->v.ob[2] = (f32)splash->position[2];
					vertexCursor->v.flag = 0;
					vertexCursor->v.tc[0] = 0x400;
					vertexCursor->v.tc[1] = 0x400;
					vertexCursor->v.cn[0] = splash->color[0];
					vertexCursor->v.cn[1] = splash->color[1];
					vertexCursor->v.cn[2] = splash->color[2];
					vertexCursor->v.cn[3] = splash->opacity;
					vertexCursor++;

					gSPVertex(displayListCursor++, K0_TO_PHYS(vertexCursor - 5), 5, 0);
					gSP1Quadrangle(displayListCursor++, 0, 1, 4, 3, 0);
					gSP2Triangles(displayListCursor++, 2, 4, 1, 0, 4, 2, 3, 0);

					D_80156EDA += 5;
				}
			}

			toggle = 1 - toggle;
			unitId = effectUnits[unitId].unk4;
		} while ((unitId != -6) && (unitId != -5));
	}

	{ gfx = displayListCursor++; gfx->words.w0 = WATER_SPLASH_PIPE_WORD; gfx->words.w1 = 0; }
	gDPSetCycleType(displayListCursor++, G_CYC_2CYCLE);
	gSPSetGeometryMode(displayListCursor++, G_FOG);
	gDPPipeSync(displayListCursor++);
}
#undef WATER_SPLASH_STATE
#undef WATER_SPLASH_PIPE_WORD

// spawn random water particle?
void func_800CA1B0_D9160(u8 arg0) {
	u8 effect;
	s16 originalIndex;
	s16 newUnitIdx;
	s16 parentIdx;
	union {
		s32 value;
		SpurtEmitterState *parent;
	} cache;
	union {
		Unk80052B40 *effectUnit;
		SpurtEmitterState *parent;
	} pointers;
	Vec3f sp44;
	Vec3f sp38;

	effect = arg0;
	originalIndex = D_80154088[effect].unk6;
	pointers.effectUnit = &effectUnits[originalIndex].positionVector;
	parentIdx = effectUnits[originalIndex].unk4;

	cache.value = D_80156ED8;
	if (cache.value == 1) {
		cache.value = func_800038E0_44E0();
		if ((cache.value % 9) < 3) {
			return;
		}
		cache.value = D_80156ED8;
	}

	if (cache.value == 1) {
		cache.value = func_800038E0_44E0();
		if ((cache.value % 10) <= 0) {
			return;
		}
	}

	newUnitIdx = AllocateEffectUnit(effect, 0);
	if (newUnitIdx != -3) {
		Unk80154318Entry *newUnit;

		cache.parent = (SpurtEmitterState *)(s32)effectUnits[parentIdx].payload;
		newUnit = &effectUnits[newUnitIdx];
		newUnit->unk8 = pointers.effectUnit->unk0;
		newUnit->unkA = pointers.effectUnit->unk2;
		newUnit->unkC = pointers.effectUnit->unk4;

		pointers.parent = cache.parent;
		newUnit->unk11 = pointers.parent->alpha;
		cache.value = func_800038E0_44E0();
		newUnit->unk2 = effectUnits[originalIndex].unk2 + (cache.value % (effectUnits[originalIndex].unk2 * 2));

		sp44.x = pointers.parent->velocity[0];
		sp44.y = pointers.parent->velocity[1];
		sp44.z = pointers.parent->velocity[2];
		NormalizeOutsideVec3f(&sp44, &sp44);

		cache.value = func_800038E0_44E0();
		sp38.x = (f32)((f64)(f32)(cache.value % pointers.parent->kind) / 255.0);
		cache.value = func_800038E0_44E0();
		if ((cache.value % 0x15) < 0xA) {
			sp38.x = 0.0f - sp38.x;
		}
		sp38.x += sp44.x;

		cache.value = func_800038E0_44E0();
		sp38.y = (f32)((f64)(f32)(cache.value % pointers.parent->kind) / 255.0);
		cache.value = func_800038E0_44E0();
		if ((cache.value % 0x15) < 0xA) {
			sp38.y = 0.0f - sp38.y;
		}
		sp38.y += sp44.y;

		cache.value = func_800038E0_44E0();
		sp38.z = (f32)((f64)(f32)(cache.value % pointers.parent->kind) / 255.0);
		cache.value = func_800038E0_44E0();
		if ((cache.value % 0x15) < 0xA) {
			sp38.z = 0.0f - sp38.z;
		}
		sp38.z += sp44.z;

		NormalizeOutsideVec3f(&sp38, &sp38);

		((JetStreamParticleState *)(s32)effectUnits[newUnitIdx].payload)->velocity[0] = (s8)((f32)(pointers.parent->size / 4) * sp38.x);
		((JetStreamParticleState *)(s32)effectUnits[newUnitIdx].payload)->velocity[1] = (s8)((f32)(pointers.parent->size / 4) * sp38.y);
		((JetStreamParticleState *)(s32)effectUnits[newUnitIdx].payload)->velocity[2] = (s8)((f32)(pointers.parent->size / 4) * sp38.z);
	}
}


// spurt/blood droplet visual effect
// US func_800CA5EC_D959C (src: GUESS, high)
// EU func_800CA61C_DA0FC
u8 CreateSpurtEffect(s16 arg0, s16 arg1, s16 arg2, s8 arg3, s8 arg4, s8 arg5, u8 arg6, u16 arg7, u8 arg8,
						u8 arg9, u8 arg10, u8 arg11, u8 arg12, u8 arg13) {
	s32 padding[6];
	s16 unused;
	u8 effect;
	s16 unitIdx;
	s16 linkedIdx;
	s16 value;
	Unk80154318Entry *unit;
	SpurtVisualState *unitBytes;
	Unk80154318Entry *linked;
	SpurtEmitterState *linkedSubBytes;

	if (D_80156ED9 == 2) {
		return 0xFB;
	}

	if (func_800B93AC_C835C(arg0, arg2, 0x200, (s16) (D_80047954 * 4.0f), (s32) (D_8004795C * 4.0f), 0x4000 - cameraViewYaw) == 0) {
		return 0xFB;
	}

	effect = AllocateDynamicEffect(4);
	if (effect != 0xFB) {
		unitIdx = AllocateDoubleEffectUnit(effect, 0);
		if (unitIdx == -3) {
			FreeEffect(effect);
			return 0xFB;
		}

		unit = &effectUnits[unitIdx];
		linkedIdx = unit->unk4;
		D_80154088[effect].unk1 = D_80154088[effect].unk1;
		unit->unk2 = arg7;
		unit->unk8 = arg0;
		unit->unkA = arg1;
		unit->unkC = arg2;

		linked = &effectUnits[linkedIdx];
		linked->spurtEmitter.velocity[0] = arg3;
		linked->spurtEmitter.velocity[1] = arg4;
		linked->spurtEmitter.velocity[2] = arg5;
		linked->spurtEmitter.size = arg6;
		linked->spurtEmitter.kind = arg9;
		linkedSubBytes = &linked->spurtEmitter;

		unit->unkE = arg10;
		unit->unk14 = 0;
		unit->unkF = arg11;
		unit->unk10 = arg12;

		unitBytes = &unit->spurtVisual;

		value = (s16) (arg10 - 0x78);
		if (value < 0) {
			value = 0;
		}
		unitBytes->shadowColor[0] = value;

		value = (s16) (arg11 - 0x78);
		if (value < 0) {
			value = 0;
		}
		unitBytes->shadowColor[1] = value;

		value = (s16) (arg12 - 0x78);
		if (value < 0) {
			value = 0;
		}
		unitBytes->shadowColor[2] = value;

		linkedSubBytes->alpha = arg13;

		if (arg8 >= 0x97) {
			arg8 = 0x96;
		} else if (arg8 == 0) {
			arg8 = 1;
		}
		linkedSubBytes->intensity = arg8;
		linkedSubBytes->age = 0;
	}

	return effect;
}

// effect type 4 - update water spray particles?
// US func_800CA848_D97F8 (src: GUESS, high)
void UpdateSpurtEffect(u8 arg0) {
	s16 currentUnitId;
	s16 nextUnitId;
	s16 rootIndex;
	s16 leaderIndex;
	EffectSlot *effect;
	Unk80154318Entry *root;
	Unk80154318Entry *leader;
	SpurtEmitterState *leaderBytes;
	EffectInterpolationState *rootBytes;
	Unk80154318Entry *current;
	JetStreamParticleState *currentBytes;
	u8 count;
	u8 i;

	effect = &D_80154088[arg0];
	rootIndex = effect->unk6;
	root = &effectUnits[rootIndex];
	leaderIndex = root->unk4;
	leader = &effectUnits[leaderIndex];
	leaderBytes = (SpurtEmitterState *)&leader->unk8;
	rootBytes = (EffectInterpolationState *)&root->unk8;
	currentUnitId = leader->unk4;
	if (currentUnitId != -5 && currentUnitId != -6) {
		if (1) {
			do {
				current = &effectUnits[currentUnitId];
				currentBytes = (JetStreamParticleState *)&current->unk8;
				if (waterLevel >= currentBytes->position[1]) { // if particle reaches current water height
					func_800DEF2C_EDEDC(currentBytes->position[0], (s16)(waterLevel + 3), currentBytes->position[2], 0x32, 1);
					CreateWaterSplashEffect(currentBytes->position[0], currentBytes->position[2], (u16)current->unk2, rootBytes->bytes[6],
						rootBytes->bytes[7], rootBytes->bytes[8], currentBytes->opacity);
					if (effect->numUints < 4 && leaderBytes->intensity == 0) {
						FreeAllEffectUnits(arg0, 0);
						FreeEffect(arg0);
						return;
					}
					nextUnitId = effectUnits[currentUnitId].unk4;
					FreeEffectUnit(currentUnitId, arg0, 0);
					currentUnitId = nextUnitId;
				} else {
					currentBytes->position[0] += currentBytes->velocity[0];
					currentBytes->position[2] += currentBytes->velocity[2];
					currentBytes->position[1] += currentBytes->velocity[1];
					if (currentBytes->velocity[1] >= -0x13) {
						currentBytes->velocity[1] = currentBytes->velocity[1] - 1;
					} else {
						currentBytes->velocity[1] = -0x14;
					}
					if ((s16)(GetTerrainHeightFixed(currentBytes->position[0], currentBytes->position[2]) >> 8) >= currentBytes->position[1]) {
						if (rootBytes->bytes[0xC] == 0) {
							CreateWaterSplashEffect(currentBytes->position[0], currentBytes->position[2], effectUnits[currentUnitId].unk2, rootBytes->bytes[6],
								rootBytes->bytes[7], rootBytes->bytes[8], currentBytes->opacity);
						}
						if (effect->numUints < 4 && leaderBytes->intensity == 0) {
							FreeAllEffectUnits(arg0, 0);
							FreeEffect(arg0);
							return;
						}
						nextUnitId = effectUnits[currentUnitId].unk4;
						FreeEffectUnit(currentUnitId, arg0, 0);
						currentUnitId = nextUnitId;
					} else {
						currentUnitId = effectUnits[currentUnitId].unk4;
					}
				}
			} while (currentUnitId != -5 && currentUnitId != -6);
		}
	}
	if ((u16)leaderBytes->age > 0) {
		leaderBytes->age = (u16)leaderBytes->age - 1;
		return;
	}
	count = (func_800038E0_44E0() % 3) + 2;
	for (i = 0; i < count; i++) {
		if (leaderBytes->intensity > 0) {
			func_800CA1B0_D9160(arg0);
			leaderBytes->intensity -= 1;
		}
	}
	rootBytes = (EffectInterpolationState *)&root->unk8;
	if (effect->numUints < 3) {
		FreeAllEffectUnits(arg0, 0);
		FreeEffect(arg0);
		return;
	}
	func_80137368_146318(rootBytes->position[0], rootBytes->position[1], rootBytes->position[2], 6, arg0);
}

// Render the emitter's particles with primitive and environment tinting.
void func_800CABC8_D9B78(u8 arg0) {
	f32 x;
	f32 z;
	f32 leftX;
	f32 leftY;
	f32 leftZ;
	f32 rightX;
	f32 rightY;
	f32 rightZ;
	f32 y;
	s16 index;
	s16 rootIndex;
	s16 leaderIndex;
	Unk80154318Entry *leader;
	Unk80154318Entry *emitter;
	rootIndex = D_80154088[arg0].unk6;
	emitter = &effectUnits[rootIndex];
	leaderIndex = emitter->unk4;
	leader = &effectUnits[leaderIndex];
	index = leader->unk4;
	if ((u16)leader->spurtEmitter.age <= 0 && D_80156EDA < 0x28B && D_80156ED9 != 2) {
		gDPPipeSync(displayListCursor++);
		gDPSetCombineLERP(displayListCursor++, PRIMITIVE, ENVIRONMENT, TEXEL0, ENVIRONMENT, PRIMITIVE, 0, TEXEL0, 0, PRIMITIVE, ENVIRONMENT, TEXEL0, ENVIRONMENT, PRIMITIVE, 0, TEXEL0, 0);
		gDPLoadTextureBlock(displayListCursor++, K0_TO_PHYS(D_100D700), G_IM_FMT_IA, G_IM_SIZ_8b, 16, 16, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
		gDPPipeSync(displayListCursor++);

		if (index != -6 && index != -5) {
			EffectEmitterColorState *colors = (EffectEmitterColorState *)emitter->payload;

			do {
				Unk80154318Entry *child;

				child = &effectUnits[index];
				gDPSetPrimColor(displayListCursor++, 0, 0, colors->primitive.r, colors->primitive.g, colors->primitive.b, child->unk11);
				gDPSetEnvColor(displayListCursor++, colors->environment.r, colors->environment.g, colors->environment.b, child->unk11);
				gDPPipeSync(displayListCursor++);

				x = effectUnits[index].unk8;
				y = effectUnits[index].unkA;
				z = effectUnits[index].unkC;
				leftX = effectUnits[index].unk2 * D_80153AB8.up.x;
				leftY = effectUnits[index].unk2 * D_80153AB8.up.y;
				leftZ = effectUnits[index].unk2 * D_80153AB8.up.z;
				rightX = effectUnits[index].unk2 * D_80153AB8.right.x;
				rightY = effectUnits[index].unk2 * D_80153AB8.right.y;
				rightZ = effectUnits[index].unk2 * D_80153AB8.right.z;

				CacheCreateLines(vertexCursor, 4 * sizeof(Vtx)); /* all four written in full */
				vertexCursor->v.ob[0] = (x + leftX); vertexCursor->v.ob[1] = (y + leftY); vertexCursor->v.ob[2] = (z + leftZ);
				vertexCursor->v.flag = 0;
				vertexCursor->v.tc[0] = 0;
				vertexCursor->v.tc[1] = 0;
				vertexCursor->v.cn[0] = 0;
				vertexCursor->v.cn[1] = 0;
				vertexCursor->v.cn[2] = 0;
				vertexCursor->v.cn[3] = 0;
				vertexCursor++;

				vertexCursor->v.ob[0] = (x + rightX);
				vertexCursor->v.ob[1] = (y + rightY);
				vertexCursor->v.ob[2] = (z + rightZ);
				vertexCursor->v.flag = 0;
				vertexCursor->v.tc[0] = 0x400;
				vertexCursor->v.tc[1] = 0;
				vertexCursor->v.cn[0] = 0;
				vertexCursor->v.cn[1] = 0;
				vertexCursor->v.cn[2] = 0;
				vertexCursor->v.cn[3] = 0;
				vertexCursor++;

				vertexCursor->v.ob[0] = (x - leftX);
				vertexCursor->v.ob[1] = (y - leftY);
				vertexCursor->v.ob[2] = (z - leftZ);
				vertexCursor->v.flag = 0;
				vertexCursor->v.tc[0] = 0x400;
				vertexCursor->v.tc[1] = 0x400;
				vertexCursor->v.cn[0] = 0;
				vertexCursor->v.cn[1] = 0;
				vertexCursor->v.cn[2] = 0;
				vertexCursor->v.cn[3] = 0;
				vertexCursor++;

				vertexCursor->v.ob[0] = (x - rightX);
				vertexCursor->v.ob[1] = (y - rightY);
				vertexCursor->v.ob[2] = (z - rightZ);
				vertexCursor->v.flag = 0;
				vertexCursor->v.tc[0] = 0;
				vertexCursor->v.tc[1] = 0x400;
				vertexCursor->v.cn[0] = 0;
				vertexCursor->v.cn[1] = 0;
				vertexCursor->v.cn[2] = 0;
				vertexCursor->v.cn[3] = 0;
				vertexCursor++;

				gSPVertex(displayListCursor++, K0_TO_PHYS(&vertexCursor[-4]), 4, 0);
				gSP2Triangles(displayListCursor++, 0, 1, 3, 0, 3, 1, 2, 0);
				D_80156EDA += 4;
				gDPPipeSync(displayListCursor++);
				index = effectUnits[index].unk4;
			} while (index != -6 && index != -5);
		}
	}
}

s16 func_800CB19C_DA14C(s16 arg0, s16 arg1, s16 arg2, u8 arg3) {
	s16 temp_v0;
	Unk80154318Entry *entry;

	temp_v0 = AllocateEffectUnit(4, 1);
	if (temp_v0 != -3) {
		entry = &effectUnits[temp_v0];
		*(u8 *)&entry->unkE = 0xFF;
		*((u8 *)&entry->unkE + 1) = 0xFF;
		*(u8 *)&entry->unk10 = 0xFF;
		*((u8 *)&entry->unk10 + 1) = 0xFF;
		*(u8 *)&entry->unk12 = 0;
		entry->unk14 = 0;
		entry->unk8 = arg0;
		entry->unkA = arg1;
		entry->unkC = arg2;
		*((u8 *)&entry->unk12 + 1) = arg3;
	}
	return temp_v0;
}

// Update bubble effect?
// US func_800CB23C_DA1EC (src: GUESS, high)
void UpdateBubbleEffect(s16 arg0, s16 arg1, s16 arg2, u8 arg3, s16 arg4, s32 arg5) {
	u8 *base;

	if (arg4 != -3 && arg4 < 0x190) {
		if (effectUnits[arg4].unk0 & 1) {
			effectUnits[arg4].unk8 = arg0;
			effectUnits[arg4].unkA = arg1;
			effectUnits[arg4].unkC = arg2;
			base = (u8 *)&effectUnits[arg4].unk8;
			base[6] = (func_800038E0_44E0() % 60) + 0xC3;
			base[7] = (func_800038E0_44E0() % 60) + 0xC3;
			base[8] = (func_800038E0_44E0() % 60) + 0xC3;

			if (arg3 == 0) {
				arg3 = 1;
			}
			effectUnits[arg4].unk2 = arg3;

			if (base[0xB] == 0x10 || (base[0xB] >= 0x15 && base[0xB] < 0x1B)) {
				effectUnits[arg4].unk2 = effectUnits[arg4].unk2 * 2;
				*(s16 *)(base + 2) = *(s16 *)(base + 2) + 5;
			}
			base[9] = (arg3 * 4) - 1;
			base[0xC] = arg5;
			return;
		}
	}
}

void func_800CB394_DA344(void) {
	s16 var_s1;
	u8 *base;

	var_s1 = D_8015422E;
	if (var_s1 == -5 || var_s1 == -6) {
		FreeAllEffectUnits(4, 1);
		return;
	}

	while (var_s1 != -5 && var_s1 != -6) {
		base = (u8 *)&effectUnits[var_s1].unk8;
		base[6] = (func_800038E0_44E0() % 50) + 0xCD;
		base[7] = (func_800038E0_44E0() % 50) + 0xCD;
		base[8] = 0xFF;
		base[0xA] = base[0xA] + 1;
		if (base[0xA] >= 5) {
			base[0xA] = 0;
		}
		var_s1 = effectUnits[var_s1].unk4;
	}
}

// Render animated bubbles, their ground shadows, and palette-based overlays.
void func_800CB4F8_DA4A8(void) {
	s16 unitId;
	Unk80154318Entry *entry;
	BubbleParticleState *bubble;

	if (D_80156EDA >= 0x28B) {
		return;
	}

	if (D_80156ED9 == 2) {
		return;
	}

	D_80153BCD = 0x20;
	unitId = D_8015422E;
	D_80153BCE = 0x20;
	if (unitId == -5) {
		return;
	}

	if (unitId == -6) {
		return;
	}

	while (1) {
		entry = &effectUnits[unitId];
		bubble = (BubbleParticleState *)entry->payload;
		if ((((volatile Unk80154318Entry *)&effectUnits[unitId])->unk14 == 0) || (((u32)D_80052A8C % (entry->unk14 * 2)) >= entry->unk14)) {
			if (func_800B93AC_C835C(
					bubble->x * 4,
					bubble->z * 4,
					(u16)entry->unk2,
					D_80047954 * 4.0f,
					D_8004795C * 4.0f,
					0x4000 - cameraViewYaw
				) != 0) {
				gDPPipeSync(displayListCursor++);
				gDPSetCombineLERP(displayListCursor++, 0, 0, 0, SHADE, TEXEL0, 0, SHADE, 0, 0, 0, 0, SHADE, TEXEL0, 0, SHADE, 0);
				gDPPipeSync(displayListCursor++);
				gDPLoadTextureBlock_4b(displayListCursor++, K0_TO_PHYS(D_100DA00), G_IM_FMT_I, 32, 32, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
				gDPPipeSync(displayListCursor++);

				D_80153BB8.x = bubble->x * 4;
				D_80153BB8.y = (GetTerrainHeightFixed(bubble->x * 4, bubble->z * 4) >> 8) + 2;
				D_80153BB8.z = bubble->z * 4;
				D_80153BC4 = &D_80153B84;
				D_80153BC8 = entry->unk2 >> 2;
				D_80153BCC = 0x69;
				func_800DAFCC_E9F7C();

				gDPLoadTextureBlock_4b(displayListCursor++, K0_TO_PHYS(&D_100BF00[bubble->frame << 9]), G_IM_FMT_I, 32, 32, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
				gDPPipeSync(displayListCursor++);

				D_80153BB8.x = bubble->x * 4;
				D_80153BB8.y = (bubble->y + (bubble->height / 50)) * 4;
				D_80153BB8.z = bubble->z * 4;
				gDPSetPrimColor(displayListCursor++, 0, 0, 0xFF, 0, 0, 0);
				D_80153BC4 = &bubble->color[0];
				D_80153BC8 = (f32)entry->unk2 * 0.6;
				D_80153BCC = 0xFF;
				func_800DB350_EA300();

				gDPPipeSync(displayListCursor++);
				gDPSetCombineMode(displayListCursor++, G_CC_DECALRGBA, G_CC_DECALRGBA);
				gDPPipeSync(displayListCursor++);
				gDPSetTextureLUT(displayListCursor++, G_TT_RGBA16);
				gDPSetTextureImage(displayListCursor++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, D_1010880);
				gDPTileSync(displayListCursor++);
				gDPSetTile(displayListCursor++, G_IM_FMT_RGBA, G_IM_SIZ_4b, 0, 0x0100, G_TX_LOADTILE, 0,
						   G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOLOD,
						   G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOLOD);
				gDPLoadSync(displayListCursor++);
				gDPLoadTLUTCmd(displayListCursor++, G_TX_LOADTILE, 255);
				gDPPipeSync(displayListCursor++);
				gDPLoadTextureBlock(displayListCursor++, K0_TO_PHYS(D_8013DC80_14CC30[bubble->kind]), G_IM_FMT_CI, G_IM_SIZ_8b, 32, 32, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
				gDPPipeSync(displayListCursor++);

				D_80153BB8.x = bubble->x * 4;
				D_80153BB8.y = (bubble->y + (bubble->height / 50)) * 4;
				D_80153BB8.z = bubble->z * 4;
				D_80153BC4 = &D_80153B84;
				D_80153BC8 = (f32)entry->unk2 * 0.5;
				func_800DB350_EA300();

				gDPPipeSync(displayListCursor++);
				gDPSetTextureLUT(displayListCursor++, G_TT_NONE);
				D_80156EDA += 0xC;
			}
		}

		unitId = effectUnits[unitId].unk4;
		if (unitId == -5) {
			break;
		}

		if (unitId == -6) {
			break;
		}
	}
}

void func_800CBD1C_DACCC(s16 arg0) {
	Unk80154318Entry *entry;

	if (arg0 < 0x190 && arg0 != -3) {
		entry = &effectUnits[arg0];
		CreateDirectionalSparksEffect(
			(s16)(entry->unk8 * 4),
			(s16)((entry->unkA * 4) + 0xF),
			(s16)(entry->unkC * 4),
			0, 0x7F, 0, 0x41, 0xFE, 0x19, 0xF, 0, 0, 0
		);
		FreeEffectUnit(arg0, 4, 1);
	}

}

// US (func_800CBDE0_DAD90)
void CreateAlienTransporterBeamEffect(s16 arg0, s16 arg1, s16 arg2, s16 arg3, u8 arg4, u8 arg5, u8 arg6, u8 arg7) {
	s16 temp_v0;
	Unk80154318Entry *entry;

	temp_v0 = AllocateEffectUnit(5, 1);
	if (temp_v0 != -3) {
		entry = &effectUnits[temp_v0];
		*((u8 *)&entry->unk10 + 1) = 0;
		*(u8 *)&entry->unk12 = 0;
		entry->unk14 = arg7;
		entry->unk2 = arg0;
		entry->unk8 = arg1;
		entry->unkA = arg2;
		entry->unkC = arg3;
		*(u8 *)&entry->unkE = D_8013DF80_14CF30.r;
		*((u8 *)&entry->unkE + 1) = D_8013DF80_14CF30.g;
		*(u8 *)&entry->unk10 = D_8013DF80_14CF30.b;
		if (arg7 == 0) {
			*((u8 *)&entry->unk12 + 1) = 0;
			return;
		}
		*((u8 *)&entry->unk12 + 1) = 0x18;
	}
}

void func_800CBE98_DAE48(void) {
	s16 unitId;
	s16 nextUnitId;
	Unk80154318Entry *entry;
	u8 *base;
	s32 shouldDelete;
	s32 deletedThisIter;
	s8 dir;

	unitId = D_8015423A;
	shouldDelete = 0;
	if (unitId == -5 || unitId == -6) {
		FreeAllEffectUnits(5, 1);
		return;
	}

	while (unitId != -5 && unitId != -6) {
		deletedThisIter = 0;
		entry = &effectUnits[unitId];
		base = (u8 *)&entry->unk8;

		if (entry->unk14 == 0) {
			dir = 1;
			*(s8 *)&base[0xB] = *(s8 *)&base[0xB] + 1;
			if (*(s8 *)&base[0xB] >= 0x18) {
				shouldDelete = 1;
			}
		} else {
			dir = -1;
			*(s8 *)&base[0xB] = *(s8 *)&base[0xB] - 1;
			if (*(s8 *)&base[0xB] <= 0) {
				shouldDelete = 1;
			}
		}

		if (shouldDelete != 0) {
			nextUnitId = entry->unk4;
			FreeEffectUnit(unitId, 5, 1);
			unitId = nextUnitId;
			deletedThisIter = 1;
		}

		if (*(s8 *)&base[0xB] < 6) {
			base[9] += dir * 0x28;
		} else if (*(s8 *)&base[0xB] < 0xC) {
			base[0xA] += dir * 0x28;
		} else if (*(s8 *)&base[0xB] < 0x12) {
			base[9] -= dir * 0x28;
		} else {
			base[0xA] -= dir * 0x28;
		}

		if (deletedThisIter == 0) {
			unitId = effectUnits[unitId].unk4;
		}
	}
}

// Render an animated vertical strip and emit its ground ring.
void func_800CC090_DB040(void) {
	f32 scale;
	f32 leftY;
	f32 leftX;
	f32 leftZ;
	f32 rightX;
	f32 rightZ;
	f32 rightY;
	s32 magnitude;
	Vec2_S16 groundPosition;
	s16 index = D_8015423A;

	gDPPipeSync(displayListCursor++);
	gDPSetCombineLERP(displayListCursor++, 0, 0, 0, SHADE, TEXEL0, 0, SHADE, 0, 0, 0, 0, SHADE, TEXEL0, 0, SHADE, 0);
	gDPLoadTextureBlock_4b(displayListCursor++, K0_TO_PHYS(D_100BCF0), G_IM_FMT_I, 32, 1, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);

	if (index != -5 && index != -6) {
		while (1) {
			EffectStripState *strip;

			gDPPipeSync(displayListCursor++);
			strip = (EffectStripState *)effectUnits[index].payload;

			if (strip->phase < 0x14) {
				if (effectUnits[index].unk2 >= 0) {
					magnitude = effectUnits[index].unk2;
				} else {
					magnitude = -effectUnits[index].unk2;
				}

				scale = magnitude * (strip->phase / 20.0f) * 1.6666666f;
			} else {
				if (effectUnits[index].unk2 >= 0) {
					magnitude = effectUnits[index].unk2;
				} else {
					magnitude = -effectUnits[index].unk2;
				}
				scale = magnitude - (((strip->phase - 0x14) / 25.0f) * 2.5f);
			}

			leftX = scale * D_80153AB8.up.x;
			leftY = scale * D_80153AB8.up.y;
			leftZ = scale * D_80153AB8.up.z;
			rightX = scale * D_80153AB8.right.x;
			rightY = scale * D_80153AB8.right.y;
			rightZ = scale * D_80153AB8.right.z;

			vertexCursor->v.ob[0] = (strip->x + leftX);
			vertexCursor->v.ob[1] = (strip->y + leftY + 10000.0f);
			vertexCursor->v.ob[2] = (strip->z + leftZ);
			vertexCursor->v.flag = 0;
			vertexCursor->v.tc[0] = 0;
			vertexCursor->v.tc[1] = 0;
			vertexCursor->v.cn[0] = strip->color[0];
			vertexCursor->v.cn[1] = strip->color[1];
			vertexCursor->v.cn[2] = strip->color[2];
			vertexCursor->v.cn[3] = strip->topAlpha;
			vertexCursor++;

			vertexCursor->v.ob[0] = (strip->x + rightX);
			vertexCursor->v.ob[1] = (strip->y + leftY + 10000.0f);
			vertexCursor->v.ob[2] = (strip->z + rightZ);
			vertexCursor->v.flag = 0;
			vertexCursor->v.tc[0] = 0x800;
			vertexCursor->v.tc[1] = 0;
			vertexCursor->v.cn[0] = strip->color[0];
			vertexCursor->v.cn[1] = strip->color[1];
			vertexCursor->v.cn[2] = strip->color[2];
			vertexCursor->v.cn[3] = strip->topAlpha;
			vertexCursor++;

			vertexCursor->v.ob[0] = (strip->x - leftX);
			vertexCursor->v.ob[1] = ((effectUnits[index].unk2 >> 1) + (strip->y - leftY));
			vertexCursor->v.ob[2] = (strip->z - leftZ);
			vertexCursor->v.flag = 0;
			vertexCursor->v.tc[0] = 0x800;
			vertexCursor->v.tc[1] = 0x40;
			vertexCursor->v.cn[0] = strip->color[0];
			vertexCursor->v.cn[1] = strip->color[1];
			vertexCursor->v.cn[2] = strip->color[2];
			vertexCursor->v.cn[3] = strip->bottomAlpha;
			vertexCursor++;

			vertexCursor->v.ob[0] = (strip->x - rightX);
			vertexCursor->v.ob[1] = ((effectUnits[index].unk2 >> 1) + (strip->y - rightY));
			vertexCursor->v.ob[2] = (strip->z - rightZ);
			vertexCursor->v.flag = 0;
			vertexCursor->v.tc[0] = 0;
			vertexCursor->v.tc[1] = 0x40;
			vertexCursor->v.cn[0] = strip->color[0];
			vertexCursor->v.cn[1] = strip->color[1];
			vertexCursor->v.cn[2] = strip->color[2];
			vertexCursor->v.cn[3] = strip->bottomAlpha;
			vertexCursor++;

			gSPVertex(displayListCursor++, K0_TO_PHYS(&vertexCursor[-4]), 4, 0);
			gSP2Triangles(displayListCursor++, 0, 1, 3, 0, 3, 1, 2, 0);

			groundPosition.x = strip->x;
			groundPosition.z = strip->z;
			if (strip->phase == 5) {
				CreateLandRingEffect(&groundPosition, 30, 500, 255, &D_8013DF80_14CF30.r, 80, 20, 0);
			}

			index = effectUnits[index].unk4;
			if (index == -5 || index == -6) {
				break;
			}
		}
	}

	D_80156EDA += D_80154238 * 4;
}

// US (func_800CC7B0_DB760)
s32 CreateWaterDropletsEffect(s16 arg0, s16 arg1, s32 arg2, s16 arg3, s16 arg4, s16 arg5) {
	struct { s16 pad; s8 value; } zVelocity;
	s32 randomSize;
	s16 unitId;
	s8 xVelocity;
	u16 randomAlpha;
	u16 randomYVelocity;

	unitId = AllocateEffectUnit(6, 1);
	if (unitId != -3) {
		effectUnits[unitId].unk2 = arg0;
		((EffectSparkState *)(s32)effectUnits[unitId].payload)->x = (func_800038E0_44E0() % arg1) + arg3 - (arg1 / 2);
		((EffectSparkState *)(s32)effectUnits[unitId].payload)->y = (func_800038E0_44E0() % arg1) + arg4 - (arg1 / 2);
		((EffectSparkState *)(s32)effectUnits[unitId].payload)->z = (func_800038E0_44E0() % arg1) + arg5 - (arg1 / 2);
		((EffectSparkState *)(s32)effectUnits[unitId].payload)->r = 0xFF;
		((EffectSparkState *)(s32)effectUnits[unitId].payload)->g = 0xFF;
		((EffectSparkState *)(s32)effectUnits[unitId].payload)->b = 0xFF;
		((EffectSparkState *)(s32)effectUnits[unitId].payload)->width = arg1;
		((EffectSparkState *)(s32)effectUnits[unitId].payload)->phase = func_800038E0_44E0() % 8;
		((EffectSparkState *)(s32)effectUnits[unitId].payload)->lifetime = ((u8 *)&arg2)[3];
		xVelocity = (func_800038E0_44E0() % 0x46) + 0x37;
		zVelocity.value = (func_800038E0_44E0() % 0x46) + 0x37;
		if ((func_800038E0_44E0() % 0x14) < 0xA) {
			xVelocity = -xVelocity;
		}
		if ((func_800038E0_44E0() % 0x14) < 0xA) {
			zVelocity.value = -zVelocity.value;
		}
		randomYVelocity = func_800038E0_44E0();
		randomAlpha = func_800038E0_44E0();
		randomSize = func_800038E0_44E0();
		CreateDirectionalSparksEffect(arg3, arg4, arg5, xVelocity, (randomYVelocity % 60) + 0x41, zVelocity.value, 0x14, (randomAlpha % 60) + 0x46,
			(randomSize % 4) + 4, 4, 0xC8, 0xC8, 0xFF);
	}
	return unitId;
}

void func_800CCB60_DBB10(void) {
	s16 unitId;
	s16 nextUnitId;
	EffectSparkState *sub;
	u8 alpha;

	unitId = D_80154246;
	if ((unitId == -5) || (unitId == -6)) {
		FreeAllEffectUnits(6, 1);
		return;
	}

	alpha = 0xFF;

	if ((unitId != -5) && (unitId != -6)) {
		do {
			--effectUnits[unitId].unk15;

			if (effectUnits[unitId].unk15 == 0) {
				nextUnitId = effectUnits[unitId].unk4;
				FreeEffectUnit(unitId, 6, 1);
				unitId = nextUnitId;
			} else {
				sub = (EffectSparkState *)&effectUnits[unitId].unk8;
				if (1) {
					if (1) {
						if (1) {
							if (1) {
								if ((sub->width & 0x80) == 1) {
									sub->x += D_80156EE4.unk0;
									sub->y += D_80156EE4.unk2;
									sub->z += D_80156EE4.unk4;
								}

							}
						}
					}
				}
				sub->r = (func_800038E0_44E0() % 85) + 0xAA;
				sub->g = (func_800038E0_44E0() % 85) + 0xAA;
				sub->b = alpha;
				sub->phase++;
				if (sub->phase >= 8) {
					sub->phase = 0;
				}

				unitId = effectUnits[unitId].unk4;
			}
		} while ((unitId != -5) && (unitId != -6));
	}
}

// Render animated sparks.
void func_800CCD54_DBD04(void) {
	Vec3f dir;
	s16 index;
	EffectSparkState *spark;

	D_80153BCD = 0x10;
	D_80153BCE = 0x10;
	index = D_80154246;

	gDPPipeSync(displayListCursor++);
	gDPSetCombineLERP(displayListCursor++, 0, 0, 0, SHADE, TEXEL0, 0, SHADE, 0, 0, 0, 0, SHADE, TEXEL0, 0, SHADE, 0);
	if ((index != -5) && (index != -6)) {
		do {
			spark = (EffectSparkState *)effectUnits[index].payload;

			gDPPipeSync(displayListCursor++);
			gDPLoadTextureBlock_4b(displayListCursor++, K0_TO_PHYS(&D_100E880[spark->phase << 7]), G_IM_FMT_I, 16, 16, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
			gDPPipeSync(displayListCursor++);

			dir.x = (D_80153BA0.x * 4.0f) - spark->x;
			dir.y = (D_80153BA0.y * 4.0f) - spark->y;
			dir.z = (D_80153BA0.z * 4.0f) - spark->z;
			NormalizeOutsideVec3f(&dir, &dir);

			D_80153BB8.x = spark->x + (dir.x * spark->width);
			D_80153BB8.y = spark->y + (dir.y * spark->width);
			D_80153BB8.z = spark->z + (dir.z * spark->width);
			D_80153BCC = 0xFF;
			D_80153BC8 = effectUnits[index].unk2;
			D_80153BC4 = &spark->r;
			func_800DB350_EA300();

			index = effectUnits[index].unk4;
		} while ((index != -5) && (index != -6));
	}

	D_80156EDA += D_80154244 * 4;
}

// Create a jet-stream particle from the emitter.
void func_800CD0B0_DC060(u8 arg0) {
	s16 prevUnitId;
	Unk80154318Entry *base;
	s16 unitId;
	s32 result;
	s32 random;
	JetStreamParticleState *sub;
	EffectParticlePayload *prevSub;

	prevUnitId = D_80154088[arg0].unk6;
	result = AllocateEffectUnit(arg0, 0);
	unitId = result;
	if (result != -3) {
		random = func_800038E0_44E0();
		base = (Unk80154318Entry *)(s32)effectUnits;
		sub = (JetStreamParticleState *)(s32)base[unitId].payload;
		effectUnits[unitId].unk2 = (random % 40) + 0x14;
		sub->color[0] = 0xFF;
		sub->color[1] = 0xFF;
		sub->color[2] = 0xFF;
		sub->opacity = 0xFF;

		prevSub = (EffectParticlePayload *)(s32)effectUnits[prevUnitId].payload;
		sub->position[0] = prevSub->unk0;
		sub->position[1] = prevSub->unk2;
		sub->position[2] = prevSub->unk4;
		sub->velocity[0] = (func_800038E0_44E0() % 6) + prevSub->unk6 - 3;
		sub->velocity[1] = (func_800038E0_44E0() % 6) + prevSub->unk7 - 3;
		sub->velocity[2] = (func_800038E0_44E0() % 6) + prevSub->unk8 - 3;
		sub->bounced = 0;
	}
}

// Alpha 1 building takeoff/landing steam/smoke jet effect, some enemy visual effects
// US func_800CD1F8_DC1A8 (src: GUESS, high)
// EU func_800CD228_DCD08
u8 CreateJetStreamEffect(s16 arg0, s16 arg1, s16 arg2, s8 arg3, s8 arg4, s8 arg5) {
	Unk80154318Entry *entry;
	s32 temp_v0;
	u8 sp1F;

	sp1F = AllocateDynamicEffect(5);
	if (sp1F != 0xFB) {
		D_80154088[sp1F].unk1 |= 1;
		temp_v0 = AllocateEffectUnit(sp1F, 0);
		if (temp_v0 == -3) {
			FreeEffect(sp1F);
			return 0xFB;
		}
		entry = &effectUnits[temp_v0];
		entry->unk8 = arg0;
		entry->unkA = arg1;
		entry->unkC = arg2;
		entry->unkE = arg3;
		entry->unkF = arg4;
		entry->unk10 = arg5;
		entry->unk11 = 1;
		entry->unk12 = 0; // not a flame jet (see CreateFlameJetEffect)
	}
	return sp1F;
}

// Update jet stream effect?
// US func_800CD2E8_DC298 (src: GUESS, high)
void UpdateJetStreamEffect(s16 arg0, s16 arg1, s16 arg2, u8 arg3) {
	Unk80154318Entry *temp_v0;
	s16 temp_v1;

	if (arg3 != 0xFB) {
		if (D_80154088[arg3].type != 0xFA) {
			temp_v1 = D_80154088[arg3].unk6;
			temp_v0 = &effectUnits[temp_v1];
			temp_v0->unkA = arg1;
			temp_v0->unkC = arg2;
			temp_v0->unk8 = arg0;
			return;
		}
	}
}

// US func_800CD390_DC340 (src: GUESS, medium)
// EU func_800CD3C0_DCEA0
void StopJetStreamEffect(u8 arg0) {
	if (arg0 < 0x1E) {
		if (D_80154088[arg0].type == 5) {
			if (D_80154088[arg0].numUints < 2) {
				FreeAllEffectUnits(arg0, 0);
				FreeEffect(arg0);
				return;
			}
			effectUnits[D_80154088[arg0].unk6].unk11 = 0;
		}
	}
}

// ---- Flame jet: a jet stream effect (type 5) whose emitter is marked as a flamethrower stream ----
// The emitter unit's spare unk12 halfword holds the marker. Flame particles start small and yellow,
// travel faster, cool to orange and red, rise a little and expand as they fade. With the weapon crystal upgrade
// (ModIsFlamethrowerUpgraded) they start orange and cool to red.

#define JET_STREAM_FLAME_MARKER 0x464C
#define JET_STREAM_BLOOD_MARKER 0x424C // a blood jet (see CreateBloodJetEffect)

static u8 SubtractClampedU8(u8 value, s32 amount) {
	if (value <= amount) {
		return 0;
	}
	return value - amount;
}

static s8 ClampS8(s32 value) {
	if (value > 0x7F) {
		return 0x7F;
	}
	if (value < -0x80) {
		return -0x80;
	}
	return value;
}

// Create one flame particle at the emitter. halfStep places it half a frame of travel ahead,
// so two particles a frame leave no gaps near the nozzle.
static void CreateFlameJetParticle(u8 arg0, s32 halfStep) {
	s16 emitterId;
	s16 unitId;
	s32 i;
	Unk80154318Entry *emitter;
	JetStreamParticleState *sub;
	s8 emitterVelocity[3];

	emitterId = D_80154088[arg0].unk6;
	unitId = AllocateEffectUnit(arg0, 0);
	if (unitId == -3) {
		return;
	}
	emitter = &effectUnits[emitterId];
	sub = &effectUnits[unitId].jetStreamParticle;
	emitterVelocity[0] = (s8)emitter->unkE;
	emitterVelocity[1] = (s8)emitter->unkF;
	emitterVelocity[2] = (s8)emitter->unk10;

	effectUnits[unitId].unk2 = (func_800038E0_44E0() % 10) + 10;
	sub->color[0] = 0xFF;
	if (ModIsFlamethrowerUpgraded()) {
		sub->color[1] = 0x88;
		sub->color[2] = 0x18;
	} else {
		sub->color[1] = 0xEB;
		sub->color[2] = 0x8C;
	}
	sub->opacity = 0xFF;
	sub->bounced = 0;
	sub->position[0] = emitter->unk8;
	sub->position[1] = emitter->unkA;
	sub->position[2] = emitter->unkC;
	for (i = 0; i < 3; i++) {
		sub->velocity[i] = ClampS8(emitterVelocity[i] + (func_800038E0_44E0() % 5) - 2);
		if (halfStep) {
			sub->position[i] += sub->velocity[i] / 2;
		}
	}
}

static void UpdateFlameJetParticle(Unk80154318Entry *entry) {
	JetStreamParticleState *sub;
	s16 ground;

	sub = &entry->jetStreamParticle;
	// Opacity falls by at most 12 a frame, so it can't wrap past the < 0xD free test.
	if (sub->bounced == 0) {
		sub->opacity -= (func_800038E0_44E0() % 4) + 8;
		entry->unk2 += (func_800038E0_44E0() % 3) + 4;
	} else {
		sub->opacity -= (func_800038E0_44E0() % 3) + 10;
		entry->unk2 += (func_800038E0_44E0() % 4) + 6;
	}

	sub->position[0] += sub->velocity[0];
	sub->position[1] += sub->velocity[1];
	sub->position[2] += sub->velocity[2];

	// Cool from yellow through orange to a dull red (or from orange to red, when upgraded).
	sub->color[0] = SubtractClampedU8(sub->color[0], 2);
	sub->color[1] = SubtractClampedU8(sub->color[1], 9);
	sub->color[2] = SubtractClampedU8(sub->color[2], 12);

	// Hot gas rises.
	if (((func_800038E0_44E0() % 4) == 0) && (sub->velocity[1] < 0x60)) {
		sub->velocity[1]++;
	}

	ground = GetTerrainHeightFixed(sub->position[0], sub->position[2]) >> 8;
	if (sub->position[1] < ground) {
		sub->position[1] = ground;
		if (sub->bounced == 0) {
			// Splash along the ground.
			sub->bounced = 1;
			sub->velocity[1] = 0;
			sub->velocity[0] = ClampS8(sub->velocity[0] + (func_800038E0_44E0() % 20) - 10);
			sub->velocity[2] = ClampS8(sub->velocity[2] + (func_800038E0_44E0() % 20) - 10);
		}
	}
}

// ---- Blood jet: the Blood Brain's stream of bright purple blood, which works like a flame jet ----
// Blood falls, splashes on the ground and only lives about 15 frames. It stops by itself: UpdateFlameJetEffect has to be
// called every frame to keep it going, so nothing is left running if the alien dies.
static void CreateBloodJetParticle(u8 arg0, s32 halfStep) {
	s16 unitId;
	s32 i;
	Unk80154318Entry *emitter;
	JetStreamParticleState *sub;
	s8 emitterVelocity[3];

	unitId = AllocateEffectUnit(arg0, 0);
	if (unitId == -3) {
		return;
	}
	emitter = &effectUnits[D_80154088[arg0].unk6];
	sub = &effectUnits[unitId].jetStreamParticle;
	emitterVelocity[0] = (s8)emitter->unkE;
	emitterVelocity[1] = (s8)emitter->unkF;
	emitterVelocity[2] = (s8)emitter->unk10;

	effectUnits[unitId].unk2 = (func_800038E0_44E0() % 14) + 16;
	sub->color[0] = 0xB0 + (func_800038E0_44E0() % 0x40);
	sub->color[1] = 0x20;
	sub->color[2] = 0xFF;
	sub->opacity = 0xFF;
	sub->bounced = 0;
	sub->position[0] = emitter->unk8;
	sub->position[1] = emitter->unkA;
	sub->position[2] = emitter->unkC;
	for (i = 0; i < 3; i++) {
		sub->velocity[i] = ClampS8(emitterVelocity[i] + (func_800038E0_44E0() % 7) - 3);
		if (halfStep) {
			sub->position[i] += sub->velocity[i] / 2;
		}
	}
}

static void UpdateBloodJetParticle(Unk80154318Entry *entry) {
	JetStreamParticleState *sub;
	s16 ground;

	sub = &entry->jetStreamParticle;
	sub->opacity = SubtractClampedU8(sub->opacity, 16);
	entry->unk2 += 1;
	sub->position[0] += sub->velocity[0];
	sub->position[1] += sub->velocity[1];
	sub->position[2] += sub->velocity[2];
	sub->velocity[1] = ClampS8(sub->velocity[1] - 1);

	ground = GetTerrainHeightFixed(sub->position[0], sub->position[2]) >> 8;
	if (ground < waterLevel) {
		ground = waterLevel;
	}
	if (sub->position[1] < ground) {
		if ((func_800038E0_44E0() % 4) == 0) {
			CreateWaterSplashEffect(sub->position[0], sub->position[2], 14, sub->color[0], sub->color[1], sub->color[2], 0xFF);
		}
		sub->opacity = 0; // freed on the next update
	}
}

// Start a flame stream at (x, y, z) moving (vx, vy, vz) units a frame. Returns the effect, or 0xFB.
u8 CreateFlameJetEffect(s16 x, s16 y, s16 z, s8 vx, s8 vy, s8 vz) {
	u8 effect;

	effect = CreateJetStreamEffect(x, y, z, vx, vy, vz);
	if (effect != 0xFB) {
		effectUnits[D_80154088[effect].unk6].unk12 = JET_STREAM_FLAME_MARKER;
	}
	return effect;
}

// The same for a blood jet
u8 CreateBloodJetEffect(s16 x, s16 y, s16 z, s8 vx, s8 vy, s8 vz) {
	u8 effect;

	effect = CreateJetStreamEffect(x, y, z, vx, vy, vz);
	if (effect != 0xFB) {
		effectUnits[D_80154088[effect].unk6].unk12 = JET_STREAM_BLOOD_MARKER;
	}
	return effect;
}

static s32 IsJetEffectOfKind(u8 effect, s16 marker) {
	Unk80154318Entry *emitter;

	if ((effect >= 0x1E) || (D_80154088[effect].type != 5)) {
		return FALSE;
	}
	emitter = &effectUnits[D_80154088[effect].unk6];
	return (emitter->unk0 & 1) && (emitter->unk12 == marker);
}

// Whether effect is still a live flame stream (it frees itself once stopped and its particles die).
s32 IsFlameJetEffect(u8 effect) {
	return IsJetEffectOfKind(effect, JET_STREAM_FLAME_MARKER);
}

s32 IsBloodJetEffect(u8 effect) {
	return IsJetEffectOfKind(effect, JET_STREAM_BLOOD_MARKER);
}

s32 IsFlameJetEmitting(u8 effect) {
	return IsFlameJetEffect(effect) && (effectUnits[D_80154088[effect].unk6].unk11 == 1);
}

// Move the nozzle of a flame or blood jet, aim it and (re)start emitting.
void UpdateFlameJetEffect(u8 effect, s16 x, s16 y, s16 z, s8 vx, s8 vy, s8 vz) {
	Unk80154318Entry *emitter;

	if (!IsFlameJetEffect(effect) && !IsBloodJetEffect(effect)) {
		return;
	}
	emitter = &effectUnits[D_80154088[effect].unk6];
	emitter->unk8 = x;
	emitter->unkA = y;
	emitter->unkC = z;
	emitter->unkE = vx;
	emitter->unkF = vy;
	emitter->unk10 = vz;
	emitter->unk11 = 1;
}

// Whether any particle of a flame or blood jet overlaps the sphere at (x, y, z).
s32 FlameJetTouchesSphere(u8 effect, s16 x, s16 y, s16 z, s32 radius) {
	s16 index;
	s32 dx;
	s32 dy;
	s32 dz;
	s32 reach;
	JetStreamParticleState *sub;

	if (!IsFlameJetEffect(effect) && !IsBloodJetEffect(effect)) {
		return FALSE;
	}
	index = effectUnits[D_80154088[effect].unk6].unk4;
	while ((index != -5) && (index != -6)) {
		sub = &effectUnits[index].jetStreamParticle;
		// The billboard spans +-size, but the puff texture fades out well before its edge.
		reach = radius + (effectUnits[index].unk2 >> 1);
		dx = sub->position[0] - x;
		dy = sub->position[1] - y;
		dz = sub->position[2] - z;
		if ((dx < reach) && (dx > -reach) && (dy < reach) && (dy > -reach) && (dz < reach) && (dz > -reach)) {
			if ((dx * dx) + (dy * dy) + (dz * dz) < (reach * reach)) {
				return TRUE;
			}
		}
		index = effectUnits[index].unk4;
	}
	return FALSE;
}

// effect type 5
void func_800CD42C_DC3DC(u8 arg0) {
	EffectSlot *effect;
	Unk80154318Entry *entry;
	JetStreamParticleState *sub;
	s16 index;
	s16 nextIndex;
	s16 temp;
	s32 isFlame;
	s32 isBlood;

	effect = &D_80154088[arg0];
	index = effect->unk6;
	isFlame = (effectUnits[index].unk12 == JET_STREAM_FLAME_MARKER);
	isBlood = (effectUnits[index].unk12 == JET_STREAM_BLOOD_MARKER);
	index = effectUnits[index].unk4;

	if (((index == -5) || (index == -6)) && (effectUnits[effect->unk6].unk11 == 0)) {
		FreeAllEffectUnits(arg0, 0);
		FreeEffect(arg0);
		return;
	}

	if ((index != -5) && (index != -6)) {
		if (1) {
			do {
				entry = &effectUnits[index];
				sub = (JetStreamParticleState *)&entry->unk8;
				if (entry->unk11 < 0xD) {
					if ((effect->numUints < 3) && (effectUnits[effect->unk6].unk11 == 0)) {
						FreeAllEffectUnits(arg0, 0);
						FreeEffect(arg0);
						return;
					}

					nextIndex = effectUnits[index].unk4;
					FreeEffectUnit(index, arg0, 0);
					index = nextIndex;
				} else if (isFlame) {
					UpdateFlameJetParticle(entry);
					index = effectUnits[index].unk4;
				} else if (isBlood) {
					UpdateBloodJetParticle(entry);
					index = effectUnits[index].unk4;
				} else {
					if (sub->bounced == 0) {
						sub->opacity = sub->opacity - (func_800038E0_44E0() % 4) - 4;
						effectUnits[index].unk2 = (func_800038E0_44E0() % 3) + effectUnits[index].unk2 + 3;
					} else {
						sub->opacity = sub->opacity - (func_800038E0_44E0() % 6) - 6;
						effectUnits[index].unk2 = (func_800038E0_44E0() % 6) + effectUnits[index].unk2 + 6;
					}

					sub->position[0] += sub->velocity[0];
					sub->position[1] += sub->velocity[1];
					sub->position[2] += sub->velocity[2];
					sub->color[0] -= 4;
					sub->color[1] -= 4;
					sub->color[2] -= 4;

					temp = GetTerrainHeightFixed(sub->position[0], sub->position[2]) >> 8;
					if (sub->position[1] < temp) {
						sub->position[1] = temp;
						if (sub->bounced == 0) {
							sub->bounced = 1;
							sub->velocity[0] += (func_800038E0_44E0() % 20) - 10;
							sub->velocity[2] += (func_800038E0_44E0() % 20) - 10;
						}
					}

					index = effectUnits[index].unk4;
				}

			} while ((index != -5) && (index != -6));
		}
	}

	if (effectUnits[effect->unk6].unk11 == 1) {
		if (isFlame) {
			CreateFlameJetParticle(arg0, 0);
			CreateFlameJetParticle(arg0, 1);
		} else if (isBlood) {
			CreateBloodJetParticle(arg0, 0);
			CreateBloodJetParticle(arg0, 1);
			effectUnits[effect->unk6].unk11 = 0; // until the next UpdateFlameJetEffect
		} else {
			func_800CD0B0_DC060(arg0);
		}
	}
}

void func_800CD7FC_DC7AC(u8 arg0) {
	s16 index;

	index = D_80154088[arg0].unk6;
	index = effectUnits[index].unk4;

	gDPPipeSync(displayListCursor++);
	gDPSetCombineLERP(displayListCursor++, 0, 0, 0, SHADE, TEXEL0, 0, SHADE, 0, 0, 0, 0, SHADE, TEXEL0, 0, SHADE, 0);
	gDPPipeSync(displayListCursor++);
	gDPLoadTextureBlock_4b(displayListCursor++, K0_TO_PHYS(D_100E080), G_IM_FMT_I, 32, 32, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
	D_80153BCD = 0x20;
	D_80153BCE = 0x20;

	while ((index != -5) && (index != -6)) {
		D_80153BB8.x = (f32)effectUnits[index].unk8;
		D_80153BB8.y = (f32)effectUnits[index].unkA;
		D_80153BB8.z = (f32)effectUnits[index].unkC;
		D_80153BC4 = &effectUnits[index].unkE;
		D_80153BC8 = (f32)effectUnits[index].unk2;
		D_80153BCC = effectUnits[index].unk11;
		func_800DB350_EA300();
		D_80156EDA += 4;
		index = effectUnits[index].unk4;
	}
}

// US (func_800CDA98_DCA48)
void CreateTntBurningWickAndExplosionEffect(s16 arg0, s16 arg1, s16 arg2, s16 arg3) {
	s16 temp_v0;
	Unk80154318Entry *entry;

	temp_v0 = AllocateEffectUnit(9, 1);
	if (temp_v0 != -3) {
		entry = &effectUnits[temp_v0];
		entry->unk8 = arg0;
		entry->unkA = arg1;
		entry->unkC = arg2;
		*((u8 *)&entry->unk10 + 1) = 0;
		*(s16*)&entry->unkE = arg3;
		*(u8 *)&entry->unk10 = AllocateGenericFlatEffect(arg0, (s16)(arg1 + 0x12), arg2, 8, 0x19);
	}
}

s16 func_800CDB40_DCAF0(s16 arg0, s16 arg1, s16 arg2) {
	Unk80154318Entry *entry;
	s16 index;

	index = AllocateEffectUnit(9, 1);
	if (index != -3) {
		entry = &effectUnits[index];
		entry->unk8 = arg0;
		entry->unkA = arg1;
		entry->unkC = arg2;
		*(s16*)&entry->unkE = 0;
		*((u8 *)&entry->unk10 + 1) = 1;
		*(u8 *)&entry->unk10 = AllocateGenericFlatEffect(arg0, (s16)(arg1 - 0x1E), arg2, 8, 0x19);
	}

	return index;
}

void func_800CDBF4_DCBA4(void)
{
	s16 temp_s0_2;
	s16 var_s2;
	var_s2 = D_8015426A;
	if ((var_s2 == (-5)) || (var_s2 == (-6)))
	{
		FreeAllEffectUnits(9, 1);
		return;
	}
	if ((var_s2 != (-5)) && (var_s2 != (-6)))
	{
		do
		{
			s16 temp_t5;
			s16 temp_a2;
			EffectParticlePayload *temp_s0;
			temp_s0 = (EffectParticlePayload *)(&effectUnits[var_s2].unk8);
			if (effectUnits[var_s2].unk11 == 1)
			{
				var_s2 = effectUnits[var_s2].unk4;
			}
			else if ((*((s16 *)(&temp_s0->unk6))) == 0)
			{
				func_80124170_133120(temp_s0->unk0, temp_s0->unk2, temp_s0->unk4, 0x2711, 0x300, NULL);
				func_800DFBA8_EEB58(temp_s0->unk0, temp_s0->unk2, temp_s0->unk4, 0xB4, 6);
				func_800DDF18_ECEC8(temp_s0->unk8);
				temp_s0_2 = effectUnits[var_s2].unk4;
				FreeEffectUnit(var_s2, 9, 1);
				var_s2 = temp_s0_2;
			}
			else
			{
				temp_a2 = temp_s0->unk0;
				temp_t5 = temp_s0->unk4;
				*((s16 *)(&temp_s0->unk6)) -= 1;
				var_s2 = effectUnits[var_s2].unk4;
				func_801371B8_146168(temp_s0, 0xFE, temp_a2, temp_s0->unk2, temp_s0->unk4, -1.0f);
			}
		} while ((var_s2 != (-5)) && (var_s2 != (-6)));
	}
}

void func_800CDD7C_DCD2C(s16 arg0) {
	if (arg0 != -3) {
		func_800DDF18_ECEC8(effectUnits[arg0].unk10);
		FreeEffectUnit(arg0, 9, 1);
	}
}

void func_800CDDE4_DCD94(void) {
	s16 index;
	Gfx *gfx;

	Unk80052B40 scale;
	Unk80052B40 rotation;
	Unk80052B40 translation;
	Unk80052B40 *position;

	scale.components[2] = 0x46; scale.components[2] = scale.components[2];
	index = D_8015426A;

	gDPPipeSync(displayListCursor++);
	gDPSetCycleType(displayListCursor++, G_CYC_1CYCLE);
	gDPSetTextureLUT(displayListCursor++, G_TT_NONE);
	gfx = displayListCursor++; gDPSetRenderMode(gfx++, G_RM_AA_ZB_OPA_SURF, G_RM_AA_ZB_OPA_SURF2);
	gSPSetGeometryMode(displayListCursor++, G_ZBUFFER | G_LIGHTING);

	if ((index != -6) && (index != -5)) {
		do {
			gDPPipeSync(displayListCursor++);

			position = &effectUnits[index].positionVector;
			if (effectUnits[index].unk11 == 1) {
				rotation.components[0] = 0;
				rotation.components[1] = 0;
				rotation.unsignedComponents[2] = 0x8000;
				scale.components[0] = scale.components[1] = scale.components[2] = 0x96; scale.unsignedComponents[2] &= 0xFFFF;
			} else {
				rotation.components[1] = 0;
				rotation.components[0] = 0;
				rotation.components[2] = 0; rotation.components[2] = rotation.components[2];
				scale.components[0] = scale.components[1] = scale.components[2] = 0x46; scale.components[2] &= 0xFFFF; scale.unsignedComponents[2] = scale.components[2];
			}

			translation.unk0 = position->unk0;
			translation.unk2 = position->unk2;
			translation.unk4 = position->unk4;

			func_800039D0_45D0(&translation, &rotation, &scale, matrixCursor);

			gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_PUSH | G_MTX_MUL | G_MTX_MODELVIEW);
			gSPDisplayList(displayListCursor++, D_5033E00);
			gSPPopMatrix(displayListCursor++, G_MTX_MODELVIEW);

			index = effectUnits[index].unk4;
			D_80156EDA += 0x1E;
		} while ((index != -6) && (index != -5));
	}
}


// US func_800CE040_DCFF0 (src: GUESS, high)
u8 CreateWaterJetEffect(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5)
{
	f32 dummy1;
	f32 dummy2;
	u8 sp1F;
	s32 temp_v0;
	sp1F = func_800C1598_D0548(9);
	if (sp1F != 0xFB)
	{
		temp_v0 = func_800C18D0_D0880(sp1F);
		if (temp_v0 == (-3))
		{
			FreeEffect(sp1F);
			return 0xFBU;
		}
		effectUnits[temp_v0].unk8 = arg0;
		effectUnits[temp_v0].unkA = arg1;
		effectUnits[temp_v0].unkC = arg2;
		*((s16 *)(&effectUnits[temp_v0].unkE)) = arg3;
		*((s16 *)(&effectUnits[temp_v0].unk10)) = arg4;
		effectUnits[temp_v0].unk12 = arg5;
	}
	return sp1F;
}

// US func_800CE100_DD0B0 (src: GUESS, high)
s32 AddWaterJetParticle(u8 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6) {
	s32 temp_v0;
	Unk80154318Entry *temp_v1;

	if (arg0 < 0x1E && D_80154088[arg0].type == 9) {
		temp_v0 = AllocateEffectUnit(arg0, 0);
		if (temp_v0 != -3) {
			temp_v1 = &effectUnits[temp_v0];
			temp_v1->unk8 = arg1;
			temp_v1->unkA = arg2;
			temp_v1->unkC = arg3;
			*(s16*)&temp_v1->unkE = arg4;
			*(s16*)&temp_v1->unk10 = arg5;
			temp_v1->unk12 = arg6;
		}
		return 0;
	}
	return -0xD;
}

// effect type 6
// US func_800CE1C0_DD170 (src: GUESS, high)
void UpdateWaterJetEffect(u8 groupIndex) {
	s16 buildingIndex;
	s16 value;
	s16 index;
	u16 randomY;
	s16 heights[3];
	s32 scratch;
	u16 randomZ;
	u8 groupId;
	u8 playedEffect;
	FallingRibbonParticleState *particle;
	FallingRibbonParticleState *savedParticle;

	groupId = groupIndex;
	index = D_80154088[groupIndex].unk6;
	playedEffect = 0;
	if ((index == -5) || (index == -6)) {
		FreeAllEffectUnits(groupId, 0);
		FreeEffect(groupId);
		return;
	}

	savedParticle = &effectUnits[D_80154088[groupIndex].unk8].fallingRibbon;
	func_80137368_146318(savedParticle->position.x, savedParticle->position.y, savedParticle->position.z, 8, groupId);
	if ((index != -5) && (index != -6)) {
		while (1) {
			particle = &effectUnits[index].fallingRibbon;
			savedParticle = particle;
			particle->velocity.y -= 5;
			if (particle->velocity.y < -20) {
				particle->velocity.y = -20;
			}
			particle->position.x += particle->velocity.x;
			particle->position.y += particle->velocity.y;
			particle->position.z += particle->velocity.z;
			buildingIndex = FindActiveBuildingAtTile((particle->position.x >> 8), (particle->position.z >> 8));
			GetSurfaceHeightsAt(particle->position.x, particle->position.z, &heights[0], &heights[2], &heights[1]);
			value = particle->position.y;
			if ((value >= heights[2]) && (heights[1] >= value)) {
				if (playedEffect == 0) {
					playedEffect = 1;
					if ((func_800038E0_44E0() % 6) == 0) {
						func_800E049C_EF44C(particle->position.x, particle->position.y, particle->position.z);
					}
				}

				if (D_80154088[groupIndex].numUints < 3) {
					FreeAllEffectUnits(groupId, 0);
					FreeEffect(groupId);
					return;
				}

				scratch = effectUnits[index].unk4;
				FreeEffectUnit(index, groupId, 0);
				index = scratch;
				if (((buildingInstances[buildingIndex].packedFlags >> 0xC) & 0x10) && ((func_800038E0_44E0() % 3) == 0)) {
					scratch = func_800038E0_44E0() & 0xFFFF;
					randomY = func_800038E0_44E0();
					randomZ = func_800038E0_44E0();
					value = 0x32;
					AllocateGenericFlatEffect(
						((scratch % value) + savedParticle->position.x) - 0x19,
						((randomY % value) + savedParticle->position.y) - 0x19,
						((randomZ % value) + savedParticle->position.z) - 0x19,
						0xA, (func_800038E0_44E0() % 0x28) + 0x3C);
				}
				func_800DAA1C_E99CC(buildingIndex);
			} else if (value <= waterLevel) {
				if (playedEffect == 0) {
					playedEffect = 1;
					if ((func_800038E0_44E0() % 3) == 0) {
						CreateWaterSplashEffect(particle->position.x, particle->position.z, 0x28, 0xBE, 0xC8, 0xFF, 0xAA);
					}
				}

				if (D_80154088[groupIndex].numUints < 3) {
					FreeAllEffectUnits(groupId, 0);
					FreeEffect(groupId);
					return;
				}

				scratch = effectUnits[index].unk4;
				FreeEffectUnit(index, groupId, 0);
				index = scratch;
			} else if (value <= heights[0]) {
				if (playedEffect == 0) {
					playedEffect = 1;
					if (!(func_800038E0_44E0() & 1)) {
						CreateWaterSplashEffect(particle->position.x, particle->position.z, 0x28, 0x96, 0xA0, 0xFF, 0x96);
					}
				}

				if (D_80154088[groupIndex].numUints < 3) {
					FreeAllEffectUnits(groupId, 0);
					FreeEffect(groupId);
					return;
				}

				scratch = effectUnits[index].unk4;
				FreeEffectUnit(index, groupId, 0);
				index = scratch;
			} else {
				index = effectUnits[index].unk4;
			}

			if ((index == -5) || (index == -6)) {
				break;
			}
		}
	}
}

void func_800CE6E8_DD698(u8 groupIndex) {
	Unk80154318Entry *entry;
	Unk80154318Entry *nextEntry;
	s16 index;
	s16 nextIndex;
	s8 xOffset;
	s8 zOffset;
	Vec3s *position;
	Vec3s *nextPosition;

	index = D_80154088[groupIndex].unk6;

	gDPPipeSync(displayListCursor++);
	gDPSetCombineLERP(displayListCursor++, 0, 0, 0, SHADE, TEXEL0, 0, SHADE, 0, 0, 0, 0, SHADE, TEXEL0, 0, SHADE, 0);
	gDPPipeSync(displayListCursor++);
	gDPLoadTextureBlock_4b(displayListCursor++, K0_TO_PHYS(D_100BD00), G_IM_FMT_I, 32, 32, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);

	entry = &effectUnits[index];
	nextIndex = entry->unk4;
	nextEntry = &effectUnits[nextIndex];
	if (nextEntry->unk8 < entry->unk8) {
		zOffset = 0xF;
		if (nextEntry->unkC < entry->unkC) {
			xOffset = -0xF;
		} else {
			xOffset = 0xF;
		}
	} else {
		zOffset = -0xF;
		if (nextEntry->unkC < entry->unkC) {
			xOffset = -0xF;
		} else {
			xOffset = 0xF;
		}
	}

	if ((index != -5) && (index != -6)) {
		do {
			entry = &effectUnits[index];
			nextIndex = entry->unk4;
			if (nextIndex != -5) {

				position = (Vec3s *)entry;
				if (1) {
					vertexCursor->v.ob[0] = ((volatile Unk80154318Entry *)position)->unk8;
				}
				position = &((Unk80154318Entry *)position)->positionPair.positionVector;
				vertexCursor->v.ob[1] = (func_800038E0_44E0() % 5) + position->y + 0xF;
				vertexCursor->v.ob[2] = position->z;
				vertexCursor->v.flag = 0;
				vertexCursor->v.tc[0] = 0;
				vertexCursor->v.tc[1] = 0;
				vertexCursor->v.cn[0] = 0x96;
				vertexCursor->v.cn[1] = 0xAA;
				vertexCursor->v.cn[2] = 0xFF;
				vertexCursor->v.cn[3] = 0xB4;

				vertexCursor++;
				vertexCursor->v.ob[0] = position->x;
				vertexCursor->v.ob[1] = position->y - (func_800038E0_44E0() % 5) - 0xF;
				vertexCursor->v.ob[2] = position->z;
				vertexCursor->v.flag = 0;
				vertexCursor->v.tc[0] = 0;
				vertexCursor->v.tc[1] = 0x800;
				vertexCursor->v.cn[0] = 0x96;
				vertexCursor->v.cn[1] = 0xAA;
				vertexCursor->v.cn[2] = 0xFF;
				vertexCursor->v.cn[3] = 0xB4;

				vertexCursor++;
				nextPosition = (Vec3s *)(s32)effectUnits[nextIndex].payload;
				vertexCursor->v.ob[0] = nextPosition->x;
				vertexCursor->v.ob[1] = nextPosition->y - (func_800038E0_44E0() % 5) - 0xF;
				vertexCursor->v.ob[2] = nextPosition->z;
				vertexCursor->v.flag = 0;
				vertexCursor->v.tc[0] = 0x800;
				vertexCursor->v.tc[1] = 0x800;
				vertexCursor->v.cn[0] = 0x96;
				vertexCursor->v.cn[1] = 0xAA;
				vertexCursor->v.cn[2] = 0xFF;
				vertexCursor->v.cn[3] = 0xB4;

				vertexCursor++;
				vertexCursor->v.ob[0] = nextPosition->x;
				vertexCursor->v.ob[1] = (func_800038E0_44E0() % 5) + nextPosition->y + 0xF;
				vertexCursor->v.ob[2] = nextPosition->z;
				vertexCursor->v.flag = 0;
				vertexCursor->v.tc[0] = 0x800;
				vertexCursor->v.tc[1] = 0;
				vertexCursor->v.cn[0] = 0x96;
				vertexCursor->v.cn[1] = 0xAA;
				vertexCursor->v.cn[2] = 0xFF;
				vertexCursor->v.cn[3] = 0xB4;

				vertexCursor++;
				vertexCursor->v.ob[0] = position->x + xOffset;
				vertexCursor->v.ob[1] = position->y;
				vertexCursor->v.ob[2] = position->z + zOffset;
				vertexCursor->v.flag = 0;
				vertexCursor->v.tc[0] = 0;
				vertexCursor->v.tc[1] = 0;
				vertexCursor->v.cn[0] = 0x96;
				vertexCursor->v.cn[1] = 0xAA;
				vertexCursor->v.cn[2] = 0xFF;
				vertexCursor->v.cn[3] = 0xB4;

				vertexCursor++;
				vertexCursor->v.ob[0] = position->x - xOffset;
				vertexCursor->v.ob[1] = position->y;
				vertexCursor->v.ob[2] = position->z - zOffset;
				vertexCursor->v.flag = 0;
				vertexCursor->v.tc[0] = 0;
				vertexCursor->v.tc[1] = 0x800;
				vertexCursor->v.cn[0] = 0x96;
				vertexCursor->v.cn[1] = 0xAA;
				vertexCursor->v.cn[2] = 0xFF;
				vertexCursor->v.cn[3] = 0xB4;

				vertexCursor++;
				vertexCursor->v.ob[0] = nextPosition->x - xOffset;
				vertexCursor->v.ob[1] = nextPosition->y;
				vertexCursor->v.ob[2] = nextPosition->z - zOffset;
				vertexCursor->v.flag = 0;
				vertexCursor->v.tc[0] = 0x800;
				vertexCursor->v.tc[1] = 0x800;
				vertexCursor->v.cn[0] = 0x96;
				vertexCursor->v.cn[1] = 0xAA;
				vertexCursor->v.cn[2] = 0xFF;
				vertexCursor->v.cn[3] = 0xB4;

				vertexCursor++;
				vertexCursor->v.ob[0] = nextPosition->x + xOffset;
				vertexCursor->v.ob[1] = nextPosition->y;
				vertexCursor->v.ob[2] = nextPosition->z + zOffset;
				vertexCursor->v.flag = 0;
				vertexCursor->v.tc[0] = 0x800;
				vertexCursor->v.tc[1] = 0;
				vertexCursor->v.cn[0] = 0x96;
				vertexCursor->v.cn[1] = 0xAA;
				vertexCursor->v.cn[2] = 0xFF;
				vertexCursor->v.cn[3] = 0xB4;

				vertexCursor++;
				gSPVertex(displayListCursor++, K0_TO_PHYS(&vertexCursor[-8]), 8, 0);
				gSP2Triangles(displayListCursor++, 0, 1, 3, 0, 3, 1, 2, 0);
				gSP2Triangles(displayListCursor++, 7, 4, 5, 0, 7, 5, 6, 0);
				D_80156EDA += 8;
			}

			index = nextIndex;
		} while (index != -5 && index != -6);
	}
}

// US (func_800CEE00_DDDB0)
// floating numbers
void CreateAlienKilledScoreEffect(s16 arg0, s16 arg1, s16 arg2, s16 arg3) {
	s16 idx;
	s16 temp;
	s16 rem;
	s16 tens;
	s16 units;
	Unk80154318Entry *entry;
	FloatingNumberState *p;

	if (func_800B93AC_C835C(arg0, arg2, 0xC8, (s16)(D_80047954 * 4.0f), (s32)(D_8004795C * 4.0f), 0x4000 - cameraViewYaw) == 0) {
		return;
	}

	idx = AllocateEffectUnit(8, 1);
	if (idx == -3) {
		return;
	}

	entry = &effectUnits[idx];
	entry->unk2 = arg3 / 50 + 0x19;
	entry->unk8 = arg0;
	entry->unkA = arg1;
	entry->unkC = arg2;

	temp = arg3 / 1000;
	arg3 -= temp * 1000;
	rem = arg3 / 100;
	arg3 -= rem * 100;
	tens = arg3 / 10;
	p = (FloatingNumberState *)&entry->unk8;
	p->highDigits = (temp << 4) | rem;
	units = arg3 - (tens * 10);
	p->lowDigits = (tens << 4) | units;
	p->alpha = 0xFF;
	p->riseSpeed = (arg3 / 300) + 5;

	if (arg3 < 1000) {
		p->color[0] = 0xFF;
		p->color[1] = 0xFF;
		p->color[2] = 0xFF;
	} else {
		p->color[0] = 0xFF;
		p->color[1] = 0xE6;
		p->color[2] = 0x28;
	}
}

void func_800CF070_DE020(void) {
	s16 var_s0;
	s16 temp_s1;
	u8 *p;

	var_s0 = D_8015425E;
	if (var_s0 == -5 || var_s0 == -6) {
		FreeAllEffectUnits(8, 1);
		return;
	}
	while (var_s0 != -5 && var_s0 != -6) {
		p = (u8 *)&effectUnits[var_s0].unk8;
		if (effectUnits[var_s0].unk14 < 8) {
			temp_s1 = effectUnits[var_s0].unk4;
			FreeEffectUnit(var_s0, 8, 1);
			var_s0 = temp_s1;
		} else {
			p[0xC] = (u8)(p[0xC] - 4);
			*(s16 *)&p[0x2] = (s16)(p[0xB] + *(s16 *)&p[0x2]);
			var_s0 = effectUnits[var_s0].unk4;
		}
	}
}

void func_800CF174_DE124(Vec3f *arg0, u8 arg1) {
	gDPPipeSync(displayListCursor++);
	gDPLoadTextureBlock_4b(displayListCursor++, K0_TO_PHYS(D_8013DCF0_14CCA0[arg1]), G_IM_FMT_IA, 32, 32, 0, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
	gDPPipeSync(displayListCursor++);
	D_80153BB8.x = arg0->x;
	D_80153BB8.y = arg0->y;
	D_80153BB8.z = arg0->z;
	func_800DB350_EA300();
	D_80156EDA += 4;
}

void func_800CF2E0_DE290(void) {
	Unk80154318Entry *entry;
	EffectParticlePayload *ribbon;
	Vec3f right;
	Vec3f left;
	s16 index;
	Vec3f point0;
	Vec3f point3;
	Vec3f point1;
	Vec3f point2;
	f32 extent;
	f64 scale;
	u8 firstTexture;
	s32 lastTexture;
	u8 firstHigh;
	u8 lastHigh;

	index = D_8015425E;
	D_80153BCD = 0x20;
	D_80153BCE = 0x20;
	gDPPipeSync(displayListCursor++);
	gDPSetCombineLERP(displayListCursor++, PRIMITIVE, ENVIRONMENT, TEXEL0, ENVIRONMENT, TEXEL0, 0, PRIMITIVE, 0, PRIMITIVE, ENVIRONMENT,
	TEXEL0, ENVIRONMENT, TEXEL0, 0, PRIMITIVE, 0);

	if ((index != -6) && (index != -5)) {
		scale = 0.33333;
		do {
			entry = &effectUnits[index];
			if (func_800B93AC_C835C(entry->unk8, entry->unkC, (u16)entry->unk2, (s16)(D_80047954 * 4.0f), (s32)(D_8004795C * 4.0f),
			0x4000 - cameraViewYaw) != 0) {
				gDPPipeSync(displayListCursor++);
				ribbon = &entry->ribbonState;

				if ((u32)(D_80052A8C & 3) < 2U) {
					gDPSetPrimColor(displayListCursor++, 0, 0, 0xFF, 0, 0, ribbon->unkC);
				} else {
					gDPSetPrimColor(displayListCursor++, 0, 0, 0, 0, 0x80, ribbon->unkC);
				}

				gDPSetEnvColor(displayListCursor++, 0xFF, 0xFF, 0xFF, ribbon->unkC);

				D_80153BC8 = (f32)effectUnits[index].unk2;
				extent = effectUnits[index].unk2 * 3.0;
				D_80153BCC = ribbon->unkC;
				D_80153BC4 = &ribbon->unk6;
				MultiplyOutsideVec3fByScalar(extent, &D_80153AB8.up, &left);
				MultiplyOutsideVec3fByScalar(extent, &D_80153AB8.right, &right);

				point0.x = ((left.x - right.x) * 0.5) + (f32)ribbon->unk0;
				point0.y = ((left.y - right.y) * 0.5) + (f32)ribbon->unk2;
				point0.z = ((left.z - right.z) * 0.5) + (f32)ribbon->unk4;

				point3.x = ((right.x - left.x) * 0.5) + (f32)ribbon->unk0;
				point3.y = ((right.y - left.y) * 0.5) + (f32)ribbon->unk2;
				point3.z = ((right.z - left.z) * 0.5) + (f32)ribbon->unk4;

				point2.x = (point3.x - point0.x) * scale;
				point2.y = (point3.y - point0.y) * scale;
				point2.z = (point3.z - point0.z) * scale;

				AddOutsideVec3f(&point0, &point2, &point1);
				SubtractOutsideVec3f(&point3, &point2, &point2);

				firstTexture = ribbon->unk9;
				lastTexture = ribbon->unkA;
				firstHigh = firstTexture >> 4;
				firstTexture = firstTexture & 0xF;
				lastHigh = lastTexture >> 4;
				lastTexture = lastTexture & 0xF;

				if (firstHigh == 0) {
					if (firstTexture == 0) {
						if (lastHigh == 0) {
							func_800CF174_DE124(&point2, lastTexture);
						} else {
							func_800CF174_DE124(&point1, lastHigh);
							func_800CF174_DE124(&point2, lastTexture);
						}
					} else {
						func_800CF174_DE124(&point3, lastTexture);
						func_800CF174_DE124(&point1, firstTexture);
						func_800CF174_DE124(&point2, lastHigh);
					}
				} else {
					func_800CF174_DE124(&point0, firstHigh);
					func_800CF174_DE124(&point3, lastTexture);
					func_800CF174_DE124(&point1, firstTexture);
					func_800CF174_DE124(&point2, lastHigh);
				}
			}

			index = effectUnits[index].unk4;
		} while ((index != -6) && (index != -5));
	}
}

// US (func_800CF80C_DE7BC)
void CreateAlienSpawningBeamEffect(s16 arg0, s16 arg1, s16 arg2, s16 arg3, u8 arg4, u8 arg5, u8 arg6, u8 arg7) {
	s16 idx;
	Unk80154318Entry *entry;

	idx = AllocateEffectUnit(0xA, 1);
	if (idx != -3) {
		entry = &effectUnits[idx];
		entry->unk2 = arg3;
		((u8 *)entry)[0x18] = arg7;
		entry->unkA = arg1;
		entry->unkC = arg2;
		entry->unk8 = arg0;
		entry->unkE = D_8013DF80_14CF30.r;
		entry->unkF = D_8013DF80_14CF30.g;
		entry->unk10 = D_8013DF80_14CF30.b;

		arg7 = arg7 & 1;
		if (arg7 == 0) {
			*(s32 *)&entry->unk14 = 1;
			func_801372B4_146264(arg0, arg1, arg2, 3);
		} else {
			*(s32 *)&entry->unk14 = 0x19;
			func_801372B4_146264(arg0, arg1, arg2, 4);
		}

		CreateAlienTransporterBeamEffect(arg3, arg0, arg1, arg2, arg4, arg5, arg6, arg7);
	}
}

void func_800CF948_DE8F8(void) {
	s16 curr;
	u8 i;
	s32 distanceX;
	s32 distanceY;
	s32 distanceZ;

	curr = D_80154276;
	if (curr == -5 || curr == -6) {
		FreeAllEffectUnits(0xA, 1);
		return;
	}

	while (curr != -5 && curr != -6) {
		Unk80154318Entry *entry = &effectUnits[curr];
		AnimatedFlareState *flare = &entry->animatedFlare;
		s16 temp_s1;

		if ((flare->flags & 1) == 1) {
			flare->age = flare->age - 1;
		} else {
			flare->age = flare->age + 1;
		}

		if (flare->age <= 0 || flare->age >= 0x19) {
			temp_s1 = entry->unk4;
			FreeEffectUnit(curr, 0xA, 1);
			curr = temp_s1;
			continue;
		}

		if (flare->age < 0x10) {

			for (i = 0; i < D_80158FD8; i++) {
				s16 radius = entry->unk2;
				VehicleInstance *vehicle = &vehicleInstances[D_80158E80[i]];
				s32 absRadius;
				s32 dx;
				s32 dy;
				s32 dz;
				s32 maxDist;

				absRadius = BH_ABS(radius);

				maxDist = vehicleTypes[vehicle->typeIndex].collisionRadius + absRadius + 0x64;

				dx = flare->position[0] - vehicle->positionX;
				if (-dx < dx) {
					distanceX = dx;
				} else {
					distanceX = -dx;
				}

				dy = flare->position[1] - vehicle->positionY;
				if (-dy < dy) {
					distanceY = dy;
				} else {
					distanceY = -dy;
				}

				dz = flare->position[2] - vehicle->positionZ;
				if (-dz < dz) {
					distanceZ = dz;
				} else {
					distanceZ = -dz;
				}

				if (distanceX < maxDist && distanceY < maxDist && distanceZ < maxDist) {
					u32 distSq = (distanceX * distanceX) + (distanceY * distanceY) + (distanceZ * distanceZ);
					if ((s32)sqrtf((f32)distSq) < maxDist && entry->unk2 > 0 && !(vehicle->flags & VEHICLE_FLAG_AIRBORNE)) {
						func_80102DDC_111D8C(vehicle, Atan2s((f32)-distanceX, (f32)-distanceZ), 0, 9.0f);
					}
				}
			}
		} else if (flare->age == 0x10 && !(flare->flags & 2)) {

			for (i = 0; i < D_8014ECCC; i++) {
				AlienInstance *alien = &alienInstances[D_8014D510[i]];
				s16 radius = entry->unk2;
				distanceX = flare->position[0] - alien->positionX;
				distanceY = flare->position[1] - alien->positionY;
				distanceZ = flare->position[2] - alien->positionZ;

				if ((distanceX * distanceX) + (distanceY * distanceY) + (distanceZ * distanceZ) < (s32)(alienTypes[alien->typeIndex].collisionRadiusSquared + (radius * radius))) {
					func_80088760_97710(alien);
				}
			}
		}

		curr = effectUnits[curr].unk4;
	}
}

void func_800CFD84_DED34(void) {
	s16 curr;
	s16 texOffset;
	Unk80052B40 pos;
	Unk80052B40 rot;
	Unk80052B40 scale;
	AnimatedFlareState *flare;

	curr = D_80154276;

	gDPPipeSync(displayListCursor++);
	gDPTileSync(displayListCursor++);
	gDPSetCycleType(displayListCursor++, G_CYC_2CYCLE);
	gDPSetRenderMode(displayListCursor++, G_RM_PASS, G_RM_AA_ZB_XLU_SURF2);
	gSPSetGeometryMode(displayListCursor++, G_CULL_BACK | G_FOG | G_LIGHTING);
	gSPSetGeometryMode(displayListCursor++, G_ZBUFFER);
	gDPSetTexturePersp(displayListCursor++, G_TP_PERSP);
	gDPSetTextureLUT(displayListCursor++, G_TT_NONE);
	gDPSetTextureLOD(displayListCursor++, G_TL_TILE);
	gSPTexture(displayListCursor++, 0x1000, 0x1000, 0, G_TX_RENDERTILE, G_ON);
	gDPSetCombineMode(displayListCursor++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM2);

	if (curr != -6 && curr != -5) {
		do {
			flare = &effectUnits[curr].animatedFlare;

			if (flare->age >= 9) {

				if (flare->age < 20) {
					scale.unk0 = (f32)(effectUnits[curr].unk2 >= 0 ? effectUnits[curr].unk2 : -effectUnits[curr].unk2) * (1.6666666f * (f32)(flare->age - 5));
					scale.unk2 = (f32)(effectUnits[curr].unk2 >= 0 ? effectUnits[curr].unk2 : -effectUnits[curr].unk2) * (1.6666666f * (f32)(flare->age - 5));
					scale.unk4 = (f32)(effectUnits[curr].unk2 >= 0 ? effectUnits[curr].unk2 : -effectUnits[curr].unk2) * (1.6666666f * (f32)(flare->age - 5));
				} else {
					scale.unk0 = (f32)(effectUnits[curr].unk2 >= 0 ? effectUnits[curr].unk2 : -effectUnits[curr].unk2) * (25.0f + 2.5f * (f32)(20 - flare->age));
					scale.unk2 = (f32)(effectUnits[curr].unk2 >= 0 ? effectUnits[curr].unk2 : -effectUnits[curr].unk2) * (25.0f + 2.5f * (f32)(20 - flare->age));
					scale.unk4 = (f32)(effectUnits[curr].unk2 >= 0 ? effectUnits[curr].unk2 : -effectUnits[curr].unk2) * (25.0f + 2.5f * (f32)(20 - flare->age));
				}

				if (func_800B93AC_C835C(flare->position[0], flare->position[2], (u16)scale.unk0,
					(s16)(D_80047954 * 4.0f), (s32)(D_8004795C * 4.0f), 0x4000 - cameraViewYaw) != 0) {

					if (flare->age < 20) {
						gDPSetPrimColor(displayListCursor++, 0, 0, flare->red, flare->green, flare->blue, (u32)((f32)(flare->age - 8) * 20.833334f));
					} else {
						gDPSetPrimColor(displayListCursor++, 0, 0, flare->red, flare->green, flare->blue, (u32)(250.0f + ((f32)(20 - flare->age) * 50.0f)));
					}

					rot.unk0 = flare->age << 10;
					rot.unk2 = 0;
					rot.unk4 = 0;
					pos.unk0 = flare->position[0];
					pos.unk2 = flare->position[1];
					pos.unk4 = flare->position[2];
					texOffset = (flare->age % 8) << 8;

					func_800039D0_45D0(&pos, &rot, &scale, matrixCursor);

					gDPLoadTextureBlock(displayListCursor++, &D_50327B0[texOffset], G_IM_FMT_IA, G_IM_SIZ_8b, 16, 16, 0, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, 4, 4, G_TX_NOLOD, G_TX_NOLOD);
					gDPPipeSync(displayListCursor++);
					gDPTileSync(displayListCursor++);
					gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_PUSH | G_MTX_MUL | G_MTX_MODELVIEW);
					gSPDisplayList(displayListCursor++, (Gfx *)&D_50332A0);
					gSPPopMatrix(displayListCursor++, G_MTX_MODELVIEW);

					D_80156EDA += 0x2F;
				}
			}

			curr = effectUnits[curr].unk4;
		} while (curr != -6 && curr != -5);
	}
}

// US (func_800D05A8_DF558)
void CreateLightningWithImpactBubbleEffect(s16 arg0, s16 arg1, s16 arg2, u16 arg3, u8 arg4, u8 arg5, u8 arg6) {
	func_800D0614_DF5C4(arg0, arg1, arg2, arg3, arg4, arg5, arg6, 1);
}

s16 func_800D0614_DF5C4(s16 arg0, s16 arg1, s16 arg2, u16 arg3, u8 arg4, u8 arg5, u8 arg6, s32 arg7) {
	Vec3f dir;
	s16 spread;
	u8 burstCount;
	u8 i;
	s16 effectId;

	if (func_800B93AC_C835C(arg0, arg2, (arg3 * 2) & 0xFFFF, (s16)(D_80047954 * 4.0f), (s32)(D_8004795C * 4.0f), 0x4000 - cameraViewYaw) != 0) {
		effectId = AllocateEffectUnit(7, 1);
		if (effectId != -3) {
			func_801371B8_146168((SmokePuffState *)(s32)effectUnits[effectId].payload, 0x188, arg0, arg1, arg2, 0.8f);

			effectUnits[effectId].unk2 = arg3;
			((SmokePuffState *)(s32)effectUnits[effectId].payload)->position[0] = arg0;
			((SmokePuffState *)(s32)effectUnits[effectId].payload)->position[1] = arg1;
			((SmokePuffState *)(s32)effectUnits[effectId].payload)->position[2] = arg2;
			((SmokePuffState *)(s32)effectUnits[effectId].payload)->color[0] = arg4;
			((SmokePuffState *)(s32)effectUnits[effectId].payload)->color[1] = arg5;
			((SmokePuffState *)(s32)effectUnits[effectId].payload)->color[2] = arg6;
			((SmokePuffState *)(s32)effectUnits[effectId].payload)->kind = 0;
			((SmokePuffState *)(s32)effectUnits[effectId].payload)->opacity = 0xFF;
			((SmokePuffState *)(s32)effectUnits[effectId].payload)->childEffect = AllocateGenericFlatEffect(arg0, arg1, arg2, 9, arg3 / 6);
			SetGenericFlatEffectSteps(((SmokePuffState *)(s32)effectUnits[effectId].payload)->childEffect, (s8)(arg3 / 30), 0);

			if (D_80156ED8 == 1) {
				burstCount = 2;
			} else if (D_80156ED8 == 2) {
				burstCount = 0;
			} else {
				burstCount = (func_800038E0_44E0() % 3) + 3;
			}

			if (arg3 >= 1000) {
				func_80135D44_144CF4(arg0, arg1, arg2, 8.0f);
			} else if (arg3 >= 501) {
				func_80135D44_144CF4(arg0, arg1, arg2, 3.0f);
			} else if (arg3 >= 200) {
				func_80135D44_144CF4(arg0, arg1, arg2, 2.0f);
			}

			i = 0;
			if (arg7 == 1) {
				for (; i < (s32)burstCount; i++) {
					spread = ((func_800038E0_44E0() % arg3) / 4) + arg3 / 2;

					dir.x = (f32)(func_800038E0_44E0() % 0xFE) + 1.0f;
					if ((func_800038E0_44E0() % 0xB) < 6) {
						dir.x = 0.0f - dir.x;
					}

					dir.y = (f32)(func_800038E0_44E0() % 0xFE) + 1.0f;
					if ((func_800038E0_44E0() % 0xB) < 6) {
						dir.y = 0.0f - dir.y;
					}

					dir.z = (f32)(func_800038E0_44E0() % 0xFE) + 1.0f;
					if ((func_800038E0_44E0() % 0xB) < 6) {
						dir.z = 0.0f - dir.z;
					}

					NormalizeOutsideVec3f(&dir, &dir);
					CreateLightningEffect(arg0, arg1, arg2, arg0 + (s16)(s32)(dir.x * spread), arg1 + (s16)(s32)(dir.y * spread), arg2 + (s16)(s32)(dir.z * spread), (func_800038E0_44E0() % 6) + 6);
				}
			}
		}
		return effectId;
	}

	return -3;
}

void func_800D0C00_DFBB0(void) {
	s16 index = D_80154252;
	s32 soundAge = 8;
	s32 deleteAge = 15;

	if (index == -5 || index == -6) {
		FreeAllEffectUnits(7, 1);
		return;
	}

	while (index != -5 && index != -6) {
		Unk80154318Entry *entry = &effectUnits[index];
		SmokePuffState *puff = &entry->smokePuff;
		s32 age;
		s32 checkedAge;
		s16 nextIndex;
		s32 value;

		if (entry->smokePuff.kind & 0x80) {
			index = effectUnits[index].unk4;
			continue;
		}

		age = puff->kind;
		if (deleteAge == age) {
			nextIndex = entry->unk4;
			FreeEffectUnit(index, 7, 1);
			index = nextIndex;
			continue;
		}

		checkedAge = age;
		if (soundAge == checkedAge) {
			SetGenericFlatEffectFadeStep(puff->childEffect, 0x28);
			age = puff->kind;
			checkedAge = age;
		}

		if (checkedAge >= 6) {
			value = puff->opacity - 0x1E;
			if (value < 0) {
				puff->opacity = 0;
			} else {
				puff->opacity = value;
			}
		}

		puff->kind++;
		if (puff->kind >= 5) {
			value = puff->color[0] + 0xA;
			if (value >= 0x100) {
				puff->color[0] = 0xFF;
			} else {
				puff->color[0] = value;
			}

			value = puff->color[1] + 0xA;
			if (value >= 0x100) {
				puff->color[1] = 0xFF;
			} else {
				puff->color[1] = value;
			}

			value = puff->color[2] + 0xA;
			if (value >= 0x100) {
				puff->color[2] = 0xFF;
			} else {
				puff->color[2] = value;
			}
		}

		index = effectUnits[index].unk4;
	}
}

s16 func_800D0DE4_DFD94(s16 arg0, s16 arg1, s16 arg2, u16 arg3, u8 arg4, u8 arg5, u8 arg6) {
	s32 sp3C;
	s32 sp38;
	s32 sp34;
	s32 sp30;
	s16 sp2E;
	u8 *sp24;

	if (func_800B93AC_C835C(arg0, arg2, (arg3 * 2) & 0xFFFF, (s16)(D_80047954 * 4.0f), (s32)(D_8004795C * 4.0f), 0x4000 - cameraViewYaw) != 0) {
		sp2E = AllocateEffectUnit(7, 1);
		if (sp2E != -3) {
			effectUnits[sp2E].unk2 = arg3;
			*(u8 *)&effectUnits[sp2E].unk12 = 0xFF;
			effectUnits[sp2E].unk11 = 0xFF;
			effectUnits[sp2E].unk8 = arg0;
			effectUnits[sp2E].unkA = arg1;
			effectUnits[sp2E].unkC = arg2;
			effectUnits[sp2E].unkE = arg4;
			effectUnits[sp2E].unkF = arg5;
			effectUnits[sp2E].unk10 = arg6;
			sp24 = (u8 *)&effectUnits[sp2E].unk8;
			sp24[0xB] = AllocateGenericFlatEffect(arg0, arg1, arg2, 9, (s32)arg3 / 2);
			SetGenericFlatEffectSteps(sp24[0xB], 0, 0);
			SetGenericFlatEffectFadeStep(sp24[0xB], 0);
		}
		return sp2E;
	}
	return -3;
}

void func_800D0F5C_DFF0C(s16 arg0, s16 arg1, s16 arg2, s16 arg3) {
	if (arg0 != -3) {
		Unk80154318Entry *entry = &effectUnits[arg0];
		entry->unk8 = arg1;
		entry->unkA = arg2;
		entry->unkC = arg3;
		SetGenericFlatEffectPosition(*(u8 *)((u8 *)entry + 0x13), arg1, arg2, arg3);
	}
}

void func_800D0FE0_DFF90(s16 arg0, u16 arg1) {
	if (arg0 != -3) {
		effectUnits[arg0].unk2 = arg1;
		SetGenericFlatEffectSize(*(u8 *)((u8 *)&effectUnits[arg0] + 0x13), (arg1 / 2));
	}
}

void func_800D1054_E0004(s16 arg0) {
	Unk80154318Entry *entry;
	if (arg0 != -3) {
		entry = &effectUnits[arg0];
		SetGenericFlatEffectSteps(*(u8 *)((u8 *)entry + 0x13), -0x1E, 0);
		SetGenericFlatEffectFadeStep(*(u8 *)((u8 *)entry + 0x13), 0x28);
		FreeEffectUnit(arg0, 7, 1);
	}
}

void func_800D10D0_E0080(void) {
	Unk80154318Entry *entry;
	SmokePuffState *puff;
	Unk80052B40 scale;
	u16 rotation[3];
	Unk80052B40 position;
	u8 color[3];
	s16 origin[2];
	f32 distance;
	s16 index;
	s16 size;

	index = D_80154252;
	gDPPipeSync(displayListCursor++);
	gDPSetCycleType(displayListCursor++, G_CYC_2CYCLE);
	gSPClearGeometryMode(displayListCursor++, G_FOG);
	gDPPipeSync(displayListCursor++);
	gSPSetGeometryMode(displayListCursor++, G_ZBUFFER);
	gSPTexture(displayListCursor++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
	gDPSetTextureFilter(displayListCursor++, G_TF_BILERP);
	gDPSetColorDither(displayListCursor++, G_CD_MAGICSQ);
	gDPSetTexturePersp(displayListCursor++, G_TP_PERSP);
	gDPSetRenderMode(displayListCursor++, G_RM_PASS, G_RM_AA_ZB_XLU_SURF2);
	gDPSetTextureLUT(displayListCursor++, G_TT_NONE);
	gDPSetTextureLOD(displayListCursor++, G_TL_TILE);
	gDPSetCombineMode(displayListCursor++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM2);

	while ((index != -6) && (index != -5)) {
		entry = &effectUnits[index];
		puff = &entry->smokePuff;
		if (entry->smokePuff.kind < 3) {
			size = (entry->unk2 * puff->kind) / 2;
		} else {
			size = entry->unk2;
		}

		scale.unk4 = size * 6;
		scale.unk2 = size * 6;
		scale.unk0 = size * 6;

		if (func_800B93AC_C835C(puff->position[0], puff->position[2], (u16)scale.unk0,
											(s16)(D_80047954 * 4.0f), (s32)(D_8004795C * 4.0f), 0x4000 - cameraViewYaw) != 0) {
			position.unk0 = puff->position[0];
			position.unk2 = puff->position[1];
			position.unk4 = puff->position[2];

			distance = ((D_80153BA0.x * 4.0f) - puff->position[0]) * ((D_80153BA0.x * 4.0f) - puff->position[0]);
			distance += ((D_80153BA0.z * 4.0f) - puff->position[2]) * ((D_80153BA0.z * 4.0f) - puff->position[2]);
			distance = sqrtf(distance);

			rotation[0] = Atan2s(D_80153B90.z, D_80153B90.x) + 0x8000;
			rotation[1] = 0x8000;
			rotation[2] = 0x4000 - Atan2s((D_80153BA0.y * 4.0f) - puff->position[1], distance);

			{
				Gfx *packet = displayListCursor++;
				packet->words.w0 = (_SHIFTL(G_SETPRIMCOLOR, 24, 8) | _SHIFTL(0, 8, 8) | _SHIFTL(0, 0, 8));
				packet->words.w1 = (_SHIFTL(puff->color[1], 16, 8) | _SHIFTL(puff->color[2], 8, 8) | _SHIFTL(puff->color[0], 24, 8) | _SHIFTL(puff->opacity, 0, 8));
			}
			gDPSetTextureImage(displayListCursor++, G_IM_FMT_I, G_IM_SIZ_16b, 1, K0_TO_PHYS(D_100B2F0));
			gDPSetTile(displayListCursor++, G_IM_FMT_I, G_IM_SIZ_16b, 0, 0, G_TX_LOADTILE, 0,
					   G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD,
					   G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);
			gDPLoadSync(displayListCursor++);
			gDPLoadBlock(displayListCursor++, G_TX_LOADTILE, 0, 0, 255, 1024);
			gDPPipeSync(displayListCursor++);
			gDPSetTile(displayListCursor++, G_IM_FMT_I, G_IM_SIZ_4b, 2, 0, G_TX_RENDERTILE, 0,
					   G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD,
					   G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);
			gDPSetTileSize(displayListCursor++, G_TX_RENDERTILE, 0, 0, (31 << G_TEXTURE_IMAGE_FRAC), (31 << G_TEXTURE_IMAGE_FRAC));
			gDPPipeSync(displayListCursor++);

			matrixCursor++;
			func_800039D0_45D0(&position, (Unk80052B40 *)rotation, &scale, matrixCursor);
			gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor), G_MTX_PUSH | G_MTX_MUL | G_MTX_MODELVIEW);
			matrixCursor++;
			gSPDisplayList(displayListCursor++, D_504B640);
			gSPPopMatrix(displayListCursor++, G_MTX_MODELVIEW);

			D_80156EDA += 0x15;
			color[0] = puff->color[0];
			color[1] = puff->color[1];
			color[2] = puff->color[2];
			origin[0] = puff->position[0];
			origin[1] = puff->position[2];
			func_800B2354_C1304(origin, color, size, 0x12C);
		}

		index = effectUnits[index].unk4;
	}
}

// US func_800D16BC_E066C (src: GUESS, high)
s32 CreateLightningEffect(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6) {
	s32 var_s1;
	s32 var_v1;
	s32 magnitude;
	s16 deltaX;
	s16 stepZ;
	s16 deltaY;
	s16 deltaZ;
	s16 stepX;
	s16 stepY;
	u8 effectIndex;
	s16 entryIndex;
	u8 segment;
	Unk80154318Entry *entry;

	effectIndex = func_800C1598_D0548(8);
	if (effectIndex != 0xFB) {
		deltaX = arg3 - arg0;
		deltaY = arg4 - arg1;
		deltaZ = arg5 - arg2;
		magnitude = (u32)(sqrtf((f32)((deltaX * deltaX) + (deltaY * deltaY) + (deltaZ * deltaZ))) / 100.0f);
		var_v1 = (u8)magnitude;
		if ((magnitude & 0xFF) < 2) {
			var_v1 = 2;
		}
		var_s1 = var_v1;
		if (var_v1 >= 0x10) {
			var_v1 = 0xF;
			var_s1 = 0xF;
		}
		if (1) {
			stepX = deltaX / (var_v1 ? var_s1 : var_s1);
			stepY = deltaY / var_s1;
			stepZ = deltaZ / var_s1;

			for (segment = 0; segment <= var_s1; segment++) {
				entryIndex = func_800C18D0_D0880(effectIndex);
				if (var_s1) {}
				if (entryIndex == -3) {
					FreeAllEffectUnits(effectIndex, 0);
					FreeEffect(effectIndex);
					return 0xFB;
				}
				entry = &effectUnits[entryIndex];
				entry->unkE = arg6;
				entry->unkF = 1;
				entry->unk8 = arg0 + (stepX * segment);
				entry->unkA = arg1 + (stepY * segment);
				entry->unkC = arg2 + (stepZ * segment);
			}
		}
	}

	return effectIndex;
}

void func_800D19DC_E098C(u8 arg0, u8 arg1) {
	s16 temp_v0 = D_80154088[arg0].unk6;
	effectUnits[temp_v0].unkF = arg1;
}

// effect type 7
// US func_800D1A94_E0A44 (src: GUESS, high)
void UpdateLightningEffect(u8 arg0) {
	s32 lastIndex;
	Vec2_S16 sp40;
	Vec2_S16 sp3C;
	EffectRgb sp38;
	RingVisualState *sp34;
	s32 white;
	s32 var_a1;

	var_a1 = D_80154088[arg0].unk6;
	if (var_a1 == -5 || var_a1 == -6) {
		FreeAllEffectUnits(arg0, 0);
		FreeEffect(arg0);
		return;
	}

	lastIndex = -1;
	while (var_a1 != -5 && var_a1 != -6) {
			sp34 = &effectUnits[var_a1].ringVisual;
			if (effectUnits[var_a1].unkE == lastIndex) {
				var_a1 = effectUnits[var_a1].unk4;
			} else {
				if (sp34->opacity == 0) {
					FreeAllEffectUnits(arg0, 0);
					FreeEffect(arg0);
					return;
				}
				sp34->opacity--;
				var_a1 = effectUnits[var_a1].unk4;
			}
	}

	sp34 = &effectUnits[D_80154088[arg0].unk6].ringVisual;
	white = sp34->position[0] * 0 + 0xFF;
	sp38.b = 0xFF;
	sp38.g = white;
	sp38.r = white;
	sp40.x = sp34->position[0];
	sp40.z = sp34->position[2];
	sp3C.x = effectUnits[D_80154088[arg0].unk8].unk8;
	sp3C.z = effectUnits[D_80154088[arg0].unk8].unkC;
	func_800B1A68_C0A18(&sp40, &sp3C, &sp38);
	func_80137368_146318(sp34->position[0], sp34->position[1], sp34->position[2], 7, arg0);
}

// US func_800D1C24_E0BD4 (src: GUESS, high)
void DrawLightningEffect(u8 arg0)
{
	f32 spread;
	f32 curZ;
	f32 curY;
	f32 curX;
	f32 curZ2;
	f32 curY2;
	f32 curX2;
	f32 nextX;
	f32 nextY;
	f32 nextZ;
	f32 nextX2;
	f32 nextY2;
	f32 nextZ2;
	s32 texCoord;

	Unk80052B40 *position;
	s32 nextIndex;
	u8 colorChoice;
	u8 red;
	u8 green;
	u8 blue;
	s32 repeats;
	s16 index;

	index = D_80154088[arg0].unk6;
	gDPPipeSync(displayListCursor++);
	gDPSetCombineLERP(displayListCursor++, 0, 0, 0, SHADE, TEXEL0, 0, SHADE, 0, 0, 0, 0, SHADE, TEXEL0, 0, SHADE, 0);
	gDPPipeSync(displayListCursor++);
	colorChoice = func_800038E0_44E0() % 6;
	if (colorChoice == 1)
	{
		red = 0xC8;
		green = 0xFF;
		blue = 0xC8;
	}
	else if (colorChoice == 2)
	{
		red = 0xC8;
		green = 0xC8;
		blue = 0xFF;
	}
	else
	{
		red = 0xFF;
		green = 0xFF;
		blue = 0xFF;
	}
	texCoord = 0x800;
	if (index != -5 && index != -6)
	{
		repeats = effectUnits[index].unkF;
	}
	while (repeats--)
	{
		index = D_80154088[arg0].unk6;
		if (index != -5 && index != -6)
		{
			spread = ((func_800038E0_44E0() % 5) * 4) + 0x14;
			if ((func_800038E0_44E0() % 11) < 6)
			{
				spread = 0.0f - spread;
			}
			position = (Unk80052B40 *)(s32)&effectUnits[index].positionVector;
			curX = position->unk0 + spread;
			curX2 = position->unk0 - spread;
			spread = ((func_800038E0_44E0() % 5) * 4) + 0x14;
			if ((func_800038E0_44E0() % 11) < 6)
			{
				spread = 0.0f - spread;
			}
			curY2 = position->unk2 - spread;
			/* This discarded test reserves an FP register during IDO allocation. */
			curY = position->unk2 + spread; \
				if (((f32)position->unk2 * spread < 0.0f) + \
					((f32)position->unk2 * spread > curY2)) {}
			spread = ((func_800038E0_44E0() % 5) * 4) + 0x14;
			if ((func_800038E0_44E0() % 11) < 6)
			{
				spread = 0.0f - spread;
			}
			curZ = position->unk4 + spread;
			curZ2 = position->unk4 - spread;
		}
		if (index != -5 && index != -6)
		{
			do
			{
				nextIndex = effectUnits[index].unk4;
				if (nextIndex != -5)
				{
					gDPPipeSync(displayListCursor++);
					/* Keep the SDK texture commands in one logical source line for IDO scheduling. */
					{ \
						gDPSetTextureImage(displayListCursor++, G_IM_FMT_I, G_IM_SIZ_16b, \
							1 + ((u32)displayListCursor * 0), K0_TO_PHYS(&D_100B4F0[(func_800038E0_44E0() % 4) << 9])); \
						gDPSetTile(displayListCursor++, G_IM_FMT_I, G_IM_SIZ_16b, 0, 0, G_TX_LOADTILE, 0, \
							G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, \
							G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD); \
						gDPLoadSync(displayListCursor++); \
						gDPLoadBlock(displayListCursor++, G_TX_LOADTILE, 0, 0, 255, CALC_DXT_4b(32)); \
						gDPPipeSync(displayListCursor++); \
						gDPSetTile(displayListCursor++, G_IM_FMT_I, G_IM_SIZ_4b, 2, 0, G_TX_RENDERTILE, 0, \
							G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, \
							G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD); \
						gDPSetTileSize(displayListCursor++, G_TX_RENDERTILE, 0, 0, \
							31 << G_TEXTURE_IMAGE_FRAC, 31 << G_TEXTURE_IMAGE_FRAC); \
					};
					gDPPipeSync(displayListCursor++);
					vertexCursor->v.ob[0] = curX;
					vertexCursor->v.ob[1] = curY;
					vertexCursor->v.ob[2] = curZ;
					vertexCursor->v.flag = 0;
					vertexCursor->v.tc[0] = 0;
					vertexCursor->v.tc[1] = 0;
					vertexCursor->v.cn[0] = red;
					vertexCursor->v.cn[1] = green;
					vertexCursor->v.cn[2] = blue;
					vertexCursor->v.cn[3] = 0xFF;
					vertexCursor++;
					vertexCursor->v.ob[0] = curX2;
					vertexCursor->v.ob[1] = curY2;
					vertexCursor->v.ob[2] = curZ2;
					vertexCursor->v.flag = 0;
					vertexCursor->v.tc[0] = 0;
					vertexCursor->v.tc[1] = texCoord;
					vertexCursor->v.cn[0] = red;
					vertexCursor->v.cn[1] = green;
					vertexCursor->v.cn[2] = blue;
					vertexCursor->v.cn[3] = 0xFF;
					vertexCursor++;
					spread = ((func_800038E0_44E0() % 5) * 4) + 0x14;
					if ((func_800038E0_44E0() % 11) < 6)
					{
						spread = 0.0f - spread;
					}
					position = (Unk80052B40 *)(s32)&effectUnits[nextIndex].positionVector;
					nextX = position->unk0 + spread;
					nextX2 = position->unk0 - spread;
					spread = ((func_800038E0_44E0() % 5) * 4) + 0x14;
					if ((func_800038E0_44E0() % 11) < 6)
					{
						spread = 0.0f - spread;
					}
					nextY = position->unk2 + spread;
					nextY2 = position->unk2 - spread;
					spread = ((func_800038E0_44E0() % 5) * 4) + 0x14;
					if ((func_800038E0_44E0() % 11) < 6)
					{
						spread = 0.0f - spread;
					}
					nextZ = position->unk4 + spread;
					nextZ2 = position->unk4 - spread;
					vertexCursor->v.ob[0] = nextX;
					vertexCursor->v.ob[1] = nextY;
					vertexCursor->v.ob[2] = nextZ;
					vertexCursor->v.flag = 0;
					vertexCursor->v.tc[0] = texCoord;
					vertexCursor->v.tc[1] = texCoord;
					vertexCursor->v.cn[0] = red;
					vertexCursor->v.cn[1] = green;
					vertexCursor->v.cn[2] = blue;
					vertexCursor->v.cn[3] = 0xFF;
					vertexCursor++;
					/* Weight the positive endpoint before IDO colors the shared Z conversion. */
					if (nextZ + nextZ + nextZ + nextZ) {} vertexCursor->v.ob[0] = nextX2;
					vertexCursor->v.ob[1] = nextY2;
					vertexCursor->v.ob[2] = nextZ2;
					vertexCursor->v.flag = 0;
					vertexCursor->v.tc[0] = texCoord;
					vertexCursor->v.tc[1] = 0;
					vertexCursor->v.cn[0] = red;
					vertexCursor->v.cn[1] = green;
					vertexCursor->v.cn[2] = blue;
					vertexCursor->v.cn[3] = 0xFF;
					vertexCursor++;
					gSPVertex(displayListCursor++, K0_TO_PHYS(&vertexCursor[-4]), 4, 0);
					gSP2Triangles(displayListCursor++, 0, 1, 3, 0, 2, 3, 1, 0);
					D_80156EDA += 4;
					curX2 = nextX;
					if (0)
					{
					}
					curY2 = nextY;
					if (0)
					{
					}
					curZ2 = nextZ;
					/* Keep the display-list cursor referenced in this carry block. */
					curX = nextX2; if (displayListCursor) {} if (0) {}
					if (0)
					{
					}
					curY = nextY2;
					if (0)
					{
					}
					curZ = nextZ2;
				}
				index = nextIndex;
			} while ((u32)nextIndex != (u32)-5 && index != -6);
		}
	}
}

// US (func_800D249C_E144C)
s16 CreateBuildingFireAndSmokeRingEffect(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6, u8 arg7) {
	Unk80154318Entry *child;
	Unk80154318Entry *entry;
	s16 sp26;
	s16 child_idx;
	s8 *loop_base;
	s32 s0;

	sp26 = AllocateDoubleEffectUnit(0xB, 1);
	if (sp26 != -3) {
		entry = &effectUnits[sp26];
		child_idx = entry->unk4;
		child = &effectUnits[child_idx];
		entry->unk2 = arg3;
		entry->unk8 = arg0;
		entry->unkA = arg1;
		entry->unkC = arg2;
		entry->unkE = 0xF5;
		entry->unkF = 0;
		*(s16*)&entry->unk10 = arg6;
		*(u8*)&entry->unk12 = arg7;
		child->unk2 = 0;
		loop_base = (s8*)&child->unk8;
		child->unk8 = arg4;
		child->unkA = arg5;
		for (s0 = 0; s0 < 8; s0 = (s0 + 1) & 0xFF) {
			loop_base[s0 + 4] = (s8)(func_800038E0_44E0() % 16);
		}
	}
	return sp26;
}

void func_800D25A4_E1554(s16 arg0) {
	effectUnits[arg0].unkF = 1;
}

void func_800D25D0_E1580(void) {
	s16 index;
	s16 linkedIndex;
	s32 sliceIndex;
	s32 dx;
	s32 dz;
	s32 distance;
	s32 width;
	s32 randomX;
	s32 cachedDistance;
	s32 randomZ;
	s32 randomLife;
	s16 height;
	u8 opacity;
	VehicleInstance *vehicle;
	VehicleInstance *otherVehicle;
	RingEmitterState *ring;
	Unk80154318Entry *entry;
	Unk80154318Entry *linkedEntry;
	RingVisualState *visual;

	index = D_80154282;
	if ((index == -5) || (index == -6)) {
		FreeAllEffectUnits(0xB, 1);
		return;
	}

	if (index != -5) {
		if (index == -6) {
			return;
		}
	} else {
		return;
	}

	do {
		entry = &effectUnits[index];
		linkedIndex = entry->unk4;
		visual = &entry->ringVisual;
		if (entry->unkF != 0) {
			vehicle = D_80052B34;
			dx = (vehicle->positionX - visual->positionVector.x) >> 2;
			dz = (vehicle->positionZ - visual->positionVector.z) >> 2;
			distance = (dx * dx) + (dz * dz);
			cachedDistance = distance;
			ring = (RingEmitterState *)(s32)effectUnits[linkedIndex].payload;

			width = ring->width;
			if ((f64)distance < ((f64)(width * width) / 12.0)) {
				func_80124118_1330C8(vehicle, 0x14);
				vehicle = D_80052B34;
			}
			otherVehicle = D_8013FD78_14ED28;
			if ((otherVehicle != vehicle) && (otherVehicle->flags & 0x8000)) {
				dx = (otherVehicle->positionX - visual->positionVector.x) >> 2;
				dz = (otherVehicle->positionZ - visual->positionVector.z) >> 2;

				width = ring->width;
				distance = (dx * dx) + (dz * dz);
				cachedDistance = distance;
				if ((f64)distance < ((f64)(width * width) / 12.0)) {
					func_80124118_1330C8(otherVehicle, 0x14);
				}
			}
		}

		opacity = visual->opacity;
		linkedEntry = &effectUnits[linkedIndex];
		ring = (RingEmitterState *)(s32)linkedEntry->payload;
		if (opacity >= 3) {
			visual->opacity = opacity - 3;
		}

		sliceIndex = 0;
		do {
			if (++ring->textureSlices[sliceIndex] >= 0x10) {
				ring->textureSlices[sliceIndex] = 0;
			}
			sliceIndex = (sliceIndex + 1) & 0xFF;
		} while (sliceIndex < 8);

		if (visual->paletteIndex == 0) {
			func_80137368_146318(visual->positionVector.x, visual->positionVector.y, visual->positionVector.z, 2, index);
		} else if ((visual->paletteIndex == 1) && (cachedDistance < 0x1E8480)) {
			func_801371B8_146168(visual, 0x10, visual->positionVector.x, visual->positionVector.y, visual->positionVector.z, 0.5f);
			if (!(D_80052A8C & 3)) {
				func_801371B8_146168(0, 0xEB, visual->positionVector.x, visual->positionVector.y, visual->positionVector.z, 0.4f);
			}
			if (!(D_80052A8C & 1)) {
				func_80135D44_144CF4(visual->positionVector.x, visual->positionVector.y, visual->positionVector.z, 3.0f);
			}
		}

		if (visual->paletteIndex == 0) {
			linkedEntry->unk2 = (entry->unk2 * (0xFF - visual->opacity)) / 255;
			randomX = func_800038E0_44E0() & 0xFFFF;
			randomZ = func_800038E0_44E0() & 0xFFFF;
			randomLife = func_800038E0_44E0();
			width = ring->width;
			height = ring->height;
			AllocateGenericFlatEffect(((randomX % (width * 2)) + visual->positionVector.x) - width,
				((linkedEntry->unk2 / 2) + visual->positionVector.y),
				((randomZ % (height * 2)) + visual->positionVector.z) - height,
				0xB,
				(randomLife % 15) + 0xF);
		} else {
			linkedEntry->unk2 = entry->unk2;
		}

		index = effectUnits[linkedIndex].unk4;
	} while (index != -5 && index != -6);
}

void func_800D2AB0_E1A60(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, u8 arg6, u8 arg7) {

	gDPPipeSync(displayListCursor++);
	gDPLoadTextureBlock_4b(displayListCursor++, K0_TO_PHYS(D_1007A70[arg6]), G_IM_FMT_I, 32, 32, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
	gDPPipeSync(displayListCursor++);

	vertexCursor->v.ob[0] = (f32)arg0;
	vertexCursor->v.ob[1] = (f32)arg5;
	vertexCursor->v.ob[2] = (f32)arg2;
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = 0x80;
	vertexCursor->v.tc[1] = 0;
	vertexCursor->v.cn[0] = D_8013E108_14D0B8.colors[arg7][0];
	vertexCursor->v.cn[1] = D_8013E108_14D0B8.colors[arg7][1];
	vertexCursor->v.cn[2] = D_8013E108_14D0B8.colors[arg7][2];
	vertexCursor->v.cn[3] = D_8013E108_14D0B8.colors[arg7][3];

	vertexCursor++;
	vertexCursor->v.ob[0] = (f32)arg1;
	vertexCursor->v.ob[1] = (f32)arg5;
	vertexCursor->v.ob[2] = (f32)arg3;
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = 0x780;
	vertexCursor->v.tc[1] = 0;
	vertexCursor->v.cn[0] = D_8013E108_14D0B8.colors[arg7][0];
	vertexCursor->v.cn[1] = D_8013E108_14D0B8.colors[arg7][1];
	vertexCursor->v.cn[2] = D_8013E108_14D0B8.colors[arg7][2];
	vertexCursor->v.cn[3] = D_8013E108_14D0B8.colors[arg7][3];

	vertexCursor++;
	vertexCursor->v.ob[0] = (f32)arg1;
	vertexCursor->v.ob[1] = (f32)arg4;
	vertexCursor->v.ob[2] = (f32)arg3;
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = 0x780;
	vertexCursor->v.tc[1] = 0x800;
	vertexCursor->v.cn[0] = D_8013E108_14D0B8.colors[arg7][4];
	vertexCursor->v.cn[1] = D_8013E108_14D0B8.colors[arg7][5];
	vertexCursor->v.cn[2] = D_8013E108_14D0B8.colors[arg7][6];
	vertexCursor->v.cn[3] = D_8013E108_14D0B8.colors[arg7][7];

	vertexCursor++;
	vertexCursor->v.ob[0] = (f32)arg0;
	vertexCursor->v.ob[1] = (f32)arg4;
	vertexCursor->v.ob[2] = (f32)arg2;
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = 0x80;
	vertexCursor->v.tc[1] = 0x800;
	vertexCursor->v.cn[0] = D_8013E108_14D0B8.colors[arg7][4];
	vertexCursor->v.cn[1] = D_8013E108_14D0B8.colors[arg7][5];
	vertexCursor->v.cn[2] = D_8013E108_14D0B8.colors[arg7][6];
	vertexCursor->v.cn[3] = D_8013E108_14D0B8.colors[arg7][7];

	vertexCursor++;
	gSPVertex(displayListCursor++, K0_TO_PHYS(vertexCursor - 4), 4, 0);
	gSP2Triangles(displayListCursor++, 0, 1, 3, 0, 3, 1, 2, 0);
}

void func_800D2ECC_E1E7C(void) {
	s16 index;
	s16 linkedIndex;
	RingVisualState *visual;
	RingEmitterState *ring;
	u8 slice;
	s8 color[3];
	s16 screenPosition[2];

	index = D_80154282;

	gDPPipeSync(displayListCursor++);
	gDPSetCombineLERP(displayListCursor++, 0, 0, 0, SHADE, TEXEL0, 0, SHADE, 0, 0, 0, 0, SHADE, TEXEL0, 0, SHADE, 0);
	gDPPipeSync(displayListCursor++);

	if ((index == -5) || (index == -6)) {
		return;
	}

	do {
		linkedIndex = effectUnits[index].unk4;
		if (func_800B93AC_C835C(effectUnits[index].unk8, effectUnits[index].unkC, (effectUnits[linkedIndex].unkA + effectUnits[linkedIndex].unk8) & 0xFFFF, (D_80047954 * 4.0f),
			(D_8004795C * 4.0f), 0x4000 - cameraViewYaw) != 0) {
			slice = 0;
			ring = (RingEmitterState *)(s32)effectUnits[linkedIndex].payload;
			visual = (RingVisualState *)(s32)effectUnits[index].payload;
			func_800D2AB0_E1A60((visual->positionVector.x - (ring->width / 2)), (visual->positionVector.x + (ring->width / 2)), (visual->positionVector.z + ring->height),
				(visual->positionVector.z + ring->height), visual->positionVector.y, effectUnits[linkedIndex].unk2 + visual->positionVector.y, ring->textureSlices[slice], visual->paletteIndex);
			slice++;
			func_800D2AB0_E1A60((visual->positionVector.x + (ring->width / 2)), (visual->positionVector.x + ring->width),
				(visual->positionVector.z + ring->height), (visual->positionVector.z + (ring->height / 2)), visual->positionVector.y,
				effectUnits[linkedIndex].unk2 + visual->positionVector.y, ring->textureSlices[slice], visual->paletteIndex);
			slice++;
			func_800D2AB0_E1A60((visual->positionVector.x + ring->width), (visual->positionVector.x + ring->width), (visual->positionVector.z + (ring->height / 2)),
				(visual->positionVector.z - (ring->height / 2)), visual->positionVector.y, effectUnits[linkedIndex].unk2 + visual->positionVector.y, ring->textureSlices[slice],
				visual->paletteIndex);
			slice++;
			func_800D2AB0_E1A60((visual->positionVector.x + ring->width), (visual->positionVector.x + (ring->width / 2)),
				(visual->positionVector.z - (ring->height / 2)), (visual->positionVector.z - ring->height), visual->positionVector.y,
				effectUnits[linkedIndex].unk2 + visual->positionVector.y, ring->textureSlices[slice], visual->paletteIndex);
			slice++;
			func_800D2AB0_E1A60((visual->positionVector.x + (ring->width / 2)), (visual->positionVector.x - (ring->width / 2)), (visual->positionVector.z - ring->height),
				(visual->positionVector.z - ring->height), visual->positionVector.y, effectUnits[linkedIndex].unk2 + visual->positionVector.y,
				ring->textureSlices[slice], visual->paletteIndex);
			slice++;
			func_800D2AB0_E1A60((visual->positionVector.x - (ring->width / 2)), (visual->positionVector.x - ring->width),
				(visual->positionVector.z - ring->height), (visual->positionVector.z - (ring->height / 2)), visual->positionVector.y,
				effectUnits[linkedIndex].unk2 + visual->positionVector.y, ring->textureSlices[slice], visual->paletteIndex);
			slice++;
			func_800D2AB0_E1A60((visual->positionVector.x - ring->width), (visual->positionVector.x - ring->width), (visual->positionVector.z - (ring->height / 2)),
				(visual->positionVector.z + (ring->height / 2)), visual->positionVector.y, effectUnits[linkedIndex].unk2 + visual->positionVector.y,
				ring->textureSlices[slice], visual->paletteIndex);
			slice++;
			func_800D2AB0_E1A60((visual->positionVector.x - ring->width), (visual->positionVector.x - (ring->width / 2)),
				(visual->positionVector.z + (ring->height / 2)), (visual->positionVector.z + ring->height), visual->positionVector.y,
				effectUnits[linkedIndex].unk2 + visual->positionVector.y, ring->textureSlices[slice], visual->paletteIndex);
			color[0] = D_8013E108_14D0B8.colors[visual->paletteIndex][0] - (func_800038E0_44E0() % 0x1E);
			color[1] = D_8013E108_14D0B8.colors[visual->paletteIndex][1] - (func_800038E0_44E0() % 0x1E);
			color[2] = D_8013E108_14D0B8.colors[visual->paletteIndex][2] - (func_800038E0_44E0() % 0x1E);
			screenPosition[0] = visual->positionVector.x;
			screenPosition[1] = visual->positionVector.z;
			func_800B2354_C1304(screenPosition, color, ring->width, 0x200);
		}
		index = effectUnits[linkedIndex].unk4;
	} while (index != -5 && index != -6);
}

void func_800D3614_E25C4(u8 arg0) {
	s16 index = D_80154282;

	if (index == -5 || index == -6) {
		return;
	}

	while (1) {
		if (*(s16*)&effectUnits[index].unk10 == arg0) {
			BuildingInstance *inst = &buildingInstances[arg0];
			u32 shifted;
			u32 value;

			FreeDoubleEffectUnit(index, 0xB, 1);
			value = inst->packedFlags;
			shifted = value >> 0xC;
			inst->packedFlags = (((shifted & ~0x10) ^ shifted) << 0xC) ^ value;
			return;
		}

		index = effectUnits[index].unk4;
		index = effectUnits[index].unk4;
		if (index == -5 || index == -6) {
			return;
		}
	}
}

void func_800D36EC_E269C(void) {
	s16 temp_s3;
	s16 var_v0;
	s32 temp_s1;
	s32 temp_s2;
	s32 temp_s4;
	s32 temp_s5;
	s32 temp_s7;
	u8 temp_v0;
	s32 temp_v1;
	s32 temp_fp;
	s32 lastRandom;
	Unk80052B40 *position;
	UnkFC8E8Entry *temp_s0_2;

	var_v0 = D_8015429A;
	temp_fp = 0x1E;
	if (currentShieldWallIndex == 2) {
		if ((var_v0 == -5) || (var_v0 == -6)) {
			FreeAllEffectUnits(0xD, 1);
			return;
		}
		if ((var_v0 != -5) && (var_v0 != -6)) {
			do {
				temp_s3 = effectUnits[var_v0].unk2;
				if (func_800B93AC_C835C(effectUnits[var_v0].unk8, effectUnits[var_v0].unkC, temp_s3 & 0xFFFF, (D_80047954 * 4.0f),
					(D_8004795C * 4.0f), 0x4000 - cameraViewYaw) != 0) {
					if ((func_800038E0_44E0() % 20) < 4) {
						temp_s2 = func_800038E0_44E0() & 0xFFFF;
						temp_s1 = func_800038E0_44E0() & 0xFFFF;
						lastRandom = func_800038E0_44E0();
						position = (Unk80052B40 *)(s32)effectUnits[var_v0].payload;
						temp_v1 = temp_s3 / 2;
						temp_v0 = AllocateGenericFlatEffect((((temp_s2 % temp_s3) + position->unk0) - temp_v1), (position->unk2 + 0xA),
							(((temp_s1 % temp_s3) + position->unk4) - temp_v1), 3,
							((lastRandom % temp_s3) / 4) + 0x28);
						if (temp_v0 != 0xFF) {
							temp_s0_2 = &D_80156EF0[temp_v0];
							temp_s0_2->unk6 = ((func_800038E0_44E0() % temp_fp) + 0x50);
							temp_s0_2->unk7 = ((func_800038E0_44E0() % temp_fp) + 0x50);
							temp_s0_2->unk8 = ((func_800038E0_44E0() % temp_fp) + 0x50);
							temp_s0_2->unk11 = 4;
						}
					}
					if ((func_800038E0_44E0() % 60) < 5) {
						position = (Unk80052B40 *)(s32)effectUnits[var_v0].payload;
						temp_s7 = func_800038E0_44E0() & 0xFFFF;
						temp_s4 = func_800038E0_44E0() & 0xFFFF;
						temp_s5 = func_800038E0_44E0() & 0xFFFF;
						temp_s2 = func_800038E0_44E0() & 0xFFFF;
						temp_s1 = func_800038E0_44E0() & 0xFFFF;
						lastRandom = func_800038E0_44E0();
						CreateSpurtEffect(position->unk0, (position->unk2 + 0xA), position->unk4, ((temp_s7 % 160) - 0x50),
							(temp_s4 % 45) + 0x50, (temp_s5 % 160) - 0x50, (temp_s2 % temp_fp) + 0x32,
							5, (temp_s1 % 12) + 8, (lastRandom % 50) + 0x28, 0xFF,
							0x5A, 0x1E, 0xFA);
						if ((func_800038E0_44E0() % 20) < 0xF) {
							temp_s1 = func_800038E0_44E0() & 0xFFFF;
							lastRandom = func_800038E0_44E0();
							CreateExplosionChunk(position->unk0, (position->unk2 + 0xA), position->unk4, ((temp_s1 % 20) + 0x14), -8,
								(lastRandom % temp_s3) + temp_s3, D_A003F40, 3);
						}
					}
				}
				var_v0 = effectUnits[var_v0].unk4;
			} while (var_v0 != -5 && var_v0 != -6);
		}
	}
}

// US (func_800D3C88_E2C38)
s16 CreateColoredLightningWithContactSparkEffect(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5) {
	s32 dummy;
	s16 slot;

	slot = AllocateEffectUnit(0xE, 1);
	if (slot != -3) {
		effectUnits[slot].unk2 = 6;
		effectUnits[slot].unk8 = arg0;
		effectUnits[slot].unkA = arg1;
		effectUnits[slot].unkC = arg2;
		effectUnits[slot].unk14 = 0;
		*(s16*)&effectUnits[slot].unkE = arg3;
		*(s16*)&effectUnits[slot].unk10 = arg4;
		effectUnits[slot].unk12 = arg5;
		AllocateGenericFlatEffect(arg0, arg1, arg2, 0xD, 0x19);
	}
	return slot;
}

void func_800D3D40_E2CF0(void) {
	s16 var_s0;
	s16 temp_s1;
	u8 *p;

	var_s0 = D_801542A6;
	if (var_s0 == -5 || var_s0 == -6) {
		FreeAllEffectUnits(0xE, 1);
		return;
	}
	while (var_s0 != -5 && var_s0 != -6) {
		p = (u8 *)&effectUnits[var_s0].unk8;
		if (effectUnits[var_s0].unk14 == 9) {
			temp_s1 = effectUnits[var_s0].unk4;
			FreeEffectUnit(var_s0, 0xE, 1);
			var_s0 = temp_s1;
		} else {
			p[0xC] = (u8)(p[0xC] + 1);
			var_s0 = effectUnits[var_s0].unk4;
		}
	}
}

void func_800D3E3C_E2DEC(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, u8 arg6) {
	s32 temp;
	u8 c0;
	u8 c1;
	u8 c2;

	gDPPipeSync(displayListCursor++);
	gDPSetCombineLERP(displayListCursor++, 0, 0, 0, SHADE, TEXEL0, 0, SHADE, 0, 0, 0, 0, SHADE, TEXEL0, 0, SHADE, 0);
	gDPPipeSync(displayListCursor++);
	gDPPipeSync(displayListCursor++);

	gDPLoadTextureBlock_4b(displayListCursor++, K0_TO_PHYS(&D_100B4F0[(func_800038E0_44E0() % 4) << 9]), G_IM_FMT_I, 32, 32, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
	gDPPipeSync(displayListCursor++);

	c0 = (func_800038E0_44E0() % 55) + 0xC8;
	c1 = (func_800038E0_44E0() % 55) + 0x32;
	c2 = (func_800038E0_44E0() % 55) + 0x82;

	temp = func_800038E0_44E0() % 15;
	temp += arg0;
	vertexCursor->v.ob[0] = temp + 0x14;
	temp = func_800038E0_44E0() % 15;
	temp += arg1;
	vertexCursor->v.ob[1] = temp + 0x14;
	temp = func_800038E0_44E0() % 15;
	temp += arg2;
	vertexCursor->v.ob[2] = temp + 0x14;
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = 0;
	vertexCursor->v.tc[1] = 0;
	vertexCursor->v.cn[0] = c0;
	vertexCursor->v.cn[1] = c1;
	vertexCursor->v.cn[2] = c2;
	vertexCursor->v.cn[3] = arg6;

	vertexCursor++;
	temp = func_800038E0_44E0() % 15;
	vertexCursor->v.ob[0] = (arg0 - temp) - 0x14;
	temp = func_800038E0_44E0() % 15;
	vertexCursor->v.ob[1] = (arg1 - temp) - 0x14;
	temp = func_800038E0_44E0() % 15;
	vertexCursor->v.ob[2] = (arg2 - temp) - 0x14;
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = 0;
	vertexCursor->v.tc[1] = 0x800;
	vertexCursor->v.cn[0] = c0;
	vertexCursor->v.cn[1] = c1;
	vertexCursor->v.cn[2] = c2;
	vertexCursor->v.cn[3] = arg6;

	vertexCursor++;
	temp = func_800038E0_44E0() % 15;
	temp += arg3;
	vertexCursor->v.ob[0] = temp + 0x14;
	temp = func_800038E0_44E0() % 15;
	temp += arg4;
	vertexCursor->v.ob[1] = temp + 0x14;
	temp = func_800038E0_44E0() % 15;
	temp += arg5;
	vertexCursor->v.ob[2] = temp + 0x14;
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = 0x800;
	vertexCursor->v.tc[1] = 0x800;
	vertexCursor->v.cn[0] = c0;
	vertexCursor->v.cn[1] = c1;
	vertexCursor->v.cn[2] = c2;
	vertexCursor->v.cn[3] = arg6;

	vertexCursor++;
	temp = func_800038E0_44E0() % 15;
	vertexCursor->v.ob[0] = (arg3 - temp) - 0x14;
	temp = func_800038E0_44E0() % 15;
	vertexCursor->v.ob[1] = (arg4 - temp) - 0x14;
	temp = func_800038E0_44E0() % 15;
	vertexCursor->v.ob[2] = (arg5 - temp) - 0x14;
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = 0x800;
	vertexCursor->v.tc[1] = 0;
	vertexCursor->v.cn[0] = c0;
	vertexCursor->v.cn[1] = c1;
	vertexCursor->v.cn[2] = c2;
	vertexCursor->v.cn[3] = arg6;

	vertexCursor++;
	gSPVertex(displayListCursor++, K0_TO_PHYS(&vertexCursor[-4]), 4, 0);
	gSP2Triangles(displayListCursor++, 0, 1, 3, 0, 2, 3, 1, 0);
}

void func_800D45B4_E3564(void) {
	s16 index;

	index = D_801542A6;
	while (index != -5 && index != -6) {
		s16 dx;
		s16 dy;
		s16 dz;
		s16 quarterY;
		s16 scaleX;
		s16 scaleZ;
		u8 alpha;
		s16 sinVal;
		s16 cosVal;
		s16 stepZ;
		s16 stepX;
		Unk80154318Entry *entry;
		EffectPositionPair *points;

		entry = &effectUnits[index];
		points = &entry->positionPair;

		dx = (entry->previousPosition[0] - entry->unk8);
		dy = (entry->previousPosition[1] - entry->unkA);
		dz = (entry->unk12 - entry->unkC);
		alpha = 0xFF;
		alpha -= entry->unk14 * 0x12;

		cosVal = coss(0x888);
		sinVal = sins(0x888);

		stepZ = (dz / 4);
		stepX = (dx / 4);

		scaleX = ((((f32)sinVal * (1.0 / 32768.0)) * stepZ) + (stepX * ((f32)cosVal * (1.0 / 32768.0))));
		cosVal = coss(0x888);
		sinVal = sins(0x888);
		scaleZ = ((stepZ * ((f32)cosVal * (1.0 / 32768.0))) - (((f32)sinVal * (1.0 / 32768.0)) * stepX));

		func_800D3E3C_E2DEC(points->positionVector.x, points->positionVector.y, points->positionVector.z, points->previousPositionVector.x, points->previousPositionVector.y, points->previousPositionVector.z, alpha);

		quarterY = (dy / 4);
		func_800D3E3C_E2DEC(points->positionVector.x, points->positionVector.y, points->positionVector.z, scaleX + points->positionVector.x, quarterY + points->positionVector.y, scaleZ + points->positionVector.z, alpha);
		func_800D3E3C_E2DEC(points->previousPositionVector.x, points->previousPositionVector.y, points->previousPositionVector.z, scaleX + points->positionVector.x, quarterY + points->positionVector.y, scaleZ + points->positionVector.z, alpha);

		cosVal = coss(0xF778);
		sinVal = sins(0xF778);
		scaleX = ((((f32)sinVal * (1.0 / 32768.0)) * stepZ) + (stepX * ((f32)cosVal * (1.0 / 32768.0))));
		cosVal = coss(0xF778);
		sinVal = sins(0xF778);
		scaleZ = ((stepZ * ((f32)cosVal * (1.0 / 32768.0))) - (((f32)sinVal * (1.0 / 32768.0)) * stepX));

		func_800D3E3C_E2DEC(points->positionVector.x, points->positionVector.y, points->positionVector.z, scaleX + points->positionVector.x, quarterY + points->positionVector.y, scaleZ + points->positionVector.z, alpha);
		func_800D3E3C_E2DEC(points->previousPositionVector.x, points->previousPositionVector.y, points->previousPositionVector.z, scaleX + points->positionVector.x, quarterY + points->positionVector.y, scaleZ + points->positionVector.z, alpha);

		index = effectUnits[index].unk4;
	}
}

// US (func_800D49CC_E397C)
s16 CreateLargeGlowingSparkEffect(s16 arg0, s16 arg1, s16 arg2) {
	s32 padStack;
	s16 slot;
	Unk80154318Entry *entry;

	slot = AllocateEffectUnit(0xF, 1);
	if (slot != -3) {
		entry = &effectUnits[slot];
		entry->unk2 = 6;
		entry->unk8 = arg0;
		entry->unkA = arg1;
		entry->unkC = arg2;
		*(s16 *)&entry->unkE = arg0;
		*(s16 *)&entry->unk10 = arg1;
		entry->unk12 = arg2;
		entry->unk14 = 0;
		AllocateGenericFlatEffect(arg0, arg1, arg2, 0xD, 0x1E);
	}
	return slot;
}

void func_800D4A78_E3A28(s16 arg0) {
	if (arg0 != -3) {
		FreeEffectUnit(arg0, 0xF, 1);
	}
}

// Update ring weapon bullet?
// US func_800D4AB0_E3A60 (src: GUESS, high)
void UpdateRingWeaponBullet(s16 arg0, s16 arg1, s16 arg2, s16 arg3) {
	if (arg0 != -3) {
		Unk80154318Entry *entry = &effectUnits[arg0];
		if (entry->unk0 & 1) {
			*(s16*)&entry->unkE = arg1;
			*(s16*)&entry->unk10 = arg2;
			entry->unk12 = arg3;
			return;
		}
	}
}

void func_800D4B44_E3AF4(void) {
	s16 index;

	index = D_801542B2;
	if (index == -5 || index == -6) {
		FreeAllEffectUnits(0xF, 1);
		return;
	}
	
	while (index != -5 && index != -6) {
		effectUnits[index].unk14++;
		func_80137368_146318(effectUnits[index].unk8, effectUnits[index].unkA, effectUnits[index].unkC, 0xC, index);
		index = effectUnits[index].unk4;
	}
}

void func_800D4C10_E3BC0(void) {
	Vec3f spFC;
	Vec3f spF0;
	Vec3f spE4;
	f32 distance = 0.0f;
	u8 (*palette)[3];
	s16 index;
	s16 cosVal;

	index = D_801542B2;
	palette = D_8013DFA8_14CF58;
	while (index != -5 && index != -6) {

		f32 len;
		f32 segLen;
		f32 x;
		f32 y;
		f32 z;
		s16 radius;
		s16 yLo;
		u8 steps;
		u8 i;
		u8 c0;
		u8 c1;
		u8 c2;
		u8 alpha;
		u8 mod;

		spFC.x = (f32)(effectUnits[index].positionPair.previousPosition[0] - effectUnits[index].positionPair.position[0]);
		spFC.y = (f32)(effectUnits[index].positionPair.previousPosition[1] - effectUnits[index].positionPair.position[1]);
		spFC.z = (f32)(effectUnits[index].positionPair.previousPosition[2] - effectUnits[index].positionPair.position[2]);
		len = sqrtf((spFC.x * spFC.x) + (spFC.y * spFC.y) + (spFC.z * spFC.z));

		if (len == 0.0f) {
			index = effectUnits[index].unk4;
			continue;
		}

		cosVal = coss(0x4000);
		spE4.x = (f32)((((f32)sins(0x4000) * (1.0 / 32768.0)) * spFC.z) +
			((spFC.x) * ((f32)cosVal * (1.0 / 32768.0))));
		cosVal = coss(0x4000);
		spE4.z = (f32)(((spFC.z) * ((f32)cosVal * (1.0 / 32768.0))) -
			(((f32)sins(0x4000) * (1.0 / 32768.0)) * spFC.x));

		spE4.y = 0.0f;
		NormalizeOutsideVec3f(&spE4, &spE4);
		NormalizeOutsideVec3f(&spFC, &spF0);
		MultiplyOutsideVec3fByScalar(40.0f, &spF0, &spF0);
		segLen = sqrtf((spF0.x * spF0.x) + (spF0.y * spF0.y) + (spF0.z * spF0.z));

		x = ((EffectPositionPair *)(s32)&effectUnits[index].positionPair)->previousPosition[0];
		y = ((EffectPositionPair *)(s32)&effectUnits[index].positionPair)->previousPosition[1];
		z = ((EffectPositionPair *)(s32)&effectUnits[index].positionPair)->previousPosition[2];
		gDPSetCombineLERP(displayListCursor++, 0, 0, 0, SHADE, TEXEL0, 0, SHADE, 0, 0, 0, 0, SHADE, TEXEL0, 0, SHADE, 0);
		gDPLoadTextureBlock_4b(displayListCursor++, K0_TO_PHYS(D_100DC00), G_IM_FMT_I, 32, 32, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
		gDPPipeSync(displayListCursor++);

		steps = len / segLen;
		if (steps >= 0xA) {
			steps = 9;
		}

		i = 0;
		radius = (s16)((steps * 8) + 0xA);
		if (steps > 0) {
			do {
				x -= spF0.x;
				y -= spF0.y;
				z -= spF0.z;

				distance += segLen;
				mod = i % 3;
				c0 = palette[mod][0];
				c1 = palette[mod][1];
				c2 = palette[mod][2];
				alpha = (i * (0x96 / steps)) + 0x64;

				vertexCursor->v.ob[0] = (((f32)radius * spE4.x) + x);
				yLo = ((f32)radius + y);
				vertexCursor->v.ob[1] = yLo;
				vertexCursor->v.ob[2] = (((f32)radius * spE4.z) + z);
				vertexCursor->v.flag = 0;
				vertexCursor->v.tc[0] = 0;
				vertexCursor->v.tc[1] = 0;
				vertexCursor->v.cn[0] = c0;
				vertexCursor->v.cn[1] = c1;
				vertexCursor->v.cn[2] = c2;
				vertexCursor->v.cn[3] = alpha;
				vertexCursor++;

				vertexCursor->v.ob[0] = (x - ((f32)radius * spE4.x));
				vertexCursor->v.ob[1] = yLo;
				vertexCursor->v.ob[2] = (z - ((f32)radius * spE4.z));
				vertexCursor->v.flag = 0;
				vertexCursor->v.tc[0] = 0x800;
				vertexCursor->v.tc[1] = 0;
				vertexCursor->v.cn[0] = c0;
				vertexCursor->v.cn[1] = c1;
				vertexCursor->v.cn[2] = c2;
				vertexCursor->v.cn[3] = alpha;
				vertexCursor++;

				vertexCursor->v.ob[0] = (x - ((f32)radius * spE4.x));
				vertexCursor->v.ob[1] = (y - (f32)radius);
				vertexCursor->v.ob[2] = (z - ((f32)radius * spE4.z));
				vertexCursor->v.flag = 0;
				vertexCursor->v.tc[0] = 0x800;
				vertexCursor->v.tc[1] = 0x800;
				vertexCursor->v.cn[0] = c0;
				vertexCursor->v.cn[1] = c1;
				vertexCursor->v.cn[2] = c2;
				vertexCursor->v.cn[3] = alpha;
				vertexCursor++;

				vertexCursor->v.ob[0] = (((f32)radius * spE4.x) + x);
				vertexCursor->v.ob[1] = (y - (f32)radius);
				vertexCursor->v.ob[2] = (((f32)radius * spE4.z) + z);
				vertexCursor->v.flag = 0;
				vertexCursor->v.tc[0] = 0;
				vertexCursor->v.tc[1] = 0x800;
				vertexCursor->v.cn[0] = c0;
				vertexCursor->v.cn[1] = c1;
				vertexCursor->v.cn[2] = c2;
				vertexCursor->v.cn[3] = alpha;
				vertexCursor++;

				gSPVertex(displayListCursor++, K0_TO_PHYS(&vertexCursor[-4]), 4, 0);
				gSP2Triangles(displayListCursor++, 0, 1, 3, 0, 2, 3, 1, 0);

				radius -= 8;
				if (radius <= 0) {
					radius = 1;
				}
				++i;
			} while (i < steps);
		}

		index = effectUnits[index].unk4;
	}
}

// US func_800D5424_E43D4 (src: GUESS, high)
s16 CreateTripleSpinner(s16 arg0, s16 arg1, s16 arg2, u8 arg3, u8 arg4, u8 arg5) {
	u8 *base;
	s32 pad;
	s16 sp2E;
	s16 sp2C;

	sp2E = AllocateDoubleEffectUnit(0x10, 1);
	sp2C = effectUnits[sp2E].unk4;
	if (sp2E != -3) {
		effectUnits[sp2E].unk2 = 1;
		effectUnits[sp2E].spinnerMotion.step[0] = 2;
		effectUnits[sp2E].spinnerMotion.step[1] = 1;
		effectUnits[sp2E].spinnerMotion.step[2] = 2;
		effectUnits[sp2E].unk8 = arg0;
		effectUnits[sp2E].unkA = arg1;
		effectUnits[sp2E].unkC = arg2;
		base = (u8 *)(s32)effectUnits[sp2E].payload;
		base[9] = CreateSpinnerTrailEffect(arg0, arg1, arg2, arg3, arg4, arg5);
		base[10] = CreateSpinnerTrailEffect(arg0, arg1, arg2, arg3, arg4, arg5);
		base[11] = CreateSpinnerTrailEffect(arg0, arg1, arg2, arg3, arg4, arg5);
		base = (u8 *)(s32)&effectUnits[sp2C].spinnerState;
		((SpinnerParentState *)base)->angle = 0;
		((SpinnerParentState *)base)->color[0] = arg3;
		((SpinnerParentState *)base)->color[1] = arg4;
		((SpinnerParentState *)base)->color[2] = arg5;
	}
	return sp2E;
}

// US func_800D5588_E4538 (src: GUESS, high)
void KillTripleSpinner(s16 arg0) {
	if (arg0 != -3) {
		FreeDoubleEffectUnit(arg0, 0x10, 1);
	}
}

// Update triple spinner?
// US func_800D55C0_E4570 (src: GUESS, high)
void UpdateTripleSpinner(s16 arg0, s16 arg1, s16 arg2, s16 arg3) {
	Unk80154318Entry *entry;

	if (arg0 != -3) {
		entry = &effectUnits[arg0];
		if (entry->unk0 & 1) {
			entry->unkE = (u8)(arg1 - entry->unk8);
			entry->unkF = (u8)(arg2 - entry->unkA);
			entry->unk10 = (u8)(arg3 - entry->unkC);
			entry->unk8 = arg1;
			entry->unkA = arg2;
			entry->unkC = arg3;
			return;
		}
	}
}

void func_800D5684_E4634(void) {
	s16 var_s1;

	var_s1 = D_801542BE;
	if (var_s1 == -5 || var_s1 == -6) {
		FreeAllEffectUnits(0x10, 1);
		return;
	}
	while (var_s1 != -5 && var_s1 != -6) {
		var_s1 = effectUnits[var_s1].unk4;
		effectUnits[var_s1].unk8 = (u16)effectUnits[var_s1].unk8 + 1;
		func_80137368_146318(effectUnits[var_s1].unk8, effectUnits[var_s1].unkA, effectUnits[var_s1].unkC, 0xB, var_s1);
		var_s1 = effectUnits[var_s1].unk4;
	}
}

void func_800D5760_E4710(s16 arg0, u16 arg1, s16 arg2, s16 arg3, u8 arg4) {
	s16 z;
	s16 y;
	s16 parent;
	s16 angleX;
	s32 selector;
	f32 sine;
	f32 scaleCos;
	f32 scaleSin;
	u32 dist;
	SpinnerParentState *parentState;
	Unk80154318Entry *entry[1];

	/* Preserve the unsigned angle conversion before the selector cache. */
	parentState = (SpinnerParentState *)(u16)arg3;
	selector = arg4;
	angleX = ((arg2 + (selector * 0x78)) << 0x10) / 360;
	parent = effectUnits[arg0].unk4;
	
	dist = arg1;
	scaleSin = (entry[0] = &effectUnits[arg0], (f32)(((f32)sins(angleX) * (1.0 / 32768.0)) * dist));
	scaleCos = (f32)(((f32)coss(angleX) * (1.0 / 32768.0)) * dist);
	angleX = ((f32)coss(arg3) * (1.0 / 32768.0)) * scaleSin;
	sine = (f32)sins(arg3);
	angleX += ((SpinnerMotionState *)(s32)&entry[0]->spinnerMotion)->position[0];
	y = (s32)scaleCos;
	y += ((SpinnerMotionState *)(s32)&entry[0]->spinnerMotion)->position[1];
	z = (s32)((sine * (1.0 / 32768.0)) * -scaleSin);
	z += ((SpinnerMotionState *)(s32)&entry[0]->spinnerMotion)->position[2];

	parentState = &effectUnits[parent].spinnerState;
	if (selector == 0) {
		AddSpinnerTrailPoint(((SpinnerMotionState *)(s32)&entry[0]->spinnerMotion)->unit[0], angleX, y, z, parentState->color[0], parentState->color[1], parentState->color[2]);
	} else if (selector == 1) {
		AddSpinnerTrailPoint(((SpinnerMotionState *)(s32)&entry[0]->spinnerMotion)->unit[1], angleX, y, z, parentState->color[0], parentState->color[1], parentState->color[2]);
	} else {
		AddSpinnerTrailPoint(((SpinnerMotionState *)(s32)&entry[0]->spinnerMotion)->unit[2], angleX, y, z, parentState->color[0], parentState->color[1], parentState->color[2]);
	}

	if (entry[0]->unk4 == -5) {
		D_80153BC4 = &D_80153B80;
		D_80153BC8 = 55.0f;
		D_80153BCC = 0xFF;
		D_80153BB8.x = angleX;
		D_80153BB8.y = y;
		D_80153BB8.z = z;
		func_800DB350_EA300();
	}
}

// US func_800D5AF4_E4AA4 (src: GUESS, high)
// EU func_800D5B24_E5604
void DrawTripleSpinnerEffects(void) {
	s16 angle;
	s16 curr;
	s16 next;
	s16 parentIndex;
	u16 radius;
	s8 xStep;
	s8 yStep;
	SpinnerMotionState *state;
	Unk80154318Entry *entry;
	Unk80154318Entry *parent;

	D_80153BCD = 0x20;
	D_80153BCE = 0x20;
	D_80153BC4 = &D_80153B80;
	D_80153BC8 = 55.0f;
	D_80153BCC = 0xFF;
	curr = D_801542BE;

	gDPLoadTextureBlock_4b(displayListCursor++, K0_TO_PHYS((((func_800038E0_44E0() % 8) << 9) + (u32) &D_100C700)), G_IM_FMT_I, 32, 32, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);

	while (curr != -5 && curr != -6) {
		entry = &effectUnits[curr];
		state = &entry->spinnerMotion;
		parentIndex = entry->unk4;
		parent = &effectUnits[parentIndex];

		radius = parent->spinnerState.age;
		radius <<= 2;
		if (radius >= 0x29) {
			radius = 0x28;
		}

		angle = (s16)(((u16)parent->unk8 * 15) % 360);
		xStep = state->step[0];
		if (xStep > 0) {
			yStep = state->step[2];
			if (yStep > 0) {
				next = (s16)(0x10000 - func_80003740_4340((f32)(xStep / yStep)));
			} else if (yStep < 0) {
				next = (s16)(func_80003740_4340((f32)(xStep / yStep)) + 0x8000);
			} else {
				next = -0x4000;
			}
		} else if (xStep < 0) {
			yStep = state->step[2];
			if (yStep > 0) {
				next = func_80003740_4340((f32)(xStep / yStep));
			} else if (yStep < 0) {
				next = (s16)(0x8000 - func_80003740_4340((f32)(xStep / yStep)));
			} else {
				next = 0x4000;
			}
		} else {
			yStep = state->step[2];
			if (yStep > 0) {
				next = 0;
			} else if (yStep < 0) {
				next = -0x8000;
			} else {
				return;
			}
		}

		if (gameplayMode == GAMEPLAY_MODE_NORMAL) {
			func_800D5760_E4710(curr, radius, angle, next, 0);
			func_800D5760_E4710(curr, radius, angle, next, 1);
			func_800D5760_E4710(curr, radius, angle, next, 2);
		}

		curr = parent->unk4;
	}
}

// US func_800D5FD4_E4F84 (src: GUESS, high)
u8 CreateSpinnerTrailEffect(s16 arg0, s16 arg1, s16 arg2, u8 arg3, u8 arg4, u8 arg5) {
	u8 slot;

	slot = AllocateDynamicEffect(6);
	if (slot != 0xFB) {
		AddSpinnerTrailPoint(slot, arg0, arg1, arg2, arg3, arg4, arg5);
		AddSpinnerTrailPoint(slot, arg0 + 2, arg1, arg2 + 2, arg3, arg4, arg5);
	}
	return slot;
}

// US func_800D6084_E5034 (src: GUESS, high)
void AddSpinnerTrailPoint(u8 arg0, s16 arg1, s16 arg2, s16 arg3, u8 arg4, u8 arg5, u8 arg6) {
	s16 temp_v0;
	Unk80154318Entry *temp_v1;

	if (arg0 < 0x1E && D_80154088[arg0].type == 6) {
		temp_v0 = AllocateEffectUnit(arg0, 0);
		if (temp_v0 != -3) {
			temp_v1 = &effectUnits[temp_v0];
			temp_v1->unk8 = arg1;
			temp_v1->unkA = arg2;
			temp_v1->unkC = arg3;
			temp_v1->unkE = arg4;
			temp_v1->unkF = arg5;
			temp_v1->unk10 = arg6;
			temp_v1->unk11 = 0xC8;
		}
	}
}

// effect type 8
// US func_800D6140_E50F0 (src: GUESS, high)
void UpdateSpinnerTrailEffect(u8 arg0) {
	EffectSlot *sfx = &D_80154088[arg0];
	s16 next = sfx->unk6;
	Unk80154318Entry *entry;

	if (next == -5 || next == -6) {
		FreeAllEffectUnits(arg0, 0);
		FreeEffect(arg0);
		return;
	}
	while (next != -5 && next != -6) {
		entry = &effectUnits[next];
		entry->unkE -= 3;
		entry->unkF -= 2;
		entry->unk10 -= 5;
		entry->unk11 -= 0xC;
		if ((u8)entry->unk11 < 0x14) {
			FreeEffectUnit(next, arg0, 0);
			if (sfx->numUints < 2) {
				FreeAllEffectUnits(arg0, 0);
				FreeEffect(arg0);
				return;
			}
		}
		next = entry->unk4;
	}
}

// US func_800D6290_E5240 (src: GUESS, high)
void DrawSpinnerTrailEffect(u8 arg0) {
	s16 index;
	s16 nextIndex;
	s16 deltaZ;
	s16 deltaX;
	Unk80154318Entry *entry;
	Unk80154318Entry *nextEntry;
	TrailParticleState *state;
	TrailParticleState *nextState;

	index = D_80154088[arg0].unk6;

	gDPPipeSync(displayListCursor++);
	gDPSetCombineLERP(displayListCursor++, 0, 0, 0, SHADE, TEXEL0, 0, SHADE, 0, 0, 0, 0, SHADE, TEXEL0, 0, SHADE, 0);
	gDPPipeSync(displayListCursor++);
	gDPLoadTextureBlock_4b(displayListCursor++, K0_TO_PHYS(D_100BD00), G_IM_FMT_I, 32, 32, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);

	entry = &effectUnits[index];
	nextIndex = entry->unk4;
	nextEntry = &effectUnits[nextIndex];
	if (nextEntry->unk8 < entry->unk8) {
		deltaZ = 0xF;
		if (nextEntry->unkC < entry->unkC) {
			deltaX = -0xF;
		} else {
			deltaX = 0xF;
		}
	} else {
		deltaZ = -0xF;
		deltaX = 0xF;
		if (nextEntry->unkC < entry->unkC) {
			deltaX = -0xF;
		} else {
			deltaX = 0xF;
		}
	}

	if ((index != -5) && (index != -6)) {
		do {
			entry = &effectUnits[index];
			state = &entry->trailParticle;
			nextIndex = entry->unk4;
			if (nextIndex != -5) {
				nextEntry = &effectUnits[nextIndex];
				nextState = &nextEntry->trailParticle;

				vertexCursor->v.ob[0] = effectUnits[index].trailParticle.position[0]; if (state) {}
				vertexCursor->v.ob[1] = state->position[1] + (func_800038E0_44E0() % 5) + 0xF;
				vertexCursor->v.ob[2] = state->position[2];
				vertexCursor->v.flag = 0;
				vertexCursor->v.tc[0] = 0;
				vertexCursor->v.tc[1] = 0;
				vertexCursor->v.cn[0] = state->color[0];
				vertexCursor->v.cn[1] = state->color[1];
				vertexCursor->v.cn[2] = state->color[2];
				vertexCursor->v.cn[3] = state->opacity;

				vertexCursor++;
				vertexCursor->v.ob[0] = state->position[0];
				vertexCursor->v.ob[1] = state->position[1] - (func_800038E0_44E0() % 5) - 0xF;
				vertexCursor->v.ob[2] = state->position[2];
				vertexCursor->v.flag = 0;
				vertexCursor->v.tc[0] = 0;
				vertexCursor->v.tc[1] = 0x800;
				vertexCursor->v.cn[0] = state->color[0];
				vertexCursor->v.cn[1] = state->color[1];
				vertexCursor->v.cn[2] = state->color[2];
				vertexCursor->v.cn[3] = state->opacity;

				vertexCursor++;
				vertexCursor->v.ob[0] = nextState->position[0];
				vertexCursor->v.ob[1] = nextState->position[1] - (func_800038E0_44E0() % 5) - 0xF;
				vertexCursor->v.ob[2] = nextState->position[2];
				vertexCursor->v.flag = 0;
				vertexCursor->v.tc[0] = 0x800;
				vertexCursor->v.tc[1] = 0x800;
				vertexCursor->v.cn[0] = nextState->color[0];
				vertexCursor->v.cn[1] = nextState->color[1];
				vertexCursor->v.cn[2] = nextState->color[2];
				vertexCursor->v.cn[3] = nextState->opacity;

				vertexCursor++;
				vertexCursor->v.ob[0] = nextState->position[0];
				vertexCursor->v.ob[1] = nextState->position[1] + (func_800038E0_44E0() % 5) + 0xF;
				vertexCursor->v.ob[2] = nextState->position[2];
				vertexCursor->v.flag = 0;
				vertexCursor->v.tc[0] = 0x800;
				vertexCursor->v.tc[1] = 0;
				vertexCursor->v.cn[0] = nextState->color[0];
				vertexCursor->v.cn[1] = nextState->color[1];
				vertexCursor->v.cn[2] = nextState->color[2];
				vertexCursor->v.cn[3] = nextState->opacity;

				vertexCursor++;
				vertexCursor->v.ob[0] = state->position[0] + deltaX;
				vertexCursor->v.ob[1] = state->position[1];
				vertexCursor->v.ob[2] = state->position[2] + deltaZ;
				vertexCursor->v.flag = 0;
				vertexCursor->v.tc[0] = 0;
				vertexCursor->v.tc[1] = 0;
				vertexCursor->v.cn[0] = state->color[0];
				vertexCursor->v.cn[1] = state->color[1];
				vertexCursor->v.cn[2] = state->color[2];
				vertexCursor->v.cn[3] = state->opacity;

				vertexCursor++;
				vertexCursor->v.ob[0] = state->position[0] - deltaX;
				vertexCursor->v.ob[1] = state->position[1];
				vertexCursor->v.ob[2] = state->position[2] - deltaZ;
				vertexCursor->v.flag = 0;
				vertexCursor->v.tc[0] = 0;
				vertexCursor->v.tc[1] = 0x800;
				vertexCursor->v.cn[0] = state->color[0];
				vertexCursor->v.cn[1] = state->color[1];
				vertexCursor->v.cn[2] = state->color[2];
				vertexCursor->v.cn[3] = state->opacity;

				vertexCursor++;
				vertexCursor->v.ob[0] = nextState->position[0] - deltaX;
				vertexCursor->v.ob[1] = nextState->position[1];
				vertexCursor->v.ob[2] = nextState->position[2] - deltaZ;
				vertexCursor->v.flag = 0;
				vertexCursor->v.tc[0] = 0x800;
				vertexCursor->v.tc[1] = 0x800;
				vertexCursor->v.cn[0] = nextState->color[0];
				vertexCursor->v.cn[1] = nextState->color[1];
				vertexCursor->v.cn[2] = nextState->color[2];
				vertexCursor->v.cn[3] = nextState->opacity;

				vertexCursor++;
				vertexCursor->v.ob[0] = nextState->position[0] + deltaX;
				vertexCursor->v.ob[1] = nextState->position[1];
				vertexCursor->v.ob[2] = nextState->position[2] + deltaZ;
				vertexCursor->v.flag = 0;
				vertexCursor->v.tc[0] = 0x800;
				vertexCursor->v.tc[1] = 0;
				vertexCursor->v.cn[0] = nextState->color[0];
				vertexCursor->v.cn[1] = nextState->color[1];
				vertexCursor->v.cn[2] = nextState->color[2];
				vertexCursor->v.cn[3] = nextState->opacity;

				vertexCursor++;
				gSPVertex(displayListCursor++, K0_TO_PHYS(vertexCursor - 8), 8, 0);
				gSP2Triangles(displayListCursor++, 0, 1, 3, 0, 3, 1, 2, 0);
				gSP2Triangles(displayListCursor++, 7, 4, 5, 0, 7, 5, 6, 0);
				D_80156EDA += 8;
			}

			index = nextIndex;
		} while ((index != -5) && (index != -6));
	}
}

// US func_800D6A84_E5A34 (src: GUESS, high)
void InitNukePart(u8 arg0)
{
	D_80153AE0[arg0].unk13 = 0;
	D_80153AE0[arg0].unk14 = 0;
	D_80153AE0[arg0].unk18 = ((s32 *)(&D_8013E2F4_14D2A4))[arg0];
	D_80153AE0[arg0].unk12 = ((u8 *)(&D_8013E2EC_14D29C))[arg0];
	D_80153AE0[arg0].unk1C = ((s32 *)(&D_8013E308_14D2B8))[arg0];
}

// Create nuke?
// US func_800D6ADC_E5A8C (src: GUESS, high)
// EU func_800D6B0C_E65EC
void CreateNukeEffect(s16 arg0, s16 arg1, s16 arg2, s16 arg3) {
	u8 temp_a0;
	s16 temp_v0_2;
	Unk80154318Entry *entry;

	if (D_80153AB0 == 1) {
		return;
	}
	temp_a0 = AllocateDynamicEffect(7);
	if (temp_a0 == 0xFB) {
		return;
	}
	temp_v0_2 = AllocateEffectUnit(temp_a0, 0);
	if (temp_v0_2 == -3) {
		FreeEffect(temp_a0);
		return;
	}
	D_80153AB0 = 1;
	entry = &effectUnits[temp_v0_2];
	entry->unkE = 0;
	entry->unk2 = arg3;
	entry->unk8 = arg0;
	entry->unkA = arg1;
	entry->unkC = arg2;
	InitNukePart(0);
	InitNukePart(1);
	InitNukePart(2);
	InitNukePart(3);
	InitNukePart(4);
	func_80014A3C_1563C(0, 0xE8, 0.0f, 0, 0.4f);
	func_80135D08_144CB8(3.0f, 1, 0x3C, 1);
}

// US func_800D6C18_E5BC8 (src: GUESS, high)
void StepNukePartKeyframe(s16 arg0, u8 arg1) {
	Unk80153AE0Entry *entry;
	NukeKeyframe *data;
	s32 phase;
	s32 currentPhase;

	(void)arg0;
	entry = &D_80153AE0[arg1];
	phase = entry->unk13;
	currentPhase = phase;
	if (phase == 0) {
		data = entry->keyframe;
		entry->unk0 = data->position[0];
		entry->unk2 = data->position[1];
		entry->unk4 = data->position[2];
		entry->unk6 = 0;
		entry->unk8 = 0;
		entry->unkA = 0;
		entry->unkC = data->scale[0];
		entry->scaleY = data->scale[1];
		entry->unk10 = data->scale[2];
		entry->unk13 = phase + 1;
		entry->unk14 = 0;
		entry->keyframe = &data[1];
		return;
	}

	data = entry->keyframe;
	if (data->duration == entry->unk14) {
		entry->unk13 = phase + 1;
		entry->unk14 = 0;
		entry->keyframe = &data[1];
		currentPhase = entry->unk13;
	}

	if (currentPhase < entry->unk12) {
		data = entry->keyframe;
		entry->unk0 += data->position[0] / data->duration;
		entry->unk2 += data->position[1] / data->duration;
		entry->unk4 += data->position[2] / data->duration;
		entry->angle += data->angle / data->duration;
		entry->unkC += data->scale[0] / data->duration;
		entry->scaleY += data->scale[1] / data->duration;
		entry->unk10 += data->scale[2] / data->duration;
		entry->unk14++;
	}
}

// effect type 9
// US func_800D6EAC_E5E5C (src: GUESS, high)
void UpdateNukeEffect(u8 arg0) {
	s16 next;
	s16 *entryData;
	Unk80154318Entry *entry;

	next = D_80154088[arg0].unk6;
	if (next == -5 || next == -6) {
		FreeAllEffectUnits(arg0, 0);
		FreeEffect(arg0);
		return;
	}

	entry = &effectUnits[next];
	entryData = &entry->unk8;
	if (((u8 *) entryData)[6] == 0x37) {
		FreeEffectUnit(next, arg0, 0);
		FreeEffect(arg0);
		D_80153AB0 = 0;
		return;
	}

	((u8 *) entryData)[6]++;
	StepNukePartKeyframe(next, 0);
	StepNukePartKeyframe(next, 1);
	StepNukePartKeyframe(next, 2);
	StepNukePartKeyframe(next, 3);
	StepNukePartKeyframe(next, 4);
	if (!(D_80052A8C & 1)) {
		func_80135D08_144CB8(10.0f, 1, 1, 1);
		func_80014A3C_1563C(0, 0xEB, 0.0f, 0, 0.8f);
	}
}

void func_800D702C_E5FDC(s16 arg0, u8 arg1) {
	struct { Unk80052B40 scale; s16 pad5A; Unk80052B40 rotation; s16 pad62; Unk80052B40 position; s16 pad6A; s32 pad6C; } transform;
	Unk80153AE0Entry *sp24;
	s16 temp_v0;
	u8 temp_t8;
	s32 var_a1;
	Unk80153AE0Entry *temp_t1;
	Unk80052B40 *modelScale;
	Unk80154318Entry *temp_v1;

	temp_t8 = arg1;
	temp_t1 = &D_80153AE0[temp_t8];
	temp_v1 = &effectUnits[arg0];
	modelScale = &temp_t1->modelScale;
	transform.scale.unk0 = modelScale->unk0 * temp_v1->unk2;
	transform.scale.unk2 = modelScale->unk2 * temp_v1->unk2;
	transform.scale.unk4 = modelScale->unk4 * temp_v1->unk2;
	transform.rotation.unk0 = temp_t1->angle;
	transform.rotation.unk2 = 0;
	transform.rotation.unk4 = 0;
	transform.position.unk0 = (temp_v1->unk2 * temp_t1->unk0) + temp_v1->unk8;
	transform.position.unk2 = (temp_v1->unk2 * temp_t1->unk2) + temp_v1->unkA;
	transform.position.unk4 = (temp_v1->unk2 * temp_t1->unk4) + temp_v1->unkC;
	if ((temp_t8 == 3) || (temp_t8 == 4)) {
		temp_v0 = temp_v1->unkE;
		if (temp_v0 < 0xE) {
			var_a1 = 0xFF;
		} else if (temp_v0 >= 0x15) {
			var_a1 = 0;
		} else {
			var_a1 = (0x2F4 - (temp_v0 * 0x24)) & 0xFF;
		}
	} else {
		temp_v0 = temp_v1->unkE;
		if (temp_v0 < 0x28) {
			var_a1 = 0xFF;
		} else {
			var_a1 = ((-temp_v0 * 0x11) + 0x3A7) & 0xFF;
		}
	}
	gDPSetPrimColor(displayListCursor++, 0, 0, 0xFF, 0xFF, 0xFF, var_a1);
	sp24 = temp_t1; if (sp24) {}
	gDPPipeSync(displayListCursor++);
	func_800039D0_45D0(&transform.position, &transform.rotation, &transform.scale, matrixCursor);
	gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_PUSH | G_MTX_MUL | G_MTX_MODELVIEW);
	gSPDisplayList(displayListCursor++, sp24->unk1C);
	gSPPopMatrix(displayListCursor++, G_MTX_MODELVIEW);
}

void func_800D7284_E6234(u8 effectId) {
	s16 index;
	f32 effectZ;
	Unk80154318Entry *entry;
	f32 effectX;
	f32 effectY;
	f32 dx;
	f32 dz;
	f32 dy;
	s32 framePad; /* Preserve the IDO stack layout. */
	u8 shadowColor[3];
	s16 shadowPosition[2];
	s32 alpha;
	NukeEffectState *payload;

	index = D_80154088[effectId].unk6;
	entry = &effectUnits[index];
	if (func_800B93AC_C835C(entry->nukeEffect.position[0], entry->nukeEffect.position[2], (u16) entry->unk2, D_80047954 * 4.0f, D_8004795C * 4.0f, 0x4000 - cameraViewYaw) == 0) {
		return;
	}

	/* These control-flow scopes let IDO spill the entry and index across the model draws. */
	if (1) {
		if (1) {
			if (1) {
				if (1) {
					if (1) {
						if (1) {
							gDPPipeSync(displayListCursor++);
							gDPSetCombineLERP(displayListCursor++, 0, 0, 0, PRIMITIVE, PRIMITIVE, 0, TEXEL0, 0, 0, 0, 0, PRIMITIVE, PRIMITIVE, 0, TEXEL0, 0);
							gDPPipeSync(displayListCursor++);
							gDPLoadTextureBlock_4b(displayListCursor++, K0_TO_PHYS(D_100B0F0), G_IM_FMT_I, 32, 32, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
							gDPPipeSync(displayListCursor++);
						}
					}
				}
			}
		}
	}

	func_800D702C_E5FDC(index, 0);
	func_800D702C_E5FDC(index, 1);
	func_800D702C_E5FDC(index, 2);
	func_800D702C_E5FDC(index, 3);
	func_800D702C_E5FDC(index, 4);
	/* Use the same payload view for the shadow and flash. */
	payload = &entry->nukeEffect;
	if (payload) {}
	shadowPosition[0] = payload->position[0];
	shadowPosition[1] = payload->position[2];
	shadowColor[0] = 0xFF;
	shadowColor[1] = 0xFF;
	shadowColor[2] = 0xFF;
	if (payload->age < 4) {
		func_800B2354_C1304(shadowPosition, shadowColor, 0x200, (payload->age << 9) + 0x200);
	} else if (payload->age < 9) {
		func_800B2354_C1304(shadowPosition, shadowColor, 0x100, 0x1300 - (payload->age << 9));
	} else {
		if (payload) {}
	}
	effectX = payload->position[0];
	effectY = payload->position[1];
	effectZ = payload->position[2];
	dx = effectX - (D_80153BA0.x * 4.0f);
	dy = effectY - (D_80153BA0.y * 4.0f);
	dz = effectZ - (D_80153BA0.z * 4.0f);
	sqrtf((dx * dx) + (dy * dy) + (dz * dz));
	/* These checks preserve the entry and payload spill slots. */
	if (entry) {}
	if (entry) {}
	alpha = payload->age;
	if (alpha < 0x51) {
		alpha = (0xFF - (alpha * 2) < 0) ? 0 : (0xFF - (alpha * 2));
		func_800E35E0_F2590(alpha);
		/* Keep the original index and payload allocation through the flash. */
		if (index * 0) {}
		if (payload) {}
	}
}

// US (func_800D7624_E65D4)
s16 CreateSmallEnergyBallEffect(s16 arg0, s16 arg1, s16 arg2) {
	s16 temp_v0;
	Unk80154318Entry *entry;

	temp_v0 = AllocateEffectUnit(0x11, 1);
	if (temp_v0 != -3) {
		entry = &effectUnits[temp_v0];
		entry->unk2 = 0x14;
		((u8 *)entry)[0x0E] = 0;
		entry->unk8 = arg0;
		entry->unkA = arg1;
		entry->unkC = arg2;
	}
	return temp_v0;
}

// Kill mini photon effect?
// US func_800D76A8_E6658 (src: GUESS, high)
// EU func_800D76D8_E71B8
void KillMiniPhotonEffect(s16 arg0) {
	if (arg0 == -3) {
		return;
	}
	FreeEffectUnit(arg0, 0x11, 1);
}

// Update mini photon effect?
// US func_800D76F4_E66A4 (src: GUESS, high)
void UpdateMiniPhotonEffect(s16 arg0, s16 arg1, s16 arg2, s16 arg3) {
	u8 *temp_v1;
	s16 *temp_v0;

	if ((arg3 == -3) || (temp_v1 = (u8 *)&effectUnits[arg3], temp_v0 = (s16 *)(temp_v1 + 8), ((*temp_v1 & 1) == 0))) {
		return;
	}
	temp_v0[0] = arg0;
	temp_v0[1] = arg1;
	temp_v0[2] = arg2;
}

void func_800D7790_E6740(void) {
	s16 var_s1;
	s16 *temp_v0;

	var_s1 = D_801542CA;
	if (var_s1 == -5 || var_s1 == -6) {
		FreeAllEffectUnits(0x11, 1);
		return;
	}
	while (var_s1 != -5 && var_s1 != -6) {
		effectUnits[var_s1].unkE++;
		temp_v0 = (s16 *)((u8 *)&effectUnits[var_s1] + 8);
		if (effectUnits[var_s1].unkE >= 4) {
			effectUnits[var_s1].unkE = 0;
		}
		func_80137368_146318(temp_v0[0], temp_v0[1], temp_v0[2], 9, var_s1);
		var_s1 = effectUnits[var_s1].unk4;
	}
}

void func_800D7870_E6820(void) {
	s16 idx;
	Unk80154318Entry *entry;
	Unk80052B40 *sub;
	f32 off0;
	f32 scale;
	Unk80052B40 *copy;
	f32 off1;
	f32 off2;
	f32 off3;
	f32 off4;
	f32 off5;

	idx = D_801542CA;
	gDPPipeSync(displayListCursor++);
	gDPSetCombineLERP(displayListCursor++, 0, 0, 0, SHADE, TEXEL0, 0, SHADE, 0, 0, 0, 0, SHADE, TEXEL0, 0, SHADE, 0);
	gDPPipeSync(displayListCursor++);

	if ((idx == -5) || (idx == -6)) {
		return;
	}

	do {
		entry = &effectUnits[idx];
		copy = &entry->positionVector; sub = copy;
		gDPPipeSync(displayListCursor++);

		gDPLoadTextureBlock_4b(displayListCursor++, K0_TO_PHYS(D_100AEF0 + (entry->unkE << 7)), G_IM_FMT_I, 16, 16, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
		gDPPipeSync(displayListCursor++);

		off0 = (f32)entry->unk2;
		scale = off0;
		off0 = scale * D_80153AB8.up.x;
		off1 = scale * D_80153AB8.up.y;
		off2 = scale * D_80153AB8.up.z;
		off3 = scale * D_80153AB8.right.x;
		off4 = scale * D_80153AB8.right.y;
		off5 = scale * D_80153AB8.right.z;

		vertexCursor->v.ob[0] = ((f32)sub->unk0 + off0);
		vertexCursor->v.ob[1] = ((f32)sub->unk2 + off1);
		vertexCursor->v.ob[2] = ((f32)sub->unk4 + off2);
		vertexCursor->v.flag = 0;
		vertexCursor->v.tc[0] = 0;
		vertexCursor->v.tc[1] = 0;
		vertexCursor->v.cn[0] = 0xFF;
		vertexCursor->v.cn[1] = 0x9E;
		vertexCursor->v.cn[2] = 0x16;
		vertexCursor->v.cn[3] = 0xFF;

		vertexCursor++;
		vertexCursor->v.ob[0] = ((f32)sub->unk0 + off3);
		vertexCursor->v.ob[1] = ((f32)sub->unk2 + off4);
		vertexCursor->v.ob[2] = ((f32)sub->unk4 + off5);
		vertexCursor->v.flag = 0;
		vertexCursor->v.tc[0] = 0x400;
		vertexCursor->v.tc[1] = 0;
		vertexCursor->v.cn[0] = 0xFF;
		vertexCursor->v.cn[1] = 0x9E;
		vertexCursor->v.cn[2] = 0x16;
		vertexCursor->v.cn[3] = 0xFF;

		vertexCursor++;
		vertexCursor->v.ob[0] = ((f32)sub->unk0 - off0);
		vertexCursor->v.ob[1] = ((f32)sub->unk2 - off1);
		vertexCursor->v.ob[2] = ((f32)sub->unk4 - off2);
		vertexCursor->v.flag = 0;
		vertexCursor->v.tc[0] = 0x400;
		vertexCursor->v.tc[1] = 0x400;
		vertexCursor->v.cn[0] = 0xFF;
		vertexCursor->v.cn[1] = 0x9E;
		vertexCursor->v.cn[2] = 0x16;
		vertexCursor->v.cn[3] = 0xFF;

		vertexCursor++;
		vertexCursor->v.ob[0] = ((f32)sub->unk0 - off3);
		vertexCursor->v.ob[1] = ((f32)sub->unk2 - off4);
		vertexCursor->v.ob[2] = ((f32)sub->unk4 - off5);
		vertexCursor->v.flag = 0;
		vertexCursor->v.tc[0] = 0;
		vertexCursor->v.tc[1] = 0x400;
		vertexCursor->v.cn[0] = 0xFF;
		vertexCursor->v.cn[1] = 0x9E;
		vertexCursor->v.cn[2] = 0x16;
		vertexCursor->v.cn[3] = 0xFF;

		vertexCursor++;
		vertexCursor->v.ob[0] = (f32)sub->unk0;
		vertexCursor->v.ob[1] = (f32)sub->unk2;
		vertexCursor->v.ob[2] = (f32)sub->unk4;
		vertexCursor->v.flag = 0;
		vertexCursor->v.tc[0] = 0x200;
		vertexCursor->v.tc[1] = 0x200;
		vertexCursor->v.cn[0] = 0xFF;
		vertexCursor->v.cn[1] = 0xFF;
		vertexCursor->v.cn[2] = 0xFF;
		vertexCursor->v.cn[3] = 0xFF;

		vertexCursor++;
		gSPVertex(displayListCursor++, K0_TO_PHYS(vertexCursor - 5), 5, 0);
		gSP2Triangles(displayListCursor++, 0, 1, 4, 0, 4, 1, 2, 0);
		gSP2Triangles(displayListCursor++, 4, 2, 3, 0, 0, 3, 4, 0);

		D_80156EDA += 5;
		idx = effectUnits[idx].unk4;
	} while ((idx != -5) && (idx != -6));
}

// US (func_800D7EF8_E6EA8)
s16 CreateJetEngineExhaustEffect(s16 arg0, s16 arg1, s16 arg2, s16 arg3)
{
	s32 dummy;
	s16 dummy2;
	s16 temp_v0;
	temp_v0 = AllocateEffectUnit(0x12, 1);
	if (temp_v0 != (-3))
	{
		effectUnits[temp_v0].unk8 = arg0;
		effectUnits[temp_v0].unkA = arg1;
		effectUnits[temp_v0].unk2 = arg3;
		effectUnits[temp_v0].unkC = arg2;
		*((s16 *)(&effectUnits[temp_v0].unkE)) = (s16)(arg0 + 5);
		*((s16 *)(&effectUnits[temp_v0].unk10)) = (s16)(arg1 + 1);
		effectUnits[temp_v0].unk12 = arg2 + 5;
		effectUnits[temp_v0].unk14 = func_800C2274_D1224(arg0, arg1, arg2, 0);
	}
	return temp_v0;
}

// Kill fireball effect?
// US func_800D7FB4_E6F64 (src: GUESS, high)
// EU func_800D7FE4_E7AC4
void KillFireBallEffect(s16 arg0) {
	if (arg0 == -3) {
		return;
	}
	FreeEffectUnit(arg0, 0x12, 1);
}

// US func_800D8000_E6FB0 (src: GUESS, high)
void UpdateFireBallEffect(s16 arg0, s16 arg1, s16 arg2, s16 arg3) {
	Unk80154318Entry *entry;
	s16 *temp_v0;
	s16 *temp_v1;

	if ((arg3 == -3) || (entry = &effectUnits[arg3], temp_v0 = (s16 *)(s32)entry->coordinates, ((entry->unk0 & 1) == 0))) {
		 // DYNAMIC EFFECTS : Tried to update fire ball effect which does not exist!
	} else {

		temp_v1 = (s16 *)(s32)entry->previousPosition;
		/* Keep the coordinate bases across this block for IDO. */
		if (1) {
			temp_v1[0] = temp_v0[0];
			temp_v1[1] = temp_v0[1];
			temp_v1[2] = temp_v0[2];
			temp_v0[0] = arg0; temp_v0[2] = arg2; temp_v0[1] = arg1;
		}
	}
}

void func_800D80B4_E7064(void) {
	s16 s1;
	s16 *coordinates;

	s1 = D_801542D6;
	if (s1 == -5 || s1 == -6) {
		FreeAllEffectUnits(0x12, 1);
		return;
	}
	while (s1 != -5 && s1 != -6) {
		CreateSmokePuffEffect(effectUnits[s1].unk8, effectUnits[s1].unkA, effectUnits[s1].unkC, effectUnits[s1].unk14, 0);
		coordinates = (s16 *)(s32)effectUnits[s1].coordinates;
		func_80137368_146318(coordinates[0], coordinates[1], coordinates[2], 0xA, s1);
		s1 = effectUnits[s1].unk4;
	}
}

void func_800D8190_E7140(void) {
	Unk80154318Entry *entry;
	Vec3f direction;
	s16 current;
	Gfx *gfx;
	Vec3s *position;
	s16 texEdge;
	s16 radius;
	s16 x0;
	s16 y0;
	s16 z0;
	s16 x1;
	s16 y1;
	s16 z1;
	s16 x2;
	s16 y2;
	s16 z2;
	s16 halfZ;
	s16 halfX;
	int alpha;
	s32 tailHeight;

	current = D_801542D6;
	gDPPipeSync(displayListCursor++);
	gDPSetCombineLERP(displayListCursor++, 0, 0, 0, SHADE, TEXEL0, 0, SHADE, 0, 0, 0, 0, SHADE, TEXEL0, 0, SHADE, 0);
	gfx = displayListCursor++;
	gfx->words.w1 = 0;
	gfx->words.w0 = _SHIFTL(G_RDPPIPESYNC, 24, 8);
	gfx = displayListCursor++;
	gfx->words.w1 = 0;
	gfx->words.w0 = _SHIFTL(G_RDPPIPESYNC, 24, 8);
	gDPSetTextureImage(displayListCursor++, G_IM_FMT_I, G_IM_SIZ_16b, 1, K0_TO_PHYS(D_1007A70[func_800038E0_44E0() % 16])); \
	gDPSetTile(displayListCursor++, G_IM_FMT_I, G_IM_SIZ_16b, 0, 0, G_TX_LOADTILE, 0, G_TX_CLAMP, 0, 0, G_TX_CLAMP, 0, 0); \
	gfx = displayListCursor++; gfx->words.w1 = 0; gfx->words.w0 = _SHIFTL(G_RDPLOADSYNC, 24, 8); \
	gDPLoadBlock(displayListCursor++, G_TX_LOADTILE, 0, 0, 255, CALC_DXT_4b(32)); \
	gfx = displayListCursor++; gfx->words.w1 = 0; gfx->words.w0 = _SHIFTL(G_RDPPIPESYNC, 24, 8); \
	gfx = displayListCursor++; gfx->words.w0 = 0xF5800400; gfx->words.w1 = 0x00080200; \
	gDPSetTileSize(displayListCursor++, G_TX_RENDERTILE, 0, 0, 31 << G_TEXTURE_IMAGE_FRAC, 31 << G_TEXTURE_IMAGE_FRAC);
	gDPPipeSync(displayListCursor++);
	while ((current != (-5)) && (current != (-6))) {
		entry = &effectUnits[current];
		direction.x = entry->unk8 - entry->previousPosition[0];
		direction.y = entry->unkA - entry->previousPosition[1];
		direction.z = entry->unkC - entry->previousPosition[2];
		position = &entry->positionPair.positionVector;
		radius = entry->unk2;
		if (((direction.x == 0.0f) && (direction.y == 0.0f)) && (direction.z == 0.0f)) {
			current = effectUnits[current].unk4;
			continue;
		}
		NormalizeOutsideVec3f(&direction, &direction);
		MultiplyOutsideVec3fByScalar((f32) radius, &direction, &direction);
		alpha = 0xD2;
		halfZ = (s16) (direction.z / 2);
		halfX = (s16) (direction.x / 2);
		x2 = position->x + ((s16) (direction.x * 3.0f));
		y2 = position->y + ((s16) (direction.y * 3.0f));
		z2 = position->z + ((s16) (direction.z * 3.0f));
		vertexCursor->v.ob[0] = (f32) (position->x + halfZ);
		vertexCursor->v.ob[1] = (f32) (position->y + (radius / 2));
		vertexCursor->v.ob[2] = (f32) (position->z - halfX);
		vertexCursor->v.flag = 0;
		vertexCursor->v.tc[0] = 0;
		vertexCursor->v.tc[1] = 0;
		vertexCursor->v.cn[0] = D_8013E31C_14D2CC[3];
		vertexCursor->v.cn[1] = D_8013E31C_14D2CC[4];
		vertexCursor->v.cn[2] = D_8013E31C_14D2CC[5];
		vertexCursor->v.cn[3] = alpha;
		vertexCursor++;
		vertexCursor->v.ob[0] = (f32) (position->x - halfZ);
		vertexCursor->v.ob[1] = (f32) (position->y - radius / 2);
		vertexCursor->v.ob[2] = (f32) (position->z + halfX);
		vertexCursor->v.flag = 0;
		vertexCursor->v.tc[0] = 0x800;
		vertexCursor->v.tc[1] = 0;
		vertexCursor->v.cn[0] = D_8013E31C_14D2CC[3];
		vertexCursor->v.cn[1] = D_8013E31C_14D2CC[4];
		vertexCursor->v.cn[2] = D_8013E31C_14D2CC[5];
		vertexCursor->v.cn[3] = alpha;
		vertexCursor++;
		/* Retain the corner coordinates, texture edge, and display-list cursor in IDO. */
		if ((halfX & 1) + (halfX & 2) + (halfX & 4) +
			(halfZ & 1) + (halfZ & 2) + (halfZ & 4) +
			(x2 & 1) + (x2 & 2) + (x2 & 4) +
			(y2 & 1) + (y2 & 2) + (y2 & 4) +
			(z2 & 1) + (z2 & 2) + (z2 & 4) +
			(halfX == 0x800) + (halfZ == 0x800) + ((u32)displayListCursor & 1)) {
		}
		texEdge = 0x800;
		vertexCursor->v.ob[0] = (x0 = (f32) (x2 + halfZ));
		vertexCursor->v.ob[1] = (y0 = (f32) (y2 + radius / 2));
		vertexCursor->v.ob[2] = (z0 = (f32) (z2 - halfX));
		vertexCursor->v.flag = 0;
		vertexCursor->v.tc[0] = 0;
		vertexCursor->v.tc[1] = texEdge;
		vertexCursor->v.cn[0] = D_8013E31C_14D2CC[0];
		vertexCursor->v.cn[1] = D_8013E31C_14D2CC[1];
		vertexCursor->v.cn[2] = D_8013E31C_14D2CC[2];
		vertexCursor->v.cn[3] = 0xFF;
		vertexCursor++;
		vertexCursor->v.ob[0] = (x1 = (f32) (x2 - halfZ));
		vertexCursor->v.ob[1] = (y1 = (f32) (y2 - radius / 2));
		vertexCursor->v.ob[2] = (z1 = (f32) (z2 + halfX));
		vertexCursor->v.flag = 0;
		vertexCursor->v.tc[0] = texEdge;
		vertexCursor->v.tc[1] = texEdge;
		vertexCursor->v.cn[0] = D_8013E31C_14D2CC[0];
		vertexCursor->v.cn[1] = D_8013E31C_14D2CC[1];
		vertexCursor->v.cn[2] = D_8013E31C_14D2CC[2];
		vertexCursor->v.cn[3] = 0xFF;
		vertexCursor++;
		gSPVertex(displayListCursor++, K0_TO_PHYS(&vertexCursor[-4]), 4, 0);
		gSP2Triangles(displayListCursor++, 0, 1, 2, 0, 2, 3, 1, 0);
		gDPPipeSync(displayListCursor++);
		vertexCursor->v.ob[0] = (f32) (position->x + halfZ);
		vertexCursor->v.ob[1] = (f32) (position->y - radius / 2);
		vertexCursor->v.ob[2] = (f32) (position->z - halfX);
		vertexCursor->v.flag = 0;
		vertexCursor->v.tc[0] = 0;
		vertexCursor->v.tc[1] = 0;
		vertexCursor->v.cn[0] = D_8013E31C_14D2CC[3];
		vertexCursor->v.cn[1] = D_8013E31C_14D2CC[4];
		vertexCursor->v.cn[2] = D_8013E31C_14D2CC[5];
		vertexCursor->v.cn[3] = alpha;
		vertexCursor++;
		vertexCursor->v.ob[0] = (f32) (position->x - halfZ);
		vertexCursor->v.ob[1] = (f32) (position->y + radius / 2);
		vertexCursor->v.ob[2] = (f32) (position->z + halfX);
		vertexCursor->v.flag = 0;
		vertexCursor->v.tc[0] = 0x800;
		vertexCursor->v.tc[1] = 0;
		vertexCursor->v.cn[0] = D_8013E31C_14D2CC[3];
		vertexCursor->v.cn[1] = D_8013E31C_14D2CC[4];
		vertexCursor->v.cn[2] = D_8013E31C_14D2CC[5];
		vertexCursor->v.cn[3] = alpha;
		vertexCursor++;
		vertexCursor->v.ob[0] = x0;
		vertexCursor->v.ob[1] = y1;
		vertexCursor->v.ob[2] = z0;
		vertexCursor->v.flag = 0;
		vertexCursor->v.tc[0] = 0;
		vertexCursor->v.tc[1] = texEdge;
		vertexCursor->v.cn[0] = D_8013E31C_14D2CC[0];
		vertexCursor->v.cn[1] = D_8013E31C_14D2CC[1];
		vertexCursor->v.cn[2] = D_8013E31C_14D2CC[2];
		vertexCursor->v.cn[3] = 0xFF;
		vertexCursor++;
		vertexCursor->v.ob[0] = x1;
		vertexCursor->v.ob[1] = y0;
		vertexCursor->v.ob[2] = z1;
		vertexCursor->v.flag = 0;
		vertexCursor->v.tc[0] = texEdge;
		vertexCursor->v.tc[1] = 0x800;
		vertexCursor->v.cn[0] = D_8013E31C_14D2CC[0];
		vertexCursor->v.cn[1] = D_8013E31C_14D2CC[1];
		vertexCursor->v.cn[2] = D_8013E31C_14D2CC[2];
		vertexCursor->v.cn[3] = 0xFF;
		vertexCursor++;
		gSPVertex(displayListCursor++, K0_TO_PHYS(&vertexCursor[-4]), 4, 0);
		gSP2Triangles(displayListCursor++, 0, 1, 2, 0, 2, 3, 1, 0);
		alpha = 0xD7;
		x2 = position->x + ((s16) (direction.x * 2.5));
		y2 = position->y + ((s16) (direction.y * 2.5));
		z2 = position->z + ((s16) (direction.z * 2.5));
		halfZ = (s16) (direction.z / 3.0f);
		halfX = (s16) (direction.x / 3.0f);
		vertexCursor->v.ob[0] = (f32) (x2 + halfZ);
		/* Keep the Z conversion separate from the tip-height divide in IDO. */
		if (0) {
		}
		tailHeight = radius / 3; \
		vertexCursor->v.ob[1] = (f32) (y2 + tailHeight);
		vertexCursor->v.ob[2] = (f32) (z2 - halfX);
		vertexCursor->v.flag = 0;
		vertexCursor->v.tc[0] = 0;
		vertexCursor->v.tc[1] = 0x800;
		vertexCursor->v.cn[0] = D_8013E31C_14D2CC[0];
		vertexCursor->v.cn[1] = D_8013E31C_14D2CC[1];
		vertexCursor->v.cn[2] = D_8013E31C_14D2CC[2];
		vertexCursor->v.cn[3] = alpha;
		vertexCursor++;
		vertexCursor->v.ob[0] = (f32) (x2 + halfZ);
		vertexCursor->v.ob[1] = (f32) (y2 - tailHeight);
		vertexCursor->v.ob[2] = (f32) (z2 - halfX);
		vertexCursor->v.flag = 0;
		vertexCursor->v.tc[0] = 0x800;
		vertexCursor->v.tc[1] = texEdge;
		vertexCursor->v.cn[0] = D_8013E31C_14D2CC[0];
		vertexCursor->v.cn[1] = D_8013E31C_14D2CC[1];
		vertexCursor->v.cn[2] = D_8013E31C_14D2CC[2];
		/* Keep the half-radius and display-list cursor live through the tip alpha split. */
		if ((radius / 2) + ((radius / 2) & 1) + ((u32)displayListCursor & 1)) {
		}
		vertexCursor->v.cn[3] = alpha;
		vertexCursor++;
		vertexCursor->v.ob[0] = (f32) (x2 - halfZ);
		vertexCursor->v.ob[1] = (f32) (y2 + tailHeight);
		vertexCursor->v.ob[2] = (f32) (z2 + halfX);
		vertexCursor->v.flag = 0;
		vertexCursor->v.tc[0] = 0;
		vertexCursor->v.tc[1] = 0x800;
		vertexCursor->v.cn[0] = D_8013E31C_14D2CC[0];
		vertexCursor->v.cn[1] = D_8013E31C_14D2CC[1];
		vertexCursor->v.cn[2] = D_8013E31C_14D2CC[2];
		vertexCursor->v.cn[3] = alpha;
		vertexCursor++;
		vertexCursor->v.ob[0] = (f32) (x2 - halfZ);
		vertexCursor->v.ob[1] = (f32) (y2 - tailHeight);
		vertexCursor->v.ob[2] = (f32) (z2 + halfX);
		vertexCursor->v.flag = 0;
		vertexCursor->v.tc[0] = 0x800;
		vertexCursor->v.tc[1] = 0x800;
		vertexCursor->v.cn[0] = D_8013E31C_14D2CC[0];
		vertexCursor->v.cn[1] = D_8013E31C_14D2CC[1];
		vertexCursor->v.cn[2] = D_8013E31C_14D2CC[2];
		vertexCursor->v.cn[3] = alpha;
		vertexCursor++;
		vertexCursor->v.ob[0] = (f32) x2;
		vertexCursor->v.ob[1] = (f32) y2;
		vertexCursor->v.ob[2] = (f32) z2;
		vertexCursor->v.flag = 0;
		vertexCursor->v.tc[0] = 0x400;
		vertexCursor->v.tc[1] = 0;
		vertexCursor->v.cn[0] = D_8013E31C_14D2CC[0];
		vertexCursor->v.cn[1] = D_8013E31C_14D2CC[1];
		vertexCursor->v.cn[2] = D_8013E31C_14D2CC[2];
		vertexCursor->v.cn[3] = 0xFF;
		vertexCursor++;
		gSPVertex(displayListCursor++, K0_TO_PHYS(&vertexCursor[-5]), 5, 0);
		gSP1Triangle(displayListCursor++, 4, 0, 1, 0);
		if (tailHeight == 0) {
		}
		alpha = entry->unk4;
		tailHeight = entry->unk2;
		gfx = displayListCursor++;
		gSP1Triangle(gfx, 4, 0, 2, 0);
		gfx = displayListCursor++;
		gSP1Triangle(gfx, 4, 2, 3, 0);
		gfx = displayListCursor++;
		gSP1Triangle(gfx, 4, 3, 1, 0);
		/* These zero-code uses set the register lifetime for the last triangle words. */
		if ((alpha & 1) + (tailHeight & 1) + (alpha & 2) + (tailHeight & 2)) {
		}
		x0 = vertexCursor[-1].v.ob[0];
		y0 = vertexCursor[-1].v.ob[1];
		z0 = vertexCursor[-1].v.ob[2];
		x1 = vertexCursor[-1].v.tc[0];
		D_80156EDA += 0xD;
		current = effectUnits[current].unk4;
		/* Retain the corner temporaries through the vertex count and next-index load. */
		if ((x0 & 1) + (y0 & 1) + (z0 & 1) + (x1 & 1)) {
		}
	}
}

void func_800D8FA0_E7F50(s16 arg0, s16 arg1, s16 arg2) {
	u8 *temp_a0;
	s16 temp_s0;

	temp_s0 = AllocateEffectUnit(0x13, 1);
	if (temp_s0 != -3) {
		effectUnits[temp_s0].unk2 = (func_800038E0_44E0() % 15) + 1;
		temp_a0 = (u8 *)&effectUnits[temp_s0].unk8;
		*(s16 *)&temp_a0[0] = arg0;
		*(s16 *)&temp_a0[2] = arg1;
		*(s16 *)&temp_a0[4] = arg2;
		temp_a0[6] = (func_800038E0_44E0() % 6) - 3;
		temp_a0[7] = (func_800038E0_44E0() % 6) + 6;
		temp_a0[8] = (func_800038E0_44E0() % 6) - 3;
		func_801372B4_146264(arg0, arg1, arg2, 5);
	}
}

void func_800D90A4_E8054(void) {
	s16 curr;
	s16 next;
	EffectParticlePayload *entrySub;

	curr = D_801542E2;
	if ((curr == -5) || (curr == -6)) {
		FreeAllEffectUnits(0x13, 1);
		return;
	}
	while ((curr != -5) && (curr != -6)) {
		entrySub = (EffectParticlePayload *)(s32)effectUnits[curr].coordinates;
		entrySub->unk0 += entrySub->unk6 + (func_800038E0_44E0() % 5) - 2;
		entrySub->unk2 += entrySub->unk7 + (func_800038E0_44E0() % 5) - 2;
		entrySub->unk4 += entrySub->unk8 + (func_800038E0_44E0() % 5) - 2;
		if (entrySub->unk2 >= waterLevel) {
			next = effectUnits[curr].unk4;
			FreeEffectUnit(curr, 0x13, 1);
			curr = next;
		} else {
			curr = effectUnits[curr].unk4;
		}
	}
}

void func_800D9294_E8244(void) {
	s16 var_s2;

	var_s2 = D_801542E2;

	gDPPipeSync(displayListCursor++);
	gDPSetPrimColor(displayListCursor++, 0, 0, 0xF0, 0xF5, 0xFF, 0xFF);
	gDPSetCombineLERP(displayListCursor++, 0, 0, 0, PRIMITIVE, PRIMITIVE, 0, TEXEL0, 0, 0, 0, 0, PRIMITIVE, PRIMITIVE, 0, TEXEL0, 0);
	gDPLoadTextureBlock_4b(displayListCursor++, K0_TO_PHYS(D_100ACF0), G_IM_FMT_I, 16, 16, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
	gDPPipeSync(displayListCursor++);

	D_80153BC4 = &D_80153B80, D_80153BCD = 0x10, D_80153BCE = 0x10, D_80153BCC = 0xFF;

	while ((var_s2 != -5) && (var_s2 != -6)) {
		D_80153BB8.x = (f32)effectUnits[var_s2].unk8;
		D_80153BB8.y = (f32)effectUnits[var_s2].unkA;
		D_80153BB8.z = (f32)effectUnits[var_s2].unkC;
		D_80153BC8 = (f32)effectUnits[var_s2].unk2;
		func_800DB350_EA300();
		D_80156EDA += 4;
		var_s2 = effectUnits[var_s2].unk4;
	}
}

s16 func_800D951C_E84CC(void *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6, s16 arg7) {
	s16 temp_v0;
	s16 temp_a1;
	s16 temp_arg1;
	s16 temp_arg2;
	s16 temp_arg3;
	s16 temp_arg4;
	s16 temp_arg5;
	s16 temp_arg6;
	s16 temp_arg7;
	Unk80154318Entry *entry;
	Unk80154318Entry *linkedEntry;

	temp_v0 = AllocateDoubleEffectUnit(0x14, 1);
	if (temp_v0 != -3) {
		temp_arg7 = arg7;
		temp_arg1 = arg1;
		temp_arg2 = arg2;
		temp_arg3 = arg3;
		temp_arg4 = arg4;
		temp_arg5 = arg5;
		entry = &effectUnits[temp_v0];
		temp_a1 = entry->unk4;
		*(void **)&entry->unk8 = arg0;
		*(s32 *)&entry->unkC = temp_arg7;
		linkedEntry = &effectUnits[temp_a1];
		temp_arg6 = arg6;
		linkedEntry->unk8 = temp_arg1;
		linkedEntry->unkA = temp_arg2;
		linkedEntry->unkC = temp_arg3;
		*(s16*)&linkedEntry->unkE = temp_arg4;
		*(s16*)&linkedEntry->unk10 = temp_arg5;
		linkedEntry->unk12 = temp_arg6;
	}
	return temp_v0;
}

void func_800D95D0_E8580(void) {
	Unk80154318Entry *entry;
	s16 idx;
	s16 next;
	s32 *counter;

	idx = D_801542EE;
	if ((idx == -5) || (idx == -6)) {
		FreeAllEffectUnits(0x14, 1);
		return;
	}
	if ((idx != -5) && (idx != -6)) {
		do {
			entry = &effectUnits[idx];
			counter = (s32*)&entry->unk8;
			next = entry->unk4;
			next = effectUnits[next].unk4;
			if (*(s32*)&entry->unkC != 0) {
				counter[1] = counter[1] - 1;
			} else {
				FreeDoubleEffectUnit(idx, 0x14, 1);
			}
			idx = next;
		} while ((idx != -5) && (idx != -6));
	}
}

void func_800D96B4_E8664(s16 arg0, s16 arg1, s16 arg2, s16 arg3)
{
	s16 new_var;
	Unk80154318Entry *temp_v1;
	new_var = effectUnits[arg0].unk4;
	temp_v1 = &effectUnits[new_var];
	temp_v1->unk8 = arg1;
	temp_v1->unkA = arg2;
	temp_v1->unkC = arg3;
}

void func_800D9704_E86B4(s16 arg0, s16 arg1, s16 arg2, s16 arg3)
{
	s16 new_var;
	s16 new_var2;
	Unk80154318Entry *temp_v1;
	temp_v1 = &effectUnits[new_var2 = effectUnits[arg0].unk4];
	new_var = arg2;
	new_var2 = new_var;
	*(s16 *)&temp_v1->unkE = arg1;
	*(s16 *)&temp_v1->unk10 = new_var2;
	(*temp_v1).unk12 = arg3;
}

void func_800D9754_E8704(s16 arg0) {
	if (arg0 != -3) {
		FreeDoubleEffectUnit(arg0, 0x14, 1);
	}
}

void func_800D978C_E873C(void) {
	s16 var_v1;
	s32 linkedIndex;
	Unk80154318Entry *entry;
	Unk80154318Entry *linkedEntry;
	Unk80052B40 *spatial;

	var_v1 = D_801542EE;
	if ((var_v1 != -6) && (var_v1 != -5)) {
		gSPDisplayList(displayListCursor++, D_80031230);
		gSPDisplayList(displayListCursor++, D_800311D0);
		gDPSetCombineMode(displayListCursor++, G_CC_SHADE, G_CC_SHADE);
		gDPSetRenderMode(displayListCursor++, G_RM_AA_ZB_XLU_SURF, G_RM_AA_ZB_XLU_SURF2);
		gSPSetGeometryMode(displayListCursor++, G_CULL_BACK | G_LIGHTING);

		if (1) {
			if ((var_v1 != -6) && (var_v1 != -5)) {
				do {
					entry = &effectUnits[var_v1];
					linkedIndex = entry->unk4;
					linkedEntry = &effectUnits[linkedIndex];
					if (func_800B93AC_C835C(linkedEntry->unk8, linkedEntry->unkC, 0x100,
											(s16)(D_80047954 * 4.0f), (s32)(D_8004795C * 4.0f),
											0x4000 - cameraViewYaw) != 0) {
						spatial = &linkedEntry->spatialVectors[0];
						func_800039D0_45D0(spatial, &((Unk80052B40 *)((s32)spatial | 0))[1], 0, matrixCursor);
						gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_PUSH | G_MTX_MUL | G_MTX_MODELVIEW);
						{
							Gfx *cmd = displayListCursor++;
							gSPDisplayList(cmd, entry->displayList);
						}
						{
							Gfx *cmd = displayListCursor++;
							gSPPopMatrix(cmd, G_MTX_MODELVIEW);
						}
					}
					var_v1 = linkedEntry->unk4;
				} while ((var_v1 != -6) && (var_v1 != -5));
			}
		}
	}
}

// Create group effect?
// US func_800D99F4_E89A4 (src: GUESS, high)
// EU func_800D9A24_E9504
s32 CreateGroupEffect(void *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4) {
	s16 temp_v0;
	Unk80154318Entry *temp_v1;

	temp_v0 = AllocateDoubleEffectUnit(0x15, 1);
	if (temp_v0 != -3) {
		temp_v1 = &effectUnits[temp_v0];
		*(void **)&temp_v1->unk8 = arg0;
		temp_v1->unkC = arg1;
		*(s16*)&temp_v1->unkE = arg2;
		*(s16*)&temp_v1->unk10 = arg3;
		temp_v1->unk12 = arg4;
	}
	return temp_v0;
}

void func_800D9A8C_E8A3C(s16 arg0, s32 arg1, s16 arg2) {
	s16 new_var;
	new_var = effectUnits[arg0].unk4;
	*(s16 *)((u8 *)&effectUnits[new_var].unk8 + (arg1 * 2)) = arg2;
}

void func_800D9AD4_E8A84(s16 arg0, u8 arg1)
{
	s16 new_var;
	new_var = effectUnits[arg0].unk4;
	effectUnits[new_var].unk14 = arg1;
}

void func_800D9B14_E8AC4(s16 arg0, s16 arg1, s16 arg2, s16 arg3) {
	Unk80154318Entry *temp_v0;

	temp_v0 = &effectUnits[arg3];
	*(s16*)&temp_v0->unkE = arg0;
	*(s16*)&temp_v0->unk10 = arg1;
	temp_v0->unk12 = arg2;
}

void func_800D9B54_E8B04(void) {
	s32 temp_s2;
	s16 var_s1;
	s16 temp_a1;
	Unk80154318Entry *entry;

	var_s1 = D_801542FA;
	if (var_s1 == -5 || var_s1 == -6) {
		FreeAllEffectUnits(0x15, 1);
		return;
	}
	if (var_s1 != -5 && var_s1 != -6) {
		do {
			entry = &effectUnits[var_s1];
			temp_a1 = entry->unk4;
			temp_s2 = effectUnits[temp_a1].unk4;
			entry->callbackState.callback(var_s1, temp_a1);
			{
				EffectCallbackState *data = (EffectCallbackState *)(s32)&entry->callbackState;

				if (1) {
					if (data->timer != 0) {
						data->timer--;
					} else {
						FreeDoubleEffectUnit(var_s1, 0x15, 1);
					}
				}
			}
			var_s1 = temp_s2;
		} while (temp_s2 != -5 && var_s1 != -6);
	}
}

void func_800D9C60_E8C10(s16 arg0) {
	if (arg0 != -3) {
		FreeDoubleEffectUnit(arg0, 0x15, 1);
	}
}

void func_800D9C98_E8C48(s16 arg0, s16 arg1)
{
	s32 sp2C;
	s16 *entryData = (s16 *)(&effectUnits[arg0].unk8);
	if (entryData[2] & 1)
	{
		s32 rnd;
		sp2C = func_800DEE5C_EDE0C(entryData[3], (s16)((s32)(entryData[4] + (300.0 * (((f64)((f32)sins(0x4000 - (entryData[2] << 10)))) * (1.0 / 32768.0))))), entryData[5], 0x46, 0x18 - entryData[2]);
		rnd = func_800038E0_44E0() % 128;
		rnd += 0x40;
		SetGenericFlatEffectColor((u8)sp2C, 0xFF, rnd, 0);
		func_80135D44_144CF4(entryData[3], entryData[4], entryData[5], (f32)(entryData[2] >> 1));
	}
}

// US (func_800D9DD8_E8D88)
void CreateResonatorEffect(s16 arg0, s16 arg1, s16 arg2) {
	if (CreateGroupEffect(&func_800D9C98_E8C48, 0x10, arg0, arg1, (s32) arg2) != -3) {
		PlaySound2D(0x183);
	}
}

void func_800D9E38_E8DE8(s16 arg0, s16 arg1) {
	s32 temp = effectUnits[arg1].unk8;
	VehicleInstance *vehicle;

	vehicle = &vehicleInstances[temp];

	effectUnits[arg0].previousPosition[0] = vehicle->positionX; effectUnits[arg0].previousPosition[1] = vehicle->positionY + 0x3C; effectUnits[arg0].previousPosition[2] = vehicle->positionZ;

	if ((effectUnits[arg0].unkC % 3) == 0) {
		s16 effectId;
		s16 *entryData = (s16 *)(s32)effectUnits[arg0].coordinates;
		effectId = func_800DEE5C_EDE0C(entryData[3], entryData[4], entryData[5], 0x32, 0x18 - entryData[2]);
		temp = func_800038E0_44E0() & 0x7F;
		temp += 0x80;
		SetGenericFlatEffectColor(effectId, (u8)temp, 0, 0xFF);
		func_80135D44_144CF4(entryData[3], entryData[4], entryData[5], (f32)(entryData[2] >> 1));
	}
}

void func_800D9F60_E8F10(s32 arg0) {
	struct {
		s32 temp_v0;
		s16 pad;
		s16 sp26;
	} vars;
	VehicleInstance *vehicle;

	vehicle = &vehicleInstances[arg0];
	vars.temp_v0 = CreateGroupEffect(&func_800D9E38_E8DE8, 0x10, vehicle->positionX, vehicle->positionY, (s32)vehicle->positionZ);
	vars.sp26 = (s16)vars.temp_v0;
	if (vars.temp_v0 != -3) {
		PlaySound2D(0x183);
		func_800D9A8C_E8A3C(vars.sp26, 0, (s16)arg0);
	}
}

void func_800D9FF8_E8FA8(s16 arg0, s16 arg1) {
	Vec3i sp4C;
	Unk80154318Entry *entry0;
	s32 pad;
	s16 *entryData0;
	s16 *entryData1;

	sp4C = *(Vec3i *)D_8013E324_14D2D4;

	entry0 = &effectUnits[arg1];
	entryData0 = entry0->coordinates;

	if (entryData0[0] != -3) {
		entryData1 = (s16 *)(s32)effectUnits[arg0].coordinates;
		func_800D9704_E86B4(entryData0[0], (s16)(entryData1[2] << 11), 0, 0);
		func_800D96B4_E8664(entryData0[0], entryData1[3], entryData1[4], entryData1[5]);
	}

	entryData1 = (s16 *)(s32)effectUnits[arg0].coordinates;
	if (entryData0[1] != -3) {
		func_800D0F5C_DFF0C(entryData0[1], entryData1[3], entryData1[4] + 0x1E, entryData1[5]);
		func_800D0FE0_DFF90(entryData0[1], (u16)((((f64)(f32)sins((u16)(entryData1[2] << 12)) * (1.0 / 32768.0)) * 40.0) + 100.0));
	}

	if (entryData1[2] == 8) {
		func_800D1054_E0004(entryData0[1]);
		entryData0[1] = -3;
	}

	if (entryData1[2] == 1) {
		func_800DFBA8_EEB58(entryData1[3], entryData1[4], entryData1[5], 0x1F4, 8);
		func_80124170_133120(entryData1[3], entryData1[4], entryData1[5], 0x9C40, 0x3E8, 0);
	}
}

s16 func_800DA260_E9210(s16 arg0, s16 arg1, s16 arg2) {
	s16 temp_v0;
	s16 temp_v0_2;
	s16 temp_v0_3;
	s32 result;

	result = CreateGroupEffect(&func_800D9FF8_E8FA8, 0x3C, arg0, arg1, arg2);
	temp_v0 = (s16)result;
	if (result != -3) {
		temp_v0_2 = func_800D951C_E84CC(&D_5055C00, arg0, arg1, arg2, 0, 0, 0, 0x3C);
		if (temp_v0_2 == -3) {
			func_800D9C60_E8C10(temp_v0);
			return -3;
		}
		func_800D9A8C_E8A3C(temp_v0, 0, temp_v0_2);
		temp_v0_3 = func_800D0DE4_DFD94(arg0, arg1, arg2, 0x32, 0xE5, 0x96, 0x63);
		if (temp_v0_3 == -3) {
			func_800D9C60_E8C10(temp_v0);
			func_800D9754_E8704(temp_v0_2);
			return -3;
		}
		func_800D9A8C_E8A3C(temp_v0, 1, temp_v0_3);
	}
	return temp_v0;
}

void func_800DA3A8_E9358(s16 arg0, s16 arg1)
{
	s16 *src;
	s16 *dst;

	func_800E52E8_F4298(effectUnits[arg0].coordinates[3], effectUnits[arg0].coordinates[4], effectUnits[arg0].coordinates[5], effectUnits[arg1].coordinates[0], effectUnits[arg1].coordinates[1], effectUnits[arg1].coordinates[2], effectUnits[arg1].unk14);
	src = (s16 *)(s32)effectUnits[arg0].coordinates;
	dst = (s16 *)(s32)effectUnits[arg1].coordinates;
	dst[0] = src[3];
	dst[1] = src[4];
	dst[2] = src[5];

}

s16 func_800DA450_E9400(s16 arg0, s16 arg1, s16 arg2, u8 arg3) {
	s32 retval;
	s16 temp_v0;

	retval = CreateGroupEffect(&func_800DA3A8_E9358, 0x7FFF, arg0, arg1, (s32) arg2);
	temp_v0 = (s16)retval;
	if (retval != -3) {
		func_800D9A8C_E8A3C(temp_v0, 0, arg0);
		func_800D9A8C_E8A3C(temp_v0, 1, arg1);
		func_800D9A8C_E8A3C(temp_v0, 2, arg2);
		func_800D9AD4_E8A84(temp_v0, arg3);
	}
	return temp_v0;
}

void func_800DA510_E94C0(s16 arg0, s16 arg1) {
	EffectPositionPair *srcPos;
	EffectLightningTrailState *dstPos;

	s16 effect;
	Vec3f dir;

	srcPos = &effectUnits[arg0].positionPair;
	dstPos = &effectUnits[arg1].lightningTrail;
	dir.x = srcPos->previousPosition[0] - dstPos->position.unk0;
	dir.y = srcPos->previousPosition[1] - dstPos->position.unk2;
	dir.z = srcPos->previousPosition[2] - dstPos->position.unk4;

	if ((dir.x == 0.0f) && (dir.y == 0.0f) && (dir.z == 0.0f)) {
		return;
	}
	NormalizeOutsideVec3f(&dir, &dir);
	effect = CreateLightningEffect(srcPos->previousPosition[0], srcPos->previousPosition[1], srcPos->previousPosition[2],
		srcPos->previousPosition[0] + (400.0 * dir.x),
		srcPos->previousPosition[1] + (400.0 * dir.y),
		srcPos->previousPosition[2] + (400.0 * dir.z), 1);
	if (effect != 0xFB) {
		u8 flags = dstPos->flags;
		func_800D19DC_E098C(effect, flags);
	}
	dstPos->position.unk0 = srcPos->previousPosition[0];
	dstPos->position.unk2 = srcPos->previousPosition[1];
	dstPos->position.unk4 = srcPos->previousPosition[2];
}

s16 func_800DA6F0_E96A0(s16 arg0, s16 arg1, s16 arg2, s16 arg3) {
	s32 temp_s32;
	s16 temp_s16;

	temp_s32 = CreateGroupEffect(func_800DA510_E94C0, 0x7FFF, arg0, arg1, arg2);
	temp_s16 = temp_s32;
	if (temp_s32 != -3) {
		func_800D9A8C_E8A3C(temp_s16, 0, arg0);
		func_800D9A8C_E8A3C(temp_s16, 1, arg1);
		func_800D9A8C_E8A3C(temp_s16, 2, arg2);
		func_800D9A8C_E8A3C(temp_s16, 3, arg3);
		func_800D9A8C_E8A3C(temp_s16, 4, -3);
	}
	return temp_s16;
}

void func_800DA7CC_E977C(s16 arg0, s16 arg1) {
	u8 *entryUnk8Bytes;
	s32 value;

	entryUnk8Bytes = effectUnits[arg1].payload;
	if (effectUnits[arg1].unk8 != 0xFB) {
		SetGenericFlatEffectPosition(entryUnk8Bytes[1], D_80052B34->positionX, (s16)(D_80052B34->positionY + 0x50), D_80052B34->positionZ);
		SetGenericFlatEffectSize(entryUnk8Bytes[1], (u8)(effectUnits[arg0].unkC * 3));
	}

	value = effectUnits[arg0].unkC;
	if ((value % 3) == 0) {
		if (value < 0xA) {
			CreateDirectionalSparksEffect(D_80052B34->positionX, (s16)(D_80052B34->positionY + 0x3C), D_80052B34->positionZ, 0, 0xA, 0, 0x3C, 0xFF, 0x28,
				0x1E, 0xC8, 0xC8, 0xFF);
			return;
		}

		CreateDirectionalSparksEffect(D_80052B34->positionX, (s16)(D_80052B34->positionY + 0x3C), D_80052B34->positionZ, 0, 0xA, 0, 0x28, 0xFF, 1,
			0x14, 0xC8, 0xC8, 0xFF);
	}
}

void func_800DA994_E9944(void) {
	struct {
		s32 temp_v0;
		s16 pad;
		s16 sp26;
	} vars;

	vars.temp_v0 = CreateGroupEffect(&func_800DA7CC_E977C, 0x28, 0, 0, 0);
	vars.sp26 = (s16) vars.temp_v0;
	if (vars.temp_v0 != -3) {
		func_800D9A8C_E8A3C(vars.sp26, 0,
			AllocateGenericFlatEffect(D_80052B34->positionX,
				(s16)(D_80052B34->positionY + 0x50),
				D_80052B34->positionZ,
				9,
				0x78));
	}
}

void func_800DAA1C_E99CC(u8 arg0) {
	s16 hpLimit;
	s32 effectId;
	BuildingInstance *building;
	s16 age;
	EffectBuildingRecoveryState *state;

	building = &buildingInstances[arg0];
	hpLimit = buildingTypes[building->buildingType].maxHitPoints >> 2;
	effectId = D_80154282;

	if ((building->statusFlags & 0x10) != 0) {
		while (effectId != -5 && effectId != -6) {
			state = (EffectBuildingRecoveryState *)effectUnits[effectId].payload;
			if (arg0 == effectUnits[effectId].coordinates[4]) {
				age = state->age;
				if (age >= 0xF8) {
					FreeDoubleEffectUnit(effectId, 0xB, 1);
					building->hitPoints = hpLimit;
					building->statusFlags &= ~0x10;
				} else {
					state->age = age + 6;
				}
				effectId = -5;
			} else {
				effectId = effectUnits[effectId].unk4;
				effectId = effectUnits[effectId].unk4;
			}
		}

		if ((D_80052A8C & 7) == 0) {
			if (hpLimit >= building->hitPoints) {
				building->hitPoints++;
			}
		}
	}
}

// particle effect dispatcher/updater
void func_800DABBC_E9B6C(void) {
	u8 i;
	s32 temp;
	s32 type;
	s32 secondType;

	for (i = 0; i < 0x1E; i++) {
		type = D_80154088[i].type;
		// Preserve the selector copy used by the original switch.
		switch (type ^ 0) {
		case 2:
			UpdateSparksEffect(i);
			continue;

		case 0:
			UpdateSmokeTrailEffect(i);
			continue;

		case 1:
			func_800C2EE4_D1E94(i);
			continue;

		case 3:
			UpdateChunkTrailEffect(i);
			continue;

		case 4:
			UpdateSpurtEffect(i);
			continue;

		case 5:
			func_800CD42C_DC3DC(i);
			continue;

		case 9:
			UpdateWaterJetEffect(i);
			continue;

		case 8:
			UpdateLightningEffect(i);
			continue;

		case 6:
			UpdateSpinnerTrailEffect(i);
			continue;

		case 7:
			UpdateNukeEffect(i);
			continue;

		case 0xFA: continue;
		}
	}

	for (i = 0; i < 0x16; i++) {
		secondType = D_801541F8[i].type;
		switch (secondType) {
		case 22:
			func_800C3E2C_D2DDC();
			continue;

		case 10:
			func_800C4AA0_D3A50();
			continue;

		case 11:
			func_800C6558_D5508();
			continue;

		case 12:
			func_800C8294_D7244();
			continue;

		case 13:
			func_800C9668_D8618();
			continue;

		case 14:
			func_800CB394_DA344();
			continue;

		case 15:
			func_800CBE98_DAE48();
			continue;

		case 16:
			func_800CCB60_DBB10();
			continue;

		case 19:
			func_800CDBF4_DCBA4();
			continue;

		case 18:
			func_800CF070_DE020();
			continue;

		case 20:
			func_800CF948_DE8F8();
			continue;

		case 17:
			func_800D0C00_DFBB0();
			continue;

		case 21:
			func_800D25D0_E1580();
			continue;

		case 23:
			func_800D36EC_E269C();
			continue;

		case 24:
			func_800D3D40_E2CF0();
			continue;

		case 25:
			func_800D4B44_E3AF4();
			continue;

		case 26:
			func_800D5684_E4634();
			continue;

		case 27:
			func_800D7790_E6740();
			continue;

		case 28:
			func_800D80B4_E7064();
			continue;

		case 29:
			func_800D90A4_E8054();
			continue;

		case 30:
			func_800D95D0_E8580();
			continue;

		case 31:
			func_800D9B54_E8B04();
			continue;

		case 0xFA: continue;
		}
	}
}

void func_800DAF24_E9ED4(u8 arg0) {
	u8 i;
	u8 count;
	EffectSlot *entry;

	count = (func_800038E0_44E0() % 3) + 1;
	entry = &D_80154088[arg0];
	for (i = 0; i < count; i++) {
		if (entry->numUints < 0x96) {
			func_800CA1B0_D9160(arg0);
		}
	}
}

void func_800DAFCC_E9F7C(void) {
	vertexCursor->v.ob[0] = (s16)(s32)(D_80153BB8.x + D_80153BC8);
	vertexCursor->v.ob[1] = (s16)(s32)D_80153BB8.y;
	vertexCursor->v.ob[2] = (s16)(s32)(D_80153BB8.z + D_80153BC8);
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = 0;
	vertexCursor->v.tc[1] = 0;
	vertexCursor->v.cn[0] = ((u8 *)D_80153BC4)[0];
	vertexCursor->v.cn[1] = ((u8 *)D_80153BC4)[1];
	vertexCursor->v.cn[2] = ((u8 *)D_80153BC4)[2];
	vertexCursor->v.cn[3] = D_80153BCC;

	vertexCursor++;
	vertexCursor->v.ob[0] = (s16)(s32)(D_80153BB8.x - D_80153BC8);
	vertexCursor->v.ob[1] = (s16)(s32)D_80153BB8.y;
	vertexCursor->v.ob[2] = (s16)(s32)(D_80153BB8.z + D_80153BC8);
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = (*(u8 *)&D_80153BCD) << 6;
	vertexCursor->v.tc[1] = 0;
	vertexCursor->v.cn[0] = ((u8 *)D_80153BC4)[0];
	vertexCursor->v.cn[1] = ((u8 *)D_80153BC4)[1];
	vertexCursor->v.cn[2] = ((u8 *)D_80153BC4)[2];
	vertexCursor->v.cn[3] = D_80153BCC;

	vertexCursor++;
	vertexCursor->v.ob[0] = (s16)(s32)(D_80153BB8.x - D_80153BC8);
	vertexCursor->v.ob[1] = (s16)(s32)D_80153BB8.y;
	vertexCursor->v.ob[2] = (s16)(s32)(D_80153BB8.z - D_80153BC8);
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = (*(u8 *)&D_80153BCD) << 6;
	vertexCursor->v.tc[1] = (*(u8 *)&D_80153BCE) << 6;
	vertexCursor->v.cn[0] = ((u8 *)D_80153BC4)[0];
	vertexCursor->v.cn[1] = ((u8 *)D_80153BC4)[1];
	vertexCursor->v.cn[2] = ((u8 *)D_80153BC4)[2];
	vertexCursor->v.cn[3] = D_80153BCC;

	vertexCursor++;
	vertexCursor->v.ob[0] = (s16)(s32)(D_80153BB8.x + D_80153BC8);
	vertexCursor->v.ob[1] = (s16)(s32)D_80153BB8.y;
	vertexCursor->v.ob[2] = (s16)(s32)(D_80153BB8.z - D_80153BC8);
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = 0;
	vertexCursor->v.tc[1] = (*(u8 *)&D_80153BCE) << 6;
	vertexCursor->v.cn[0] = ((u8 *)D_80153BC4)[0];
	vertexCursor->v.cn[1] = ((u8 *)D_80153BC4)[1];
	vertexCursor->v.cn[2] = ((u8 *)D_80153BC4)[2];
	vertexCursor->v.cn[3] = D_80153BCC;

	vertexCursor++;
	gSPVertex(displayListCursor++, K0_TO_PHYS(vertexCursor - 4), 4, 0);
	gSP2Triangles(displayListCursor++, 0, 1, 3, 0, 3, 1, 2, 0);
}

void func_800DB350_EA300(void) {
	f32 sp4;
	f32 temp_f0;
	f32 temp_f12;
	f32 temp_f14;
	f32 temp_f16;
	f32 temp_f18;

	temp_f0 = D_80153BC8 * D_80153AB8.up.x;
	temp_f12 = D_80153BC8 * D_80153AB8.up.y;
	temp_f14 = D_80153BC8 * D_80153AB8.up.z;
	temp_f16 = D_80153BC8;
	temp_f16 *= D_80153AB8.right.x;
	temp_f18 = D_80153BC8;
	temp_f18 *= D_80153AB8.right.y;
	sp4 = D_80153BC8;
	sp4 *= D_80153AB8.right.z;

	CacheCreateLines(vertexCursor, 4 * sizeof(Vtx)); /* all four written in full */
	vertexCursor->v.ob[0] = (s16)(s32)(D_80153BB8.x + temp_f0);
	vertexCursor->v.ob[1] = (s16)(s32)(D_80153BB8.y + temp_f12);
	vertexCursor->v.ob[2] = (s16)(s32)(D_80153BB8.z + temp_f14);
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = 0;
	vertexCursor->v.tc[1] = 0;
	vertexCursor->v.cn[0] = ((u8 *)D_80153BC4)[0];
	vertexCursor->v.cn[1] = ((u8 *)D_80153BC4)[1];
	vertexCursor->v.cn[2] = ((u8 *)D_80153BC4)[2];
	vertexCursor->v.cn[3] = D_80153BCC;

	vertexCursor++;
	vertexCursor->v.ob[0] = (s16)(s32)(D_80153BB8.x + temp_f16);
	vertexCursor->v.ob[1] = (s16)(s32)(D_80153BB8.y + temp_f18);
	vertexCursor->v.ob[2] = (s16)(s32)(D_80153BB8.z + sp4);
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = (*(u8 *)&D_80153BCD) << 6;
	vertexCursor->v.tc[1] = 0;
	vertexCursor->v.cn[0] = ((u8 *)D_80153BC4)[0];
	vertexCursor->v.cn[1] = ((u8 *)D_80153BC4)[1];
	vertexCursor->v.cn[2] = ((u8 *)D_80153BC4)[2];
	vertexCursor->v.cn[3] = D_80153BCC;

	vertexCursor++;
	vertexCursor->v.ob[0] = (s16)(s32)(D_80153BB8.x - temp_f0);
	vertexCursor->v.ob[1] = (s16)(s32)(D_80153BB8.y - temp_f12);
	vertexCursor->v.ob[2] = (s16)(s32)(D_80153BB8.z - temp_f14);
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = (*(u8 *)&D_80153BCD) << 6;
	vertexCursor->v.tc[1] = (*(u8 *)&D_80153BCE) << 6;
	vertexCursor->v.cn[0] = ((u8 *)D_80153BC4)[0];
	vertexCursor->v.cn[1] = ((u8 *)D_80153BC4)[1];
	vertexCursor->v.cn[2] = ((u8 *)D_80153BC4)[2];
	vertexCursor->v.cn[3] = D_80153BCC;

	vertexCursor++;
	vertexCursor->v.ob[0] = (s16)(s32)(D_80153BB8.x - temp_f16);
	vertexCursor->v.ob[1] = (s16)(s32)(D_80153BB8.y - temp_f18);
	vertexCursor->v.ob[2] = (s16)(s32)(D_80153BB8.z - sp4);
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = 0;
	vertexCursor->v.tc[1] = (*(u8 *)&D_80153BCE) << 6;
	vertexCursor->v.cn[0] = ((u8 *)D_80153BC4)[0];
	vertexCursor->v.cn[1] = ((u8 *)D_80153BC4)[1];
	vertexCursor->v.cn[2] = ((u8 *)D_80153BC4)[2];
	vertexCursor->v.cn[3] = D_80153BCC;

	vertexCursor++;
	gSPVertex(displayListCursor++, K0_TO_PHYS(vertexCursor - 4), 4, 0);
	gSP2Triangles(displayListCursor++, 0, 1, 3, 0, 3, 1, 2, 0);
}

void func_800DB714_EA6C4(void) {
	vertexCursor->v.ob[0] = (s16)(s32)(D_80153BB8.x + D_80153BC8);
	vertexCursor->v.ob[1] = (s16)(s32)(D_80153BB8.y + D_80153BC8);
	vertexCursor->v.ob[2] = (s16)(s32)D_80153BB8.z;
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = 0;
	vertexCursor->v.tc[1] = 0;
	vertexCursor->v.cn[0] = ((u8 *)D_80153BC4)[0];
	vertexCursor->v.cn[1] = ((u8 *)D_80153BC4)[1];
	vertexCursor->v.cn[2] = ((u8 *)D_80153BC4)[2];
	vertexCursor->v.cn[3] = D_80153BCC;

	vertexCursor++;
	vertexCursor->v.ob[0] = (s16)(s32)(D_80153BB8.x - D_80153BC8);
	vertexCursor->v.ob[1] = (s16)(s32)(D_80153BB8.y + D_80153BC8);
	vertexCursor->v.ob[2] = (s16)(s32)D_80153BB8.z;
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = (*(u8 *)&D_80153BCD) << 6;
	vertexCursor->v.tc[1] = 0;
	vertexCursor->v.cn[0] = ((u8 *)D_80153BC4)[0];
	vertexCursor->v.cn[1] = ((u8 *)D_80153BC4)[1];
	vertexCursor->v.cn[2] = ((u8 *)D_80153BC4)[2];
	vertexCursor->v.cn[3] = D_80153BCC;

	vertexCursor++;
	vertexCursor->v.ob[0] = (s16)(s32)(D_80153BB8.x - D_80153BC8);
	vertexCursor->v.ob[1] = (s16)(s32)(D_80153BB8.y - D_80153BC8);
	vertexCursor->v.ob[2] = (s16)(s32)D_80153BB8.z;
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = (*(u8 *)&D_80153BCD) << 6;
	vertexCursor->v.tc[1] = (*(u8 *)&D_80153BCE) << 6;
	vertexCursor->v.cn[0] = ((u8 *)D_80153BC4)[0];
	vertexCursor->v.cn[1] = ((u8 *)D_80153BC4)[1];
	vertexCursor->v.cn[2] = ((u8 *)D_80153BC4)[2];
	vertexCursor->v.cn[3] = D_80153BCC;

	vertexCursor++;
	vertexCursor->v.ob[0] = (s16)(s32)(D_80153BB8.x + D_80153BC8);
	vertexCursor->v.ob[1] = (s16)(s32)(D_80153BB8.y - D_80153BC8);
	vertexCursor->v.ob[2] = (s16)(s32)D_80153BB8.z;
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = 0;
	vertexCursor->v.tc[1] = (*(u8 *)&D_80153BCE) << 6;
	vertexCursor->v.cn[0] = ((u8 *)D_80153BC4)[0];
	vertexCursor->v.cn[1] = ((u8 *)D_80153BC4)[1];
	vertexCursor->v.cn[2] = ((u8 *)D_80153BC4)[2];
	vertexCursor->v.cn[3] = D_80153BCC;

	vertexCursor++;
	gSPVertex(displayListCursor++, K0_TO_PHYS(vertexCursor - 4), 4, 0);
	gSP2Triangles(displayListCursor++, 0, 1, 3, 0, 3, 1, 2, 0);
}

void func_800DBA9C_EAA4C(void) {
	vertexCursor->v.ob[0] = (s16)(s32)D_80153BB8.x;
	vertexCursor->v.ob[1] = (s16)(s32)(D_80153BB8.y + D_80153BC8);
	vertexCursor->v.ob[2] = (s16)(s32)(D_80153BB8.z + D_80153BC8);
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = 0;
	vertexCursor->v.tc[1] = 0;
	vertexCursor->v.cn[0] = ((u8 *)D_80153BC4)[0];
	vertexCursor->v.cn[1] = ((u8 *)D_80153BC4)[1];
	vertexCursor->v.cn[2] = ((u8 *)D_80153BC4)[2];
	vertexCursor->v.cn[3] = D_80153BCC;
	vertexCursor++;

	vertexCursor->v.ob[0] = (s16)(s32)D_80153BB8.x;
	vertexCursor->v.ob[1] = (s16)(s32)(D_80153BB8.y + D_80153BC8);
	vertexCursor->v.ob[2] = (s16)(s32)(D_80153BB8.z - D_80153BC8);
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = (u8)D_80153BCD << 6;
	vertexCursor->v.tc[1] = 0;
	vertexCursor->v.cn[0] = ((u8 *)D_80153BC4)[0];
	vertexCursor->v.cn[1] = ((u8 *)D_80153BC4)[1];
	vertexCursor->v.cn[2] = ((u8 *)D_80153BC4)[2];
	vertexCursor->v.cn[3] = D_80153BCC;
	vertexCursor++;

	vertexCursor->v.ob[0] = (s16)(s32)D_80153BB8.x;
	vertexCursor->v.ob[1] = (s16)(s32)(D_80153BB8.y - D_80153BC8);
	vertexCursor->v.ob[2] = (s16)(s32)(D_80153BB8.z - D_80153BC8);
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = (u8)D_80153BCD << 6;
	vertexCursor->v.tc[1] = (u8)D_80153BCE << 6;
	vertexCursor->v.cn[0] = ((u8 *)D_80153BC4)[0];
	vertexCursor->v.cn[1] = ((u8 *)D_80153BC4)[1];
	vertexCursor->v.cn[2] = ((u8 *)D_80153BC4)[2];
	vertexCursor->v.cn[3] = D_80153BCC;
	vertexCursor++;

	vertexCursor->v.ob[0] = (s16)(s32)D_80153BB8.x;
	vertexCursor->v.ob[1] = (s16)(s32)(D_80153BB8.y - D_80153BC8);
	vertexCursor->v.ob[2] = (s16)(s32)(D_80153BB8.z + D_80153BC8);
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = 0;
	vertexCursor->v.tc[1] = (u8)D_80153BCE << 6;
	vertexCursor->v.cn[0] = ((u8 *)D_80153BC4)[0];
	vertexCursor->v.cn[1] = ((u8 *)D_80153BC4)[1];
	vertexCursor->v.cn[2] = ((u8 *)D_80153BC4)[2];
	vertexCursor->v.cn[3] = D_80153BCC;

	vertexCursor++;
	gSPVertex(displayListCursor++, K0_TO_PHYS(&vertexCursor[-4]), 4, 0);
	gSP2Triangles(displayListCursor++, 0, 1, 3, 0, 3, 1, 2, 0);
}

// US func_800DBE20_EADD0 (src: GUESS, high)
// EU func_800DBE50_EB930
void SortEffectsByDistance(void) {
	s16 *position;
	f32 distances[0x1E];
	f32 four;
	u8 i;
	u8 backPos;

	four = 4.0f;
	backPos = 0x1D;
	i = 0; do {
		EffectSlot *effect;

		effect = &D_80154088[i];
		D_80157540[i] = 0xFE;
		if (effect->type != 0xFA) {
			if (!(effect->unk1 & 1)) {
				distances[i] = -2;
			} else {

				switch (effect->type) {
					case 0: {

						position = effectUnits[effect->unkA].position;
						distances[i] = sqrtf(SQ(position[2] - (D_80153BA0.z * four)) + SQ(position[0] - (D_80153BA0.x * four)));
						break;
					}
					case 1: {

						position = effectUnits[effect->unkA].position;
						distances[i] = sqrtf(SQ(position[2] - (D_80153BA0.z * four)) + SQ(position[0] - (D_80153BA0.x * four)));
						break;
					}
					case 5: {

						position = effectUnits[effect->unk6].position;
						distances[i] = sqrtf(SQ(position[2] - (D_80153BA0.z * four)) + SQ(position[0] - (D_80153BA0.x * four)));
						break;
					}
					default:
						break;
				}
			}
		} else {
			distances[i] = -1;
		}
		i++;
	} while (i < 0x1E);

	for (i = 0; i < 0x1E; i++) {

		if (-1 == distances[i]) {
			continue;
		}

		if (-2 == distances[i]) {
			D_80157540[backPos] = i;
			backPos--;
		} else {
			u8 pos;

			for (pos = 0; pos < 0x1E; pos++) {
				u8 slot;
				u8 end;

				slot = D_80157540[pos];
				if (slot == 0xFE) {
					D_80157540[pos] = i;
					pos = 0x1E;
				} else if (distances[slot] < distances[i]) {
					end = backPos;
					if (pos < backPos) {
						do {
							D_80157540[end] = D_80157540[end - 1];
							end--;
						} while (pos < end);
					}
					D_80157540[pos] = i;
					pos = 0x1E;
				}
			}
		}
	}
}

void func_800DC18C_EB13C(Vec3f *arg0, u8 *arg1, u8 *arg2, u16 arg3, u8 arg4) {
	f32 sp4;
	f32 temp_f0;
	f32 temp_f12;
	f32 temp_f14;
	f32 temp_f16;
	f32 temp_f18;

	temp_f0 = (f32)arg3 * D_80153AB8.up.x;
	temp_f12 = (f32)arg3 * D_80153AB8.up.y;
	temp_f14 = (f32)arg3 * D_80153AB8.up.z;
	temp_f16 = (f32)arg3 * D_80153AB8.right.x;
	temp_f18 = (f32)arg3 * D_80153AB8.right.y;
	sp4 = (f32)arg3 * D_80153AB8.right.z;

	vertexCursor->v.ob[0] = (s16)(s32)(arg0->x + temp_f0);
	vertexCursor->v.ob[1] = (s16)(s32)(arg0->y + temp_f12);
	vertexCursor->v.ob[2] = (s16)(s32)(arg0->z + temp_f14);
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = 0;
	vertexCursor->v.tc[1] = 0;
	vertexCursor->v.cn[0] = arg1[0];
	vertexCursor->v.cn[1] = arg1[1];
	vertexCursor->v.cn[2] = arg1[2];
	vertexCursor->v.cn[3] = arg4;

	vertexCursor++;
	vertexCursor->v.ob[0] = (s16)(s32)(arg0->x + temp_f16);
	vertexCursor->v.ob[1] = (s16)(s32)(arg0->y + temp_f18);
	vertexCursor->v.ob[2] = (s16)(s32)(arg0->z + sp4);
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = 0x800;
	vertexCursor->v.tc[1] = 0;
	vertexCursor->v.cn[0] = arg1[0];
	vertexCursor->v.cn[1] = arg1[1];
	vertexCursor->v.cn[2] = arg1[2];
	vertexCursor->v.cn[3] = arg4;

	vertexCursor++;
	vertexCursor->v.ob[0] = (s16)(s32)(arg0->x - temp_f0);
	vertexCursor->v.ob[1] = (s16)(s32)(arg0->y - temp_f12);
	vertexCursor->v.ob[2] = (s16)(s32)(arg0->z - temp_f14);
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = 0x800;
	vertexCursor->v.tc[1] = 0x800;
	vertexCursor->v.cn[0] = arg1[0];
	vertexCursor->v.cn[1] = arg1[1];
	vertexCursor->v.cn[2] = arg1[2];
	vertexCursor->v.cn[3] = arg4;

	vertexCursor++;
	vertexCursor->v.ob[0] = (s16)(s32)(arg0->x - temp_f16);
	vertexCursor->v.ob[1] = (s16)(s32)(arg0->y - temp_f18);
	vertexCursor->v.ob[2] = (s16)(s32)(arg0->z - sp4);
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = 0;
	vertexCursor->v.tc[1] = 0x800;
	vertexCursor->v.cn[0] = arg1[0];
	vertexCursor->v.cn[1] = arg1[1];
	vertexCursor->v.cn[2] = arg1[2];
	vertexCursor->v.cn[3] = arg4;

	vertexCursor++;
	vertexCursor->v.ob[0] = (s16)(s32)arg0->x;
	vertexCursor->v.ob[1] = (s16)(s32)arg0->y;
	vertexCursor->v.ob[2] = (s16)(s32)arg0->z;
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = 0x400;
	vertexCursor->v.tc[1] = 0x400;
	vertexCursor->v.cn[0] = arg2[0];
	vertexCursor->v.cn[1] = arg2[1];
	vertexCursor->v.cn[2] = arg2[2];
	vertexCursor->v.cn[3] = arg4;

	vertexCursor++;
	gSPVertex(displayListCursor++, K0_TO_PHYS(vertexCursor - 5), 5, 0);
	gSP2Triangles(displayListCursor++, 0, 1, 4, 0, 4, 1, 2, 0);
	gSP2Triangles(displayListCursor++, 4, 2, 3, 0, 0, 3, 4, 0);
}

void func_800DC5B8_EB568(Vec3f *arg0, f32 arg1, s8 arg2, s32 arg3) {
	Vec3f viewDir;
	Vec3f toTarget;
	Vec3f pos;
	Vec3f beamVec;
	f64 halfTurn;
	f32 four = 4;
	f32 facing;
	f32 angleDelta;
	f32 beamLen;
	u32 phase;
	u16 flicker;
	u8 i;
	u8 strength;
	EffectRgb col;
	Gfx *sync1;
	Gfx *sync2;
	Gfx *combine;
	Gfx *render;

	(void)arg3;

	D_80153BCD = 0x20;
	D_80153BCE = 0x20;

	viewDir.x = D_80153B90.x;
	viewDir.y = D_80153B90.y;
	viewDir.z = D_80153B90.z;
	NormalizeOutsideVec3f(&viewDir, &viewDir);

	toTarget.x = (D_80153BA0.x * four) - arg0->x; toTarget.y = (D_80153BA0.y * four) - arg0->y; toTarget.z = (D_80153BA0.z * four) - arg0->z;
	beamLen = GetOutsideVec3fMagnitude(&toTarget);
	NormalizeOutsideVec3f(&toTarget, &toTarget);

	facing = GetOutsideDotProductVec3f(&toTarget, &viewDir);

	if ((((f32)(s16)(0x4000 - func_80003680_4280(facing)) * 180.0) * (1.0 / 32768.0)) <= (halfTurn = (f64)180.0f)) {
		angleDelta = (halfTurn - (((f32)(s16)(0x4000 - func_80003680_4280(facing)) * 180.0) * (1.0 / 32768.0)));
	} else {
		angleDelta = -(halfTurn - (((f32)(s16)(0x4000 - func_80003680_4280(facing)) * 180.0) * (1.0 / 32768.0)));
	}

	if (angleDelta < 2.5) {
		strength = 0xFF;
	} else if (angleDelta < 5.0) {
		strength = ((f32)(5.0 - angleDelta) * 102.0);
	}

	if ((arg1 <= 150.0f) && (angleDelta < 15.0f)) {
		strength = 0xFF;
	}

	if ((arg1 > 330.0f) && (arg1 <= 3000.0f)) {
		strength = ((f32)strength * (f32)(0.00035714285714285714 * (3001.0f - arg1)));
	} else {
		if (3000.0f < arg1) {
			strength = 0;
		}
	}

	if (arg2 != -1) {
		strength = (((f32)strength * (f32)arg2) / 100);
	}

	if (D_8013E344_14D2F4 < strength) {
		D_8013E344_14D2F4 = strength;
	}
	if (D_8013E344_14D2F4 >= 0xB5) {
		D_8013E344_14D2F4 = 0xB4;
	}

	if ((angleDelta < 22.0f) && (angleDelta > 2.5) && (arg1 < 3000.0f)) {
		MultiplyOutsideVec3fByScalar(2 * facing, &viewDir, &pos);
		SubtractOutsideVec3f(&toTarget, &pos, &toTarget);
		MultiplyOutsideVec3fByScalar(beamLen, &toTarget, &beamVec);

		pos.x = (D_80153BA0.x * four) + beamVec.x; pos.y = (D_80153BA0.y * four) + beamVec.y; pos.z = (D_80153BA0.z * four) + beamVec.z;

		beamVec.x = arg0->x - pos.x; beamVec.y = arg0->y - pos.y; beamVec.z = arg0->z - pos.z;

		gDPPipeSync(sync1 = displayListCursor++);
		gDPSetCombineLERP(combine = displayListCursor++, 0, 0, 0, SHADE, TEXEL0, 0, SHADE, 0, 0, 0, 0, SHADE, TEXEL0, 0, SHADE, 0);
		gDPSetRenderMode(render = displayListCursor++, G_RM_AA_ZB_XLU_SURF, G_RM_AA_ZB_XLU_SURF2);
		gDPPipeSync(sync2 = displayListCursor++);
		gDPSetTextureImage(displayListCursor++, G_IM_FMT_I, G_IM_SIZ_16b, 1, K0_TO_PHYS(D_100DA00)); \
		gDPSetTile(displayListCursor++, G_IM_FMT_I, G_IM_SIZ_16b, 0, 0, G_TX_LOADTILE, 0, G_TX_CLAMP, 0, 0, G_TX_CLAMP, 0, 0); \
		sync1 = displayListCursor++; \
		sync1->words.w0 = _SHIFTL(G_RDPLOADSYNC, 24, 8); \
		sync1->words.w1 = 0; \
		gDPLoadBlock(displayListCursor++, G_TX_LOADTILE, 0, 0, 255, CALC_DXT_4b(32)); \
		sync2 = displayListCursor++; \
		sync2->words.w0 = _SHIFTL(G_RDPPIPESYNC, 24, 8); \
		sync2->words.w1 = 0; \
		gDPSetTile(displayListCursor++, G_IM_FMT_I, G_IM_SIZ_4b, 2, 0, G_TX_RENDERTILE, 0, G_TX_CLAMP, 0, 0, G_TX_CLAMP, 0, 0); \
		gDPSetTileSize(displayListCursor++, G_TX_RENDERTILE, 0, 0, 124, 124);

		if (angleDelta < 5.0) {
			beamLen = (f32)(u16)((3001.0 - (f64)arg1) / 16);
			beamLen *= 0.003921569f * (f32)(0xFF - strength);
			flicker = (u16)beamLen;
		} else {
			beamLen = (f32)(u16)(((f64)3001.0f - (f64)arg1) / 16);
			flicker = (u16)(beamLen / (angleDelta / 4));
		}

		if (flicker >= 0x100) {
			flicker = 0xFF;
		}

		phase = (u16)(arg1 / 20);
		for (i = 0; i < 6; i++) {
			u16 scale = D_8013DFB4_14CF64[i] * phase;
			f32 d = D_8013DFCC_14CF7C[i];

			col.r = D_8013E330_14D2E0[i].r;
			col.g = D_8013E330_14D2E0[i].g;
			col.b = D_8013E330_14D2E0[i].b;

			D_80153BB8.x = (f32)(arg0->x - (d * (beamVec.x / 4)));
			D_80153BB8.y = (f32)(arg0->y - (d * (beamVec.y / 4)));
			D_80153BB8.z = (f32)(arg0->z - (d * (beamVec.z / 4)));
			D_80153BC4 = &col;
			D_80153BC8 = (f32)scale;
			D_80153BCC = flicker;
			func_800DB350_EA300();
		}

		gDPSetTextureImage(displayListCursor++, G_IM_FMT_I, G_IM_SIZ_16b, 1, K0_TO_PHYS(D_100DC00)); \
		gDPSetTile(displayListCursor++, G_IM_FMT_I, G_IM_SIZ_16b, 0, 0, G_TX_LOADTILE, 0, G_TX_CLAMP, 0, 0, G_TX_CLAMP, 0, 0); \
		sync1 = displayListCursor++; \
		sync1->words.w0 = _SHIFTL(G_RDPLOADSYNC, 24, 8); \
		sync1->words.w1 = 0; \
		gDPLoadBlock(displayListCursor++, G_TX_LOADTILE, 0, 0, 255, CALC_DXT_4b(32)); \
		sync2 = displayListCursor++; \
		sync2->words.w0 = _SHIFTL(G_RDPPIPESYNC, 24, 8); \
		sync2->words.w1 = 0; \
		gDPSetTile(displayListCursor++, G_IM_FMT_I, G_IM_SIZ_4b, 2, 0, G_TX_RENDERTILE, 0, G_TX_CLAMP, 0, 0, G_TX_CLAMP, 0, 0); \
		gDPSetTileSize(displayListCursor++, G_TX_RENDERTILE, 0, 0, 124, 124);

		D_80153BB8.x = (f32)((f64)arg0->x + ((f64)(beamVec.x / 3) * 0.8));
		D_80153BB8.y = (f32)((f64)arg0->y + ((f64)(beamVec.y / 3) * 0.8));
		D_80153BB8.z = (f32)((f64)arg0->z + ((f64)(beamVec.z / 3) * 0.8));
		D_80153BC4 = &D_80153B80;
		D_80153BC8 = (f32)(u16)((f32)phase * 1);
		D_80153BCC = flicker;
		func_800DB350_EA300();

		D_80153BB8.x = arg0->x + ((beamVec.x / 3) * 2);
		D_80153BB8.y = arg0->y + ((beamVec.y / 3) * 2);
		D_80153BB8.z = arg0->z + ((beamVec.z / 3) * 2);
		D_80153BC8 = (f32)(u16)((f32)phase * 3.0);
		func_800DB350_EA300();
	}
}

// US func_800DD5E0_EC590
void DrawNonZBufferedEffects(void) { D_80156EDA = 0; func_800C978C_D873C(); }

// US func_800DD604_EC5B4 (src: GUESS, high)
// EU func_800DD634_ED114
void DrawZBufferedEffects(void) {
	u8 i;
	u8 effect;
	s32 type;

	D_80153B88 = 0;
	func_800C8814_D77C4();
	func_800CDDE4_DCD94();
	SortEffectsByDistance();
	SetZBufferedEffectRenderState();

	gDPPipeSync(D_8005BB30++);
	gSPClearGeometryMode(D_8005BB30++, G_ZBUFFER | G_TEXTURE_ENABLE | G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD | G_SHADING_SMOOTH | G_CLIPPING | 0xFF60CDF8);
	gDPSetCycleType(D_8005BB30++, G_CYC_1CYCLE);
	gSPSetGeometryMode(D_8005BB30++, G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH);
	gDPSetRenderMode(D_8005BB30++, G_RM_AA_ZB_XLU_LINE, G_RM_NOOP2);
	gDPSetCombineMode(D_8005BB30++, G_CC_SHADE, G_CC_SHADE);
	gDPPipeSync(D_8005BB30++);

	DrawGenericFlatEffects();
	func_800CB4F8_DA4A8();

	for (i = 0; i < 0x1E; i++) {
		effect = D_80157540[i];

		if (D_80156EDA >= 0x321) {
			continue;
		}

		if (D_80052ACB != 0) {
			continue;
		}

		if (effect == 0xFE) {
			continue;
		}

		type = D_80154088[effect].type;
		if (type == 0xFA) {
			continue;
		}

		switch (type) {
			case 1:
				func_800C3300_D22B0(effect);
				continue;
			case 0:
				func_800C25F8_D15A8(effect);
				continue;
			case 2:
				func_800C5D14_D4CC4(effect);
				continue;
			case 3:
				func_800C927C_D822C(effect);
				continue;
			case 4:
				func_800CABC8_D9B78(effect);
				continue;
			case 5:
				func_800CD7FC_DC7AC(effect);
				continue;
			case 9:
				func_800CE6E8_DD698(effect);
				continue;
			case 8:
				DrawLightningEffect(effect);
				continue;
			case 6:
				DrawSpinnerTrailEffect(effect);
				continue;
			case 7:
				func_800D7284_E6234(effect);
				continue;
		}

	}

	for (i = 0; i < 0x16; i++) {
		if (D_80156EDA >= 0x321) {
			continue;
		}

		if (D_80052ACB != 0) {
			continue;
		}

		type = D_801541F8[i].type;
		switch (type) {
			case 22:
				func_800C4274_D3224();
				continue;
			case 10:
				func_800C4CB8_D3C68();
				continue;
			case 15:
				func_800CC090_DB040();
				continue;
			case 16:
				func_800CCD54_DBD04();
				continue;
			case 18:
				func_800CF2E0_DE290();
				continue;
			case 21:
				func_800D2ECC_E1E7C();
				continue;
			case 24:
				func_800D45B4_E3564();
				continue;
			case 25:
				func_800D4C10_E3BC0();
				continue;
			case 26:
				DrawTripleSpinnerEffects();
				continue;
			case 27:
				func_800D7870_E6820();
				continue;
			case 28:
				func_800D8190_E7140();
				continue;
			case 29:
				func_800D9294_E8244();
				continue;
			case 11:
			case 12:
			case 13:
			case 14:
			case 17:
			case 19:
			case 20:
			case 23:
			case 31:
				continue;
			case 30:
				func_800D978C_E873C();
				continue;
		}

	}

	if ((currentLevel == LEVEL_JAVA) && (func_8000726C_7E6C(0x1EULL) == 0)) {
		DrawRain();
	} else if ((currentLevel == LEVEL_SIBERIA) && (D_80052ACA != GAME_PHASE_BOSS)) {
		DrawSnow();
	}

	func_800C6D80_D5D30();
	func_800D10D0_E0080();

	if (D_8013E344_14D2F4 >= 6) {
		DrawScreenFlash();
	}

	if (D_80156EDA >= 0x28B) {
		D_80156ED9 = 1;
	} else if (D_80156EDA >= 0x321) {
		D_80156ED9 = 2;
	} else {
		D_80156ED9 = 0;
	}
}

// US func_800DDB18_ECAC8 (src: GUESS, high)
void ClearGenericFlatEffects(void) {
	u8 i;

	for (i = 0; i < 0x50; i++) {
		D_80156EF0[i].unkA = 0;
	}
	D_80157530 = 0;
	D_80157531 = 0;
}

// US func_800DDB60_ECB10 (src: GUESS, high)
u8 AllocateGenericFlatEffect(s16 arg0, s16 arg1, s16 arg2, u8 arg3, u16 arg4) {
	u8 slot;
	u8 i;
	EffectParticleConfig *params;
	EffectParticleColor *colorParams;

	if ((D_80157530 >= 0x50) || (arg4 == 0)) {
		return 0xFF;
	}

	params = &D_8013DFF4_14CFA4[arg3];
	D_80156EF0[D_80157531].unk0 = arg0;
	D_80156EF0[D_80157531].unk2 = arg1;
	D_80156EF0[D_80157531].unk4 = arg2;
	D_80156EF0[D_80157531].unkC = arg3;
	D_80156EF0[D_80157531].unkF = 0;
	D_80156EF0[D_80157531].unkA = arg4;
	D_80156EF0[D_80157531].unk10 = params->sizeStep;
	D_80156EF0[D_80157531].unk11 = params->heightStep;
	D_80156EF0[D_80157531].unk12 = params->fadeStep;

	if (arg3 == 0xE) {
		D_80156EF0[D_80157531].unkE = 0;
	} else {
		D_80156EF0[D_80157531].unkE = func_800038E0_44E0() % params->phaseCount;
	}

	slot = D_80157531;
	colorParams = &((EffectParticleColor *)D_8013E06C_14D01C)[arg3];
	D_80156EF0[D_80157531].unkD = colorParams->alpha;
	D_80156EF0[D_80157531].unk6 = colorParams->r;
	D_80156EF0[D_80157531].unk7 = colorParams->g;
	D_80156EF0[D_80157531].unk8 = colorParams->b;

	for (i = slot; i < 0x50; i++) {
		if (D_80156EF0[i].unkA == 0) {
			D_80157531 = i;
			i = 0x50;
		}
	}

	D_80157530 += 1;
	return slot;
}

// US func_800DDD30_ECCE0 (src: GUESS, high)
void SetGenericFlatEffectPosition(u8 arg0, s16 arg1, s16 arg2, s16 arg3) {
	if (arg0 != 0xFF) {
		UnkFC8E8Entry *entry = &D_80156EF0[arg0];
		entry->unk0 = arg1;
		entry->unk2 = arg2;
		entry->unk4 = arg3;
	}
}

// US func_800DDD90_ECD40 (src: GUESS, high)
void SetGenericFlatEffectColor(u8 arg0, u8 arg1, u8 arg2, u8 arg3) {
	if (arg0 != 0xFF) {
		UnkFC8E8Entry *entry = &D_80156EF0[arg0];
		entry->unk6 = arg1;
		entry->unk7 = arg2;
		entry->unk8 = arg3;
	}
}

// US func_800DDDE4_ECD94 (src: GUESS, high)
void SetGenericFlatEffectSize(u8 arg0, u8 arg1) {
	if (arg0 != 0xFF) {
		UnkFC8E8Entry *entry = &D_80156EF0[arg0];
		entry->unkA = arg1;
	}
}

// US func_800DDE1C_ECDCC (src: GUESS, high)
void SetGenericFlatEffectAlpha(u8 arg0, u8 arg1)
{
	if (arg0 != 0xFF)
	{
		D_80156EF0[arg0].unkD = arg1;
	}
}

// US func_800DDE54_ECE04 (src: GUESS, high)
void SetGenericFlatEffectFadeStep(u8 arg0, s8 arg1) {
	if (arg0 != 0xFF) {
		D_80156EF0[arg0].unk12 = arg1;
	}
}

// US func_800DDE90_ECE40 (src: GUESS, high)
void SetGenericFlatEffectSteps(u8 arg0, s8 arg1, s8 arg2) {
	if (arg0 != 0xFF) {
		D_80156EF0[arg0].unk10 = arg1;
		D_80156EF0[arg0].unk11 = arg2;
	}
}

// US func_800DDEE0_ECE90 (src: GUESS, high)
void SetGenericFlatEffectDelay(u8 arg0, u8 arg1) {
	if (arg0 != 0xFF) {
		D_80156EF0[arg0].unkF = arg1;
	}
}

void func_800DDF18_ECEC8(u8 arg0) {
	if (arg0 != 0xFF) {
		D_80156EF0[arg0].unkA = 0;

		if (arg0 < D_80157531) {
			D_80157531 = arg0;
		}

		D_80157530 -= 1;
	}
}

// US func_800DE150_ED100 (src: GUESS, high)
void UpdateGenericFlatEffects(void) {
	s32 i;
	s16 activeCount;
	UnkFC8E8Entry *entry;

	i = 0;
	activeCount = 0;
	do {
		entry = &D_80156EF0[i];
		if (entry->unkA != 0) {
			activeCount++;
			if (entry->unkF == 0) {
				s8 decay;

				decay = entry->unk12;
				if (decay < entry->unkD) {
					entry->unkD = entry->unkD - decay;
					entry->unkE++;
					if (entry->unkE >= D_8013DFF4_14CFA4[entry->unkC].phaseCount) {
						entry->unkE = 0;
					}

					entry->unkA += entry->unk10;
					if (entry->unkA <= 0) {
						func_800DDF18_ECEC8((u8)i);
					}

					entry->unk2 += entry->unk11;
					if (entry->unkC == 0xE) {
						entry->unk6 = D_8013E0A8_14D058[((s32)entry->unkE >> 1) * 3];
						entry->unk7 = D_8013E0A8_14D058[((s32)entry->unkE >> 1) * 3 + 1];
						entry->unk8 = D_8013E0A8_14D058[((s32)entry->unkE >> 1) * 3 + 2];
					}
				} else {
					func_800DDF18_ECEC8((u8)i);
				}
			} else {
				entry->unkF--;
			}
		}
		i = (i + 1) & 0xFF;
	} while (i < 0x50);

	D_80157530 = activeCount;
}

// US func_800DE2E8_ED298 (src: GUESS, high)
// EU func_800DE318_EDDF8
void DrawGenericFlatEffects(void) {
	s32 i;

	i = 0;
	do {
		UnkFC8E8Entry *entry;
		u8 type;
		EffectParticleConfig *cfg;
		s32 texOffset;

		entry = &D_80156EF0[i];
		if ((entry->unkA != 0) && (IsPointInsideCameraCone(entry->unk0, entry->unk4, (s16)(s32)(D_80047954 * 4.0f), (s16)(s32)(D_8004795C * 4.0f), 0x4000 - cameraViewYaw) != 0) && (entry->unkF == 0)) {
			type = entry->unkC;

			if ((type != 0xFF) || (entry->unkE != 0xFF)) {
				gDPPipeSync(displayListCursor++);
				cfg = &D_8013DFF4_14CFA4[type];
				if (cfg->format == 0) {

					texOffset = ((cfg->dimensions.size.height * entry->unkE) * cfg->dimensions.size.width) / 2; gDPSetCombineLERP(displayListCursor++, 0, 0, 0, SHADE, TEXEL0, 0, SHADE, 0, 0, 0, 0, SHADE, TEXEL0, 0, SHADE, 0); gDPSetColorDither(displayListCursor++, G_CD_MAGICSQ); gDPSetAlphaDither(displayListCursor++, G_AD_PATTERN); gDPLoadTextureBlock_4b(displayListCursor++, (D_8013E0C0_14D070[type] + texOffset) & 0x1FFFFFFF, G_IM_FMT_I, cfg->dimensions.values[0], cfg->dimensions.values[1], 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
				} else if (cfg->format == 1) {

					texOffset = (cfg->dimensions.size.height * entry->unkE) * cfg->dimensions.size.width; gDPSetCombineLERP(displayListCursor++, SHADE, 0, TEXEL0, 0, SHADE, 0, TEXEL0, 0, SHADE, 0, TEXEL0, 0, SHADE, 0, TEXEL0, 0); gDPLoadTextureBlock(displayListCursor++, (D_8013E0C0_14D070[type] + texOffset) & 0x1FFFFFFF, G_IM_FMT_IA, G_IM_SIZ_8b, cfg->dimensions.values[0], cfg->dimensions.values[1], 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
				}

				D_80153BCD = cfg->dimensions.values[0];
				D_80153BCE = cfg->dimensions.values[1];
				gDPPipeSync(displayListCursor++);
			}

			cfg = &D_8013DFF4_14CFA4[type]; D_80153BB8.x = D_80156EF0[i].unk0; D_80153BB8.y = D_80156EF0[i].unk2; D_80153BB8.z = D_80156EF0[i].unk4; D_80153BC4 = &entry->unk6; D_80153BC8 = (f32)entry->unkA; D_80153BCC = entry->unkD; switch (cfg->drawMode) {
				case 0:
					func_800DB350_EA300();
					break;

				case 2:
					func_800DAFCC_E9F7C();
					break;

				default:
					break;
			}
		}

		i = (i + 1) & 0xFF;
	} while (i < 0x50);
}

void func_800DE9B8_ED968(s16 arg0, s16 arg1, s16 arg2, u8 arg3) {
	AllocateGenericFlatEffect(arg0, arg1, arg2, 1, (s32) arg3);
}

void func_800DEA08_ED9B8(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s8 arg4, s8 arg5, u8 arg6, u8 arg7, u8 arg8, u8 arg9, u8 arg10) {
	u8 slot;
	UnkFC8E8Entry *entry;

	slot = AllocateGenericFlatEffect(arg0, arg1, arg2, 3, (s32) arg3);
	if (slot != 0xFF) {
		entry = &D_80156EF0[slot];
		entry->unkD = arg7;
		entry->unk12 = (s8) ((s32) arg7 / (s32) arg6);
		entry->unk6 = arg8;
		entry->unk7 = arg9;
		entry->unk8 = arg10;
		entry->unk10 = arg4;
		entry->unk11 = arg5;
	}
}

void func_800DEADC_EDA8C(s16 arg0, s16 arg1, s16 arg2, s16 arg3) {
	u32 slot;
	s16 val;

	slot = AllocateGenericFlatEffect(arg0, arg1, arg2, 2, (func_800038E0_44E0() % 15) + 0x19);
	if (slot != 0xFF) {
		val = arg3 + 0x78;
		if (val >= 0x100) {
			val = 0xFF;
		}
		D_80156EF0[slot & 0xFF].unkD = val;
	}
}

void func_800DEB7C_EDB2C(u16 arg0, u8 arg1, s16 arg2) {
	s16 sp46;
	s16 sp44;
	s32 unused;
	s16 sp3E;
	s16 sp3C;
	u8 sp3B;
	s16 sp38;
	s16 sp36;
	u8 slot;

	sp3E = D_8013DB10_14CAC0[currentLevel - 1][D_80052B34->typeIndex].xOffset * 2;
	sp3C = D_8013DB10_14CAC0[currentLevel - 1][D_80052B34->typeIndex].yOffset * 2;
	sp3B = D_8013DB10_14CAC0[currentLevel - 1][D_80052B34->typeIndex].type + arg0 / 4;
	sp36 = sins(D_80052B34->facing);
	sp38 = coss(D_80052B34->facing);
	sp46 = (s16)(s32)(D_80052B34->positionX + ((f32)sp38 * (1.0 / 32768.0)) * sp3E + ((f32)sp36 * (1.0 / 32768.0)) * (f64)arg2 + (f64)(func_800038E0_44E0() % 8) - 4.0);
	sp44 = D_80052B34->positionY + sp3C;
	sp36 = coss(D_80052B34->facing);
	sp38 = sins(D_80052B34->facing);
	slot = AllocateGenericFlatEffect(sp46, sp44, (s16)(s32)(D_80052B34->positionZ + ((f32)sp38 * (1.0 / 32768.0)) * (f64)sp3E - ((f64)(f32)sp36 * (1.0 / 32768.0)) * (f64)arg2 + (f64)(func_800038E0_44E0() % 8) - 4.0), 3, sp3B);
	if (slot != 0xFF) {
		D_80156EF0[slot].unkD = (s8)(0xDC - arg1 / 2);
		D_80156EF0[slot].unk6 = arg1;
		D_80156EF0[slot].unk7 = arg1;
		D_80156EF0[slot].unk8 = arg1;
		D_80156EF0[slot].unk10 = (s8)(sp3B / 12);
		D_80156EF0[slot].unk11 = (s8)(sp3B / 8);
	}
}

u8 func_800DEE5C_EDE0C(s16 arg0, s16 arg1, s16 arg2, u8 arg3, s8 arg4) {
	u8 slot;

	slot = AllocateGenericFlatEffect(arg0, arg1, arg2, 6, 0xA);
	SetGenericFlatEffectFadeStep(slot, arg4);
	SetGenericFlatEffectSteps(slot, arg3, 0);
	return slot;
}

void func_800DEED0_EDE80(s16 arg0, s16 arg1, s16 arg2, u8 arg3, u8 arg4) {
	SetGenericFlatEffectAlpha(AllocateGenericFlatEffect(arg0, arg1, arg2, 5, (s32) arg3), arg4);
}

void func_800DEF2C_EDEDC(s16 arg0, s16 arg1, s16 arg2, u8 arg3, u8 arg4) {
	u8 slot;
	u8 var_s0;
	u8 var_s1;

	var_s0 = 0;
	var_s1 = 0;
	for (var_s1 = 0; var_s1 < arg4; var_s1++) {
			slot = AllocateGenericFlatEffect(arg0, arg1, arg2, 4, 2);
			SetGenericFlatEffectAlpha(slot, arg3);
			SetGenericFlatEffectDelay(slot, var_s0);
			var_s0 += 0xC;
	}
}

// Create an explosion and its associated secondary effects.
s16 func_800DF038_EDFE8(s16 arg0, s16 arg1, s16 arg2, u16 arg3, u8 arg4, s8 *arg5) {
	s16 i;
	s16 j;
	s32 r0;
	s16 result;
	s32 random;
	u16 temp;
	u8 k;
	u8 slot;
	u8 tempColors[4][3];

	func_800038E0_44E0();

	if (func_800B93AC_C835C(arg0, arg2, (u16)(arg3 * 2), D_80047954 * 4.0f, D_8004795C * 4.0f,
	0x4000 - cameraViewYaw) != 0) {

		if (arg3 < 0x1E) {
			arg3 = 0x1E;
		}

		if (arg3 >= 0x12D) {
			arg3 = 0x12C;
		}

		if ((arg1 < (waterLevel - 0x32)) && ((currentLevel != LEVEL_SIBERIA) || (currentShieldWallIndex != 2) || (gameplayMode != GAMEPLAY_MODE_UNKB))) {

			for (i = 0; i < 4; i++) {
				for (j = 0; j < 3; j++) {
					if (currentLevel == LEVEL_COMET) {
						tempColors[i][j] = D_8013DF9C_14CF4C[i][j];
					} else {
						tempColors[i][j] = D_8013DF90_14CF40[i][j];
					}
				}
			}

			result = func_800C613C_D50EC(arg0, arg1, arg2, arg3, tempColors[0]);
			for (i = 0; i < arg3 / 10; i++) {
				r0 = func_800038E0_44E0();
				r0 &= 0xFFFF;
				random = func_800038E0_44E0();
				func_800D8FA0_E7F50((r0 % arg3) + arg0 - (arg3 >> 1), arg1,
				(random % arg3) + arg2 - (arg3 >> 1));
			}
		} else {
			result = func_800C613C_D50EC(arg0, arg1, arg2, arg3, arg5);
		}

		if (result != -3) {

			if (arg3 >= 0x12C) {
				func_80135D44_144CF4(arg0, arg1, arg2, 8.0f);
			} else if (arg3 >= 0x96) {
				func_80135D44_144CF4(arg0, arg1, arg2, 3.0f);
			} else if (arg3 >= 0x50) {
				func_80135D44_144CF4(arg0, arg1, arg2, 2.0f);
			}

			if (arg3 >= 0x51) {
				func_800DEE5C_EDE0C(arg0, arg1, arg2, (arg3 / 10) + 0x14, 6);
				func_80137234_1461E4(0x15F, arg0, arg1, arg2, (arg3 / 10));
			}

			slot = AllocateGenericFlatEffect(arg0, arg1, arg2, 7, arg3 * 8);
			SetGenericFlatEffectAlpha(slot, 0xB4);
			slot = AllocateGenericFlatEffect(arg0, arg1, arg2, 7, arg3 * 6);
			SetGenericFlatEffectAlpha(slot, 0x6E);
			SetGenericFlatEffectDelay(slot, 1);

			if (D_80153B87 == 0) {
				temp = arg3 / 6;
				if (temp >= 0x29) {
					temp = 0x28;
				}
				CreateDirectionalSparksEffect(arg0, arg1, arg2, 0, 0x7F, 0, arg3, 0xB4, temp, 6, 0xFF, 0xFF, 0xFF);
			}

			if (arg3 < 0x96) {
				func_80137234_1461E4(0xEA, arg0, arg1, arg2, arg3);
			} else if (arg3 >= 0x191) {
				func_80137234_1461E4(0xE8, arg0, arg1, arg2, arg3);
			} else {
				func_80137234_1461E4(0xE9, arg0, arg1, arg2, arg3);
			}

			for (k = 0; k < arg4; k++) {
				random = func_800038E0_44E0();
				CreateExplosionChunk(arg0, arg1, arg2, arg3, result, arg3,
				D_8013DD20_14CCD0[random % 8], 0);
			}

			if (arg3 < 0x96) {
				func_800DEA08_ED9B8(arg0, arg1, arg2, arg3, arg3 / 16, 1, 0x1E, 0xFA, 0x32, 0x32, 0x32);
			} else {
				func_800DEA08_ED9B8(arg0, arg1, arg2, arg3, arg3 / 16, 1, 0x3C, 0xFA, 0x32, 0x32, 0x32);
			}

		}
		return result;
	}
	return -3;
}

// US (func_800DF848_EE7F8)
s16 CreateColoredExplosionEffect(s16 arg0, s16 arg1, s16 arg2, u16 arg3, u8 arg4) {
	s32 randVal;
	s16 colorRow;
	u8 tempColors[4][3];
	s16 i;
	s16 j;

	colorRow = func_800038E0_44E0() % 10;
	randVal = func_800038E0_44E0();

	for (i = 0; i < 4; i++) {
		for (j = 0; j < 3; j++) {
			if (i < 2) {
				tempColors[i][j] = D_8013E348_14D2F8[colorRow][i * 3 + j];
			} else {
				tempColors[i][j] = D_8013E384_14D334[(s16)(randVal % 10)][i * 3 + j - 6];
			}
		}
	}

	return func_800DF038_EDFE8(arg0, arg1, arg2, arg3, arg4, tempColors[0]);
}

s32 func_800DF9C8_EE978(s16 arg0, s16 arg1, s16 arg2, u16 arg3, u8 arg4, void *arg5) {
	s32 result;

	D_80153B87 = 1;
	result = func_800DF038_EDFE8(arg0, arg1, arg2, arg3, (s32) arg4, arg5);
	D_80153B87 = 0;
	return result;
}

void func_800DFA34_EE9E4(s16 arg0, s16 arg1, s16 arg2, u16 arg3, u8 arg4) {
	D_80153B87 = 1;
	CreateColoredExplosionEffect(arg0, arg1, arg2, arg3, (s32) arg4);
	D_80153B87 = 0;
}

void func_800DFA98_EEA48(s8 arg0[][3]) {
	s32 i;
	s32 j;
	s16 temp;

	for (i = 0; i < 4; i = (i + 1) & 0xFF) {
		for (j = 0; j < 3; j = (j + 1) & 0xFF) {
			temp = D_8013DF84_14CF34[(i * 3) + j] + (func_800038E0_44E0() % 120) - 0x3C;
			if (temp < 0) {
				temp = 0;
			} else if (temp >= 0x100) {
				temp = 0xFF;
			}
			arg0[i][j] = temp;
		}
	}
}

// large explosion effect with smaller random explosions
void func_800DFBA8_EEB58(s16 arg0, s16 arg1, s16 arg2, u16 arg3, u8 arg4) {
	u8 unused; /* Preserve the original local stack layout. */
	s8 sp68[4][3];
	u16 tempS1;
	u16 tempS2;
	u16 tempS3;
	s32 count;
	s32 radius;

	func_800DF038_EDFE8(arg0, arg1, arg2, arg3, 0, D_8013DF84_14CF34);
	func_80135D44_144CF4(arg0, arg1, arg2, 10.0f);

	count = arg4;
	arg4 = 1;
	radius = arg3;
	if (count >= 2) {
		do {
			func_800DFA98_EEA48(sp68);
			func_801371B8_146168(0, 0xE8, arg0, arg1, arg2, 0.6f);
			tempS1 = func_800038E0_44E0();
			tempS2 = func_800038E0_44E0();
			tempS3 = func_800038E0_44E0();
			arg3 = ((func_800038E0_44E0() % (radius / 2)) + radius) - (radius / 4);
			func_800DF9C8_EE978(
				((tempS1 % radius) * 2) + arg0 - radius,
				((tempS2 % radius) * 2) + arg1 - radius,
				((tempS3 % radius) * 2) + arg2 - radius,
				arg3,
				0,
				sp68);
			arg4++;
		} while (arg4 < count);
	}
}

void func_800DFE68_EEE18(s16 arg0, s16 arg1, s16 arg2) {
	func_800DEA08_ED9B8(arg0, arg1, arg2, 0xF, 2, 1, 0x14, 0xFF, 0xFF, 0xFA, 0xDC);
}

void func_800DFEE4_EEE94(s16 arg0, s16 arg1, s16 arg2) {
	func_800DEA08_ED9B8(arg0, arg1, arg2, 0xF, 2, 1, 0x14, 0xFF, 0xFF, 0xFA, 0xDC);
	CreateDirectionalSparksEffect(arg0, arg1, arg2, 0, 0x7F, 0, 0x32, 0xFA, func_800038E0_44E0() % 4, 3, 0xFF, 0xFF, 0xDC);
}

void func_800DFFC4_EEF74(s16 arg0, s16 arg1, s16 arg2) {
	if (gameState & 3) {
		func_800DEA08_ED9B8(arg0, arg1, arg2, 0x28, 8, 4, 0x14, 0xC8, D_8013E3C0_14D370[currentLevel - 1].r, D_8013E3C0_14D370[currentLevel - 1].g, D_8013E3C0_14D370[currentLevel - 1].b);
		CreateSpurtEffect(arg0, arg1, arg2, 0, 0x7F, 0, 0x32, 4, func_800038E0_44E0() % 4, 0xFF, D_8013E3C0_14D370[currentLevel - 1].r, D_8013E3C0_14D370[currentLevel - 1].g, D_8013E3C0_14D370[currentLevel - 1].b, 0xFF);
	}
}

void func_800E00F4_EF0A4(u8 arg0, u8 arg1) {
	EffectSlot *entry = &D_801541F8[arg1];

	entry->type = arg0;
	entry->unk1 = 0;
	entry->numUints = 0;
	entry->unk6 = -6;
	entry->unk8 = -6;
}

// Init Special Effects?
// US func_800E0134_EF0E4 (src: GUESS, high)
void InitSpecialEffects(void) {
	u8 i;
	u16 j;
	u16 k;
	LaserEntry *entry;
	u8 tempA3;
	u8 tempA0;

	D_80153AB0 = 0;
	D_80153B87 = 0;
	D_80156ED9 = 0;

	tempA0 = 0x28;
	tempA3 = 0xFF;
	D_80153B80 = tempA3;
	*(&D_80153B80 + 1) = tempA3;
	*(&D_80153B80 + 2) = tempA3;
	D_80153B84 = tempA0;
	*(&D_80153B84 + 1) = tempA0;
	*(&D_80153B84 + 2) = tempA0;

	func_800A1764_B0714();
	InitPrecipitation();
	ClearGenericFlatEffects();

	for (i = 0; i < 0x1E; i++) {
		D_80154088[i].type = 0xFA;
		D_80154088[i].numUints = 0;
	}

	for (i = 0; i < 0x16; i++) {
		D_801541F8[i].type = 0xFA;
		D_801541F8[i].numUints = 0;
	}

	for (k = 0; k < 0x190; k++) {
		effectUnits[k].unk0 = 0;
		effectUnits[k].unk1 = 0xFF;
	}

	entry = D_80152D00;
	for (j = 0; j < 0x40; j++) {
		entry[j].type = 0;
	}
	ModClearPlasmaBolts();

	D_80154310 = 0;
	D_8015430E = 0;
	D_80154304 = 0;

	func_800E00F4_EF0A4(0x0A, 0x00);
	func_800E00F4_EF0A4(0x0B, 0x01);
	func_800E00F4_EF0A4(0x0C, 0x02);
	func_800E00F4_EF0A4(0x0D, 0x03);
	func_800E00F4_EF0A4(0x0E, 0x04);
	func_800E00F4_EF0A4(0x0F, 0x05);
	func_800E00F4_EF0A4(0x10, 0x06);
	func_800E00F4_EF0A4(0x13, 0x09);
	func_800E00F4_EF0A4(0x12, 0x08);
	func_800E00F4_EF0A4(0x14, 0x0A);
	func_800E00F4_EF0A4(0x11, 0x07);
	func_800E00F4_EF0A4(0x15, 0x0B);
	func_800E00F4_EF0A4(0x16, 0x0C);
	func_800E00F4_EF0A4(0x17, 0x0D);
	func_800E00F4_EF0A4(0x18, 0x0E);
	func_800E00F4_EF0A4(0x19, 0x0F);
	func_800E00F4_EF0A4(0x1A, 0x10);
	func_800E00F4_EF0A4(0x1B, 0x11);
	func_800E00F4_EF0A4(0x1C, 0x12);
	func_800E00F4_EF0A4(0x1D, 0x13);
	func_800E00F4_EF0A4(0x1E, 0x14);
	func_800E00F4_EF0A4(0x1F, 0x15);

	D_8015430C = 0;
	if (currentLevel == LEVEL_GREECE) {
		func_801184E4_127494(0);
	} else if (currentLevel == LEVEL_JAVA) {
		func_801184E4_127494(1);
	}

	func_800E552C_F44DC();
}

void func_800E049C_EF44C(s16 arg0, s16 arg1, s16 arg2) {
	s32 pad;
	u16 sp42;
	u16 sp40;

	sp40 = func_800038E0_44E0();
	sp42 = func_800038E0_44E0();
	CreateSpurtEffect(arg0, arg1, arg2, (s8) (((s32) sp40 % 10) - 0x14), 0x7F, ((s32) sp42 % 10) - 0x14, 0x28, 6, (func_800038E0_44E0() % 3) + 3, 0xA0, 0xB4, 0xBE, 0xFF, 0xC8);
}

void func_800E05B4_EF564(s16 arg0, s16 arg1, s16 arg2, s16 arg3) {
	s32 pad;
	u16 sp52;
	u16 sp50;
	u16 sp4E;

	if ((gameState & 3) == 3) {
		arg3 = arg3 / 16;
		if (arg3 <= 0) {
			arg3 = 1;
		}
		if (arg3 >= 16) {
			arg3 = 0xF;
		}

		sp4E = func_800038E0_44E0();
		sp50 = func_800038E0_44E0();
		sp52 = func_800038E0_44E0();
		pad = func_800038E0_44E0();

		CreateSpurtEffect(arg0, arg1, arg2,
			(s8) (((s32) sp4E % 120) - 0x3C), 0x7F, ((s32) sp50 % 120) - 0x3C,
			arg3 + 0xF, 4, ((s32) sp52 % arg3) + arg3,
			(pad % 90) + 0x28,
			0xC8, 0, 0x14, 0xFF);
	}
}

void func_800E0764_EF714(s16 arg0) {
	s32 pad;
	u16 sp52;
	u16 sp50;
	u16 sp4E;
	u16 sp4C;

	if ((gameState & 3) == 3) {
		arg0 = arg0 / 16;
		if (arg0 <= 0) {
			arg0 = 1;
		}
		if (arg0 >= 0x10) {
			arg0 = 0xF;
		}
		sp4C = func_800038E0_44E0();
		sp4E = func_800038E0_44E0();
		sp50 = func_800038E0_44E0();
		sp52 = func_800038E0_44E0();
		pad = func_800038E0_44E0();
		CreateSpurtEffect(D_80052B34->positionX, (s16) (((s32) sp4C % 20) + D_80052B34->positionY + 0x1E), D_80052B34->positionZ, (s8) (((s32) sp4E % 120) - 0x3C), 0x7F, ((s32) sp50 % 120) - 0x3C, arg0 + 0xF, 4, ((s32) sp52 % arg0) + arg0, (pad % 90) + 0x28, 0xC8, 0, 0x14, 0xFF);
	}
}

void func_800E093C_EF8EC(s16 arg0, s16 arg1, s16 arg2, u16 arg3) {
	s32 effectIndex;
	u16 rand0;
	u16 rand1;
	u16 rand2;

	if (gameState & 3) {
		rand2 = func_800038E0_44E0();
		rand1 = func_800038E0_44E0();
		rand0 = func_800038E0_44E0();
		effectIndex = CreateSpurtEffect(arg0, arg1, arg2, (s8) (((s32) rand2 % 50) - 0x19), 0x7F,
			((s32) rand1 % 50) - 0x19, 0x50, 8, ((s32) rand0 % 10) + 0x14,
			(func_800038E0_44E0() % 0x37) + 0x23,
			D_8013E3C0_14D370[currentLevel - 1].r, D_8013E3C0_14D370[currentLevel - 1].g, D_8013E3C0_14D370[currentLevel - 1].b, 0xFF);
		if (effectIndex != 0xFB) {
			*(s16 *)&effectUnits[D_80154088[(u8) effectIndex].unk8].unkE = arg3;
		}
	}
}

void func_800E0AE0_EFA90(s16 arg0, s16 arg1, s16 arg2, u16 arg3) {
	s32 effectIndex;
	u16 sp4A;
	u16 sp48;
	u16 sp46;

	if (gameState & 3) {
		sp46 = func_800038E0_44E0();
		sp48 = func_800038E0_44E0();
		sp4A = func_800038E0_44E0();
		effectIndex = CreateSpurtEffect(arg0, arg1, arg2, (s8) (((s32) sp46 % 50) - 0x19), 0x50,
			((s32) sp48 % 50) - 0x19, 0x19, 5, ((s32) sp4A % 8) + 0xC,
			(func_800038E0_44E0() % 0x23) + 0x69,
			D_8013E3C0_14D370[currentLevel - 1].r, D_8013E3C0_14D370[currentLevel - 1].g, D_8013E3C0_14D370[currentLevel - 1].b, 0xFF);
		if (effectIndex != 0xFB) {
			*(s16 *)&effectUnits[D_80154088[(u8) effectIndex].unk8].unkE = arg3;
		}
	}
}

void func_800E0D28_EFCD8(s16 arg0, s16 arg1, s16 arg2) {
	u8 i;
	u8 temp_v0;
	EffectSlot *spEffect;
	Unk80154318Entry *fxEntry;

	for (i = 0; i < 0x1E; i++) {
		spEffect = &D_80154088[i];
		if (spEffect->type == 4) {
			fxEntry = &effectUnits[spEffect->unk6];
			if ((fxEntry->unk14 == 1) && (arg0 == fxEntry->unk8) && (arg1 == fxEntry->unkA) && (arg2 == fxEntry->unkC)) {
				func_800DAF24_E9ED4(i);
				return;
			}
		}
	}

	temp_v0 = CreateSpurtEffect(arg0, arg1, arg2, 1, 0x78, 1, 0x28, 3, 0, 0x5A, 0x96, 0xB4, 0xFF, 0x6E);
	if (temp_v0 != 0xFB) {
		spEffect = &D_80154088[temp_v0];
		effectUnits[spEffect->unk6].unk14 = 1;
	}
}

void func_800E0E9C_EFE4C(s16 arg0, s16 arg1, u16 arg2)
{
	u16 *new_var;
	new_var = &arg2;
	AllocateGenericFlatEffect(arg0, (s16)((((s32)arg2) / 2) + waterLevel), arg1, 0, (s32)(*new_var));
	func_800DEF2C_EDEDC(arg0, (s16)(waterLevel + 4), arg1, 0x64, 2);
	func_801372B4_146264(arg0, (s16)(waterLevel + 4), arg1, 1);
}

// US func_800E0F4C_EFEFC (src: EXE, high)
void CreateExplosion(s16 arg0, s16 arg1, s16 arg2, s32 arg3) {
	Unk800E0F4CEntry *entry;
	u16 radius;
	EffectColorPalette sp5C;

	sp5C = D_8013E3E8_14D398;

	if (arg3 < 0x16) {
		func_80137234_1461E4(0xEA, arg0, arg1, arg2, 0);
	} else if (arg3 >= 0x19) {
		func_80137234_1461E4(0xE8, arg0, arg1, arg2, 0);
	} else {
		func_80137234_1461E4(0xE9, arg0, arg1, arg2, 0);
	}

	entry = &D_8013DD40_14CCF0[arg3];
	if (arg3 == 0) {
		func_800DFE68_EEE18(arg0, arg1, arg2);
	} else if ((arg3 == 2) || (arg3 == 3)) {
		func_800DFEE4_EEE94(arg0, arg1, arg2);
	} else if (arg3 == 1) {
		AllocateGenericFlatEffect(arg0, waterLevel + 0xD, arg2, 0, 0x19);
		func_800DEF2C_EDEDC(arg0, waterLevel + 4, arg2, 0x32, 1);
	} else if (arg3 == 4) {
		CreateShieldWallRippleEffect(arg0, arg1, arg2, 0, 0x50);
		CreateDirectionalSparksEffect(arg0, arg1, arg2, 0, 0x7F, 0, 0x32, 0xFA, (func_800038E0_44E0() % 4) + 4, 3, 0xBE, 0xFF, 0xE6);
	} else if (arg3 == 5) {
		CreateShieldWallRippleEffect(arg0, arg1, arg2, 1, 0x50);
		CreateDirectionalSparksEffect(arg0, arg1, arg2, 0, 0x7F, 0, 0x32, 0xFA, (func_800038E0_44E0() % 4) + 4, 3, 0xBE, 0xFF, 0xE6);
	} else if (arg3 == 6) {
		func_800DFFC4_EEF74(arg0, arg1, arg2);
	} else if (arg3 == 7) {
		radius = (func_800038E0_44E0() % 40) + 0x28;
		func_800DF038_EDFE8(arg0, arg1, arg2, radius, 0, sp5C.bytes);
	} else if (arg3 == 8) {
		AllocateGenericFlatEffect(arg0, waterLevel + 0x12, arg2, 0, 0x23);
		func_800DEF2C_EDEDC(arg0, waterLevel + 3, arg2, 0x32, 2);
	} else if ((arg3 == 9) || (arg3 == 0xA)) {
		radius = (func_800038E0_44E0() % 40) + 0x28;
		func_800DF038_EDFE8(arg0, arg1, arg2, radius, 0, sp5C.bytes);
	} else if (arg3 == 0xB) {
		radius = (func_800038E0_44E0() % 40) + 0x28;
		func_800DF038_EDFE8(arg0, arg1, arg2, radius, 0, sp5C.bytes);
		CreateShieldWallRippleEffect(arg0, arg1, arg2, 0, 0x50);
	} else if (arg3 == 0xC) {
		radius = (func_800038E0_44E0() % 40) + 0x28;
		func_800DF038_EDFE8(arg0, arg1, arg2, radius, 0, sp5C.bytes);
		CreateShieldWallRippleEffect(arg0, arg1, arg2, 1, 0x50);
	} else if (arg3 == 0xD) {
		func_800DFFC4_EEF74(arg0, arg1, arg2);
	} else if (arg3 == 0xE) {
		radius = (func_800038E0_44E0() % 8) + 8;
		func_800DF9C8_EE978(arg0, arg1, arg2, radius, 0, D_8013E3D0_14D380);
	} else if (arg3 == 0xF) {
		AllocateGenericFlatEffect(arg0, waterLevel + 0x12, arg2, 0, 0x23);
		func_800DEF2C_EDEDC(arg0, waterLevel + 3, arg2, 0x32, 2);
	} else if ((arg3 == 0x10) || (arg3 == 0x11)) {
		radius = (func_800038E0_44E0() % 8) + 8;
		func_800DF9C8_EE978(arg0, arg1, arg2, radius, 0, D_8013E3D0_14D380);
	} else if (arg3 == 0x12) {
		radius = (func_800038E0_44E0() % 8) + 8;
		func_800DF9C8_EE978(arg0, arg1, arg2, radius, 0, D_8013E3D0_14D380);
		CreateShieldWallRippleEffect(arg0, arg1, arg2, 0, 0x50);
	} else if (arg3 == 0x13) {
		radius = (func_800038E0_44E0() % 8) + 8;
		func_800DF9C8_EE978(arg0, arg1, arg2, radius, 0, D_8013E3D0_14D380);
		CreateShieldWallRippleEffect(arg0, arg1, arg2, 1, 0x50);
	} else if (arg3 == 0x14) {
		func_800DFFC4_EEF74(arg0, arg1, arg2);
	} else if ((arg1 < waterLevel) && (waterLevel < (arg1 + 0xC8))) {
		func_800E0E9C_EFE4C(arg0, arg2, entry->unkA << 2);
	} else if ((arg3 >= 0x15) && (arg3 < 0x1D)) {
		func_800DF038_EDFE8(arg0, arg1, arg2, entry->unk8, 0, 0);
	} else if (arg3 == 0x1D) {
		func_800DF038_EDFE8(arg0, arg1, arg2, 0x96, 0, (s8 *)D_8013E3DC_14D38C);
	} else if (arg3 == 0x1E) {
		AllocateGenericFlatEffect(arg0, arg1, arg2, 0xE, 0x18);
	} else {
		return;
	}

	if ((entry->unk9 != 0) && (waterLevel < arg1)) {
		StartFireEffect(arg0, arg1, arg2, entry->unk9, (func_800038E0_44E0() % 50) + 0x78, 0xFF, 0xAA, 0x1E);
	}
}

void func_800E1C10_F0BC0(void) {
	static s16 D_8013E3F4_14D3A4 = 0;
	static s16 D_8013E3F8_14D3A8 = 0;
	D_80153B90.x = (f32)D_80153BAC - D_80153BA0.x;
	D_80153B90.y = (f32)D_80153BAE - D_80153BA0.y;
	D_80153B90.z = (f32)D_80153BB0 - D_80153BA0.z;
	D_80156EE4.unk0 = D_80052B34->positionX - D_80156EDC.unk0;
	D_80156EE4.unk2 = D_80052B34->positionY - D_80156EDC.unk2;
	D_80156EE4.unk4 = D_80052B34->positionZ - D_80156EDC.unk4;
	func_800DABBC_E9B6C();
	UpdateGenericFlatEffects();
	if (D_8013E3F4_14D3A4 < (s32)D_80154304) {
		D_8013E3F4_14D3A4 = D_80154304;
	}
	if (D_8013E3F8_14D3A8 < D_8015430E) {
		D_8013E3F8_14D3A8 = D_8015430E;
	}
	D_80156EDC.unk0 = D_80052B34->positionX;
	D_80156EDC.unk2 = D_80052B34->positionY;
	D_80156EDC.unk4 = D_80052B34->positionZ;
}

u32 D_pad14D3AA[3] = { 0 };
u8 precipitationSpawnTimer = 0; // US D_8013E408_14D3B8
EffectRgb D_8013E40C_14D3BC = { 0xFF, 0x80, 0x80 };

void func_800E1D48_F0CF8(u16 arg0, u8 arg1) {
	s32 skipSecondCall = 0;
	s32 shouldClamp = 0;
	s16 tempA2;

	if (D_80052B34->fuel == 0) {
		return;
	}

	if ((func_800038E0_44E0() % 100) < (arg0 + 30)) {
		switch (currentLevel) {
			case LEVEL_GREECE:
				if ((D_80052B34->typeIndex == VEHICLE_GREECE_CRUISER) || (D_80052B34->typeIndex == VEHICLE_GREECE_PANZERKAMPFWAGEN) || (D_80052B34->typeIndex == VEHICLE_GREECE_MK_I_CROCODILE) || (D_80052B34->typeIndex == VEHICLE_GREECE_LIFEBOAT)) {
					shouldClamp = 1;
				}
				break;

			case LEVEL_JAVA:
				switch (D_80052B34->typeIndex) {
					case VEHICLE_JAVA_CABLE_CAR:
						return;

					case VEHICLE_JAVA_HOWITZER:
					case VEHICLE_JAVA_JAGDPANTHER:
					case VEHICLE_JAVA_TIGER:
					case VEHICLE_JAVA_LIFEBOAT:
						shouldClamp = 1;
						break;

					default:
						break;
				}
				break;

			case LEVEL_AMERICA: {
				s32 vehicleType;
				vehicleType = D_80052B34->typeIndex;
				if ((vehicleType == VEHICLE_AMERICA_SAND_MINX) || (vehicleType == VEHICLE_AMERICA_DUSTY) || (vehicleType == VEHICLE_AMERICA_RGM_PATON)) {
					shouldClamp = 1;
				}
				break;
			}

			case LEVEL_SIBERIA:
				switch (D_80052B34->typeIndex) {
					case VEHICLE_SIBERIA_DOZER:
						skipSecondCall = 1;
						shouldClamp = 1;
						break;
					case VEHICLE_SIBERIA_LOCOMOV:
						shouldClamp = 1;
						break;
					default:
						break;
				}
				break;

			default:
				break;
		}

		if (shouldClamp != 0) {
			if (arg1 >= 0xC9) {
				arg1 = 0xC8;
			}
		}

		if (((shouldClamp == 0) && (arg1 < 0xA7)) || ((shouldClamp != 0) && (arg1 < 0xC9))) {
			tempA2 = D_8013DB10_14CAC0[currentLevel - 1][D_80052B34->typeIndex].zOffset;
			func_800DEB7C_EDB2C(arg0, arg1, tempA2);
			if ((tempA2 != 0) && (skipSecondCall == 0)) {
				func_800DEB7C_EDB2C(arg0, arg1, -tempA2);
			}
		}
	}
}

void func_800E1F70_F0F20(VehicleInstance *arg0) {
	u8 speed;

	if (-arg0->forwardSpeed < arg0->forwardSpeed) {
		speed = arg0->forwardSpeed;
	} else {
		speed = -arg0->forwardSpeed;
	}

	if (arg0->typeIndex == VEHICLE_ADAM) {
		if ((func_800038E0_44E0_U16() % 30) < (speed + 10)) {
			func_800DEED0_EDE80(
				D_80052B34->positionX + (func_800038E0_44E0_U16() % 28) - 14,
				waterLevel + 3,
				D_80052B34->positionZ + (func_800038E0_44E0_U16() % 28) - 14,
				(func_800038E0_44E0_U16() % 5) + speed + 10,
				(func_800038E0_44E0_U16() % 10) + speed + 45);
		}
	} else if ((func_800038E0_44E0_U16() % 40) < (speed + 10)) {
		if (vehicleTypes[arg0->typeIndex].typeFlags & 0x20000) {
			func_800DEED0_EDE80(
				arg0->positionX + (func_800038E0_44E0_U16() % 40) - 20,
				waterLevel + 3,
				arg0->positionZ + (func_800038E0_44E0_U16() % 40) - 20,
				vehicleTypes[arg0->typeIndex].collisionRadius + (func_800038E0_44E0_U16() % 40),
				(func_800038E0_44E0_U16() % 10) + (speed / 2) + 60);
		} else {
			func_800DEED0_EDE80(
				arg0->positionX + (func_800038E0_44E0_U16() % 40) - 20,
				waterLevel + 3,
				arg0->positionZ + (func_800038E0_44E0_U16() % 40) - 20,
				vehicleTypes[arg0->typeIndex].collisionRadius / 2 + (func_800038E0_44E0_U16() % 20),
				(func_800038E0_44E0_U16() % 10) + (speed / 2) + 60);
		}
	}
}

void func_800E24B8_F1468(u8 arg0) {
	if ((func_800038E0_44E0_U16() % 40) < (BH_ABS(alienInstances[arg0].speed >> 5) + 10)) {
		func_800DEED0_EDE80(
			alienInstances[arg0].positionX + (func_800038E0_44E0_U16() % 30) - 15,
			waterLevel + 5,
			alienInstances[arg0].positionZ + (func_800038E0_44E0_U16() % 30) - 15,
			alienTypes[alienInstances[arg0].typeIndex].collisionRadius / 2 + (func_800038E0_44E0_U16() % 20),
			(func_800038E0_44E0_U16() % 10) + 50);
	}
}

// US func_800E2668_F1618
void InitPrecipitation(void) {

	if (currentLevel == LEVEL_JAVA) {
		precipitationColor.r = 0x96;
		precipitationColor.g = 0xDC;
		precipitationColor.b = 0xF0;
		precipitationTargetColor.r = 0x96;
		precipitationTargetColor.g = 0xDC;
		precipitationTargetColor.b = 0xF0;
	} else if (currentLevel == LEVEL_SIBERIA) {
		precipitationColor.r = 0xF0;
		precipitationColor.g = 0xF0;
		precipitationColor.b = 0xF0;
		precipitationTargetColor.r = 0xF0;
		precipitationTargetColor.g = 0xF0;
		precipitationTargetColor.b = 0xF0;
	}
	precipitationParticleCount = 0;
	precipitationTargetCount = 0x34;
}

// US func_800E2720_F16D0
void SetPrecipitationIntensity(s32 intensity) {
	precipitationTargetCount = intensity / 6;
	if (precipitationTargetCount >= 0xC9) {
		precipitationTargetCount = 0xC8;
	}
}

// US func_800E2750_F1700
void ResetPrecipitationParticle(u8 particleIndex) {
	precipitationParticles[particleIndex].x = (s16)((func_800038E0_44E0() % displayWidth) * 0x10);
	precipitationParticles[particleIndex].y = 0;
	if (currentLevel == LEVEL_JAVA) {
		precipitationParticles[particleIndex].fallSpeed = (s16)((func_800038E0_44E0() % 125) + 75);
	} else if (currentLevel == LEVEL_SIBERIA) {
		precipitationParticles[particleIndex].fallSpeed = (s16)((func_800038E0_44E0() % 75) + 25);
	}
}

// US func_800E2830_F17E0
void UpdatePrecipitation(void) {
	u8 particleIndex;
	s16 timerOrSway;
	s32 fallSpeed;
	s16 removedParticle;
	s32 xOffset;
	u8 *spawnTimer;
	removedParticle = 0;
	spawnTimer = &precipitationSpawnTimer;
	timerOrSway = *spawnTimer;
	if (timerOrSway == 5) {
		if (precipitationParticleCount < precipitationTargetCount) {
			ResetPrecipitationParticle(precipitationParticleCount);
			precipitationParticleCount++;
		}
		*spawnTimer = 0;
	} else {
		*spawnTimer = timerOrSway + 1;
	}

	precipitationSlant = (s8)(Atan2s(D_80153B90.z, D_80153B90.x) / 2048);
	if ((precipitationSlant >= 8) && (precipitationSlant < 16)) {
		precipitationSlant = 15 - precipitationSlant;
	} else if ((precipitationSlant < -7) && (precipitationSlant >= -15)) {
		precipitationSlant = -15 - precipitationSlant;
	} else if ((precipitationSlant == 16) || (precipitationSlant == -16)) {
		precipitationSlant = 0;
	}

	if ((precipitationTargetColor.r < precipitationColor.r) && (precipitationColor.r >= 3)) {
		precipitationColor.r -= 3;
	} else if ((precipitationColor.r < precipitationTargetColor.r) && (precipitationColor.r < 0xFD)) {
		precipitationColor.r += 3;
	}

	if ((precipitationTargetColor.g < precipitationColor.g) && (precipitationColor.g >= 3)) {
		precipitationColor.g -= 3;
	} else if ((precipitationColor.g < precipitationTargetColor.g) && (precipitationColor.g < 0xFD)) {
		precipitationColor.g += 3;
	}

	if ((precipitationTargetColor.b < precipitationColor.b) && (precipitationColor.b >= 3)) {
		precipitationColor.b -= 3;
	} else if ((precipitationColor.b < precipitationTargetColor.b) && (precipitationColor.b < 0xFD)) {
		precipitationColor.b += 3;
	}

	for (particleIndex = 0; particleIndex < precipitationParticleCount; particleIndex++) {

		if (currentLevel == LEVEL_SIBERIA) {
			timerOrSway = sins((u16)(particleIndex + D_80052A8C) << 11);
			fallSpeed = (u16)precipitationParticles[particleIndex].fallSpeed;
			xOffset = (s16)((((f32)timerOrSway * (1.0 / 32768.0)) * (precipitationParticleCount / 5 + 0x10)) + ((precipitationSlant * fallSpeed * 2) >> 4));
		} else {
			fallSpeed = (u16)precipitationParticles[particleIndex].fallSpeed;
			xOffset = (s16)((s32)((u32)fallSpeed * precipitationSlant * 2) >> 4);
		}

		xOffset &= 0xFFFF;
		precipitationParticles[particleIndex].x += xOffset;
		precipitationParticles[particleIndex].y += fallSpeed;

		if (screenHeight * 0x10 < precipitationParticles[particleIndex].y) {
			if ((precipitationTargetCount < precipitationParticleCount) && (removedParticle == 0)) {
				removedParticle = 1;
				precipitationParticleCount--;
				if (precipitationParticleCount != particleIndex) {
					precipitationParticles[particleIndex] = precipitationParticles[precipitationParticleCount];
					particleIndex--;
				}
			} else {
				ResetPrecipitationParticle(particleIndex);
			}
		} else {
			if ((displayWidth * 0x10) < precipitationParticles[particleIndex].x) {
				precipitationParticles[particleIndex].x = 0;
				if (currentLevel == LEVEL_JAVA) {
					precipitationParticles[particleIndex].fallSpeed = (s16)((func_800038E0_44E0() % 100) + 0x4B);
				} else if (currentLevel == LEVEL_SIBERIA) {
					precipitationParticles[particleIndex].fallSpeed = (s16)((func_800038E0_44E0() % 75) + 0x19);
				}
			} else if (precipitationParticles[particleIndex].x < 0) {
				precipitationParticles[particleIndex].x = displayWidth * 0x10;
				if (currentLevel == LEVEL_JAVA) {
					precipitationParticles[particleIndex].fallSpeed = (s16)((func_800038E0_44E0() % 100) + 0x4B);
				} else if (currentLevel == LEVEL_SIBERIA) {
					precipitationParticles[particleIndex].fallSpeed = (s16)((func_800038E0_44E0() % 75) + 0x19);
				}
			}
		}

	}
}

// US func_800E2DB4_F1D64
void SetPrecipitationRenderState(void) {
	gDPPipeSync(displayListCursor++);
	gSPClearGeometryMode(displayListCursor++, 0xFFFFFFFF);
	gSPTexture(displayListCursor++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
	gDPSetTextureFilter(displayListCursor++, G_TF_BILERP);
	gDPSetColorDither(displayListCursor++, G_CD_MAGICSQ);
	gDPSetTexturePersp(displayListCursor++, G_TP_NONE);
	gDPSetRenderMode(displayListCursor++, G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2);
	gDPSetTextureLUT(displayListCursor++, G_TT_NONE);
	gDPSetCombineLERP(displayListCursor++, 0, 0, 0, PRIMITIVE, PRIMITIVE, 0, TEXEL0, 0, 0, 0, 0, PRIMITIVE, PRIMITIVE, 0, TEXEL0, 0);
}

// US func_800E2ED4_F1E84
void DrawRain(void) {
	s32 textureS;
	u8 particleIndex;

	if (D_801493CC == 0) {
		SetPrecipitationRenderState();

		if (precipitationSlant < 0) {
			gDPLoadTextureBlock_4b(displayListCursor++, K0_TO_PHYS(rainStreakTextures[0 - precipitationSlant]), G_IM_FMT_I, 16, 16, 0, G_TX_MIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, 4, 5, G_TX_NOLOD, G_TX_NOLOD);
			textureS = 0x200;
		} else {
			gDPLoadTextureBlock_4b(displayListCursor++, K0_TO_PHYS(rainStreakTextures[precipitationSlant]), G_IM_FMT_I, 16, 16, 0, G_TX_MIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, 4, 5, G_TX_NOLOD, G_TX_NOLOD);
			textureS = 0;
		}

		gDPPipeSync(displayListCursor++);

		for (particleIndex = 0; particleIndex < precipitationParticleCount; particleIndex++) {

			gDPSetPrimColor(displayListCursor++, 0, 0, precipitationColor.r, precipitationColor.g, precipitationColor.b, 0x23);

			gDPPipeSync(displayListCursor++);

			gSPTextureRectangle(displayListCursor++, ((precipitationParticles[particleIndex].x >> 4) * 4), ((precipitationParticles[particleIndex].y >> 4) * 4), (((precipitationParticles[particleIndex].x >> 4) + 0x10) << 2), (((precipitationParticles[particleIndex].y >> 4) + 0x10) << 2), G_TX_RENDERTILE, textureS, 0, 0x0400, 0x0400);

			gDPPipeSync(displayListCursor++);

		}
	}
}

// US func_800E32C4_F2274
void DrawSnow(void) {
	PrecipitationParticle *particles;
	u16 fallSpeed;
	s32 textureStep;
	s32 widthShift;
	s32 heightShift;
	s32 spriteSize;
	s32 particleIndex;

	if (D_801493CC == 0) {
		SetPrecipitationRenderState();

		gDPLoadTextureBlock_4b(displayListCursor++, K0_TO_PHYS(D_100AD70), G_IM_FMT_I, 16, 16, 0, G_TX_MIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, 4, 5, G_TX_NOLOD, G_TX_NOLOD);
		gDPPipeSync(displayListCursor++);

		particles = precipitationParticles;
		for (particleIndex = 0; particleIndex < precipitationParticleCount; particleIndex++) {
			gDPSetPrimColor(displayListCursor++, 0, 0, precipitationColor.r, precipitationColor.g, precipitationColor.b, 0xDC);
			gDPPipeSync(displayListCursor++);

			fallSpeed = particles[particleIndex].fallSpeed;
			widthShift = 4;
			if (fallSpeed < 0x28) {
				heightShift = 0xB;
				spriteSize = 2;
			} else if (fallSpeed < 0x41) {
				widthShift = 3;
				heightShift = 0xB;
				spriteSize = 3;
			} else if (fallSpeed < 0x50) {
				widthShift = 2;
				heightShift = 0xB;
				spriteSize = 4;
			} else if (fallSpeed < 0x5F) {
				widthShift = 3;
				heightShift = 0xA;
				spriteSize = 5;
			} else {
				widthShift = 1;
				heightShift = 0xB;
				spriteSize = 8;
			}

			textureStep = widthShift << heightShift;
			gSPTextureRectangle(displayListCursor++, (particles[particleIndex].x >> 4) * 4, (particles[particleIndex].y >> 4) * 4, ((particles[particleIndex].x >> 4) + spriteSize) * 4, ((particles[particleIndex].y >> 4) + spriteSize) * 4, G_TX_RENDERTILE, 0, 0, textureStep, textureStep);
			gDPPipeSync(displayListCursor++);

		}
	}
}

void func_800E35E0_F2590(u8 arg0)
{
	if (D_8013E344_14D2F4 < arg0)
	{
		D_8013E344_14D2F4 = arg0;
	}
}

// US func_800E360C_F25BC (src: GUESS, medium)
// EU func_800E363C_F311C
void DrawScreenFlash(void) {
	gDPPipeSync(displayListCursor++);
	gSPClearGeometryMode(displayListCursor++, G_ZBUFFER | G_FOG);
	gDPSetRenderMode(displayListCursor++, G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2);
	gDPSetTextureLUT(displayListCursor++, G_TT_NONE);
	gDPSetCombineMode(displayListCursor++, G_CC_PRIMITIVE, G_CC_PRIMITIVE);
	gDPSetPrimColor(displayListCursor++, 0, 0, 255, 255, 255, D_8013E344_14D2F4);
	gDPPipeSync(displayListCursor++);
	gDPFillRectangle(displayListCursor++, 0, 0, displayWidth, screenHeight);
	D_8013E344_14D2F4 = 0;
}

void func_800E3928_F28D8(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, s32 arg6, s16 arg7, u8 arg8) {
	s16 rot;
	s16 x1;
	s16 unused;
	s16 z1;
	s16 x2;
	s16 z2;
	s16 unused2;
	u8 red0;
	u8 green0;
	u8 blue0;
	u8 alpha0;
	u8 red1;
	u8 alpha1;
	u8 green1;
	u8 blue1;
	s16 size;
	u8 unused3;
	f32 stepScale;
	s32 difference;
	Gfx *gfx;

	rot = Atan2s((f32)(arg3 - arg0), (f32)(arg5 - arg2)) + 0x4000;

	stepScale = (f32)(0xFF / D_8013DD18_14CCC8[arg8]);

	switch (arg8) {
		case 0:
			if (arg7 == D_8013DD18_14CCC8[arg8]) {
				red0 = 0xFA; green0 = 0x50; blue0 = 0x64; alpha0 = 0xFF; red1 = 0xFF; alpha1 = 0xFF; green1 = 0; blue1 = 0;
			} else {
				red0 = 0x96; green0 = 0; blue0 = 0; alpha0 = ((u8)((f32)arg7 * stepScale) >> 1); red1 = 0x96; alpha1 = 0; green1 = 0; blue1 = 0;
			}
			size = 0xC;
			break;
		case 1:
			if (arg7 == D_8013DD18_14CCC8[arg8]) {
				red0 = 0xFF; green0 = 0x96; blue0 = 0; alpha0 = 0xFF;
				red1 = 0xFF; alpha1 = 0x96; green1 = 0; blue1 = 0x32;
			} else {
				red0 = 0x96; green0 = 0; blue0 = 0; alpha0 = ((u8)((f32)arg7 * stepScale) >> 1);
				red1 = 0x96; alpha1 = 0; green1 = 0; blue1 = 0;
			}
			size = 0xA;
			break;
		case 2:
			if (arg7 >= D_8013DD18_14CCC8[arg8] - 1) {
				red0 = 0xFF; green0 = 0xFF; blue0 = 0x78; alpha0 = 0xFF;
				red1 = 0xFF; alpha1 = 0x64; green1 = 0x64; blue1 = 0x32;
				func_80135D44_144CF4(arg3, arg4, arg5, 2.0f);
			} else {
				red0 = 0xAA; green0 = 0xAA; blue0 = 0x64; alpha0 = ((u8)((f32)arg7 * stepScale) >> 1);
				red1 = 0xFF; alpha1 = 0xFF; green1 = 0xFF; blue1 = 0;
			}
			size = 0x1E;
			break;
		case 3:
			red0 = 0xFF; green0 = 0xFF; blue0 = 0x78; alpha0 = 0xFF;
			red1 = 0xFF; alpha1 = 0x64; green1 = 0x64; blue1 = 0x32;
			size = 0xF;
			break;
		case 5:
			difference = arg7;
			if (difference == D_8013DD18_14CCC8[arg8]) {
				red0 = 0xFF; green0 = 0xFF; blue0 = 0x78; alpha0 = 0xFF;
				red1 = 0xFF; alpha1 = 0x64; green1 = 0x64; blue1 = 0x32;
			} else {
				difference = (s16)(D_8013DD18_14CCC8[arg8] - difference);
				red0 = 0xFF; green0 = 255.0f - (f32)difference * stepScale; blue0 = 0; alpha0 = ((u8)((f32)arg7 * stepScale) >> 1);
				red1 = 0xFF; alpha1 = 0x64; green1 = 0x64; blue1 = 0;
			}
			size = 0xA;
			break;
		case 6:
			difference = arg7;
			if (difference == D_8013DD18_14CCC8[arg8]) {
				red0 = 0xDC; green0 = 0x8C; blue0 = 0; alpha0 = 0xFF;
				red1 = 0xDC; alpha1 = 0x8C; green1 = 0; blue1 = 0xFF;
			} else {
				difference = (s16)(D_8013DD18_14CCC8[arg8] - difference);

				red0 = ((((35.0f / (f32)(u32)D_8013DD18_14CCC8[arg8]) * difference) * 3) + 220.0f) > 255.0f ? 255.0f : ((((35.0f / (f32)(u32)D_8013DD18_14CCC8[arg8]) * difference) * 3) + 220.0f);
				green0 = ((((115.0f / (f32)(u32)D_8013DD18_14CCC8[arg8]) * difference) * 3) + 140.0f) > 255.0f ? 255.0f : ((((115.0f / (f32)(u32)D_8013DD18_14CCC8[arg8]) * difference) * 3) + 140.0f);
				blue0 = (((f32)difference * stepScale) * 3) > 255.0f ? 255.0f : (((f32)difference * stepScale) * 3); alpha0 = ((u8)((f32)arg7 * stepScale) >> 1);
				red1 = red0; alpha1 = green0; green1 = blue0; blue1 = 0;
			}
			size = 0xC;
			break;
		case 4:
			difference = arg7;
			if (difference > (D_8013DD18_14CCC8[arg8] >> 1)) {
				red0 = 0xFF; green0 = 0xFF; blue0 = 0; alpha0 = 0x46;
				red1 = 0xFF; alpha1 = 0xFF; green1 = 0; blue1 = 0;
			} else {
				s32 dec;
				difference = (s16)((D_8013DD18_14CCC8[arg8] >> 1) - difference);
				red0 = 0xFF; green0 = 255.0f - ((f32)difference * stepScale) * 2;
				dec = 0x46 - ((difference * 0x46) / (D_8013DD18_14CCC8[arg8] >> 1));
				blue0 = 0;
				if (dec < 0) {
					alpha0 = 0;
				} else {
					alpha0 = dec;
				}
				red1 = 0xFF; alpha1 = 0xFF; green1 = 0; blue1 = 0;
			}
			size = 0x14;
			break;
	}

	if (arg8 == 3) {
		x1 = (s16)((f32)(D_8013DD18_14CCC8[arg8] - arg7 + size) * D_80153AB8.up.x);
		z1 = (s16)((f32)(D_8013DD18_14CCC8[arg8] - arg7 + size) * D_80153AB8.up.z);
		x2 = (s16)((f32)(D_8013DD18_14CCC8[arg8] - arg7 + size) * D_80153AB8.right.x);
		z2 = (s16)((f32)(D_8013DD18_14CCC8[arg8] - arg7 + size) * D_80153AB8.right.z);
	} else {
		x1 = (size + D_8013DD18_14CCC8[arg8] - arg7) * ((f32)coss((u16)rot) * (1.0 / 32768.0));
		z1 = (size + D_8013DD18_14CCC8[arg8] - arg7) * ((f32)sins((u16)rot) * (1.0 / 32768.0));
		x2 = (size + D_8013DD18_14CCC8[arg8] - arg7) * ((f32)coss((u16)rot) * (1.0 / 32768.0));
		z2 = (size + D_8013DD18_14CCC8[arg8] - arg7) * ((f32)sins((u16)rot) * (1.0 / 32768.0));
	}

	vertexCursor->v.ob[0] = arg0;
	vertexCursor->v.ob[1] = arg1;
	vertexCursor->v.ob[2] = arg2;
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = -0x20;
	vertexCursor->v.tc[1] = -0x20;
	vertexCursor->v.cn[0] = red0;
	vertexCursor->v.cn[1] = green0;
	vertexCursor->v.cn[2] = blue0;
	vertexCursor->v.cn[3] = alpha0;
	vertexCursor++;

	vertexCursor->v.ob[0] = arg3;
	vertexCursor->v.ob[1] = arg4;
	vertexCursor->v.ob[2] = arg5;
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = 0x7E0;
	vertexCursor->v.tc[1] = -0x20;
	vertexCursor->v.cn[0] = red0;
	vertexCursor->v.cn[1] = green0;
	vertexCursor->v.cn[2] = blue0;
	vertexCursor->v.cn[3] = alpha0;
	vertexCursor++;

	vertexCursor->v.ob[0] = arg0 + x1;
	vertexCursor->v.ob[1] = arg1;
	vertexCursor->v.ob[2] = arg2 + z1;
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = -0x20;
	vertexCursor->v.tc[1] = 0x1E0;
	vertexCursor->v.cn[0] = red1;
	vertexCursor->v.cn[1] = alpha1;
	vertexCursor->v.cn[2] = green1;
	vertexCursor->v.cn[3] = blue1;
	vertexCursor++;

	vertexCursor->v.ob[0] = arg0 - x1;
	vertexCursor->v.ob[1] = arg1;
	vertexCursor->v.ob[2] = arg2 - z1;
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = -0x20;
	vertexCursor->v.tc[1] = 0x1E0;
	vertexCursor->v.cn[0] = red1;
	vertexCursor->v.cn[1] = alpha1;
	vertexCursor->v.cn[2] = green1;
	vertexCursor->v.cn[3] = blue1;
	vertexCursor++;

	vertexCursor->v.ob[0] = arg3 + x2;
	vertexCursor->v.ob[1] = arg4;
	vertexCursor->v.ob[2] = arg5 + z2;
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = 0x7E0;
	vertexCursor->v.tc[1] = 0x1E0;
	vertexCursor->v.cn[0] = red1;
	vertexCursor->v.cn[1] = alpha1;
	vertexCursor->v.cn[2] = green1;
	vertexCursor->v.cn[3] = blue1;
	vertexCursor++;

	vertexCursor->v.ob[0] = arg3 - x2;
	vertexCursor->v.ob[1] = arg4;
	vertexCursor->v.ob[2] = arg5 - z2;
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = 0x7E0;
	vertexCursor->v.tc[1] = 0x1E0;
	vertexCursor->v.cn[0] = red1;
	vertexCursor->v.cn[1] = alpha1;
	vertexCursor->v.cn[2] = green1;
	vertexCursor->v.cn[3] = blue1;
	vertexCursor++;

	gfx = displayListCursor++;
	gfx->words.w0 = _SHIFTL(G_RDPPIPESYNC, 24, 8); gfx->words.w1 = 0;
	gSPTexture(displayListCursor++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_OFF);
	gDPSetCombineMode(displayListCursor++, G_CC_SHADE, G_CC_SHADE);
	gDPSetRenderMode(displayListCursor++, G_RM_AA_ZB_XLU_SURF, G_RM_AA_ZB_XLU_SURF2);
	gSPClearGeometryMode(displayListCursor++, G_LIGHTING);
	gSPSetGeometryMode(displayListCursor++, G_SHADING_SMOOTH);
	gfx = displayListCursor++;
	gfx->words.w0 = _SHIFTL(G_RDPPIPESYNC, 24, 8); gfx->words.w1 = 0;
	gSPVertex(displayListCursor++, K0_TO_PHYS(vertexCursor - 6), 6, 0);
	gSP2Triangles(displayListCursor++, 0, 4, 2, 0, 0, 1, 4, 0);
	gSP2Triangles(displayListCursor++, 0, 3, 1, 0, 3, 5, 1, 0);

	if (arg6 != 0) {
		gfx = displayListCursor++;
	gfx->words.w0 = _SHIFTL(G_RDPPIPESYNC, 24, 8); gfx->words.w1 = 0;
		gSPTexture(displayListCursor++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_OFF);
		gDPSetCombineMode(displayListCursor++, G_CC_SHADE, G_CC_SHADE);
		gDPSetRenderMode(displayListCursor++, G_RM_AA_ZB_OPA_SURF, G_RM_AA_ZB_OPA_SURF2);
	}
}

void func_800E4CEC_F3C9C(AlienInstance *arg0, u8 arg1) {
	Unk80052B40 position;
	s32 unused;
	u8 red, green, blue;
	s32 unused2;
	SignedWord sourceX, sourceY, sourceZ, hitX, hitY, hitZ;

	func_80128504_1374B4(arg0, 0, &sourceX.word, &sourceY.word, &sourceZ.word);
	hitY.word = 0;
	hitX.word = sourceX.word;
	hitZ.word = sourceZ.word;

	func_80126268_135218((s16) sourceX.word, sourceY.halves.low, (s16) sourceZ.word, &hitX.word, &hitY.word, &hitZ.word, 1, 5);

	if (func_800B325C_C220C((s8) (hitX.word >> 8), (s8) (hitZ.word >> 8), 0x1000) != 0) {
		if (!(D_80052A8C & 7)) {
			func_800E0E9C_EFE4C(hitX.halves.low, hitZ.halves.low, 0xC8);
			func_800DEA08_ED9B8(hitX.halves.low, hitY.halves.low, hitZ.halves.low, 0x32, 0xA, 8, 0x1E, 0xC8, 0xC8, 0xC8, 0xFF);
		}
	} else {
		if (!(D_80052A8C & 7)) {
			func_800DEA08_ED9B8(hitX.halves.low, hitY.halves.low, hitZ.halves.low, 0x32, 0xA, 0, 0x1E, 0xC8, 0x88, 0x67, 0x11);
		}
		if (!(D_80052A8C & 1)) {
			CreateDirectionalSparksEffect(hitX.halves.low, hitY.halves.low, hitZ.halves.low, 0, 0x7F, 0, 0x32, 0xFF, 0x28, 0xA, 0x6A, 0x53, 0);
		}
	}

	func_800E3928_F28D8((s16) sourceX.word, sourceY.halves.low, (s16) sourceZ.word, hitX.halves.low, hitY.word, hitZ.word, 0, (s32) arg1, 3);

	gDPSetCombineMode(displayListCursor++, G_CC_PRIMITIVE, G_CC_PRIMITIVE);

	gDPSetPrimColor(displayListCursor++, 0, 0, red, green, blue, 0xFF);

	position.unk0 = (s16) sourceX.word;
	position.unk2 = (s16) sourceY.word;
	position.unk4 = (s16) sourceZ.word;
	func_800039D0_45D0(&position, 0, 0, matrixCursor);

	gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_PUSH | G_MTX_MUL | G_MTX_MODELVIEW);
	gSPDisplayList(displayListCursor++, &D_50332A0);
	gSPPopMatrix(displayListCursor++, G_MTX_MODELVIEW);
}

/* ---- Mod: plasma shotgun bolts (MOD_PLASMA_SHOTGUN_WEAPON) ----
 * A shot does its damage at once. These bolts then race along each pellet's path: white-hot at the nose, fading to
 * a coloured tail, with a puff in the same colour where they hit. */
#define PLASMA_BOLT_COUNT (MOD_PLASMA_SHOTGUN_PELLETS * 2)
#define PLASMA_BOLT_TAIL 260.0f // length of a bolt; 0x100 is one tile
#define PLASMA_BOLT_WIDTH 9.0f
#define PLASMA_BOLT_VERTICES 6
#define PLASMA_BOLTS_PER_BATCH 5 // 30 vertices, within one gSPVertex load

typedef struct PlasmaBolt {
	Vec3f start;
	Vec3f dir;
	f32 length;
	f32 travelled; // of the nose
	f32 speed; // units a frame
	u8 active;
	u8 hit; // show an impact when the nose gets there
	u8 color;
	u8 sparks;
} PlasmaBolt;

static PlasmaBolt sPlasmaBolts[PLASMA_BOLT_COUNT];
static u8 sPlasmaNextBolt;

static EffectRgb sPlasmaColors[] = {
	{ 0x20, 0xFF, 0xFF }, { 0x30, 0x90, 0xFF }, { 0x90, 0x50, 0xFF }, { 0xFF, 0x40, 0xE0 }, { 0xFF, 0x50, 0x80 },
};

static void ModClearPlasmaBolts(void) {
	s32 i;

	for (i = 0; i < PLASMA_BOLT_COUNT; i++) {
		sPlasmaBolts[i].active = FALSE;
	}
	sPlasmaNextBolt = 0;
}

// index: which pellet of the shot, from 0. The first also makes the muzzle flash.
void ModCreatePlasmaBolt(s16 x, s16 y, s16 z, s16 endX, s16 endY, s16 endZ, u8 index, s32 hit) {
	PlasmaBolt *bolt;
	Vec2_S16 lightStart;
	Vec2_S16 lightEnd;
	f32 length;

	if (index == 0) {
		func_800DE9B8_ED968(x, y, z, 0x64);
		func_800DEA08_ED9B8(x, y, z, 0x28, 0xC, 4, 0xC, 0xB4, 0x90, 0x50, 0xFF);
		lightStart.x = x;
		lightStart.z = z;
		lightEnd.x = endX;
		lightEnd.z = endZ;
		func_800B1A68_C0A18(&lightStart, &lightEnd, &sPlasmaColors[2]);
	}

	bolt = &sPlasmaBolts[sPlasmaNextBolt];
	bolt->active = FALSE;
	bolt->start.x = x;
	bolt->start.y = y;
	bolt->start.z = z;
	bolt->dir.x = (f32)endX - x;
	bolt->dir.y = (f32)endY - y;
	bolt->dir.z = (f32)endZ - z;
	length = sqrtf((bolt->dir.x * bolt->dir.x) + (bolt->dir.y * bolt->dir.y) + (bolt->dir.z * bolt->dir.z));
	if (length < 1.0f) {
		return;
	}
	bolt->dir.x /= length;
	bolt->dir.y /= length;
	bolt->dir.z /= length;
	bolt->length = length;
	bolt->travelled = 0.0f;
	bolt->speed = 240.0f + ((index * 7) % 5) * 35.0f; // uneven, so the front of the blast is ragged
	bolt->hit = hit;
	bolt->color = index % ARRAY_COUNT(sPlasmaColors);
	bolt->sparks = (index % 5) == 0;
	bolt->active = TRUE;
	sPlasmaNextBolt = (sPlasmaNextBolt + 1) % PLASMA_BOLT_COUNT;
}

static void ModUpdatePlasmaBolts(void) {
	PlasmaBolt *bolt;
	EffectRgb *color;
	s16 x;
	s16 y;
	s16 z;
	s32 i;

	for (i = 0; i < PLASMA_BOLT_COUNT; i++) {
		bolt = &sPlasmaBolts[i];
		if (!bolt->active) {
			continue;
		}
		bolt->travelled += bolt->speed;
		if (bolt->hit && (bolt->travelled >= bolt->length)) {
			bolt->hit = FALSE;
			color = &sPlasmaColors[bolt->color];
			x = bolt->start.x + (bolt->dir.x * bolt->length);
			y = bolt->start.y + (bolt->dir.y * bolt->length);
			z = bolt->start.z + (bolt->dir.z * bolt->length);
			func_800DEA08_ED9B8(x, y, z, 0x18, 7, 2, 0xA, 0xB4, color->r, color->g, color->b);
			if (bolt->sparks) {
				CreateDirectionalSparksEffect(x, y, z, (s8)(s32)(bolt->dir.x * -100.0f), 0x7F, (s8)(s32)(bolt->dir.z * -100.0f),
					0x28, 0xA0, 6, 6, color->r, color->g, color->b);
			}
		}
		if ((bolt->travelled - PLASMA_BOLT_TAIL) >= bolt->length) {
			bolt->active = FALSE;
		}
	}
}

static void ModAddPlasmaVertex(f32 x, f32 y, f32 z, u8 red, u8 green, u8 blue, u8 alpha) {
	vertexCursor->v.ob[0] = x;
	vertexCursor->v.ob[1] = y;
	vertexCursor->v.ob[2] = z;
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = 0;
	vertexCursor->v.tc[1] = 0;
	vertexCursor->v.cn[0] = red;
	vertexCursor->v.cn[1] = green;
	vertexCursor->v.cn[2] = blue;
	vertexCursor->v.cn[3] = alpha;
	vertexCursor++;
}

// Two crossed kites from tail to nose, so a bolt shows from any angle. Their centre line is bright and their edges clear.
static void ModAddPlasmaBoltVertices(PlasmaBolt *bolt) {
	EffectRgb *color = &sPlasmaColors[bolt->color];
	Vec3f nose;
	Vec3f tail;
	Vec3f middle;
	Vec3f side;
	Vec3f up;
	f32 noseDistance;
	f32 tailDistance;
	f32 flat;

	noseDistance = (bolt->travelled < bolt->length) ? bolt->travelled : bolt->length;
	tailDistance = bolt->travelled - PLASMA_BOLT_TAIL;
	if (tailDistance < 0.0f) {
		tailDistance = 0.0f;
	}
	nose.x = bolt->start.x + (bolt->dir.x * noseDistance);
	nose.y = bolt->start.y + (bolt->dir.y * noseDistance);
	nose.z = bolt->start.z + (bolt->dir.z * noseDistance);
	tail.x = bolt->start.x + (bolt->dir.x * tailDistance);
	tail.y = bolt->start.y + (bolt->dir.y * tailDistance);
	tail.z = bolt->start.z + (bolt->dir.z * tailDistance);
	middle.x = nose.x + ((tail.x - nose.x) * 0.2f);
	middle.y = nose.y + ((tail.y - nose.y) * 0.2f);
	middle.z = nose.z + ((tail.z - nose.z) * 0.2f);

	flat = sqrtf((bolt->dir.x * bolt->dir.x) + (bolt->dir.z * bolt->dir.z));
	if (flat < 0.01f) {
		side.x = PLASMA_BOLT_WIDTH;
		side.z = 0.0f;
	} else {
		side.x = (-bolt->dir.z / flat) * PLASMA_BOLT_WIDTH;
		side.z = (bolt->dir.x / flat) * PLASMA_BOLT_WIDTH;
	}
	/* side is level, so its y is 0 */
	up.x = -side.z * bolt->dir.y;
	up.y = (side.z * bolt->dir.x) - (side.x * bolt->dir.z);
	up.z = side.x * bolt->dir.y;

	ModAddPlasmaVertex(tail.x, tail.y, tail.z, color->r, color->g, color->b, 0x30);
	ModAddPlasmaVertex(nose.x, nose.y, nose.z, 0xFF, 0xFF, 0xFF, 0xFF);
	ModAddPlasmaVertex(middle.x + side.x, middle.y, middle.z + side.z, color->r, color->g, color->b, 0x20);
	ModAddPlasmaVertex(middle.x - side.x, middle.y, middle.z - side.z, color->r, color->g, color->b, 0x20);
	ModAddPlasmaVertex(middle.x + up.x, middle.y + up.y, middle.z + up.z, color->r, color->g, color->b, 0x20);
	ModAddPlasmaVertex(middle.x - up.x, middle.y - up.y, middle.z - up.z, color->r, color->g, color->b, 0x20);
}

static void ModFlushPlasmaBatch(Vtx *vertices, s32 count) {
	s32 i;
	s32 v;

	gSPVertex(displayListCursor++, K0_TO_PHYS(vertices), count * PLASMA_BOLT_VERTICES, 0);
	for (i = 0; i < count; i++) {
		v = i * PLASMA_BOLT_VERTICES;
		gSP2Triangles(displayListCursor++, v, v + 2, v + 1, 0, v, v + 1, v + 3, 0);
		gSP2Triangles(displayListCursor++, v, v + 4, v + 1, 0, v, v + 1, v + 5, 0);
	}
}

// Called from DisplayLasers, which has turned off texturing, lighting, fog and culling
static void ModDrawPlasmaBolts(void) {
	Vtx *batch = vertexCursor;
	s32 batched = 0;
	s32 started = FALSE;
	s32 i;

	for (i = 0; i < PLASMA_BOLT_COUNT; i++) {
		if (!sPlasmaBolts[i].active || (sPlasmaBolts[i].travelled <= 0.0f)) {
			continue;
		}
		if (!started) {
			started = TRUE;
			gDPPipeSync(displayListCursor++);
			gDPSetCombineMode(displayListCursor++, G_CC_SHADE, G_CC_SHADE);
			gDPSetRenderMode(displayListCursor++, G_RM_AA_ZB_XLU_SURF, G_RM_AA_ZB_XLU_SURF2);
			gSPSetGeometryMode(displayListCursor++, G_SHADING_SMOOTH);
		}
		ModAddPlasmaBoltVertices(&sPlasmaBolts[i]);
		if (++batched == PLASMA_BOLTS_PER_BATCH) {
			ModFlushPlasmaBatch(batch, batched);
			batch = vertexCursor;
			batched = 0;
		}
	}
	if (batched > 0) {
		ModFlushPlasmaBatch(batch, batched);
	}
	if (started) {
		gDPPipeSync(displayListCursor++);
	}
}

// US func_800E5044_F3FF4
void DisplayLasers(void) {
	s32 i;

	gDPPipeSync(displayListCursor++);
	gSPTexture(displayListCursor++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_OFF);
	gDPSetRenderMode(displayListCursor++, G_RM_AA_ZB_OPA_SURF, G_RM_AA_ZB_OPA_SURF2);
	gSPSetGeometryMode(displayListCursor++, G_ZBUFFER | G_SHADE);
	gSPClearGeometryMode(displayListCursor++, G_CULL_BOTH | G_FOG | G_LIGHTING);
	gDPSetCombineMode(displayListCursor++, G_CC_SHADE, G_CC_SHADE);

	for (i = 0; i < 64; i++) {
		if (D_80152D00[i].type == 1) {
			func_800E3928_F28D8(D_80152D00[i].x1, D_80152D00[i].y1, D_80152D00[i].z1, D_80152D00[i].x2, D_80152D00[i].y2, D_80152D00[i].z2, D_80152D00[i].extra, D_80152D00[i].timer, D_80152D00[i].colorIdx);
		} else if (D_80152D00[i].type == 2) {
			func_800E4CEC_F3C9C(D_80152D00[i].alien, D_80152D00[i].timerLow);
		}
	}
	ModDrawPlasmaBolts();

	gSPTexture(displayListCursor++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
	gSPSetGeometryMode(displayListCursor++, G_LIGHTING);
}

void func_800E520C_F41BC(void) {
	s32 i;

	ModUpdatePlasmaBolts();
	for (i = 0; i < 64; i++) {
		if (D_80152D00[i].type != 0) {
			if (D_80152D00[i].type == 1) {
				D_80152D00[i].timer--;
				if (D_80152D00[i].timer <= 0) {
					D_80152D00[i].type = 0;
				}
			}
			if (D_80152D00[i].type == 2) {
				D_80152D00[i].timer--;
				if (D_80152D00[i].timer <= 0) {
					D_80152D00[i].type = 0;
				}
			}
		}
	}
}

void func_800E52E8_F4298(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, u8 arg6) {
	u8 i;
	u8 slot;
	u8 minValue;
	u8 minSlot;
	Vec2_S16 start;
	Vec2_S16 end;
	EffectRgb color;
	s16 temp;

	color = D_8013E40C_14D3BC;
	start.x = arg0;
	start.z = arg2;
	end.x = arg3;
	end.z = arg5;

	slot = 0x40;
	for (i = 0; i < 0x40; i++) {
		if (D_80152D00[i].type == 0) {
			slot = i;
			break;
		}
	}

	if (slot == 0x40) {
		minValue = D_8013DD18_14CCC8[2];
		for (i = 0; i < 0x40; i++) {
			temp = D_80152D00[i].timer;
			if (minValue >= temp) {
				minSlot = i;
				minValue = temp;
			}
		}
		slot = minSlot;
	}

	D_80152D00[slot].timer = D_8013DD18_14CCC8[arg6];
	D_80152D00[slot].extra = 0;
	D_80152D00[slot].colorIdx = arg6;
	D_80152D00[slot].x1 = arg0;
	D_80152D00[slot].y1 = arg1;
	D_80152D00[slot].z1 = arg2;
	D_80152D00[slot].x2 = arg3;
	D_80152D00[slot].y2 = arg4;
	D_80152D00[slot].z2 = arg5;
	D_80152D00[slot].type = 1;

	func_800B1A68_C0A18(&start, &end, &color);
}

void func_800E5450_F4400(AlienInstance *arg0, s32 arg1) {
	u8 i;
	u8 slot;
	u8 minValue;
	u8 minSlot;
	s16 temp;
	LaserEntry *entry;
	
	slot = 0x40;
	for (i = 0; i < 0x40; i++) {
		if (D_80152D00[i].type == 0) {
			slot = i;
			break;
		}
	}
	
	if (slot == 0x40) {
		minValue = D_8013DD18_14CCC8[2];
		for (i = 0; i < 0x40; i++) {
			temp = D_80152D00[i].timer;
			if (minValue >= temp) {
				minSlot = i;
				minValue = temp;
			}
		}
		slot = minSlot;
	}
	
	entry = &D_80152D00[slot];
	entry->timer = 10;
	entry->alien = arg0;
	entry->type = 2;
}

void func_800E552C_F44DC(void) {
	D_80152C96 = 0;
}

void func_800E5538_F44E8(void) {
	s32 temp_s5;
	u32 var_a3;
	Unk80052B40 position;
	Unk80052B40 rotation;
	Unk80052B40 scale;
	s16 var_a2;
	s16 var_t0;
	s16 var_t1;
	s16 var_t2;
	s32 temp_a0;
	Unk80152CA0Entry *entry;
	u8 var_s2;
	s16 textureOffset;
	s32 timer;
	Gfx *gfx;

	temp_s5 = D_80052A8C;
	temp_s5 = (temp_s5 * 4) & 0xFF;
	gfx = displayListCursor++;
	gfx->words.w0 = _SHIFTL(G_RDPPIPESYNC, 24, 8); gfx->words.w1 = 0;
	gDPSetRenderMode(displayListCursor++, G_RM_ZB_XLU_SURF, G_RM_ZB_XLU_SURF2);
	gfx = displayListCursor++;
	gSPSetGeometryMode(gfx, G_LIGHTING);

	for (var_s2 = 0; var_s2 < D_80152C96; var_s2++) {
		entry = &D_80152CA0[var_s2];
		var_a3 = 0x64;
		if (entry->unk1 != 0) {
			temp_a0 = 0x40 - (temp_s5 / 2);
			textureOffset = (((temp_s5 / 4) % 8) << 8) / 2;
			if (entry->unk1 == 2) {
				var_t0 = vehicleInstances[entry->unk0].positionX;
				var_t1 = vehicleInstances[entry->unk0].positionY;
				var_t2 = vehicleInstances[entry->unk0].positionZ;
				var_a2 = vehicleTypes[vehicleInstances[entry->unk0].typeIndex].collisionRadius * 28;
			} else {
				var_t0 = buildingInstances[entry->unk0].xCoord;
				var_t1 = buildingInstances[entry->unk0].yCoord;
				var_t2 = buildingInstances[entry->unk0].zCoord;
				var_a2 = buildingTypes[buildingInstances[entry->unk0].buildingType].height * 15;
			}

							timer = entry->unk2;
			if (timer != 0) {
				var_a3 = (s16)timer;
			}

			gDPSetPrimColor(displayListCursor++, 0, 0, 0x64, 0xA0, 0xF0, (s32)var_a3 * 1.7);

			scale.unk0 = ((temp_a0 >= 0 ? temp_a0 : -temp_a0) * 2) + var_a2;
			scale.unk2 = ((temp_a0 >= 0 ? temp_a0 : -temp_a0) * 2) + var_a2;
			scale.unk4 = ((temp_a0 >= 0 ? temp_a0 : -temp_a0) * 2) + var_a2;

			if (entry->unk2 != 0) {
				scale.unk0 += ((0x64 - entry->unk2) * scale.unk0) / 0xC8;
				scale.unk2 += ((0x64 - entry->unk2) * scale.unk2) / 0xC8;
				scale.unk4 += ((0x64 - entry->unk2) * scale.unk4) / 0xC8;
			}

			rotation.unk0 = temp_s5 << 8;
			rotation.unk2 = 0;
			rotation.unk4 = 0;
			position.unk0 = var_t0;
			position.unk2 = var_t1;
			position.unk4 = var_t2;
			func_800039D0_45D0(&position, &rotation, &scale, ++matrixCursor);

			gDPLoadTextureBlock(displayListCursor++, &D_50327B0[textureOffset], G_IM_FMT_IA, G_IM_SIZ_8b, 16, 16, 0, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, 4, 4, G_TX_NOLOD, G_TX_NOLOD);
			gSPTexture(displayListCursor++, 0x1000, 0x1000, 0, G_TX_RENDERTILE, G_ON);
			gfx = displayListCursor++;
			gfx->words.w0 = _SHIFTL(G_RDPPIPESYNC, 24, 8); gfx->words.w1 = 0;
			gDPSetCombineMode(displayListCursor++, G_CC_MODULATEI_PRIM, G_CC_PASS2);
			gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_PUSH | G_MTX_MUL | G_MTX_MODELVIEW);
			gSPDisplayList(displayListCursor++, &D_50332A0);
			gSPPopMatrix(displayListCursor++, G_MTX_MODELVIEW);
		}
	}
}

void func_800E5B78_F4B28(void)
{
	Unk80152CA0Entry *entry;
	s16 i;
	s16 j;
	s32 timer;
	s32 count;
	s32 one;

	one = 1;
	for (i = 0; i < D_80152C96; i++)
	{
		entry = &D_80152CA0[i];
		timer = entry->unk2;
		if (timer != 0)
		{
			entry->unk2 = timer - 1;
		}
		timer = entry->unk2;
		if (one == timer)
		{
			if (entry->unk1 == 2)
			{
				vehicleInstances[entry->unk0].flags &= ~VEHICLE_FLAG_SHIELDED;
			}
			else if (one == entry->unk1)
			{
				buildingInstances[entry->unk0].statusFlags &= ~0x1000;
			}
			for (j = i, count = D_80152C96 - 1; j < count; j++)
			{
				D_80152CA0[j] = D_80152CA0[j + 1];
			}
			D_80152C96 = count;
		}
	}
}

// Allocate shield (temporary shield around Adam, triggered by Defender cheat and by unused item pickup
// US func_800E5CF4_F4CA4 (src: GUESS, high)
void AddShield(u8 arg0, u8 arg1) {
	Unk80152CA0Entry *entry;
	s16 count;

	if (arg0 == 2 && (vehicleInstances[arg1].flags & VEHICLE_FLAG_SHIELDED)) {
		return;
	}
	if (arg0 == 1 && ((buildingInstances[arg1].packedFlags >> 12) & 0x1000)) {
		return;
	}

	count = D_80152C96;
	entry = &D_80152CA0[count];
	entry->unk1 = arg0;
	entry->unk0 = arg1;
	entry->unk2 = 0;

	if (count >= 0x20) {
		return;
	}

	D_80152C96 = count + 1;

	if (arg0 == 2) {
		vehicleInstances[arg1].flags |= 0x80;
		return;
	}
	if (arg0 == 1) {
		u32 val = buildingInstances[arg1].packedFlags;
		u32 shifted = val >> 12;
		buildingInstances[arg1].packedFlags = ((((shifted | 0x1000) ^ shifted) << 12) ^ val);
	}
}

// Remove a matching shield and compact its entry list.
// US func_800E5E3C_F4DEC (src: GUESS, high)
void DeleteShieldEntry(u8 arg0, u8 arg1) {
	s16 i;
	s16 j;
	s16 newCount;
	s16 count;
	s32 id[1];
	s32 type;

	count = D_80152C96;
	type = arg0;
	id[0] = arg1;

	for (i = 0; i <= count; i++) {
		if (type == D_80152CA0[i].unk1) {
			if (id[0] == D_80152CA0[i].unk0) {
				if (D_80152CA0[i].unk1 == 2) {
					vehicleInstances[D_80152CA0[i].unk0].flags &= ~0x80;
				} else if (D_80152CA0[i].unk1 == 1) {
					buildingInstances[D_80152CA0[i].unk0].statusFlags &= ~0x1000;
				}

				newCount = count - 1;
				for (j = i; j < count - 1; j++) {
					D_80152CA0[j] = D_80152CA0[j + 1];
				}

				D_80152C96 = newCount;
				D_80152CA0[j + 1].unk2 = 0;
				D_80152CA0[j + 1].unk0 = 0;
				D_80152CA0[j + 1].unk1 = 0;
			}
		}
	}
}

// US func_800E60CC_F507C (src: GUESS, medium)
s32 IsShieldActive(u8 arg0, u8 arg1) {
	s16 i;

	for (i = 0; i < D_80152C96; i++) {
		if (arg0 == D_80152CA0[i].unk1 && arg1 == D_80152CA0[i].unk0) {
			return 1;
		}
	}
	return 0;
}

void func_800E614C_F50FC(s16 arg0, s16 arg1, s16 arg2, s16 arg3) {
	Unk800E614CFxSlot *slot;
	s32 slotIdx;
	s32 hundred = 100;
	Unk800E614CFxMotion *motion;
	s16 angle;

	if (arg0 > 0x7A00) {
		arg0 = 0x7A00;
	}
	if (arg0 < -0x7A00) {
		arg0 = -0x7A00;
	}

	if (arg2 > 0x7A00) {
		arg2 = 0x7A00;
	}
	if (arg2 < -0x7A00) {
		arg2 = -0x7A00;
	}

	if ((currentLevel == LEVEL_GREECE || currentLevel == LEVEL_AMERICA) && D_80052ACA != GAME_PHASE_BOSS) {
		slotIdx = arg3 * 0 - 1;
		while (D_80153300[++slotIdx].unk1E6 != 0) {}

		{
			s32 i;

			i = arg3;
			if (i--) do {
				Unk800E614CFxEntry *entry;
				s32 z;

				entry = &D_80153300[slotIdx].entries[i];
				entry->unk0 = (func_800038E0_44E0() * 2) + (arg0 << 8);
				z = (func_800038E0_44E0() * 2) + (arg2 << 8);
				entry->unk8 = z;
				entry->unk4 = GetTerrainHeightFixed(entry->unk0 >> 8, z >> 8);
				if (entry->unk4 < ((waterLevel + 0xC8) << 8)) {
					entry->unk4 = (((func_800038E0_44E0() % hundred) + waterLevel) + 0xC8) << 8;
				}
				entry->unkC = 0;
				entry->unk10 = 0;
				entry->unk14 = 0;
				entry->unk18 = func_800038E0_44E0() & 0x1F;

			} while (i--);
		}

		slot = (Unk800E614CFxSlot *)(s32)&D_80153300_slotView[slotIdx];
		if (slot) {}
		angle = func_800038E0_44E0();
		slot->motion.x = arg0 << 8;
		slot->motion.y = arg1 << 8;
		slot->motion.z = arg2 << 8;

		{
			motion = &slot->motion;
			motion->velocityX = (((f32)coss(angle) * (1.0 / 32768.0)) * (f32)(D_800313F4_31FF4 * hundred));
			motion->velocityZ = (((f32)sins(angle) * (1.0 / 32768.0)) * (f32)(D_800313F4_31FF4 * hundred));
		}

		motion->velocityY = 0;
		slot->unk1DC = 0;
		slot->unk1E0 = 0x708;
		slot->unk1E6 = arg3;
		slot->unk1E8 = 0x32;
		slot->unk1E4 = func_800038E0_44E0();
	}
}

void func_800E64B4_F5464(void) {
	s32 slotCount = 4;
	Unk800E614CFxSlot *slot;
	s32 pad[2];
	Unk800E614CFxEntry *entry;
	s32 activeCount;
	Unk800E614CFxMotion *motion;

	activeCount = 0;
	if (currentLevel != LEVEL_GREECE) {
		return;
	}

	if (slotCount--) {
		do {
			s32 fxCount;

			slot = &D_80153300[slotCount];
			fxCount = slot->unk1E6;
			motion = &slot->motion;
			if (fxCount != 0) {

				slot->motion.x += slot->motion.velocityX;
				slot->motion.z += slot->motion.velocityZ;
				slot->unk1DC += slot->unk1E0;
				motion->y = GetTerrainHeightFixed((s16) (slot->motion.x >> 8), (s16) (slot->motion.z >> 8));
				if (motion->y < (waterLevel << 8)) {
					motion->y = waterLevel << 8;
				}

				motion->y += slot->unk1DC;
				if (motion->x >= 0x7A0001) {
					motion->velocityX = -0x1770;
					motion->velocityZ = 0;
					slot->unk1E4 = -0x8000;
				}
				if (motion->x < (s32) 0xFF860000) {
					motion->velocityX = 0x1770;
					motion->velocityZ = 0;
					slot->unk1E4 = 0;
				}

				if (motion->z >= 0x7A0001) {
					motion->velocityX = 0;
					motion->velocityZ = -0x1770;
					slot->unk1E4 = -0x4000;
				}
				if (motion->z < (s32) 0xFF860000) {
					motion->velocityX = 0;
					motion->velocityZ = 0x1770;
					slot->unk1E4 = 0x4000;
				}

				if (slot->unk1E8-- <= 0) {

					slot->unk1E8 = func_800038E0_44E0() & 0x24;
					slot->unk1E0 = 0;
					slot->unk1E4 += (func_800038E0_44E0() & 0x1FFF) - 0xFFF;
					motion->velocityX = (s32) (((f32) coss((u16) slot->unk1E4) * (1.0 / 32768.0)) * 6000.0);
					motion->velocityZ = (s32) (((f32) sins((u16) slot->unk1E4) * (1.0 / 32768.0)) * 6000.0);
				}

				if (SquareS16((s16) ((((motion->x >> 8) - D_80052B34->positionX) >> 8))) + SquareS16((s16) ((((motion->z >> 8) - D_80052B34->positionZ) >> 8))) >= 0x1F5) {
					slot->unk1E6 = 0;
				} else {

					activeCount++;
					while (fxCount--) {
						entry = &slot->entries[fxCount];
						entry->unk0 += (entry->unkC += (entry->unk0 < motion->x) ? 0x46 : -0x46);

						entry->unk4 += (entry->unk10 += (entry->unk4 < motion->y) ? 0x1E : -0x14);

						entry->unk8 += (entry->unk14 += (entry->unk8 < motion->z) ? 0x46 : -0x46);
						entry->unk18--;

						if (entry->unk18 < 0) {
							entry->unk18 = 0x1F;
						}

						if (entry->unk10 > 0x6A4) {
							entry->unk10 = 0x6A4;
						}
						if (entry->unk10 < -0x6A4) {
							entry->unk10 = -0x6A4;
						}

						if (entry->unkC > 0x1B58) {
							entry->unkC = 0x1B58;
						}
						if (entry->unkC < -0x1B58) {
							entry->unkC = -0x1B58;
						}

						if (entry->unk14 > 0x1B58) {
							entry->unk14 = 0x1B58;
						}
						if (entry->unk14 < -0x1B58) {
							entry->unk14 = -0x1B58;
						}

					}
				}
			}

		} while (slotCount--);
	}

	if (!(D_80052A8C & 0x1F) && (activeCount < 4)) {
		s16 cosVal;
		s16 sinVal;

		cosVal = coss((u16) func_800038E0_44E0());
		sinVal = sins((u16) func_800038E0_44E0());
		func_800E614C_F50FC(
		(s16) (s32) (((((f32) cosVal * (1.0 / 32768.0)) * 256.0) * 12.0) + D_80052B34->positionX),
		0,
		(s16) (s32) (((((f32) sinVal * (1.0 / 32768.0)) * 256.0) * 12.0) + D_80052B34->positionZ),
		(s16) ((func_800038E0_44E0() % 16) + 1));
	}
}

void func_800E6A38_F59E8(void)
{
  s32 slotCount = 4;
  s16 angle;
  s16 radius;
  Unk800E614CFxSlot *slot;
  Unk800E614CFxEntry *entry;
  s16 baseX;
  s16 baseY;
  s16 baseZ;
  s16 xOff;
  s32 remain;
  Gfx *packet;
  s16 zOff;
  Vtx *vtx0;
  Vtx *vtx1;
  Vtx *vtx2;
  Vtx *vtx3;
  Vtx *vtx4;
  Vtx *vtx5;
  if ((currentLevel != LEVEL_GREECE) || (D_80052ACA == GAME_PHASE_BOSS))
  {
	return;
  }
  
  gDPPipeSync(displayListCursor++);
  gDPTileSync(displayListCursor++);
  gDPLoadSync(displayListCursor++);
  gDPSetCycleType(displayListCursor++, G_CYC_1CYCLE);
  gSPTexture(displayListCursor++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
  gSPClearGeometryMode(displayListCursor++, G_CULL_BOTH);
  gSPSetGeometryMode(displayListCursor++, G_ZBUFFER | G_LIGHTING);
  gDPSetCombineMode(displayListCursor++, G_CC_DECALRGBA, G_CC_DECALRGBA);
  gDPSetRenderMode(displayListCursor++, G_RM_AA_ZB_XLU_SURF, G_RM_AA_ZB_XLU_SURF2);
  gDPLoadTextureBlock_4b(displayListCursor++, D_5039AB0, G_IM_FMT_CI, 64, 32, 0, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
  gDPLoadTLUT_pal16(displayListCursor++, 0, D_5039EB0);
  gDPSetTextureLUT(displayListCursor++, G_TT_RGBA16);
  gDPPipeSync(displayListCursor++);
  gDPTileSync(displayListCursor++);
  gDPLoadSync(displayListCursor++);
  while (slotCount--)
  {

	slot = &D_80153300[slotCount];
	remain = slot->unk1E6;
	if (remain != 0)
	{
	  while (remain--)
	  {
		entry = &slot->entries[remain];
		baseX = entry->unk0 >> 8;
		baseY = (D_8013DF00_14CEB0[entry->unk18] + entry->unk4) >> 8;
		baseZ = entry->unk8 >> 8;
		angle = Atan2s((f32) entry->unk14, (f32) entry->unkC);
		if ((entry->unk18 >= 0x1B) || (entry->unk18 < 0xB))
		{
		  radius = entry->unk18 & 3;
		  if (radius == 3)
		  {
			radius = 1;
		  }
		}
		else
		{
		  radius = 2;
		}
		radius *= 20;
		xOff = (((f32) coss(-angle)) * (1.0 / 32768.0)) * (radius + 20);
		/* Both trig calls have read the angle. Reuse it for the sine result. */
		angle = sins(-angle);
		zOff = (((f32) angle) * (1.0 / 32768.0)) * (radius + 20);

		/* Store the first coordinate before advancing the vertex cursor. */
		CacheCreateLines(vertexCursor, 6 * sizeof(Vtx)); /* all six written, but for the unused flag */
		vtx0 = vertexCursor;
		vtx0->v.ob[0] = (u16)baseX;
		vertexCursor++;
		vtx0->v.ob[1] = baseY;
		vtx0->v.ob[2] = baseZ;
		vtx0->v.tc[0] = 0x1000;
		vtx0->v.tc[1] = 0x0800;
		vtx1 = vertexCursor;
		vertexCursor->v.ob[0] = (u16)baseX;
		vertexCursor++;
		vtx1->v.ob[1] = baseY + 0x14;
		vtx1->v.ob[2] = baseZ;
		vtx1->v.tc[0] = 0x1000;
		vtx1->v.tc[1] = 0;
		vtx2 = vertexCursor;
		vtx2->v.ob[0] = baseX + xOff;
		vertexCursor++;
		vtx2->v.ob[1] = baseY + 0x14;
		vtx2->v.tc[0] = 0;
		vtx2->v.tc[1] = 0x0800;
		vtx2->v.ob[2] = baseZ + zOff;
		vtx3 = vertexCursor;
		vtx3->v.ob[0] = baseX - xOff;
		vertexCursor++;
		vtx3->v.ob[1] = baseY + 0x14;
		vtx3->v.ob[2] = baseZ - zOff;
		vtx3->v.tc[0] = 0x1000;
		vtx3->v.tc[1] = 0;
		vtx4 = vertexCursor;
		vertexCursor->v.ob[0] = baseX + (entry->unkC >> 7);
		vertexCursor++;
		vtx4->v.ob[1] = (baseY + (entry->unk10 >> 7)) + 0x14;
		vtx4->v.ob[2] = baseZ + (entry->unk14 >> 7);
		vtx4->v.tc[0] = 0;
		((u16 *)vtx4->v.tc)[1] = 0x0800;
		vtx5 = vertexCursor;
		vtx5->v.ob[0] = vtx4->v.ob[0];
		vertexCursor++;
		vtx5->v.ob[1] = vtx4->v.ob[1];
		vtx5->v.ob[2] = vtx4->v.ob[2];
		vtx5->v.tc[0] = 0;
		vtx5->v.tc[1] = 0;
		vtx5->v.cn[0] = 0;
		vtx4->v.cn[0] = 0;
		vtx3->v.cn[0] = 0;
		vtx2->v.cn[0] = 0;
		vtx1->v.cn[0] = 0;
		vtx0->v.cn[0] = 0;
		vtx5->v.cn[1] = 0;
		vtx4->v.cn[1] = 0;
		vtx3->v.cn[1] = 0;
		vtx2->v.cn[1] = 0;
		vtx1->v.cn[1] = 0;
		vtx0->v.cn[1] = 0;
		vtx5->v.cn[2] = 0;
		vtx4->v.cn[2] = 0;
		vtx3->v.cn[2] = 0;
		vtx2->v.cn[2] = 0;
		vtx1->v.cn[2] = 0;
		vtx0->v.cn[2] = 0;

		/* These discarded tests preserve IDO's vertex and packet register lifetimes. */
		if (((u32)vtx1 & 0x20) |
			((angle & 1) + (angle & 2)) |
			(((u32)vtx3 & 0x20) + ((u32)vtx3 & 0x40) + ((u32)vtx3 & 0x80) +
			 ((u32)vtx3 & 0x100) + ((u32)vtx3 & 0x200)) |
			(((u32)vtx5 & 0x20) + ((u32)vtx5 & 0x40) + ((u32)vtx5 & 0x80)) |
			(((u32)vertexCursor & 2) + ((u32)vertexCursor & 4) + ((u32)vertexCursor & 8)) |
			((baseX & 1) + (baseX & 2) + (baseX & 4)) |
			(zOff == 0x0800) | ((zOff & 1) + (zOff & 2) + (zOff & 4))) {}
		vtx0->v.cn[3] = vtx1->v.cn[3] = vtx2->v.cn[3] = vtx3->v.cn[3] = vtx4->v.cn[3] = vtx5->v.cn[3] = 0xFF;
		if (((displayListCursor != 0) + ((u32)displayListCursor & 8) + ((u32)displayListCursor & 16)) |
			(xOff == 0x0800) | (remain & 8)) {}
		/* Keep the vertex upload on one source line for IDO's schedule. */
		gSPVertex(packet = displayListCursor++, K0_TO_PHYS(vtx0), 6, 0);
		if ((entry->unk0 & 1) | (entry->unk4 & 2) | (entry->unk8 & 4)) {}
		packet = displayListCursor;
		displayListCursor = &packet[1];
		gSP1Triangle(packet, 0, 1, 4, 0);
		/* Reuse the fourth vertex local for the last packet. */
		gSP1Triangle(vtx3 = (Vtx *)displayListCursor++, 2, 3, 5, 0);
	  }

	}
  }

  gDPTileSync(displayListCursor++);
  gDPPipeSync(displayListCursor++);
  gDPSetCombineMode(displayListCursor++, G_CC_MODULATEIA, G_CC_PASS2);
  gDPSetRenderMode(displayListCursor++, G_RM_FOG_SHADE_A, G_RM_AA_ZB_OPA_SURF2);
  gDPSetTextureLUT(displayListCursor++, G_TT_NONE);
  if (((u32)displayListCursor & 64) + ((u32)displayListCursor & 128)) {}
  gDPSetCycleType(displayListCursor++, G_CYC_2CYCLE);
}

// US func_800E71F8_F61A8
void DisplayFXUnderWater(void) {
	gSPMatrix(displayListCursor++, K0_TO_PHYS(&D_80031160), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
}

// displayFXOnWater - Ripples, splashes etc
// US func_800E7234_F61E4 (src: EXE, high)
// EU func_800E7264_F6D44
void DisplayFXOnWater(void) {
	gSPMatrix(displayListCursor++, K0_TO_PHYS(&D_80031160), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
	DrawZBufferedEffects();
	func_800E6A38_F59E8();
	func_800CFD84_DED34();
	func_800E5538_F44E8();
}

void func_800E72A0_F6250(void)
{
	if (currentLevel == LEVEL_JAVA && func_8000726C_7E6C(0x1E) == 0)
	{
		UpdatePrecipitation();
	}
	else if (currentLevel == LEVEL_SIBERIA)
	{
		UpdatePrecipitation();
	}
	func_800E1C10_F0BC0();
	if (D_80052ACB == 0)
	{
		func_800E64B4_F5464();
	}
	func_800E5B78_F4B28();
	func_800E520C_F41BC();
}

void func_800E75A0_F6550(s16 arg0, s16 arg1, s16 arg2) {
	if (currentLevel == LEVEL_GREECE || currentLevel == LEVEL_AMERICA) {
		func_800DEADC_EDA8C(arg0, (s16)(GetTerrainHeightFixed(arg0, arg1) >> 8), arg1, arg2);
		return;
	}
	if (currentLevel == LEVEL_JAVA) {
		CreateWaterSplashEffect(arg0, arg1, 0xF, 0x96, 0x96, 0xC8, (arg2 / 4) + 0x3C);
	}
}

// US func_800E7660_F6610 (src: GUESS, medium)
// EU func_800E7690_F7170
void SetZBufferedEffectRenderState(void) {
	gDPPipeSync(displayListCursor++);
	gDPSetCycleType(displayListCursor++, G_CYC_1CYCLE);
	gSPClearGeometryMode(displayListCursor++, G_CULL_BACK | G_FOG | G_LIGHTING);
	gSPSetGeometryMode(displayListCursor++, G_ZBUFFER);
	gSPTexture(displayListCursor++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
	gDPSetTextureFilter(displayListCursor++, G_TF_BILERP);
	gDPSetColorDither(displayListCursor++, G_CD_MAGICSQ);
	gDPSetTexturePersp(displayListCursor++, G_TP_PERSP);
	gDPSetRenderMode(displayListCursor++, G_RM_AA_ZB_XLU_SURF, G_RM_AA_ZB_XLU_SURF2);
	gDPSetTextureLUT(displayListCursor++, G_TT_NONE);
	gDPPipeSync(displayListCursor++);
}

/* Each voice costs RSP and CPU time to mix, and a swarm can fill all 16 sound slots with copies of
 * one looping sound: every scout buzzes every update, and the fires left by dead aliens crackle.
 * Only the LOOP_SOUND_VOICE_CAP sources nearest the listener may play a given tracked sound: a
 * request is allowed when it is no farther than the cap-th nearest request for that sound on the
 * previous update (an eighth farther for a voice that is already playing, so voices near the limit
 * do not flicker), and a playing voice that falls outside is stopped.
 * These functions are last in the overlay's code so that adding them moves no other code. */
#define LOOP_SOUND_NO_LIMIT 0x7FFFFFFF

static s32 AllowLoopSound(s32 source, s16 soundId, f32 distance) {
	LoopSoundCap *cap;
	SoundNode *node;
	s32 dist;
	s32 i;

	if (distance >= D_80032430_33030[soundId]) {
		return 1; /* out of earshot: the request does nothing */
	}
	dist = distance;

	/* This sound's entry, or else an unused one or one not requested on the last update. */
	cap = NULL;
	for (i = 0; i < LOOP_SOUND_CAP_IDS; i++) {
		if (loopSoundCaps[i].soundIdPlusOne == soundId + 1) {
			cap = &loopSoundCaps[i];
			break;
		}
		if (cap == NULL && (loopSoundCaps[i].soundIdPlusOne == 0 || D_80052A8C - loopSoundCaps[i].frame > 1)) {
			cap = &loopSoundCaps[i];
		}
	}
	if (cap == NULL) {
		return 1;
	}
	if (cap->soundIdPlusOne != soundId + 1 || cap->frame != D_80052A8C) {
		cap->limit = (cap->soundIdPlusOne == soundId + 1 && cap->frame == D_80052A8C - 1 && cap->count >= LOOP_SOUND_VOICE_CAP)
			? cap->nearest[LOOP_SOUND_VOICE_CAP - 1] : LOOP_SOUND_NO_LIMIT;
		cap->soundIdPlusOne = soundId + 1;
		cap->frame = D_80052A8C;
		cap->count = 0;
	}

	/* Insert into this update's nearest list. */
	i = (cap->count < LOOP_SOUND_VOICE_CAP) ? cap->count : LOOP_SOUND_VOICE_CAP;
	cap->count++;
	while (i > 0 && cap->nearest[i - 1] > dist) {
		if (i < LOOP_SOUND_VOICE_CAP) {
			cap->nearest[i] = cap->nearest[i - 1];
		}
		i--;
	}
	if (i < LOOP_SOUND_VOICE_CAP) {
		cap->nearest[i] = dist;
	}

	if (dist <= cap->limit) {
		return 1;
	}
	node = func_800127CC_133CC(source, soundId);
	if (node != NULL && node->slot >= 0) {
		if (dist <= cap->limit + (cap->limit >> 3)) {
			return 1;
		}
		StopSound(node->slot);
	}
	return 0;
}

/* func_80014A3C_1563C for a sound that follows an object, limited as above when the object is an
 * alien. Other objects' sounds are passed straight through. */
void PlayAlienPositionalSound(s32 source, s16 soundId, f32 dist, s16 pan, f32 pitch) {
	if ((u32)((u8 *)source - (u8 *)alienInstances) >= sizeof(alienInstances) || AllowLoopSound(source, soundId, dist)) {
		func_80014A3C_1563C(source, soundId, dist, pan, pitch);
	}
}

/* func_80014A3C_1563C for an effect's looping sound (func_80137368_146318), limited as above. */
void PlayCappedLoopSound(s32 source, s16 soundId, f32 dist, s16 pan, f32 pitch) {
	if (AllowLoopSound(source, soundId, dist)) {
		func_80014A3C_1563C(source, soundId, dist, pan, pitch);
	}
}

/* With the pause menu's antialiasing off, the VI filter alone was switched off and the RDP still
 * drew antialiased. SendOutdoorDisplayList hands a finished outdoor frame to the scheduler like
 * osSendMesg, first rewriting the antialiased render modes the game's code set in the frame's two
 * display lists to their plain equivalents, so the RDP skips coverage and edge blending too.
 * It also keeps the shared static lists' render modes in step with the setting. It is last in the
 * overlay's code, and the outdoor loop's call replaces an osSendMesg with the same arguments, so
 * no other code moves and nothing changes with antialiasing on. */
#define AA_FLAGS(mode) ((mode) & 0xFFFF)
#define AA_CYCLE1 0xCCCC0000
#define AA_CYCLE2 0x33330000

/* Replace the flags, and each cycle's blender where it is the antialiased mode's, with the plain
 * mode's. Written as code rather than a table so the overlay's data does not move. */
#define AA_PLAIN(aa, plain, aa2, plain2)                                                          \
	if (AA_FLAGS(mode) == AA_FLAGS(aa)) {                                                         \
		u32 out = (mode & ~0xFFFF) | AA_FLAGS(plain);                                             \
		if ((mode & AA_CYCLE1) == ((aa) & AA_CYCLE1)) out = (out & ~AA_CYCLE1) | ((plain) & AA_CYCLE1); \
		if ((mode & AA_CYCLE2) == ((aa2) & AA_CYCLE2)) out = (out & ~AA_CYCLE2) | ((plain2) & AA_CYCLE2); \
		return out;                                                                               \
	}

static u32 PlainRenderMode(u32 mode) {
	AA_PLAIN(RM_AA_ZB_OPA_SURF(1), RM_ZB_OPA_SURF(1), RM_AA_ZB_OPA_SURF(2), RM_ZB_OPA_SURF(2))
	AA_PLAIN(RM_AA_ZB_OPA_INTER(1), RM_ZB_OPA_SURF(1), RM_AA_ZB_OPA_INTER(2), RM_ZB_OPA_SURF(2))
	AA_PLAIN(RM_AA_ZB_XLU_SURF(1), RM_ZB_XLU_SURF(1), RM_AA_ZB_XLU_SURF(2), RM_ZB_XLU_SURF(2))
	AA_PLAIN(RM_AA_ZB_XLU_INTER(1), RM_ZB_XLU_SURF(1), RM_AA_ZB_XLU_INTER(2), RM_ZB_XLU_SURF(2))
	AA_PLAIN(RM_AA_OPA_SURF(1), RM_OPA_SURF(1), RM_AA_OPA_SURF(2), RM_OPA_SURF(2))
	AA_PLAIN(RM_AA_XLU_SURF(1), RM_XLU_SURF(1), RM_AA_XLU_SURF(2), RM_XLU_SURF(2))
	return mode;
}

static void PlainRenderModes(Gfx *list, Gfx *end) {
	const u32 setRenderMode = (G_SETOTHERMODE_L << 24) | ((32 - G_MDSFT_RENDERMODE - 29) << 8) | (29 - 1);

	for (; list < end; list++) {
		if (list->words.w0 == setRenderMode) {
			list->words.w1 = PlainRenderMode(list->words.w1);
		}
	}
}

void SendOutdoorDisplayList(OSMesgQueue *queue, OSMesg message, s32 flags) {
	s32 plain = (displaySettings & DISPLAY_SETTING_ANTIALIAS_OFF) != 0;

	gDPSetRenderMode(&D_800311D0[2], G_RM_AA_ZB_OPA_SURF, G_RM_AA_ZB_OPA_SURF2);
	gDPSetRenderMode(&D_80031200[4], G_RM_FOG_SHADE_A, G_RM_AA_ZB_OPA_SURF2);
	gDPSetRenderMode(&D_80031230[4], G_RM_AA_ZB_OPA_SURF, G_RM_AA_ZB_OPA_SURF2);
	if (plain) {
		D_800311D0[2].words.w1 = PlainRenderMode(D_800311D0[2].words.w1);
		D_80031200[4].words.w1 = PlainRenderMode(D_80031200[4].words.w1);
		D_80031230[4].words.w1 = PlainRenderMode(D_80031230[4].words.w1);
		PlainRenderModes((Gfx *)(D_8005BB20 + 0x280), displayListCursor);
		PlainRenderModes((Gfx *)(D_8005BB20 + 0xE380), D_8005BB30);
	}
	osSendMesg(queue, message, flags);
}

/* Primitive color that darkens the terrain during an alien arrival, or 0 when it is not darkened.
 * UpdateTerrainRingColors used to bake the darkening into the ring's vertex colors, which rewrote
 * every ring color on each of the fade's 75 frames (about 12 ms per frame on the console). */
static u8 terrainFadePrim;

void SetTerrainFade(f32 scale) {
	terrainFadePrim = (scale >= 1.0f) ? 0 : (u8)(scale * 255.0f + 0.5f);
}

/* The terrain's combine mode: texel times shade, then times the fade in the second cycle. */
void SetTerrainCombine(void) {
	if (terrainFadePrim == 0) {
		gDPSetCombineMode(displayListCursor++, G_CC_MODULATEI, G_CC_PASS2);
	} else {
		gDPSetPrimColor(displayListCursor++, 0, 0, terrainFadePrim, terrainFadePrim, terrainFadePrim, 255);
		gDPSetCombineLERP(displayListCursor++, TEXEL0, 0, SHADE, 0, 0, 0, 0, SHADE,
			COMBINED, 0, PRIMITIVE, 0, 0, 0, 0, COMBINED);
	}
}

/* The darkening factor UpdateTerrainRingColors would set now, for func_800BED30_CDCE0's fade
 * steps, which change nothing else in the ring. */
extern s32 D_8013D9C8_14C978;

void UpdateTerrainFade(void) {
	f32 f0 = 0.0f;
	s16 timer;

	if (D_8013D9B0_14C960 != 0) {
		if (D_8013D9B0_14C960 >= 0x3D) {
			timer = D_8013D9B0_14C960 - 0x3C;
			f0 = (f32)((1.0 - ((f32)coss((u16)((u32)(((f32)timer / 15.0f) * 32768.0f))) * (1.0 / 32768.0))) / 2);
		} else {
			timer = D_8013D9B0_14C960;
			f0 = (f32)((((f32)coss((u16)((u32)(((f32)timer / 60.0f) * 32768.0f))) * (1.0 / 32768.0)) + 1.0) / 2);
		}
	}
	SetTerrainFade((D_8013D9B0_14C960 == 0 || D_8013D9C8_14C978) ? 1.0f :
		(D_8013D9B4_14C964 != 0) ? 0.5f + f0 * 0.5f : 0.25f + f0 * 0.75f);
}

/* For prepareTerrainBaseColors (BF9C0.c), when a few color indices changed under an unmoved
 * extended ring (a scorch mark, say): recompute the cached base colors that read a changed index
 * and clear their slots' stamps so UpdateTerrainRingColors relights only them. It used to recolor
 * the whole ring. A window color (row, col) reads index rows ((z + row) >> 1) - 1 and the next,
 * and index columns (x + col) >> 1 and the next. */
void UpdateChangedTerrainBaseColors(TerrainBaseColorPatch *p) {
	s32 row, col, indexRow, indexCol, r0, r1, c0, c1;
	u8 *cached;
	u8 index;

	for (indexRow = p->first; indexRow < p->rows; indexRow++) {
		for (indexCol = 0; indexCol < p->columns; indexCol++) {
			cached = &p->indices[indexRow * p->indexStride + indexCol];
			index = landscapeColours[p->top + indexRow][p->left + indexCol];
			if (*cached == index) {
				continue;
			}
			*cached = index;
			r0 = 2 * (p->top + indexRow) - p->z;
			r1 = r0 + 3;
			c0 = 2 * (p->left + indexCol) - 2 - p->x;
			c1 = c0 + 3;
			for (row = r0 < 0 ? 0 : r0; row <= r1 && row < p->size; row++) {
				for (col = c0 < 0 ? 0 : c0; col <= c1 && col < p->size; col++) {
					func_800B1814_C07C4(p->z + row, p->x + col, &p->rgb[(row * p->ringStride + col) * 3]);
					p->stamps[((D_80151DD8.ringY + row) % p->size) * p->ringStride + (D_80151DD8.ringX + col) % p->size] = 0xFFFFFFFF;
				}
			}
		}
	}
}

/* For prepareTerrainBaseColors (BF9C0.c), when the extended ring's window moved and the palette
 * did not change: if no color index under the old window changed, move the cached base colors the
 * new window still covers and compute only the rest, and return 1. Otherwise return 0 and change
 * nothing. Every scroll used to recompute all of them (about 1,600 calls of func_800B1814_C07C4). */
s32 ShiftTerrainBaseColors(TerrainBaseColorShift *p) {
	s32 left = p->oldX >> 1;
	s32 top = (p->oldZ >> 1) - 1;
	s32 columns = ((p->oldX + p->size - 1) >> 1) - left + 2;
	s32 rows = (((p->oldZ + p->size - 1) >> 1) - 1) - top + 2;
	s32 dx = p->x - p->oldX;
	s32 dz = p->z - p->oldZ;
	s32 row, col, i, j, sourceRow, sourceCol;
	u8 *to;
	u8 *from;

	if (dx <= -p->size || dx >= p->size || dz <= -p->size || dz >= p->size) {
		return 0;
	}
	for (row = 0; row < rows; row++) {
		for (col = 0; col < columns; col++) {
			if (p->indices[row * p->indexStride + col] != landscapeColours[top + row][left + col]) {
				return 0;
			}
		}
	}
	/* Walk so that each source is read before it is overwritten. */
	for (i = 0; i < p->size; i++) {
		row = (dz >= 0) ? i : p->size - 1 - i;
		for (j = 0; j < p->size; j++) {
			col = (dx >= 0) ? j : p->size - 1 - j;
			to = &p->rgb[(row * p->ringStride + col) * 3];
			sourceRow = row + dz;
			sourceCol = col + dx;
			if ((u32)sourceRow < (u32)p->size && (u32)sourceCol < (u32)p->size) {
				from = &p->rgb[(sourceRow * p->ringStride + sourceCol) * 3];
				to[0] = from[0];
				to[1] = from[1];
				to[2] = from[2];
			} else {
				func_800B1814_C07C4(p->z + row, p->x + col, to);
			}
		}
	}
	return 1;
}

/* Boss arenas are craters. Terrain outside the rim was still lit, queued and drawn every frame, up
 * to half of the 2x window, though the rim hides it. Map the arena once per fight:
 *
 * Give every tile corner the lowest height that a path to it from the player's vehicle must climb
 * to, along the edges of the terrain's triangles. The lowest such height on the map's border is the
 * lowest way out, the rim. Corners below it are either inside (the path stays below the rim) or
 * outside. A line from an eye inside and below the rim to a point outside that is also below it must
 * pass through terrain as high as the rim, so blocks with only outside corners below the rim are
 * hidden. Where nothing encloses the player, no corner is outside and nothing is hidden. */
static void MapArena(void) {
	/* Scratch space: the part of this frame's display list that is not written yet. */
	u8 *cost = (u8 *)displayListCursor;
	u8 *p;
	u8 *cell;
	s32 x, z, i, j, best, height, changed, pass;
	s32 rim = 255;
	s32 playerX = (D_80052B34->positionX + 0x8000) >> 8;
	s32 playerZ = (D_80052B34->positionZ + 0x8000) >> 8;
	u16 *heights;

	x = (playerX - ARENA_MAP_SIZE / 2) & ~3;
	z = (playerZ - ARENA_MAP_SIZE / 2) & ~3;
	arenaMap.x = x = (x < 0) ? 0 : (x > 256 - ARENA_MAP_SIZE) ? 256 - ARENA_MAP_SIZE : x;
	arenaMap.z = z = (z < 0) ? 0 : (z > 256 - ARENA_MAP_SIZE) ? 256 - ARENA_MAP_SIZE : z;
	arenaMap.level = currentLevel;
	arenaMap.rim = 0;
	bzero(arenaMap.inside, sizeof(arenaMap.inside));
	bzero(arenaMap.hidden, sizeof(arenaMap.hidden));
	heights = &((D_801FEA30_Row *)postData)[z].col[x];

	for (i = 0; i < ARENA_MAP_SIZE * ARENA_MAP_SIZE; i++) {
		cost[i] = 255;
	}
	i = (playerZ - z) * ARENA_MAP_SIZE + playerX - x;
	cost[i] = heights[(playerZ - z) * 256 + playerX - x] & 63;
	/* Sweep forwards and backwards until nothing changes. The border corners are only read. */
	do {
		changed = 0;
		for (pass = 0; pass < 2; pass++) {
			for (i = 1; i < ARENA_MAP_SIZE - 1; i++) {
				for (j = 1; j < ARENA_MAP_SIZE - 1; j++) {
					z = pass ? ARENA_MAP_SIZE - 1 - i : i;
					x = pass ? ARENA_MAP_SIZE - 1 - j : j;
					p = &cost[z * ARENA_MAP_SIZE + x];
					height = heights[z * 256 + x] & 63;
					if (*p <= height) {
						continue;
					}
					/* The six corners that share a triangle edge with this one. */
					best = p[-1];
					if (p[1] < best) best = p[1];
					if (p[-ARENA_MAP_SIZE] < best) best = p[-ARENA_MAP_SIZE];
					if (p[ARENA_MAP_SIZE] < best) best = p[ARENA_MAP_SIZE];
					if (p[1 - ARENA_MAP_SIZE] < best) best = p[1 - ARENA_MAP_SIZE];
					if (p[ARENA_MAP_SIZE - 1] < best) best = p[ARENA_MAP_SIZE - 1];
					if (best < height) {
						best = height;
					}
					if (best < *p) {
						*p = best;
						changed = 1;
					}
				}
			}
		}
	} while (changed);

	for (i = 1; i < ARENA_MAP_SIZE - 1; i++) {
		if (cost[ARENA_MAP_SIZE + i] < rim) rim = cost[ARENA_MAP_SIZE + i];
		if (cost[(ARENA_MAP_SIZE - 2) * ARENA_MAP_SIZE + i] < rim) rim = cost[(ARENA_MAP_SIZE - 2) * ARENA_MAP_SIZE + i];
		if (cost[i * ARENA_MAP_SIZE + 1] < rim) rim = cost[i * ARENA_MAP_SIZE + 1];
		if (cost[i * ARENA_MAP_SIZE + ARENA_MAP_SIZE - 2] < rim) rim = cost[i * ARENA_MAP_SIZE + ARENA_MAP_SIZE - 2];
	}
	arenaMap.rim = rim;
	for (z = 0; z < ARENA_MAP_SIZE; z++) {
		for (x = 0; x < ARENA_MAP_SIZE; x++) {
			if (cost[z * ARENA_MAP_SIZE + x] < rim) {
				arenaMap.inside[z][x >> 5] |= 1U << (x & 31);
			}
		}
	}
	/* The last row and column of blocks reach past the map. */
	for (z = 0; z < ARENA_MAP_SIZE / 4 - 1; z++) {
		for (x = 0; x < ARENA_MAP_SIZE / 4 - 1; x++) {
			for (i = 0; i < 25; i++) {
				height = (z * 4 + i / 5) * 256 + x * 4 + i % 5;
				cell = &cost[(z * 4 + i / 5) * ARENA_MAP_SIZE + x * 4 + i % 5];
				if (*cell < rim || (heights[height] & 63) >= rim) {
					break;
				}
			}
			if (i == 25) {
				arenaMap.hidden[z] |= 1U << x;
			}
		}
	}
}

static s32 InsideArena(s32 x, s32 z) {
	return (u32)x < ARENA_MAP_SIZE && (u32)z < ARENA_MAP_SIZE && (arenaMap.inside[z][x >> 5] & (1U << (x & 31)));
}

/* Whether the camera is somewhere it cannot see over the arena's rim. Maps a new arena. */
static s32 ArenaRimHidesOutside(void) {
	s32 eyeX, eyeY, eyeZ;

	if (D_80052ACA != GAME_PHASE_BOSS || D_8014F838 != 0) {
		arenaMap.level = 0; /* not in an arena, or its crater is still changing the heights */
		return 0;
	}
	/* The Comet's boss is not in a crater: the camera is above the lowest way out. D_801493CC is set
	 * underwater, where the terrain's vertices are moved. */
	if (currentLevel == LEVEL_COMET || terrainDistanceMultiplier < 2 || cullDisabled != 0 || D_801493CC != 0) {
		return 0;
	}
	/* A gap in the generations means that the terrain was not drawn for a while, so it may be a
	 * different fight. */
	if (arenaMap.level != currentLevel || (u32)(sceneryScanGeneration - arenaMap.generation) > 1) {
		MapArena();
	}
	arenaMap.generation = sceneryScanGeneration;

	/* The eye SetupCameraMatrices gave to guLookAt, against the terrain's vertical offset. */
	eyeX = (((s32)(viewEyeQuarterUnits * 4.0f) + 0x8000) >> 8) - arenaMap.x;
	eyeZ = (((s32)(D_8016019C * 4.0f) + 0x8000) >> 8) - arenaMap.z;
	eyeY = (s32)(D_80160198 * 4.0f) - D_8015273E * 4;
	return eyeY < arenaMap.rim * 32 - 16 && InsideArena(eyeX, eyeZ) && InsideArena(eyeX + 1, eyeZ) &&
		InsideArena(eyeX, eyeZ + 1) && InsideArena(eyeX + 1, eyeZ + 1);
}

/* prepareTerrainVisibility, then mark the blocks a boss arena's rim hides as not visible. */
void PrepareTerrainVisibilityInArena(void) {
	s32 x, z, blockX, blockZ;
	s32 blocks = (sTerrainPatchSize + 5) / 4;
	s32 hide = ArenaRimHidesOutside();

	if (!hide && arenaMap.marked) {
		terrainVisibilityGrid.ringSize = 0; /* start again without the marks */
	}
	arenaMap.marked = hide;
	prepareTerrainVisibility();
	if (!hide) {
		return;
	}
	for (z = 0; z < blocks; z++) {
		blockZ = D_80151DD8.mapPosY / 4 + z - arenaMap.z / 4;
		if ((u32)blockZ >= ARENA_MAP_SIZE / 4 || arenaMap.hidden[blockZ] == 0) {
			continue;
		}
		for (x = 0; x < blocks; x++) {
			blockX = D_80151DD8.mapPosX / 4 + x - arenaMap.x / 4;
			if ((u32)blockX < ARENA_MAP_SIZE / 4 && (arenaMap.hidden[blockZ] & (1U << blockX))) {
				terrainVisibilityGrid.patches[z][x][0] = 1;
			}
		}
	}
}

static u32 HashPalette(const u16 *colors) {
	u32 hash = 0;
	s32 i;

	for (i = 0; i < 0x100; i++) {
		hash = hash * 33 + colors[i];
	}
	return hash;
}

/* Darken the sky palette for func_800BED30_CDCE0. Its fade is held at one step for the whole of a
 * boss fight, so do nothing while the step, the source palette and the last result are all
 * unchanged. */
void FadeSkyPalette(f32 lightFactor) {
	u8 red, green, blue;
	s32 i;
	u32 source = HashPalette(skyBackDropCMAP);

	/* func_80004A38_5638 returns one fixed color for all of Java until this flag is set. */
	if (currentLevel == LEVEL_JAVA && func_8000726C_7E6C(0x21) == 0) {
		source = 1;
	}
	if (skyFade.lightFactor == lightFactor && skyFade.half == D_8013D9B4_14C964 && skyFade.source == source &&
		skyFade.result == HashPalette(D_802D4AD0)) {
		return;
	}
	for (i = 0; i < 0x100; i++) {
		func_80004A38_5638(i, &red, &green, &blue);
		if (D_8013D9B4_14C964 != 0) {
			red = ((red >> 1) + ((lightFactor * (f32)(u32)red) / 2));
			green = ((green >> 1) + ((lightFactor * (f32)(u32)green) / 2));
			blue = ((blue >> 1) + ((lightFactor * (f32)(u32)blue) / 2));
		} else {
			red = ((red >> 2) + ((lightFactor * (f32)(u32)red) * 0.75));
			green = ((green >> 2) + ((lightFactor * (f32)(u32)green) * 0.75));
			blue = ((blue >> 2) + (((lightFactor * (f32)(u32)blue) * 0.75)));
		}
		D_802D4AD0[i] = (red << 11) + (green << 6) + blue * 2;
	}
	skyFade.lightFactor = lightFactor;
	skyFade.half = D_8013D9B4_14C964;
	skyFade.source = source;
	skyFade.result = HashPalette(D_802D4AD0);
}

/* ---- Lock-on aiming on foot ----
 *
 * Tapping R locks on to the alien ahead; tapping it again lets go. While locked on, the player runs
 * in any direction and shoots on the move, always facing the target, and the camera stays behind
 * them. If the target dies, the lock moves on to the next alien ahead, if there is one. Holding R is
 * the original aiming mode and lets go of a lock.
 *
 * The original game has one direction for the player's movement, body and gun, and shooting is a
 * whole-body animation that stops them. Here the legs keep the running animation, and
 * VehicleInstance.direction is where they point. The torso twists from there to the target
 * (VehicleInstance.facing, which guns already use), and the arms play the weapon's animation. */

#define LOCK_ON_TAP_UPDATES 3       /* the longest press of R that counts as a tap */
#define LOCK_ON_RANGE 4000          /* as far as the original auto-aim */
#define LOCK_ON_RELEASE_RANGE 5500
#define LOCK_ON_CONE 0x2000         /* 45 degrees to either side */
#define LOCK_ON_FACING_STEP 0x1800
#define LOCK_ON_TWIST_STEP 0x1000
#define LOCK_ON_STICK_DEAD_ZONE 10
#define LOCK_ON_BOMB 6              /* D_8013E45C_14D40C entry: laid on the ground, standing still */
#define PLAYER_JOINT_TORSO 7        /* the joints from here on are the torso, head and arms */

static s16 ApproachAngle(s16 angle, s16 target, s32 step) {
	s32 delta = (s16)(target - angle);

	if (delta > step) {
		delta = step;
	} else if (delta < -step) {
		delta = -step;
	}
	return angle + delta;
}

static s32 CanLockOnTo(AlienInstance *alien) {
	return alien->typeIndex >= ALIEN_HCU && !(alien->flags & (ALIEN_FLAG_DEAD | ALIEN_FLAG_DESPAWNING | ALIEN_FLAG_INVINCIBLE));
}

static f32 DistanceToAlien(VehicleInstance *player, AlienInstance *alien) {
	f32 dx = alien->positionX - player->positionX;
	f32 dz = alien->positionZ - player->positionZ;

	return sqrtf(dx * dx + dz * dz);
}

static s16 DirectionToAlien(VehicleInstance *player, AlienInstance *alien) {
	return Atan2s((f32)(alien->positionX - player->positionX), (f32)(alien->positionZ - player->positionZ));
}

/* The alien nearest to straight ahead, preferring close ones: 45 degrees off counts as much as the
 * full range. */
static AlienInstance *FindLockOnTarget(VehicleInstance *player) {
	AlienInstance *best = NULL;
	AlienInstance *alien;
	f32 bestScore = 1.0e9f;
	f32 distance, score;
	s32 i, angle;

	for (i = 0; i < 0xFF; i++) {
		alien = &alienInstances[i];
		if (!ALIEN_SLOT_USED(i) || !CanLockOnTo(alien)) {
			continue;
		}
		distance = DistanceToAlien(player, alien);
		if (distance > LOCK_ON_RANGE) {
			continue;
		}
		angle = (s16)(DirectionToAlien(player, alien) - player->facing);
		if (angle < 0) {
			angle = -angle;
		}
		if (angle > LOCK_ON_CONE) {
			continue;
		}
		score = distance / LOCK_ON_RANGE + (f32)angle / LOCK_ON_CONE;
		if (score < bestScore) {
			bestScore = score;
			best = alien;
		}
	}
	return best;
}

static void LockOnToAlienAhead(VehicleInstance *player) {
	lockOn.target = FindLockOnTarget(player);
	if (lockOn.target != NULL) {
		lockOn.targetType = lockOn.target->typeIndex;
	}
}

/* Whether UpdatePlayerOnFoot ran on this frame or the last one. It does not run in vehicles,
 * cutscenes or falls. */
static s32 LockOnIsCurrent(void) {
	return (u32)(D_80052A8C - lockOn.frame) <= 1 && D_80052B34->typeIndex == VEHICLE_ADAM;
}

static s32 PlayerLegsAreFree(void) {
	s32 animation = D_80157600.unk40C;

	return animation == ANIM_WALKING || animation == ANIM_RUNNING || animation == ANIM_DEFAULT || animation == ANIM_TIRED;
}

static void PlayArmsAnimation(s32 animation, s32 fromStart, f32 pitch) {
	func_800EB534_FA4E4(&lockOn.arms, animation, fromStart, pitch);
}

/* Run the weapon's aiming or shooting animation for the arms, and fire on the same keyframes as
 * the original (func_800ED78C_FC73C). */
static void UpdateArms(VehicleInstance *player, s32 trigger) {
	Unk80157600 *arms = &lockOn.arms;
	Unk8013E45C *weapon = &D_8013E45C_14D40C[D_801575DC];
	Unk8007F878_404 *frames;
	Vec3f aimPoint;
	f32 pitch;
	s32 aim, shoot, show;

	/* Entries without an aiming pose have the default stance. */
	aim = (weapon->unk00 >= ANIM_DRAWING_GUN) ? weapon->unk00 : -1;
	shoot = (D_801575DC == LOCK_ON_BOMB) ? -1 : weapon->unk04;
	if (lockOn.target == NULL && lockOn.armsWeight <= 0.0f) {
		arms->unk404 = NULL; /* start afresh next time */
		return;
	}
	if (arms->unk404 == NULL) {
		/* Start from the pose the player is in. */
		*arms = D_80157600;
		arms->unk404 = lockOn.armsFrames[0];
		arms->unk408 = lockOn.armsFrames[1];
		arms->unk40C = ANIM_BORED;
		arms->unk410 = 1.0f;
		((Unk8007F878_404 *)arms->unk404)->unkE50 = 0;
		((Unk8007F878_404 *)arms->unk408)->unkE50 = 0;
	}
	frames = arms->unk404;

	aimPoint.x = D_80159020->positionX / 4;
	aimPoint.y = D_80159020->positionY / 4;
	aimPoint.z = D_80159020->positionZ / 4;
	pitch = func_800EA604_F95B4(&player->positionX, &aimPoint);

	show = lockOn.target != NULL && PlayerLegsAreFree() && D_801575DC == weaponSelect;
	trigger = trigger && show && shoot != -1;
	if (show && arms->unk40C == shoot && (D_8013E5AC_14D55C[shoot].unk4 & 0x80) && func_800EB9C4_FA974(D_801575DC, arms)) {
		D_80159236 = vehicleTypes[player->typeIndex].weapon1;
		func_800EABE0_F9B90(player);
		func_8012B150_13A100((s32)player, 0, (Vec3s *)D_80158FF4,
			D_80158FEC != NULL ? (s32)D_80158FEC : (s32)D_80158FF4);
	}
	if (trigger) {
		if (arms->unk40C != shoot) {
			PlayArmsAnimation(shoot, 0, pitch);
		} else if (frames->unkE50 == 0) {
			PlayArmsAnimation(shoot, D_8013E5AC_14D55C[shoot].unk8, pitch);
		}
	} else if (arms->unk40C == shoot && frames->unkE50 != 0) {
		/* let the shot finish */
	} else if (aim == -1) {
		show = FALSE;
	} else if (arms->unk40C != aim || frames->unkE50 == 0) {
		PlayArmsAnimation(aim, 0, pitch);
	}
	if (frames->unkE50 != 0) {
		if (D_8013E5AC_14D55C[arms->unk40C].unk4 & 4) {
			func_8000D8DC_E4DC(arms->unk404, arms->unk408, arms->channels, 0x10, pitch, arms->unk410);
		} else {
			func_8000CF4C_DB4C(arms->unk404, arms->channels, 0x10, arms->unk410);
		}
	}

	lockOn.armsWeight += show ? 0.34f : -0.34f;
	if (lockOn.armsWeight > 1.0f) {
		lockOn.armsWeight = 1.0f;
	} else if (lockOn.armsWeight < 0.0f) {
		lockOn.armsWeight = 0.0f;
	}
}

/* Tell taps of R from holds. A press only reaches the game once it is too long for a tap, so that a
 * tap does not start the aiming mode. */
static void UpdateLockOnButton(VehicleInstance *player, OSContPad *pad) {
	if (pad->button & BUTTON_R) {
		if (lockOn.heldUpdates < LOCK_ON_TAP_UPDATES) {
			lockOn.heldUpdates++;
			pad->button &= ~BUTTON_R;
		} else {
			lockOn.heldUpdates = LOCK_ON_TAP_UPDATES + 1;
			lockOn.target = NULL;
		}
		return;
	}
	if (lockOn.heldUpdates != 0 && lockOn.heldUpdates <= LOCK_ON_TAP_UPDATES) {
		if (lockOn.target != NULL) {
			lockOn.target = NULL;
		} else {
			LockOnToAlienAhead(player);
			if (lockOn.target != NULL) {
				lockOn.facing = player->facing;
				lockOn.moveDirection = player->direction;
				lockOn.backpedal = FALSE;
			}
		}
	}
	lockOn.heldUpdates = 0;
}

/* Runs the original on-foot update (func_800EC484_FB434), with lock-on aiming around it. */
void UpdatePlayerOnFoot(VehicleInstance *player, OSContPad *pad) {
	OSContPad legs;
	AlienInstance *target;
	s32 toTarget, angle;
	s16 legsDirection, twist, stickAngle;
	f32 stick;

	if (!LockOnIsCurrent()) {
		/* Back from somewhere else. A lock may outlast a fall, but not a press of R. */
		lockOn.heldUpdates = 0;
		lockOn.facing = player->facing;
	}
	lockOn.frame = D_80052A8C;
	UpdateLockOnButton(player, pad);

	if (lockOn.target != NULL) {
		if (D_80048188 != 0 || player->hitPoints <= 0 ||
			(playerStateFlags & (PLAYER_STATE_FLAG_SWIMMING | PLAYER_STATE_FLAG_WARPING))) {
			lockOn.target = NULL;
		} else if (!CanLockOnTo(lockOn.target) || lockOn.target->typeIndex != lockOn.targetType) {
			/* It died: go on to the next one ahead, if any. */
			LockOnToAlienAhead(player);
		} else if (DistanceToAlien(player, lockOn.target) > LOCK_ON_RELEASE_RANGE) {
			lockOn.target = NULL;
		}
	}
	target = lockOn.target;
	if (target == NULL) {
		func_800EC484_FB434(player, pad);
		lockOn.twist = ApproachAngle(lockOn.twist, 0, LOCK_ON_TWIST_STEP);
		UpdateArms(player, FALSE);
		return;
	}

	/* The auto-aim (func_800FB504_10A4B4) keeps D_80158FEC while this is set, and clears it. */
	D_80158FEC = target;
	D_80159048 = 1;

	legs = *pad;
	stick = sqrtf((f32)(pad->stick_x * pad->stick_x + pad->stick_y * pad->stick_y));
	toTarget = DirectionToAlien(player, target);
	lockOn.facing = ApproachAngle(lockOn.facing, toTarget, LOCK_ON_FACING_STEP);
	twist = 0;
	if (stick > LOCK_ON_STICK_DEAD_ZONE) {
		lockOn.moveDirection = Atan2s((f32)pad->stick_x, (f32)-pad->stick_y) - D_80157A40;
		angle = (s16)(lockOn.facing - lockOn.moveDirection);
		if (angle < 0) {
			angle = -angle;
		}
		/* The overlap stops the legs flipping back and forth when strafing. */
		if (angle > 0x4800) {
			lockOn.backpedal = TRUE;
		} else if (angle < 0x3800) {
			lockOn.backpedal = FALSE;
		}
		twist = lockOn.facing - lockOn.moveDirection - (lockOn.backpedal ? 0x8000 : 0);
	}
	/* Never the long way round, as neither angle goes much past a quarter turn. */
	if (lockOn.twist < twist) {
		lockOn.twist = (twist - lockOn.twist > LOCK_ON_TWIST_STEP) ? lockOn.twist + LOCK_ON_TWIST_STEP : twist;
	} else {
		lockOn.twist = (lockOn.twist - twist > LOCK_ON_TWIST_STEP) ? lockOn.twist - LOCK_ON_TWIST_STEP : twist;
	}
	legsDirection = lockOn.facing - lockOn.twist;

	if (PlayerLegsAreFree()) {
		player->direction = legsDirection;
	}
	if (stick > LOCK_ON_STICK_DEAD_ZONE) {
		/* Turn the stick to where the legs already point, or the original would turn them. */
		stickAngle = player->direction + D_80157A40;
		legs.stick_x = (s8)(s32)(stick * ((f32)coss((u16)stickAngle) * (1.0f / 32768.0f)));
		legs.stick_y = (s8)(s32)(-stick * ((f32)sins((u16)stickAngle) * (1.0f / 32768.0f)));
	}
	if (D_801575DC != LOCK_ON_BOMB) {
		legs.button &= ~BUTTON_Z;
	}
	func_800EC484_FB434(player, &legs);

	if (PlayerLegsAreFree()) {
		player->direction = legsDirection;
		player->facing = lockOn.facing;
	} else {
		/* Hit, rolling or the like: the whole body follows the animation. */
		lockOn.facing = player->facing;
		lockOn.twist = 0;
		lockOn.moveDirection = player->direction;
	}
	UpdateArms(player, pad->button & BUTTON_Z);
}

/* The running animation moves the player along their direction (func_800EB0C8_FA078). When locked on
 * that is only where the legs point, so use the way the stick is pushed. */
void MovePlayerByAnimation(VehicleInstance *player) {
	s16 direction = player->direction;

	if (lockOn.target != NULL && LockOnIsCurrent() && PlayerLegsAreFree()) {
		player->direction = lockOn.moveDirection;
		func_800EB0C8_FA078(player);
		player->direction = direction;
	} else {
		func_800EB0C8_FA078(player);
	}
}

/* The reticle shows while R is held, or while locked on. */
void UpdateAimReticle(void) {
	u16 buttons = currentControllerStates[CONTROLLER_ONE].button;

	if (D_80052B34->typeIndex != VEHICLE_ADAM) {
		lockOn.target = NULL;
	}
	if (lockOn.target != NULL && LockOnIsCurrent()) {
		currentControllerStates[CONTROLLER_ONE].button |= BUTTON_R;
	}
	func_800A1A18_B09C8();
	currentControllerStates[CONTROLLER_ONE].button = buttons;
}

/* Keep the camera behind the player's back while locked on. */
void UpdateOnFootCameraYaw(CameraState *camera) {
	s32 delta;

	if (lockOn.target == NULL || !LockOnIsCurrent()) {
		func_80133F28_142ED8(camera);
		return;
	}
	delta = (s16)(D_80052B34->facing - camera->unk5E);
	camera->unk5E += delta / 5;
	/* Leave the original with nothing pending. */
	D_80160146 = camera->unk5E;
	camera->unk68 = 0;
	cameraRotationVelocity = 0;
	D_80160190 = 0;
	D_8016018C = 0;
	camera->yawTarget = 0x4000 - camera->unk5E;
	func_800EA298_F9248(camera->unk5E);
}

/* Draw the player's joints with the torso twisted and the arms' own animation blended in. */
void DrawPlayerJoints(AnimChannelState *channels, s32 count) {
	AnimChannelState pose[16];
	AnimChannelState *from;
	AnimChannelState *to;
	f32 weight = lockOn.armsWeight;
	s32 i;

	if (!LockOnIsCurrent() || (weight <= 0.0f && lockOn.twist == 0)) {
		func_8000CC3C_D83C(channels, count);
		return;
	}
	for (i = 0; i < 16; i++) {
		pose[i] = channels[i];
	}
	if (weight > 0.0f) {
		for (i = PLAYER_JOINT_TORSO; i < 16; i++) {
			from = &pose[i];
			to = &lockOn.arms.channels[i];
			from->unk0 += (s32)((to->unk0 - from->unk0) * weight);
			from->unk2 += (s32)((to->unk2 - from->unk2) * weight);
			from->unk4 += (s32)((to->unk4 - from->unk4) * weight);
		}
		/* The weapon stances also turn the hips, which the legs do not follow. */
		pose[PLAYER_JOINT_TORSO].unk2 += (s32)((lockOn.arms.channels[0].unk2 - channels[0].unk2) * weight);
	}
	/* Joint angles are in eighths, and run the other way to world directions. */
	pose[PLAYER_JOINT_TORSO].unk2 -= lockOn.twist / 8;
	func_8000CC3C_D83C(pose, count);
}

/* ---- Hidden buildings ----
 *
 * The original draws every building in a wide cone in front of the camera, and a large one even
 * behind it. In a town, most of them are off the screen or wholly behind nearer buildings.
 * FindDrawnBuildings goes through the buildings from near to far and leaves those out. It keeps a
 * skyline: for each column of the screen, how high the buildings passed so far reach. A building that
 * is below it across its whole width cannot be seen.
 *
 * Only the solid box in the middle of a building raises the skyline (tools/building_bounds.py finds
 * it), and the whole of a building, with a margin, has to be below. Heights are slopes from the eye
 * and columns are at a depth of 1 along the way the camera faces, so straight edges stay straight. */

#define HIDDEN_MAX_BUILDINGS 64
#define HIDDEN_COLUMNS 64
#define HIDDEN_MARGIN 64          /* around a building's bounds, for its doors */
#define HIDDEN_SCREEN_MARGIN 1.03125f
#define HIDDEN_LOWEST (-1073741824.0f) /* below everything */
#define HIDDEN_NEAREST_SOLID 256.0f /* nearer ones could be cut open by the near clipping plane */

/* The view the test works in: depth along the way the camera faces, level with the ground, and
 * distance to its right. */
typedef struct HiddenView {
	f32 eyeX, eyeY, eyeZ;
	f32 forwardX, forwardZ;
	f32 pitchCos, pitchSin;
	f32 screenX, screenY; /* the edges of the screen at a depth of 1 along the line of sight */
	f32 width;            /* the outermost columns, at a depth of 1 level with the ground */
} HiddenView;

/* Set up the view, or return FALSE if the camera is not a plain level one. */
static s32 GetHiddenView(HiddenView *view) {
	f32 x, y, z, level, length, halfHeight, steepest;
	s32 halfFieldOfView;

	/* cullDisabled is for cutscenes; the flag is an earthquake, which moves the buildings. */
	if (cullDisabled != 0 || (D_80159320 & 0x80) || D_80160080.unk18 != 0.0f || D_80160080.unk20 != 0.0f) {
		return FALSE;
	}
	/* What SetupCameraMatrices gave to guLookAt and guPerspective. */
	view->eyeX = viewEyeQuarterUnits * 4.0f;
	view->eyeY = D_80160198 * 4.0f;
	view->eyeZ = D_8016019C * 4.0f;
	x = viewTargetQuarterUnits * 4.0f - view->eyeX;
	y = D_801601A4 * 4.0f - view->eyeY;
	z = D_801601A8 * 4.0f - view->eyeZ;
	level = sqrtf(x * x + z * z);
	length = sqrtf(level * level + y * y);
	if (level < 1.0f) {
		return FALSE;
	}
	view->forwardX = x / level;
	view->forwardZ = z / level;
	view->pitchCos = level / length;
	view->pitchSin = y / length;
	halfFieldOfView = D_80149404 * 0x8000 / 360;
	halfHeight = (f32)sins((u16)halfFieldOfView) / (f32)coss((u16)halfFieldOfView);
	view->screenX = halfHeight * GAMEPLAY_ASPECT_RATIO * HIDDEN_SCREEN_MARGIN;
	view->screenY = halfHeight * HIDDEN_SCREEN_MARGIN;
	steepest = view->pitchCos - view->screenY * ((view->pitchSin < 0.0f) ? -view->pitchSin : view->pitchSin);
	if (steepest < 0.125f) {
		return FALSE;
	}
	view->width = view->screenX / steepest;
	return TRUE;
}

/* The row of buildingBounds for a building type of this level, or NULL. */
static const BuildingBounds *GetBuildingBounds(s32 type) {
	u32 model = (u32)buildingTypes[type].model;
	s32 i = hiddenBuildings.boundsOfType[type];

	if (i < BUILDING_BOUNDS_COUNT && buildingBounds[i].model == model) {
		return &buildingBounds[i];
	}
	for (i = 0; i < BUILDING_BOUNDS_COUNT; i++) {
		if (buildingBounds[i].model == model) {
			hiddenBuildings.boundsOfType[type] = i;
			return &buildingBounds[i];
		}
	}
	return NULL;
}

/* A quick test with a circle around the building's bounds: whether it is behind the camera or far to
 * the side, like most buildings of the window. */
static s32 IsRoughlyOffScreen(HiddenView *view, BuildingInstance *building, const BuildingBounds *bounds) {
	f32 x = (f32)building->xCoord - view->eyeX;
	f32 z = (f32)building->zCoord - view->eyeZ;
	f32 radius = ((-bounds->minX > bounds->maxX) ? -bounds->minX : bounds->maxX) +
		((-bounds->minZ > bounds->maxZ) ? -bounds->minZ : bounds->maxZ) + HIDDEN_MARGIN * 2;
	f32 farthest = x * view->forwardX + z * view->forwardZ + radius;
	f32 side = z * view->forwardX - x * view->forwardZ;

	if (side < 0.0f) {
		side = -side;
	}
	return farthest < 0.0f || side - radius > farthest * view->width;
}

/* The four corners, in depth and distance to the right, of a box turned like the building. */
static void GetCornersInView(HiddenView *view, BuildingInstance *building, s32 minX, s32 maxX, s32 minZ, s32 maxZ,
							 f32 *depth, f32 *right) {
	s32 swap;
	f32 x, z, x0, x1, z0, z1;

	switch (building->quarterTurn) {
	case 1:
		swap = minX; minX = minZ; minZ = -maxX; maxX = maxZ; maxZ = -swap;
		break;
	case 2:
		swap = minX; minX = -maxX; maxX = -swap;
		swap = minZ; minZ = -maxZ; maxZ = -swap;
		break;
	case 3:
		swap = minX; minX = -maxZ; maxZ = maxX; maxX = -minZ; minZ = swap;
		break;
	}
	/* Each corner is one of two sums along x plus one of two along z. */
	x = (f32)(building->xCoord + minX) - view->eyeX;
	z = (f32)(building->zCoord + minZ) - view->eyeZ;
	x0 = x * view->forwardX;
	z0 = z * view->forwardZ;
	x1 = x0 + (f32)(maxX - minX) * view->forwardX;
	z1 = z0 + (f32)(maxZ - minZ) * view->forwardZ;
	depth[0] = x0 + z0;
	depth[1] = x1 + z0;
	depth[2] = x0 + z1;
	depth[3] = x1 + z1;
	x0 = x * view->forwardZ;
	z0 = z * view->forwardX;
	x1 = x0 + (f32)(maxX - minX) * view->forwardZ;
	z1 = z0 + (f32)(maxZ - minZ) * view->forwardX;
	right[0] = z0 - x0;
	right[1] = z0 - x1;
	right[2] = z1 - x0;
	right[3] = z1 - x1;
}

/* Whether all of a box is behind the camera or past the same edge of the screen. */
static s32 IsBoxOffScreen(HiddenView *view, f32 *depth, f32 *right, f32 bottom, f32 top) {
	s32 i;
	s32 outside = 0x1F;

	for (i = 0; i < 8 && outside != 0; i++) {
		f32 height = (i & 1) ? top : bottom;
		f32 distance = depth[i >> 1] * view->pitchCos + height * view->pitchSin;
		f32 up = height * view->pitchCos - depth[i >> 1] * view->pitchSin;
		f32 side = right[i >> 1];
		f32 edgeX = distance * view->screenX;
		f32 edgeY = distance * view->screenY;

		if (distance >= 0.0f) outside &= ~1;
		if (side <= edgeX) outside &= ~2;
		if (side >= -edgeX) outside &= ~4;
		if (up <= edgeY) outside &= ~8;
		if (up >= -edgeY) outside &= ~0x10;
	}
	return outside != 0;
}

/* Raise the skyline to the top of a solid box, in the columns it covers from side to side. The box is
 * taken as the upright rectangle between its leftmost and rightmost corners. */
static void RaiseSkyline(HiddenSolid *solid, f32 width) {
	f32 perColumn = 2.0f * width / HIDDEN_COLUMNS;
	f32 slope, top;
	s32 first, last;

	if (solid->right <= -width || solid->left >= width || solid->right - solid->left < perColumn) {
		return;
	}
	/* Leave out the columns it starts and ends in. */
	first = (solid->left < -width) ? 0 : (s32)((solid->left + width) / perColumn) + 1;
	last = (solid->right > width) ? HIDDEN_COLUMNS - 1 : (s32)((solid->right + width) / perColumn) - 1;
	slope = (solid->rightTop - solid->leftTop) / (solid->right - solid->left);
	/* The lower of the two sides of each column. */
	top = solid->leftTop + ((f32)first * perColumn - width - solid->left) * slope;
	slope *= perColumn;
	if (slope < 0.0f) {
		top += slope;
	}
	for (; first <= last; first++) {
		if (hiddenBuildings.skyline[first] < top) {
			hiddenBuildings.skyline[first] = top;
		}
		top += slope;
	}
}

static s32 IsBelowSkyline(HiddenBuilding *building, f32 width) {
	f32 columnsPerUnit = HIDDEN_COLUMNS / (2.0f * width);
	s32 first, last;

	if (building->right <= -width || building->left >= width) {
		return TRUE; /* past the edge of the screen */
	}
	first = (building->left <= -width) ? 0 : (s32)((building->left + width) * columnsPerUnit);
	last = (building->right >= width) ? HIDDEN_COLUMNS - 1 : (s32)((building->right + width) * columnsPerUnit);
	for (; first <= last; first++) {
		if (hiddenBuildings.skyline[first] < building->top) {
			return FALSE;
		}
	}
	return TRUE;
}

/* Whether a building is in the window that the original draws. x and z are where it starts. */
static s32 IsInOriginalWindow(BuildingInstance *building, s32 x, s32 z) {
	return func_801185F8_1275A8(building, z, 0) && (building->zCoord >= z || func_801184F4_1274A4(building)) &&
		func_8011853C_1274EC(building, x, 0);
}

static s32 IsBuildingInCone(BuildingInstance *building, s32 maxDistance) {
	BuildingType *type = &buildingTypes[building->buildingType];
	s32 halfX = type->halfDepth;
	s32 halfZ = type->halfWidth;

	if (building->quarterTurn & 1) {
		halfX = type->halfWidth;
		halfZ = type->halfDepth;
	}
	return (s16)IsRectangleVisibleFromCameraWithin(building->xCoord - halfX, building->zCoord - halfZ, halfX * 2, halfZ * 2,
		maxDistance);
}

/* What the building draw does besides drawing: it asks for the heightmap of the building's type, and
 * registers its doors. Only for buildings in the original window. */
static void KeepHiddenBuildingActive(BuildingInstance *building) {
	s32 index = building - buildingInstances;
	s32 door = -1;
	s32 flags, i;
	s16 x, y, z, radiusX, radiusZ;
	Unk800522C0 *ref;
	UnkBuildingProp_80118774 *prop;

	func_8011D438_12C3E8(building->buildingType, building->statusFlags & 4);
	if (building->statusFlags & 4) {
		return;
	}
	for (i = ARRAY_COUNT(doors); i--;) {
		ref = &doors[i];
		if (ref->unkC != building->buildingType) {
			continue;
		}
		prop = &D_80148390_157340[ref->propIndex];
		door++;
		if (building->doorInteriorIds[door] == 0xF0 ||
			(building->doorInteriorIds[door] == 0xFF && (!func_80118114_1270C4(index) || door != 0))) {
			continue;
		}
		flags = prop->unk16;
		x = ref->unk0;
		y = ref->unk2 + (prop->unk10 >> 1);
		z = ref->unk4;
		func_80116554_125504(building->quarterTurn, &x, &z);
		radiusX = prop->unkC >> ((flags & 2) == 0);
		radiusZ = prop->unkE;
		func_80116554_125504(ref->unk6, &radiusX, &radiusZ);
		func_80116554_125504(building->quarterTurn, &radiusX, &radiusZ);
		func_8012D700_13C6B0((flags & 0x80) ? 0xB : 0xA, index * 0x10 + door, building->xCoord + x, building->yCoord + y,
			building->zCoord + z, 0, 0, 0, radiusX, radiusZ, prop->unk10 >> 1,
			(flags & 0x20) ? func_801183EC_12739C : func_80118418_1273C8, 0);
	}
}

/* Buildings with an action take part in missions, the bridges are drawn whatever the visibility test
 * says, and func_80118774_127724 itself sees to the ones at the player's position. */
static s32 CanBeHidden(BuildingInstance *building, s32 near1, s32 near2, s32 near3) {
	s32 index = building - buildingInstances;

	return buildingTypes[building->buildingType].unk1A[1] == 0xFF && building->buildingType != D_8015EA28 &&
		index != near1 && index != near2 && index != near3;
}

/* Work out where a building's bounds are on the screen, or return FALSE if they are off it. */
static s32 PlaceBuilding(HiddenView *view, BuildingInstance *building, const BuildingBounds *bounds, HiddenBuilding *entry) {
	f32 depth[4], right[4];
	f32 bottom, top, slope, inverse;
	s32 i;

	GetCornersInView(view, building, bounds->minX - HIDDEN_MARGIN, bounds->maxX + HIDDEN_MARGIN,
		bounds->minZ - HIDDEN_MARGIN, bounds->maxZ + HIDDEN_MARGIN, depth, right);
	bottom = (f32)(building->yCoord + bounds->minY - HIDDEN_MARGIN / 2) - view->eyeY;
	top = (f32)(building->yCoord + bounds->maxY + HIDDEN_MARGIN) - view->eyeY;
	if (IsBoxOffScreen(view, depth, right, bottom, top)) {
		return FALSE;
	}
	entry->nearest = depth[0];
	for (i = 1; i < 4; i++) {
		if (depth[i] < entry->nearest) {
			entry->nearest = depth[i];
		}
	}
	if (entry->nearest < 1.0f) {
		return TRUE; /* around or beside the camera */
	}
	entry->left = view->width * 2.0f;
	entry->right = -entry->left;
	entry->top = HIDDEN_LOWEST;
	for (i = 0; i < 4; i++) {
		inverse = 1.0f / depth[i];
		slope = right[i] * inverse;
		if (slope < entry->left) entry->left = slope;
		if (slope > entry->right) entry->right = slope;
		slope = top * inverse;
		if (slope > entry->top) entry->top = slope;
	}
	return TRUE;
}

/* Work out the rectangle that stands for a building's solid box, or return FALSE if it has none. */
static s32 PlaceSolid(HiddenView *view, BuildingInstance *building, const BuildingBounds *bounds, HiddenSolid *solid) {
	f32 depth[4], right[4];
	f32 top, slope, leftDepth, inverse;
	s32 i;

	if (bounds->solidTop == 0 || (building->statusFlags & 4)) {
		return FALSE;
	}
	GetCornersInView(view, building, bounds->solidMinX, bounds->solidMaxX, bounds->solidMinZ, bounds->solidMaxZ, depth, right);
	solid->left = -HIDDEN_LOWEST;
	solid->right = HIDDEN_LOWEST;
	top = (f32)(building->yCoord + bounds->solidTop) - view->eyeY;
	for (i = 0; i < 4; i++) {
		if (depth[i] < HIDDEN_NEAREST_SOLID) {
			return FALSE;
		}
		inverse = 1.0f / depth[i];
		slope = right[i] * inverse;
		if (slope < solid->left) {
			solid->left = slope;
			solid->leftTop = top * inverse;
			leftDepth = depth[i];
		}
		if (slope > solid->right) {
			solid->right = slope;
			solid->rightTop = top * inverse;
			solid->farthest = depth[i];
		}
	}
	if (solid->farthest < leftDepth) {
		solid->farthest = leftDepth;
	}
	return TRUE;
}

#define HIDDEN_FIXED 0      /* to be drawn if it is in the cone */
#define HIDDEN_PLACED 1     /* on the screen */
#define HIDDEN_OFF_SCREEN 2 /* only its doors may matter */

/* Mark in hiddenBuildings.drawn the buildings that func_80118774_127724 is to draw, starting from the
 * first one it looks at. It draws the ones at the player's position by itself, given here as near1 to
 * near3. The work is split into passes to keep the code of each in the instruction cache. */
void FindDrawnBuildings(BuildingInstance *building, s32 minX, s32 minZ, s32 extra, s32 near1, s32 near2, s32 near3) {
	HiddenView view;
	HiddenBuilding *entry;
	HiddenSolid *solid;
	const BuildingBounds *bounds;
	s32 count = 0, placed = 0, solids = 0;
	s32 i, j, index, state;
	s32 testable = GetHiddenView(&view);

	bzero(hiddenBuildings.drawn, sizeof(hiddenBuildings.drawn));

	/* The buildings in the window, and where they are on the screen. */
	for (; func_801185F8_1275A8(building, minZ, extra); building++) {
		if (!(building->statusFlags & 1) || building->buildingType == 0x1F) {
			continue;
		}
		if ((building->zCoord < minZ && !func_801184F4_1274A4(building)) || !func_8011853C_1274EC(building, minX, extra)) {
			continue;
		}
		index = building - buildingInstances;
		if (!testable || count == HIDDEN_MAX_BUILDINGS) {
			if (func_801184F4_1274A4(building) || IsBuildingInCone(building, 4500 + extra * 2)) {
				hiddenBuildings.drawn[index >> 5] |= 1U << (index & 31);
			}
			continue;
		}
		entry = &hiddenBuildings.buildings[count];
		entry->index = index;
		entry->state = HIDDEN_FIXED;
		bounds = GetBuildingBounds(building->buildingType);
		if (bounds != NULL && index != D_80159DDF) {
			state = CanBeHidden(building, near1, near2, near3);
			if (state && IsRoughlyOffScreen(&view, building, bounds)) {
				entry->state = HIDDEN_OFF_SCREEN;
			} else if (PlaceBuilding(&view, building, bounds, entry)) {
				entry->state = HIDDEN_PLACED;
			} else if (state) {
				entry->state = HIDDEN_OFF_SCREEN;
			}
			if (entry->state == HIDDEN_OFF_SCREEN && !IsInOriginalWindow(building, minX + extra, minZ + extra)) {
				continue;
			}
		}
		count++;
	}

	/* The original test, with its limit on the distance. */
	for (i = 0; i < count; i++) {
		entry = &hiddenBuildings.buildings[i];
		building = &buildingInstances[entry->index];
		if (!func_801184F4_1274A4(building) && !IsBuildingInCone(building, 4500 + extra * 2)) {
			continue;
		}
		if (entry->state == HIDDEN_OFF_SCREEN) {
			KeepHiddenBuildingActive(building);
			continue;
		}
		hiddenBuildings.drawn[entry->index >> 5] |= 1U << (entry->index & 31);
		if (entry->state == HIDDEN_PLACED && entry->nearest >= 1.0f) {
			hiddenBuildings.byNearest[placed++] = i;
		}
	}

	/* Sort them, and their solid boxes, from near to far. */
	for (i = 0; i < placed; i++) {
		index = hiddenBuildings.byNearest[i];
		entry = &hiddenBuildings.buildings[index];
		for (j = i; j > 0 && hiddenBuildings.buildings[hiddenBuildings.byNearest[j - 1]].nearest > entry->nearest; j--) {
			hiddenBuildings.byNearest[j] = hiddenBuildings.byNearest[j - 1];
		}
		hiddenBuildings.byNearest[j] = index;

		building = &buildingInstances[entry->index];
		solid = &hiddenBuildings.solids[solids];
		if (!PlaceSolid(&view, building, GetBuildingBounds(building->buildingType), solid)) {
			continue;
		}
		for (j = solids; j > 0 && hiddenBuildings.solids[hiddenBuildings.byFarthest[j - 1]].farthest > solid->farthest; j--) {
			hiddenBuildings.byFarthest[j] = hiddenBuildings.byFarthest[j - 1];
		}
		hiddenBuildings.byFarthest[j] = solids++;
	}
	if (solids == 0) {
		return;
	}

	for (i = 0; i < HIDDEN_COLUMNS; i++) {
		hiddenBuildings.skyline[i] = HIDDEN_LOWEST;
	}
	for (i = 0, j = 0; i < placed; i++) {
		entry = &hiddenBuildings.buildings[hiddenBuildings.byNearest[i]];
		/* Only solids that are wholly nearer than the building can hide it. */
		while (j < solids && hiddenBuildings.solids[hiddenBuildings.byFarthest[j]].farthest <= entry->nearest) {
			RaiseSkyline(&hiddenBuildings.solids[hiddenBuildings.byFarthest[j++]], view.width);
		}
		building = &buildingInstances[entry->index];
		if (j == 0 || !IsBelowSkyline(entry, view.width) || !CanBeHidden(building, near1, near2, near3)) {
			continue;
		}
		hiddenBuildings.drawn[entry->index >> 5] &= ~(1U << (entry->index & 31));
		if (IsInOriginalWindow(building, minX + extra, minZ + extra)) {
			KeepHiddenBuildingActive(building);
		}
	}
}

/* ---- Sky behind the terrain ----
 *
 * The terrain has no holes, so a line of sight that starts above it and is below it at the edge of the terrain window
 * goes through it on the way. Everything on the screen below the edge of the window is terrain, and the sky does not
 * have to be drawn there. */

#define SKY_NEAR_PLANE (15 * 4 * 1.1f) /* SetupCameraMatrices' near plane, with a margin */

/* The height of a map corner's terrain, no higher than the waves under water move it. */
static s32 GetLowestTerrainHeight(s32 x, s32 z) {
	s32 height = (D_8014F8A0[z][x] & 63) * 32;

	if (height < waterLevel - 70) {
		height -= (waterLevel - height - 70) / 10 + 1;
	}
	return height;
}

/* Whether the terrain is as the map has it and has no holes as seen from the camera. */
static s32 GetViewOfWholeTerrain(HiddenView *view) {
	s32 width = sTerrainPatchSize - 1;
	s32 eyeX, eyeZ, x, z, height, highest;

	if (terrainDistanceMultiplier < 2 || width != RETAIL_TERRAIN_RING_SIZE * terrainDistanceMultiplier ||
		(gameplayMode != GAMEPLAY_MODE_NORMAL && gameplayMode != GAMEPLAY_MODE_PAUSE_MENU &&
		 gameplayMode != GAMEPLAY_MODE_DIALOGUE) ||
		D_80157F68 > 0 || D_8004DC60 != 0 || D_801493CC != 0 || D_8015273E != 0 || D_8014F838 != 0 ||
		!GetHiddenView(view)) {
		return FALSE;
	}
	/* The eye has to be over the window, and too high for the near clipping plane to cut the terrain open. */
	eyeX = (((s32)view->eyeX + 0x8000) >> 8) - D_80151DD8.mapPosX;
	eyeZ = (((s32)view->eyeZ + 0x8000) >> 8) - D_80151DD8.mapPosY;
	if (eyeX < 2 || eyeZ < 2 || eyeX > width - 3 || eyeZ > width - 3) {
		return FALSE;
	}
	highest = 0;
	for (z = eyeZ - 1; z <= eyeZ + 2; z++) {
		for (x = eyeX - 1; x <= eyeX + 2; x++) {
			height = (D_8014F8A0[D_80151DD8.mapPosY + z][D_80151DD8.mapPosX + x] & 63) * 32;
			if (height > highest) {
				highest = height;
			}
		}
	}
	return view->eyeY - highest >=
		SKY_NEAR_PLANE * (view->pitchCos * view->screenY / HIDDEN_SCREEN_MARGIN - view->pitchSin);
}

/* The row of the screen that the sky has to be drawn down to. */
s32 GetSkyBottom(void) {
	HiddenView view;
	s32 mapX = D_80151DD8.mapPosX;
	s32 mapZ = D_80151DD8.mapPosY;
	s32 width = sTerrainPatchSize - 1;
	s32 x, z, i, edge;
	f32 forward, right, forwardStep, rightStep, height, halfHeight, rise, row;
	f32 lowest, lowestForward; /* the height below the eye and the distance of the lowest point so far */

	if (!GetViewOfWholeTerrain(&view)) {
		return screenHeight;
	}
	halfHeight = view.screenY / HIDDEN_SCREEN_MARGIN;
	lowest = 0.0f;
	lowestForward = 0.0f;
	for (edge = 0; edge < 4; edge++) {
		/* Along x at both ends of z, then the other way around. */
		x = (edge == 3) ? width : 0;
		z = (edge == 1) ? width : 0;
		height = (mapX + x - 128) * 256 - view.eyeX;
		right = (mapZ + z - 128) * 256 - view.eyeZ;
		forward = height * view.forwardX + right * view.forwardZ;
		right = right * view.forwardX - height * view.forwardZ;
		if (edge < 2) {
			forwardStep = view.forwardX * 256.0f;
			rightStep = view.forwardZ * -256.0f;
		} else {
			forwardStep = view.forwardZ * 256.0f;
			rightStep = view.forwardX * 256.0f;
		}
		for (i = 0; i <= width; i++, forward += forwardStep, right += rightStep) {
			/* With a margin that takes in the first corner beyond each side of the screen. */
			if (forward <= -512.0f || ((right < 0.0f) ? -right : right) > forward * view.width + 512.0f) {
				continue;
			}
			if (forward < 512.0f) {
				return screenHeight;
			}
			height = GetLowestTerrainHeight(mapX + ((edge < 2) ? i : x), mapZ + ((edge < 2) ? z : i)) - view.eyeY;
			if (lowestForward == 0.0f || height * lowestForward < lowest * forward) {
				lowest = height;
				lowestForward = forward;
			}
		}
	}
	if (lowestForward == 0.0f) {
		return screenHeight;
	}
	rise = lowest / lowestForward;
	height = view.pitchCos + rise * view.pitchSin;
	if (height < 0.01f) {
		return screenHeight;
	}
	row = (screenHeight / 2) * (1.0f - (rise * view.pitchCos - view.pitchSin) / (height * halfHeight));
	if (row < 0.0f) {
		row = 0.0f; /* Two rows are left, because drawing the sky also selects the color image. */
	}
	return (row > screenHeight - 2) ? screenHeight : (s32)row + 2;
}

/* ---- Terrain behind hills ----
 *
 * The corners of the map around the eye form square rings, and the terrain has a line of edges along each. Going
 * outwards, those lines give a skyline like the one for buildings above. A piece of terrain that starts at a ring and
 * is below the skyline of the rings up to there cannot be seen.
 *
 * Columns are counted from the middle of the screen, and distances to the right are scaled to them. */

#define SKYLINE_COLUMNS 32
#define SKYLINE_MIDDLE (SKYLINE_COLUMNS / 2)
#define SKYLINE_FIRST_RING 3 /* nearer and further ones hide little more */
#define SKYLINE_LAST_RING 12
#define SKYLINE_NEAREST 256.0f
#define QUARTER_TILES 2 /* the size of a quarter of a block */
#define QUARTERS_PER_ROW 32

/* The view of this frame's FindHiddenTerrain, and the skyline up to each ring. */
static struct {
	s32 isValid;
	s32 eyeTileX, eyeTileZ;
	f32 eyeX, eyeY, eyeZ;
	f32 forwardX, forwardZ, rightX, rightZ;
	f32 columnsPerUnit;
	f32 skylines[SKYLINE_LAST_RING + 1][SKYLINE_COLUMNS];
} terrainView;

/* Add the ring that is this many tiles from the tile that the eye is over. */
static void RaiseTerrainSkyline(s32 distance) {
	f32 margin = 512.0f * terrainView.columnsPerUnit;
	f32 begin = SKYLINE_COLUMNS, end = 0.0f; /* the columns that the ring passes */
	f32 forward, right, forwardStep, rightStep, fromX, fromZ, inverse, limit;
	f32 column, slope, lastColumn, lastSlope, from, to, fromSlope, toSlope, step, next;
	f32 ring[SKYLINE_COLUMNS];
	s32 side, i, x, z, first, last, isInside, height;
	const s16 *map;
	s32 mapStep;

	for (i = 0; i < SKYLINE_COLUMNS; i += 4) {
		ring[i] = ring[i + 1] = ring[i + 2] = ring[i + 3] = -HIDDEN_LOWEST;
	}
	for (side = 0; side < 4; side++) {
		/* The sides are at the far and near ends of x and z, as seen from the eye's tile. */
		x = terrainView.eyeTileX - distance + 1;
		z = terrainView.eyeTileZ - distance + 1;
		if (side & 1) {
			if (side == 1) {
				z = terrainView.eyeTileZ + distance;
			}
			forwardStep = terrainView.forwardX * 256.0f;
			rightStep = terrainView.rightX * 256.0f;
			mapStep = 1;
		} else {
			if (side == 0) {
				x = terrainView.eyeTileX + distance;
			}
			forwardStep = terrainView.forwardZ * 256.0f;
			rightStep = terrainView.rightZ * 256.0f;
			mapStep = 256;
		}
		map = &D_8014F8A0[z][x];
		fromX = (x - 128) * 256 - terrainView.eyeX;
		fromZ = (z - 128) * 256 - terrainView.eyeZ;
		forward = fromX * terrainView.forwardX + fromZ * terrainView.forwardZ;
		right = fromX * terrainView.rightX + fromZ * terrainView.rightZ;
		isInside = FALSE;
		for (i = 2 * distance; i > 0; i--, map += mapStep, forward += forwardStep, right += rightStep) {
			limit = forward * SKYLINE_MIDDLE + margin;
			if (forward < SKYLINE_NEAREST || right > limit || right < -limit) {
				if (isInside) {
					break;
				}
				continue;
			}
			inverse = 1.0f / forward;
			column = right * inverse + SKYLINE_MIDDLE;
			height = (*map & 63) * 32;
			if (height < waterLevel - 70) {
				height -= (waterLevel - height - 70) / 10 + 1; /* the waves (GetLowestTerrainHeight) */
			}
			slope = (height - terrainView.eyeY) * inverse;
			if (isInside) {
				if (lastColumn < column) {
					from = lastColumn;
					fromSlope = lastSlope;
					to = column;
					toSlope = slope;
				} else {
					from = column;
					fromSlope = slope;
					to = lastColumn;
					toSlope = lastSlope;
				}
				if (to > 0.0f && from < SKYLINE_COLUMNS) {
					if (from < begin) {
						begin = from;
					}
					if (to > end) {
						end = to;
					}
					first = (from < 0.0f) ? 0 : (s32)from;
					last = (to >= SKYLINE_COLUMNS) ? SKYLINE_COLUMNS - 1 : (s32)to;
					/* Each column gets the lowest point of the edges that cross it. */
					if (first != last) {
						step = (toSlope - fromSlope) / (to - from);
						next = fromSlope + ((f32)(first + 1) - from) * step;
						do {
							if (next < fromSlope) {
								fromSlope = next;
							}
							if (ring[first] > fromSlope) {
								ring[first] = fromSlope;
							}
							fromSlope = next;
							next += step;
							first++;
						} while (first != last);
					}
					if (toSlope < fromSlope) {
						fromSlope = toSlope;
					}
					if (ring[last] > fromSlope) {
						ring[last] = fromSlope;
					}
				}
			}
			isInside = TRUE;
			lastColumn = column;
			lastSlope = slope;
		}
	}
	for (i = 0; i < SKYLINE_COLUMNS; i++) {
		terrainView.skylines[distance][i] = terrainView.skylines[distance - 1][i];
	}
	/* Leave out the columns it starts and ends in. */
	first = (begin <= 0.0f) ? 0 : (s32)begin + 1;
	last = (end >= SKYLINE_COLUMNS) ? SKYLINE_COLUMNS : (s32)end;
	for (; first < last; first++) {
		if (terrainView.skylines[distance][first] < ring[first]) {
			terrainView.skylines[distance][first] = ring[first];
		}
	}
}

/* Find the quarters of the visible blocks of terrain that cannot be seen, because they are below the skyline or beside
 * the screen. A block's bits 0 to 3 are its quarters, in x and then z. The blocks start at firstX and firstZ, in blocks
 * of the map. */
void FindHiddenTerrain(u8 visible[TERRAIN_MAX_BLOCKS][TERRAIN_MAX_BLOCKS], u8 hidden[TERRAIN_MAX_BLOCKS][TERRAIN_MAX_BLOCKS],
					   s32 firstX, s32 firstZ, s32 columns, s32 rows) {
	HiddenView camera;
	s16 firstOfRing[SKYLINE_LAST_RING + 2]; /* the first quarter that starts at each ring, or 0 */
	s16 nextOfRing[TERRAIN_MAX_BLOCKS * 2 * QUARTERS_PER_ROW];
	s32 distances[2][QUARTERS_PER_ROW];
	/* How far forward and right the nearest corner of a quarter is: the sums of what x and z add. */
	f32 forwardOfX[QUARTERS_PER_ROW], rightOfX[QUARTERS_PER_ROW], forwardOfZ[QUARTERS_PER_ROW], rightOfZ[QUARTERS_PER_ROW];
	s32 eyeX, eyeZ, x, z, distance, quarter, ring, i, last, limit;
	f32 forward, right, left, near, far, extent, rightExtent, scale, lowest;
	const f32 *skyline;
	const s16 *map;

	terrainView.isValid = FALSE;
	bzero(hidden, TERRAIN_MAX_BLOCKS * TERRAIN_MAX_BLOCKS);
	if (!GetViewOfWholeTerrain(&camera) || firstX + columns > 63 || firstZ + rows > 63) {
		return;
	}
	eyeX = ((s32)camera.eyeX + 0x8000) >> 8;
	eyeZ = ((s32)camera.eyeZ + 0x8000) >> 8;
	/* The rings have to be in the terrain window, where they are drawn. */
	last = sTerrainPatchSize - 1 - SKYLINE_LAST_RING;
	if (eyeX - D_80151DD8.mapPosX < SKYLINE_LAST_RING || eyeX - D_80151DD8.mapPosX >= last ||
		eyeZ - D_80151DD8.mapPosY < SKYLINE_LAST_RING || eyeZ - D_80151DD8.mapPosY >= last) {
		return;
	}

	terrainView.isValid = TRUE;
	terrainView.eyeTileX = eyeX;
	terrainView.eyeTileZ = eyeZ;
	terrainView.columnsPerUnit = scale = SKYLINE_MIDDLE / camera.width;
	terrainView.eyeX = camera.eyeX;
	terrainView.eyeY = camera.eyeY;
	terrainView.eyeZ = camera.eyeZ;
	terrainView.forwardX = camera.forwardX;
	terrainView.forwardZ = camera.forwardZ;
	terrainView.rightX = -camera.forwardZ * scale;
	terrainView.rightZ = camera.forwardX * scale;
	for (i = 0; i < SKYLINE_COLUMNS; i++) {
		terrainView.skylines[SKYLINE_FIRST_RING - 1][i] = HIDDEN_LOWEST;
	}
	/* A quarter reaches this far from its center, forward and back, and to both sides. */
	extent = ((terrainView.forwardX < 0.0f ? -terrainView.forwardX : terrainView.forwardX) +
		(terrainView.forwardZ < 0.0f ? -terrainView.forwardZ : terrainView.forwardZ)) * (QUARTER_TILES * 128.0f);
	rightExtent = extent * scale;

	firstX *= 4;
	firstZ *= 4;
	for (i = 0; i < columns * 2; i++) {
		distance = firstX + i * QUARTER_TILES - eyeX;
		distances[0][i] = (distance > 0) ? distance : 1 - QUARTER_TILES - distance;
		left = (firstX + i * QUARTER_TILES + QUARTER_TILES / 2 - 128) * 256 - terrainView.eyeX;
		forwardOfX[i] = left * terrainView.forwardX - extent;
		rightOfX[i] = left * terrainView.rightX - rightExtent;
	}
	for (i = 0; i < rows * 2; i++) {
		distance = firstZ + i * QUARTER_TILES - eyeZ;
		distances[1][i] = (distance > 0) ? distance : 1 - QUARTER_TILES - distance;
		left = (firstZ + i * QUARTER_TILES + QUARTER_TILES / 2 - 128) * 256 - terrainView.eyeZ;
		forwardOfZ[i] = left * terrainView.forwardZ;
		rightOfZ[i] = left * terrainView.rightZ;
	}
	extent *= 2.0f;
	rightExtent *= 2.0f;

	/* Sort the quarters by the ring that they start at. */
	bzero(firstOfRing, sizeof(firstOfRing));
	for (z = 0; z < rows; z++) {
		for (x = 0; x < columns; x++) {
			if (!visible[z][x]) {
				continue;
			}
			for (i = 0; i < 4; i++) {
				distance = distances[0][x * 2 + (i & 1)];
				ring = distances[1][z * 2 + (i >> 1)];
				if (ring < distance) {
					ring = distance;
				}
				if (ring > SKYLINE_LAST_RING) {
					ring = SKYLINE_LAST_RING + 1; /* keeps those that share a skyline in the map's order */
				}
				if (ring >= SKYLINE_FIRST_RING) {
					quarter = (z * 2 + (i >> 1)) * QUARTERS_PER_ROW + x * 2 + (i & 1) + 1;
					nextOfRing[quarter] = firstOfRing[ring];
					firstOfRing[ring] = quarter;
				}
			}
		}
	}

	for (ring = SKYLINE_FIRST_RING; ring <= SKYLINE_LAST_RING + 1; ring++) {
		if (ring <= SKYLINE_LAST_RING) {
			RaiseTerrainSkyline(ring);
			skyline = terrainView.skylines[ring];
		}
		for (quarter = firstOfRing[ring]; quarter != 0; quarter = nextOfRing[quarter]) {
			x = (quarter - 1) & (QUARTERS_PER_ROW - 1);
			z = (u32)(quarter - 1) / QUARTERS_PER_ROW;
			forward = forwardOfX[x] + forwardOfZ[z];
			if (forward < SKYLINE_NEAREST) {
				continue;
			}
			near = 1.0f / forward;
			left = rightOfX[x] + rightOfZ[z];
			right = left + rightExtent;
			far = 1.0f / (forward + extent);
			left = left * ((left < 0.0f) ? near : far) + SKYLINE_MIDDLE;
			right = right * ((right > 0.0f) ? near : far) + SKYLINE_MIDDLE;
			if (right > 0.0f && left < SKYLINE_COLUMNS) {
				i = (left <= 0.0f) ? 0 : (s32)left;
				last = (right >= SKYLINE_COLUMNS) ? SKYLINE_COLUMNS - 1 : (s32)right;
				lowest = skyline[i];
				while (++i <= last) {
					if (skyline[i] < lowest) {
						lowest = skyline[i];
					}
				}
				/* How high it may reach at the end where the skyline is lower. */
				lowest = lowest * ((lowest > 0.0f) ? forward : forward + extent) + terrainView.eyeY;
				if (lowest <= 0.0f) {
					continue;
				}
				limit = (s32)lowest - 1;
				if (limit < waterLevel - 69) {
					limit -= (waterLevel - 70 - limit) / 9 + 2; /* the waves (GetLowestTerrainHeight) */
				}
				limit >>= 5;
				map = &D_8014F8A0[firstZ + z * QUARTER_TILES][firstX + x * QUARTER_TILES];
				if ((map[0] & 63) > limit || (map[2] & 63) > limit || (map[2 * 256] & 63) > limit ||
					(map[2 * 256 + 2] & 63) > limit || (map[256 + 1] & 63) > limit || (map[1] & 63) > limit ||
					(map[256] & 63) > limit || (map[256 + 2] & 63) > limit || (map[2 * 256 + 1] & 63) > limit) {
					continue;
				}
			}
			hidden[z >> 1][x >> 1] |= 1 << ((z & 1) * 2 + (x & 1));
		}
	}
}

/* Whether a square of the map, everything in it below a height, is behind terrain or beside the screen. Only for frames
 * that FindHiddenTerrain has been called for. x and z are its center. */
s32 IsSquareBehindTerrain(s32 x, s32 z, s32 halfSize, s32 top) {
	f32 forward, right, left, near, far, extent, back, lowest;
	const f32 *skyline;
	s32 distance, i, last;

	if (!terrainView.isValid) {
		return FALSE;
	}
	/* The last ring that is wholly nearer. */
	distance = ((x - halfSize + 0x8000) >> 8) - terrainView.eyeTileX;
	i = terrainView.eyeTileX - ((x + halfSize + 0x8000) >> 8);
	if (i > distance) {
		distance = i;
	}
	i = ((z - halfSize + 0x8000) >> 8) - terrainView.eyeTileZ;
	if (i > distance) {
		distance = i;
	}
	i = terrainView.eyeTileZ - ((z + halfSize + 0x8000) >> 8);
	if (i > distance) {
		distance = i;
	}
	if (distance < SKYLINE_FIRST_RING) {
		return FALSE;
	}
	skyline = terrainView.skylines[(distance > SKYLINE_LAST_RING) ? SKYLINE_LAST_RING : distance];

	left = x - terrainView.eyeX;
	right = z - terrainView.eyeZ;
	forward = left * terrainView.forwardX + right * terrainView.forwardZ;
	right = left * terrainView.rightX + right * terrainView.rightZ;
	extent = ((terrainView.forwardX < 0.0f ? -terrainView.forwardX : terrainView.forwardX) +
		(terrainView.forwardZ < 0.0f ? -terrainView.forwardZ : terrainView.forwardZ)) * halfSize;
	back = forward + extent;
	forward -= extent;
	if (forward < SKYLINE_NEAREST) {
		return FALSE;
	}
	near = 1.0f / forward;
	far = 1.0f / back;
	extent *= terrainView.columnsPerUnit;
	left = right - extent;
	right += extent;
	left = left * ((left < 0.0f) ? near : far) + SKYLINE_MIDDLE;
	right = right * ((right > 0.0f) ? near : far) + SKYLINE_MIDDLE;
	if (right <= 0.0f || left >= SKYLINE_COLUMNS) {
		return TRUE;
	}
	i = (left <= 0.0f) ? 0 : (s32)left;
	last = (right >= SKYLINE_COLUMNS) ? SKYLINE_COLUMNS - 1 : (s32)right;
	lowest = skyline[i];
	while (++i <= last) {
		if (skyline[i] < lowest) {
			lowest = skyline[i];
		}
	}
	return lowest * ((lowest > 0.0f) ? forward : back) + terrainView.eyeY > top;
}

#define TERRAIN_VIEW_COLUMNS 64
#define TERRAIN_ARENA_WIDTH (RETAIL_TERRAIN_RING_SIZE * 2)
/* How far the eye must be above a triangle's plane for it to count as facing the camera, in heights
 * (32 world units) with 8 fraction bits. */
#define TERRAIN_FACING_MARGIN 64
#define G_RM_OPA_SURF_Z_WRITE2 ((G_RM_ZB_OPA_SURF2) & ~Z_CMP)

/* DrawUnhiddenArenaTerrain's view. Positions are in tiles of its window. */
typedef struct ArenaView {
	f32 eyeX, eyeZ, aheadX, aheadZ;
	s32 eyeTileX, eyeTileZ;
} ArenaView;

/* The column of the view for the direction from the eye to a tile corner. Behind the eye, -1 on the
 * left and TERRAIN_VIEW_COLUMNS on the right. */
static s32 GetArenaViewColumn(const ArenaView *view, s32 cornerX, s32 cornerZ) {
	f32 x = cornerX - view->eyeX;
	f32 z = cornerZ - view->eyeZ;
	f32 depth = x * view->aheadX + z * view->aheadZ;
	f32 side = z * view->aheadX - x * view->aheadZ;

	if (depth <= 0.0f) {
		return (side < 0.0f) ? -1 : TERRAIN_VIEW_COLUMNS;
	}
	if (side >= depth) {
		return TERRAIN_VIEW_COLUMNS - 1;
	}
	if (side <= -depth) {
		return 0;
	}
	return side / depth * (TERRAIN_VIEW_COLUMNS / 2 - 1) + TERRAIN_VIEW_COLUMNS / 2;
}

/* The first and last columns of the view that a tile covers. */
static void GetArenaTileColumns(const ArenaView *view, s32 x, s32 z, s32 *first, s32 *last) {
	s32 stepX = x - view->eyeTileX;
	s32 stepZ = z - view->eyeTileZ;
	s32 a, b, swap;

	*first = 0;
	*last = TERRAIN_VIEW_COLUMNS - 1;
	if (stepX == 0 && stepZ == 0) {
		return;
	}
	/* The two corners at the edges of the tile as seen from the eye. */
	if (stepX == 0) {
		z += (stepZ < 0);
		a = GetArenaViewColumn(view, x, z);
		b = GetArenaViewColumn(view, x + 1, z);
	} else if (stepZ == 0) {
		x += (stepX < 0);
		a = GetArenaViewColumn(view, x, z);
		b = GetArenaViewColumn(view, x, z + 1);
	} else if ((stepX ^ stepZ) >= 0) {
		a = GetArenaViewColumn(view, x + 1, z);
		b = GetArenaViewColumn(view, x, z + 1);
	} else {
		a = GetArenaViewColumn(view, x, z);
		b = GetArenaViewColumn(view, x + 1, z + 1);
	}
	if (a > b) {
		swap = a;
		a = b;
		b = swap;
	}
	if (a >= 0 && b < TERRAIN_VIEW_COLUMNS) {
		*first = a;
		*last = b;
	} else if (a >= TERRAIN_VIEW_COLUMNS / 2 && a < TERRAIN_VIEW_COLUMNS) {
		*first = a; /* reaches behind the eye on the right */
	} else if (b >= 0 && b < TERRAIN_VIEW_COLUMNS / 2) {
		*last = b; /* reaches behind the eye on the left */
	}
}

/* In a boss arena, draw the terrain that no other terrain can hide without comparing depths, and
 * leave the rest in the queue. Reading the depth buffer is about a third of the RDP's time for the
 * terrain, and most of an arena is a bowl that faces the camera.
 *
 * A line from the eye that reaches the front of a triangle after going through other terrain must
 * have come up through the back of one in between. Every tile it crosses is one more step away from
 * the eye's tile, in x or in z. So a tile that faces the camera is hidden by nothing if no column of
 * the view that it covers has a tile fewer steps away with a triangle that faces away. */
void DrawUnhiddenArenaTerrain(TerrainDrawQueue *queue, Vtx *vertices) {
	TerrainDrawQueue unhidden;
	TerrainTextureBatch *from, *to, *list, rest;
	TerrainDrawTile *tile;
	ArenaView view;
	u8 begins[TERRAIN_ARENA_WIDTH], ends[TERRAIN_ARENA_WIDTH];
	u8 nearestSlope[TERRAIN_VIEW_COLUMNS];
	/* A bit per vertex number: tiles that face the camera, less those that may be hidden, and tiles
	 * that do not face it. */
	u32 isUnhidden[((TERRAIN_ARENA_WIDTH + 1) * (TERRAIN_ARENA_WIDTH + 1) + 31) / 32];
	u32 isSlope[((TERRAIN_ARENA_WIDTH + 1) * (TERRAIN_ARENA_WIDTH + 1) + 31) / 32];
	u32 hiddenBlocks;
	const u32 *set;
	const u16 *heights, *below;
	f32 low, high, bound, a, b;
	s32 eyeHeight, x, z, u, w, h00, h10, h01, h11, i, first, last, column, index, next, vertex, steps;
	s32 fewestSteps = 255;
	s32 patchSize = sTerrainPatchSize;
	s32 end, near, reach;

	/* The columns span 45 degrees to each side, so the view must not be wider than that. The heights
	 * move while D_8014F838 is set, and GenerateTerrainVertexRing moves the vertices on the other
	 * side of the water's surface, which is under the arenas. */
	if (D_80052ACA != GAME_PHASE_BOSS || terrainDistanceMultiplier != 2 || cullDisabled != 0 ||
		D_80149404 > 58 || D_8014F838 != 0 || D_801493CC != 0 || waterLevel > 70) {
		return;
	}
	/* The eye SetupCameraMatrices gave to guLookAt. */
	view.eyeX = (viewEyeQuarterUnits * 4.0f + 32768.0f) * (1.0f / 256.0f) - D_80151DD8.mapPosX;
	view.eyeZ = (D_8016019C * 4.0f + 32768.0f) * (1.0f / 256.0f) - D_80151DD8.mapPosY;
	eyeHeight = (s32)(D_80160198 * 32.0f) - D_8015273E * 32 - TERRAIN_FACING_MARGIN;
	view.eyeTileX = (view.eyeX < 0.0f) ? -1 : (s32)view.eyeX;
	view.eyeTileZ = (view.eyeZ < 0.0f) ? -1 : (s32)view.eyeZ;
	if ((u32)view.eyeTileX >= patchSize - 1 || (u32)view.eyeTileZ >= patchSize - 1) {
		return;
	}
	view.aheadX = coss(0x4000 - cameraViewYaw) * (1.0f / 32768.0f);
	view.aheadZ = sins(0x4000 - cameraViewYaw) * (1.0f / 32768.0f);
	bzero(isUnhidden, sizeof(isUnhidden));
	bzero(isSlope, sizeof(isSlope));

	/* Find the tiles that face the camera, and the fewest steps to one that does not. */
	for (z = 0; z < patchSize - 1; z++) {
		/* Skip tiles outside the columns: they are out of sight, and nothing in sight is behind them.
		 * With a tile to spare, those are the ones whose middles are left of one 45 degree line, or
		 * right of the other. */
		low = 0.0f;
		high = patchSize - 2;
		for (i = 0; i < 2; i++) {
			a = (i == 0) ? view.aheadX + view.aheadZ : view.aheadX - view.aheadZ;
			b = (i == 0) ? view.aheadZ - view.aheadX : view.aheadX + view.aheadZ;
			b = -1.5f - (z + 0.5f - view.eyeZ) * b;
			if (a > 0.01f) {
				bound = b / a + view.eyeX - 0.5f;
				if (bound > low) {
					low = bound;
				}
			} else if (a < -0.01f) {
				bound = b / a + view.eyeX - 0.5f;
				if (bound < high) {
					high = bound;
				}
			}
		}
		begins[z] = x = low;
		ends[z] = (high < low) ? x : (s32)high + 1;

		/* The rim hides these 4x4 blocks, which are not in the queue. They are below its lowest point,
		 * and a line of sight out of the arena is above that, so they hide nothing either. */
		hiddenBlocks = 0;
		i = (D_80151DD8.mapPosY + z - arenaMap.z) >> 2;
		if (arenaMap.marked && (u32)i < ARENA_MAP_SIZE / 4) {
			hiddenBlocks = arenaMap.hidden[i];
		}
		w = (s32)(view.eyeZ * 256.0f) - z * 256;
		while (x < ends[z]) {
			i = (D_80151DD8.mapPosX + x - arenaMap.x) >> 2;
			end = MIN(x + 4 - ((D_80151DD8.mapPosX + x) & 3), ends[z]);
			if ((u32)i < ARENA_MAP_SIZE / 4 && (hiddenBlocks & (1U << i))) {
				x = end;
				continue;
			}
			heights = (const u16 *)&D_8014F8A0[D_80151DD8.mapPosY + z][D_80151DD8.mapPosX + x];
			below = heights + 256;
			h10 = *heights & 63;
			h11 = *below & 63;
			u = (s32)(view.eyeX * 256.0f) - x * 256;
			vertex = z * patchSize + x;
			for (; x < end; x++, vertex++, u -= 256) {
				h00 = h10;
				h01 = h11;
				h10 = *++heights & 63;
				h11 = *++below & 63;
				if ((h00 == h10 && h00 == h01 && h00 == h11) ? eyeHeight > h00 << 8 :
					(eyeHeight > (h00 << 8) + (h10 - h00) * u + (h01 - h00) * w &&
					eyeHeight > (h11 << 8) + (h01 - h11) * (256 - u) + (h10 - h11) * (256 - w))) {
					isUnhidden[vertex >> 5] |= 1U << (vertex & 31);
				} else {
					isSlope[vertex >> 5] |= 1U << (vertex & 31);
					steps = ABS(x - view.eyeTileX) + ABS(z - view.eyeTileZ);
					if (steps < fewestSteps) {
						fewestSteps = steps;
					}
				}
			}
		}
	}

	/* Only tiles farther than that can be hidden: compare them column by column. */
	for (column = 0; column < TERRAIN_VIEW_COLUMNS; column++) {
		nearestSlope[column] = 255;
	}
	for (i = 0; i < 2 && fewestSteps != 255; i++) {
		set = (i == 0) ? isSlope : isUnhidden;
		for (z = 0; z < patchSize - 1; z++) {
			/* Tiles nearer than that are in the middle of the row. */
			reach = fewestSteps - ABS(z - view.eyeTileZ);
			near = view.eyeTileX - reach;
			for (x = begins[z]; x < ends[z]; x++) {
				if (x > near && x < view.eyeTileX + reach) {
					x = view.eyeTileX + reach - 1;
					continue;
				}
				vertex = z * patchSize + x;
				if (!(set[vertex >> 5] & (1U << (vertex & 31)))) {
					continue;
				}
				steps = ABS(x - view.eyeTileX) + ABS(z - view.eyeTileZ);
				GetArenaTileColumns(&view, x, z, &first, &last);
				for (column = first; column <= last; column++) {
					if (steps > nearestSlope[column]) {
						if (i == 1) {
							isUnhidden[vertex >> 5] &= ~(1U << (vertex & 31));
							break;
						}
					} else if (i == 0) {
						nearestSlope[column] = steps;
					}
				}
			}
		}
	}

	/* Tiles outside the columns stay in the queue. */
	unhidden = *queue;
	from = &queue->batches[0][0];
	to = &unhidden.batches[0][0];
	for (i = 0; i < TERRAIN_PALETTE_COUNT * TERRAIN_TEXTURES_PER_PALETTE; i++, from++, to++) {
		index = from->first;
		if (index == 0) {
			continue;
		}
		to->first = rest.first = 0;
		do {
			tile = &queue->tiles[index];
			next = tile->next;
			vertex = tile->vertex;
			tile->next = 0;
			list = (isUnhidden[vertex >> 5] & (1U << (vertex & 31))) ? to : &rest;
			if (list->first) {
				queue->tiles[list->last].next = index;
			} else {
				list->first = index;
			}
			list->last = index;
			index = next;
		} while (index);
		from->first = rest.first;
		from->last = rest.last;
	}
	gDPPipeSync(displayListCursor++);
	gDPSetRenderMode(displayListCursor++, G_RM_FOG_SHADE_A, G_RM_OPA_SURF_Z_WRITE2);
	DrawTerrainTextureBatches(&unhidden, vertices);
	gDPPipeSync(displayListCursor++);
	gDPSetRenderMode(displayListCursor++, G_RM_FOG_SHADE_A, G_RM_ZB_OPA_SURF2);
}

/*
 * Measure both settings over the same outdoor frames. Change only one per window so the next measurement
 * reflects that step. Each setting backs off independently if a raise has to be undone soon afterwards.
 */
#define ADAPTIVE_WINDOW_FRAMES 12
#define ADAPTIVE_SETTLE_FRAMES 4
#define ADAPTIVE_RAISE_WAIT 60
#define ADAPTIVE_MAX_WAIT_DOUBLINGS 3
#define ADAPTIVE_FAILED_RAISE_FRAMES 200
#define DISTANCE_RAISE_ROOM ((s32)OS_USEC_TO_CYCLES(7000))
#define WIDTH_CPU_ROOM ((s32)OS_USEC_TO_CYCLES(3000))

typedef struct AdaptiveRecovery {
	s32 framesSinceChange;
	s32 raisedLast;
	s32 waitDoublings;
} AdaptiveRecovery;

static s32 CanRaiseSetting(AdaptiveRecovery *recovery) {
	return recovery->framesSinceChange >= (ADAPTIVE_RAISE_WAIT << recovery->waitDoublings);
}

static void StepAdaptiveSetting(AdaptiveRecovery *recovery, s32 *setting, s32 step) {
	if (step < 0) {
		if (!recovery->raisedLast || recovery->framesSinceChange >= ADAPTIVE_FAILED_RAISE_FRAMES) {
			recovery->waitDoublings = 0;
		} else if (recovery->waitDoublings < ADAPTIVE_MAX_WAIT_DOUBLINGS) {
			recovery->waitDoublings++;
		}
	}
	recovery->raisedLast = step > 0;
	recovery->framesSinceChange = 0;
	*setting += step;
}

void UpdateAdaptiveDisplaySettings(void) {
	static AdaptiveRecovery distance, width;
	static u32 lastFrameStart, windowGpuTicks;
	static s32 settleFrames, frames;
	static s32 totalTime, cpuTime;
	u32 now = osGetCount();
	u32 frameTime = now - lastFrameStart;
	s32 cap = ((osTvType == OS_TV_PAL) ? OS_USEC_TO_CYCLES(20000) : OS_USEC_TO_CYCLES(16683)) * OUTDOOR_FRAME_INTERVAL;
	s32 graphicsTime;
	s32 adaptiveDistance = GetTerrainDistanceSetting() == TERRAIN_DISTANCE_ADAPTIVE;
	s32 adaptiveWidth = GetHiresSetting() == RESOLUTION_ADAPTIVE;

	lastFrameStart = now;
	if (!adaptiveDistance) {
		distance.framesSinceChange = distance.raisedLast = distance.waitDoublings = 0;
	}
	if (!adaptiveWidth) {
		width.framesSinceChange = width.raisedLast = width.waitDoublings = 0;
	}
	if ((!adaptiveDistance && !adaptiveWidth) || gameplayMode != GAMEPLAY_MODE_NORMAL) {
		settleFrames = ADAPTIVE_SETTLE_FRAMES;
	} else if (settleFrames > 0) {
		settleFrames--;
	} else {
		frames++;
		cpuTime += cpuFramePrepTime;
		/* Limit the effect of a single long frame. */
		totalTime += frameTime > (u32)cap * 2 ? cap * 2 : frameTime;
		if (frames < ADAPTIVE_WINDOW_FRAMES) {
			return;
		}

		/* gfxTaskLatency includes queueing. Use the scheduler's graphics execution time instead. */
		graphicsTime = (sc64GpuTicks - windowGpuTicks) / ADAPTIVE_WINDOW_FRAMES;
		cpuTime /= ADAPTIVE_WINDOW_FRAMES;
		totalTime /= ADAPTIVE_WINDOW_FRAMES;
		if (adaptiveDistance) {
			distance.framesSinceChange += ADAPTIVE_WINDOW_FRAMES;
		}
		if (adaptiveWidth) {
			width.framesSinceChange += ADAPTIVE_WINDOW_FRAMES;
		}

		if (totalTime > cap + cap / 4) { /* under 80% of the cap's frame rate */
			/* Width only helps graphics. Terrain costs both CPU and graphics time, even at fixed width. */
			if (adaptiveWidth && hiresMode > 1 && graphicsTime > cap && graphicsTime >= cpuTime) {
				StepAdaptiveSetting(&width, &hiresMode, -1);
				settleFrames = ADAPTIVE_SETTLE_FRAMES;
			} else if (adaptiveDistance && terrainDistanceMultiplier > 1 && (cpuTime > cap || graphicsTime > cap)) {
				StepAdaptiveSetting(&distance, &terrainDistanceMultiplier, -1);
				settleFrames = ADAPTIVE_SETTLE_FRAMES;
			}
		} else if (adaptiveDistance && terrainDistanceMultiplier < TERRAIN_DISTANCE_MAX && CanRaiseSetting(&distance) &&
				   cpuTime + DISTANCE_RAISE_ROOM <= cap && graphicsTime + DISTANCE_RAISE_ROOM <= cap) {
			StepAdaptiveSetting(&distance, &terrainDistanceMultiplier, 1);
			settleFrames = ADAPTIVE_SETTLE_FRAMES;
		} else if (adaptiveWidth && hiresMode < HIRES_SIZE_COUNT && CanRaiseSetting(&width) &&
				   cpuTime + WIDTH_CPU_ROOM <= cap && graphicsTime + graphicsTime / (hiresMode + 3) <= cap) {
			/* Width is (hiresMode + 3) * 80. Budget one more 80-pixel strip at the current cost per pixel.
			 * CPU preparation excludes the hi-res list rewrite, so leave a small margin for it. */
			StepAdaptiveSetting(&width, &hiresMode, 1);
			settleFrames = ADAPTIVE_SETTLE_FRAMES;
		}
	}
	frames = totalTime = cpuTime = 0;
	windowGpuTicks = sc64GpuTicks;
}
