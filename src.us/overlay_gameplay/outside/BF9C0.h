#ifndef OVERLAY_GAMEPLAY_OUTSIDE_BF9C0_H
#define OVERLAY_GAMEPLAY_OUTSIDE_BF9C0_H

void func_800B1814_C07C4(u8 arg0, u8 arg1, u8 *arg2);
void func_800B2CF0_C1CA0(u8 *arg0, u8 *arg1, u8 *arg2);
s32 ClipLineToShieldWalls(s16, s16, s16, s32 *, s32 *, s32 *, u8 *);
s32 func_800B0C4C_BFBFC(s32, s32);
void SetCurrentShieldWallBounds(void);
s32 IsPositionOutsideCurrentStageShieldWall(s32, s32, s32); // AI - nonzero when the point is outside the current stage shield wall bounds or overlaps one of its two sub-regions, always 0 when D_80052ACA is 2 (read from the code)
s32 func_800BD688_CC638(s16 targetX, s16 targetY, s16 targetZ, VehicleInstance *vehicle);
s16 GetShieldWallPushbackAngle(s32, s32, s32, s32);
s32 func_800B0F20_BFED0(s32, s32);
void func_800B165C_C060C(s32);
void func_800B1A68_C0A18(Vec2_S16 *arg0, Vec2_S16 *arg1, EffectRgb *arg2);
void func_800B31FC_C21AC(s8, s8);
s32 func_800B325C_C220C(s8, s8, u16);
u16 func_800B325C_C220C_U16(s8, s8, u16);
void func_800B32AC_C225C(u16 *);
s32 func_800B345C_C240C(u8, u8, u8 *, u8);
/* Discarded-return view for an already byte-range second coordinate. */
void func_800B345C_C240C_S16(u8 arg0, s16 arg1, u8 *arg2, u8 arg3);
#ifdef OUTSIDE_BF9C0_FUNCTIONS
#pragma weak func_800B345C_C240C_S16 = func_800B345C_C240C
#endif
void func_800B4050_C3000(u8, u8, u8 *, u8);
void func_800B415C_C310C(s16, s16);
void func_800B41C8_C3178(u8, u8, u8*, u8);
void func_800B8C2C_C7BDC(s16, s16, s32);
void func_800B5090_C4040(Vtx **, s32);
void func_800B604C_C4FFC(Vtx *, s16, s16, s16, s16, u16, u8);
void func_800B753C_C64EC(void);
void func_800B879C_C774C(void);
void func_800B9AC8_C8A78(void);
void func_800B2854_C1804(Unk80152B80 *arg0, u8 *arg1, s16 arg2, s16 arg3);
void func_800B9954_C8904(u8);
void func_800B99A8_C8958(Vec2_S16 *arg0, s16 arg1, s16 arg2, u8 arg3, u8 *arg4, s16 arg5, s16 arg6, u16 arg7);
void func_800BD20C_CC1BC(void);
void CloseCurrentLevelGates(void);
void ClearDynamicLightBuffer(void);
void DrawTileBuffer(u8 arg0);
void DrawVtxBufferWater(u8 arg0, s32 arg1);
void DrawShieldWalls(void);
void DisplayGates(void);
void func_800BD8B8_CC868(void);
void func_800BDDA0_CCD50(void);
void func_800BDDB4_CCD64(void);
void func_800BDDCC_CCD7C(void);
void func_800BE5C0_CD570(void);
s16 func_800BA4DC_C948C(s16, s16, s16);
void func_800BECE0_CDC90(void);
void func_800BECF0_CDCA0(void);
void func_800BED0C_CDCBC(void);
void func_800BED24_CDCD4(void);
void func_800BED30_CDCE0(void);
s32 func_800B9228_C81D8(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4);
s32 func_800B93AC_C835C(s16 arg0, s16 arg1, s32 arg2, s16 arg3, s32 arg4, s32 arg5);
void func_800B2354_C1304(s16 *arg0, u8 *arg1, s16 arg2, s16 arg3);
void func_800BC760_CB710(s16 arg0, s16 arg1, s16 arg2, u8 arg3, s16 arg4);
void func_800B8F30_C7EE0(s16, s16, u8);
s32 func_800BC5DC_CB58C(s16 arg0);
s32 func_800B84D0_C7480(s16 arg0, s16 arg1);
s32 func_800B84D0_C7480_4Args(s16 arg0, s16 arg1, s32 arg2, s32 arg3);
void func_800B8D80_C7D30(s16 arg0, s16 arg1, s16 arg2, s32 arg3);
s32 func_800B85CC_C757C(s16 arg0, s16 arg1);
s32 func_800B0A10_BF9C0(s32, s32, s16, s16);
void func_800B33BC_C236C(s32 arg0);
s32 func_800B0A88_BFA38(s32 arg0, s32 arg1);
void func_800B316C_C211C(s8 arg0, s8 arg1, u16 arg2, u8 arg3);
void func_800C0678_CF628(void);
s32 func_800C0D1C_CFCCC(s16 arg0, s16 arg1, s32 arg2);
s32 func_800B960C_C85BC(s16 arg0, s16 arg1, u16 arg2, u16 arg3);
s32 func_800B5EE4_C4E94(u16 arg0, Vtx *arg1, u32 arg2, u8 arg3, u8 arg4, s32 arg5);
void func_800BC2F8_CB2A8(s16, s16);
void openCurrentStageGate(void);
void func_800B42B0_C3260(s32);
void func_800B4660_C3610(s32);
void func_800B49A4_C3954(s32);
void func_800B4D4C_C3CFC(s32);
void func_800B91C8_C8178(s16 arg0, s16 arg1, s32 arg2);

#endif
