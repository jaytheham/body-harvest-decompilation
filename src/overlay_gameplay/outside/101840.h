#ifndef OVERLAY_GAMEPLAY_OUTSIDE_101840_H
#define OVERLAY_GAMEPLAY_OUTSIDE_101840_H

void func_800F375C_10270C(s8 arg0);
void func_800F2890_101840(u8 arg0, s32 *arg1, s32 *arg2, u8 *arg3);
void func_800F2ED8_101E88(u8 arg0, s16 arg1, s16 arg2, s16 arg3, u8 arg4);
void func_800F9118_1080C8(s32 arg0);
void func_800F2980_101930(UnkF9230ShadowWalker *arg0);
void func_800F2D48_101CF8(u8, s16, s16);
void func_800F3670_102620(void);
s16 func_800F3990_102940(u8 arg0, u8 arg1);
void func_800F4258_103208(UnkF9230ShadowWalker *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 *arg5, s16 *arg6);
void func_800F4748_1036F8(UnkF9230ShadowWalker *arg0, u8 arg1, u8 arg2);
void func_800F49A4_103954(UnkF9230ShadowWalker *arg0);
void func_800F554C_1044FC(s32 *arg0, s32 *arg1, s32 *arg2, u8 arg3);
void func_800F63D0_105380(s32 *arg0, s32 *arg1, s32 *arg2, u8 arg3);
void func_800F7790_106740(s32 *arg0, u32 arg1, s32 *arg2, u8 arg3);
void func_800F842C_1073DC(s32 arg0);
s32 func_800F41E0_103190(s32 arg0, s32 arg1, s16 arg2, s16 arg3);
void DrawLegsShadows(void);
void func_800F8B24_107AD4(s32 arg0);
void DrawLegs(void);
void func_800F4DB0_103D60(void);
void func_800F3190_102140(u8 arg0);
void func_800F3038_101FE8(u8 arg0);
void func_800F34AC_10245C(u8 arg0);
s32 func_800F384C_1027FC(UnkF9230Arg0 *arg0, s16 arg1, volatile s16 arg2, s16 arg3);
s16 func_800F3EE4_102E94(u8 arg0, s16 arg1, s16 arg2, s16 arg3, s32 arg4, u8 arg5);
void func_800F32EC_10229C(u8 arg0, u8 arg1);

extern u16 D_1013E80[];
extern u16 D_1014080[];
extern u16 D_1014480[];
extern u16 D_1014680[];
extern u16 D_1014880[];
extern u8 D_5047470[];
extern s32 D_8013FCD0_14EC80; // Is Lard cheat enabled (fat legs)
extern EffectRgb D_8013FCD4_14EC84[3][5][3];
extern s32 D_8013FD5C_14ED0C[5];
extern VehicleInstance *D_8013FD78_14ED28;
extern s32 D_8013FD7C_14ED2C;
extern Unk8013FDA8Entry D_8013FDA8_14ED58[];
extern WeaponSpecEntry D_80140768_14F718[];
extern RoadTileInfo D_801407F4_14F7A4[];
extern s8 D_80157FF0[];
extern u8 D_80157FF8;
extern UnkF9230ShadowWalker D_80158000[];
extern const ShadowGeometryConstant D_801449E0_153990;
extern const ShadowGeometryConstant D_801449F0_1539A0;
extern const ShadowGeometryConstant D_801449F8_1539A8;
extern const ShadowGeometryConstant D_80144A00_1539B0;
extern const ShadowGeometryConstant D_80144A08_1539B8;
extern const ShadowGeometryConstant D_80144A10_1539C0;
extern const ShadowGeometryConstant D_80144A18_1539C8;
extern const ShadowGeometryConstant D_80144A38_1539E8;
extern s32 D_8013FD70_14ED20;
extern s32 D_8013FD74_14ED24;
extern s16 D_8013FD84_14ED34;
extern s32 D_8013FD88_14ED38;
extern f32 D_801408B4_14F864[7][11];
extern s32 D_801409E8_14F998;
extern s16 D_801409EC_14F99C;
extern const f32 D_801449E8_153998[1];
/* Distinct views preserve IDO's gear-state loads and stores at branch joins. */
extern s16 D_801409EC_Read;
extern s16 D_801409EC_Update;
extern s16 D_801409EC_Shift;
extern s16 D_801409EC_Next;

#endif
