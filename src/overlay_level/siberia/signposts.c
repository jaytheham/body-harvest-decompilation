#include <ultra64.h>
#include "common.h"

// The Siberia signposts, copied to D_80258330 when the level loads (loader.c, "SignPostData:").
// x and y are in units of 0x100 world units; flags holds the sign direction.
SignpostData siberiaSignposts[0x20] = { // new (src: EXE, high)
	{ 54, 76, 0x00 },
	{ 85, 76, 0x08 },
	{ 96, -53, 0x16 },
	{ 104, -86, 0x1C },
	{ 12, 72, 0x24 },
	{ 67, 90, 0x2E },
	{ -66, 95, 0x34 },
	{ 101, -108, 0x3E },
	{ 19, 73, 0x46 },
	{ -16, 7, 0x4E },
	{ 0, 0, 0x00 },
	{ 0, 0, 0x00 },
	{ 0, 0, 0x00 },
	{ 0, 0, 0x00 },
	{ 0, 0, 0x00 },
	{ 0, 0, 0x00 },
	{ 0, 0, 0x00 },
	{ 0, 0, 0x00 },
	{ 0, 0, 0x00 },
	{ 0, 0, 0x00 },
	{ 0, 0, 0x00 },
	{ 0, 0, 0x00 },
	{ 0, 0, 0x00 },
	{ 0, 0, 0x00 },
	{ 0, 0, 0x00 },
	{ 0, 0, 0x00 },
	{ 0, 0, 0x00 },
	{ 0, 0, 0x00 },
	{ 0, 0, 0x00 },
	{ 0, 0, 0x00 },
	{ 0, 0, 0x00 },
	{ 0, 0, 0x00 },
};
