#ifndef OVERLAY_GAMEPLAY_OUTSIDE_FEC70_H
#define OVERLAY_GAMEPLAY_OUTSIDE_FEC70_H

s32 func_800F066C_FF61C(void);
void func_800EFEB4_FEE64(void *arg0, s16 arg1, s32 arg2);
void func_800F0340_FF2F0(u8 *arg0, s16 arg1, s16 arg2);
s32 func_800F1134_1000E4(void);
int func_800F1DDC_100D8C(void);
void func_800EFFB4_FEF64(void);
void func_800F0094_FF044(void);
void func_800F0234_FF1E4(void);
void func_800F1004_FFFB4(void);

/* Mod: Start skips the level intro cutscene (Alpha One landing) on every level */
extern s32 gModLevelIntroCutscene;
extern u8 gModIntroSkipStartLatch;
s32 ModShouldSkipLevelIntro(s32 introStep);

extern CutsceneEntry D_80157E90[5]; // cutscene data buffer (5 entries * 24 bytes = 120 bytes)
extern void *D_80157F4C;
extern void *D_80157F50;
extern s32 D_80157F54;
extern void *D_80157F58;
extern s32 D_80157F5C;
extern s32 D_80157F60;
extern u32 D_80157F64;
extern s8 D_80157F6A;
extern s32 D_80157F70;
extern s16 D_80157F74;
extern s16 D_80157F8C; // used often as a state tracker for cutscenes
extern s16 D_80157F90;
extern u8 D_80157F9E;
extern u8 D_80157F9F;
extern s32 D_80157FB4;
extern s16 D_80157FD0;
extern s16 D_80157FD2;
extern s16 D_80157FD4;
extern s16 D_80157FD6;
extern u8 D_80157FDC[6];
extern f32 D_80157FE4;
extern f32 D_80157FE4_Write;

#endif
