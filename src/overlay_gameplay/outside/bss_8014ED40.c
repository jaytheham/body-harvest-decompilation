/*
 * Outside overlay BSS between A49A0.c and AAA70.c that no C file defines yet.
 *
 * Defined in address order so the BSS after them keeps its layout. Variables named
 * by address with no declaration elsewhere are unreferenced space. Move a variable
 * into the C file that uses it when that file's BSS can take it.
 */
#include <ultra64.h>
#include "common.h"

s16 D_8014ED40;
s16 D_8014ED42;
s16 D_8014ED44;
s16 D_8014ED46;
s16 D_8014ED48;
s16 D_8014ED4A;
s16 D_8014ED4C;
s16 D_8014ED4E;
s16 D_8014ED50;
s16 D_8014ED52;
s16 pauseMenuQuitConfirm;
s16 pauseMenuAlpha;
u8 D_8014ED58[0x40];
Mtx D_8014ED98;
s16 D_8014EDD8;
u16 D_8014EDDA;
u16 D_8014EDDC;
u8 D_8014EDDE[0x2];
ScannerTexture D_8014EDE0;
s16 D_8014F1E0;
u8 D_8014F1E2[0x2];
f32 D_8014F1E4;
f32 D_8014F1E8;
f32 D_8014F1EC;
f32 D_8014F1F0;
s16 D_8014F1F4;
s16 D_8014F1F6;
s16 D_8014F1F8;
s16 D_8014F1FA;
u8 D_8014F1FC[0x4];
u8 D_8014F200[0x2];
u8 D_8014F202;
u8 D_8014F203;
s32 D_8014F204;
s32 D_8014F208;
u32 D_8014F20C;
u32 D_8014F210[0x20][8];
s32 D_8014F610;
u8 D_8014F614[0x4];
Unk8014F618 D_8014F618;
s16 D_8014F698;
u8 D_8014F69A[0x2];
s16 D_8014F69C;
s16 D_8014F69E;
