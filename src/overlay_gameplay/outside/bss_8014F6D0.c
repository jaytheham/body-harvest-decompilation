/*
 * Outside overlay BSS between B2CB0.c and B49C0.c that no C file defines yet.
 *
 * Defined in address order so the BSS after them keeps its layout. Variables named
 * by address with no declaration elsewhere are unreferenced space. Move a variable
 * into the C file that uses it when that file's BSS can take it.
 */
#include <ultra64.h>
#include "common.h"

PowerupItem powerupItems[0x10];
s32 D_8014F7F0;
s32 D_8014F7F4;
Unk80052B40 D_8014F7F8;
u8 D_8014F7FE;
u8 D_8014F7FF;
