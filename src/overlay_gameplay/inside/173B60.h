#ifndef OVERLAY_GAMEPLAY_INSIDE_173B60_H
#define OVERLAY_GAMEPLAY_INSIDE_173B60_H

void func_8008BAA0_173B60(void);
void func_8008BAFC_173BBC(void);
void func_8008BB14_173BD4(void);
void func_8008BB4C_173C0C(void);
void func_8008BB5C_173C1C(void);
void func_8008C8A4_174964(void);
void func_8008CF2C_174FEC(void);
void func_8008D900_1759C0(void);
s32 func_8008DDC0_175E80(void);
void func_8008DC44_175D04(s32 arg0);
void func_8008DCF4_175DB4(s32 arg0);
void func_8008BD18_173DD8(s16 arg0, s16 arg1, f32 arg2, s32 arg3, void *arg4, s32 arg5, s32 arg6, s32 arg7, s16 arg8);

extern char D_800A26B0_18A770[];
extern u16 D_800A2EB0_18AF70[];
extern char D_800A2FB0_18B070[];
extern u16 D_800A37B0_18B870[];
extern char D_800A38B0_18B970[];
extern u16 D_800A40B0_18C170[];
extern HudTextureData D_800A41B0_18C270;
extern const char D_800A550C_18D5CC[];
extern const char D_800A5518_18D5D8[];
extern const char D_800A551C_18D5DC[];
extern const char D_800A5528_18D5E8[];
extern const char D_800A5534_18D5F4[];
extern u8 D_800A427C_18C33C[];
extern char *D_800A428C_18C34C[];
extern char *D_800A42C8_18C388[];
extern char *D_800A4304_18C3C4[];
extern Unk800A4354 D_800A4354_18C414;
extern Unk800A4354 D_800A435C_18C41C;
extern Unk800A4354 D_800A4364_18C424;
extern s16 D_800A4370_18C430;
extern s32 D_800FCA80;
extern s32 interiorMenuJustOpened; // AI - interiorMenuJustOpened: 1 on the tick the menu opens, so the opening START press is not also a choice (read) (US D_800FCA84) (src: GUESS, medium)
extern s16 D_800FCA90;
extern s16 interiorMenuPhase; // AI - interiorMenuPhase: 0xFF when the interior menu opens, counting down to 0x1E as it closes (measured) (US D_800FCA92) (src: TRACE, high)
extern Mtx D_800FCAD8;
extern u16 D_800FCB1E;
extern s16 D_800FCF20;
extern s16 D_800FCF22;
extern s16 D_800FCF24;
extern s16 D_800FCF26;
extern s16 D_800FCF28;
extern s32 D_800FCF3C;
extern s32 D_800FCF40;
extern s16 D_800FCF44;
extern s16 D_800FCF46;
extern s16 D_800FCA92_W;

#endif
