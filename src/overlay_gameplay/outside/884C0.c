#include <ultra64.h>
#include "common.h"
#include "core/1B100.h"
#include "core/linker_symbols.h"
#include "core/surface_properties.h"
#include "linker/segmented_assets.h"
#include "overlay_gameplay/outside/linker_symbols.h"
#include "overlay_gameplay/outside/weaponData.h"
#include "overlay_gameplay/outside/101840.h"
#include "overlay_gameplay/outside/108BF0.h"
#include "overlay_gameplay/outside/1312D0.h"
#include "overlay_gameplay/outside/884C0.h"
#include "overlay_gameplay/outside/BF9C0.h"
#include "overlay_gameplay/outside/buildings.h"
#include "overlay_gameplay/outside/CFE30.h"
#include "overlay_gameplay/outside/F9230.h"
#include "overlay_gameplay/outside/missions.h"
#include "overlay_gameplay/outside/F7870.h"
#include "overlay_gameplay/outside/B8290_tail.h"
#include "overlay_gameplay/outside/B49C0.h"
#include "overlay_gameplay/outside/B2CB0.h"
#include "overlay_gameplay/outside/7F220.h"
#include "overlay_gameplay/outside/145D70.h"
#include "overlay_gameplay/outside/1416E0.h"
#include "core/loader.h"
#include "core/53F0.h"
#include "core/12C80.h"
#include "core/1050.h"
#include "overlay_gameplay/outside/trigger.h"
#include "overlay_gameplay/outside/9BFF0.h"
#include "857E0.h"

s16 D_8013BB70_14AB20[14] = {
	0x0001, 0x0000, 0x0000, 0x0000, 0x0028, 0x0001, 0x0001, 0x0000,
	0x0000, 0x0000, 0x0028, 0x0001, 0x0001, 0x0000
};

s16 D_8013BB8C_14AB3C[64] = {
	0x0000, 0x00D1,
	0x0139, 0x002B, 0x0056, 0x003E, 0x00B3, 0x002D, 0x008F, 0x0064,
	0x0064, 0x0064, 0x0064, 0x0064, 0x0064, 0x0032, 0x0000, 0x00A9,
	0x00F5, 0x0010, 0x01D1, 0x002A, 0x0057, 0x005A, 0x009C, 0x002D,
	0x0064, 0x0064, 0x0064, 0x0064, 0x0064, 0x002D, 0x0000, 0x0040,
	0x00D0, 0x0117, 0x00A2, 0x00D8, 0x0072, 0x006D, 0x0064, 0x0064,
	0x0064, 0x0064, 0x0064, 0x0064, 0x0064, 0x0032, 0x0000, 0x013B,
	0x0099, 0x00E6, 0x0064, 0x0064, 0x0064, 0x0064, 0x0064, 0x0064,
	0x0064, 0x0064, 0x0064, 0x0064, 0x0064, 0x0064
};

s16 D_8013BC0C_14ABBC[16] = {
	0x0000, 0x0141, 0x00B4, 0x0141, 0x00F8, 0x00DB, 0x0064, 0x0064,
	0x0064, 0x0064, 0x0064, 0x0064, 0x0064, 0x0064, 0x0028, 0x0028
};

s16 D_8013BC2C_14ABDC[2] = {
	0x0000, 0x0003
};

u8 D_8013BC30_14ABE0[0x9C] = {
	0x00, 0x03, 0x00, 0x50, 0x00, 0x3C, 0x00, 0x2C, 0x00, 0x5A, 0x00, 0x23, 0x00, 0x03, 0x00, 0x03,
	0x00, 0x03, 0x00, 0x03, 0x00, 0x03, 0x00, 0x03, 0x00, 0x03, 0x00, 0x03, 0x00, 0x00, 0x00, 0x03,
	0x00, 0x03, 0x00, 0x03, 0x00, 0x03, 0x00, 0x03, 0x00, 0x28, 0x00, 0x03, 0x00, 0x50, 0x00, 0x20,
	0x00, 0x03, 0x00, 0x03, 0x00, 0x03, 0x00, 0x03, 0x00, 0x03, 0x00, 0x03, 0x00, 0x00, 0x00, 0x08,
	0x00, 0x14, 0x00, 0x02, 0x00, 0x03, 0x00, 0x03, 0x00, 0x03, 0x00, 0x50, 0x00, 0x03, 0x00, 0x03,
	0x00, 0x03, 0x00, 0x03, 0x00, 0x03, 0x00, 0x03, 0x00, 0x03, 0x00, 0x03, 0x00, 0x00, 0x00, 0x03,
	0x00, 0x03, 0x00, 0x03, 0x00, 0x03, 0x00, 0x03, 0x00, 0x03, 0x00, 0x03, 0x00, 0x03, 0x00, 0x03,
	0x00, 0x03, 0x00, 0x03, 0x00, 0x03, 0x00, 0x03, 0x00, 0x03, 0x00, 0x03, 0x00, 0x00, 0x00, 0x10,
	0x00, 0x10, 0x00, 0x10, 0x00, 0x10, 0x00, 0x10, 0x00, 0x10, 0x00, 0x10, 0x00, 0x10, 0x00, 0x10,
	0x00, 0x10, 0x00, 0x10, 0x00, 0x10, 0x00, 0x10, 0x00, 0x10, 0x00, 0x10,
};

u32 D_8013BCCC_14AC7C = 0;
u16 D_8013BCD0_14AC80 = 0;
u32 D_8013BCD4_14AC84 = 0x01000100;
u16 D_8013BCD8_14AC88 = 0x0100;

u8 D_8013BCDC_14AC8C[0x24] = {
	0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x01, 0xFF, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00,
};

u8 D_8013BD00_14ACB0[4] = {0x00, 0x00, 0x00, 0x00};
s32 D_8013BD04_14ACB4 = 0; // Is Feeble cheat enabled

u8 D_8013BD08_14ACB8[0x30] = {
	0x40, 0x7F, 0x40, 0x00, 0x40, 0x7F, 0x40, 0x00, 0x80, 0xE5, 0x80, 0x00,
	0x80, 0xE5, 0x80, 0x00, 0x28, 0x64, 0x14, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x7F, 0x00, 0x10, 0x00, 0x7F, 0x00, 0x10, 0x00, 0xE5, 0x00, 0x20, 0x00,
	0xE5, 0x00, 0x20, 0x00, 0x28, 0x64, 0x14, 0x00, 0x00, 0x00, 0x00, 0x00,
};

u8 D_8013BD38_14ACE8[8] = {0x7F, 0x7F, 0x7F, 0x00, 0x7F, 0x7F, 0x7F, 0x00};
u8 D_8013BD40_14ACF0[0x10] = {
	0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0x00,
	0x28, 0x64, 0x14, 0x00, 0x00, 0x00, 0x00, 0x00,
};

#define MOD_JAVA_ASH_QUEEN 0x13
#define MOD_COMET_WHITE_LEECH 0x2A

/* Mod: the new alien types, in each level's empty alien type slots (their data is in overlay_level/<level>/alien_types.c).
 * Each is built from an existing alien of the same level, its base type: its body, rig, behaviour and death come from
 * it, with other weapons and stats. Here, per level and type: base type, size in sixteenths (16 = normal) and the colour
 * it is tinted (black = not tinted), then optionally how far the body is raised above its legs, and how much it swells up
 * when killed. baseType 0 = not a new type. */
static const ModAlienLook sModAlienLooks[5][0x30] = {
	{ /* Greece */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x00 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x01 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x02 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x03 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x04 */
		{ 0x03, 12, 0xFF, 0xDC, 0x00 }, /* 0x05 Hornet */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x06 */
		{ 0x0E,  6, 0xFF, 0x78, 0x00, 24 }, /* 0x07 Kamikaze: raised so that its legs come out of the bottom */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x08 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x09 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x0A */
		{ 0x04, 26, 0xA0, 0x00, 0xFF, 0, 14 }, /* 0x0B Spyder Queen */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x0C */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x0D */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x0E */
		{ 0x08, 21, 0xFF, 0x00, 0x00 }, /* 0x0F Brute */
		{ 0x09, 16, 0x78, 0xA0, 0xFF }, /* 0x10 Laser Sniper */
		{ 0x0D,  9, 0x00, 0xFF, 0x00 }, /* 0x11 Mite */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x12 */
		{ 0x15, 19, 0x00, 0xFF, 0xFF }, /* 0x13 Rocket Flea */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x14 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x15 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x16 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x17 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x18 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x19 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x1A */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x1B */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x1C */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x1D */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x1E */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x1F */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x20 */
		{ 0x06, 20, 0x8C, 0x00, 0x00 }, /* 0x21 Carpet Bomber */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x22 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x23 */
		{ 0x0A, 16, 0xFF, 0xFF, 0xFF }, /* 0x24 Doodle Bomb */
		{ 0x0E, 16, 0xAA, 0xAA, 0xC8 }, /* 0x25 Steel Drone */
		{ 0x04, 16, 0x96, 0x5A, 0x1E }, /* 0x26 Grenadier */
		{ 0x03, 24, 0x00, 0x50, 0xFF }, /* 0x27 Scout Captain */
		{ 0x0D, 64, 0xFF, 0x8C, 0x00 }, /* 0x28 Giant Flea */
		{ 0x08, 13, 0xFF, 0x00, 0xA0 }, /* 0x29 Swift Warrior */
		{ 0x09, 24, 0xFF, 0x3C, 0x00 }, /* 0x2A Shotgun Sniper */
		{ 0x0A, 20, 0x00, 0xC8, 0x64 }, /* 0x2B Gun Doodle */
		{ 0x06, 32, 0x00, 0x8C, 0x00 }, /* 0x2C Smart Bomber */
		{ 0x15,  9, 0xFF, 0xC8, 0x78 }, /* 0x2D Twin Flea */
		{ 0x03, 10, 0xC8, 0xFF, 0x00 }, /* 0x2E Stinger */
		{ 0x04, 12, 0xFF, 0xFF, 0x00 }, /* 0x2F Spyder Gunner */
	},
	{ /* Java */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x00 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x01 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x02 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x03 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x04 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x05 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x06 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x07 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x08 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x09 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x0A */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x0B */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x0C */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x0D */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x0E */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x0F */
		{ 0x03,  8, 0xFF, 0x64, 0x00 }, /* 0x10 Lava Scout */
		{ 0x0E, 28, 0x3C, 0x8C, 0x28 }, /* 0x11 Swamp Giant */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x12 */
		{ 0x09, 12, 0xFF, 0x64, 0x00 }, /* 0x13 Ash Queen: glows between this and black */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x14 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x15 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x16 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x17 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x18 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x19 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x1A */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x1B */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x1C */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x1D */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x1E */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x1F */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x20 */
		{ 0x06, 20, 0xC8, 0x28, 0x00 }, /* 0x21 Lightning Bomber */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x22 */
		{ 0x08, 21, 0xFF, 0x00, 0x00 }, /* 0x23 Warrior Captain */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x24 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x25 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x26 */
		{ 0x26, 24, 0x78, 0xA0, 0xFF }, /* 0x27 Machine Gun Sniper */
		{ 0x0D,  9, 0x00, 0xFF, 0x00 }, /* 0x28 Mite */
		{ 0x09, 24, 0xFF, 0x00, 0x50 }, /* 0x29 Lava Queen */
		{ 0x0A, 16, 0xFF, 0xFF, 0xFF }, /* 0x2A Doodle Bomb */
		{ 0x04, 12, 0x96, 0x5A, 0x1E }, /* 0x2B Cruiser Walker */
		{ 0x04, 26, 0xA0, 0x00, 0xFF, 0, 14 }, /* 0x2C Spyder Queen */
		{ 0x03, 24, 0x00, 0x50, 0xFF }, /* 0x2D Scout Captain */
		{ 0x24, 16, 0x00, 0xC8, 0x64 }, /* 0x2E Gun Doodle */
		{ 0x03, 10, 0xC8, 0xFF, 0x00 }, /* 0x2F Stinger */
	},
	{ /* America */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x00 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x01 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x02 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x03 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x04 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x05 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x06 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x07 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x08 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x09 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x0A */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x0B */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x0C */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x0D */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x0E */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x0F */
		{ 0x03, 14, 0xFF, 0x50, 0x00 }, /* 0x10 Photon Scout */
		{ 0x0E, 12, 0xFF, 0x78, 0x00 }, /* 0x11 Kamikaze */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x12 */
		{ 0x0E, 22, 0xAA, 0xAA, 0xC8 }, /* 0x13 Steel Drone */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x14 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x15 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x16 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x17 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x18 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x19 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x1A */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x1B */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x1C */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x1D */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x1E */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x1F */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x20 */
		{ 0x0B,  8, 0xDC, 0xB4, 0x3C }, /* 0x21 Desert Queen */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x22 */
		{ 0x0B, 16, 0xFF, 0x00, 0x00 }, /* 0x23 Lightning Scorpion */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x24 */
		{ 0x0C, 16, 0xFF, 0xA0, 0x00 }, /* 0x25 Laser Scorpion */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x26 */
		{ 0x0C,  9, 0xFF, 0xFF, 0x00 }, /* 0x27 Baby Scorpion */
		{ 0x15, 24, 0xA0, 0x00, 0xFF }, /* 0x28 Hornet Queen */
		{ 0x15, 10, 0xC8, 0xFF, 0x00 }, /* 0x29 Wasp */
		{ 0x06, 10, 0xC8, 0xFF, 0x50 }, /* 0x2A Locust Swarmer */
		{ 0x04, 30, 0x00, 0x00, 0x00 }, /* 0x2B Bloodbug: not tinted */
		{ 0x04, 26, 0xA0, 0x00, 0xA0, 0, 14 }, /* 0x2C Spyder Queen */
		{ 0x04,  6, 0x96, 0x5A, 0x1E }, /* 0x2D Burrower Spyder */
		{ 0x03, 24, 0x00, 0x50, 0xFF }, /* 0x2E Scout Captain */
		{ 0x03, 10, 0xC8, 0xFF, 0x00 }, /* 0x2F Stinger */
	},
	{ /* Siberia */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x00 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x01 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x02 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x03 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x04 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x05 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x06 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x07 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x08 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x09 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x0A */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x0B */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x0C */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x0D */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x0E */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x0F */
		{ 0x03, 14, 0x8C, 0xDC, 0xFF }, /* 0x10 Ice Scout */
		{ 0x0E, 16, 0xFF, 0x78, 0x00 }, /* 0x11 Kamikaze */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x12 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x13 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x14 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x15 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x16 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x17 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x18 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x19 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x1A */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x1B */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x1C */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x1D */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x1E */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x1F */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x20 */
		{ 0x09, 21, 0x64, 0xB4, 0xFF }, /* 0x21 Frost Warrior */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x22 */
		{ 0x09, 13, 0xFF, 0x00, 0xA0 }, /* 0x23 Swift Warrior */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x24 */
		{ 0x0A, 16, 0xFF, 0xFF, 0xFF }, /* 0x25 Gun Doodle */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x26 */
		{ 0x15,  6, 0xFF, 0x30, 0x00 }, /* 0x27 Fire Wasp */
		{ 0x0C, 16, 0xFF, 0x00, 0x00 }, /* 0x28 Rocket Scorpion */
		{ 0x0C,  9, 0xFF, 0xFF, 0x00 }, /* 0x29 Baby Scorpion */
		{ 0x14, 24, 0x78, 0x3C, 0x00 }, /* 0x2A Crab Brute */
		{ 0x14, 12, 0x00, 0xFF, 0xFF }, /* 0x2B Crab Gunner */
		{ 0x15, 16, 0x00, 0x00, 0x00, 48 }, /* 0x2C Vampire: its model is darkened, not tinted (LoadVampireModel) */
		{ 0x15, 10, 0x00, 0x00, 0x00 }, /* 0x2D Wasp: not tinted */
		{ 0x04, 26, 0xA0, 0x00, 0xFF, 0, 14 }, /* 0x2E Spyder Queen */
		{ 0x0E, 16, 0xAA, 0xAA, 0xC8 }, /* 0x2F Steel Drone */
	},
	{ /* Comet */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x00 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x01 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x02 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x03 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x04 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x05 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x06 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x07 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x08 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x09 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x0A */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x0B */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x0C */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x0D */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x0E */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x0F */
		{ 0x06, 12, 0xFF, 0xFF, 0x00 }, /* 0x10 Raptor Ace */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x11 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x12 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x13 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x14 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x15 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x16 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x17 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x18 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x19 */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x1A */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x1B */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x1C */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x1D */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x1E */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x1F */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x20 */
		{ 0x08, 16, 0x00, 0xFF, 0xFF }, /* 0x21 Laser Sentinel */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x22 */
		{ 0x09, 21, 0xFF, 0x64, 0x00 }, /* 0x23 Hover Brute */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x24 */
		{ 0x09, 13, 0xFF, 0x00, 0xA0 }, /* 0x25 Swift Warrior */
		{ 0x00,  0, 0x00, 0x00, 0x00 }, /* 0x26 */
		{ 0x0B, 10, 0xC8, 0xFF, 0x00 }, /* 0x27 Rhino Calf */
		{ 0x0B, 40, 0x00, 0x00, 0x00 }, /* 0x28 Rocket Brain: not tinted */
		{ 0x0C, 10, 0xFF, 0xFF, 0x78 }, /* 0x29 Manticore Pup */
		{ 0x0A, 20, 0xFF, 0xFF, 0xFF }, /* 0x2A White Leech */
		{ 0x0C, 16, 0x00, 0xFF, 0x00 }, /* 0x2B Laser Manticore */
		{ 0x0F, 22, 0xA0, 0x00, 0xFF }, /* 0x2C Monopede Giant */
		{ 0x0F, 16, 0x00, 0xC8, 0x64 }, /* 0x2D Monopede Gunner */
		{ 0x08, 10, 0xFF, 0xFF, 0xFF }, /* 0x2E Sentinel Mine */
		{ 0x06, 16, 0xFF, 0x8C, 0x00 }, /* 0x2F Raptor Bomber */
	},
};

const ModAlienLook *ModGetAlienLook(u8 type)
{
	if ((currentLevel < LEVEL_GREECE) || (currentLevel > LEVEL_COMET) || (type >= 0x30) ||
		(sModAlienLooks[currentLevel - LEVEL_GREECE][type].baseType == 0)) {
		return NULL;
	}
	return &sModAlienLooks[currentLevel - LEVEL_GREECE][type];
}

/* Mod: whether this type is one of the new alien types on the current level */
s32 ModIsNewAlienType(u8 type)
{
	return ModGetAlienLook(type) != NULL;
}

/* Mod: the size this type is drawn at, in sixteenths (16 = normal) */
s32 ModAlienScale16(u8 type)
{
	const ModAlienLook *look = ModGetAlienLook(type);

	return (look != NULL) ? look->scale16 : 16;
}

/* Mod: the existing type a new alien type is built from, for code that checks a type number; other types unchanged */
u8 ModAlienBaseType(u8 type)
{
	const ModAlienLook *look = ModGetAlienLook(type);

	return (look != NULL) ? look->baseType : type;
}

u32 D_8013BD50_14AD00[4][65] = {
	{
		0x05006FC8, 0x05006880, 0x05006138, 0x050059F0, 0x050052A8, 0x05004B60, 0x05004418, 0x05003CD0,
		0x0500F588, 0x0500EE40, 0x0500E6F8, 0x0500DFB0, 0x0500D868, 0x0500D120, 0x0500C9D8, 0x0500C290,
		0x050179C8, 0x05017280, 0x05016B38, 0x050163F0, 0x05015CA8, 0x05015560, 0x05014E18, 0x050146D0,
		0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
		0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
		0x0501FE08, 0x0501F6C0, 0x0501EF78, 0x0501E830, 0x0501E0E8, 0x0501D9A0, 0x0501D258, 0x0501CB10,
		0x05028248, 0x05027B00, 0x050273B8, 0x05026C70, 0x05026528, 0x05025DE0, 0x05025698, 0x05024F50,
		0x0C0477E8, 0x0C0470A0, 0x0C046958, 0x0C046210, 0x0C045AC8, 0x0C045380, 0x0C044C38, 0x0C0444F0,
		0x0502D390,
	},
	{
		0x05009618, 0x05009B88, 0x050090B0, 0x050085D8, 0x050075D0, 0x05007B08, 0x05008070, 0x05008B48,
		0x05011FD8, 0x05011AA0, 0x05011568, 0x05011030, 0x05010AF8, 0x050105C0, 0x05010088, 0x0500FB50,
		0x0501A418, 0x05019EE0, 0x050199A8, 0x05019470, 0x05018F38, 0x05018A00, 0x050184C8, 0x05017F90,
		0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
		0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
		0x05022858, 0x05022320, 0x05021DE8, 0x050218B0, 0x05021378, 0x05020E40, 0x05020908, 0x050203D0,
		0x0502AC98, 0x0502A760, 0x0502A228, 0x05029CF0, 0x050297B8, 0x05029280, 0x05028D48, 0x05028810,
		0x0C04A238, 0x0C049D00, 0x0C0497C8, 0x0C049290, 0x0C048D58, 0x0C048820, 0x0C0482E8, 0x0C047DB0,
		0x0502D960,
	},
	{
		0x0500B0C8, 0x0500AE30, 0x0500AB98, 0x0500A900, 0x0500A668, 0x0500A3D0, 0x0500A138, 0x05009EA0,
		0x05013508, 0x05013270, 0x05012FD8, 0x05012D40, 0x05012AA8, 0x05012810, 0x05012578, 0x050122E0,
		0x0501B948, 0x0501B6B0, 0x0501B418, 0x0501B180, 0x0501AEE8, 0x0501AC50, 0x0501A9B8, 0x0501A720,
		0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
		0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
		0x05023D88, 0x05023AF0, 0x05023858, 0x050235C0, 0x05023328, 0x05023090, 0x05022DF8, 0x05022B60,
		0x0502C1C8, 0x0502BF30, 0x0502BC98, 0x0502BA00, 0x0502B768, 0x0502B4D0, 0x0502B238, 0x0502AFA0,
		0x0C04B768, 0x0C04B4D0, 0x0C04B238, 0x0C04AFA0, 0x0C04AD08, 0x0C04AA70, 0x0C04A7D8, 0x0C04A540,
		0x0502DEA0,
	},
	{
		0x0500BC80, 0x0500BB10, 0x0500B9A0, 0x0500B830, 0x0500B6C0, 0x0500B550, 0x0500B3E0, 0x0500B270,
		0x050140C0, 0x05013F50, 0x05013DE0, 0x05013C70, 0x05013B00, 0x05013990, 0x05013820, 0x050136B0,
		0x0501C500, 0x0501C390, 0x0501C220, 0x0501C0B0, 0x0501BF40, 0x0501BDD0, 0x0501BC60, 0x0501BAF0,
		0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
		0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
		0x05024940, 0x050247D0, 0x05024660, 0x050244F0, 0x05024380, 0x05024210, 0x050240A0, 0x05023F30,
		0x0502CD80, 0x0502CC10, 0x0502CAA0, 0x0502C930, 0x0502C7C0, 0x0502C650, 0x0502C4E0, 0x0502C370,
		0x0C04C320, 0x0C04C1B0, 0x0C04C040, 0x0C04BED0, 0x0C04BD60, 0x0C04BBF0, 0x0C04BA80, 0x0C04B910,
		0x0502E0C0,
	},
};

u8 D_8013C160_14B110[0xC] = {
	0xFF, 0xFF, 0xF0, 0xFF,
	0xFA, 0x14, 0xE6, 0xC8,
	0x1E, 0xB4, 0x96, 0x00,
};

s32 D_8013C16C_14B11C = (s32)0xFFFFFF32;
u8 D_8013C170_14B120[8] = {0x28, 0x8C, 0x64, 0x64, 0x82, 0x1E, 0x14, 0x64};
u8 D_8013C178_14B128[0x40] = {
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0xF0, 0xFF,
	0xFA, 0x14, 0xE6, 0xC8, 0x1E, 0xB4, 0x96, 0x00,
	0xFF, 0xFA, 0x14, 0xFF, 0x14, 0xF0, 0xB4, 0x96,
	0x00, 0x64, 0x0A, 0x1E, 0xFF, 0xC0, 0x80, 0xFF,
	0xFA, 0x3C, 0xE6, 0x78, 0x50, 0xB4, 0xA0, 0x00,
	0x01, 0x10, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F,
	0x11, 0x12, 0x14, 0x15, 0x17, 0x18, 0x19, 0x00,
};

u8 D_8013C1B8_14B168[0x34] = {
	0x00, 0x00, 0x10, 0x00, 0x11, 0x00, 0x11, 0x10,
	0x20, 0x00, 0x21, 0x00, 0x21, 0x11, 0x30, 0x00,
	0x40, 0x00, 0x50, 0x00, 0x60, 0x00, 0x70, 0x00,
	0x80, 0x00, 0x90, 0x00, 0xA0, 0x00, 0xB0, 0x00,
	0xC2, 0x00, 0xD2, 0x00, 0xE2, 0x00, 0xF0, 0x00,
	0xC0, 0x00, 0xD0, 0x00, 0xE0, 0x00, 0xF0, 0x00,
	0x21, 0x10, 0x00, 0x00, /* Mod: 0x18, a large heart and 2 small ones; it was empty */
};

AlienInstance D_8013C1EC_14B19C = {
	0,      /* unk0 */
	0,      /* unk2 */
	0,      /* unk4 */
	0,      /* unk6 */
	0,      /* unk8 */
	0,      /* unkA */
	-1,     /* unkC */
	0,      /* unkE */
	0,      /* unk10 */
	0,      /* unk12 */
	0,      /* unk14 */
	0,      /* unk16 */
	0,      /* unk18 */
	0x0,   /* typeIndex */
	0xFF,      /* unk1B */
	0,      /* hitPoints */
	0,      /* unk1E */
	0,      /* unk20 */
	0,      /* unk24 */
	0xFF,   /* unk25 */
	0,      /* unk26 */
	0,      /* unk27 */
	-1,     /* unk28 */
	-1,     /* unk29 */
	0,      /* unk2A */
	0,      /* unk2C */
	0,      /* unk2E */
	0,      /* unk30 */
	0,      /* unk32 */
	0,      /* unk34 */
	0,      /* unk36 */
	0,      /* unk37 */
	0x00FF, /* unk38 */
	0,      /* unk3A */
	0,      /* unk3C */
	-1,     /* unk3D */
	0xFF,   /* unk3E */
	0xFF,   /* unk3F */
	0,      /* unk40 */
	0,      /* unk42 */
	0,      /* unk44 */
	0xFF,   /* pad46 */
	0,      /* unk47 */
	0,      /* unk48 */
	0xFF,   /* pad4A */
	0,      /* unk4B */
	0,      /* unk4C */
	0,      /* unk4E */
	0,      /* pad4F */
};

Unk80052B40 D_8013C23C_14B1EC = { { 0x40, 0x40, 0x40 } };
Unk80052B40 D_8013C244_14B1F4 = { { 0, 0, 0 } };
AlienRenderScales D_8013C24C_14B1FC = { { { 0x60, 0x60, 0x60 }, { 0x40, 0x40, 0x40 }, { 0x20, 0x20, 0x20 } } };
Unk80052B40 D_8013C260_14B210 = { { 0x30, 0x30, 0x30 } };
Unk80052B40 D_8013C268_14B218 = { { 0x40, 0x40, 0x40 } };

s16 D_8013C270_14B220[8] = {
	(s16)0xFF6A, (s16)0xFF6A, (s16)0xFEA2, (s16)0xFE3E,
	(s16)0xFE3E, (s16)0xFD76, (s16)0xFD12, (s16)0xFD12,
};

s16 D_8013C280_14B230[8] = {
	0x012C, (s16)0xFED4, 0x0000, 0x0226,
	(s16)0xFDDA, 0x0000, 0x02BC, (s16)0xFD44,
};

s16 D_8013C290_14B240[8] = {
	(s16)0xFF45, (s16)0xFF45, (s16)0xFF90, (s16)0xFF90,
	(s16)0xFFDB, (s16)0xFFDB, (s16)0xFF92, (s16)0xFF92,
};

s16 D_8013C2A0_14B250[8] = {
	(s16)0xFFB5, 0x004B, (s16)0xFF77, 0x0089,
	0x00AF, (s16)0xFF51, 0x00A0, 0x00A0,
};

f32 D_8013C2B0_14B260[3] = {0.25f, 0.5f, 0.75f};

s16 D_8013C2BC_14B26C[10] = {
	0x6000, (s16)0x8000, (s16)0xA000, 0x4000, (s16)0xFFFE,
	(s16)0xC000, 0x2000, 0x0000, (s16)0xE000, 0x0000,
};

Unk8014DD50 D_8013C2D0_14B280 = {0, 0, 0, 0, 0, 0, 0, 1, 0};

u32 D_8013C2E0_14B290[] = {
	0xFFDC0F00, 0x4628003C, 0x0000FF00, 0x00000000, 0x00000400, 0x0000F800,
	0x00010004, 0x00000000, 0x0000FC00, 0x0000E818, 0x0001000B, 0x00000000,
	0x00000000, 0x0000E000, 0x00010008, 0x00000000, 0x00000000, 0x0000E000,
	0x00000014, 0x00000000, 0x0000F830, 0x0000E000, 0x00010014, 0x00000000,
	0x00000000, 0x00000000, 0x00000004, 0x00000000, 0x00000000, 0x00000000,
	0x0000000B, 0x00000000, 0x00000000, 0x00000800, 0x00010008, 0x00000000,
	0x00000000, 0x000017E8, 0x00010014, 0x00000000, 0x00000000, 0x000017E8,
	0x00010014,
};

u32 D_8013C38C_14B33C[2] = {(u32)&D_8013C2E0_14B290[3], (u32)&D_8013C2E0_14B290[23]};

Unk8014DD50 D_8013C394_14B344[] = {
	{ 0x0000, 0x0000, 0x0000, 0x0BB8, 0x0000, 0xE000, 0x00, 0x01, 0x000C },
	{ 0x0000, 0x0000, 0x0000, 0x0DAC, 0x0000, 0xE2B4, 0x00, 0x01, 0x0009 },
	{ 0x0000, 0x0000, 0x0000, 0x0BB8, 0x0000, 0xE834, 0x00, 0x01, 0x000C },
	{ 0x0000, 0x0000, 0x0000, 0x1194, 0x0000, 0xDAB2, 0x00, 0x01, 0x000D },
	{ 0x0000, 0x0000, 0x0000, 0x1388, 0x0000, 0xEE10, 0x00, 0x01, 0x000C },
	{ 0x0000, 0x0000, 0x0000, 0x07D0, 0x0000, 0xDAB2, 0x00, 0x01, 0x000D },
};

Unk8014DD50 D_8013C3F4_14B3A4[] = {
	{ 0x0000, 0x0000, 0x0000, 0xF448, 0x0000, 0xDE0C, 0x00, 0x01, 0x000D },
	{ 0x0000, 0x0000, 0x0000, 0xF254, 0x0000, 0xE50A, 0x00, 0x01, 0x000C },
	{ 0x0000, 0x0000, 0x0000, 0xF448, 0x0000, 0xE2B4, 0x00, 0x01, 0x000A },
	{ 0x0000, 0x0000, 0x0000, 0xEE6C, 0x0000, 0xE570, 0x00, 0x01, 0x000C },
	{ 0x0000, 0x0000, 0x0000, 0xEC78, 0x0000, 0xF060, 0x00, 0x01, 0x000A },
	{ 0x0000, 0x0000, 0x0000, 0xF830, 0x0000, 0xD8F0, 0x00, 0x01, 0x000C },
	{ 0x0000, 0x0000, 0x0000, 0x10B6, 0x02D8, 0x0678, 0x00, 0x01, 0x0006 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x1555, 0x00, 0x01, 0x0006 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0xE889, 0x00, 0x01, 0x0006 },
	{ 0x0000, 0x0000, 0x0000, 0x1D5E, 0x0D3A, 0x007F, 0x00, 0x01, 0x0006 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00, 0x01, 0x0006 },
	{ 0x0000, 0x0000, 0x0000, 0xE2D9, 0x0555, 0xE000, 0x00, 0x01, 0x0006 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00, 0x01, 0x0006 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00, 0x01, 0x0006 },
	{ 0x0000, 0x0000, 0x0000, 0x07E4, 0xFC4E, 0x2C28, 0x00, 0x01, 0x0006 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00, 0x01, 0x0006 },
	{ 0x0000, 0x0000, 0x0000, 0xF89B, 0xF99A, 0xF48E, 0x00, 0x01, 0x0006 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0xFEA7, 0x00, 0x01, 0x0006 },
};

Unk8014DD50 *D_8013C514_14B4C4[] = {
	&D_8013C3F4_14B3A4[6], &D_8013C3F4_14B3A4[7], &D_8013C3F4_14B3A4[8], &D_8013C3F4_14B3A4[9],
	&D_8013C3F4_14B3A4[10], &D_8013C3F4_14B3A4[11], &D_8013C3F4_14B3A4[12], &D_8013C3F4_14B3A4[13],
	&D_8013C3F4_14B3A4[14], &D_8013C3F4_14B3A4[15], &D_8013C3F4_14B3A4[16], &D_8013C3F4_14B3A4[17],
};

Unk8014DD50 D_8013C544_14B4F4[] = {
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0xFEA7, 0x00, 0x01, 0x0002 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0064, 0x00, 0x01, 0x0001 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0xFC4F, 0x00, 0x01, 0x0002 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00B4, 0x00, 0x01, 0x0002 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0xFCE0, 0x00, 0x01, 0x0002 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x01F9, 0x00, 0x01, 0x0001 },
};

u32 D_8013C5A4_14B554[] = { 0x00000000, 0x00000000, 0x00000000 };

Unk8014DD50 D_8013C5B0_14B560[] = {
	{ 0x0000, 0x0000, 0x0000, 0x03E8, 0x0000, 0x0000, 0x00, 0x01, 0x0005 },
	{ 0x0000, 0x0000, 0x0000, 0xF448, 0x0000, 0x0000, 0x00, 0x01, 0x0003 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00, 0x01, 0x0005 },
	{ 0x0000, 0x0000, 0x0000, 0xFC18, 0x0000, 0x0000, 0x00, 0x01, 0x0005 },
	{ 0x0000, 0x0000, 0x0000, 0x0BB8, 0x0000, 0x0000, 0x00, 0x01, 0x0003 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00, 0x01, 0x0005 },
};

void func_80079510_884C0(u8 arg0)
{
	AlienInstance *inst = &alienInstances[alienInstances[arg0].parentIndex];
	*((s32 *)&inst->roll) = 0;
	*((s32 *)&inst->rootJointIndex) = 0;
	*((s32 *)&inst->velocityY) = 0;
	*((s32 *)&inst->targetX) = 0;
	inst->typeIndex = 0;
	inst->hitPoints = 0x32;
	inst->stage = 0xFF;
	*((u8 *)&inst->unk1E) = 0xFF;
}

// Spawn alien of type arg0, return instance index or -1 if no slots available
s32 func_8007956C_8851C(u8 arg0)
{
	s32 slotIndex;
	s32 typeFlags;
	u32 activeCount;

	// if alieninstances is full, or at 254 and trying to spawn Harvester or level boss, return unable to spawn them as multiple slots needed
	activeCount = D_8014ECC8;
	if ((activeCount == 0xFF) || ((activeCount >= 0xFE) && ((arg0 == 0x19) || (arg0 == 0x1B))))
	{
		return -1;
	}
	if (currentLevel == LEVEL_COMET)
	{
		if (arg0 == 0x14) // Scorpio miniboss
		{
			func_80088000_96FB0(-1);
		}
	}

	activeCount = D_8014ECC8;
	slotIndex = D_8014D308[activeCount];
	if (alienInstances[slotIndex].flags & (ALIEN_FLAG_ACTIVATION_PENDING | ALIEN_FLAG_IN_ACTIVE_LIST))
	{
		if (activeCount == 0xFE)
		{
			return -1;
		}

		slotIndex = D_8014D308[activeCount + 1];
		D_8014D308[activeCount + 1] = D_8014D308[activeCount];
	}

	alienInstances[slotIndex] = D_8013C1EC_14B19C;
	alienInstances[slotIndex].typeIndex = arg0;
	alienSlotUsed[slotIndex >> 5] |= 1U << (slotIndex & 31);
	typeFlags = alienTypes[arg0].flags;
	alienInstances[slotIndex].hitPoints = alienTypes[arg0].healthMeterSize;
	if (typeFlags & 0x400)
	{
		alienInstances[slotIndex].flags |= (ALIEN_FLAG_PLAYER | ALIEN_FLAG_TARGET_PT);
	}
	if (typeFlags & 0x2000)
	{
		alienInstances[slotIndex].flags |= ALIEN_FLAG_FACING_LOCKED;
	}
	if (typeFlags & 0x800000)
	{
		alienInstances[slotIndex].flags |= ALIEN_FLAG_INVINCIBLE;
	}

	D_8014ECC8 = activeCount + 1;
	if ((arg0 == 0x19) || (arg0 == 0x1B)) // Harvesters and Bosses
	{
		alienInstances[slotIndex].parentIndex = func_8007956C_8851C(0);
		func_80079510_884C0(slotIndex);
	}
	if (currentLevel == LEVEL_AMERICA) // update Burrower/sandworm bookkeeping in America
	{
		if ((arg0 == 9) || (arg0 == 8)) 
		{
			D_8013BD00_14ACB0[0]++;
		}
	}

	return slotIndex;
}

