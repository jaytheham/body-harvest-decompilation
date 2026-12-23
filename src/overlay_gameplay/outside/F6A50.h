#ifndef OVERLAY_GAMEPLAY_OUTSIDE_F6A50_H
#define OVERLAY_GAMEPLAY_OUTSIDE_F6A50_H

/* Functions defined in F6A50.c. */
void func_800E7AA0_F6A50(VehicleInstance *arg0);
void func_800E7B20_F6AD0(s32 arg0, s32 arg1);
void func_800E7C28_F6BD8(void);
void func_800E8190_F7140(void);
void func_800E82AC_F725C(Unk80052B2C *arg0);
void WriteScriptedCameraMatrices(s32 load);
void func_800E87C8_F7778(void);
void func_800E8890_F7840(void);

extern s16 D_8013B8F0;
extern s16 D_8013B8F4_14A8A4;
extern s16 D_8013B8F8_14A8A8;
extern s16 D_8013B8FC_14A8AC;
extern s16 D_8013B900_14A8B0;
extern s8 D_8013B908_14A8B8;
extern s8 D_8013B90C_14A8BC;
extern s16 D_8013B910_14A8C0[6];
extern s16 D_8013B91C_14A8CC[6];
extern s16 D_8013B928_14A8D8[6];
extern s16 D_8013B934_14A8E4;
/* Read aliases avoid IDO retaining the distance address across trig calls. */
extern s32 debugCameraDistanceX;
extern s32 debugCameraDistanceY;
extern s32 debugCameraDistanceZ;
extern s16 D_801493AA;
extern s16 D_8015758C;
extern s16 D_8015758E;

#endif
