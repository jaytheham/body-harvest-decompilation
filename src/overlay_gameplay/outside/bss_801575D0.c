/*
 * Outside overlay BSS between F9230.c and FEC70.c that no C file defines yet.
 *
 * Defined in address order so the BSS after them keeps its layout. Variables named
 * by address with no declaration elsewhere are unreferenced space. Move a variable
 * into the C file that uses it when that file's BSS can take it.
 */
#include <ultra64.h>
#include "common.h"

s32 D_801575D0;
s32 D_801575D4;
s32 D_801575D8;
s32 D_801575DC;
Unk801575E0 D_801575E0;
s32 D_801575F8;
u8 D_801575FC[0x4];
Unk80157600 D_80157600;
Unk80157600 D_80157A48;
CutsceneEntry D_80157E90[5];
Unk80052B2C D_80157F08;
void * D_80157F4C;
void * D_80157F50;
s32 D_80157F54;
void * D_80157F58;
s32 D_80157F5C;
s32 D_80157F60;
u32 D_80157F64;
s16 D_80157F68;
s8 D_80157F6A;
u8 D_80157F6B;
u8 D_80157F6C[0x4];
s32 D_80157F70;
s16 D_80157F74;
u8 D_80157F76[0x2];
f32 D_80157F78;
u8 D_80157F7C[0x4];
u8 D_80157F80[0xC];
s16 D_80157F8C;
s16 D_80157F8E;
s16 D_80157F90;
s16 D_80157F92;
s16 D_80157F94;
s16 D_80157F96;
u8 D_80157F98[0x6];
u8 D_80157F9E;
u8 D_80157F9F;
u8 D_80157FA0;
u8 D_80157FA1;
u8 D_80157FA2[0x2];
BuildingInstance * D_80157FA4;
s32 D_80157FA8;
s16 D_80157FAC;
s16 D_80157FAE;
s16 D_80157FB0;
u8 D_80157FB2[0x2];
s32 D_80157FB4;
u8 D_80157FB8[0x8];