// Skip this and aliens freeze when they die, never disappear
void func_800797A4_88754(s32 arg0, u8 arg1)
{
	s16 i;
	s16 nibble;
	unsigned int new_var;
	if (arg1 == 0)
	{
		return;
	}
	if (arg1 >= 0x19)
	{
		return;
	}
	for (i = 0; i < 4; i++)
	{
		new_var = arg1;
		switch (i)
		{
		case 0:
			nibble = ((u32)D_8013C1B8_14B168[new_var * 2]) >> 4;
			break;

		case 1:
			nibble = D_8013C1B8_14B168[new_var * 2] & 0xF;
			break;

		case 2:
			nibble = ((u32)D_8013C1B8_14B168[(new_var * 2) + 1]) >> 4;
			break;

		case 3:
			nibble = D_8013C1B8_14B168[(new_var * 2) + 1] & 0xF;
			break;
		}

		if (nibble != 0)
		{
			func_800A8A68_B7A18(alienInstances[arg0].positionX, alienInstances[arg0].positionY, alienInstances[arg0].positionZ, D_8013C178_14B128[0x2F + nibble]);
		}
	}
}

// a lot of alien death bookkeeping/effects
// US func_80079910_888C0 (src: GUESS, high)
// EU func_80079940_89420
void RemoveAlien(s32 arg0)
{
	u8 pad;
	u8 typeIndex;
	u8 waveIndex;
	AlienInstance *alien;
	alien = &alienInstances[arg0];
	typeIndex = alien->typeIndex;
	if (arg0 == 0xFF)
	{
		return;
	}
	if (typeIndex == ALIEN_TYPE_HUMAN)
	{
		func_8011C6A8_12B658(arg0);
		if ((alienInstances[arg0].unk24 >= 5) && (alienInstances[arg0].unk24 < 0xF))
		{
			D_80048190--;
		}
	}
	if ((typeIndex >= ALIEN_FIRST_COMBAT_TYPE) && (typeIndex != ALIEN_MENTAL_HCU))
	{
		if (!(alien->flags & ALIEN_FLAG_DEAD))
		{
			waveIndex = alien->waveIndex;
			if (waveIndex != 0xFF)
			{
				alienWaves[waveIndex].aliveAlienCount--;
				if ((alienWaves[waveIndex].aliveAlienCount == 0) && (D_80052ACA != GAME_PHASE_BOSS))
				{
					SetWaveFailed(waveIndex);
				}
			}
		}
	}
	if (alien->flags & ALIEN_FLAG_WALKER_SLOT)
	{
		if (alien->hitPoints > 0)
		{
			FreeWalker(alien->flags & 7);
		}
		else
		{
			func_800F3038_101FE8(alien->flags & 7);
		}
		alien->flags &= ~ALIEN_FLAG_WALKER_SLOT;
	}
	if (alien->flags & ALIEN_FLAG_DEAD)
	{
		if (!(alien->flags & ALIEN_FLAG_DESPAWNING))
		{
			func_800797A4_88754(arg0, alienTypes[typeIndex].dropTableIndex);
		}
	}
	alien->typeIndex = 0;
	alienSlotUsed[arg0 >> 5] &= ~(1U << (arg0 & 31));
	D_8014ECC8--;
	D_8014D308[D_8014ECC8] = arg0;
	if ((typeIndex == ALIEN_TYPE_HARVESTER) || (typeIndex == ALIEN_TYPE_BOSS))
	{
		RemoveAlien(alien->parentIndex);
	}
	if (currentLevel == LEVEL_AMERICA)
	{
		if ((typeIndex == ALIEN_AMERICA_BURROWER_2) || (typeIndex == ALIEN_AMERICA_BURROWER_1)) // if Burrower (sandworms in America), update bookkeeping
		{
			D_8013BD00_14ACB0[0]--;
		}
	}
}

// US func_80079B74_88B24 (src: GUESS, medium)
// EU func_80079BA4_89684
s16 AllocateActiveObjectComponentTree(Unk8014DD50 *arg0) {
	s16 idx;

	if (D_8014ECD0 == 0x78) {
		D_8014D300 = 1;
		return -1;
	}

	idx = D_8014EC50[D_8014ECD0];
	D_8014ECD0++;
	D_8014DD50[idx].unkE = 0;
	D_8014DD50[idx] = *arg0;

	if (arg0->unkC != -1) {
		D_8014DD50[idx].unkC = AllocateActiveObjectComponentTree(arg0 + 1);
	}
	if (arg0->unkD != -1) {
		D_8014DD50[idx].unkD = AllocateActiveObjectComponentTree(arg0 + D_8014DD50[idx].unkD);
	}
	return idx;
}

// US func_80079C8C_88C3C (src: EXE, high)
// EU func_80079CBC_8979C
s32 AddActiveObjectComponent(s32 arg0) {
	u8 type;
	s16 idx;
	type = alienInstances[arg0].typeIndex;

	D_8014D300 = 0;
	if (D_8014ECD0 == 0x78) {
		alienInstances[arg0].rootJointIndex = -1;
		return 0;
	}

	idx = D_8014EC50[D_8014ECD0];
	D_8014ECD0++;
	D_8014DD50[idx].unkE = 0;
	D_8014DD50[idx].unk0 = 0;
	D_8014DD50[idx].unk2 = 0;
	D_8014DD50[idx].unk4 = 0;
	D_8014DD50[idx].unk6 = 0;
	D_8014DD50[idx].unk8 = 0;
	D_8014DD50[idx].unkA = 0;
	D_8014DD50[idx].unkD = -1;

	if (alienTypes[type].skeletonTemplate != 0) {
		D_8014DD50[idx].unkC = AllocateActiveObjectComponentTree((Unk8014DD50 *)alienTypes[type].skeletonTemplate);
	} else {
		D_8014DD50[idx].unkC = -1;
	}

	if (D_8014D300 != 0) {
		alienInstances[arg0].rootJointIndex = -1;
		FreeActiveObjectComponentTree(idx);
		return 0;
	}

	alienInstances[arg0].rootJointIndex = idx;
	return 1;
}

// US func_80079DC0_88D70 (src: GUESS, medium)
// EU func_80079DF0_898D0
void FreeActiveObjectComponentTree(s32 arg0)
{
	s32 idx;
	while (arg0 != (-1))
	{
		idx = -1;
		if (D_8014DD50[arg0].unkC != idx)
		{
			FreeActiveObjectComponentTree(D_8014DD50[arg0].unkC);
		}
		idx = --D_8014ECD0;
		D_8014EC50[D_8014ECD0] = arg0;
		arg0 = D_8014DD50[arg0].unkD;
	}
}

// US func_80079E64_88E14 (src: GUESS, medium)
// EU func_80079E94_89974
void InitActiveHuman(s32 arg0) {
	u8 state = alienInstances[arg0].typeIndex;
	AlienInstance *ai = &alienInstances[arg0];
	if (state == 1) {
		if (!(ai->flags & ALIEN_FLAG_UNKD)) {
			if (ai->unk24 == 0xF) {
				ai->unk48 = 0xA0;
			} else if (ai->unk24 == 0x10 || ai->unk24 == 0x13) {
				ai->unk48 = 0;
			} else {
				ai->unk48 = 0x40;
			}
		}
		if (ai->unk24 == 1 || ai->unk24 == 0x1D) {
			D_80048194++;
		}
	}
}

// US func_80079F08_88EB8 (src: EXE, high)
// EU func_80079F38_89A18
s32 SetActiveObjectYPos(s32 arg0) {
	u8 typeIndex;
	s16 floorY;
	s16 hitY;
	u8 hitType;

	typeIndex = alienInstances[arg0].typeIndex;

	if (((ModAlienBaseType(alienInstances[arg0].typeIndex) == ALIEN_HEIGHT_OVERRIDE_SLOT) && (alienInstances[arg0].unk48 > 0)) || ((alienInstances[arg0].typeIndex == ALIEN_TYPE_BLACK_ADAM) && (alienInstances[arg0].unk24 == 5))) {
		return 0;
	}

	if ((alienInstances[arg0].flags & ALIEN_FLAG_X) == 0) {

		floorY = (s16) (GetTerrainHeightFixed(alienInstances[arg0].positionX, alienInstances[arg0].positionZ) >> 8);

		if (alienTypes[typeIndex].flags & 0x80000001) {
			func_8011DE60_12CE10(1);
		}

		hitType = (u8) func_8011E6FC_12D6AC(alienInstances[arg0].positionX, alienInstances[arg0].positionZ, &hitY);

		if (alienTypes[typeIndex].flags & 0x80000001) {
			func_8011DE60_12CE10(0);
		}

		if ((alienTypes[typeIndex].flags & (s32)0x80000000) && (hitType != 0xFF)) {
			if (alienInstances[arg0].positionY >= hitY) {
				floorY = hitY;
			}
		}

		if (alienTypes[typeIndex].flags & 0x81) {
			if ((currentLevel != LEVEL_SIBERIA) || (typeIndex != ALIEN_SIBERIA_SHARK)) {
				if (floorY < waterLevel) {
					floorY = (s16) waterLevel;
				}
			}
		}

		floorY += alienTypes[typeIndex].bodyHeight;
		if (((!(alienTypes[typeIndex].flags & 0x40)) && (alienInstances[arg0].positionY < floorY)) || !(alienTypes[typeIndex].flags & 0x841)) {
			alienInstances[arg0].positionY = floorY;
		}

		if (hitType != 0xFF) {
			if (alienTypes[typeIndex].flags & 0x10) {
				if ((alienInstances[arg0].positionY < (hitY - 0x32)) || !(alienTypes[typeIndex].flags & 0x80000001)) {
					if ((currentLevel != LEVEL_AMERICA) || ((typeIndex != ALIEN_AMERICA_BURROWER_2) && (typeIndex != ALIEN_AMERICA_BURROWER_1))) {
						return 1;
					}
				}
			}
		}

	}
	alienInstances[arg0].velocityY = 0;
	return 0;
}

/* Counts the aliens added to the active-object list D_8014D510, so a scan that only visits the
 * aliens listed at its start can tell when one has been added since. */
u32 alienActivationCount = 0;

/* One bit per allocated alien slot, set by func_8007956C_8851C and cleared by RemoveAlien. A slot
 * whose bit is clear is on the free stack, and its typeIndex is ALIEN_NULL. Scans over every slot
 * use it to skip free slots without loading them: alienInstances is 20 KB, so each slot read is a
 * data cache miss. */
u32 alienSlotUsed[8];

// US func_8007A198_89148 (src: GUESS, medium)
// EU func_8007A1C8_89CA8
s32 ForceAddActiveObject(s32 arg0)
{
	u8 sp2C;
	u8 sp2E;
	u8 sp2D;
	sp2D = alienInstances[arg0].typeIndex;
	SetActiveObjectYPos(arg0);
	func_80080510_8F4C0(arg0);
	if (alienTypes[sp2D].walkerTypeIndex != -1)
	{
		s8 slot = AllocateWalker(arg0, alienTypes[sp2D].walkerTypeIndex);
		alienInstances[arg0].flags &= ~7;
		alienInstances[arg0].flags |= (u32)(slot | 0x80000);
	}
	AddActiveObjectComponent(arg0);
	InitActiveHuman(arg0);
	alienInstances[arg0].flags |= (ALIEN_FLAG_ACTIVATION_PENDING | ALIEN_FLAG_IN_ACTIVE_LIST);
	alienActivationCount++;
	alienInstances[arg0].flags &= ~ALIEN_FLAG_ACTIVATION_PENDING;
	D_8014D510[D_8014ECCC] = arg0;
	D_8014ECCC++;
	return D_8014ECCC - 1;
}

// guess_addActiveObject Skipping seems to result in aliens with no physical presence
// US func_8007A2A0_89250 (src: GUESS, high)
// EU func_8007A2D0_89DB0
s32 AddActiveObject(s32 arg0)
{
	s16 pad;
	u8 sp34;

	sp34 = alienInstances[arg0].typeIndex;
	if (D_8014ECCC == 0x40)
	{
		return -1;
	}
	if (alienInstances[arg0].flags & (ALIEN_FLAG_ACTIVATION_PENDING | ALIEN_FLAG_IN_ACTIVE_LIST))
	{
		return -1;
	}
	D_8014D510[D_8014ECCC] = arg0;
	if (SetActiveObjectYPos(arg0) != 0)
	{
		return -1;
	}
	if (alienTypes[alienInstances[arg0].typeIndex].flags & 0x3E)
	{
		D_8014D304 = 0;
		if (ResolveAlienCollisions((u8)arg0, 0, 0) != 0)
		{
			return -1;
		}
	}
	if (AddActiveObjectComponent(arg0) == 0)
	{
		return -1;
	}
	if ((s8)alienTypes[sp34].walkerTypeIndex != (-1))
	{
		s8 slot;
		s32 new_var;

		slot = (s8)AllocateWalker((u8)arg0, (u8)alienTypes[sp34].walkerTypeIndex);
		if (slot == (-1))
		{
			FreeActiveObjectComponentTree(alienInstances[arg0].rootJointIndex);
			return -1;
		}
		new_var = slot | 0x80000;
		alienInstances[arg0].flags &= ~7;
		alienInstances[arg0].flags |= new_var;
	}
	if (alienTypes[sp34].flags & 0x02000000)
	{
		alienInstances[arg0].unk3C = CreateJetStreamEffect(0, 0, 0, 0, -0x3C, 0);
		alienInstances[arg0].unk3D = CreateJetStreamEffect(0, 0, 0, 0, -0x3C, 0);
	}
	InitActiveHuman(arg0);
	alienInstances[arg0].flags |= (ALIEN_FLAG_ACTIVATION_PENDING | ALIEN_FLAG_IN_ACTIVE_LIST);
	alienActivationCount++;
	D_8014D510[D_8014ECCC] = arg0;
	D_8014ECCC++;
	return D_8014ECCC - 1;
}

// US func_8007A4F8_894A8 (src: GUESS, medium)
s32 FreeActiveObject(s32 arg0)
{
	u8 alienIdx;
	alienIdx = D_8014D510[arg0];
	if (((u32)arg0) >= D_8014ECCC)
	{
		return 0;
	}
	if (!(alienInstances[alienIdx].flags & (ALIEN_FLAG_ACTIVATION_PENDING | ALIEN_FLAG_IN_ACTIVE_LIST)))
	{
		return 0;
	}
	alienInstances[alienIdx].flags &= ~(ALIEN_FLAG_ACTIVATION_PENDING | ALIEN_FLAG_IN_ACTIVE_LIST);
	if (alienInstances[alienIdx].flags & ALIEN_FLAG_WALKER_SLOT)
	{
		FreeWalker((s8)(alienInstances[alienIdx].flags & 7));
		alienInstances[alienIdx].flags &= ~ALIEN_FLAG_WALKER_SLOT;
	}
	if (alienTypes[alienInstances[alienIdx].typeIndex].flags & 0x02000000)
	{
		if (alienInstances[alienIdx].unk3C != 0xFB)
		{
			StopJetStreamEffect((u8)alienInstances[alienIdx].unk3C);
		}
		if (alienInstances[alienIdx].unk3D != 0xFB)
		{
			StopJetStreamEffect((u8)alienInstances[alienIdx].unk3D);
		}
	}
	if (alienInstances[alienIdx].typeIndex == ALIEN_TYPE_HUMAN)
	{
		if (!(alienInstances[alienIdx].flags & ALIEN_FLAG_UNKD))
		{
			alienInstances[alienIdx].unk48 = 0;
		}
		if ((alienInstances[alienIdx].unk24 == 1) || (alienInstances[alienIdx].unk24 == 0x1D))
		{
			D_80048194--;
		}
	}
	FreeActiveObjectComponentTree(alienInstances[alienIdx].rootJointIndex);
	D_8014ECCC--;
	D_8014D510[arg0] = D_8014D510[D_8014ECCC];
	return 1;
}

// US func_8007A6B4_89664 (src: GUESS, medium)
// EU func_8007A6E4_8A1C4
void MoveAlienToScreenEdge(u8 arg0)
{
	s32 pad0;
	s32 pad1;
	s32 cameraX;
	s32 startZ;
	s32 x;
	s32 z;
	s32 diffX;
	s32 diffZ;
	s32 absX;
	s32 absZ;
	s32 stepX;
	s32 stepZ;
	s32 i;
	u8 type;
	u8 stage;
	i = 0;
	if (currentLevel == LEVEL_AMERICA)
	{
		type = alienInstances[arg0].typeIndex;
		if ((type == ALIEN_AMERICA_BURROWER_2) || (type == ALIEN_AMERICA_BURROWER_1))
		{
			return;
		}
	}
	cameraX = loadWindowCenterX, startZ = alienInstances[arg0].positionZ, diffX = alienInstances[arg0].positionX - cameraX, diffZ = startZ - loadWindowCenterZ;

	absX = (-diffX) < diffX ? diffX : -diffX;
	absZ = ((-diffZ) < diffZ) ? diffZ : -diffZ;

	stepX = 0;
	if (absZ < absX)
	{
		if ((-diffX) > 0)
		{
			stepX = -0x100;
			stepZ = 0;
		}
		else
		{
			stepX = 0x100;
			stepZ = 0;
		}
	}
	else
	{
		if ((-diffZ) > 0)
		{
			stepZ = -0x100;
		}
		else
		{
			stepZ = 0x100;
		}
	}
	if (stepX != 0)
	{
		x = cameraX + stepX * (18 * 0.5 + GetObjectExtraDistance() / 0x100);
		z = startZ;
	}
	else if (stepZ != 0)
	{
		x = alienInstances[arg0].positionX;
		z = loadWindowCenterZ + stepZ * (18 * 0.5 + GetObjectExtraDistance() / 0x100);
	}
	alienInstances[arg0].positionX = x;
	alienInstances[arg0].previousX = x;
	alienInstances[arg0].positionZ = z;
	alienInstances[arg0].previousZ = z;
	if (currentShieldWallIndex == alienInstances[arg0].stage)
	{
		while (i < 10 && (IsPositionOutsideCurrentStageShieldWall(alienInstances[arg0].positionX, alienInstances[arg0].positionZ, alienTypes[alienInstances[arg0].typeIndex].collisionRadius) != 0 || IsAlienOnInvalidTile(arg0, alienInstances[arg0].typeIndex) != 0))
		{
			alienInstances[arg0].positionX -= stepX;
			alienInstances[arg0].positionZ -= stepZ;
			i++;
		}
	}
	else if (alienInstances[arg0].stage == 0xFF)
	{
		while (i < 10 && IsAlienOnInvalidTile(arg0, alienInstances[arg0].typeIndex) != 0)
		{
			alienInstances[arg0].positionX -= stepX;
			alienInstances[arg0].positionZ -= stepZ;
			if (!stepX)
			{
			}
			i++;
		}
	}
}

void func_8007AA0C_899BC(void)
{
	s32 i;
	s8 *p;
	D_8014ECCC = 0;
	D_8014ECC8 = 0;
	for (i = 0; i < 8; i++)
	{
		alienSlotUsed[i] = 0;
	}
	D_8014ECD0 = 0;
	D_80140AC4_14FA74 = 0;
	D_80048184 = -1;
	D_80048180 = 0;
	D_80048190 = 0;
	D_80048194 = 0;
	for (i = 0; i < 0xFF; i++)
	{
		alienInstances[i].typeIndex = 0;
		alienInstances[i].flags = 0;
		alienInstances[i].hitCounter = 0;
		D_8014D308[i] = i;
	}

	for (i = 0; i < 0x40; i++)
	{
		D_8014D510[i] = 0xFF;
	}

	p = D_8014EC50;
	i = 0;
	loop3:
	if (1)
	{
		p[1] = i + 1; p[2] = i + 2; p[3] = i + 3;
		p[0] = i;
		i += 4;
		p += 4;
	}

	if (i != 0x78)
	goto loop3;
}

// Skipping this stops aliens/humans moving
// part of main doGameplay loop - updateAliens?
void func_8007AAEC_89A9C(void)
{
	func_8007AF8C_89F3C();
	func_8007D690_8C640();
	ProcessAliens();
	func_8007FDD8_8ED88();
}

// called thru updateAliens? (func not named yet) as part of main doGameplay loop
// iterates through alieninstances to store counts of different alien groupings
// D_8014D408 is an ordered index of where each active alien is in AlienInstances- all humans appear consecutively at the beginning, then hcus, and so on
// each byte at D_8014D507/8/9/A store a cumulative count by category (s32 declaration seems wrong) 
// example use of these counts: failed Siberia 1 train mission iterates through the D_8014D507 instances only, to turn humans into zombies

void func_8007AF8C_89F3C(void)
{
	/* Sorts the slots into D_8014D408: humans (A), HCUs (B), combat aliens (C) and shield
	 * generators and the like (D). A free slot's typeIndex is ALIEN_NULL, so only its unk24 is
	 * loaded, and the second pass reuses the classes found by the first. */
	u8 slotClass[0xFF];
	s32 countTypeA = 0; // humans/zombies
	s32 countTypeB = 0; // HCUs and Mental HCUs
	s32 countTypeC = 0; // all other alien types between 3 and 23, and 33+
	s32 countTypeD = 0; // types 24-31
	s32 idx;
	u8 typeIndex;

	for (idx = 0; idx < 0xFF; idx++)
	{
		typeIndex = ALIEN_SLOT_USED(idx) ? alienInstances[idx].typeIndex : ALIEN_NULL;
		if ((typeIndex == ALIEN_TYPE_HUMAN) && (alienInstances[idx].unk24 != 0x13)) // note there is actually no case 0x13 in the human behavior func anyway
		{
			slotClass[idx] = 1;
			countTypeA++;
		}
		else if ((typeIndex == ALIEN_TYPE_HCU) || (typeIndex == ALIEN_MENTAL_HCU))
		{
			slotClass[idx] = 2;
			countTypeB++;
		}
		else if (((typeIndex >= ALIEN_FIRST_COMBAT_TYPE) && (typeIndex < ALIEN_SHIELD_GENERATOR)) || (typeIndex >= ALIEN_FIRST_EXTENDED_TYPE))
		{
			slotClass[idx] = 3;
			countTypeC++;
		}
		else if ((typeIndex >= ALIEN_SHIELD_GENERATOR) && (typeIndex < ALIEN_MENTAL_HCU))
		{
			slotClass[idx] = 4;
			countTypeD++;
		}
		else
		{
			slotClass[idx] = 0;
		}
	}

	D_8014D507 = countTypeA;
	D_8014D508 = D_8014D507 + countTypeB;
	D_8014D509 = D_8014D508 + countTypeC;
	D_8014D50A = D_8014D509 + countTypeD;
	for (idx = 0; idx < 0xFF; idx++)
	{
		switch (slotClass[idx])
		{
		case 1:
			D_8014D408[D_8014D507 - countTypeA--] = idx;
			break;
		case 2:
			D_8014D408[D_8014D508 - countTypeB--] = idx;
			break;
		case 3:
			D_8014D408[D_8014D509 - countTypeC--] = idx;
			break;
		case 4:
			D_8014D408[D_8014D50A - countTypeD--] = idx;
			break;
		}
	}
}

void func_8007B170_8A120(s32 arg0) {
	if (arg0 == -1) {
		return;
	}
	do {
		func_800039D0_45D0((Unk80052B40 *)&D_8014DD50[arg0], (Unk80052B40 *)&D_8014DD50[arg0].unk6, NULL, matrixCursor);
		matrixCursor += 1;
		if (D_8014DD50[arg0].unkC != -1) {
			func_8007B170_8A120(D_8014DD50[arg0].unkC);
		}
		arg0 = D_8014DD50[arg0].unkD;
	} while (arg0 != -1);
}

/* Never called: takes the place of debug printing and an unused function removed above, keeping the
 * code after it in place. */
#pragma GLOBAL_ASM("src/overlay_gameplay/outside/884C0_pad_debug.s")

void func_8007B370_8A320(u8 arg0) {
	s16 scale;
	s16 scaling[3];
	s16 position[3];
	f32 sinValue;
	u8 typeIndex;

	if (alienInstances[arg0].unk48 < 0xF) {
		sinValue = (f32)((f64)(f32)sins((u16)(u32)((f32)(alienInstances[arg0].unk48 << 0xE) / 15.0f)) * (1.0 / 32768.0));
	} else {
		sinValue = (f32)((f64)(f32)sins((u16)(u32)((f32)((-alienInstances[arg0].unk48 << 14) + 0x50000) / 5.0f)) * (1.0 / 32768.0));
	}

	typeIndex = alienInstances[arg0].typeIndex;
	scale = alienTypes[typeIndex].collisionRadius;
	if (typeIndex == ALIEN_TYPE_PROCESSOR) {
		scale = (s16)(s32)((f64)scale * 1.5);
	}

	scaling[0] = scale * 10;
	scaling[0] = (f32)scaling[0] * sinValue;
	scaling[1] = scaling[0] / 2;
	scaling[2] = scaling[0];
	position[0] = (s16)(alienInstances[arg0].positionX / 4);
	position[1] = (s16)(alienInstances[arg0].positionY / 4);
	position[2] = (s16)(alienInstances[arg0].positionZ / 4);

	gSPDisplayList(displayListCursor++, (Gfx *)&D_80031230);
	gDPSetTextureLUT(displayListCursor++, G_TT_NONE);
	gDPLoadTextureBlock(displayListCursor++, D_50327B0 + ((D_80052A8C & 7) << 8), G_IM_FMT_IA, G_IM_SIZ_8b, 16, 16, 0, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, 4, 4, G_TX_NOLOD, G_TX_NOLOD);
	gSPTexture(displayListCursor++, 0x1000, 0x1000, 0, G_TX_RENDERTILE, G_ON);
	gDPSetCombineMode(displayListCursor++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
	gDPSetRenderMode(displayListCursor++, G_RM_AA_ZB_XLU_SURF, G_RM_NOOP2);

	if (alienInstances[arg0].unk48 != 0) {
		func_800039D0_45D0((Unk80052B40 *)position, NULL, (Unk80052B40 *)scaling, matrixCursor);

		gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);

		gDPSetPrimColor(displayListCursor++, 0, 0, 0xC8, 0xC8, 0xFF, (u32)(128.0f * sinValue));

		gSPDisplayList(displayListCursor++, (Gfx *)&D_50332A0);
		gSPPopMatrix(displayListCursor++, G_MTX_MODELVIEW);
	}

	gSPDisplayList(displayListCursor++, (Gfx *)&D_80031200);
	gDPSetCombineMode(displayListCursor++, G_CC_SHADE, G_CC_PASS2);
	gDPSetTextureLUT(displayListCursor++, G_TT_RGBA16);
	gDPPipeSync(displayListCursor++);
}

/* Callers discard the word result; its return metadata is required. */
s32 func_8007B9CC_8A97C(u8 arg0) {
	u8 typeIndex;
	Unk80052B40 sp70;
	Unk80052B40 sp68;
	Unk80052B40 sp60;
	s32 sp5C;
	AlienType *type;
	s16 yOffset;
	u8 color[3];
	Vec2_S16 ground;
	Gfx *model;
	AlienInstance *inst;

	typeIndex = alienInstances[arg0].typeIndex;
	sp60 = D_8013C23C_14B1EC;
	sp5C = alienInstances[arg0].rootJointIndex;

	if (typeIndex == ALIEN_BOSS) {
		color[0] = 0xFF;
		color[1] = 0xFF;
		color[2] = 0xFF;
		ground.x = alienInstances[arg0].positionX;
		ground.z = alienInstances[arg0].positionZ;

		if (currentLevel == LEVEL_AMERICA) {
			yOffset = GetTerrainHeightFixed(alienInstances[arg0].positionX, alienInstances[arg0].positionZ) >> 8;
			func_800B2354_C1304(&ground.x, color, (((yOffset - alienInstances[arg0].positionY) + 0x4B0) / 600.0f) * 256.0f, (((yOffset - alienInstances[arg0].positionY) + 0x4B0) / 600.0f) * 800.0f);
		} else {
			func_800B2354_C1304(&ground.x, color, 0x100, 0x320);
		}
	}

	sp70.unk0 = alienInstances[arg0].positionX >> 2;
	sp70.unk2 = alienInstances[arg0].positionY >> 2;
	sp70.unk4 = alienInstances[arg0].positionZ >> 2;
	sp68.unk0 = 0x4000 - alienInstances[arg0].facing;
	sp68.unk2 = alienInstances[arg0].roll + alienInstances[arg0].rollOffset;
	sp68.unk4 = alienInstances[arg0].pitch + alienInstances[arg0].pitchOffset;

	if (!(alienInstances[arg0].flags & 0x40000000) && (alienTypes[typeIndex].flags & 0x80)) {
		sp68.unk2 = (s16)(((f32)sins((D_80052A8C & 31) << 11) * (1.0 / 32768.0)) * 512.0) + sp68.unk2;
		sp68.unk4 = (s16)(((f32)coss(((D_80052A8C + 12) & 31) << 11) * (1.0 / 32768.0)) * 512.0) + sp68.unk4;
	}

	type = &alienTypes[typeIndex];
	if (alienInstances[arg0].flags & 0x80000000) {
		func_800038E0_44E0();
	}

	if ((typeIndex != ALIEN_HCU) && (typeIndex != ALIEN_MENTAL_HCU)) {
		yOffset = alienInstances[arg0].modelYOffset;
		sp60.unk2 += yOffset;
		if (!(type->flags & 0x4000)) {
			sp60.unk0 -= yOffset;
			sp60.unk4 -= yOffset;
		}
	}

	{
		// Mod: new alien types are drawn at their own size
		const ModAlienLook *modLook = ModGetAlienLook(typeIndex);
		if ((modLook != NULL) && (modLook->scale16 != 16)) {
			s32 scale16 = modLook->scale16;

			if ((modLook->swell != 0) && (alienInstances[arg0].flags & ALIEN_FLAG_DEAD)) {
				scale16 += ((MOD_QUEEN_SWELL_FRAMES - alienInstances[arg0].unk2C) * modLook->swell) / MOD_QUEEN_SWELL_FRAMES;
			}
			sp60.unk0 = (sp60.unk0 * scale16) >> 4;
			sp60.unk2 = (sp60.unk2 * scale16) >> 4;
			sp60.unk4 = (sp60.unk4 * scale16) >> 4;
		}
		if (modLook != NULL) {
			sp70.unk2 += modLook->raise >> 2;
		}
	}

	if ((typeIndex != ALIEN_HCU) && (typeIndex != ALIEN_MENTAL_HCU)) {
		func_800039D0_45D0(&sp70, &sp68, &sp60, matrixCursor);
	} else {
		func_800039D0_45D0(&sp70, &sp68, &D_800311A0, matrixCursor);
	}

	setRandomSeed(D_80052A8C);
	if ((alienInstances[arg0].flags & ALIEN_FLAG_DEAD) && (gameplayMode != GAMEPLAY_MODE_PAUSE_MENU)) {
		inst = &alienInstances[arg0];
		sp68.unk2 = (func_800038E0_44E0() / 64) + inst->roll + inst->rollOffset;
		sp68.unk4 = (func_800038E0_44E0() / 64) + inst->pitch + inst->pitchOffset;
	}

	gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);

	gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor), G_MTX_NOPUSH | G_MTX_MUL | G_MTX_MODELVIEW);

	if (sp5C != -1) {
		gSPSegment(displayListCursor++, 0x07, osVirtualToPhysical(matrixCursor + 1));
	}

	func_8007B170_8A120(sp5C);

	model = type->modelDL;
	if ((typeIndex == ALIEN_PROCESSOR) && (alienInstances[arg0].flags & ALIEN_FLAG_DEAD) && (alienInstances[arg0].flags & ALIEN_FLAG_UNKG)) {
		model = D_50509D8;
	}

	gSPDisplayList(displayListCursor++, model);
}

// US func_8007BEC0_8AE70 e.g. humans
void DrawComplexObjectShadows(void)
{
	s32 i;
	u8 new_var;
	u8 typeIndex;
	s16 sp58Buf;
	AlienInstance *inst;
	if (!D_8014ECD0)
	{
		return;
	}
	for (i = 0; i < D_8014ECCC; i++)
	{

		new_var = D_8014D510[i];
		inst = &alienInstances[new_var];
		if (!(inst->flags & ALIEN_FLAG_ACTIVATION_PENDING) || (inst->flags & ALIEN_FLAG_WALKER_SLOT))
		{
			if (currentLevel == LEVEL_GREECE && inst->typeIndex == ALIEN_GREECE_GUN_FLEA_2)
			{
				if (!(inst->flags & ALIEN_FLAG_UNKF))
				{
					continue;
				}
			}
			if (currentLevel == LEVEL_AMERICA)
			{
				if (inst->typeIndex == ALIEN_AMERICA_BURROWER_2)
				{
					continue;
				}
				if (inst->typeIndex == ALIEN_AMERICA_BURROWER_1)
				{
					continue;
				}
			}
			if (func_8011E6FC_12D6AC(inst->positionX, inst->positionZ, &sp58Buf) != -1)
			{
				continue;
			}
			if (inst->flags & ALIEN_FLAG_IN_VIEW)
			{
				typeIndex = inst->typeIndex;
				func_800E988C_F883C(inst, &alienTypes[typeIndex], &sp58Buf);
			}
		}
	}
}

