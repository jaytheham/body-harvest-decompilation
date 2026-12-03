#ifndef CORE_AD60_H
#define CORE_AD60_H

void *func_8000C6F4_D2F4(void);
void func_8000C764_D364(s32 arg0);
s32 func_8000A2B8_AEB8(u8 *arg0, s16 arg1);
s16 func_8000A43C_B03C(s8 *arg0);
void func_8000A160_AD60(void);
void func_8000A3DC_AFDC(s16 arg0, s8 *arg1);
void func_8000C6B8_D2B8(s32 arg0);
void drawText(char *arg0, ...);
void func_8000AFDC_BBDC(void);
void func_8000B044_BC44(void);
s32 func_8000C670_D270(s16 arg0);
s32 func_8000C6C4_D2C4(void);

extern s16 D_80031650_32250[];
extern Vtx D_800316E0_322E0[];
extern s8 D_80031720_32320[]; // maxHumanDeathsAllowed?// glyph vertical offsets and advances
extern s8 D_800319C1_325C1; // alias of D_80031720_32320[0x2A1]
extern Mtx D_80052B60;
extern Mtx D_80052BA0;
extern s8 D_80052BE0[0x1000];
extern s16 D_80053BE0;
extern s16 D_80053BE2;
extern s16 D_80053BE4;
extern f32 D_80053BE8;
extern f32 D_80053BEC;
extern s16 D_80053C80;
extern s16 D_80053C82;
extern s16 D_80053C84;
extern s16 D_80053C86;
extern s16 D_80053C88;
extern s16 D_80053C90;
extern s16 D_80053C92;
extern s16 D_80053C94;
extern s16 D_80053C96;
extern s32 D_80053C98;
extern s32 D_80054668[];
extern s32 D_80054680;

#endif
