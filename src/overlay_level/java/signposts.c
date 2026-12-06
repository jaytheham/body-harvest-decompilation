#include <ultra64.h>
#include "common.h"

// The Java signposts, copied to D_80258330 when the level loads (loader.c, "SignPostData:").
// x and y are in units of 0x100 world units; flags holds the sign direction.
SignpostData javaSignposts[0x20] = { // new (src: EXE, high)
	{ -1, 94, 0x02 },
	{ -33, 75, 0x0A },
	{ -13, 79, 0x16 },
	{ 0, 0, 0x00 },
	{ -22, 42, 0x20 },
	{ -16, 45, 0x28 },
	{ 12, 49, 0x36 },
	{ 56, 105, 0x3E },
	{ 72, 108, 0x44 },
	{ 88, 80, 0x4C },
	{ 51, 63, 0x56 },
	{ 75, 52, 0x5A },
	{ 105, 107, 0x60 },
	{ 66, 17, 0x6E },
	{ 34, 3, 0x76 },
	{ 78, -35, 0x7A },
	{ 51, -47, 0x82 },
	{ 51, -56, 0x88 },
	{ 81, -88, 0x92 },
	{ -9, -15, 0x9A },
	{ -9, -85, 0xA0 },
	{ -24, -105, 0xA8 },
	{ -82, -68, 0xB0 },
	{ -86, -104, 0xBC },
	{ -76, -55, 0xC4 },
	{ -104, -42, 0xC8 },
	{ -87, -25, 0xD6 },
	{ -34, 14, 0xD8 },
	{ 0, 0, 0x00 },
	{ 0, 0, 0x00 },
	{ 0, 0, 0x00 },
	{ 0, 0, 0x00 },
};