// US func_8007C044_8AFF4
void DrawComplexObjects(void) {
	s32 i;
	s16 animIndex;
	s16 drewType1 = 0;
	s16 drewType2Or20 = 0;
	Unk80052B40 rotation;
	AlienRenderScales scales;
	Unk80052B40 smallScale;
	Unk80052B40 fullScale;
	Unk80052B40 position;
	u8 alienId;
	f32 four = 4.0f;
	s32 swappedTexture;
	s32 lod;
	f32 distance;
	s16 colorOffset;
	s32 typeNumber;
	s32 drawId; /* Current human state, then the final model ID. */

	rotation = D_8013C244_14B1F4;
	scales = D_8013C24C_14B1FC;
	smallScale = D_8013C260_14B210;
	fullScale = D_8013C268_14B218;
	swappedTexture = 0;

	gSPClearGeometryMode(displayListCursor++, G_LIGHTING);
	gDPSetTextureLUT(displayListCursor++, G_TT_RGBA16);
	gDPSetRenderMode(displayListCursor++, G_RM_FOG_SHADE_A, G_RM_AA_ZB_OPA_SURF2);
	gDPSetCombineMode(displayListCursor++, G_CC_SHADE, G_CC_PASS2);
	gSPTexture(displayListCursor++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_OFF);

	for (i = 0; i < D_8014ECCC; i++) {
		u8 typeIndex;
		const ModAlienLook *modLook;

		alienId = D_8014D510[i];

		if (!(alienInstances[alienId].flags & 0x200) || (alienInstances[alienId].flags & 0x80000)) {

			typeIndex = alienInstances[alienId].typeIndex;
			typeNumber = typeIndex;
			if (typeIndex == ALIEN_NULL) {
				continue;
			}

			if ((D_80052ACA != GAME_PHASE_BOSS) &&
				(IsAlienInCameraCone(alienInstances[alienId].positionX, alienInstances[alienId].positionZ, (alienTypes[typeIndex].collisionRadius + 0x100) & 0xFFFF,
				(s16)D_80052B2C->unk0, (s32)D_80052B2C->unk8, 0x4000 - cameraViewYaw) == 0)) {
				alienInstances[alienId].flags &= ~ALIEN_FLAG_IN_VIEW;
				continue;
			}

			alienInstances[alienId].flags |= ALIEN_FLAG_IN_VIEW;
			if (typeNumber == 1) {
				drewType1 = 1;
				continue;
			}

			if ((typeNumber == 2) || (typeNumber == 0x20)) {
				drewType2Or20 = 1;
				continue;
			}

			if (alienTypes[typeIndex].flags & 0x200000) {
				guLookAtReflect(matrixCursor, &D_8014D550[i], D_80047954, D_80047958, D_8004795C, alienInstances[alienId].positionX / four, alienInstances[alienId].positionY / four, alienInstances[alienId].positionZ / four, 0.0f, 1.0f, 0.0f);

				gSPLookAt(displayListCursor++, &D_8014D550[i]);
				gSPLightColor(displayListCursor++, LIGHT_1, 0xFFFFFFFF);
				gSPLightColor(displayListCursor++, LIGHT_2, 0x808080FF);
			}

			if (rotation.unk0) { }
			if (rotation.unk2) { }
			if (alienTypes[typeIndex].flags & 0x10000) {
				gSPSetGeometryMode(displayListCursor++, G_LIGHTING);
			}

			modLook = ModGetAlienTint(typeIndex);
			if (alienInstances[alienId].flags & ALIEN_FLAG_HIT_FLASH) {
				SetObjectFlashFog(0xFF, 0x32, 0);
			} else if (modLook != NULL) {
				// Mod: new alien types get a partial colour tint through the fog, like the hit flash but weaker
				if ((currentLevel == LEVEL_JAVA) && (typeIndex == MOD_JAVA_ASH_QUEEN)) {
					// A stronger tint that glows like embers, from black to its colour and back about every 3 seconds
					s32 glow = (sins((D_80052A8C + alienId * 9) * 0x400) + 0x8000) >> 8;

					gDPSetFogColor(displayListCursor++, (modLook->r * glow) >> 8, (modLook->g * glow) >> 8, (modLook->b * glow) >> 8, 0xFF);
					gSPFogPosition(displayListCursor++, 0, 1200);
				} else {
					gDPSetFogColor(displayListCursor++, modLook->r, modLook->g, modLook->b, 0xFF);
					if ((currentLevel == LEVEL_COMET) && (typeIndex == MOD_COMET_WHITE_LEECH)) {
						gSPFogPosition(displayListCursor++, 150, 1550); // stronger, as its body is dark
					} else {
						gSPFogPosition(displayListCursor++, 500, 2850);
					}
				}
			}

			if (typeNumber == 0x12) {
				func_800EF9F0_FE9A0(alienId);
			} else {
				func_8007B9CC_8A97C(alienId);
			}

			if ((alienInstances[alienId].flags & ALIEN_FLAG_HIT_FLASH) || (modLook != NULL)) {
				SetWorldFog();
			}

			if (alienTypes[typeIndex].flags & 0x10000) {
				gSPClearGeometryMode(displayListCursor++, G_LIGHTING);
			}

			if ((alienTypes[typeIndex].flags & 0x40000) && (alienInstances[alienId].unk48 != 0) && !(alienInstances[alienId].flags & ALIEN_FLAG_DEAD)) {
				func_8007B370_8A320(alienId);
			}
		}
	}

	gSPMatrix(displayListCursor++, K0_TO_PHYS(&D_80031160), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);

	if (drewType1 != 0) {
		gDPPipeSync(displayListCursor++);
		gSPClearGeometryMode(displayListCursor++, G_CULL_BACK);
		gSPSetGeometryMode(displayListCursor++, G_LIGHTING);
		gSPNumLights(displayListCursor++, 1);
		gSPLight(displayListCursor++, D_8013BD40_14ACF0, 1);
		gSPLight(displayListCursor++, D_8013BD38_14ACE8, 2);
		gDPSetTextureLUT(displayListCursor++, G_TT_NONE);
		gDPSetTextureImage(displayListCursor++, G_IM_FMT_RGBA, G_IM_SIZ_8b, 16, D_5041480);
		gDPSetTile(displayListCursor++, G_IM_FMT_RGBA, G_IM_SIZ_8b, 0, 0x40, G_TX_LOADTILE, 0, G_TX_NOMIRROR | G_TX_WRAP, 4, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_WRAP, 4, G_TX_NOLOD);
		gDPLoadSync(displayListCursor++);
		gDPLoadBlock(displayListCursor++, G_TX_LOADTILE, 0, 0, 511, 512);
		gDPTileSync(displayListCursor++);
		gDPSetTile(displayListCursor++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 4, 0x40, 2, 0, G_TX_NOMIRROR | G_TX_WRAP, 4, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_WRAP, 4, G_TX_NOLOD);
		gDPSetTileSize(displayListCursor++, 2, 0, 0, 60, 60);
		gDPSetTile(displayListCursor++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 4, 0, 1, 0, G_TX_NOMIRROR | G_TX_WRAP, 4, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_WRAP, 4, G_TX_NOLOD);
		gDPSetTile(displayListCursor++, G_IM_FMT_RGBA, G_IM_SIZ_8b, 0, 0, G_TX_LOADTILE, 0, G_TX_NOMIRROR | G_TX_WRAP, 4, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_WRAP, 4, G_TX_NOLOD);
		gDPSetTileSize(displayListCursor++, 1, 0, 0, 60, 60);

		for (i = 0; i < D_8014D507; i++) {

			alienId = D_8014D408[i];

			if (((alienInstances[alienId].flags & 0x600) == 0) || (alienInstances[alienId].unk24 == 0x13)) { continue; }
			if (!(alienInstances[alienId].flags & 0x10000000)) { continue; }

			gDPPipeSync(displayListCursor++);

			if ((alienInstances[alienId].unk24 == 1) || (alienInstances[alienId].unk24 == 0x1D)) {
				if (swappedTexture == 0) {
					gDPSetTextureImage(displayListCursor++, G_IM_FMT_RGBA, G_IM_SIZ_8b, 16, D_5041880);
					gDPSetTile(displayListCursor++, G_IM_FMT_RGBA, G_IM_SIZ_8b, 0, 0x40, G_TX_LOADTILE, 0, G_TX_NOMIRROR | G_TX_WRAP, 4, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_WRAP, 4, G_TX_NOLOD);
					gDPLoadSync(displayListCursor++);
					gDPLoadBlock(displayListCursor++, G_TX_LOADTILE, 0, 0, 511, 512);
					gDPTileSync(displayListCursor++);
					gDPSetTile(displayListCursor++, G_IM_FMT_RGBA, G_IM_SIZ_8b, 0, 0, G_TX_LOADTILE, 0, G_TX_NOMIRROR | G_TX_WRAP, 4, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_WRAP, 4, G_TX_NOLOD);
					swappedTexture = 1;
				}

				gDPSetTextureImage(displayListCursor++, G_IM_FMT_RGBA, G_IM_SIZ_8b, 16, D_5041680);
			} else {
				if (swappedTexture == 1) {
					gDPSetTextureImage(displayListCursor++, G_IM_FMT_RGBA, G_IM_SIZ_8b, 16, D_5041480);
					gDPSetTile(displayListCursor++, G_IM_FMT_RGBA, G_IM_SIZ_8b, 0, 0x40, G_TX_LOADTILE, 0, G_TX_NOMIRROR | G_TX_WRAP, 4, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_WRAP, 4, G_TX_NOLOD);
					gDPLoadSync(displayListCursor++);
					gDPLoadBlock(displayListCursor++, G_TX_LOADTILE, 0, 0, 511, 512);
					gDPTileSync(displayListCursor++);
					gDPSetTile(displayListCursor++, G_IM_FMT_RGBA, G_IM_SIZ_8b, 0, 0, G_TX_LOADTILE, 0, G_TX_NOMIRROR | G_TX_WRAP, 4, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_WRAP, 4, G_TX_NOLOD);
					swappedTexture = 0;
				}

				gDPSetTextureImage(displayListCursor++, G_IM_FMT_RGBA, G_IM_SIZ_8b, 16, &D_5040A80[((alienId % 5) << 1) << 8]);
			}

			gDPLoadSync(displayListCursor++);
			gDPLoadBlock(displayListCursor++, G_TX_LOADTILE, 0, 0, 511, 512);

			position.unk0 = alienInstances[alienId].positionX;
			position.unk2 = alienInstances[alienId].positionY;
			position.unk4 = alienInstances[alienId].positionZ;
			rotation.unk0 = 0x4000 - alienInstances[alienId].direction;

			distance = sqrtf(SQ(position.unk0 - (D_80047954 * four)) + SQ(position.unk2 - (D_80047958 * four)) + SQ(position.unk4 - (D_8004795C * four)));

			if (distance < 550.0f) {
				lod = 0;
			} else if (distance < 900.0f) {
				lod = 1;
			} else if (distance < 1300.0f) {
				lod = 2;
			} else {
				lod = 3;
			}

			if (alienInstances[alienId].flags & 0x100000) {
				animIndex = 0x40;
				drawId = alienInstances[alienId].unk24;
			} else {
				if ((alienInstances[alienId].flags & 0x40000000) || (typeNumber = alienInstances[alienId].unk24, drawId = typeNumber, typeNumber == 3) || (typeNumber == 4) || (typeNumber == 0x1D)) {
					drawId = alienInstances[alienId].unk24;
					animIndex = ((((u32)alienId + D_80052A8C) & 0xE) >> 1) + 0x10;
				} else if (alienInstances[alienId].flags & 0x4000) {
					animIndex = 0x40;
				} else if ((drawId | 0) == 1) {
					animIndex = ((((u32)alienId + D_80052A8C) & 0x1C) >> 2) + 0x38;
				} else if (alienInstances[alienId].positionY < (waterLevel - 0x1E)) {
					animIndex = ((((u32)alienId + D_80052A8C) & 0xE) >> 1) + 0x30;
				} else {
					if (alienInstances[alienId].speed * alienInstances[alienId].speed) { }
					if (alienInstances[alienId].speed == 0x40) {
						animIndex = (((u32)alienId + D_80052A8C) / 3U) & 7;
					} else if (((alienInstances[alienId].flags & 0x8000) && (alienInstances[alienId].flags & 0x20)) || ((drawId | 0) == 0x10)) {
						if (gameplayMode != GAMEPLAY_MODE_PAUSE_MENU) {
							alienInstances[alienId].animCounter++;
						}
						if (alienInstances[alienId].animCounter == 0x20) {
							alienInstances[alienId].animCounter = 0x10;
						}
						animIndex = (alienInstances[alienId].animCounter / 2) + 0x18;
						drawId = alienInstances[alienId].unk24;
					} else if (alienInstances[alienId].speed == 0) {
						animIndex = 0;
					} else if ((alienInstances[alienId].unk26 == 0) || (typeNumber != 0)) {
						animIndex = ((((u32)alienId + D_80052A8C) & 0xE) >> 1) + 8;
					} else {
						animIndex = ((((u32)alienId + D_80052A8C) & 0xE) >> 1) + 0x28;
					}
				}

			}
			if (rotation.unk0) { }
			if ((drawId == 0x14) || (drawId == 4) || (drawId == 0xB) || (drawId == 0xC)) {
				func_800039D0_45D0(&position, &rotation, &smallScale, matrixCursor);
			} else {
				func_800039D0_45D0(&position, &rotation, &fullScale, matrixCursor);
			}

			gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_PUSH | G_MTX_MUL | G_MTX_MODELVIEW);

			if (alienInstances[alienId].flags & ALIEN_FLAG_HIT_FLASH) {
				SetObjectFlashFog(0xFF, 0xFF, 0xFF);
			}

			gSPDisplayList(displayListCursor++, (Gfx *)D_8013BD50_14AD00[lod][animIndex]);

			if (alienInstances[alienId].flags & ALIEN_FLAG_HIT_FLASH) {
				SetWorldFog();
			}

			gSPPopMatrix(displayListCursor++, G_MTX_MODELVIEW);
		}

		gSPSetGeometryMode(displayListCursor++, G_CULL_BACK);
	}

	gDPPipeSync(displayListCursor++);
	gDPSetTextureLUT(displayListCursor++, G_TT_NONE);

	if (drewType2Or20 != 0) {
		gSPDisplayList(displayListCursor++, (Gfx *)D_80031230);
		gDPSetTextureImage(displayListCursor++, G_IM_FMT_IA, G_IM_SIZ_16b, 16, K0_TO_PHYS(&D_503CF60[(((u32)D_80052A8C % 7) << 1) << 8]));
		gDPSetRenderMode(displayListCursor++, G_RM_AA_ZB_XLU_SURF, G_RM_AA_ZB_XLU_SURF2);
		gSPSetGeometryMode(displayListCursor++, G_LIGHTING);

		for (i = D_8014D507; i < D_8014D508; i++) {

			alienId = D_8014D408[i];

			if ((alienInstances[alienId].typeIndex == ALIEN_NULL) || ((alienInstances[alienId].flags & 0x600) == 0)) {
				continue;
			}
			if (!(alienInstances[alienId].flags & 0x10000000)) {
				continue;
			}

			drawId = alienId;
			distance = 1.0f;
			if (alienInstances[alienId].flags & 0x100000) {
				colorOffset = -0x30;
			} else if (alienInstances[alienId].flags & 0x4000) {
				colorOffset = alienInstances[alienId].unk2C * 8;
			} else {
				colorOffset = ((((f32)sins((u16)((alienId + D_80052A8C) << 13))) * (1.0 / 32768.0)) * 32.0);
			}

			rotation.unk0 = D_800311A0.unk0; rotation.unk2 = D_800311A0.unk2; rotation.unk4 = D_800311A0.unk4;
			D_800311A0.unk2 += colorOffset;
			D_800311A0.unk0 -= colorOffset >> 1;
			D_800311A0.unk4 -= colorOffset >> 1;

			if (alienInstances[alienId].typeIndex == ALIEN_MENTAL_HCU) {
				distance = (3 - alienInstances[alienId].unk26) * 0.5;
			}

			if (alienInstances[alienId].flags & ALIEN_FLAG_HIT_FLASH) {
				gSPLightColor(displayListCursor++, LIGHT_1, 0xFFFFFFFF);
				gSPLightColor(displayListCursor++, LIGHT_2, 0x7F7F7FFF);
			} else {

				if (alienInstances[alienId].typeIndex == ALIEN_MENTAL_HCU) {
					gSPLightColor(displayListCursor++, LIGHT_1, 0xE50020FF);

					gSPLightColor(displayListCursor++, LIGHT_2, 0x7F0010FF);
				} else {
					gSPLightColor(displayListCursor++, LIGHT_1, 0x80E580FF);

					gSPLightColor(displayListCursor++, LIGHT_2, 0x407F40FF);
				}
			}

			D_800311A0.unk0 = (f32)D_800311A0.unk0 * distance;
			D_800311A0.unk2 = (f32)D_800311A0.unk2 * distance;
			D_800311A0.unk4 = (f32)D_800311A0.unk4 * distance;
			func_8007B9CC_8A97C(drawId);
			D_800311A0.unk0 = rotation.unsignedComponents[0];
			D_800311A0.unk2 = rotation.unsignedComponents[1];
			D_800311A0.unk4 = rotation.unsignedComponents[2];
		}

		gSPDisplayList(displayListCursor++, (Gfx *)D_80031200);
		gSPClearGeometryMode(displayListCursor++, G_LIGHTING);
	}

	for (i = 0xFF; i--; ) {
		if (alienInstances[i].flags & ALIEN_FLAG_HIT_FLASH) {
			alienInstances[i].flags &= ~ALIEN_FLAG_HIT_FLASH;
		}
	}
}

// Disable and aliens don't spawn visibly (show on radar tho)
// US func_8007D424_8C3D4 (src: GUESS, high)
// EU func_8007D454_8CF34
void ProcessAliens(void) {
	s32 idx;
	AlienInstance *inst;
	u8 typeIndex;
	s32 flags;
	u8 idxU8;
	s32 dx;
	s32 dz;
	void (*tickCallback)(u8);

	idx = D_80052A8C & 3;
	if (idx >= 0xFF) return;
	inst = &alienInstances[idx];
	do {
		do {
			if (!ALIEN_SLOT_USED(idx)) break;
			typeIndex = inst->typeIndex;
			if (typeIndex == ALIEN_NULL) break;
			flags = inst->flags;
			if ((flags & 0x100000) && !(flags & 0x600)) {
				if ((typeIndex == ALIEN_HUMAN) && ((inst->unk24 == 3) || (inst->unk24 == 4) || (inst->unk24 == 0x1D))) {
					func_800AB8CC_BA87C(idx);
				} else {
					RemoveAlien(idx);
				}
			}
			if (flags & 0x200000) {
				func_80087AFC_96AAC(idx);
				break;
			}
			if (flags & 0x600) break;
			idxU8 = idx;
			if ((inst->stage == 0xFF) || (currentShieldWallIndex == inst->stage)) {
				inst->previousX = inst->positionX;
				inst->previousY = inst->positionY;
				inst->previousZ = inst->positionZ;
				if (inst->hitCounter != 0) inst->hitCounter = 0;
				func_8008030C_8F2BC(idxU8);
				if (!(inst->collisionFlags & 1) && !(inst->flags & ALIEN_FLAG_UNK5)) {
					func_8008199C_9094C(idxU8);
					inst->desiredDirection = func_80081390_90340(idxU8);
				}
				tickCallback = alienTypes[typeIndex].tickCallback;
				if (tickCallback != NULL) tickCallback(idxU8);
			}
			dx = inst->positionX - loadWindowCenterX;
			dz = inst->positionZ - loadWindowCenterZ;
			if ((dx < -0x8FF - GetObjectExtraDistance()) || (dx >= 0x900 + GetObjectExtraDistance()) ||
				(dz < -0x8FF - GetObjectExtraDistance()) || (dz >= 0x900 + GetObjectExtraDistance())) {
				if ((D_80052ACA != GAME_PHASE_BOSS) || (typeIndex < ALIEN_BOSS)) {
					if (!(alienTypes[typeIndex].flags & 0x08000000)) break;
				}
			}
			if (AddActiveObject(idx) == -1) MoveAlienToScreenEdge(idx);
		} while (0);
		idx += 4;
		inst = &alienInstances[idx];
	} while (idx < 0xFF);
}

// AI - Iterates alienInstances via D_8014D510/D_8014ECCC, updating flags and ground using GetTerrainHeightFixed.
void func_8007D690_8C640(void) {
	u8 typeIndex;
	u8 normalizedIndex;
	u8 state;
	u32 activeIndex;
	s32 alienIndex;
	s32 flags;
	s32 spinDirection;
	s16 groundHeight;
	int workValue;
	s32 deltaX;
	s32 deltaZ;
	s32 deltaY;
	s32 radius;
	f32 bobScale;
	s32 distance;
	s32 signX;
	s32 absX;
	s32 signZ;
	s32 absZ;
	s32 stackPad;
	int helperTemp;
	s32 indexSnapshot[1];

	workValue = D_8014ECCC;
	activeIndex = 0;
	if (workValue != 0) {
		do {

			alienIndex = D_8014D510[activeIndex];

			typeIndex = alienInstances[alienIndex].typeIndex;
			if (typeIndex == ALIEN_NULL) {
				if (FreeActiveObject(activeIndex) != 0) {
					activeIndex = (activeIndex - 1) & 0xFF;
				}
				workValue = D_8014ECCC;
				continue;
			}

			flags = alienInstances[alienIndex].flags;
			if (flags & 0x600) {
				alienInstances[alienIndex].previousX = alienInstances[alienIndex].positionX;
				alienInstances[alienIndex].previousY = alienInstances[alienIndex].positionY;
				alienInstances[alienIndex].previousZ = alienInstances[alienIndex].positionZ;

				if (flags & 0x200) {
					if (!(D_80052A8C & 3) || (D_80052ACA == GAME_PHASE_BOSS)) {
						alienInstances[alienIndex].flags &= ~ALIEN_FLAG_ACTIVATION_PENDING;
					} else {
						continue;
					}
				}
				{
					if (alienInstances[alienIndex].hitCounter) {
						alienInstances[alienIndex].hitCounter = alienInstances[alienIndex].hitCounter - 1;
					}
					if (alienInstances[alienIndex].pitchOffset) {
						alienInstances[alienIndex].pitchOffset = ((f64) alienInstances[alienIndex].pitchOffset * 0.95);
					}
					if (alienInstances[alienIndex].rollOffset) {
						alienInstances[alienIndex].rollOffset = ((f64) alienInstances[alienIndex].rollOffset * 0.95);
					}

					if (!(alienInstances[alienIndex].flags & ALIEN_FLAG_DEAD)) {

						if (!(alienTypes[typeIndex].flags & 0x20000)) {

							helperTemp = alienTypes[typeIndex].flags == 0;
							spinDirection = helperTemp;
							if (spinDirection & 0x4000) {

								workValue = alienTypes[typeIndex].collisionRadius;
								bobScale = 4.0f;
								if (workValue >= 0x65) {
									bobScale = (f32) (bobScale * ((((f64) (workValue - 0x64)) / 50.0) + ((long) 1.0)));
								}
							} else {
								bobScale = 0.0f;
							}

							D_8014DD50[alienInstances[alienIndex].rootJointIndex].unk2 = ((f64) D_8014DD50[alienInstances[alienIndex].rootJointIndex].unk2 -
								((f64) (alienInstances[alienIndex].modelYOffset * bobScale) * 0.25));
							alienInstances[alienIndex].modelYOffset = (((f64) (f32) sins(((alienIndex * 9) + D_80052A8C) << 10) * (1.0 / 32768.0)) * 4.0);
							D_8014DD50[alienInstances[alienIndex].rootJointIndex].unk2 = (((f64) (alienInstances[alienIndex].modelYOffset * bobScale) * 0.25) +
								(f64) D_8014DD50[alienInstances[alienIndex].rootJointIndex].unk2);
						}
					}

					if ((alienInstances[alienIndex].stage == 0xFF) || (currentShieldWallIndex == alienInstances[alienIndex].stage) || (alienInstances[alienIndex].flags & ALIEN_FLAG_DEAD)) {

						if (alienTypes[typeIndex].flags & 0x80000001) {
							func_8011DE60_12CE10(1);
						} else {
							func_8011DE60_12CE10(0);
						}

						normalizedIndex = alienIndex;
						func_800800E4_8F094(normalizedIndex + (indexSnapshot[0] = alienIndex) * 0);

						if ((flags & 0x40000000) || ((alienTypes[typeIndex].flags & 0x800) != 0)) {

							workValue = 0x70;

							if ((waterLevel >= alienInstances[alienIndex].positionY) && (D_80052ACA != GAME_PHASE_BOSS)) {
								workValue = 0x20;
							}
							alienInstances[alienIndex].velocityY -= workValue;

							if (alienTypes[typeIndex].flags & 0x8000) {

								if (alienInstances[alienIndex].pitch < 0x3E80) {
									alienInstances[alienIndex].pitch += 0x3E8;
								}

								if (alienIndex > 0) {
									workValue = 1;
								} else {
									if (alienIndex < 0) {
										spinDirection = -1;
									} else {
										spinDirection = 0;
									}
									workValue = (spinDirection = spinDirection) * 0 + spinDirection;
								}
								alienInstances[alienIndex].roll = (workValue * alienInstances[alienIndex].pitch) >> 3;
							}

							if ((alienInstances[alienIndex].flags & ALIEN_FLAG_Y) || (D_80052ACA == GAME_PHASE_BOSS)) {
								groundHeight = (s16) (GetTerrainHeightFixed(alienInstances[alienIndex].positionX, alienInstances[alienIndex].positionZ) >> 8);
							} else {
								func_8011E6FC_12D6AC(alienInstances[alienIndex].positionX, alienInstances[alienIndex].positionZ, &groundHeight);
							}

							if (!(alienTypes[typeIndex].flags & 1) && !(flags & 0x100000)) {
								groundHeight += alienTypes[typeIndex].bodyHeight;
							}

							if ((alienInstances[alienIndex].positionY < waterLevel) && (waterLevel < alienInstances[alienIndex].previousY) && (D_80052ACA != GAME_PHASE_BOSS)) {
								func_800E0E9C_EFE4C(alienInstances[alienIndex].positionX, alienInstances[alienIndex].positionZ, alienTypes[typeIndex].collisionRadius * 2);
							}

							if (alienInstances[alienIndex].positionY < (groundHeight - (alienInstances[alienIndex].velocityY >> 5))) {
								alienInstances[alienIndex].flags &= ~ALIEN_FLAG_FALL;
								alienInstances[alienIndex].positionY = groundHeight;
								if (!(alienTypes[typeIndex].flags & 0x04000000)) {
									alienInstances[alienIndex].pitch = 0;
									alienInstances[alienIndex].speed = 0;
									alienInstances[alienIndex].velocityY = 0;
									alienInstances[alienIndex].direction = alienInstances[alienIndex].facing;
								}
							}
						} else if (alienTypes[typeIndex].flags & 0x40) {
							helperTemp = GetTerrainHeightFixed(alienInstances[alienIndex].positionX, alienInstances[alienIndex].positionZ);
							groundHeight = (helperTemp >> 8) + alienTypes[typeIndex].bodyHeight;
							if (alienInstances[alienIndex].positionY < groundHeight) {
								alienInstances[alienIndex].positionY = groundHeight;
							}
						} else if (alienTypes[typeIndex].flags & 0x80) {
							alienInstances[alienIndex].positionY = alienTypes[typeIndex].bodyHeight + waterLevel;

						} else if (!(alienTypes[typeIndex].flags & 1) && !(alienInstances[alienIndex].flags & (ALIEN_FLAG_NO_TERRAIN_SNAP | ALIEN_FLAG_DEAD))) {
							func_80080510_8F4C0(normalizedIndex);
						}
						if (flags & 0x100000) {

							if ((typeIndex == ALIEN_HUMAN) && ((state = alienInstances[alienIndex].unk24, (state == 3)) || (state == 4) || (state == 0x1D))) {
								func_800AB8CC_BA87C(normalizedIndex);
							}

							alienInstances[alienIndex].unk2C -= 1;
							if ((alienInstances[alienIndex].positionY < (waterLevel - 0x64)) && (typeIndex != ALIEN_PROCESSOR) && !(alienTypes[typeIndex].flags & 0x10000080)) {

								if (alienInstances[alienIndex].flags & 0x80000) {
									func_800F3190_102140(alienInstances[alienIndex].flags & 7);
								}
								alienInstances[alienIndex].flags &= ~ALIEN_FLAG_WALKER_SLOT;
								CreateColoredExplosionEffect(alienInstances[alienIndex].positionX, alienInstances[alienIndex].positionY, alienInstances[alienIndex].positionZ, (u16) alienTypes[typeIndex].collisionRadius, 0);
								RemoveAlien(alienIndex);
								workValue = D_8014ECCC;
								continue;
							} else {

								if (alienTypes[typeIndex].onDeath != NULL) {
									alienTypes[typeIndex].onDeath(normalizedIndex);
								} else {
									func_80089EB4_98E64(normalizedIndex, 0x28, 0, 2, 0);
								}

								if (alienInstances[alienIndex].flags & ALIEN_FLAG_WALKER_SLOT) {
									alienInstances[alienIndex].facing = alienInstances[alienIndex].direction;
								}

								if (alienInstances[alienIndex].unk2C <= 0) {
									if (func_800B325C_C220C((s8) (alienInstances[alienIndex].positionX >> 8), (s8) (alienInstances[alienIndex].positionZ >> 8), 0x1000) == 0) {
										helperTemp = GetTerrainHeightFixed(alienInstances[alienIndex].positionX, alienInstances[alienIndex].positionZ);
										if (((helperTemp >> 8) + 0x64) >= alienInstances[alienIndex].positionY) {

											if (alienTypes[alienInstances[alienIndex].typeIndex].collisionRadius >= 0x96) {
												func_800B8D80_C7D30(alienInstances[alienIndex].positionX, alienInstances[alienIndex].positionZ, 0, 1);
											} else if (alienTypes[alienInstances[alienIndex].typeIndex].collisionRadius >= 0x64) {
												func_800B8D80_C7D30(alienInstances[alienIndex].positionX, alienInstances[alienIndex].positionZ, 0, 0);
											}
										}
									}
									RemoveAlien(alienIndex);
								}
							}

							workValue = D_8014ECCC;
							continue;
						} else if (flags & 0x200000) {
							func_80087AFC_96AAC(normalizedIndex);

							workValue = D_8014ECCC;
							continue;
						} else {
							if ((alienTypes[typeIndex].flags & 0x40000) && (D_80048180 == 0)) {

								deltaX = ((alienInstances[alienIndex].positionX - D_80052B34->positionX) * 3) >> 2;
								deltaY = alienInstances[alienIndex].positionY - D_80052B34->positionY;
								deltaZ = ((alienInstances[alienIndex].positionZ - D_80052B34->positionZ) * 3) >> 2;
								distance = (s32) sqrtf((f32) ((deltaX * deltaX) + (deltaY * deltaY) + (deltaZ * deltaZ)));
								radius = alienTypes[typeIndex].collisionRadius;
								if (typeIndex == ALIEN_PROCESSOR) {
									radius = (s32) ((f64) radius * 1.5);
								}

								if (distance < (vehicleTypes[D_80052B34->typeIndex].collisionRadius + radius)) {
									if (deltaX > 0) {
										signX = 1;
									} else {
										if (deltaX < 0) {
											helperTemp = -1;
										} else {
											helperTemp = 0;
										}
										signX = helperTemp;
									}

									absX = (deltaX >= 0) ? deltaX : -deltaX;

									if (deltaZ > 0) {
										signZ = 1;
									} else {
										if (deltaZ < 0) {
											helperTemp = -1;
										} else {
											helperTemp = 0;
										}
										signZ = helperTemp;
									}

									absZ = (deltaZ >= 0) ? deltaZ : -deltaZ;
									func_80102D00_111CB0(D_80052B34,
										(f32) ((1.0 - (f64) (absX / distance)) * (f64) (signX * -8)),
										0,
										(f32) ((1.0 - (f64) (absZ / distance)) * (f64) (signZ * -8)));

									if (alienInstances[alienIndex].unk48 == 0) {
										alienInstances[alienIndex].unk48 = 0x14;
									}
									if (D_80052B34->typeIndex == VEHICLE_ADAM) {
										playerStateFlags |= PLAYER_STATE_FLAG_WALL_COLLISION;
									}
								}

								if (alienInstances[alienIndex].unk48 != 0) {
									func_80137468_146418(alienIndex, 0x15);
									alienInstances[alienIndex].unk48--;
								}
							}

							if ((currentLevel == LEVEL_JAVA) && (typeIndex != ALIEN_HUMAN) && !(((u16)indexSnapshot[0] + D_80052A8C) & 0xF) && (func_800BC5DC_CB58C((s16) alienIndex) != 0)) {
								workValue = D_8014ECCC;
								continue;
							} else {
								if (!(alienInstances[alienIndex].flags & (ALIEN_FLAG_FALL | ALIEN_FLAG_FACING_LOCKED)) && (typeIndex != ALIEN_HUMAN)) {
									alienInstances[alienIndex].facing = alienInstances[alienIndex].direction;
								}
								if (!(alienInstances[alienIndex].collisionFlags & 1) && !(alienInstances[alienIndex].flags & ALIEN_FLAG_UNK5)) {
									func_8008199C_9094C(normalizedIndex);
									alienInstances[alienIndex].desiredDirection = func_80081390_90340(normalizedIndex);
								}
								if (flags & 0x01000000) {

									if (alienInstances[alienIndex].unk2C > 0) {
										alienInstances[alienIndex].unk2C = alienInstances[alienIndex].unk2C - 1;
									}

									deltaX = alienInstances[alienIndex].positionX - alienInstances[alienInstances[alienIndex].parentIndex].positionX;
									deltaZ = alienInstances[alienIndex].positionZ - alienInstances[alienInstances[alienIndex].parentIndex].positionZ;

									if (D_80052ACA == GAME_PHASE_BOSS) {
										if (alienInstances[alienIndex].collisionFlags & 1) {
											func_80088760_97710(&alienInstances[alienIndex]);
											func_80124B5C_133B0C(alienInstances[alienIndex].positionX, alienInstances[alienIndex].positionY, alienInstances[alienIndex].positionZ, 0x3E8, 0x100);
										}
										if (((deltaX * deltaX) + (deltaZ * deltaZ)) >= 0x27101) {
											func_80084D80_93D30(normalizedIndex);
										}
									} else {
										if (alienInstances[alienIndex].collisionFlags & 1) {
											func_80088760_97710(&alienInstances[alienIndex]);
											func_80124B5C_133B0C(alienInstances[alienIndex].positionX, alienInstances[alienIndex].positionY, alienInstances[alienIndex].positionZ, 0x50, 0x100);
										} else {
											alienInstances[alienIndex].speed = alienTypes[typeIndex].defaultSpeed;
										}
										if (((deltaX * deltaX) + (deltaZ * deltaZ)) >= 0x49DA5) {
											func_80084D80_93D30(normalizedIndex);
										}
									}
								} else {
									alienTypes[typeIndex].updateCallback(normalizedIndex);
								}

							}
						}
					} {
						if (!(alienTypes[typeIndex].flags & 1)) {

							if (!(alienInstances[alienIndex].flags & 0x60000000)) {

								if (alienInstances[alienIndex].positionY < (alienInstances[alienIndex].previousY - 0x32)) {
									alienInstances[alienIndex].positionY = alienInstances[alienIndex].previousY;
									alienInstances[alienIndex].flags = alienInstances[alienIndex].flags | ALIEN_FLAG_FALL;
								}
							}
						}

						if ((D_80052ACA == GAME_PHASE_BOSS) || (alienInstances[alienIndex].flags & ALIEN_FLAG_DEAD) || (gameplayMode == GAMEPLAY_MODE_LEVEL_START_CUTSCENE) || (gameplayMode == GAMEPLAY_MODE_UNKB)) {
							workValue = D_8014ECCC;
							continue;
						} else {

							deltaX = alienInstances[alienIndex].positionX - loadWindowCenterX;
							deltaZ = alienInstances[alienIndex].positionZ - loadWindowCenterZ;
							if (alienTypes[typeIndex].flags & 0x08000000) {
								workValue = D_8014ECCC;
								continue;
							} else if (((deltaX < -0xA00 - GetObjectExtraDistance()) || (deltaX >= 0xA01 + GetObjectExtraDistance()) ||
										(deltaZ < -0xA00 - GetObjectExtraDistance()) || (deltaZ >= 0xA01 + GetObjectExtraDistance())) && !(D_80052A8C & 3)) {
								if (FreeActiveObject(activeIndex) != 0) {
									activeIndex = (activeIndex - 1) & 0xFF;
								}
								alienInstances[alienIndex].positionX = alienInstances[alienIndex].previousX;
								alienInstances[alienIndex].positionY = alienInstances[alienIndex].previousY;
								alienInstances[alienIndex].positionZ = alienInstances[alienIndex].previousZ;
							}
						}
					}

				}
			}
			workValue = D_8014ECCC;

		} while ((activeIndex = (activeIndex + 1) & 0xFF) < workValue);
	}

	func_8011DE60_12CE10(0);
}


s32 func_8007E500_8D4B0(EntityInstance *arg0, EntityType *arg1, EntityInstance *arg2, EntityType *arg3)
{
	s32 var_a0;
	s32 var_a1;
	s32 var_v1;
	s32 var_a2;
	s32 dist;
	s32 dx = arg0->posX - arg2->posX;
	s32 dy = arg0->posY - arg2->posY;
	s32 dz = arg0->posZ - arg2->posZ;
	s32 limit = arg1->unkC + arg3->unkC + 2;

	/* Distance drops the low bit of each axis before taking the square root.
	 * Keep the original calculation if the squared sum could overflow. */
	if ((dx > limit || dx < -limit || dz > limit || dz < -limit) &&
	    (u32)(dx + 0xD100) <= 0x1A200 && (u32)(dy + 0xD100) <= 0x1A200 &&
	    (u32)(dz + 0xD100) <= 0x1A200) {
		return 0;
	}
	if ((arg1->unk16 & 0xF) != 1 && (arg3->unk16 & 0xF) != 1)
	{
		dist = func_80084F00_93EB0(arg0, arg2);
	}
	else
	{
		dist = func_80084E54_93E04(arg0, arg2);
	}
	if (dist < 0)
	{
		var_a1 = 0;
		return var_a1;
	}
	var_a0 = arg1->unk38;
	var_a1 = arg0->posY;
	var_v1 = arg2->posY;
	var_a2 = arg3->unk38; 

	if (arg1->unk16 & 0x10)
	{
		var_a1 -= var_a0;
		var_a0 *= 2;
	}
	if (arg3->unk16 & 0x10)
	{
		var_v1 -= var_a2;
		var_a2 *= 2;
	}
	if (((dist < (arg1->unkC + arg3->unkC)) &&
		((var_v1 + var_a2) >= var_a1)) &&
		((var_a1 + var_a0) >= var_v1))
	{
		return 1;
	}
	return 0;
}

// AI - Picks alienTypes/vehicleTypes via arg1->unkD/unk1A, saves/restores unk8, calls func_8007E500_8D4B0.
s32 func_8007E608_8D5B8(AlienInstance *arg0, EntityInstance *arg1) {
	EntityType *type0 = (EntityType *)&alienTypes[arg0->typeIndex];
	EntityType *type1;

	if (arg1->unkD == -2) {
		type1 = (EntityType *)&vehicleTypes[arg1->typeIndex];
	} else {
		type1 = (EntityType *)&alienTypes[arg1->typeIndex];
	}

	return func_8007E500_8D4B0((EntityInstance *)arg0, type0, arg1, type1);
}

s32 func_8007E734_8D6E4(AlienInstance *arg0, s16 arg1)
{
	s16 var_a3;
	s16 temp_v0;
	s16 absDiff;
	s32 magnitude;
	temp_v0 = arg1 - arg0->direction;
	if ((arg0->typeIndex < ALIEN_FIRST_COMBAT_TYPE) || (arg0->typeIndex == ALIEN_MENTAL_HCU))
	{
		if (temp_v0 <= 0)
		{
			arg0->direction = arg1 - 0x4000;
			arg0->facing = arg0->direction;
			return 1;
		}
		return 0;
	}
	if (arg0->flags & (ALIEN_FLAG_TARGET_PT | ALIEN_FLAG_TARGET_VEHICLE | ALIEN_FLAG_TARGET_OBJ))
	{
		var_a3 = arg0->desiredDirection;
	}
	else
	{
		var_a3 = arg0->direction;
	}
	if (arg0->flags & (ALIEN_FLAG_FALL | ALIEN_FLAG_DEAD))
	{
		arg0->collisionFlags |= 2;
	}
	if (((temp_v0 < 0) && (arg0->speed > 0)) || ((temp_v0 > 0) && (arg0->speed < 0)))
	{
		arg0->speed = 0;
	}
	temp_v0 = arg1 - var_a3;
	if (((temp_v0 > 0) && (arg0->speed >= 0)) || ((temp_v0 < 0) && (arg0->speed < 0)))
	{
		return 1;
	}
	arg0->collisionFlags |= 2;
	magnitude = BH_ABS(var_a3 - arg1);
	if (magnitude < 0x4000)
	{
		if (((s16)(arg0->direction - arg1)) < 0)
		{
			arg0->desiredDirection = arg1 + 0x800;
		}
		else
		{
			arg0->desiredDirection = arg1 - 0x800;
		}
	}
	else
	{
		arg1 += 0x8000;
		if (((s16)(arg0->direction - arg1)) < 0)
		{
			arg0->desiredDirection = arg1 + 0x800;
		}
		else
		{
			arg0->desiredDirection = arg1 - 0x800;
		}
	}
	temp_v0 = alienTypes[arg0->typeIndex].turnRate;
	if (temp_v0 != 0)
	{
		absDiff = arg0->desiredDirection - arg0->direction;
		magnitude = BH_ABS(absDiff);
		arg0->collisionCounter = (magnitude / temp_v0) + 0x1E;
	}
	else
	{
		arg0->collisionCounter = 1;
	}
	return 1;
}

