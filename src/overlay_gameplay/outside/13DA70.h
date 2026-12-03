#ifndef OVERLAY_GAMEPLAY_OUTSIDE_13DA70_H
#define OVERLAY_GAMEPLAY_OUTSIDE_13DA70_H

void func_8012EBC0_13DB70(u8 *arg0, u8 *arg1, u8 *arg2);
void DrawEndOfLevelScreen(void);
void DrawEndOfLevelDestroyedBonus(u8 *arg0);
void DrawEndOfLevelPeopleBonus(void);
void DrawEndOfLevelTotalScore(u8 *arg0);
s32 func_80131858_140808(u8 *text, s32 charWidth, s32 charHeight, s32 yPos, s32 arg4, s32 arg5);
void DrawEndOfLevelDimOverlay(s16);
void func_8012F2DC_13E28C(u8 *src, u8 *dst, s32 increment);
void func_8012F24C_13E1FC(u8 *arg0, s32 arg1);
s32 DrawStretchyWord(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, u8 *arg4, s32 arg5, s32 arg6, u8 arg7);

extern u8 D_5059EA0[];
extern u8 D_505A0A0[];
extern u8 D_505A2A0[];
extern u8 D_505A4A0[];
extern Lights1 D_80140C30_14FBE0;
extern TextAnimationScale D_80140C68_14FC18;
extern s32 D_80140C84_W;
extern u8 D_8015FF80;
extern s32 D_8015FF90[];
extern s32 D_80160060;
extern u8 D_8016006D;

#endif
