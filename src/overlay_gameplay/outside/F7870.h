#ifndef OVERLAY_GAMEPLAY_OUTSIDE_F7870_H
#define OVERLAY_GAMEPLAY_OUTSIDE_F7870_H

Gfx* StripModelToBones(s32 arg0, s32 arg1);
void GenerateVehicleShadow(void);
void SetupForShadows(void);
s32 func_800E95BC_F856C(s32 arg0, s32 arg1, s32 arg2);
s16 func_800E9868_F8818(s16 arg0, s16 arg1);
void func_800E988C_F883C(AlienInstance *arg0, AlienType *arg1, const s16 *groundY);
void StopDrawingShadows(void);
void DisplayVehicleShadows(void);

extern Gfx outsideViewportPhysical[];
extern u8 D_5000000[];
extern u8 D_5030BA0[];
extern u8 D_5030CE8[];
extern u8 D_5030E30[];
extern u8 D_5030F18[];
extern u8 D_5030FF8[];
extern u8 D_50310D8[];
extern s32 D_801575A0;
extern void *D_801575A4;
extern s32 nextShadowVehicleType;
extern u8 D_802C4080[];
extern Gfx D_802C9480[];
extern Gfx D_802C9EA8[];

#endif