void func_8007E980_8D930(AlienInstance *arg0, s16 arg1, s16 arg2) {
	s16 diffA;
	s16 diffB;
	s32 absA;
	s16 chosen;
	s32 absB;
	s16 chosenDiff;
	s32 negative;
	s16 heading;

	if ((arg0->typeIndex < ALIEN_FIRST_COMBAT_TYPE) || (arg0->typeIndex == ALIEN_MENTAL_HCU)) {
		arg0->direction = (arg1 + arg2) / 2;
		if ((&arg2)[0] >= (&arg1)[0]) {
			arg0->direction += 0x8000;
		}
		arg0->facing = arg0->direction;
		return;
	}

	heading = arg0->direction;
	if (heading < 0x4000) { }
	diffA = heading;
	diffA -= arg1;
	if (diffA < 0x4000) { }
	if (diffA < 0x4000) { }
	if (diffA < 0x4000) { }
	if (diffA < 0x4000) { }
	negative = -diffA;
	if (heading * heading != negative) { }
	diffB = arg2;
	diffB -= heading;
	if (diffB < 0x4000) { }
	absA = negative < diffA ? diffA : negative;
	negative = -diffB;
	absB = negative < diffB ? diffB : negative;

	chosen = arg2;
	if (absA < absB) {
		chosen = arg1;
		chosenDiff = diffA;
	} else {
		chosenDiff = diffB;
	}

	if (chosenDiff < 0) {
		func_8007E734_8D6E4(arg0, chosen);
	}
	arg0->speed = 0;

	if (chosen == arg1) {
		arg0->desiredDirection = chosen - 0x4800;
	} else {
		arg0->desiredDirection = chosen + 0x4800;
	}

	arg0->collisionFlags |= 2;

	chosen = alienTypes[arg0->typeIndex].turnRate;
	if (chosen != 0) {
		diffA = arg0->desiredDirection - arg0->direction;
		absB = BH_ABS(diffA);
		if (absB < 0) { }
		arg0->collisionCounter = (absB / chosen) + 0x1E;
	} else {
		arg0->collisionCounter = 1;
	}
}

s32 func_8007EB74_8DB24(AlienInstance *arg0, AlienInstance *arg1)
{
	s32 pad0;
	s32 pad1;
	s32 pad2;
	s16 angle;
	s32 pad3;
	s32 pad4;
	s32 ret;
	s32 pad5;
	s32 flags;
	s32 signA;
	s32 signB;
	u8 typeIndex;
	ret = 1;
	pad4 = (arg0->positionX - arg1->positionX);
	pad5 = (arg0->positionZ - arg1->positionZ);
	angle = Atan2s(-pad5, pad4);
	if ((s8)arg0->rootJointIndex != (-2))
	{
		typeIndex = arg0->typeIndex;
		if (typeIndex != ALIEN_BOSS)
		{
			if (arg1 == ((AlienInstance *)D_80052B34))
			{
				flags = arg0->flags;
				if ((flags & 0x08000000) && (!(flags & 0x20000)))
				{
					return 1;
				}
			}
			if (alienTypes[typeIndex].flags & 1)
			{
				signB = 1;
				signA = 1;
				if ((arg1->positionY - arg0->positionY) < 0)
				{
					signB = -1;
				}
				else
				{
					signB = 1;
				}
				if (arg0->velocityY < 0)
				{
					signA = -1;
				}
				else
				{
					signA = 1;
				}
				if (signA == signB)
				{
					arg0->velocityY = 0;
				}
			}
			ret = func_8007E734_8D6E4(arg0, angle);
		}
	}
	if ((s8)arg1->rootJointIndex != (-2))
	{
		typeIndex = arg1->typeIndex;
		if (typeIndex != ALIEN_BOSS)
		{
			if (((arg0 == ((AlienInstance *)D_80052B34)) && (arg1->flags & ALIEN_FLAG_PLAYER)) && (!(arg0->flags & ALIEN_FLAG_FOLLOWER_SLOT)))
			{
				return 1;
			}
			if (alienTypes[typeIndex].flags & 1)
			{
				signB = 1;
				signA = 1;
				if ((arg0->positionY - arg1->positionY) < 0)
				{
					signB = -1;
				}
				else
				{
					signB = 1;
				}
				if (arg1->velocityY < 0)
				{
					signA = -1;
				}
				else
				{
					signA = 1;
				}
				if (signA == signB)
				{
					arg1->velocityY = 0;
				}
			}
			func_8007E734_8D6E4(arg1, angle + 0x8000);
		}
	}
	return ret;
}

void func_8007ED9C_8DD4C(u8 arg0)
{
  alienInstances[arg0].positionX = alienInstances[arg0].previousX;
  alienInstances[arg0].positionY = alienInstances[arg0].previousY;
  alienInstances[arg0].positionZ = alienInstances[arg0].previousZ;
  if ((alienInstances[arg0].flags & ALIEN_FLAG_WALKER_SLOT) && (alienInstances[arg0].flags & (ALIEN_FLAG_ACTIVATION_PENDING | ALIEN_FLAG_IN_ACTIVE_LIST)))
  {
	ForceWalker(
		alienInstances[arg0].flags & 7,
		alienInstances[arg0].positionX,
		alienInstances[arg0].positionZ);
  }
  alienInstances[arg0].targetY = alienInstances[arg0].positionY;
}

void func_8007EE24_8DDD4(u8 arg0) {
	AlienInstance *inst = &alienInstances[arg0];
	s32 mode = inst->flags;
	inst->positionX = inst->previousX;
	inst->positionZ = inst->previousZ;
	if ((mode & 0x80000) && (mode & 0x600))
	{
		inst->positionZ = inst->previousZ;
		ForceWalker(mode & 7, inst->positionX, inst->positionZ);
	}
}

// AI - Resolves an alien's collisions with terrain, vehicles and other aliens (recursing up to 8 deep); with arg2 == 0 it only tests and returns 1 on a hit. The game's debug text calls it CheckWithOthers.
// US func_8007F0E8_8E098 (src: GUESS, high)
// EU func_8007F118_8EBF8
s32 ResolveAlienCollisions(u8 arg0, u8 arg1, u8 arg2) {
	u8 selfIndex;
	u8 typeIndex;
	u8 i = 0;
	u8 soundId = 0xFF;
	u8 vehIndex;
	u8 otherTypeIndex;
	s16 xA;
	s16 zA;
	s16 xB;
	s16 zB;
	u8 new_var2;
	s32 scratch;
	s32 recurseFlag;
	s32 moved;
	AlienInstance *other;
	s32 collisionCheck;
	u8 *new_var;
	AlienType *otherType;

	selfIndex = arg0;
	typeIndex = alienInstances[arg0].typeIndex;
	collisionCheck = (recurseFlag = 0);
	moved = 0;

	if (alienInstances[arg0].collisionFlags & 0x80) {
		return 0;
	}
	new_var = &alienInstances[arg0].collisionFlags;

	D_8014D304++;
	if (D_8014D304 >= 9) {
		alienInstances[arg0].collisionFlags |= 0x80;
	}

	new_var2 = otherTypeIndex;
	if ((((alienInstances[arg0].positionX != alienInstances[arg0].previousX) || (alienInstances[arg0].positionY != alienInstances[arg0].previousY)) || (alienInstances[arg0].positionZ != alienInstances[arg0].previousZ)) || (arg2 == ((0x1A == new_var2) * 0))) {

		if (alienTypes[typeIndex].flags & 0x20) {
			collisionCheck = func_800836D0_92680(selfIndex, &xA, &zA);
			}

		if (alienTypes[typeIndex].flags & 0x10) {

			if (alienTypes[typeIndex].flags & 0x80000001) {
				func_8011DE60_12CE10(1);
			}

			moved = func_800831A4_92154(selfIndex, &xB, &zB, &soundId);

			if (alienTypes[typeIndex].flags & 0x80000001) {
				func_8011DE60_12CE10(0);
			}

			if ((u32)soundId != 0xFF) {
				if (-alienInstances[arg0].speed < alienInstances[arg0].speed) {
					otherType = (AlienType *)alienInstances[arg0].speed;
				} else {
					otherType = (AlienType *)-alienInstances[arg0].speed;
				}

				scratch = ((alienTypes[alienInstances[arg0].typeIndex].rushDamage * ((s32)otherType + 1)) / 200) >> 5;
				if ((u32)soundId != 0) {
					func_8011BEA0_12AE50(soundId, scratch);
				}
			}
		}

		if ((collisionCheck != 0) || (moved != 0)) {
			if (collisionCheck == 0) {
				xA = xB;
				zA = zB;
			}

			if (moved != 0) {
				if ((s16)(xB - xA) < 0) {
					xA = xB;
				}
				if ((s16)(zB - zA) > 0) {
					zA = zB;
				}
			}

			func_8007E980_8D930(&alienInstances[arg0], xA, zA);

			if (arg2 == 0) {
				if ((currentLevel != LEVEL_AMERICA) || ((typeIndex != ALIEN_AMERICA_BURROWER_2) && (typeIndex != ALIEN_AMERICA_BURROWER_1))) {
					return 1;
				}
			} else {
				func_8007ED9C_8DD4C(arg0);
				recurseFlag = 1;
			}

			alienInstances[arg0].collisionFlags |= 4;
		}
	}

	if ((alienTypes[typeIndex].flags & 8) && ((alienInstances[arg0].positionX != alienInstances[arg0].previousX) || (alienInstances[arg0].positionY != alienInstances[arg0].previousY) || (alienInstances[arg0].positionZ != alienInstances[arg0].previousZ) || (arg2 == 0))) {
		while (i < D_80158FE0) {

			vehIndex = D_80158F00[i];
			if ((&vehicleInstances[vehIndex] == D_80052B34) && ((D_801591AC == 6) || (D_80048180 != 0) || (alienInstances[arg0].flags & ALIEN_FLAG_DEAD))) {
				i++;
				continue;
			}

			if (func_8007E608_8D5B8(&alienInstances[arg0], (AlienInstance *)&vehicleInstances[vehIndex]) != 0) {
				UpdateVehicleCornerOffsets(&vehicleInstances[vehIndex]);
				if (func_8010E684_11D634(&vehicleInstances[vehIndex], &alienInstances[arg0]) != 0) {
					if ((typeIndex < ALIEN_FIRST_COMBAT_TYPE) || (typeIndex == ALIEN_MENTAL_HCU)) {
						func_80080D98_8FD48(arg0, vehIndex);
						i++;
						continue;
					}

					scratch = func_8007EB74_8DB24(&alienInstances[arg0], (AlienInstance *)&vehicleInstances[vehIndex]);
					if (arg2 == 0) {
						if ((currentLevel != LEVEL_AMERICA) || ((typeIndex != ALIEN_AMERICA_BURROWER_2) && (typeIndex != ALIEN_AMERICA_BURROWER_1))) {
							return 1;
						}
					} else if (D_8014ECD8 == vehIndex) {
						alienInstances[arg0].collisionFlags |= 0x80;
					} else {
						D_8014ECD8 = vehIndex;
						recurseFlag = 1;
						if (scratch != ((0x1A == vehIndex) * 0)) {
							func_8007ED9C_8DD4C(arg0);
						}
					}

					if (&vehicleInstances[vehIndex] == D_80052B34) {
						alienInstances[arg0].collisionFlags |= 8;
						if (D_800475F0 >= 0x33) {
							func_80083EF4_92EA4(&alienInstances[arg0], D_80052B34, -0x63C0, alienInstances[arg0].direction);
						}
					}
				}
			}
			i++;
		}
	}

	if (arg1) { }
	if ((!((*new_var) & 0x80)) && (alienTypes[typeIndex].flags & 4)) {
		while ((u32)arg1 < D_8014ECCC) {
			i = D_8014D510[arg1];
			other = &alienInstances[i];
			otherTypeIndex = other->typeIndex;
			otherType = &alienTypes[otherTypeIndex];
			if ((u32)otherType * 0) {}

			if (((!(otherType->flags & 4)) || (i == arg0)) || ((&alienInstances[i])->collisionFlags & 0x80)) {
				arg1++;
				continue;
			}

			if ((((ALIEN_PROCESSOR == otherTypeIndex) || ((otherTypeIndex >= ALIEN_BOSS) && (otherTypeIndex < ALIEN_MENTAL_HCU))) && (alienInstances[arg0].flags & ALIEN_FLAG_X)) || (((ALIEN_PROCESSOR == typeIndex) || ((typeIndex >= ALIEN_BOSS) && (typeIndex < ALIEN_MENTAL_HCU))) && ((&alienInstances[i])->flags & ALIEN_FLAG_X))) {
				arg1++;
				continue;
			}

			if (func_8007E608_8D5B8(&alienInstances[arg0], other) != 0) {

			if (((typeIndex == ALIEN_MUTANT) && (otherType->flags & 0xC1)) || ((otherTypeIndex == ALIEN_MUTANT) && (otherType->flags & 0xC1))) {
				if (typeIndex == ALIEN_MUTANT) {
					func_80088760_97710(other);
				} else {
					func_80088760_97710(&alienInstances[arg0]);
				}
			} else {

			func_8007EB74_8DB24(&alienInstances[arg0], other);
			if (arg2 == 0) {
				if (0) { }
				return 1;
			}

			recurseFlag = 1;

			if (alienInstances[arg0].flags & ALIEN_FLAG_FALL) {
				if (((alienInstances[arg0].positionY < other->positionY) && (alienInstances[arg0].velocityY > 0)) || (((&alienInstances[i])->positionY < alienInstances[arg0].positionY) && (alienInstances[arg0].velocityY < 0))) {
					alienInstances[arg0].velocityY = 0;
				}
			}
			func_8007ED9C_8DD4C(arg0);

			if ((&alienInstances[i])->flags & ALIEN_FLAG_FALL) {
				if ((((&alienInstances[i])->positionY < alienInstances[arg0].positionY) && ((&alienInstances[i])->velocityY > 0)) || ((alienInstances[arg0].positionY < (&alienInstances[i])->positionY) && ((&alienInstances[i])->velocityY < 0))) {
					(&alienInstances[i])->velocityY = 0;
				}
			}
			func_8007ED9C_8DD4C(i);

			D_8014ECD4 = selfIndex;
			ResolveAlienCollisions(i, 0, arg2);
			D_8014ECD4 = -1;
			if (i) { }
			if (D_8014ECD4 == i) {
				alienInstances[arg0].collisionFlags |= 0x80;
			}
			}
			}
			arg1++;
		}
	}

	if (recurseFlag != 0) {
		ResolveAlienCollisions(selfIndex, 0, arg2);
	}
	D_8014D304--;
	return recurseFlag;
}


// US func_8007F9C8_8E978 (src: GUESS, medium)
// EU func_8007F9F8_8F4D8
s32 IsAlienOnInvalidTile(u8 arg0, u8 arg1) {
	s16 var_v1 = -1;

	if (alienTypes[arg1].flags & 1) {
		return 0;
	}
	if (alienTypes[arg1].flags & 2) {
		var_v1 = func_80082A98_91A48(arg0);
	} else if (alienTypes[arg1].flags & 0x10000080) {
		var_v1 = func_80082CA0_91C50(arg0);
	}
	if (var_v1 != -1) {
		return 1;
	}
	if (((u32)(alienTypes[arg1].flags & 0x180000)) >> 0x13 < 3) {
		var_v1 = func_80082B30_91AE0(arg0);
	}
	if (var_v1 == -1 && !(alienTypes[arg1].flags & 0x20000000)) {
		var_v1 = func_80082C04_91BB4(arg0);
	}
	if (var_v1 != -1) {
		return 1;
	}
	return 0;
}

s32 func_8007FB08_8EAB8(u8 arg0, u8 arg1) {
	s16 result;

	result = -1;
	if (alienTypes[arg1].flags & 1) {
		return 0;
	}
	if (alienTypes[arg1].flags & 2) {
		result = func_80082A98_91A48(arg0);
	} else if (alienTypes[arg1].flags & 0x10000080) {
		result = func_80082CA0_91C50(arg0);
	}
	if (result != -1) {
		if (alienInstances[arg0].waterCounter == 0) {
			func_8007E734_8D6E4(&alienInstances[arg0], result);
			func_8007EE24_8DDD4(arg0);
			alienTypes[arg1].flags;
			alienInstances[arg0].collisionFlags |= 4;
			if (alienTypes[arg1].flags & 2) {
				result = func_80082A98_91A48(arg0);
			} else if (alienTypes[arg1].flags & 0x10000080) {
				result = func_80082CA0_91C50(arg0);
			}
			if (result != -1) {
				alienInstances[arg0].waterCounter = 1;
			}
			return 1;
		}
		else if (alienInstances[arg0].flags & (ALIEN_FLAG_ACTIVATION_PENDING | ALIEN_FLAG_IN_ACTIVE_LIST)) {
			alienInstances[arg0].waterCounter++;
			if (arg1 == 1) {
				if (alienInstances[arg0].waterCounter >= 0x201) {
					func_80088760_97710(&alienInstances[arg0]);
				}
			} else if ((alienInstances[arg0].waterCounter >= 0x33) || (alienTypes[arg1].flags & 0x10000080)) {
				func_80088760_97710(&alienInstances[arg0]);
			}
			return 1;
		}
	} else {
		if (((u32)(alienTypes[arg1].flags & 0x180000)) >> 0x13 < 3) {
			result = func_80082B30_91AE0(arg0);
		}
		if (result == -1) {
			if (!(alienTypes[arg1].flags & 0x20000000)) {
				result = func_80082C04_91BB4(arg0);
			}
		}
		if (result != -1) {
			func_8007E734_8D6E4(&alienInstances[arg0], result);
			func_8007EE24_8DDD4(arg0);
			alienInstances[arg0].collisionFlags |= 4;
			return 1;
		}
	}
	return 0;
}

void func_8007FDD8_8ED88(void)
{
	s32 i;
	u8 typeIdx;
	u8 index;
	s32 finalIndex;

	for (i = 0;i < 0xFF;i++)
	{
		if (!ALIEN_SLOT_USED(i))
		{
			continue;
		}
		typeIdx = alienInstances[i].typeIndex;
		if (typeIdx != ALIEN_NULL)
		{
			alienInstances[i].collisionFlags &= ~0xE;
			if (alienInstances[i].collisionFlags & 1)
			{
				alienInstances[i].collisionCounter--;
				if (alienInstances[i].collisionCounter < 0)
				{
					alienInstances[i].collisionCounter = 0;
					alienInstances[i].collisionFlags &= ~1;
					if (!(alienTypes[typeIdx].flags & 0x2000))
					{
						alienInstances[i].flags &= ~ALIEN_FLAG_FACING_LOCKED;
						alienInstances[i].direction = alienInstances[i].facing;
					}
				}
			}

			if (alienInstances[i].waterCounter == 0)
			{
				if ((alienInstances[i].positionX >> 8) == (alienInstances[i].previousX >> 8))
				{
					if ((alienInstances[i].positionZ >> 8) == (alienInstances[i].previousZ >> 8))
					{
						continue;
					}
				}
			}

			func_8007FB08_8EAB8(i, typeIdx);
		}
	}

	for (i = 0; (u32)i < D_8014ECCC; i++) {
		index = D_8014D510[i];
		typeIdx = alienInstances[index].typeIndex;
		if (!(alienTypes[typeIdx].flags & 0x3E) || ((typeIdx < ALIEN_FIRST_COMBAT_TYPE) && (alienInstances[index].flags & ALIEN_FLAG_DEAD))) {
		} else {
			D_8014ECD8 = -1;
			D_8014D304 = 0;
			ResolveAlienCollisions(index, i + 1, 1);
		}
	}

	for (i = 0; i < 0xFF; i++)
	{
		if (!ALIEN_SLOT_USED(i))
		{
			continue;
		}
		typeIdx = alienInstances[i].typeIndex;
		if ((alienTypes[typeIdx].flags & 0x3E) && (typeIdx != ALIEN_NULL))
		{
			if (alienInstances[i].collisionFlags & 0xE)
			{
				alienInstances[i].collisionFlags |= 1;
				if (!(alienTypes[typeIdx].flags & 0x2000))
				{
					alienInstances[i].flags &= ~ALIEN_FLAG_FACING_LOCKED;
					alienInstances[i].direction = alienInstances[i].facing;
				}
			}
		}
	}

	for (i = 0; (u32)i < D_8014ECCC; i++) {
		finalIndex = D_8014D510[i];

		if (alienInstances[finalIndex].collisionFlags & 0x80)
		{
			MoveAlienToScreenEdge(finalIndex);
			alienInstances[finalIndex].collisionFlags &= 0xFF7F;
			if (FreeActiveObject(i) != 0)
			{
				i--;
			}
		}
		if (alienTypes[alienInstances[finalIndex].typeIndex].flags) { }
	}
}

// behavior/update func in specs.unk4C for a lot of enemies; seems to be null/placeholder for stationary turret-like enemies
void func_800800DC_8F08C(u8 arg0) {
}

// generic turret-type enemy behavior/updater used by enemies in multiple levels
void func_800800E4_8F094(u8 arg0)
{
	s32 sp3C;
	s32 sp38;
	u8 sp37 = 0;

	sp3C = (s32)alienInstances[arg0].positionX;
	sp38 = (s32)alienInstances[arg0].positionZ;
	if (alienInstances[arg0].flags & ALIEN_FLAG_FACING_LOCKED)
	{
		sp37 = 0x80;
	}
	if (alienInstances[arg0].flags & ALIEN_FLAG_WALKER_SLOT)
	{
		MoveWalker(alienInstances[arg0].flags & 7, alienInstances[arg0].speed, alienInstances[arg0].direction, alienInstances[arg0].facing, sp37);
		GetWalkerInfo((u8)(alienInstances[arg0].flags & 7), &sp3C, &sp38, &sp37);
	}
	else
	{
		sp3C += ((s32)(alienInstances[arg0].speed * (((f32)coss((u16)alienInstances[arg0].direction)) * (1.0 / 32768.0)))) >> 5;
		sp38 += ((s32)(alienInstances[arg0].speed * (((f32)sins((u16)alienInstances[arg0].direction)) * (1.0 / 32768.0)))) >> 5;
	}
	if (func_80080418_8F3C8(arg0, sp3C, sp38) != 0)
	{

		if (alienInstances[arg0].flags & ALIEN_FLAG_WALKER_SLOT)
		{
			FreeWalker((s8)(alienInstances[arg0].flags & 7));
			alienInstances[arg0].flags = (s32)(alienInstances[arg0].flags & (~7));
			alienInstances[arg0].flags = (s32)(AllocateWalker(arg0, (u8)alienTypes[alienInstances[arg0].typeIndex].walkerTypeIndex) | alienInstances[arg0].flags);
		}
	}
	if ((alienTypes[alienInstances[arg0].typeIndex].flags & 0x841) || (alienInstances[arg0].flags & (ALIEN_FLAG_FALL | ALIEN_FLAG_NO_TERRAIN_SNAP)))
	{
		alienInstances[arg0].positionY += (((s16)alienInstances[arg0].velocityY) >> 5);
	}
}

void func_8008030C_8F2BC(u8 arg0)
{
	s32 x = alienInstances[arg0].positionX;
	s32 z = alienInstances[arg0].positionZ;

	x += ((s32) ((alienInstances[arg0].speed * 4) *
		(((f32) coss(alienInstances[arg0].direction)) * (1.0 / 32768.0)))) >> 5;
	z = (z + (((s32) ((alienInstances[arg0].speed * 4) *
		(((f32) sins((u16) alienInstances[arg0].direction)) * (1.0 / 32768.0)))) >> 5)) ^
		(alienInstances[arg0].direction * 0);
	func_80080418_8F3C8(arg0, x, z);
}

s32 func_80080418_8F3C8(s32 arg0, s32 arg1, s32 arg2)
{
	s32 bounceResult;
	s16 angle;
	u8 new_var;

	new_var = alienTypes[alienInstances[arg0].typeIndex].collisionRadius;
	bounceResult = IsPositionOutsideCurrentStageShieldWall(arg1, arg2, new_var);
	if (bounceResult != 0)
	{
		angle = GetShieldWallPushbackAngle(alienInstances[arg0].positionX, alienInstances[arg0].positionZ, new_var, bounceResult);
		if ((angle == 0x4000) || (angle == (-0x4000)))
		{
			arg1 = (s32)alienInstances[arg0].positionX;
			alienInstances[arg0].direction = 0x8000 - alienInstances[arg0].direction;
		}
		else
		{
			arg2 = (s32)alienInstances[arg0].positionZ;
			alienInstances[arg0].direction = -alienInstances[arg0].direction;
		}
		bounceResult = 1;
	}
	alienInstances[arg0].positionX = (s16)arg1;
	alienInstances[arg0].positionZ = (s16)arg2;
	return bounceResult;
}

void func_80080510_8F4C0(u8 arg0) {
	u8 type = alienInstances[arg0].typeIndex;
	s16 sp24;

	if ((alienInstances[arg0].flags & ALIEN_FLAG_Y) || D_80052ACA == GAME_PHASE_BOSS) {
		sp24 = (s16)(GetTerrainHeightFixed(alienInstances[arg0].positionX, alienInstances[arg0].positionZ) >> 8);
	} else {
		func_8011E6FC_12D6AC(alienInstances[arg0].positionX, alienInstances[arg0].positionZ, &sp24);
	}

	if (type == ALIEN_BLACK_ADAM || type == ALIEN_HCU) {
		if (waterLevel - 0xA >= sp24) {
			sp24 = (s16)(waterLevel - 0xA);
		}
	} else if (type == ALIEN_HUMAN) {
		if (waterLevel - 0x28 >= sp24) {
			sp24 = (s16)(waterLevel - 0x28);
		}
	}

	alienInstances[arg0].positionY = alienTypes[type].bodyHeight + sp24;
}

void func_8008064C_8F5FC(u8 arg0) {
	u8 typeIndex;
	s32 mult;

	typeIndex = alienInstances[arg0].typeIndex;
	mult = 1;
	if (!(alienInstances[arg0].flags & (ALIEN_FLAG_ACTIVATION_PENDING | ALIEN_FLAG_IN_ACTIVE_LIST))) {
		mult = 4;
	}
	if (func_800808F0_8F8A0(arg0, &alienInstances[arg0].direction) == 0) {
		if (alienInstances[arg0].speed < alienTypes[typeIndex].defaultSpeed) {
			alienInstances[arg0].speed += alienTypes[typeIndex].acceleration * mult;
		} else {
			alienInstances[arg0].speed -= alienTypes[typeIndex].acceleration * mult;
		}
	} else {
		alienInstances[arg0].speed -= mult * alienTypes[typeIndex].acceleration;
		if (alienInstances[arg0].speed < 0) {
			alienInstances[arg0].speed = 0;
		}
	}
}

void func_8008076C_8F71C(u8 arg0) {
	u8 typeIdx = alienInstances[arg0].typeIndex;
	s32 mult = 1;
	if (!(alienInstances[arg0].flags & (ALIEN_FLAG_ACTIVATION_PENDING | ALIEN_FLAG_IN_ACTIVE_LIST))) {
		mult = 4;
	}
	func_800808F0_8F8A0(arg0, &alienInstances[arg0].direction);
	if (alienInstances[arg0].speed < alienTypes[typeIdx].defaultSpeed) {
		alienInstances[arg0].speed += alienTypes[typeIdx].acceleration * mult;
	} else {
		alienInstances[arg0].speed -= alienTypes[typeIdx].acceleration * mult;
	}
}

s32 func_80080840_8F7F0(u8 arg0, s32 arg1)
{
	AlienInstance *alien;
	if ((((((&alienInstances[arg0])->positionX < ((&alienInstances[arg0])->targetX + arg1)) &&
		   (((&alienInstances[arg0])->targetX - arg1) < (&alienInstances[arg0])->positionX)) &&
		  ((&alienInstances[arg0])->positionZ < ((&alienInstances[arg0])->targetZ + arg1))) &&
		 (((&alienInstances[arg0])->targetZ - arg1) < (&alienInstances[arg0])->positionZ)) &&
		((currentLevel != 7) ||
		 (((&alienInstances[arg0])->positionY < ((&alienInstances[arg0])->targetY + arg1)) &&
		  (((&alienInstances[arg0])->targetY - arg1) < (&alienInstances[arg0])->positionY))))
	{
		return 1;
	}
	return 0;
}

// generic movement helper- move alien towards target?
s32 func_800808F0_8F8A0(u8 arg0, s16 *arg1)
{
	s32 var_v0;
	u8 typeIndex;
	s16 unk42;
	var_v0 = 1;
	typeIndex = alienInstances[arg0].typeIndex;
	unk42 = alienTypes[typeIndex].turnRate;
	if (alienTypes[typeIndex].flags & 0x40)
	{
		if (alienInstances[arg0].positionY < alienInstances[arg0].targetY && alienInstances[arg0].velocityY < 0x80)
		{
			alienInstances[arg0].velocityY += alienTypes[typeIndex].acceleration;
		}
		if (alienInstances[arg0].targetY < alienInstances[arg0].positionY && alienInstances[arg0].velocityY >= (-0x7F))
		{
			alienInstances[arg0].velocityY -= alienTypes[typeIndex].acceleration;
		}
	}
	if (!(alienInstances[arg0].flags & (ALIEN_FLAG_ACTIVATION_PENDING | ALIEN_FLAG_IN_ACTIVE_LIST)))
	{
		var_v0 = 4;
	}
	while (1)
	{
		if (!(alienInstances[arg0].flags & ALIEN_FLAG_UNK5))
		{
			if (((-unk42) * var_v0) >= ((s16) (alienInstances[arg0].desiredDirection - alienInstances[arg0].direction)))
			{
				*arg1 -= unk42 * var_v0;
				break;
			}
			if ((unk42 * var_v0) < ((s16) (alienInstances[arg0].desiredDirection - alienInstances[arg0].direction)))
			{
				*arg1 += unk42 * var_v0;
				break;
			}
			return 0;
		}
		return 0;
	}
	return 1;
}

s32 func_80080A54_8FA04(u8 arg0, s16 arg1, s16 arg2)
{
	s32 dx;
	s32 dz;
	s16 angle;
	u8 new_var;
	s16 maxTurn;
	s16 diff;

	new_var = alienInstances[arg0].typeIndex;
	maxTurn = alienTypes[new_var].turnRate;
	dx = arg1 - alienInstances[arg0].positionX;
	dz = arg2 - alienInstances[arg0].positionZ;
	angle = Atan2s((f32)dx, (f32)dz);
	diff = angle - alienInstances[arg0].facing;
	if (-maxTurn >= diff)
	{
		alienInstances[arg0].facing -= maxTurn;
	}
	else
	{
		if (maxTurn < diff)
		{
			alienInstances[arg0].facing += maxTurn;
		}
		else
		{
			return 0;
		}
	}
	return 1;
}

// set building as target for alien?
void func_80080B44_8FAF4(u8 alienInstanceIndex, u8 buildingInstanceIndex) {
	AlienInstance *alien = &alienInstances[alienInstanceIndex];
	BuildingInstance *building = &buildingInstances[buildingInstanceIndex];
	alien->targetIndex = buildingInstanceIndex;
	alien->unk3D = building->civilianZoneIndex;
	alien->targetX = building->xCoord + 0x80;
	alien->targetY = building->yCoord;
	alien->targetZ = building->zCoord + 0x80;
	alien->flags |= ALIEN_FLAG_TARGET_PT;
}

s32 func_80080D98_8FD48(u8 arg0, u8 arg1) {
	u8 humanType;
	VehicleInstance *target = &vehicleInstances[arg1];
	f32 speedSq;
	f32 minSpeedSq;
	u8 alienType;
	u32 alienFlags;
	s32 randVal2;
	s16 angle;
	u16 randVal;

	alienType = alienInstances[arg0].typeIndex;
	// Mod: a Mental HCU that touches the player's current vehicle detonates now. Type 0x20 shares the human/HCU contact
	// path, which never sets collision bit 8, so its update function never saw the contact. Mark the contact and kill it
	// here; the kill runs its death handler at once, which reads bit 8 and damages the vehicle.
	if ((alienType == ALIEN_MENTAL_HCU) && (target == D_80052B34)) {
		alienInstances[arg0].collisionFlags |= 8;
		func_80088760_97710(&alienInstances[arg0]);
		return 0;
	}
	if (alienType == ALIEN_HUMAN) {
		if ((alienInstances[arg0].unk24 == 1) && (alienInstances[arg0].flags & ALIEN_FLAG_UNKF)) {
			alienInstances[arg0].unk2C++;
			return 0;
		}
		if ((alienInstances[arg0].unk24 == 0x13) || (alienInstances[arg0].unk24 == 0x18)) {
			return 0;
		}

		if (arg1 == alienInstances[arg0].targetIndex) {
			alienFlags = alienInstances[arg0].flags;

			// for siberia oil rig mission, track humans entering hangman b and play sound effect
			if (((alienFlags & ALIEN_FLAG_TARGET_VEHICLE) && !(alienFlags & ALIEN_FLAG_FOLLOWER_SLOT)) || (alienInstances[arg0].unk24 == 0x1B)) {
				if ((currentLevel == LEVEL_SIBERIA) && (currentShieldWallIndex == 2)) {
					PlaySound2D(0xC5);
				}
				RemoveAlien(arg0);
				D_801591C4++;
				D_8015EA20--;
				return 0;
			}
		}

		if (alienInstances[arg0].positionY < waterLevel) {
			return 0;
		}
	}

	if ((alienType == ALIEN_HCU) && (target == D_80052B34) && (D_80052B34->typeIndex == VEHICLE_ADAM)) {
		return 0;
	}

	speedSq = (target->incrementX * target->incrementX) + (target->incrementZ * target->incrementZ);
	minSpeedSq = target->speed * target->speed;
	if (speedSq < minSpeedSq) {
		speedSq = minSpeedSq;
	}

	if ((speedSq < 16.0f) || (target->typeIndex == VEHICLE_ADAM)) {
		if (func_8007EB74_8DB24(&alienInstances[arg0], (AlienInstance *)target) != 0) {
			func_8007ED9C_8DD4C(arg0);
		}

		alienType = alienInstances[arg0].typeIndex;
		if ((alienType == ALIEN_HUMAN) && !(alienInstances[arg0].flags & ALIEN_FLAG_UNKD) && (alienInstances[arg0].unk24 == 0)) {
			func_800ABE7C_BAE2C(arg0);
			alienType = alienInstances[arg0].typeIndex;
		}

		if ((alienType == ALIEN_HUMAN) && (alienInstances[arg0].unk24 == 1) && !(alienInstances[arg0].flags & ALIEN_FLAG_UNKF) && (target->typeIndex == VEHICLE_ADAM) && (D_80052AD0 != 0) && !(D_80052A8C & 0xF)) {
			func_80124118_1330C8(D_80052B34, 0x50);
			playerStateFlags |= PLAYER_STATE_FLAG_HURT;
			if ((gameState & 3) == 3) {
				randVal = func_800038E0_44E0();
				randVal2 = func_800038E0_44E0();
				CreateSpurtEffect(
					D_80052B34->positionX,
					D_80052B34->positionY + 0x32,
					D_80052B34->positionZ,
					(s8)((randVal % 120) - 0x3C),
					0x7F,
					(randVal2 % 120) - 0x3C,
					0x14,
					2,
					8,
					0xFF,
					0xFF,
					0,
					0,
					0xFF
				);
			}

			angle = Atan2s((f32)(D_80052B34->positionX - alienInstances[arg0].positionX), (f32)(D_80052B34->positionZ - alienInstances[arg0].positionZ));
			func_80102DDC_111D8C(
				D_80052B34,
				angle,
				0,
				10.0f
			);
			func_80137468_146418(arg0, 2);
		}

		return 1;
	}

	if (!(vehicleTypes[target->typeIndex].typeFlags & 0x20)) {
		return 0;
	}

	// if running over a zombie with Combine, spawn pickup giving 2 shotgun ammo at player position!
	func_80088760_97710(&alienInstances[arg0]);
	if (alienInstances[arg0].typeIndex == ALIEN_HUMAN) {
		if (D_80052B34->typeIndex == VEHICLE_SIBERIA_COMBINE) {
			alienInstances[arg0].flags |= ALIEN_FLAG_DEAD;
			humanType = alienInstances[arg0].unk24;
			if ((humanType == 1) || (humanType == 0x1D)) { 
				sins((u16)(target->direction + 0x4000));
				coss((u16)(target->direction + 0x4000));
				D_80159320 |= 0x02000000;
				func_800A8A68_B7A18(D_80052B34->positionX, D_80052B34->positionY, D_80052B34->positionZ, 0x1B);
			}
		}
		alienInstances[arg0].unk26 = 1;
	}

	if (target == D_80052B34) {
		D_80159218.x = alienInstances[arg0].positionX;
		D_80159218.y = alienInstances[arg0].positionY;
		D_80159218.z = alienInstances[arg0].positionZ;
		D_80159320 |= 0x400;

		if ((alienInstances[arg0].typeIndex == ALIEN_HUMAN) && (alienInstances[arg0].unk24 != 1) && (alienInstances[arg0].unk24 != 0x1D)) {
			D_80159320 |= 0x40000000;
		} else {
			D_80159320 &= 0xBFFFFFFF;
		}

		func_80137468_146418(arg0, 2);
	}

	return 0;
}

s16 func_80081390_90340(u8 arg0)
{
	s32 dx = alienInstances[arg0].targetX - alienInstances[arg0].positionX;
	s32 dz = alienInstances[arg0].targetZ - alienInstances[arg0].positionZ;
	s16 angle;
	s32 diff;

	if (alienInstances[arg0].flags & (ALIEN_FLAG_TARGET_PT | ALIEN_FLAG_TARGET_VEHICLE | ALIEN_FLAG_TARGET_OBJ))
	{
		if (alienInstances[arg0].flags & ALIEN_FLAG_AWAY)
		{
			return (s16)(Atan2s((f32)dx, (f32)dz) + 0x8000);
		}
		return Atan2s((f32)dx, (f32)dz);
	}
	else if (alienInstances[arg0].flags & ALIEN_FLAG_CIRCLING)
	{
		angle = Atan2s((f32)-dz, (f32)dx);
		diff = (s16)(alienInstances[arg0].direction - angle);
		if (-diff < diff)
		{
			diff = (s16)(alienInstances[arg0].direction - angle);
		}
		else
		{
			diff = -(s16)(alienInstances[arg0].direction - angle);
		}
		if (diff < 0x4000)
		{
			if (alienInstances[arg0].flags & ALIEN_FLAG_UNKH)
			{
				angle -= 0x800;
			}
			else
			{
				angle += 0x800;
			}
		}
		else
		{
			angle = (s16)(angle + 0x8000);
			if (alienInstances[arg0].flags & ALIEN_FLAG_UNKH)
			{
				angle += 0x800;
			}
			else
			{
				angle -= 0x800;
			}
		}
		return angle;
	}
	else
	{
		return alienInstances[arg0].direction;
	}
}

