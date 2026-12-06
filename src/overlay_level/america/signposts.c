#include <ultra64.h>
#include "common.h"

// The America signposts, copied to D_80258330 when the level loads (loader.c, "SignPostData:").
// x and y are in units of 0x100 world units; flags holds the sign direction.
SignpostData americaSignposts[0x20] = { // new (src: EXE, high)
	{ 68, -64, 0x06 },
	{ 30, -53, 0x0E },
	{ 56, -93, 0x10 },
	{ 82, -21, 0x1C },
	{ -102, 63, 0x24 },
	{ -109, 65, 0x2A },
	{ -97, 89, 0x34 },
	{ -98, 75, 0x3C },
	{ -44, 14, 0x46 },
	{ 18, 66, 0x4C },
	{ -89, 6, 0x56 },
	{ 68, -104, 0x58 },
	{ 74, -93, 0x66 },
	{ 56, 46, 0x6A },
	{ 19, -62, 0x76 },
	{ -9, -78, 0x7E },
	{ -81, -87, 0x86 },
	{ -72, -63, 0x8A },
	{ -85, 89, 0x96 },
	{ -51, 40, 0x9C },
	{ -72, -28, 0xA2 },
	{ 72, 26, 0xA8 },
	{ 75, 47, 0xB4 },
	{ 23, 46, 0xBA },
	{ 63, 8, 0xC2 },
	{ 51, -73, 0xC8 },
	{ -53, 0, 0xD6 },
	{ -72, -9, 0xDA },
	{ -99, 13, 0xE4 },
	{ -53, 25, 0xEC },
	{ -60, -27, 0xF0 },
	{ -10, -97, 0xF6 },
};
