#include <ultra64.h>
#include "common.h"

// The Greece signposts, copied to D_80258330 when the level loads (loader.c, "SignPostData:").
// x and y are in units of 0x100 world units; flags holds the sign direction.
SignpostData greeceSignposts[0x20] = { // new (src: EXE, high)
	{ -36, -41, 0x00 },
	{ -25, -34, 0x0A },
	{ -65, -58, 0x12 },
	{ -78, -56, 0x1E },
	{ -47, -69, 0x22 },
	{ -82, -48, 0x2A },
	{ -84, -102, 0x34 },
	{ -103, 24, 0x3E },
	{ -95, 32, 0x44 },
	{ -53, 53, 0x48 },
	{ -36, 47, 0x56 },
	{ -36, 73, 0x5A },
	{ -18, 91, 0x64 },
	{ -33, 96, 0x6E },
	{ -70, 98, 0x72 },
	{ -77, 97, 0x7A },
	{ -83, 90, 0x82 },
	{ -95, 78, 0x8E },
	{ -45, -92, 0x9C },
	{ 29, 59, 0xA0 },
	{ 50, 14, 0xAA },
	{ 66, 9, 0xB6 },
	{ 66, 19, 0xBC },
	{ 46, -9, 0xC0 },
	{ 42, -26, 0xCE },
	{ 85, -38, 0xD2 },
	{ 36, -54, 0xDA },
	{ 50, -82, 0xE0 },
	{ 40, -60, 0xE8 },
	{ 39, -74, 0xF6 },
	{ 74, -91, 0xFE },
	{ -96, -24, 0x04 },
};