void func_800816B0_90660(u8 arg0, VehicleInstance *arg1)
{
	u8 idx = alienInstances[arg0].followerSlot;
	s16 trig;
	if (alienInstances[arg0].typeIndex != ALIEN_HUMAN)
	{
		trig = sins((u16)arg1->direction);
		alienInstances[arg0].targetX = (s16)((s32)(((D_8013C270_14B220[idx] * (((f32)coss((u16)arg1->direction)) * (1.0 / 32768.0))) - (D_8013C280_14B230[idx] * (((f32)trig) * (1.0 / 32768.0)))) + alienInstances[arg0].targetX));
		trig = coss((u16)arg1->direction);
		alienInstances[arg0].targetZ = (s16)((s32)(((D_8013C270_14B220[idx] * (((f32)sins((u16)arg1->direction)) * (1.0 / 32768.0))) + (D_8013C280_14B230[idx] * (((f32)trig) * (1.0 / 32768.0)))) + alienInstances[arg0].targetZ));
	}
	else
	{
		trig = sins((u16)arg1->direction);
		alienInstances[arg0].targetX = (s16)((s32)(((D_8013C290_14B240[idx] * (((f32)coss((u16)arg1->direction)) * (1.0 / 32768.0))) - (D_8013C2A0_14B250[idx] * (((f32)trig) * (1.0 / 32768.0)))) + alienInstances[arg0].targetX));
		trig = coss((u16)arg1->direction);
		alienInstances[arg0].targetZ = (s16)((s32)(((D_8013C290_14B240[idx] * (((f32)sins((u16)arg1->direction)) * (1.0 / 32768.0))) + (D_8013C2A0_14B250[idx] * (((f32)trig) * (1.0 / 32768.0)))) + alienInstances[arg0].targetZ));
	}
}

s32 func_8008199C_9094C(u8 arg0) {
	AlienInstance *alien = &alienInstances[arg0];
	s32 flags = alien->flags;
	AlienInstance *target;

	if ((flags & 0x08000020) && !(flags & 0x01000000)) {
		if ((flags & 0x08000000) || alien->targetIndex == 0x100) {
			target = (AlienInstance *)D_80052B34;
		} else {
			target = &alienInstances[alien->targetIndex];
			if (target->typeIndex == ALIEN_TYPE_NOTHING) {
				alien->flags = flags & ~(ALIEN_FLAG_FOLLOWER_SLOT | ALIEN_FLAG_TARGET_OBJ);
				return 0;
			}
		}
		alien->targetX = target->positionX;
		alien->targetY = target->positionY;
		alien->targetZ = target->positionZ;
		if (flags & 0x20000) {
			func_800816B0_90660(arg0, target);
		}
		return 1;
	}
	if (flags & 0x80) {
		VehicleInstance *vehicle = &vehicleInstances[alien->targetIndex];
		alien->targetX = vehicle->positionX;
		alien->targetY = vehicle->positionY;
		alien->targetZ = vehicle->positionZ;
		if (flags & 0x20000) {
			func_800816B0_90660(arg0, vehicle);
		}
		return 1;
	}
	return 0;
}

void func_80081AD4_90A84(u8 arg0, u8 arg1)
{
	s16 cur;
	s32 v0 = 0;
	AlienInstance *inst = &alienInstances[arg0];
	if (inst->flags & ALIEN_FLAG_FOLLOWER_SLOT)
	{
		cur = inst->targetIndex;
		if ((cur ^ 0) == arg1)
		{
			return;
		}
		alienInstances[cur].followerSlot &= ~inst->followerSlot;
	}
	inst->targetIndex = arg1;
	inst->flags |= (ALIEN_FLAG_FOLLOWER_SLOT | ALIEN_FLAG_TARGET_OBJ);
	if (alienInstances[arg1].followerSlot & 1)
	{
		do
		{
			v0 = (v0 + 1) & 0xFF;
		} while (alienInstances[arg1].followerSlot & (1 << v0));
	}
	inst->followerSlot = v0;
	alienInstances[arg1].followerSlot |= 1 << v0;
}

void func_80081BB0_90B60(u8 arg0) {
	AlienInstance *inst;
	s32 v1;
	u8 shift;
	inst = &alienInstances[arg0];
	v1 = inst->flags;
	if (v1 & 0x20000) {
		inst->flags = v1 & ~(ALIEN_FLAG_FOLLOWER_SLOT | ALIEN_FLAG_TARGET_OBJ);
		shift = inst->targetIndex;
		alienInstances[shift].followerSlot &= ~(1 << inst->followerSlot);
	}
}

void func_80081C84_90C34(u8 arg0, Unk8014DD50 *src) {
	Unk8014DD50 *dest = &D_8014E4D0[arg0];
	*dest = *src;
	D_8014DD50[arg0].unkE = src->unkE;
}

void func_80081CF0_90CA0(Unk8014DD50 *arg0, Unk8014DD50 *arg1, s16 arg2) {
	s16 temp_v0;
	s16 temp_v1;
	s16 temp_v0_2;
	s16 temp_v1_2;

	if (*(u8*)&arg1->unkC != 0) {
		temp_v0 = arg0->unk0;
		temp_v1 = arg0->unk2;
		arg0->unk0 = temp_v0 + (arg1->unk0 - temp_v0) / arg2;
		arg0->unk2 = temp_v1 + (arg1->unk2 - temp_v1) / arg2;
		arg0->unk4 = arg0->unk4 + (arg1->unk4 - arg0->unk4) / arg2;
	}
	if (*(u8*)&arg1->unkD != 0) {
		temp_v0_2 = arg0->unk8;
		temp_v1_2 = arg0->unkA;
		arg0->unk8 = temp_v0_2 + (arg1->unk8 - temp_v0_2) / arg2;
		arg0->unkA = temp_v1_2 + (arg1->unkA - temp_v1_2) / arg2;
	}
}

void func_80081E5C_90E0C(s16 arg0)
{
	s16 counter = D_8014DD50[arg0].unkE;
	if (counter != 0)
	{
		func_80081CF0_90CA0(&D_8014DD50[arg0], &D_8014E4D0[arg0], counter);
		D_8014DD50[arg0].unk6 =
			((
				 (D_8014E4D0[arg0].unk6 - ((s16)((u16)D_8014DD50[arg0].unk6))) / counter) +
			 (u16)D_8014DD50[arg0].unk6);
		D_8014DD50[arg0].unkE--;
	}
}

s8 func_80081F18_90EC8(u8 arg0, u8 arg1, u8 arg2, s16 *arg3, Unk8014DD50 **arg4) {
	u8 i;
	s8 result;

	result = -1;
	if (D_8014DD50[*arg3].unkE == 0) {
		if (alienInstances[arg0].animCounter == arg2) {
			return (s8)arg2;
		}
		for (i = 0; i < arg1; i++) {
			if (arg3[i] != -1) {
				func_80081C84_90C34((u8)arg3[i], arg4[i] + alienInstances[arg0].animCounter);
			}
		}
		result = (s8)alienInstances[arg0].animCounter;
		alienInstances[arg0].animCounter++;
	}
	for (i = 0; i < arg1; i++) {
		if (arg3[i] != -1) {
			func_80081E5C_90E0C(arg3[i]);
		}
	}
	return result;
}

s8 func_80082084_91034(u8 arg0, u8 arg1, u8 arg2, s16 *arg3, Unk8014DD50 **arg4) {
	u8 i;
	s8 result;

	result = -1;
	if (D_8014DD50[*arg3].unkE == 0) {
		if (alienInstances[arg0].secondaryAnimCounter == arg2) {
			return (s8)arg2;
		}
		for (i = 0; i < arg1; i++) {
			if (arg3[i] != -1) {
				func_80081C84_90C34((u8)arg3[i], arg4[i] + alienInstances[arg0].secondaryAnimCounter);
			}
		}
		result = (s8)alienInstances[arg0].secondaryAnimCounter;
		alienInstances[arg0].secondaryAnimCounter++;
	}
	for (i = 0; i < arg1; i++) {
		if (arg3[i] != -1) {
			func_80081E5C_90E0C(arg3[i]);
		}
	}
	return result;
}

void func_800821F0_911A0(s32 arg0, s32 arg1, s32 arg2, u8 *arg3) {
	s32 hi;
	func_80081E5C_90E0C((s16)arg1);
	if (D_8014DD50[arg1].unkE == 0) {
		do {
			hi = func_800038E0_44E0() % arg2;
		} while (hi == alienInstances[arg0].animCounter);
		alienInstances[arg0].animCounter = (u8)hi;
		func_80081C84_90C34((u8)arg1, (Unk8014DD50 *)&arg3[hi * 0x10]);
	}
}

// only called thru Processor on-death function
void func_800822BC_9126C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
	s32 sp1c;
	s32 sp18;

	func_80081E5C_90E0C(arg1);
	if (D_8014DD50[arg1].unkE == 0) {
		sp18 = arg4;
		if (alienInstances[arg0].animCounter != 0) {
			sp18 = arg3;
			alienInstances[arg0].animCounter = 0;
		} else {
			alienInstances[arg0].animCounter = 1;
		}
		func_80081C84_90C34((u8)arg1, (Unk8014DD50 *)(sp18 + (func_800038E0_44E0() % arg2) * 0x10));
	}
}

// HCU behavior- searching for closest target to carry
s16 func_80082394_91344(s16 arg0, s16 arg1, s32 arg2) {
	s32 i;
	AlienInstance *alien;
	s32 idx;
	s16 closestAlien;
	f32 levelScale[3];
	s32 distance;

	closestAlien = 0xFF;
	*(Vec3f *)levelScale = *(Vec3f *)D_8013C2B0_14B260;
	arg2 = arg2 << 8;

	for (i = 0; i < D_8014D507; i++) {
		idx = D_8014D408[i];
		alien = &alienInstances[idx];
		if (alien->typeIndex == ALIEN_HUMAN) {
			if ((alien->unk24 != 3) && (alien->unk24 != 4) && (alien->unk24 != 0x1D) && (alien->unk24 != 0x13)) {
				distance = MAX(BH_ABS(arg0 - alien->positionX), BH_ABS(arg1 - alien->positionZ));
				if (distance < arg2) {
					closestAlien = idx;
					arg2 = distance;
				}
			}
		}
	}

	if ((D_80052B34->typeIndex == VEHICLE_ADAM) && (D_80048180 == 0)) {
		if (currentLevel < LEVEL_SIBERIA) {
			arg2 *= levelScale[currentLevel - 1];
		}
		distance = MAX(BH_ABS(arg0 - D_80052B34->positionX), BH_ABS(arg1 - D_80052B34->positionZ));
		if (distance < arg2) {
			return 0x100;
		}
	}
	return closestAlien;
}

s32 func_800825E8_91598(s16 arg0, s16 arg1, s32 *arg2)
{
  s16 dx;
  s16 dz;
  s32 dist;
  s32 result;
  s32 idx;
  s32 i;
  i = D_8014D507; result = 0xFF; if (i < ((s32) D_8014D50A)) { 
	  do { idx = D_8014D408[i];
	  dx = arg0 - alienInstances[idx].positionX;
	  dz = arg1 - alienInstances[idx].positionZ;
	  dist = (dx * dx) + (dz * dz);
	  if (dist < (*arg2))
	  {
		*arg2 = dist;
		result = idx & 0xFF;
	  }
	}
	while (++i < ((s32) D_8014D50A));
  }
  return result;
}

/* Mask of the 3x3 tiles around an alien that lie within its type's reach (bit row * 3 + col).
 * The tile-flag filters this once took were always passed as 0, which accepts every tile. */
s32 func_800826E4_91694(u8 arg0) {
	s32 distSq[3][3];
	u32 threshold;
	s32 row;
	s32 col;
	s32 mask;
	s32 result;

	threshold = alienTypes[alienInstances[arg0].typeIndex].collisionRadiusSquared;

	distSq[0][1] = (alienInstances[arg0].positionZ & 0xFF);
	distSq[2][1] = (~alienInstances[arg0].positionZ & 0xFF);
	distSq[1][0] = (alienInstances[arg0].positionX & 0xFF);
	distSq[1][2] = (~alienInstances[arg0].positionX & 0xFF);
	distSq[0][1] = distSq[0][1] * distSq[0][1];
	distSq[1][2] = distSq[1][2] * distSq[1][2];
	distSq[2][1] = distSq[2][1] * distSq[2][1];
	distSq[1][0] = distSq[1][0] * distSq[1][0];
	mask = 1;
	result = 0;
	distSq[0][0] = distSq[1][0] + distSq[0][1];
	distSq[0][2] = distSq[0][1] + distSq[1][2];
	distSq[2][2] = distSq[1][2] + distSq[2][1];
	distSq[2][0] = distSq[2][1] + distSq[1][0];
	distSq[1][1] = 0;

	for (row = 0; row < 3; row++) {
		for (col = 0; col < 3; col++) {
			if (distSq[row][col] < threshold) {
				result |= mask;
			}
			mask <<= 1;
		}
	}

	return result;
}

s32 func_800828F0_918A0(u8 arg0, u16 arg1, u16 arg2)
{
	s16 sp20;
	s16 sp1C;
	sp20 = (s8)(alienInstances[arg0].positionX >> 8);
	sp1C = (s8)(alienInstances[arg0].positionZ >> 8);
	if ((func_800B325C_C220C(sp20, sp1C, arg1) != 0) && (func_800B325C_C220C(sp20, sp1C, arg2) == 0))
	{
		return 1;
	}
	return 0;
}

s32 func_80082990_91940(s16 arg0, s16 arg1)
{
	s32 v1;
	if (arg1 < arg0) {
		v1 = 0x88;
	} else {
		v1 = 0x22;
	}

	if ((0xFF - arg1) < arg0) {
		v1 &= ~0xA0;
	} else {
		v1 &= ~0xA;
	}

	return v1;
}

s16 func_800829EC_9199C(u8 arg0, s32 arg1) {
	s32 col;
	s32 row;
	s32 mask;
	AlienInstance *inst;
	mask = 1;
	for (row = 0; row < 3; row++) {
		for (col = 0; col < 3; col++, mask <<= 1) {
			if (arg1 & mask) {
				inst = &alienInstances[arg0];
				inst->lastCollisionTileX = (inst->positionX >> 8) + col - 1;
				inst->lastCollisionTileZ = (inst->positionZ >> 8) + row - 1;
				return D_8013C2BC_14B26C[row * 3 + col];
			}
		}
	}
	return -1;
}

s32 func_80082A98_91A48(u8 arg0)
{
	s16 new_var2;
	s16 sp1C;
	s32 v0;
	u32 new_var;
	new_var = arg0;
	new_var2 = alienInstances[arg0].positionX;
	new_var2 = new_var2 & 0xFF;
	sp1C = alienInstances[arg0].positionZ;
	sp1C = sp1C & 0xFF;
	if (func_800828F0_918A0(arg0, 0x1000, 0x800) != 0)
	{
		v0 = func_80082990_91940(new_var2, sp1C);
	}
	else
	{
		return -1;
	}
	return func_800829EC_9199C(new_var, v0);
}

s32 func_80082B30_91AE0(u8 arg0)
{
	s16 xPos;
	s16 zPos;
	AlienInstance *alien;
	int terrainIndex;
	u8 typeIndex;
	s32 threshold;

	alien = &alienInstances[arg0];
	typeIndex = alien->typeIndex;
	xPos = alien->positionX;
	zPos = alien->positionZ;
	threshold = ((u32)(alienTypes[typeIndex].flags & 0x180000)) >> 19;
	terrainIndex = GetTerrainSurfaceType(xPos, zPos);
	if (D_8003E290_3EE90[terrainIndex].unkC <= threshold)
	{
		return -1;
	}
	xPos &= 0xFF;
	zPos &= 0xFF;
	return func_800829EC_9199C(arg0, func_80082990_91940(xPos, zPos));
}

s32 func_80082C04_91BB4(u8 arg0)
{
	s16 sp1E;
	s16 sp1C;
	sp1E = alienInstances[arg0].positionX;
	sp1C = alienInstances[arg0].positionZ;
	if (func_800B0C4C_BFBFC(sp1E >> 8, sp1C >> 8))
	{
		sp1E &= 0xff;
		sp1C &= 0xff;
		return func_800829EC_9199C(arg0, func_80082990_91940(sp1E, sp1C));
	}
	return -1;
}

/*  3×3 grid scan — searches a 3×3 area of grid cells around an alien's position
 for cells where func_800B325C_C220C returns 0, preferring orthogonal cells.*/
s32 func_80082CA0_91C50(u8 arg0)
{
	s32 matchingXOffset;
	s16 startXPos;
	s16 startZPos;
	s32 matchingZOffset;
	s32 xOffset;
	s32 zOffset;
	s32 curXPos;
	s32 curZPos;

	startXPos = (alienInstances[arg0].positionX >> 8) - 1;
	startZPos = (alienInstances[arg0].positionZ >> 8) - 1;

	if (alienInstances[arg0].positionX) {}
	if (alienInstances[arg0].positionZ) {}
	matchingXOffset = -1;
	matchingZOffset = -1;

	for (zOffset = 0, curZPos = startZPos; zOffset != 3; zOffset++, curZPos++)
	{
		for (xOffset = 0, curXPos = startXPos; xOffset != 3; xOffset++, curXPos++)
		{
			if (func_800B325C_C220C(curXPos, curZPos, 0x1000) == 0)
			{
				matchingXOffset = xOffset;
				matchingZOffset = zOffset;
				if ((zOffset + xOffset) & 1)
				{
					alienInstances[arg0].lastCollisionTileX = curXPos;
					alienInstances[arg0].lastCollisionTileZ = curZPos;
					return D_8013C2BC_14B26C[(zOffset * 3) + xOffset];
				}
			}
		}
	}

	if (matchingXOffset != -1)
	{
		alienInstances[arg0].lastCollisionTileX = startXPos + matchingXOffset;
		alienInstances[arg0].lastCollisionTileZ = startZPos + matchingZOffset;
		return D_8013C2BC_14B26C[(matchingZOffset * 3) + matchingXOffset];
	}
	return -1;
}

s32 func_80082E38_91DE8(u8 arg0, s16 arg1) {
	s32 typeIndex = alienInstances[arg0].typeIndex;
	u16 new_var;
	s32 new_var2;
	s16 unk2 = alienInstances[arg0].positionY;
	new_var = unk2;
	unk2 = alienTypes[typeIndex].collisionHeight + new_var;
	new_var2 = unk2;
	if (new_var2 < arg1)
	{
		return 0;
	}
	return 1;
}

// Vertical span an alien occupies at its own position: an obstacle at height h is clear when
// bottom < h <= top. Grounded aliens take it from the building or terrain under them.
static void GetAlienObstacleSpan(s32 arg0, s16 *top, s16 *bottom)
{
	s16 sp34;
	s16 var_v0;
	s16 var_t1;
	u8 typeIndex;
	u8 temp;
	typeIndex = alienInstances[arg0].typeIndex;
	if ((alienTypes[typeIndex].bodyHeight + alienTypes[typeIndex].collisionHeight) < alienTypes[typeIndex].collisionRadius)
	{
		var_t1 = alienTypes[typeIndex].collisionRadius;
	}
	else
	{
		var_t1 = alienTypes[typeIndex].bodyHeight + alienTypes[typeIndex].collisionHeight;
	}
	if (((alienInstances[arg0].flags & (ALIEN_FLAG_FALL | ALIEN_FLAG_NO_TERRAIN_SNAP | ALIEN_FLAG_DEAD)) || (alienTypes[typeIndex].flags & 0xC1)) && ((currentLevel != LEVEL_AMERICA) || ((typeIndex != ALIEN_AMERICA_BURROWER_2) && (typeIndex != ALIEN_AMERICA_BURROWER_1))))
	{
		sp34 = alienInstances[arg0].positionY;
		var_v0 = -1;
	}
	else
	{
		temp = func_8011E6FC_12D6AC(alienInstances[arg0].positionX, alienInstances[arg0].positionZ, &sp34);
		if (temp != 0xFF)
		{
			if (func_80082E38_91DE8(arg0, buildingInstances[temp].yCoord) == 0)
			{
				sp34 = GetTerrainHeightFixed(alienInstances[arg0].positionX, alienInstances[arg0].positionZ) >> 8;
			}
		}
		var_v0 = sp34;
		sp34 += var_t1;
		var_v0 = var_v0 - (var_t1 * 2);
	}
	*top = sp34;
	*bottom = var_v0;
}

typedef struct AlienProbeCell {
	s8 x;
	s8 z;
	s16 building;
	s16 spanTop; // the alien's own vertical span, worked out on first use (spanValid)
	s16 spanBottom;
	s32 spanValid;
} AlienProbeCell;

static s32 checkAlienObstacle(s16 x, s16 z, s32 alienIndex, u8 *hitBuilding, s16 height, AlienProbeCell *cell) {
	s32 type = alienInstances[alienIndex].typeIndex;
	s16 terrainHeight = *hitBuilding != 0xFF ? GetTerrainHeightFixed(x, z) >> 8 : height;

	if (terrainHeight != height && !(alienTypes[type].flags & 0x80000041)) {
		return 1;
	}
	if (*hitBuilding == 0xFF && (alienTypes[type].flags & 0x20000000)) {
		return 0;
	}
	// The span depends only on the alien, which does not move during one obstacle test.
	if (!cell->spanValid) {
		GetAlienObstacleSpan(alienIndex, &cell->spanTop, &cell->spanBottom);
		cell->spanValid = 1;
	}
	return !((cell->spanTop >= height) && (cell->spanBottom < height));
}

static s32 probeAlienObstacle(s16 x, s16 z, s32 alienIndex, u8 *hitBuilding, AlienProbeCell *cell) {
	s8 cellX = x >> 8;
	s8 cellZ = z >> 8;
	s16 height;

	if (cell->building == -2 || cell->x != cellX || cell->z != cellZ) {
		cell->x = cellX;
		cell->z = cellZ;
		cell->building = FindActiveBuildingAtTile(cellX, cellZ);
	}
	if (cell->building < 0) {
		*hitBuilding = 0xFF;
		height = GetTerrainHeightFixed(x, z) >> 8;
	} else {
		*hitBuilding = func_8011DE6C_12CE1C(x, z, &height, cell->building);
	}
	return checkAlienObstacle(x, z, alienIndex, hitBuilding, height, cell);
}

s32 func_800831A4_92154(u8 arg0, s16 *arg1, s16 *arg2, u8 *arg3) {
	/* coss and sins at i << 13, including the table's diagonal asymmetry. */
	static const s16 directions[8][2] = {
		{ 32767,      0}, { 23151,  23187},
		{     0,  32767}, {-23187,  23151},
		{-32767,      0}, {-23151, -23187},
		{     0, -32767}, { 23187, -23151},
	};
	s32 x;
	s32 z;
	AlienInstance *alien;
	AlienProbeCell cell = {0, 0, -2, 0, 0, 0};
	s32 pad2;
	s32 pad3;
	s32 i;
	s32 radius;
	u8 typeIndex;
	s32 nearCount;
	u8 hitBuilding;
	u8 blockedBuilding;
	u8 chosenBuilding;
	s32 spanCount;
	s16 spare;
	s16 lowAngle;
	s16 highAngle;
	s16 leftAngle;
	s16 rightAngle;
	s16 baseAngle;
	s16 angle;
	s16 delta;

	alien = &alienInstances[arg0];
	typeIndex = alien->typeIndex;
	radius = alienTypes[typeIndex].collisionRadius;
	chosenBuilding = blockedBuilding = hitBuilding = 0xFF;
	baseAngle = alien->direction;
	if (alien->speed < 0) {
		baseAngle += 0x8000;
	}

	nearCount = 0;
	spanCount = 0;

	for (i = 0; i < 8; i++) {
		angle = (s16)(i << 13);
		x = (s32)((((f32)directions[i][0] * (1.0 / 32768.0)) * radius) + alien->positionX);
		z = (s32)((((f32)directions[i][1] * (1.0 / 32768.0)) * radius) + alien->positionZ);

		if (probeAlienObstacle(x, z, arg0, &hitBuilding, &cell) != 0) {
			if ((hitBuilding != 0xFF) && (func_80082E38_91DE8(arg0, buildingInstances[hitBuilding].yCoord) == 0) &&
				((typeIndex != ALIEN_MUTANT) || ((buildingInstances[hitBuilding].buildingType != D_8015EA28) && (buildingInstances[hitBuilding].buildingType != 0x1F)))) {
				chosenBuilding = hitBuilding;
				continue;
			}

			delta = (s16)(angle - baseAngle);
			alien->lastCollisionTileX = (s8)(x >> 8);
			alien->lastCollisionTileZ = (s8)(z >> 8);
			blockedBuilding = hitBuilding;
			if (BH_ABS(delta) < 0x4000) {
				nearCount++;
			}
			if (spanCount == 0) {
				lowAngle = angle;
				highAngle = angle;
			} else if ((s16)(angle - lowAngle) < 0) {
				lowAngle = angle;
				break;
			} else {
				highAngle = angle;
			}
			spanCount++;
		}
	}

	if (chosenBuilding != 0xFF) {
		alien->flags |= ALIEN_FLAG_Y;
		alien->pad4A = chosenBuilding;
	} else {
		alien->flags &= ~ALIEN_FLAG_Y;
	}

	if (nearCount == 0) {
		if (spanCount != 0) {
			alien->desiredDirection = alien->direction;
			alien->collisionFlags |= 1;
			alien->collisionCounter = 6;
		}
		alien->lastCollisionTileX = -1;
		alien->lastCollisionTileZ = -1;
		return 0;
	}

	for (i = 1; i != 8; i++) {
		angle = (s16)(lowAngle - (i << 10));
		x = (s32)((((f32)coss((u16)angle) * (1.0 / 32768.0)) * radius) + alien->positionX);
		z = (s32)((((f32)sins((u16)angle) * (1.0 / 32768.0)) * radius) + alien->positionZ);
		if ((probeAlienObstacle(x, z, arg0, &hitBuilding, &cell) != 0) &&
			((hitBuilding == 0xFF) || (func_80082E38_91DE8(arg0, buildingInstances[hitBuilding].yCoord) != 0))) {
			leftAngle = angle;
		}

		angle = (s16)(highAngle + (i << 10));
		x = (s32)((((f32)coss((u16)angle) * (1.0 / 32768.0)) * radius) + alien->positionX);
		z = (s32)((((f32)sins((u16)angle) * (1.0 / 32768.0)) * radius) + alien->positionZ);
		if ((probeAlienObstacle(x, z, arg0, &hitBuilding, &cell) != 0) &&
			((hitBuilding == 0xFF) || (func_80082E38_91DE8(arg0, buildingInstances[hitBuilding].yCoord) != 0))) {
			rightAngle = angle;
		}
	}

	*arg1 = leftAngle - 0x400;
	*arg2 = rightAngle + 0x400;
	*arg3 = blockedBuilding;
	return 1;
}

s32 func_800836D0_92680(u8 arg0, s16 *arg1, s16 *arg2) {
	u8 ownTypeIndex;
	s16 range;
	s16 startX;
	s16 startZ;
	s32 terrainHeight;
	s16 x;
	s16 z;
	s16 x1;
	s16 z1;
	s32 dx;
	s32 dz;
	s32 dy;
	s32 rangeSq;
	f32 outA;
	f32 outB;
	s32 list;
	s32 visibleMask;
	s32 kind;
	u32 row;
	u32 col;
	s16 kindRange;
	s32 quad;
	s32 tileX;
	s32 tileZ;
	s16 speed;
	u16 bits;
	s16 minAngle;
	s16 maxAngle;
	s16 spanMin;
	s16 spanMax;
	s32 foundAny;
	s32 hit;
	s32 maxDistSq;
	s32 sampleX;

	col = arg0;
	ownTypeIndex = alienInstances[col].typeIndex;
	range = alienTypes[ownTypeIndex].collisionRadius;
	startX = (alienInstances[arg0].positionX >> 8) - 1;
	startZ = (alienInstances[arg0].positionZ >> 8) - 1;
	visibleMask = 1;
	speed = alienInstances[arg0].speed;
	maxDistSq = BH_ABS(speed) * alienTypes[ownTypeIndex].mass;
	foundAny = 0;
	list = func_800826E4_91694(arg0);

	for (row = 0; row != 3U; row++) {
		for (col = 0; col != 3U; col++) {

			if (list & visibleMask) {

				tileX = startX + col;
				tileZ = startZ + row;
				bits = func_80078530_874E0(tileX, tileZ);
				quad = 0;

				while (bits) {

					hit = 0;
					kind = bits & 0xF;
					kindRange = ((s16 (*)[16])D_8013BC0C_14ABBC)[currentLevel][kind];

					if (kind < 0xE) {

						x = (s16)(tileX << 8) + ((quad & 1) << 7) + 0x40;
						z = (s16)(tileZ << 8) + (((quad >> 1) & 1) << 7) + 0x40;
						dx = x - alienInstances[arg0].positionX;
						dz = z - alienInstances[arg0].positionZ;
						terrainHeight = (GetTerrainHeightFixed(x, z) >> 8) + ((s16 (*)[16])D_8013BB8C_14AB3C)[currentLevel - 1][kind];
						dy = range + kindRange;
						if (((dx * dx) + (dz * dz) < dy * dy) && (alienInstances[arg0].positionY < terrainHeight)) {
							if (((maxDistSq >= 0x7A121) || (alienTypes[ownTypeIndex].mass >= 0x4001)) &&
								(((terrainHeight = Atan2s((f32)dx, (f32)dz)), func_80078828_877D8(x, z, (u16)terrainHeight, 0)) != 0)) {
								alienInstances[arg0].speed = 0;
							} else {
								minAngle = Atan2s((f32)dx, (f32)dz);
								maxAngle = minAngle;
								hit = 1;
							}
						}
					} else if (kind >= 0xE) {

						x = D_801416B0_150660[quad][0] + (s16)(tileX << 8);
						z = D_801416C0_150670[quad][0] + (s16)(tileZ << 8);
						x1 = D_801416B0_150660[quad][1] + (s16)(tileX << 8);

						minAngle = Atan2s((z1 = D_801416C0_150670[quad][1] + (s16)(tileZ << 8), (f32)(dx = x - alienInstances[arg0].positionX)), (f32)(dz = z - alienInstances[arg0].positionZ));
						terrainHeight = (GetTerrainHeightFixed(x, z) >> 8) + ((s16 (*)[16])D_8013BB8C_14AB3C)[currentLevel - 1][kind];
						dy = range + kindRange;
						rangeSq = dy * dy;
						if (((dx * dx) + (dz * dz) < rangeSq) && (alienInstances[arg0].positionY < terrainHeight)) {
							hit = 1;
						}

						dx = alienInstances[arg0].positionX - x1;
						dz = alienInstances[arg0].positionZ - z1;
						maxAngle = Atan2s((f32)-dx, (f32)-dz);
						terrainHeight = (GetTerrainHeightFixed(x1, z1) >> 8) + ((s16 (*)[16])D_8013BB8C_14AB3C)[currentLevel - 1][kind];
						if (alienInstances[arg0].positionY < terrainHeight) {
							if (((dx * dx) + (dz * dz)) < rangeSq) {
								hit = 1;
							}
							dx = (s32)((((f32)coss(alienInstances[arg0].direction)) * (1.0 / 32768.0)) * (range + kindRange));
							dz = (s32)((((f32)sins(alienInstances[arg0].direction)) * (1.0 / 32768.0)) * (range + kindRange));
							dx += alienInstances[arg0].positionX;
							dz += alienInstances[arg0].positionZ;
							if (func_8010EF40_11DEF0(
									(f32)x, (f32)z, (f32)x1, (f32)z1, (f32)alienInstances[arg0].positionX, (f32)alienInstances[arg0].positionZ,
									(f32)dx,
									(f32)dz,
									&outA, &outB) != 0) {
								hit = 1;
							}

							if (hit) {
								terrainHeight = func_80078D64_87D14((s16)(tileX << 8), (s16)(tileZ << 8), quad);
								if ((terrainHeight != -1) && (kind != 0xE)) {

									if (func_80078FE0_87F90((u8 *)&D_80259D90[terrainHeight], (VehicleInstance *)&alienInstances[arg0], &sampleX) != 0) {
										func_800792E0_88290((u8 *)&D_80259D90[terrainHeight], sampleX);
										hit = 0;
									}
								}
							}
						}

					}

					if (hit) {
						if (foundAny == 0) {
							spanMin = minAngle;
							spanMax = minAngle;
						} else if ((s16)(minAngle - spanMin) < 0) {
							spanMin = minAngle;
						} else if ((s16)(minAngle - spanMax) > 0) {
							spanMax = minAngle;
						}

						if ((s16)(maxAngle - spanMin) < 0) {
							spanMin = maxAngle;
						} else if ((s16)(maxAngle - spanMax) > 0) {
							spanMax = maxAngle;
						}
						foundAny = 1;
					}
					bits >>= 4;
					quad++;
				}
			}
			visibleMask <<= 1;
		}
	}

	if (foundAny) {
		*arg1 = spanMin;
		*arg2 = spanMax;
		return 1;
	}
	return 0;
}

/* Never called: nops that keep the code linked after this point at the addresses the
 * instruction cache layout was tuned for (see tools/icache-layout/README.md).
 * Resize it when the code above changes size. */
#pragma GLOBAL_ASM("src/overlay_gameplay/outside/884C0_pad.s")

void func_80083EF4_92EA4(AlienInstance *arg0, void *arg1, s16 arg2, s16 arg3)
{
	u8 typeIndex;
	f32 strength;
	typeIndex = arg0->typeIndex;
	if (!(arg0->collisionFlags & 1))
	{
		arg0->collisionFlags |= 1;
		func_8007EB74_8DB24(arg0, arg1);
	}
	ResolveAlienCollisions(arg0 - alienInstances, 0, 1);
	if (arg1 == D_80052B34)
	{
		arg0->collisionFlags |= 8;
	}
	if ((arg0->flags & ALIEN_FLAG_WALKER_SLOT) && (arg0->flags & (ALIEN_FLAG_ACTIVATION_PENDING | ALIEN_FLAG_IN_ACTIVE_LIST)))
	{
		ForceWalker((u8)(arg0->flags & 7), arg0->positionX, arg0->positionZ);
	}
	arg2 /= 2;
	if ((alienTypes[typeIndex].mass * 4) <= arg2)
	{
		arg0->flags |= ALIEN_FLAG_FACING_LOCKED;
		arg0->desiredDirection = arg0->facing;
		strength = arg2 / (f32)(u32)alienTypes[typeIndex].mass;
		if (strength > 10.0f)
		{
			strength = 10.0f;
		}
		if (alienTypes[typeIndex].defaultSpeed != 0)
		{
			func_801022F4_1112A4((VehicleInstance *)arg0, arg3, (s16)(strength * 32.0f));
		}
	}
}

void func_800847D0_93780(u8 arg0)
{
	u8 typeIdx = alienInstances[arg0].typeIndex;
	s16 rnd;
	if (alienTypes[typeIdx].flags & 0x1000)
	{
		func_80084904_938B4(arg0);
		return;
	}
	rnd = (func_800038E0_44E0() >> 9) - 0x20;
	alienInstances[arg0].targetX = alienInstances[arg0].positionX;
	alienInstances[arg0].targetZ = alienInstances[arg0].positionZ;
	alienInstances[arg0].collisionCounter = (-rnd < rnd ? rnd : -rnd) + (0x2000 / alienTypes[typeIdx].turnRate);
	alienInstances[arg0].collisionFlags |= 1;
	alienInstances[arg0].desiredDirection += (rnd < 0 ? -1 : 1) << 13;
}

void func_80084904_938B4(u8 arg0)
{
	s16 var_a3;
	u8 typeIdx;
	s16 sp2A;
	var_a3 = (func_800038E0_44E0() >> 1) - 0x4000;
	typeIdx = alienInstances[arg0].typeIndex;
	if (!(alienTypes[typeIdx].flags & 1))
	{
		if (((-var_a3 < var_a3) ? var_a3 : -var_a3) < 0x2000)
		{
			var_a3 += (var_a3 < 0 ? -1 : 1) << 13;
		}
	}
	sp2A = alienInstances[arg0].desiredDirection + var_a3;
	alienInstances[arg0].targetX = alienInstances[arg0].positionX + (2000.0 * ((f32)coss(sp2A) * (1.0 / 32768.0)));
	alienInstances[arg0].targetZ = alienInstances[arg0].positionZ + (2000.0 * ((f32)sins(sp2A) * (1.0 / 32768.0)));
	if (alienTypes[typeIdx].defaultSpeed > 0)
	{
		alienInstances[arg0].collisionCounter = 0x5DC / (alienTypes[typeIdx].defaultSpeed >> 5);
		alienInstances[arg0].collisionFlags |= 1;
	}
	alienInstances[arg0].desiredDirection = sp2A;
}

void func_80084D80_93D30(u8 arg0)
{
	alienInstances[arg0].flags &= ~ALIEN_FLAG_X;
	if (D_80052ACA == GAME_PHASE_BOSS || alienInstances[arg0].flags & ALIEN_FLAG_DEAD)
	{
		return;
	}
	func_800A4150_B3100(alienInstances[arg0].parentIndex);
	if (alienInstances[alienInstances[arg0].unk26].typeIndex == ALIEN_TYPE_HARVESTER)
	{
		alienInstances[arg0].parentIndex = alienInstances[arg0].unk26;
		if (alienInstances[arg0].typeIndex == ALIEN_SCOUT)
		{
			alienInstances[arg0].flags |= (ALIEN_FLAG_UNKE | ALIEN_FLAG_TARGET_OBJ);
			alienInstances[arg0].flags &= ~ALIEN_FLAG_CIRCLING;  
			alienInstances[arg0].targetIndex = alienInstances[arg0].unk26 & 0xff;
		}
	}
	alienInstances[arg0].unk26 = 0;
}

