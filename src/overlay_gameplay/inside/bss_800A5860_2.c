/*
 * Inside overlay BSS after 158330.c that no C file defines yet.
 *
 * Defined in address order so the BSS after them keeps its layout. Variables named
 * by address with no declaration elsewhere are unreferenced space. Move a variable
 * into the C file that uses it when that file's BSS can take it.
 */
#include <ultra64.h>
#include "common.h"

s16 D_800FCF20;
s16 D_800FCF22;
s16 D_800FCF24;
s16 D_800FCF26;
s16 D_800FCF28;
u8 D_800FCF2A[0x3];
u8 D_800FCF2D;
u8 D_800FCF2E[0x2];
u8 D_800FCF30[0xC];
s32 D_800FCF3C;
s32 D_800FCF40;
s16 D_800FCF44;
s16 D_800FCF46;
/* Keep this last: the inside menu segment (173B60.c's function static) is linked right after it. */
u8 D_800FCF48[0x4];
