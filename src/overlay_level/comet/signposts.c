#include <ultra64.h>
#include "common.h"

// The Comet signposts, copied to D_80258330 when the level loads (loader.c, "SignPostData:").
// x and y are in units of 0x100 world units; flags holds the sign direction.
SignpostData cometSignposts[0x20] = { // new (src: EXE, high)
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