// Get X,Z distance between entities
s32 func_80084E54_93E04(EntityInstance *entity1, EntityInstance *entity2)
{
	s32 xDiff;
	s32 zDiff;
	s16 zPos;
	s32 halfAbsoluteXDiff;
	s32 halfAbsoluteZDiff;
	s32 absoluteXDiff;
	s32 absoluteZDiff;
	xDiff = entity1->posX - entity2->posX;
	if ((-xDiff) < xDiff)
	{
		absoluteXDiff = xDiff;
	}
	else
	{
		absoluteXDiff = -xDiff;
	}
	halfAbsoluteXDiff = absoluteXDiff;
	if (!halfAbsoluteXDiff) {}
	halfAbsoluteXDiff = halfAbsoluteXDiff >> 1;
	zDiff = entity1->posZ - entity2->posZ;
	if ((-zDiff) < zDiff)
	{
		absoluteZDiff = zDiff;
	}
	else
	{
		absoluteZDiff = -zDiff;
	}
	halfAbsoluteZDiff = absoluteZDiff >> 1;
	return ((s32) sqrtf(
		(f32) ((halfAbsoluteXDiff * halfAbsoluteXDiff) + (halfAbsoluteZDiff * halfAbsoluteZDiff))
	)) * 2;
}

// Get X,Y,Z distance between entities
s32 func_80084F00_93EB0(EntityInstance *vehicle, EntityInstance *alien)
{
	s32 hx;
	s32 hy;
	s32 new_var2;
	s32 hz;
	s32 diff = ((0, vehicle->posX)) - alien->posX;
	s32 new_var;
	s32 var_v0 = -diff;
	if ((-diff) < diff)
	{
		var_v0 = diff;
	}
	else
	{
		var_v0 = -diff;
	}
	new_var = vehicle->posY - alien->posY;
	hx = var_v0 >> 1;
	diff = new_var;
	new_var = diff;
	var_v0 = -diff;
	if ((-diff) < diff)
	{
		var_v0 = new_var;
	}
	else
	{
		var_v0 = -diff;
	}
	hy = var_v0 >> 1;
	var_v0 = -diff;
	new_var2 = vehicle->posZ - alien->posZ;
	diff = new_var2;
	if ((-diff) < diff)
	{
		var_v0 = diff;
	}
	else
	{
		var_v0 = -diff;
	}
	hz = var_v0 >> 1;
	return ((s32)sqrtf((f32)(((hx * hx) + (hy * hy)) + (hz * hz)))) * 2;
}

s32 func_80084FE8_93F98(u8 arg0, u16 arg1)
{
	s32 diff_x;
	s32 diff_y;
	s32 var_v1;
	s16 xx;
	s16 sp30;
	AlienInstance *s0;

	s0 = &alienInstances[arg0];
	diff_x = D_80052B34->positionX - s0->positionX;
	diff_y = D_80052B34->positionZ - s0->positionZ;
	sp30 = Atan2s((f32) diff_x, (f32) diff_y);
	var_v1 = (-(Atan2s((f32) diff_x, (f32) diff_y) - s0->facing)) < (sp30 - s0->facing)
				 ? Atan2s((f32) diff_x, (f32) diff_y) - s0->facing
				 : -(Atan2s((f32) diff_x, (f32) diff_y) - s0->facing);
	if (var_v1 < arg1)
	{
		return 1;
	}
	return 0;
}

s32 func_800850DC_9408C(u8 arg0, u16 arg1)
{
	s32 sp24;
	s32 sp20;
	s32 var_v1;
	s16 xx;
	s16 sp30;
	AlienInstance *s0;

	s0 = &alienInstances[arg0];
	sp24 = s0->targetX - s0->positionX;
	sp20 = s0->targetZ - s0->positionZ;
	sp30 = Atan2s(sp24, sp20);
	var_v1 = (-(Atan2s(sp24, sp20) - s0->facing)) < (sp30 - s0->facing)
				 ? Atan2s(sp24, sp20) - s0->facing
				 : -(Atan2s(sp24, sp20) - s0->facing);

	if (var_v1 < arg1)
	{
		return 1;
	}

	return 0;
}

s32 func_800851C8_94178(u8 arg0, u8 arg1, u16 arg2) {
	Unk8014DD50 *weapon;
	AlienInstance *alien;
	s32 sp54;
	s32 sp50;
	s32 sp4C;
	s32 dx;
	s16 sp46;
	s16 sp44;
	s32 dz;

	weapon = &D_8014DD50[arg1];
	alien = &alienInstances[arg0];
	func_80128428_1373D8(alien, weapon->unk0, 0, weapon->unk4, &sp54, &sp50, &sp4C);
	dx = D_80052B34->positionX - sp54;
	dz = D_80052B34->positionZ - sp4C;
	sp44 = Atan2s(dx, dz);
	if (-(s16)(Atan2s(dx, dz) - (alien->facing - (u16)weapon->unk6)) < (s16)(sp44 - (alien->facing - (u16)weapon->unk6))) {
		dx = (s16)(Atan2s(dx, dz) - alien->facing + (u16)weapon->unk6);
	} else {
		dx = -(s16)(Atan2s(dx, dz) - alien->facing + (u16)weapon->unk6);
	}
	if (dx < arg2) {
		return 1;
	}
	return 0;
}

s32 func_80085340_942F0(u8 arg0, u16 arg1)
{
	s32 var_v1;
	s32 diff_y;
	s32 diff_x;
	s16 sp22;
	diff_x = alienInstances[arg0].positionX - D_80052B34->positionX;
	diff_y = alienInstances[arg0].positionZ - D_80052B34->positionZ;

	sp22 = Atan2s((f32)diff_x, (f32)diff_y);
	if ((-(Atan2s((f32)diff_x, (f32)diff_y) - D_80052B34->facing)) < (sp22 - D_80052B34->facing))
	{
		var_v1 = Atan2s((f32)diff_x, (f32)diff_y) - D_80052B34->facing;
	}
	else
	{
		var_v1 = -(Atan2s((f32)diff_x, (f32)diff_y) - D_80052B34->facing);
	}
	if (var_v1 < (s32) arg1)
	{
		return 1;
	}
	return 0;
}

s32 func_80085448_943F8(u8 arg0) {
	s32 dx = D_80052B34->positionX - alienInstances[arg0].positionX;
	s32 dz = D_80052B34->positionZ - alienInstances[arg0].positionZ;
	s32 abs_dx;
	s32 abs_dz;
	s32 max;

	abs_dx = -dx < dx ? dx : -dx;
	abs_dz = -dz < dz ? dz : -dz;
	max = abs_dz < abs_dx
		? -dx < dx ? dx : -dx
		: -dz < dz ? dz : -dz;

	if ((D_80052B34->positionY < alienInstances[arg0].positionY) && (max < 0x200)) {
		return 1;
	}
	return 0;
}

s32 func_80085524_944D4(u8 arg0) {
	return ((u32)(arg0 + D_80052A8C) % 5U) == 0;
}

void func_8008554C_944FC(u8 arg0)
{
	s32 sp4C;
	s32 sp48;
	s32 sp44;
	s32 sp40;
	s32 sp3C;
	s32 sp38;
	sp4C = alienInstances[arg0].positionX;
	if (alienInstances[arg0].flags & (ALIEN_FLAG_TARGET_VEHICLE | ALIEN_FLAG_AWAY))
	{
		sp48 = alienInstances[arg0].positionY;
	}
	else
	{
		sp48 = alienInstances[arg0].positionY + 0x64;
	}
	sp44 = alienInstances[arg0].positionZ;
	sp40 = D_80052B34->positionX;
	if (waterLevel >= D_80052B34->positionY)
	{
		sp3C = D_80052B34->positionY;
	}
	else
	{
		sp3C = D_80052B34->positionY + 0x32;
	}
	sp38 = D_80052B34->positionZ;
	if (func_80085524_944D4(arg0) != 0)
	{
		if ((func_800862B4_95264(arg0, sp4C, sp48, sp44, sp40, sp3C, sp38) != 0) ||
			(func_80126268_135218((s16) sp4C, (s16) sp48, (s16) sp44, &sp40, &sp3C, &sp38, 0, 6) != 0))
		{
			alienInstances[arg0].hasClearShot = 0;
		}
		else
		{
			alienInstances[arg0].hasClearShot = 1;
		}
	}
}

// AI - Plays a weapon-impact sound at an alien's position if it is newly damaged
void func_80085690_94640(u8 arg0, s16 arg1)
{
	s32 x;
	AlienInstance *alien;
	x = func_80084FE8_93F98(arg0, arg1);
	if (x && alienInstances[arg0].unk1E == 0)
	{
		alien = &alienInstances[arg0];
		func_80122524_1314D4(D_80052B34,
			weaponTable[alienTypes[(alien->typeIndex & 0xFF & 0xFF)].weapon1].baseDamage,
			alien->positionX, alien->positionZ);
		alien->unk1E = 0x1C;
	}
}

s32 func_80085780_94730(u8 arg0) {
	if (alienInstances[arg0].flags & ALIEN_FLAG_HIT_FLASH) {
		alienInstances[arg0].flags |= (ALIEN_FLAG_PLAYER | ALIEN_FLAG_TARGET_PT);
		return 1;
	}
	return 0;
}

s32 func_80085838_947E8(u8 arg0)
{
	s32 abs_dx;
	s32 abs_dz;
	s32 max;
	s32 dx = D_80052B34->positionX - alienInstances[arg0].positionX;
	s32 dz = D_80052B34->positionZ - alienInstances[arg0].positionZ;

	abs_dx = -dx < dx ? dx : -dx;
	abs_dz = -dz < dz ? dz : -dz;
	max = abs_dz < abs_dx
		? -dx < dx ? dx : -dx
		: -dz < dz ? dz : -dz;

	if (max < 0x1800)
	{
		return 1;
	}
	return 0;
}

s32 func_80085900_948B0(u8 arg0, s32 arg1)
{
	s32 abs_dx;
	s32 abs_dz;
	s32 max;
	s32 dx = D_80052B34->positionX - alienInstances[arg0].positionX;
	s32 dz = D_80052B34->positionZ - alienInstances[arg0].positionZ;

	abs_dx = -dx < dx ? dx : -dx;
	abs_dz = -dz < dz ? dz : -dz;
	max = abs_dz < abs_dx
		? -dx < dx ? dx : -dx
		: -dz < dz ? dz : -dz;

	if (arg1 < max)
	{
		alienInstances[arg0].flags |= (ALIEN_FLAG_PLAYER | ALIEN_FLAG_TARGET_PT);
		return 1;
	}
	alienInstances[arg0].flags &= ~ALIEN_FLAG_TARGET_PT;
	return 0;
}

s32 func_800859F4_949A4(u8 arg0) {
	AlienInstance *inst = &alienInstances[arg0];
	if (func_80084FE8_93F98(arg0, (alienTypes[inst->typeIndex].unk51 * 0xC8)) != 0) {
		inst->flags |= (ALIEN_FLAG_PLAYER | ALIEN_FLAG_TARGET_PT);
		return 1;
	}
	return 0;
}

s16 func_80085A9C_94A4C(s16 arg0, s16 arg1, s32 arg2, s32 arg3, s16 arg4)
{
	s16 diff;
	diff = arg1 - arg0;
	if (arg4 < diff && arg0 < arg2)
	{
		arg0 += arg4;
	}
	else if (diff < -arg4 && arg3 < arg0)
	{
		arg0 -= arg4;
	}
	return arg0;
}

s32 func_80085B14_94AC4(u8 arg0, s16 arg1, s32 arg2, s16 arg3, s16 arg4)
{
	u8 sp47;
	s16 xx;
	s16 temp_t1;
	s32 var_v0;
	s32 temp_v1;
	s32 temp_dx;
	s32 temp_dy;
	sp47 = alienInstances[arg0].typeIndex;
	temp_dx = arg3 - alienInstances[arg0].positionX;
	temp_dy = arg4 - alienInstances[arg0].positionZ;
	xx = Atan2s((f32)temp_dx, (f32)temp_dy);
	temp_t1 = xx - alienInstances[arg0].facing;
	D_8014DD50[arg1].unk6 =
		func_80085A9C_94A4C(D_8014DD50[arg1].unk6, -temp_t1, arg2, -arg2, alienTypes[sp47].turnRate);
	temp_v1 = D_8014DD50[arg1].unk6 + temp_t1;

	var_v0 = -temp_v1 < temp_v1 ? temp_v1 : -temp_v1;
	if ((alienTypes[sp47].turnRate * 2) < var_v0)
	{
		return 1;
	}
	return 0;
}

s16 func_80085C50_94C00(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5) {
	s16 temp_v0 = arg3 - arg0;
	s16 temp_v1 = arg5 - arg2;
	return Atan2s(sqrtf((f32)((temp_v0 * temp_v0) + (temp_v1 * temp_v1))), (f32) -(s16)(arg4 - arg1));
}

void func_80085CE0_94C90(u8 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4) {
	u8 sp27 = alienInstances[arg0].typeIndex;
	(&D_8014DD50[arg1])->unkA = func_80085A9C_94A4C((&D_8014DD50[arg1])->unkA,
		func_80085C50_94C00(alienInstances[arg0].positionX,
			alienInstances[arg0].positionY + (&D_8014DD50[arg1])->unk2,
			alienInstances[arg0].positionZ,
			arg2, arg3, arg4),
		0x71C, -0x1555, alienTypes[sp27].turnRate);
}

void func_80085DC8_94D78(u8 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4) {
	func_80085CE0_94C90(arg0, arg1, arg2, arg3, arg4);
	func_80085B14_94AC4(arg0, arg1, 0x2000, arg2, arg4);
}

s32 func_80085E2C_94DDC(u8 arg0, s16 arg1, s32 arg2)
{
	u8 sp47;
	s16 new_var;
	s16 sp42;
	s32 temp_v1;
	s32 temp_dx;
	s32 temp_dy;
	sp47 = alienInstances[arg0].typeIndex;
	temp_dx = D_80052B34->positionX - alienInstances[arg0].positionX;
	temp_dy = D_80052B34->positionZ - alienInstances[arg0].positionZ;
	new_var = Atan2s((f32)temp_dx, (f32)temp_dy);
	sp42 = new_var - alienInstances[arg0].facing;
	D_8014DD50[arg1].unk6 = func_80085A9C_94A4C(D_8014DD50[arg1].unk6, -sp42, arg2, -arg2, alienTypes[sp47].turnRate);
	if ((alienTypes[sp47].turnRate * 2) < BH_ABS(D_8014DD50[arg1].unk6 + sp42))
	{
		return 1;
	}
	return 0;
}

s32 func_80085F68_94F18(u8 arg0, s16 arg1, s32 arg2)
{
	u8 typeIndex;
	s16 sp62x;
	s16 sp62;
	s32 res;
	s32 xDif;
	s32 sp54;
	s32 sp50;
	s32 sp4C;
	s32 zDif;

	typeIndex = alienInstances[arg0].typeIndex;
	func_80128428_1373D8(&alienInstances[arg0], D_8014DD50[arg1].unk0, 0, D_8014DD50[arg1].unk4, &sp54, &sp50, &sp4C);

	xDif = D_80052B34->positionX - sp54;
	zDif = D_80052B34->positionZ - sp4C;
	res = Atan2s((f32)xDif, (f32)zDif);
	sp62 = res - alienInstances[arg0].facing;
	D_8014DD50[arg1].unk6 = func_80085A9C_94A4C(D_8014DD50[arg1].unk6, -sp62, arg2, -arg2, alienTypes[typeIndex].turnRate);

	if ((alienTypes[typeIndex].turnRate * 2) < BH_ABS(D_8014DD50[arg1].unk6 + sp62))
	{
		return 1;
	}

	return 0;
}

s16 func_800860CC_9507C(s16 arg0, s16 arg1, s16 arg2) {
	s16 pad;
	s16 sp1C;
	s16 temp_v1;
	s16 temp_a3;
	temp_v1 = D_80052B34->positionX - arg0;
	sp1C = D_80052B34->positionY - arg1;
	temp_a3 = D_80052B34->positionZ - arg2;
	return Atan2s(sqrtf((f32)((temp_v1 * temp_v1) + (temp_a3 * temp_a3))), (f32)-sp1C);
}

void func_80086164_95114(u8 arg0, s16 arg1)
{
	u8 sp27 = alienInstances[arg0].typeIndex;
	(&D_8014DD50[arg1])->unkA = func_80085A9C_94A4C((&D_8014DD50[arg1])->unkA,
		func_800860CC_9507C(alienInstances[arg0].positionX,
			alienInstances[arg0].positionY + (&D_8014DD50[arg1])->unk2,
			alienInstances[arg0].positionZ),
		0x71C,
		-0x1555,
		alienTypes[sp27].turnRate);
}

s32 func_80086230_951E0(u8 arg0, s16 arg1, s32 arg2) {
	func_80086164_95114(arg0, arg1);
	return func_80085E2C_94DDC(arg0, arg1, arg2);
}

void func_80086270_95220(Projectile *arg0) {
	Unk80152B80 *entry;
	if (arg0 == NULL) {
		return;
	}
	entry = (Unk80152B80 *)&weaponTable[arg0->bulletType];
	if (entry->unkE == 0) {
		return;
	}
	arg0->unk18 = (s32) D_80052B34;
}

s32 func_800862B4_95264(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
	s32 minX;
	s32 maxX;
	s32 minZ;
	s32 maxZ;
	AlienInstance *inst;
	s32 i;
	s32 dx;
	s32 dz;
	s32 negDX;
	s32 negDZ;
	s32 absDeltaX;
	s32 absDeltaZ;

	if (alienTypes[alienInstances[arg0].typeIndex].flags & 0x00400000) {
		return 0;
	}

	arg4 |= 0;
	if (arg1 < arg4) {
		minX = arg1 - 0xC8;
		maxX = arg4 + 0xC8;
	} else {
		minX = arg4 - 0xC8;
		maxX = arg1 + 0xC8;
	}

	if (arg3 < arg6) {
		minZ = arg3 - 0xC8;
		maxZ = arg6 + 0xC8;
	} else {
		minZ = arg6 - 0xC8;
		maxZ = arg3 + 0xC8;
	}

	arg4 |= 0;
	for (i = 0; i < 0xFF; i++) {
		s32 dist;

		if (i == arg0) {
			continue;
		}

		inst = &alienInstances[i];
		if ((inst->positionX < minX) || (maxX < inst->positionX)) {
			continue;
		}

		if ((inst->positionZ < minZ) || (maxZ < inst->positionZ)) {
			continue;
		}

		if (inst->typeIndex < ALIEN_FIRST_COMBAT_TYPE) {
			continue;
		}

		dist = GetSquaredDistanceToLine(arg1, arg3, arg4, arg6, inst->positionX, inst->positionZ);

		if (dist >= alienTypes[inst->typeIndex].collisionRadiusSquared) {
			continue;
		}

		dx = arg1 - arg4;
		negDX = -dx;
		absDeltaX = (negDX < dx) ? dx : negDX;
		dz = arg3 - arg6;
		negDZ = -dz;
		absDeltaZ = (negDZ < dz) ? dz : negDZ;

		if (absDeltaZ < absDeltaX) {
			dist = GetSquaredDistanceToLine(arg1, arg2, arg4, arg5, inst->positionX, inst->positionY);
		} else {
			dist = GetSquaredDistanceToLine(arg3, arg2, arg6, arg5, inst->positionZ, inst->positionY);
		}

		if (dist < alienTypes[inst->typeIndex].collisionRadiusSquared) {
			return 1;
		}
	}

	return 0;
}

s32 func_800865F4_955A4(u8 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
	s32 originX;
	s32 originY;
	s32 originZ;
	Projectile *projectile;
	s32 typeIndex;
	s32 otherX;
	s32 otherY;
	s32 otherZ;

	typeIndex = alienInstances[arg0].typeIndex;
	if (alienInstances[arg0].unk1E != 0) {
		return 0;
	}

	if ((alienTypes[typeIndex].flags & 0x200) && (alienInstances[arg0].flags & ALIEN_FLAG_Z)) {
		alienTypes[typeIndex].gun1X = -alienTypes[typeIndex].gun1X;
		alienTypes[typeIndex].gun2X = -alienTypes[typeIndex].gun2X;
	}

	func_80128504_1374B4(&alienInstances[arg0], arg1, &originX, &originY, &originZ);
	if (func_800862B4_95264(arg0, originX, originY, originZ, arg2, arg3, arg4) != 0) {
		return 0;
	}

	if (alienTypes[typeIndex].flags & 0x100) {
		func_80128428_1373D8(&alienInstances[arg0], -alienTypes[typeIndex].gun1X, alienTypes[typeIndex].gun1Y, alienTypes[typeIndex].gun1Z, &otherX, &otherY, &otherZ);
		if (func_800862B4_95264(arg0, otherX, otherY, otherZ, arg2, arg3, arg4) != 0) {
			return 0;
		}
	}

	projectile = func_80129354_138304((EntityInstance *)&alienInstances[arg0], arg1, arg2, arg3, arg4);

	func_80086270_95220(projectile);

	if (alienTypes[typeIndex].flags & 0x200) {
		if (alienInstances[arg0].flags & ALIEN_FLAG_Z) {
			alienTypes[typeIndex].gun1X = -alienTypes[typeIndex].gun1X;
			alienTypes[typeIndex].gun2X = -alienTypes[typeIndex].gun2X;
		}
		alienInstances[arg0].flags = alienInstances[arg0].flags ^ ALIEN_FLAG_Z;
	}

	if ((arg1 == 0) && (alienTypes[typeIndex].flags & 0x100)) {
		alienInstances[arg0].unk1E = 0;
		alienTypes[typeIndex].gun1X = -alienTypes[typeIndex].gun1X;
		projectile = func_80129354_138304((EntityInstance *)&alienInstances[arg0], arg1, arg2, arg3, arg4);
		func_80086270_95220(projectile);
		alienTypes[typeIndex].gun1X = -alienTypes[typeIndex].gun1X;
	}

	if ((arg1 == 1) && (alienTypes[typeIndex].flags & 0x01000000)) {
		alienInstances[arg0].unk1E = 0;
		alienTypes[typeIndex].gun2X = -alienTypes[typeIndex].gun2X;
		projectile = func_80129354_138304((EntityInstance *)&alienInstances[arg0], arg1, arg2, arg3, arg4);
		func_80086270_95220(projectile);
		alienTypes[typeIndex].gun2X = -alienTypes[typeIndex].gun2X;
	}

	return 1;
}

s32 func_800868A4_95854(u8 arg0, s32 arg1, s16 arg2, s16 arg3)
{
	s32 targetY;
	s32 targetX;
	s32 pad4C;
	s32 targetZ;
	s32 stackPad[4];
	f32 slope;
	f32 cosine;
	s32 pad2C;
	f32 angle[1];

	targetX = (15000.0 * ((f32)coss(alienInstances[arg0].facing + arg2) * (1.0 / 32768.0))) + alienInstances[arg0].positionX;

	targetZ = (15000.0 * ((f32)sins(alienInstances[arg0].facing + arg2) * (1.0 / 32768.0))) + alienInstances[arg0].positionZ;
	angle[0] = (3.141592654 * (f32)arg3) / 32768;
	cosine = cosf(angle[0]);
	slope = sinf(angle[0]) / cosine;
	targetY = (-15000.0f * slope) + alienInstances[arg0].positionY;
	return func_800865F4_955A4(arg0, arg1, targetX, targetY, targetZ);
}

s32 func_80086A34_959E4(u8 arg0, s32 arg1, s16 arg2)
{
	s16 var_a3;
	s16 sp54;
	s32 angle;
	s16 sp4E;
	s16 temp_v1;
	f32 sp48;
	s16 sp46;
	s16 sp44;
	AlienInstance *var_s1;
	f32 sp3C;

	temp_v1 = alienInstances[arg0].typeIndex;
	var_s1 = (AlienInstance*)D_80052B34;
	if (alienInstances[arg0].unk1E != 0) {
		return 0;
	}

	if (!(alienInstances[arg0].flags & ALIEN_FLAG_PLAYER) && (alienInstances[arg0].flags & ALIEN_FLAG_TARGET_OBJ)) {
		s16 temp = alienInstances[arg0].targetIndex;
		if (temp != 0x100) {
			var_s1 = &alienInstances[temp];
		}
	}

	sp46 = (alienInstances[arg0].positionX - var_s1->positionX) >> 2;
	sp44 = (alienInstances[arg0].positionZ - var_s1->positionZ) >> 2;
	sp3C = sinf(((3.141592654 * (f64)(f32)alienTypes[temp_v1].maxAimPitch) * (1.0 / 32768.0)));
	sp48 = sp3C / cosf(((3.141592654 * (f64)(f32)alienTypes[temp_v1].maxAimPitch) / (32768.0 * 1.0)));
	sp4E = (s32)sqrtf(sp46 * sp46 + sp44 * sp44) * 4;
	angle = alienInstances[arg0].facing + arg2;
	sp3C = coss(angle & 0xFFFF);
	sp54 = ((f64)alienInstances[arg0].positionX + (f64)sp4E * (sp3C * (1.0 / 32768.0)));
	angle = alienInstances[arg0].facing + arg2;
	temp_v1 = ((f64)sp4E * ((f32)sins(angle & 0xFFFF) * (1.0 / 32768.0)) + (f64)alienInstances[arg0].positionZ);
	var_a3 = var_s1->positionY + 0x14;
	if (sp4E == 0) {
		return 0;
	}

	if (sp48 * (f32)sp4E < (f32)(alienInstances[arg0].positionY - var_a3)) {
		var_a3 = ((f32)alienInstances[arg0].positionY - sp48 * (f32)sp4E);
	}

	if ((f32)(alienInstances[arg0].positionY - var_a3) < -sp48 * (f32)sp4E) {
		var_a3 = ((f32)alienInstances[arg0].positionY + sp48 * (f32)sp4E);
	}

	return func_800865F4_955A4(arg0, arg1, sp54, var_a3, temp_v1);
}

s32 func_80086D70_95D20(u8 arg0, s32 arg1, s16 arg2)
{
	u8 typeIndex;
	s32 originX;
	s32 originY;
	s32 originZ;
	s16 targetX;
	s16 targetY;
	s16 targetZ;
	s16 distance;
	f32 slope;
	s16 dx;
	s16 dz;
	AlienInstance* target;
	f32 sine;

	typeIndex = alienInstances[arg0].typeIndex;
	target = (AlienInstance *)D_80052B34;
	if (alienInstances[arg0].unk1E != 0) {
		return 0;
	}

	if (!(alienInstances[arg0].flags & ALIEN_FLAG_PLAYER) && (alienInstances[arg0].flags & ALIEN_FLAG_TARGET_OBJ)) {
		if (alienInstances[arg0].targetIndex != 0x100) {
			target = &alienInstances[alienInstances[arg0].targetIndex];
		}
	}

	func_80128504_1374B4(&alienInstances[arg0], arg1, &originX, &originY, &originZ);
	dx = ((originX - target->positionX) >> 2);
	dz = ((originZ - target->positionZ) >> 2);
	sine = sinf((f32)((3.141592654 * (f32)alienTypes[typeIndex].maxAimPitch) * (1.0 / 32768.0)));
	slope = sine / cosf((f32)((3.141592654 * (f64)(f32)alienTypes[typeIndex].maxAimPitch) / (32768.0 * 1.0)));
	distance = ((s32)sqrtf((f32)((dx * dx) + (dz * dz))) * 4);
	targetX = (((f32)coss((u16)(alienInstances[arg0].facing + arg2)) * (1.0 / 32768.0) * distance) + originX);
	targetZ = (((f32)sins((u16)(alienInstances[arg0].facing + arg2)) * (1.0 / 32768.0) * distance) + originZ);
	targetY = target->positionY + 0x14;
	if (distance == 0) {
		return 0;
	}
	if ((f32)(originY - targetY) > slope * (f32)distance) {
		targetY = (s16)(s32)((f32)originY - slope * (f32)distance);
	}
	if ((f32)(originY - targetY) < -slope * (f32)distance) {
		targetY = (s16)(s32)((f32)originY + slope * (f32)distance);
	}
	return func_800865F4_955A4(arg0, arg1, targetX, targetY, targetZ);
}

s32 func_800870D8_96088(s32 arg0, s32 arg1)
{
	s32 new_var;
	u32 var_v1;
	if (arg1 != 0)
	{
		var_v1 = ((u32) D_80052A8C) % ((u32) arg1);
	}
	else
	{
		var_v1 = 0;
	}
	if ((arg1 / 2) < ((s32) var_v1))
	{
		return (var_v1 * ((u32) arg0)) - (new_var = ((arg1 * 3) * arg0) / 4);
	}
	return ((arg1 * arg0) / 4) - (var_v1 * arg0);
}

s32 func_80087188_96138(u8 arg0, s32 arg1, s32 arg2) {
	func_80086A34_959E4(arg0, arg1, func_800870D8_96088(0x80, arg2));
}

s32 func_800871CC_9617C(u8 arg0, s32 arg1, s32 arg2)
{
	s16 dx;
	s16 dz;
	s16 angle;
	angle = func_800870D8_96088(0x80, arg2);
	dx = D_80052B34->positionX - alienInstances[arg0].positionX;
	dz = D_80052B34->positionZ - alienInstances[arg0].positionZ;
	if (func_800865F4_955A4(
			arg0,
			arg1,
			((alienInstances[arg0].positionX + (dx * ((f32)coss(angle) * (1.0 / 32768.0)))) + (((f32)sins(angle) * (1.0 / 32768.0)) * dz)),
			D_80052B34->positionY,
			((alienInstances[arg0].positionZ - (dx * ((f32)sins(angle) * (1.0 / 32768.0)))) + (((f32)coss(angle) * (1.0 / 32768.0)) * dz))) != 0)
	{
		return 1;
	}
	return 0;
}

// generic behavior/updater helper used by a lot of aliens in multiple levels
void func_8008735C_9630C(u8 arg0) {
	alienInstances[arg0].flags |= ALIEN_FLAG_TARGET_PT;
	func_8008064C_8F5FC(arg0);
}

// Alien behavior/update func for a lot of aliens in multiple levels
void func_800873A8_96358(u8 arg0)
{
  if (alienInstances[arg0].flags & ALIEN_FLAG_TARGET_PT)
  {
	if (func_80085838_947E8(arg0) != 0)
	{
		func_8008735C_9630C(arg0);
		return;
	}
  }
  alienInstances[arg0].speed = 0;
}

void func_8008741C_963CC(u8 arg0, s16 arg1) {
	u8 typeIndex;
	typeIndex = alienInstances[arg0].typeIndex;
	if (func_800808F0_8F8A0(arg0, &alienInstances[arg0].direction) != 0) {
		arg1 = 0;
	}
	if (arg1 < alienInstances[arg0].speed) {
		alienInstances[arg0].speed -= alienTypes[typeIndex].acceleration;
		if (alienInstances[arg0].speed < arg1) {
			alienInstances[arg0].speed = arg1;
		}
	}
	if (alienInstances[arg0].speed < arg1) {
		alienInstances[arg0].speed += alienTypes[typeIndex].acceleration;
		if (arg1 < alienInstances[arg0].speed) {
			alienInstances[arg0].speed = arg1;
		}
	}
}

s32 func_8008751C_964CC(u8 arg0, s16 arg1, s16 arg2)
{
	AlienInstance *inst;
	s32 varA2;
	s32 tempA3;
	s32 tempV0;
	s16 tempV1;
	s32 varV0;
	s16 typeVal;
	s32 flags;

	inst = &alienInstances[arg0];
	typeVal = alienTypes[inst->typeIndex].defaultSpeed;
	tempV0 = inst->positionX - inst->targetX;
	tempV0 = (s16)tempV0;
	tempA3 = -tempV0;
	tempV1 = inst->positionZ - inst->targetZ;
	tempV1 = (s16)tempV1;
	varA2 = (tempA3 < tempV0) ? tempV0 : tempA3;

	varV0 = ((-tempV1 < tempV1 ? tempV1 : -tempV1) < varA2
		? (s16)(tempA3 < tempV0 ? tempV0 : tempA3)
		: (s16)(-tempV1 < tempV1 ? tempV1 : -tempV1));

	flags = inst->flags;
	if (flags & 0x100) {
		if (flags & 0x40) {
			if (arg2 < varV0) {
				typeVal *= -1;
			} else if (arg1 < varV0) {
				typeVal = 0;
			}
		} else if (varV0 < arg1) {
			typeVal *= -1;
		} else if (varV0 < arg2) {
			typeVal = 0;
		}
	}

	if (typeVal == 0 && !(inst->collisionFlags & 1)) {
		inst->waitCounter = inst->waitCounter - 1;
	} else {
		inst->waitCounter = 0xFF;
	}

	if ((inst->waitCounter <= 0) && ((inst->collisionFlags & 1) == 0)) {
		func_800847D0_93780(arg0);
	}

	func_8008741C_963CC(arg0, typeVal);

	if (typeVal == 0) {
		return 1;
	}
	return 0;
}

void func_80087720_966D0(u8 arg0, s32 arg1)
{
	AlienInstance *inst;
	if (arg1 < 0xFA0) { func_8008554C_944FC(arg0); inst = &alienInstances[arg0]; }
	else { inst = &alienInstances[arg0]; inst->hasClearShot = 1; }

	if ((inst->hasClearShot == 0) && (arg1 < 0x7D0))
	{
		inst->flags |= ALIEN_FLAG_CIRCLING;
		inst += 0;
		inst->flags &= ~ALIEN_FLAG_TARGET_PT;
		return;
	}
	inst->flags |= ALIEN_FLAG_TARGET_PT;
	inst->flags &= ~ALIEN_FLAG_CIRCLING;
}

// attack logic/behavior used by multiple enemies in different levels
s32 func_800877E8_96798(u8 arg0, s16 arg1, s16 arg2) {
	s16 typeVal = alienTypes[alienInstances[arg0].typeIndex].defaultSpeed;
	s16 sp24 = func_80084E54_93E04((EntityInstance *)D_80052B34, (EntityInstance *)&alienInstances[arg0]);

	func_80087720_966D0(arg0, sp24);

	if (alienInstances[arg0].hasClearShot == 0) {
		func_8008064C_8F5FC(arg0);
		return 0;
	}

	if (alienInstances[arg0].collisionFlags & 0xE) {
		func_8008735C_9630C(arg0);
	} else {
		if (alienInstances[arg0].flags & ALIEN_FLAG_TARGET_PT) {
			if (alienInstances[arg0].flags & ALIEN_FLAG_AWAY) {
				if (arg2 < sp24) {
					typeVal *= -1;
				} else if (arg1 < sp24) {
					typeVal = 0;
				}
			} else {
				if (sp24 < arg1) {
					typeVal *= -1;
				} else if (sp24 < arg2) {
					typeVal = 0;
				}
			}
		}
		if (typeVal == 0 && !(alienInstances[arg0].collisionFlags & 1)) {
			alienInstances[arg0].waitCounter = alienInstances[arg0].waitCounter - 1;
		} else {
			alienInstances[arg0].waitCounter = 0xFF;
		}
		if (alienInstances[arg0].waitCounter <= 0 && !(alienInstances[arg0].collisionFlags & 1)) {
			func_800847D0_93780(arg0);
		}
		func_8008741C_963CC(arg0, typeVal);
	}
	return 1;
}

s32 func_800879A4_96954(u8 arg0, s16 arg1, u8 arg2)
{
	u8 sp47;
	s32 sp40;
	s32 sp3C;
	s32 sp38;
	s32 temp_v1;
	s32 temp_a0;
	s32 temp_a1;
	s32 var_v0;
	sp47 = D_80052B34->typeIndex;
	func_80128504_1374B4(&alienInstances[arg0], arg2, &sp40, &sp3C, &sp38);
	temp_v1 = D_80052B34->positionX - sp40;
	temp_a0 = D_80052B34->positionY - sp3C;
	temp_a1 = D_80052B34->positionZ - sp38;
	if ((s32)sqrtf((temp_v1 * temp_v1) + (temp_a0 * temp_a0) + (temp_a1 * temp_a1)) <
		(vehicleTypes[sp47].collisionRadius + arg1))
	{
		return 1;
	}
	else
	{
		return 0;
	}
}

// set up alien for removal with ~2 second timer
void func_80087AAC_96A5C(u8 arg0) {
	if (!(alienInstances[arg0].flags & (ALIEN_FLAG_DESPAWNING | ALIEN_FLAG_DEAD))) {
		alienInstances[arg0].speed = 0;
		alienInstances[arg0].unk2C = 0x28;
		alienInstances[arg0].flags |= ALIEN_FLAG_DESPAWNING;
	}
}

void func_80087AFC_96AAC(u8 arg0)
{
	u8 type_idx;
	s32 step;
	type_idx = alienInstances[arg0].typeIndex;
	step = 4;
	if (alienInstances[arg0].flags & (ALIEN_FLAG_ACTIVATION_PENDING | ALIEN_FLAG_IN_ACTIVE_LIST))
	{
		step = 1;
	}
	if (alienInstances[arg0].unk2C > 0)
	{
		if ((alienInstances[arg0].unk2C == 8) ||
			(((alienInstances[arg0].flags & (ALIEN_FLAG_ACTIVATION_PENDING | ALIEN_FLAG_IN_ACTIVE_LIST)) == 0) && ((alienInstances[arg0].unk2C & (~3)) == 0x20)))
		{
			if ((alienTypes[type_idx].collisionFlags & 0xF) == 1)
			{
				CreateAlienSpawningBeamEffect(
					alienInstances[arg0].positionX,
					alienInstances[arg0].positionY,
					alienInstances[arg0].positionZ,
					alienTypes[type_idx].collisionHeight, 0xC8, 0xC8, 0xDC, 1);
			}
			else
			{
				CreateAlienSpawningBeamEffect(
					alienInstances[arg0].positionX,
					alienInstances[arg0].positionY,
					alienInstances[arg0].positionZ,
					alienTypes[type_idx].collisionRadius, 0xC8, 0xC8, 0xDC, 1);
			}
		}
		alienInstances[arg0].unk2C -= step;
	}
	else
	{
		RemoveAlien(arg0);
	}
}

