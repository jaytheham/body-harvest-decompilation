#ifndef OVERLAY_GAMEPLAY_OUTSIDE_B49C0_H
#define OVERLAY_GAMEPLAY_OUTSIDE_B49C0_H

PowerupItem *func_800A5A10_B49C0(void);
void func_800A5BD0_B4B80(s32 arg0);
void func_800A5D3C_B4CEC(void);
void func_800A5EE8_B4E98(u8);
void func_800A5F24_B4ED4(s32 arg0);
void func_800A6020_B4FD0(s16 arg0);
void func_800A68CC_B587C(void);
void func_800A6FD4_B5F84(void);
void DisplayBeacons(void);
void func_800A7B84_B6B34(s32 beaconX, s32 beaconZ);
void func_800A7C6C_B6C1C(void);
void func_800A854C_B74FC(void);
void func_800A8A68_B7A18(s16, s16, s16, s32);
s32 func_800A8E18_B7DC8(u32);
void GiveDelayedPowerUps(void);
void func_800A92B0_B8260(void);

extern Gfx D_5046250[];
extern Gfx D_5046470[];
extern Gfx D_50468F0[];
extern u8 D_8013D894_14C844; // Beacon warp destination
extern PowerupItem powerupItems[0x10]; // pool with 16 slots for pickup items like big/small hearts and alpha 1 ammo (was D_8014F6D0, src: GUESS, high)
extern s32 D_8014F7F4;
extern Unk80052B40 D_8014F7F8;
extern s16 D_8014F7FA;
extern u8 D_8014F7FE;
extern s32 D_8014F800;
extern s32 D_8014F804;
extern s16 D_8014F80A;
extern s16 D_8014F80C;
extern s32 D_8014F810;
extern s16 D_8014F812;
extern LevelBeaconData D_8013D898_14C848;
extern EffectRgb D_8013D8B0_14C860;

#endif