void ResetAlienWaitCounter(u8 arg0) {
	alienInstances[arg0].waitCounter = 0;
}

void func_80087C74_96C24(u8 arg0) {
	AlienInstance *inst = &alienInstances[arg0];
	if (inst->waitCounter != 0) {
		inst->waitCounter--;
	} else {
		inst->desiredDirection = func_800038E0_44E0();
		inst->waitCounter = func_800038E0_44E0() >> 10;
		if (func_800038E0_44E0() < 0x2000) {
			inst->flags |= ALIEN_FLAG_AWAY;
		} else {
			inst->flags &= ~ALIEN_FLAG_AWAY;
		}
	}
	func_8008064C_8F5FC(arg0);
}

s32 func_80087E30_96DE0(void) {
	AlienInstance *alien = &alienInstances[0xFE];
	s32 i = 0xFE;
	do {
		if ((alien->typeIndex >= ALIEN_TYPE_HCU || (alien->typeIndex == ALIEN_TYPE_HUMAN && (alien->unk24 == 1 || alien->unk24 == 0x1D)))
			&& alien->typeIndex < ALIEN_TYPE_PROCESSOR && alien->typeIndex != ALIEN_SHIELD_GENERATOR && alien->typeIndex != ALIEN_GUN_EMPLACEMENT
			&& !(alien->flags & ALIEN_FLAG_DEAD)) {
			func_80088760_97710(alien);
		}
		alien--;
	} while (i--);
}

// clear/remove all active aliens at full human meter - special handling for different types
void func_80087F08_96EB8(void)
{
  AlienWaveInstance *waves;
  AlienInstance *alien;
  s32 i;
  waves = alienWaves;
 alien = alienInstances; for (i = 0; i < 0xFF; i++, alien++) {
	if ((alien->typeIndex == ALIEN_TYPE_HCU) || (alien->typeIndex == ALIEN_MENTAL_HCU))
	{
	  func_80088760_97710(alien);
	}
	else
	  if (((alien->typeIndex != ALIEN_TYPE_HUMAN) && (alien->typeIndex != ALIEN_SHIELD_GENERATOR)) && (alien->typeIndex != ALIEN_GUN_EMPLACEMENT))
	{
	  if (alien->waveIndex != 0xFF)
	  {
		waves[alien->waveIndex].unk11 = 1;
	  }
	  func_80087AAC_96A5C(i);
	}
  }
}

void func_80088000_96FB0(s16 arg0)
{
	s32 i;
	for (i = 0; i != 0xFF; i++)
	{
		if (arg0 == i)
		{
			continue;
		}
		if (alienInstances[i].typeIndex == ALIEN_TYPE_HUMAN)
		{
			RemoveAlien(i);
		}
		else if (alienInstances[i].typeIndex != ALIEN_TYPE_NOTHING)
		{
			func_80088760_97710(&alienInstances[i]);
		}
	}
}

// Is any Harvester within 2 meals of spawning a mutant?
// US func_800880B8_97068 (src: GUESS, high)
// EU func_800880E8_97BC8
s32 IsAnyHarvesterAboutToMutate(void)
{
	s16 i;
	u8 new_var;
	AlienInstance *inst;
	for (i = D_8014D509; i < D_8014D50A; i++)
	{
		inst = &alienInstances[new_var = D_8014D408[i]];
		if ((inst->typeIndex == ALIEN_TYPE_HARVESTER) && (((s32) inst->unk24) >= (((u8) D_80048168) - 2)))
		{
			return 1;
		}
	}

  return 0;
}

// AI - Applies alien damage, knockback, death effects, and boss health limits.
// 000881d4 Multiplies Adam's weapon damage by 1.8 in easy mode
// 800885C8 halves alien death points in easy
s32 func_80088154_97104(AlienInstance *arg0, s16 arg1, s16 arg2) {
	s32 scratch;
	s32 originalTypeIndex;
	s32 flagsOrDivisor;
	u8 savedTypeByte;
	u8 childIndex;
	s32 knockbackScale;
	AlienType *originalType;
	s32 savedTypeIndex;

	scratch = arg0->typeIndex;
	originalTypeIndex = scratch;
	scratch |= 0;
	if ((currentShieldWallIndex != arg0->stage) && (arg0->stage != 0xFF)) {
		return 0;
	}
	if ((D_8004DCBC != 0) || (currentLevel == LEVEL_COMET)) {
		arg1 = (s16)(arg1 >> 1);
	}
	if (gameInfoFlags & D_80052ACD_FLAG_EASY_MODE) {
		arg1 = (s16)((f32)arg1 * D_80031418);
	}
	flagsOrDivisor = arg0->flags;
	if ((flagsOrDivisor & ALIEN_FLAG_INVINCIBLE) || (arg0 == (AlienInstance*)D_80140AC4_14FA74)) {
		arg1 = 0;
	}
	if (D_8013BD04_14ACB4 != 0) {
		arg1 *= 10;
	}
	if (arg1 == 0) {
		return 0;
	}
	savedTypeIndex = originalTypeIndex;
	if (originalTypeIndex == 1) {
		if (arg0->unk24 == 0x13) {
			return 0;
		}
		if ((arg0->unk24 != 1) && (arg0->unk24 != 0x1D)) {
			savedTypeByte = originalTypeIndex & 0xFF;
			scratch = func_800038E0_44E0();
			func_800E05B4_EF564(arg0->positionX, (s16)((scratch % 30) + arg0->positionY + 0x1E), arg0->positionZ, arg1);
			originalTypeIndex = savedTypeByte;
			scratch = arg0->typeIndex;
			flagsOrDivisor = arg0->flags;
		}
	}

	flagsOrDivisor |= ALIEN_FLAG_HIT_FLASH;
	arg0->flags = flagsOrDivisor;
	if (scratch == ALIEN_BLACK_ADAM) {
		D_80157E74 = (arg2 - arg0->facing) + 0x2000;
		scratch = arg0->typeIndex;
	}
	flagsOrDivisor = alienTypes[scratch].healthMeterSize;
	originalType = &alienTypes[originalTypeIndex];
	originalType = (&originalType)[0];
	if (!(originalType->flags & 0x4000) || (arg0->flags & ALIEN_FLAG_FALL)) {
		scratch = coss((u16)(arg2 - arg0->facing));
		knockbackScale = (s32)(arg1 << 0xF) / flagsOrDivisor;
		arg0->pitchOffset = (s16)((f64)arg0->pitchOffset + ((f64)knockbackScale * ((f64)(f32)scratch * (1.0 / 32768.0))));
		scratch = sins((u16)(arg2 - arg0->facing));
		arg0->rollOffset = (s16)((f64)arg0->rollOffset + ((f64)knockbackScale * ((f64)(f32)scratch * (1.0 / 32768.0))));
		if (arg0->pitchOffset >= 0x1001) {
			arg0->pitchOffset = 0x1000;
		}
		if (arg0->pitchOffset < -0x1000) {
			arg0->pitchOffset = -0x1000;
		}
		if (arg0->rollOffset >= 0x1001) {
			arg0->rollOffset = 0x1000;
		}
		if (arg0->rollOffset < -0x1000) {
			arg0->rollOffset = -0x1000;
		}
	}

	if (arg0->hitPoints > 0) {
		arg0->hitPoints = (s16)(arg0->hitPoints - arg1);
	} else {
		return 0;
	}
	if (arg0->hitPoints > 0) {
		if ((savedTypeIndex >= 2) && (arg0->flags & (ALIEN_FLAG_ACTIVATION_PENDING | ALIEN_FLAG_IN_ACTIVE_LIST)) && (arg0->hitCounter == 0)) {
			arg0->hitCounter = 8;
		}
		return 0;
	}

	// outside Comet, don't allow Black Adam's health below 10
	// on Comet, don't allow BAD (Black Adam Driving? the fight before Daisy rescue) health below 10
	if (((savedTypeIndex == 0x12) && (currentLevel != LEVEL_COMET)) || ((currentLevel == LEVEL_COMET) && (savedTypeIndex == 0x26))) {
		if (arg0->hitPoints < 0xA) {
			arg0->hitPoints = 0xA;
		}
		return 0;
	}

	if (!(arg0->flags & (ALIEN_FLAG_DESPAWNING | ALIEN_FLAG_DEAD))) {
		if (originalType->pointsOnDeath != 0) {
			if (gameInfoFlags & 0x80) {
				D_80052B2C->unk30 = D_80052B2C->unk30 + (originalType->pointsOnDeath >> 1);
				CreateAlienKilledScoreEffect(arg0->positionX, arg0->positionY, arg0->positionZ, (s16)(originalType->pointsOnDeath >> 1));
			} else {
				D_80052B2C->unk30 = D_80052B2C->unk30 + originalType->pointsOnDeath;
				CreateAlienKilledScoreEffect(arg0->positionX, arg0->positionY, arg0->positionZ, originalType->pointsOnDeath);
			}
		}
		if (savedTypeIndex == 1) {
			arg0->unk26 = 0;
		}
		if ((savedTypeIndex == 3) || (savedTypeIndex == 6) || (savedTypeIndex == 4)) {
			childIndex = arg0->parentIndex;
			if ((childIndex != 0xFF) && (alienInstances[childIndex].typeIndex == ALIEN_DRONE_KING)) {
				func_800AFF9C_BEF4C(childIndex, savedTypeIndex, 0x2BC - (currentLevel * 0x46));
			}
		}
		if (((savedTypeIndex | 0) == 0xD) || (savedTypeIndex == 0xE) || (savedTypeIndex == 4) || (savedTypeIndex == 0x16)) {
			arg0->direction = arg2;
		}
		if (((currentLevel == LEVEL_GREECE) && (savedTypeIndex == 9)) || ((currentLevel == LEVEL_JAVA) && (savedTypeIndex == 0x26))) {
			arg0->flags |= ALIEN_FLAG_UNKF;
		}
		if (((savedTypeIndex == 0xE) || ((savedTypeIndex | 0) == 0xD) || (savedTypeIndex == 4)) && ((s32)originalType->healthMeterSize < arg1)) {
			arg0->collisionFlags |= 0x20;
		}
		func_80088760_97710(arg0);
	}
	return 1;
}

// AI - Kills an alien, handling zombie-human revival and death side effects (score, drops, HCU release)
void func_80088760_97710(AlienInstance *alien) {
	u8 typeIndex;
	u8 waveIndex;
	s32 scratch;
	u16 randomSize;
	u16 randomZ;
	u16 randomX;

	if (alien->flags & (ALIEN_FLAG_DESPAWNING | ALIEN_FLAG_DEAD)) {
		return;
	}

	typeIndex = alien->typeIndex;
	alien->unk2C = 0x14;

	// if not human, HCU, or Mental HCU... waveIndex bookkeeping
	if ((typeIndex >= ALIEN_FIRST_COMBAT_TYPE) && (typeIndex != ALIEN_MENTAL_HCU)) {
		waveIndex = alien->waveIndex;

		if (waveIndex != 0xFF) {
			alienWaves[waveIndex].aliveAlienCount--;
			if ((alienWaves[waveIndex].aliveAlienCount == 0) && (D_80052ACA != GAME_PHASE_BOSS)) {
				SetWaveFailed(waveIndex);
			}
		}
	}

	// HCU
	if (typeIndex == ALIEN_HCU) {
		if (alien->flags & ALIEN_FLAG_UNKE) {
			if (alien->flags & ALIEN_FLAG_UNKF) {
				if (!(alienInstances[alien->parentIndex].flags & (ALIEN_FLAG_DESPAWNING | ALIEN_FLAG_DEAD)) && (alienInstances[alien->parentIndex].typeIndex == ALIEN_DRONE_KING)) {
					alien->hitPoints = 0xA;
					return;
				}
			}

			scratch = alien - alienInstances;
			if (scratch == D_80048184) {
				D_80052B34->flags &= 0xEFFF;
				alien->flags &= ~ALIEN_FLAG_IN_ACTIVE_LIST;
				if (CheckVehicleCollision(D_80052B34, 1) != 0) {
					D_80052B34->flags |= 0x1000;
					alien->hitPoints = 0xA;
					alien->flags |= ALIEN_FLAG_IN_ACTIVE_LIST;
					return;
				}

				alien->flags |= ALIEN_FLAG_IN_ACTIVE_LIST;
				D_80048184 = -1;
				D_80048180 = 0;
				scratch = func_800038E0_44E0();
				func_80102DDC_111D8C(D_80052B34, scratch, 0x3000, 20.0f);
			} else {
				if (alienInstances[alien->unk24].unk24 == 0x1D) {
					alienInstances[alien->unk24].unk24 = 1;
					alienInstances[alien->unk24].unk48 = 0x30;
				} else if (alienInstances[alien->unk24].unk24 == 4) {
					alienInstances[alien->unk24].unk24 = 0x14;
					alienInstances[alien->unk24].unk48 = 0xA0;
				} else {
					alienInstances[alien->unk24].unk24 = 0;
					alienInstances[alien->unk24].unk48 = 0x40;
				}

				if (!(alienInstances[alien->unk24].flags & ALIEN_FLAG_DEAD)) {
					alienInstances[alien->unk24].flags = alienInstances[alien->unk24].flags | (ALIEN_FLAG_FALL | ALIEN_FLAG_UNKF);
					alienInstances[alien->unk24].direction = func_800038E0_44E0();
					alienInstances[alien->unk24].speed = func_800038E0_44E0() >> 6;
					alienInstances[alien->unk24].velocityY = (func_800038E0_44E0() >> 8) + 0x200;
					alienInstances[alien->unk24].unk2C = 0x64;
				}
			}
		}
	}

	// if human is a zombie (case 1 when walking, case 0x1D when carried by HCU)
	if ((typeIndex == ALIEN_HUMAN) && ((alien->unk24 == 1) || (alien->unk24 == 0x1D)) && (func_8000726C_7E6C(0xB) == 0) && (func_8000726C_7E6C(0xC) == 0)) {
		alien->flags |= ALIEN_FLAG_UNKF;
		alien->hitPoints = 0xA; // restore hitpoints to 10
		alien->unk2C = (func_800038E0_44E0() % 0x28) + 0x3C; // random timer before stands up again

		//random blood spurts?
		if ((gameState & 3) == 3) {
			randomX = func_800038E0_44E0();
			randomZ = func_800038E0_44E0();
			randomSize = func_800038E0_44E0();
			scratch = func_800038E0_44E0();
			CreateSpurtEffect(
				alien->positionX,
				alien->positionY,
				alien->positionZ,
				(randomX % 0x32) - 0x19,
				0x50,
				(randomZ % 0x32) - 0x19,
				0x19,
				5,
				(randomSize % 8) + 0xC,
				(scratch % 0x23) + 0x69,
				0,
				0xFF,
				0,
				0xFF);
		}
		return;
	}

	// bookkeeping for Doodlebugs during Greece ambulance mission, maybe others
	if ((typeIndex == ALIEN_SPECIAL_EXPLOSION_SLOT) && (alien->flags & ALIEN_FLAG_UNKE)) {
		D_8004817C--;
		if (D_8004817C == 0) {
			func_8007643C_853EC(alien->missionSubjectId);
		}
	}

	// Siberia boss's tail stinger
	if ((typeIndex == ALIEN_SIBERIA_BEELZEBUB_TAIL) && (currentLevel == LEVEL_SIBERIA)) {
		alien->unk2C = 0x50;
	}

	if (!(alienTypes[typeIndex].flags & 0x8000)) {
		alien->speed = 0;
	}

	if (alien->collisionFlags & 0x20) {
		CreateColoredExplosionEffect(alien->positionX, alien->positionY, alien->positionZ, alienTypes[typeIndex].collisionRadius, 0);
		alien->unk2C = 1;
	} else {
		if (alienTypes[typeIndex].onDeath) {
			// This is what calls func_80089D04_98CB4 when blackadam is killed
			alienTypes[typeIndex].onDeath(alien - alienInstances);
		} else {
			func_80089EB4_98E64(alien - alienInstances, 0x28, 0, 2, 0);
		}
	}

	if ((alien->flags & ALIEN_FLAG_WALKER_SLOT) && (alien->flags & (ALIEN_FLAG_ACTIVATION_PENDING | ALIEN_FLAG_IN_ACTIVE_LIST))) {
		MoveWalker(alien->flags & 7, 0, alien->direction, alien->facing, 0);
	}

	alien->flags |= ALIEN_FLAG_DEAD;
	if ((alien->flags & ALIEN_FLAG_X) && (alienInstances[alien->parentIndex].typeIndex == ALIEN_PROCESSOR)) {
		func_800A4150_B3100(alien->parentIndex);
	}
}

void func_80088E10_97DC0(s16 arg0) {
	D_8014DD50[arg0].unk2 += 0x8000;
}

void func_80088E40_97DF0(u8 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s8 arg5, s8 arg6, s8 arg7)
{
	s32 xx;
	s16 sp3A;
	s32 sp34;
	s32 sp30;
	s32 sp2C;

	func_80128428_1373D8(&alienInstances[arg0], arg2, arg3, arg4, &sp34, &sp30, &sp2C);
	CreateColoredExplosionEffect(sp34, sp30, sp2C, 0x50, 0);
	xx = func_8008916C_9811C(arg0, arg1);
	sp3A = CreateExplosionChunk(sp34, sp30, sp2C, 0x40, -8, alienTypes[alienInstances[arg0].typeIndex].collisionRadius, xx, 1);
	func_800C80F0_D70A0((0x4000 - alienInstances[arg0].facing), 0, 0, sp3A);
	func_800C8184_D7134(arg5, arg6, arg7, sp3A);
	func_80088E10_97DC0(arg1);
}

s32 func_80088FFC_97FAC(s8 **arg0, s16 arg1, s16 arg2)
{
	s32 a3;
	s32 depth;

	a3 = 0;
	depth = 0;
	while (arg2 != -1) {
		do {
			if (**arg0 == (s8)G_MTX) {
				depth += 1;
			} else if (**arg0 == (s8)G_POPMTX) {
				depth -= 1;
			}
			*arg0 += 8;
		} while (depth != 1 || **arg0 != (s8)G_DL);
		if (arg2 == arg1) {
			a3 = *(s32 *)(*arg0 + 4);
		} else if (D_8014DD50[arg2].unkC != -1) {
			a3 = func_80088FFC_97FAC(arg0, arg1, D_8014DD50[arg2].unkC);
		}
		if (a3 != 0) {
			return a3;
		}
		arg2 = D_8014DD50[arg2].unkD;
	}
	do {
		if (**arg0 == (s8)G_MTX) {
			depth += 1;
		} else if (**arg0 == (s8)G_POPMTX) {
			depth -= 1;
		}
		*arg0 += 8;
	} while (depth != 0);
	return 0;
}

s32 func_8008916C_9811C(u8 arg0, s16 arg1) {
	s16 padX;
	s16 sp24;
	s32 sp20;
	padX = alienInstances[arg0].rootJointIndex;
	sp24 = D_8014DD50[padX].unkC;
	sp20 = alienTypes[alienInstances[arg0].typeIndex].modelDL;
	sp20 = func_80012000_12C00(sp20);
	return func_80088FFC_97FAC(&sp20, arg1, sp24);
}

void func_80089200_981B0(u8 arg0, u32 arg1, s32 arg2)
{
	u16 random[3];

	if (((D_80052A8C + arg0) % arg1) == (func_800038E0_44E0() % (s32)arg1)) {
		random[0] = func_800038E0_44E0();
		random[1] = func_800038E0_44E0();
		random[2] = func_800038E0_44E0();
		func_800DEA08_ED9B8(
			alienInstances[arg0].positionX + (random[0] % arg2) - (arg2 / 2),
			alienInstances[arg0].positionY + (random[1] >> 10),
			alienInstances[arg0].positionZ + (random[2] % arg2) - (arg2 / 2),
			(func_800038E0_44E0() + 0x12C) >> 11,
			8, 8, 0x32, 0xC8, 0x64, 0x64, 0x64);
	}
}

void func_800893C8_98378(u8 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6, s32 arg7, s32 arg8) {
	s16 temp;
	Unk8014DD50 sp24;

	sp24 = D_8013C2D0_14B280;

	if (D_8014DD50[arg1].unkE == 0) {
		temp = (s16)(func_800038E0_44E0() % (arg3 - arg2) + arg2);
		if (arg4 < D_8014E4D0[arg1].unk6) {
			temp = -temp;
		}
		sp24.unk6 = temp + arg4;
		sp24.unkA = func_800038E0_44E0() % arg6 + arg5;
		sp24.unkE = arg7;
		if (arg7 != arg8) {
			sp24.unkE += func_800038E0_44E0() % (arg8 - arg7);
		}
		func_80081C84_90C34((u8)arg1, &sp24);
	}
	func_80081E5C_90E0C(arg1);
}

// human on-death function
// US func_80089574_98524 (src: GUESS, high)
// EU func_800895A4_99084
void OnDeathHandlerHuman(u8 arg0) {
	u16 random[3];
	s32 temp_v0;
	s32 temp_v0_2;
	s8 temp_v1;
	AlienInstance *s0;

	s0 = &alienInstances[arg0];
	temp_v0_2 = s0->flags;
	if (!(temp_v0_2 & 0x100000)) {
		if (temp_v0_2 & 0x600) {
			temp_v0 = s0->unk24;
			if ((temp_v0 == 1) || (temp_v0 == 0x1D)) {
				if (gameState & 3) {
					random[0] = func_800038E0_44E0();
					random[1] = func_800038E0_44E0();
					random[2] = func_800038E0_44E0();
					temp_v0_2 = func_800038E0_44E0();
					CreateSpurtEffect(s0->positionX, s0->positionY, s0->positionZ,
						(s8)((random[0] % 50) - 0x19),
						0x50,
						((random[1] % 50) - 0x19),
						0x19,
						5,
						(random[2] % 8) + 0xC,
						(temp_v0_2 % 0x23) + 0x69,
						0,
						0xFF,
						0,
						0xFF);
				}
				func_80137468_146418(arg0, 0x194);
				temp_v0_2 = s0->flags;
			} else {
				if ((gameState & 3) == 3) {
					func_800E05B4_EF564(s0->positionX, s0->positionY, s0->positionZ, 0xC8);
					temp_v0 = s0->unk24;
				}
				if ((temp_v0 == 0x14) || (temp_v0 == 0xB) || (temp_v0 == 0xC) || (temp_v0 == 4)) {
					func_80137468_146418(arg0, 0x274);
				} else {
					func_80137468_146418(arg0, 0x263);
				}
				temp_v0_2 = s0->flags;
			}
		}
		if (temp_v0_2 & 0x80) {
			D_8015EA24--;
		}
		temp_v1 = s0->unk3D;
		if (temp_v1 != -1) {
			D_80146688_155638[currentLevel - 1][temp_v1].unk0C++;
		} else {
			D_8015EA1C++;
		}
		if (D_80052ACA != GAME_PHASE_BOSS) {
			temp_v0 = s0->unk24;
			if ((temp_v0 != 1) && (temp_v0 != 0x1D)) {
				if ((temp_v0 == 0x14) || (temp_v0 == 0xB) || (temp_v0 == 0xC) || (temp_v0 == 4)) {
					D_8004816C--;
				}
				AddToHumanKilledCount(1);
			}
		}
		temp_v0 = s0->unk24;
		if ((temp_v0 == 0xF) || (temp_v0 == 0x10)) {
			D_8014D180--;
		}
		s0->unk2C = 0xFA0;
	} else if ((s0->unk2C == 1) && (temp_v0_2 & 0x600)) {
		temp_v0 = s0->unk24;
		if (((temp_v0 == 1) || (temp_v0 == 0x1D)) && (gameState & 3)) {
				random[0] = func_800038E0_44E0();
				random[1] = func_800038E0_44E0();
				random[2] = func_800038E0_44E0();
					temp_v0_2 = func_800038E0_44E0();
				CreateSpurtEffect(s0->positionX, s0->positionY, s0->positionZ,
					(s8)((random[0] % 50) - 0x19),
					0x50,
					((random[1] % 50) - 0x19),
					0x19,
					5,
					(random[2] % 8) + 0xC,
					(temp_v0_2 % 0x23) + 0x69,
					0,
					0xFF,
					0,
					0xFF);
		} else if ((gameState & 3) == 3) {
			func_800E05B4_EF564(s0->positionX, s0->positionY, s0->positionZ, 0xC8);
		}
	}
}

// HCU on-death function all levels
void func_80089A2C_989DC(u8 arg0) {
	s32 pad0;
	s32 pad1;
	u8 temp_a0;
	u16 sp4C;
	u16 sp4A;
	u16 sp48;
	s32 temp_v0;
	AlienInstance *s0;

	s0 = &alienInstances[arg0];
	temp_v0 = s0->flags;
	if (!(temp_v0 & 0x100000)) {
		if ((temp_v0 & 0x600) && (gameState & 3)) {
			s32 temp_t1;

			sp48 = func_800038E0_44E0();
			sp4A = func_800038E0_44E0();
			sp4C = func_800038E0_44E0();
			temp_v0 = func_800038E0_44E0();
			temp_t1 = sp4C;

			CreateSpurtEffect(s0->positionX, s0->positionY, s0->positionZ,
				(s8)((sp48 % 50) - 0x19),
				0x50,
				((sp4A % 50) - 0x19),
				0x19,
				5,
				((temp_t1 % 8) + 0xC),
				((temp_v0 % 0x23) + 0x69),
				0,
				0xFF,
				0,
				0xFF);
		}

		temp_a0 = s0->parentIndex;
		s0->unk2C = 0;
		if (temp_a0 != 0xFF) {
			AlienInstance *temp_v0_2;
			AlienInstance *temp_v1;

			temp_v0_2 = &alienInstances[temp_a0];
			temp_v0_2->unk26 += 1;
			if (!(temp_v0_2->flags & (ALIEN_FLAG_DESPAWNING | ALIEN_FLAG_DEAD | ALIEN_FLAG_UNKG)) && (D_8004DCBC == 0)) {
				temp_v0_2->unk2C = 0x96;
			}

			temp_v1 = &alienInstances[temp_v0_2->parentIndex];
			temp_v1->hitPoints -= 1;
			if (temp_v1->hitPoints == 0) {
				temp_v1->flags |= ALIEN_FLAG_UNKF;
				func_80087AAC_96A5C(temp_a0);
			}
		}
	}
}

// Mental HCU on-death function - unused enemy type 0x20 in Greece, Java, America
// if Mental HCU's unk47 bit is set to 8, damage is dealt to player vehicle (not just Adam) 
// possible Mental HCU was meant to attack/attach to player like a bomb, or could have picked up and carried vehicles?
void func_80089C40_98BF0(u8 arg0) {
	if (!(alienInstances[arg0].flags & ALIEN_FLAG_DEAD)) {
		if (alienInstances[arg0].collisionFlags & 8) {
			func_80124118_1330C8(D_80052B34, weaponTable[66 + alienInstances[arg0].unk26].baseDamage);
		}
		CreateColoredExplosionEffect(alienInstances[arg0].positionX, alienInstances[arg0].positionY, alienInstances[arg0].positionZ, 0x28, 0);
		// Mod (Superhero): when shot (not when it hits the player), a large or medium Mental HCU splits into two of the next
		// size down (large -> medium -> wee), using the original but uncalled split function.
		if ((gameInfoFlags & D_80052ACD_FLAG_SUPERHERO_MODE) && !(alienInstances[arg0].collisionFlags & 8) && (alienInstances[arg0].unk26 < 2)) {
			func_8008FD0C_9ECBC(arg0);
		}
		// Mod (Superhero): one launched by a Drone King in place of an HCU gives that HCU back when it dies, like the HCU
		// death handler (func_80089A2C_989DC), so the Drone King can launch again.
		if ((gameInfoFlags & D_80052ACD_FLAG_SUPERHERO_MODE) && (alienInstances[arg0].parentIndex != 0xFF)
			&& (alienInstances[alienInstances[arg0].parentIndex].typeIndex == ALIEN_DRONE_KING)) {
			AlienInstance *droneKing = &alienInstances[alienInstances[arg0].parentIndex];
			AlienInstance *droneKingTracker;

			droneKing->unk26 += 1;
			if (!(droneKing->flags & (ALIEN_FLAG_DESPAWNING | ALIEN_FLAG_DEAD | ALIEN_FLAG_UNKG)) && (D_8004DCBC == 0)) {
				droneKing->unk2C = 0x96;
			}
			droneKingTracker = &alienInstances[droneKing->parentIndex];
			droneKingTracker->hitPoints -= 1;
			if (droneKingTracker->hitPoints == 0) {
				droneKingTracker->flags |= ALIEN_FLAG_UNKF;
				func_80087AAC_96A5C(alienInstances[arg0].parentIndex);
			}
		}
		alienInstances[arg0].unk2C = 1;
	} else {
		func_800E0AE0_EFA90(alienInstances[arg0].positionX, alienInstances[arg0].positionY, alienInstances[arg0].positionZ, 0);
	}
}

// Black Adam on-death function
void func_80089D04_98CB4(u8 arg0)
{
	AlienInstance *s0 = &alienInstances[arg0];
	int new_var;
	func_800EF650_FE600(&alienInstances[arg0]);
	if (!(alienInstances[arg0].flags & ALIEN_FLAG_DEAD))
	{
		if (currentLevel != LEVEL_COMET) // if not on comet..
		{
			alienInstances[arg0].unk2C = 1; // ... death timer 1, return, no endgame/level win triggered
			return;
		}

		// else on comet - scripted endgame seqeuence
		alienInstances[arg0].unk2C = 0x7D00; // set death timer 32000 - unnecessarily high, would last over 20 minutes if not for credits etc
		s0->unk24 = 7;						 // change his behavior case- falls to his knees
		if ((alienInstances[arg0].unk26 == 0) && (gameState & 3))
		{
			CreateSpurtEffect(alienInstances[arg0].positionX, alienInstances[arg0].positionY + 0x28, alienInstances[arg0].positionZ, 0, 0x7F, 0, 0x32, 3, 0x14, 0xFF, 0, 0xFF, 0, 0xFF);
		}
		func_80137468_146418(arg0, 0x26C);
		func_800B034C_BF2FC(); // end of level callback scheduled- eventually leads to credits etc
		return;
	}
	if (alienInstances[arg0].unk2C == 0x7CCE) // at death timer 31950 - about 2.5 seconds later
	{
		func_800BDDB4_CCD64(); // leads to visual effects - lightning, explosions, rings on ground
	}
	if ((!(D_80052A8C & 7)) && (gameState & 3))
	{
		new_var = 8;
		CreateSpurtEffect(alienInstances[arg0].positionX, alienInstances[arg0].positionY, alienInstances[arg0].positionZ, 0, 0x7F, 0, 5, 6, new_var, 0xFF, 0, 0xFF, 0, 0xFF);
	}
}

// generic on-death state/transition helper? called for multiple enemy types
void func_80089EB4_98E64(u8 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4)
{
	u8 new_var;
	new_var = alienInstances[arg0].typeIndex;
	if (!(alienInstances[arg0].flags & ALIEN_FLAG_DEAD))
	{
		if (alienInstances[arg0].flags & (ALIEN_FLAG_ACTIVATION_PENDING | ALIEN_FLAG_IN_ACTIVE_LIST))
		{
			CreateColoredExplosionEffect(alienInstances[arg0].positionX, alienInstances[arg0].positionY, alienInstances[arg0].positionZ, (u16) alienTypes[new_var].collisionRadius, arg2);
		}
		alienInstances[arg0].unk2C = arg1;
		return;
	}
	if ((alienInstances[arg0].unk2C == 1) && (alienInstances[arg0].flags & (ALIEN_FLAG_ACTIVATION_PENDING | ALIEN_FLAG_IN_ACTIVE_LIST)))
	{
		CreateColoredExplosionEffect(alienInstances[arg0].positionX, alienInstances[arg0].positionY, alienInstances[arg0].positionZ, (u16) alienTypes[new_var].collisionRadius, arg3);
	}
}

// "Drone" (ant) on-death function - reused in Greece, Java, Siberia
void func_80089FAC_98F5C(u8 arg0)
{
	u8 typeIndex;
	typeIndex = alienInstances[arg0].typeIndex;
	if (!(alienInstances[arg0].flags & ALIEN_FLAG_DEAD))
	{
		func_80137468_146418(arg0, 0xD);
		if (alienInstances[arg0].flags & (ALIEN_FLAG_ACTIVATION_PENDING | ALIEN_FLAG_IN_ACTIVE_LIST))
		{
			CreateColoredExplosionEffect(alienInstances[arg0].positionX, alienInstances[arg0].positionY, alienInstances[arg0].positionZ, (u16)(alienTypes[typeIndex].collisionRadius * 2), 0);
			if (!(alienInstances[arg0].flags & ALIEN_FLAG_UNKD))
			{
				alienInstances[arg0].targetIndex = StartFireEffect(alienInstances[arg0].positionX, alienInstances[arg0].positionY + 0x1E, alienInstances[arg0].positionZ, (u16)(((f64)alienTypes[typeIndex].collisionRadius) * 1.5), 0x3C, 0xF0, 0x78, 0);
			}
			alienInstances[arg0].unk2C = 0x3C;
			alienInstances[arg0].desiredDirection = alienInstances[arg0].direction + 0x8000;
			alienInstances[arg0].direction = alienInstances[arg0].facing;
			alienInstances[arg0].speed = -0x100;
			alienInstances[arg0].flags &= ~ALIEN_FLAG_AWAY;
		}
	}
	else
	{
		if (alienInstances[arg0].unk2C >= 0x1F)
		{
			func_800808F0_8F8A0(arg0, &alienInstances[arg0].direction);
		}
		else if (alienInstances[arg0].unk2C == 0x1E)
		{
			alienInstances[arg0].speed = -0x20;
		}
		else
		{
			alienInstances[arg0].direction -= 0x5FA;
			alienInstances[arg0].facing = alienInstances[arg0].direction;
			func_80087C74_96C24(arg0);
			if (alienInstances[arg0].unk2C == 1)
			{
				alienInstances[arg0].targetIndex = -1;
				if (alienInstances[arg0].flags & (ALIEN_FLAG_ACTIVATION_PENDING | ALIEN_FLAG_IN_ACTIVE_LIST))
				{
					CreateColoredExplosionEffect(alienInstances[arg0].positionX, alienInstances[arg0].positionY, alienInstances[arg0].positionZ, (u16)alienTypes[typeIndex].collisionRadius, 2);
				}
			}
		}
	}
	if ((alienInstances[arg0].unk2C == 1) && (gameState & 3))
	{
		CreateSpurtEffect(alienInstances[arg0].positionX, alienInstances[arg0].positionY, alienInstances[arg0].positionZ, 0, 1, 0, 0x50, 4, 0x14, 0x80, D_8013E3C0_14D370[currentLevel - 1].r, D_8013E3C0_14D370[currentLevel - 1].g, D_8013E3C0_14D370[currentLevel - 1].b, 0xFF);
	}
	if (alienInstances[arg0].targetIndex != (-3))
	{
		MoveFireEffect(alienInstances[arg0].positionX, alienInstances[arg0].positionY + 0x1E, alienInstances[arg0].positionZ, alienInstances[arg0].targetIndex);
	}
	func_80137468_146418(arg0, 0x1F);
	func_80080510_8F4C0(arg0);
}

void func_8008A32C_992DC(u8 arg0) {
	AlienInstance *alien;
	if (alienInstances[arg0].flags & (ALIEN_FLAG_ACTIVATION_PENDING | ALIEN_FLAG_IN_ACTIVE_LIST)) {
		func_80137468_146418(arg0, 0x10);
		alienInstances[arg0].unk2C = 0x50;
		alien = &alienInstances[alienInstances[arg0].parentIndex];
		if (alien->stage != 0xFF) {
			RemoveAlien(alien->stage);
		}
		if (*(u8*)&alien->unk1E != 0xFF) {
			RemoveAlien(*(u8*)&alien->unk1E);
		}
		alien->flags |= ALIEN_FLAG_UNKF;
	}
}

// Harvester/"Drone King" on-death functions levels 1-4
void func_8008A3EC_9939C(u8 arg0) {
	s32 i;
	s32 sp84;
	s32 sp80;
	s32 sp7C;
	s16 effectId;
	s16 pad74;
	s16 typeEntry;
	s16 pitch;
	s16 pad6C;
	void *scratch = &D_502D390;
	f32 tempF;
	u16 pad62;
	u16 randC;
	u16 randB;
	u16 randA;

	pitch = alienInstances[arg0].rootJointIndex;
	typeEntry = D_8014DD50[pitch].unkC;

	if (!(alienInstances[arg0].flags & ALIEN_FLAG_DEAD)) {
		func_8008A32C_992DC(arg0);
		if (alienInstances[arg0].flags & (ALIEN_FLAG_ACTIVATION_PENDING | ALIEN_FLAG_IN_ACTIVE_LIST)) {
			randC = func_800038E0_44E0();
			i = func_800038E0_44E0();
			func_800F32EC_10229C(alienInstances[arg0].flags & 7, (1 << (i % 3)) | (1 << ((randC % 3) + 3)));
		}

		pitch = alienInstances[arg0].facing;
		pitch += 0x4000;
		tempF = (f32)((f64)(f32)sins(pitch) * (1.0 / 32768.0) * 5.0);
		pitch = coss(pitch);
		func_80088E40_97DF0(
			arg0,
			typeEntry,
			D_8014DD50[typeEntry].unk0,
			D_8014DD50[typeEntry].unk2,
			D_8014DD50[typeEntry].unk4,
			(s32)tempF,
			5,
			(s32)(f32)(((f64)(f32)pitch * (1.0 / 32768.0)) * -5.0));
		func_80128428_1373D8(&alienInstances[arg0], D_8014DD50[typeEntry].unk0, D_8014DD50[typeEntry].unk2 - 0x8000, D_8014DD50[typeEntry].unk4, &sp84, &sp80, &sp7C);
		func_800E093C_EF8EC((s16)sp84, (s16)sp80, (s16)sp7C, 0);
		return;
	}

	func_80137468_146418(arg0, 0x12);
	if ((alienInstances[arg0].unk2C % 6) == 0) {
		if (gameState & 3) {
			func_80128428_1373D8(&alienInstances[arg0], D_8014DD50[typeEntry].unk0, D_8014DD50[typeEntry].unk2 - 0x8000, D_8014DD50[typeEntry].unk4, &sp84, &sp80, &sp7C);
			tempF = (f32)((f64)(f32)sins(alienInstances[arg0].facing + 0x4000) * (1.0 / 32768.0));
			pitch = coss(alienInstances[arg0].facing + 0x4000);
			CreateSpurtEffect(
				(s16)sp84,
				(s16)sp80,
				(s16)sp7C,
				(s8)(s32)(tempF * 127.0f),
				0,
				(s8)(s32)((f32)-((f64)(f32)pitch * (1.0 / 32768.0)) * 127.0f),
				0x28,
				0xA,
				0x14,
				0x32,
				D_8013E3C0_14D370[currentLevel - 1].r,
				D_8013E3C0_14D370[currentLevel - 1].g,
				D_8013E3C0_14D370[currentLevel - 1].b,
				0xFF);
		}

		randA = func_800038E0_44E0();
		randB = func_800038E0_44E0();
		randC = func_800038E0_44E0();
		i = func_800038E0_44E0();
		scratch = &alienInstances[arg0];
		func_800DEA08_ED9B8(
			(s16)(((randA >> 8) + ((AlienInstance *)scratch)->positionX) - 0x80),
			(s16)((randB >> 10) + ((AlienInstance *)scratch)->positionY),
			(s16)(((randC >> 8) + ((AlienInstance *)scratch)->positionZ) - 0x80),
			(s16)((i + 0xFA) >> 9),
			8,
			6,
			0x28,
			0xC8,
			D_8013E3C0_14D370[currentLevel - 1].r,
			D_8013E3C0_14D370[currentLevel - 1].g,
			D_8013E3C0_14D370[currentLevel - 1].b);
		scratch = &D_502D390;
	}

	if (alienInstances[arg0].pitch < 0xFA0) {
		alienInstances[arg0].pitch += 0x64;
		if (alienInstances[arg0].unk2C >= 0x1F) {
			alienInstances[arg0].positionY--;
		}
	}
	// explode humans in random directions based on how many harvester has eaten (unk24 value), with no apparent cap on number to spawn
	// but in practice the chunk effect pool has a limited size, and seems a max of 12ish humans can be rendered at once for this
	if ((alienInstances[arg0].unk2C == 0x10) && (alienInstances[arg0].flags & (ALIEN_FLAG_ACTIVATION_PENDING | ALIEN_FLAG_IN_ACTIVE_LIST))) {
		effectId = CreateColoredExplosionEffect(alienInstances[arg0].positionX, alienInstances[arg0].positionY, alienInstances[arg0].positionZ, (u16)(alienTypes[alienInstances[arg0].typeIndex].collisionRadius / 2), 0);
		for (i = 0; i < alienInstances[arg0].unk24; i++) {
			CreateExplosionChunk(
				alienInstances[arg0].positionX,
				alienInstances[arg0].positionY,
				alienInstances[arg0].positionZ,
				0x10,
				effectId,
				(u32)((f64)alienTypes[alienInstances[arg0].typeIndex].collisionRadius * 1.5),
				(s32)scratch,
				1);
		}
	} else if (alienInstances[arg0].unk2C == 1) {
		if (alienInstances[arg0].flags & (ALIEN_FLAG_ACTIVATION_PENDING | ALIEN_FLAG_IN_ACTIVE_LIST)) {
			CreateColoredExplosionEffect(alienInstances[arg0].positionX, alienInstances[arg0].positionY, alienInstances[arg0].positionZ, (u16)alienTypes[alienInstances[arg0].typeIndex].collisionRadius, 6);
			if (alienInstances[arg0].flags & ALIEN_FLAG_WALKER_SLOT) {
				func_800F3038_101FE8(alienInstances[arg0].flags & 7);
				alienInstances[arg0].flags &= ~ALIEN_FLAG_WALKER_SLOT;
			}
		}
	}
}

s32 func_8008AAFC_99AAC(u8 arg0, s32 arg1, s32 arg2) {
	AlienInstance *alien = &alienInstances[arg0];

	if (ModAlienBaseType(alien->typeIndex) == ALIEN_SPECIAL_EXPLOSION_SLOT) { // Mod: DoodleBug-based types too
		arg2 = 0;
	}
	if ((!(alien->flags & ALIEN_FLAG_FALL) || (alien->collisionFlags & 1) || (alien->positionY < waterLevel)) && alien->unk2C >= 2) {
		if (alien->flags & (ALIEN_FLAG_ACTIVATION_PENDING | ALIEN_FLAG_IN_ACTIVE_LIST)) {
			if (alien->positionY < waterLevel) {
				func_800DF038_EDFE8(alien->positionX, alien->positionY, alien->positionZ, (u16)(arg1 * 3), arg2, (s32) &D_8013C16C_14B11C);
				func_800DEF2C_EDEDC(alien->positionX, alien->positionY, alien->positionZ, 0xFF, 2);
			} else if (ModAlienBaseType(alien->typeIndex) == ALIEN_SPECIAL_EXPLOSION_SLOT) {
				func_800DFA34_EE9E4(alien->positionX, alien->positionY, alien->positionZ, (u16) arg1, arg2);
			} else {
				CreateColoredExplosionEffect(alien->positionX, alien->positionY, alien->positionZ, (u16) arg1, arg2);
			}
			alien->unk2C = 1;
		}
		return 1;
	}
	return 0;
}

void func_8008AC5C_99C0C(u8 arg0)
{
	s32 sp84;
	s32 sp80;
	s32 sp7C;
	s16 var_s5;
	s16 var_s6;
	s16 effect;
	s8 var_s3;
	s32 temp_s1;
	s32 sign;
	s32 sp68;
	s32 var_s2;

	if (alienInstances[arg0].flags & (ALIEN_FLAG_ACTIVATION_PENDING | ALIEN_FLAG_IN_ACTIVE_LIST))
	{
		func_80137468_146418(arg0, 0xF);
		var_s3 = D_8014DD50[alienInstances[arg0].rootJointIndex].unkC;
		sp68 = 0xF;
		var_s5 = (s16) ((s32) ((((f64) ((f32) coss(alienInstances[arg0].facing))) * (1.0 / 32768.0)) * 6.0));
		var_s6 = (s16) ((s32) ((((f64) ((f32) sins(alienInstances[arg0].facing))) * (1.0 / 32768.0)) * 6.0));

		var_s2 = 0;
		sign = -1;
		do {
			temp_s1 = func_8008916C_9811C(arg0, (s16) var_s3);
			func_80128428_1373D8(&alienInstances[arg0], D_8014DD50[var_s3].unk0, D_8014DD50[var_s3].unk2, D_8014DD50[var_s3].unk4, &sp84, &sp80, &sp7C);
			effect = CreateExplosionChunk((s16) sp84, (s16) sp80, (s16) sp7C, 0x40, -8, 2, temp_s1, 1);
			func_800C80F0_D70A0((u16)(0x4000 - alienInstances[arg0].facing), 0, 0, effect);
			sp68 *= (u32)sign;
			func_800C820C_D71BC(sp68, 0, 0, effect);
			func_800C8184_D7134((s8) (var_s6 * -1), 1, (s8) var_s5, effect);
			func_80088E10_97DC0((s16) var_s3);
			var_s3 = D_8014DD50[var_s3].unkD;
			if (var_s3 == sign) {
				break;
			}
			if (var_s2 == 1) {
				var_s5 = (s16)(var_s5 * (u32)sign);
				var_s6 = (s16)(var_s6 * (u32)sign);
			}
			var_s2++;
		} while (var_s2 != 2);
		alienInstances[arg0].unk2C = 0x5A;
		alienInstances[arg0].speed = 0;
		alienInstances[arg0].velocityY = 0;
	}
}

// Scout (flying mosquito bug type 0x03, also 0x0D and 0x22 in Siberia) on-death func
// US func_8008AF58_99F08
void OnDeathHandlerScout(u8 arg0)
{
	s32 inst;
	if (!(alienInstances[arg0].flags & ALIEN_FLAG_DEAD))
	{
		func_8008AC5C_99C0C(arg0);
		return;
	}
	if (alienInstances[arg0].unk2C == 0x50 ||
		(!(alienInstances[arg0].flags & ALIEN_FLAG_FALL) && (alienInstances[arg0].collisionFlags & 1)))
	{
		alienInstances[arg0].flags |= ALIEN_FLAG_FALL;
	}
	if ((alienInstances[arg0].flags & ALIEN_FLAG_FALL) || (alienInstances[arg0].unk2C < 0x50))
	{
		func_8008AAFC_99AAC(arg0, alienTypes[alienInstances[arg0].typeIndex].collisionRadius, 2);
	}
}

void func_8008B02C_99FDC(u8 arg0)
{
  if (alienInstances[arg0].flags & (ALIEN_FLAG_ACTIVATION_PENDING | ALIEN_FLAG_IN_ACTIVE_LIST))
  {
	if (!(alienInstances[arg0].flags & ALIEN_FLAG_DEAD))
	{
	  if (alienInstances[arg0].flags & (ALIEN_FLAG_ACTIVATION_PENDING | ALIEN_FLAG_IN_ACTIVE_LIST))
	  {
		CreateColoredExplosionEffect(alienInstances[arg0].positionX, alienInstances[arg0].positionY, alienInstances[arg0].positionZ, (u16) alienTypes[alienInstances[arg0].typeIndex].collisionRadius, 0);
	  }
	  alienInstances[arg0].unk2C = 0x7FFF;
	  alienInstances[arg0].flags |= ALIEN_FLAG_FALL;
	}
	func_8008AAFC_99AAC(arg0, alienTypes[alienInstances[arg0].typeIndex].collisionRadius, 3);
  }
}

// on-death function called directly by Doodlebugs in Greece and Java
// also called as a helper thru Siberia Doodlebug's on-death function
void func_8008B108_9A0B8(u8 arg0) {
	AlienInstance *inst = &alienInstances[arg0];
	s32 unk25 = inst->parentIndex;
	if (!(inst->flags & ALIEN_FLAG_DEAD)) {
		if (unk25 != 0xFF) {
			if (alienInstances[unk25].typeIndex == ALIEN_TYPE_PROCESSOR) {
				alienInstances[unk25].unk24--;
			}
		}
	}
	func_8008B02C_99FDC(arg0);
}

// Goliath/"Spyder" on-death function
void func_8008B190_9A140(u8 arg0) {
	s32 pad0;
	s16 xPos;
	s16 zPos;
	s32 angle;
	s32 forwardAngle;
	Unk8014DD50 *route;
	s16 typeIndex;
	u16 random[4];

	typeIndex = alienInstances[arg0].typeIndex;

	if (alienInstances[arg0].flags & (ALIEN_FLAG_ACTIVATION_PENDING | ALIEN_FLAG_IN_ACTIVE_LIST)) {
		func_80089EB4_98E64(arg0, 0x3C, 0, 0, 3);

		if (!(alienInstances[arg0].flags & ALIEN_FLAG_DEAD)) {
			func_80137468_146418(arg0, 0xE);
			alienInstances[arg0].velocityY = 0x300;
			alienInstances[arg0].flags |= ALIEN_FLAG_FALL;
			alienInstances[arg0].flags &= ~ALIEN_FLAG_WALKER_SLOT;

			angle = alienInstances[arg0].facing;
			xPos = alienInstances[arg0].positionX;
			zPos = alienInstances[arg0].positionZ;

			random[3] = coss(angle);
			forwardAngle = sins(angle);
			forwardAngle = GetTerrainHeightFixed(
				(s16) ((((f32)(s16) random[3] * (1.0 / 32768.0)) * 25.0) + xPos),
				(s16) ((((f32) forwardAngle * (1.0 / 32768.0)) * 25.0) + zPos)) >> 8;

			random[3] = coss(angle);
			angle = sins(angle);
			angle = GetTerrainHeightFixed(
				(s16) (xPos - (((f32)(s16) random[3] * (1.0 / 32768.0)) * 25.0)),
				(s16) (zPos - (((f32) angle * (1.0 / 32768.0)) * 25.0))) >> 8;
			alienInstances[arg0].targetIndex = Atan2s(50.0f, (f32)(forwardAngle - angle));

			alienInstances[arg0].speed = 0x280;
			func_800F34AC_10245C(alienInstances[arg0].flags & 7);
			alienInstances[arg0].unk3C = func_800C2274_D1224(alienInstances[arg0].positionX, alienInstances[arg0].positionY + 0x64, alienInstances[arg0].positionZ, 2);
			CreateColoredExplosionEffect(alienInstances[arg0].positionX, alienInstances[arg0].positionY, alienInstances[arg0].positionZ, (u16) alienTypes[typeIndex].collisionRadius, 0);
		} else if (alienInstances[arg0].flags & ALIEN_FLAG_FALL) {
			CreateSmokePuffEffect(alienInstances[arg0].positionX, alienInstances[arg0].positionY, alienInstances[arg0].positionZ, alienInstances[arg0].unk3C, 2);

			if (alienInstances[arg0].flags & (ALIEN_FLAG_ACTIVATION_PENDING | ALIEN_FLAG_IN_ACTIVE_LIST)) {
				forwardAngle = alienInstances[arg0].rootJointIndex;
				route = &D_8014DD50[forwardAngle];
				route->unk2 += 2;
				if (alienInstances[arg0].unk2C >= 0x30) {
					route->unkAUnsigned -= (alienInstances[arg0].targetIndex + 0x8000) / 12;
				}
			}

			if ((alienInstances[arg0].collisionFlags & 1) && (alienInstances[arg0].unk2C >= 2)) {
				alienInstances[arg0].unk2C = 1;
			}
		} else {
			forwardAngle = GetTerrainHeightFixed(alienInstances[arg0].positionX, alienInstances[arg0].positionZ) >> 8;
			if ((forwardAngle < alienInstances[arg0].positionY) && (alienInstances[arg0].unk2C >= 2)) {
				alienInstances[arg0].unk2C = 1;
			} else {
				if (alienInstances[arg0].unk26 == 0) {
					if (gameState & 3) {
						CreateSpurtEffect(alienInstances[arg0].positionX, alienInstances[arg0].positionY, alienInstances[arg0].positionZ,
							0, 1, 0, 0x3C, 8, 0x14, 0x80,
							D_8013E3C0_14D370[currentLevel - 1].r, D_8013E3C0_14D370[currentLevel - 1].g, D_8013E3C0_14D370[currentLevel - 1].b, 0xFF);
					}
					alienInstances[arg0].unk26 = 1;
				}

				if ((alienInstances[arg0].unk2C % 5) == 0) {
					random[1] = func_800038E0_44E0();
					random[2] = func_800038E0_44E0();
					random[3] = func_800038E0_44E0();
				angle = func_800038E0_44E0();
					func_800DFA34_EE9E4(
						(s16) ((alienInstances[arg0].positionX + (random[1] % 100)) - 0x32),
						(s16) (alienInstances[arg0].positionY + (random[2] % 40)),
						(s16) ((alienInstances[arg0].positionZ + ((s32)random[3] % 100)) - 0x32),
						(u16) ((angle % 20) + 0x14),
						0);
				}

				if ((alienInstances[arg0].unk2C % 10) == 0) {
					func_800DEA08_ED9B8(alienInstances[arg0].positionX, alienInstances[arg0].positionY, alienInstances[arg0].positionZ, 0x50, 6, 6, 0x32, 0xC8, 0x28, 0x28, 0x28);
				}
			}
		}

		if (alienInstances[arg0].unk2C >= 2) {
			ForceWalker(alienInstances[arg0].flags & 7, alienInstances[arg0].positionX, alienInstances[arg0].positionZ);
		}

		if (alienInstances[arg0].unk2C == 1) {
			func_800F3038_101FE8(alienInstances[arg0].flags & 7);
			alienInstances[arg0].flags &= ~ALIEN_FLAG_WALKER_SLOT;
			CreateColoredExplosionEffect(alienInstances[arg0].positionX, alienInstances[arg0].positionY, alienInstances[arg0].positionZ, (u16) ((f64) alienTypes[typeIndex].collisionRadius * 1.5), 0);
		}
	}
}

// called only thru Processor on-death function
// US func_8008B870_9A820 (src: GUESS, medium)
// EU func_8008B8A0_9B380
void StartProcessorDeath(u8 arg0) {
	AlienInstance *inst;
	s32 unk20;
	s32 idx;
	inst = &alienInstances[arg0];
	inst->unk2C = 0xC8;
	inst->waitCounter = 0x32;
	inst->animCounter = 0;
	inst->flags |= ALIEN_FLAG_UNKD;
	inst->flags &= ~(ALIEN_FLAG_UNKG | ALIEN_FLAG_UNKE);
	idx = arg0;
	func_80137468_146418(idx, 0x11);
}

// Processor on-death function - does not explicitly win stage, open shield portal, or kill current stage enemies
// US func_8008B8E4_9A894 (src: GUESS, high)
// EU func_8008B914_9B3F4
void OnDeathHandlerProcessor(u8 arg0)
{
	s32 pad[2];
	s16 nodes[2];
	s32 pad2[2];
	s32 effectType;
	s32 delay;
	Unk8014DD50 *route;
	s16 new_var;
	s16 waitCounter;
	s32 flags;
	s32 timer;

	AlienInstance *inst;
	u16 rand[3];
	route = &D_8014DD50[new_var];
	if (!(alienInstances[arg0].flags & ALIEN_FLAG_DEAD))
	{
		StartProcessorDeath(arg0);
		return;
	}
	nodes[0] = D_8014DD50[alienInstances[arg0].rootJointIndex].unkC;
	if (nodes[0] != (-1))
	{
		flags = alienInstances[arg0].flags;
		nodes[1] = D_8014DD50[nodes[0]].unkC;
		if (flags & 0x1000)
		{
			if (func_80081F18_90EC8(arg0, 2, 5, &nodes[0], &D_8013C38C_14B33C) == 5)
			{
				alienInstances[arg0].flags &= ~ALIEN_FLAG_UNKD;
				alienInstances[arg0].flags |= ALIEN_FLAG_UNKE;
			}
		}
		else if (flags & 0x2000)
		{
			func_800822BC_9126C(arg0, nodes[0], 6, (s32)D_8013C394_14B344, (s32)D_8013C3F4_14B3A4);
		}
	}
	waitCounter = alienInstances[arg0].waitCounter;
	if (waitCounter != 0)
	{
		alienInstances[arg0].waitCounter = waitCounter - 1;
	}
	else
	{
		if (alienInstances[arg0].unk2C >= 0x3F)
		{
			delay = 3;
			if (alienInstances[arg0].unk2C >= 0x97)
			{
				delay = 0xA;
			}
			else if (alienInstances[arg0].unk2C >= 0x6F)
			{
				delay = 5;
			}
			alienInstances[arg0].waitCounter = func_800038E0_44E0(delay) % delay;
			effectType = func_800038E0_44E0() % 3;
			rand[0] = func_800038E0_44E0();
			rand[1] = func_800038E0_44E0();
			rand[2] = func_800038E0_44E0();
			func_800DFA34_EE9E4((alienInstances[arg0].positionX - ((rand[0]) % 0x190)) + 0xC8, alienInstances[arg0].positionY + ((rand[1]) % 0xFA), (alienInstances[arg0].positionZ - ((rand[2]) % 0x190)) + 0xC8, (func_800038E0_44E0() % 0x46) + 0x32, effectType);
		}
	}
	if ((alienInstances[arg0].unk2C == 0x34) || (alienInstances[arg0].unk2C == 0x33))
	{
		func_800E35E0_F2590(0x80);
	}
	if ((alienInstances[arg0].unk2C == 0x34) || (alienInstances[arg0].unk2C == 0xF))
	{
		CreateColoredExplosionEffect(alienInstances[arg0].positionX, (s16)(alienInstances[arg0].positionY + 0x1E), alienInstances[arg0].positionZ, 0x1F4, 0xA);
	}
	if (alienInstances[arg0].unk2C == 0x2A)
	{
		new_var = alienInstances[arg0].rootJointIndex;
		route = &D_8014DD50[new_var];
		FreeActiveObjectComponentTree(route->unkC);
		route->unkC = -1;
		alienInstances[arg0].flags |= ALIEN_FLAG_UNKG;
	}
}

// Shield Generator on-death function - called in Greece, Java, America, and Siberia - this func does not directly lead to boss cutscene
void func_8008BC58_9AC08(u8 arg0)
{
	AlienInstance *inst;
	s32 effectType;
	s32 index;
	s32 sp70;
	s32 sp6C;
	s32 sp68;

	inst = &alienInstances[arg0];
	if (!(inst->flags & ALIEN_FLAG_DEAD))
	{
		inst->unk2C = 0x60;
		return;
	}

	if (inst->unk2C == 0x28)
	{
		CreateNukeEffect(inst->positionX, inst->positionY, inst->positionZ, 5); // create nuke
	}
    
	// random particle effects/explosions
	if (inst->unk2C < 0x28) 
	{
		u32 divisor = (func_800038E0_44E0() % 5) + 2;
		if (((u32)D_80052A8C % divisor) == 0)
		{
			u16 randA;
			u16 randB;
			u16 randC;
			u16 randD;

			randA = func_800038E0_44E0();
			randB = func_800038E0_44E0();
			randC = func_800038E0_44E0();
			randD = func_800038E0_44E0();
			effectType = func_800038E0_44E0();

			CreateColoredExplosionEffect(
				(s16)(((randA % 0x190) + inst->positionX) - 0xC8),
				(s16)((randB % 0x2BC) + inst->positionY),
				(s16)(((randC % 0x190) + inst->positionZ) - 0xC8),
				(u16)((randD % 0x64) + 0x28),
				effectType % 4);
		}
	}

	if ((inst->unk2C < 0x50) && (inst->unk2C >= 0x10)) 
	{
		s32 idx;
		s32 iter;

		func_80128504_1374B4(inst, 0, &sp70, &sp6C, &sp68);

	    // walk through VehicleInstances and apply 32767 damage to non-player vehicles within 8192 distance of the Shield Generator instance
	    // implementation seems bugged/incomplete as any vehicles in slot 64 or higher aren't actually destroyed by this function

		index = inst->unk2C - 0x10; 
		if ((D_80052B34 != &vehicleInstances[index]) && (vehicleInstances[index].typeIndex != VEHICLE_ADAM))
		{
			if (func_80084E54_93E04(inst, &vehicleInstances[index]) < 0x2000)
			{
				func_80123E90_132E40(&vehicleInstances[index], 0x7FFF);
			}
		}

		// walk through AlienInstances and despawn any active aliens in entire level
		idx = index;
		index = 0xFF;
		for (iter = 0; iter != 0x100; iter += 0x40, idx += 0x40)
		{
			if ((index == idx) || (idx < 0) || (idx == arg0))
			{
				continue;
			}
			{
				inst = &alienInstances[idx];
				if (inst->typeIndex != ALIEN_NULL)
				{
					RemoveAlien(idx);
					CreateColoredExplosionEffect(inst->positionX, inst->positionY, inst->positionZ, (u16)alienTypes[inst->typeIndex].collisionRadius, 0);
				}
			}
		}
	}
}

// "Gun Emplacement" (Shield Generator turret) on-death function used levels 1-4
void func_8008BF8C_9AF3C(u8 arg0)
{
	s8 typeEntry;
	typeEntry = D_8014DD50[alienInstances[arg0].rootJointIndex].unkC;
	if (!(alienInstances[arg0].flags & ALIEN_FLAG_DEAD))
	{
		func_80088E40_97DF0(arg0, typeEntry, D_8014DD50[typeEntry].unk0, D_8014DD50[typeEntry].unk2, D_8014DD50[typeEntry].unk4, 0, 0x14, 0);
		alienInstances[arg0].unk2C = 0x23;
		alienInstances[alienInstances[arg0].parentIndex].unk26--;
		return;
	}
	if (alienInstances[arg0].unk2C == 0x22)
	{
		func_800DF038_EDFE8(alienInstances[arg0].positionX, alienInstances[arg0].positionY, alienInstances[arg0].positionZ, (u16)alienTypes[alienInstances[arg0].typeIndex].collisionRadius, 0, 0);
	}
	if (alienInstances[arg0].unk2C == 1)
	{
		func_800DF038_EDFE8(alienInstances[arg0].positionX, alienInstances[arg0].positionY, alienInstances[arg0].positionZ, (u16)alienTypes[alienInstances[arg0].typeIndex].collisionRadius, 4, 0);
	}
}

// on-death func for helicopter enemies - "Hornet" and "Locust" in Java, America, Siberia
void func_8008C0F8_9B0A8(u8 arg0)
{
	u8 typeEntry;
	s16 rand[2];
	typeEntry = D_8014DD50[alienInstances[arg0].rootJointIndex].unkC;
	if (!(alienInstances[arg0].flags & (ALIEN_FLAG_ACTIVATION_PENDING | ALIEN_FLAG_IN_ACTIVE_LIST)))
	{
		return;
	}
	func_80137468_146418(arg0, 0x1D);
	if (!(alienInstances[arg0].flags & ALIEN_FLAG_DEAD))
	{
		alienInstances[arg0].flags &= ~(ALIEN_FLAG_PLAYER | ALIEN_FLAG_TARGET_PT | ALIEN_FLAG_TARGET_VEHICLE | ALIEN_FLAG_TARGET_OBJ);
		alienInstances[arg0].collisionFlags &= -2;
		alienInstances[arg0].targetIndex = (func_800038E0_44E0() % 3) + 3;
		alienInstances[arg0].flags |= ALIEN_FLAG_FALL;
		alienInstances[arg0].waitCounter = 0;
		alienInstances[arg0].unk2C = 0xC8;
		CreateColoredExplosionEffect(alienInstances[arg0].positionX, alienInstances[arg0].positionY, alienInstances[arg0].positionZ, 0x64, 0);
		return;
	}
	if (alienInstances[arg0].unk2C < 4)
	{
		return;
	}
	func_800A5554_B4504(arg0, 0x190, 0.02f, (s16)typeEntry);
	alienInstances[arg0].pitch += 0x96;
	alienInstances[arg0].velocityY += 0x20;
	if (alienInstances[arg0].targetIndex != 0)
	{
		alienInstances[arg0].targetIndex--;
	}
	else
	{
		alienInstances[arg0].targetIndex = (func_800038E0_44E0() % 3) + 3;
		rand[0] = func_800038E0_44E0();
		rand[1] = func_800038E0_44E0();
		func_800DF038_EDFE8((s16)((alienInstances[arg0].positionX - (((s32)((u16)rand[0])) % 128)) + 0x40), (s16)((alienInstances[arg0].positionY - (((s32)((u16)rand[1])) % 64)) + 0x20), (alienInstances[arg0].positionZ - (func_800038E0_44E0() % 128)) + 0x40, 0x32, 0, &D_8013C178_14B128);
	}
	if (alienInstances[arg0].positionY < waterLevel)
	{
		alienInstances[arg0].waitCounter++;
	}
	if (!(alienInstances[arg0].collisionFlags & 1))
	{
		if (alienInstances[arg0].flags & ALIEN_FLAG_FALL)
		{
			if (alienInstances[arg0].waitCounter < 2)
			{
				return;
			}
		}
	};
	alienInstances[arg0].unk2C = 2;
	if (alienInstances[arg0].positionY < waterLevel)
	{
		func_800DF038_EDFE8(alienInstances[arg0].positionX, alienInstances[arg0].positionY, alienInstances[arg0].positionZ, (alienTypes[alienInstances[arg0].typeIndex].collisionRadius * 3), 4, &D_8013C16C_14B11C);
		func_800DEF2C_EDEDC(alienInstances[arg0].positionX, alienInstances[arg0].positionY, alienInstances[arg0].positionZ, 0xFF, 2);
		return;
	}
	CreateColoredExplosionEffect(alienInstances[arg0].positionX, alienInstances[arg0].positionY, alienInstances[arg0].positionZ, (u16)alienTypes[alienInstances[arg0].typeIndex].collisionRadius, 4);
}

// one call only, thru Mutant on-death func
void func_8008C428_9B3D8(u8 arg0)
{
	s16 sp56;
	s16 sp54;
	AlienInstance *inst;
	s32 sp4C;
	s16 newv;
	u16 temp_s2;
	inst = &alienInstances[arg0];
	inst->velocityY = 0x300;
	newv = inst->facing;
	inst->flags |= ALIEN_FLAG_FALL;
	temp_s2 = newv;
	inst->flags &= ~ALIEN_FLAG_WALKER_SLOT;
	sp56 = inst->positionX;
	sp54 = inst->positionZ;
	sp4C = GetTerrainHeightFixed(((((((f32)coss(temp_s2))) * (1.0 / 32768.0)) * 25.0) + sp56),
							   ((((f32)sins(temp_s2) * (1.0 / 32768.0)) * 25.0) + sp54)) >> 8;

	inst->targetX = Atan2s(
		50.0f,
		(sp4C - (GetTerrainHeightFixed(((sp56 - (((f32)coss(temp_s2) * (1.0 / 32768.0)) * 25.0))),
		(sp54 - (((f32)sins(temp_s2) * (1.0 / 32768.0)) * 25.0))) >> 8)));

	sp4C = GetTerrainHeightFixed(((((f32)sins(temp_s2) * (1.0 / 32768.0)) * 25.0) + sp56),
							   ((((f32)coss(temp_s2) * (1.0 / 32768.0)) * 25.0) + sp54)) >> 8;

	inst->targetY = Atan2s(
		50.0f,
		(sp4C - (GetTerrainHeightFixed((sp56 - (((f32)sins(temp_s2) * (1.0 / 32768.0)) * 25.0)),
		(sp54 - (((f32)coss(temp_s2) * (1.0 / 32768.0)) * 25.0))) >> 8)));
		
	inst->speed = 0x140;
	inst->unk26 = func_800038E0_44E0() % 10;
	inst->unk3C = 1;
	if (currentLevel != LEVEL_GREECE)
	{
		inst->flags |= ALIEN_FLAG_UNKD;
		inst->unk2C = 0xC8;
	}
	else
	{
		inst->flags &= ~ALIEN_FLAG_UNKD;
		inst->unk2C = 0x64;
	}
	inst->animCounter = 0;
}

// only one call, thru a branch in Mutant on-death func after this
// construct node sequence for animation used in java and america, but not greece?
s8 func_8008C7B0_9B760(u8 arg0) {
	s16 sp28[12];

	sp28[0] = D_8014DD50[alienInstances[arg0].rootJointIndex].unkC;
	sp28[1] = D_8014DD50[sp28[0]].unkC;
	sp28[2] = D_8014DD50[sp28[0]].unkD;
	sp28[3] = D_8014DD50[sp28[2]].unkC;
	sp28[4] = D_8014DD50[sp28[3]].unkC;
	sp28[5] = D_8014DD50[sp28[3]].unkD;
	sp28[6] = D_8014DD50[sp28[5]].unkC;
	sp28[7] = D_8014DD50[sp28[2]].unkD;
	sp28[8] = D_8014DD50[sp28[7]].unkC;
	sp28[9] = D_8014DD50[sp28[8]].unkC;
	sp28[10] = D_8014DD50[sp28[8]].unkD;
	sp28[11] = D_8014DD50[sp28[10]].unkC;
	return func_80081F18_90EC8(arg0, 0xC, 1, sp28, &D_8013C514_14B4C4);
}

//  Mutant on-death function for Greece, Java, America
void func_8008C8B8_9B868(u8 arg0) {
	s32 pad;
	s16 nodes[2];
	s32 otherNode;
	s32 routeIndex;
	s32 x;
	s32 siblingNode;
	s32 z;
	f32 vecX;
	f32 vecY;
	f32 vecZ;
	s16 random[3];

	if (!(alienInstances[arg0].flags & (ALIEN_FLAG_ACTIVATION_PENDING | ALIEN_FLAG_IN_ACTIVE_LIST))) {
		return;
	}

	if (!(alienInstances[arg0].flags & ALIEN_FLAG_DEAD)) {
		func_8008C428_9B3D8(arg0);
		CreateColoredExplosionEffect(alienInstances[arg0].positionX, alienInstances[arg0].positionY, alienInstances[arg0].positionZ, alienTypes[alienInstances[arg0].typeIndex].collisionRadius / 2, 0);
		return;
	}

	if (alienInstances[arg0].flags & ALIEN_FLAG_FALL) {
		if (alienInstances[arg0].flags & (ALIEN_FLAG_ACTIVATION_PENDING | ALIEN_FLAG_IN_ACTIVE_LIST)) {
			routeIndex = alienInstances[arg0].rootJointIndex;
			D_8014DD50[routeIndex].unk2 += 2;
			if (alienInstances[arg0].unk2C >= 0x58) {
				D_8014DD50[routeIndex].unkAUnsigned -= (alienInstances[arg0].targetX + 0x4000) / 12;
				D_8014DD50[routeIndex].unk8Unsigned -= alienInstances[arg0].targetY / 12;
			}
		}
	} else {
		if (waterLevel < alienInstances[arg0].positionY) {
			func_80089200_981B0(arg0, 4, 0x5A);
		}

		if (((currentLevel == LEVEL_GREECE) && !(alienInstances[arg0].unk2C & 7)) || ((currentLevel != LEVEL_GREECE) && ((alienInstances[arg0].unk2C % 20) == 0))) {
			if (!(func_800038E0_44E0() & 3)) {
				random[1] = func_800038E0_44E0();
				random[2] = func_800038E0_44E0();
				routeIndex = func_800038E0_44E0();
				CreateColoredExplosionEffect((alienInstances[arg0].positionX - ((s32)(u16)random[1] % 128)) + 0x40, alienInstances[arg0].positionY + ((s32)(u16)random[2] % 64), (alienInstances[arg0].positionZ - (routeIndex % 128)) + 0x40, 0x32, 0);
			} else {
				random[1] = func_800038E0_44E0();
				random[2] = func_800038E0_44E0();
				routeIndex = func_800038E0_44E0();
				func_800DF038_EDFE8((alienInstances[arg0].positionX - ((s32)(u16)random[1] % 128)) + 0x40, alienInstances[arg0].positionY + ((s32)(u16)random[2] % 64), (alienInstances[arg0].positionZ - (routeIndex % 128)) + 0x40, 0x32, 0, &D_8013C178_14B128);
			}
		}

		if ((alienInstances[arg0].unk2C % 20) == 0) {
			if (waterLevel < alienInstances[arg0].positionY) {
				CreateSpurtEffect(alienInstances[arg0].positionX, alienInstances[arg0].positionY, alienInstances[arg0].positionZ, 0, 1, 0, 0x46, 4, 0xC, 0x80, 0, 0, 0, 0xFF);
			}
		}

		if (alienInstances[arg0].flags & ALIEN_FLAG_UNKD) {
			if (func_8008C7B0_9B760(arg0) == 1) {
				alienInstances[arg0].flags &= ~ALIEN_FLAG_UNKD;
			}
		} else {
			routeIndex = alienInstances[arg0].rootJointIndex;
			x = D_8014DD50[routeIndex].unkC;
			siblingNode = D_8014DD50[x].unkD;
			nodes[0] = D_8014DD50[siblingNode].unkD;
			if (currentLevel == LEVEL_GREECE) {
				func_800821F0_911A0(arg0, nodes[0], 6, (u8 *)D_8013C544_14B4F4);
			} else {
				x = D_8014DD50[nodes[0]].unkC;
				func_800821F0_911A0(arg0, D_8014DD50[otherNode = D_8014DD50[x].unkD].unkC, 6, (u8 *)D_8013C544_14B4F4);
			}
			func_80137468_146418(arg0, 0x14);
		}

		if (alienInstances[arg0].unk3C && (waterLevel < alienInstances[arg0].positionY)) {
			x = alienInstances[arg0].positionX;
			z = alienInstances[arg0].positionZ;
			vecX = (f32)(x / 4) - D_80047954;
			vecY = 0.0f;
			vecZ = (f32)(z / 4) - D_8004795C;
			guNormalize(&vecX, &vecY, &vecZ);
			vecX *= 200.0f;
			vecZ *= 200.0f;
			x = (s32)((f32)x - vecX);
			z = (s32)((f32)z - vecZ);
			routeIndex = GetTerrainHeightFixed((s16)x, (s16)z) >> 8;
			func_800DEA08_ED9B8((s16)x, routeIndex + 0x32, (s16)z, 0x12C, 0x14, 0, 0x32, 0xFF, 0x88, 0x67, 0x11);
			func_80135D44_144CF4(alienInstances[arg0].positionX, alienInstances[arg0].positionY, alienInstances[arg0].positionZ, 3.0f);
			alienInstances[arg0].unk3C = 0;
		}
	}

	if (alienInstances[arg0].unk2C == 1) {
		CreateColoredExplosionEffect(alienInstances[arg0].positionX, alienInstances[arg0].positionY, alienInstances[arg0].positionZ, alienTypes[alienInstances[arg0].typeIndex].collisionRadius, 6);
		D_80031410 = 0;
	}
}

// next 4 funcs are wrappers for the same widely-used generic death func

// on-death function called by Piranha in Greece and Java
void func_8008CF50_9BF00(u8 arg0) {
	func_80089EB4_98E64(arg0, 0x1C, 1, 2, 2);
}

// on-death function called by enemytype 0x23 in Greece - enemy has string name "Daisy"
void func_8008CF8C_9BF3C(u8 arg0) {
	func_80089EB4_98E64(arg0, 0x28, 2, 4, 3);
}

/* Never called: nops that keep the code linked after this point at the addresses the
 * instruction cache layout was tuned for (see tools/icache-layout/README.md).
 * Resize it when the code above changes size. */
#pragma GLOBAL_ASM("src/overlay_gameplay/outside/884C0_pad_tail.s")
