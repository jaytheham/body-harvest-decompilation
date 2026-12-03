#ifndef OVERLAY_GAMEPLAY_INSIDE_167C90_H
#define OVERLAY_GAMEPLAY_INSIDE_167C90_H

/* Functions defined in 167C90.c. */
void func_8007FBD0_167C90(void);
void func_8007FC74_167D34(void);
void func_80080168_168228(u16 arg0, u16 arg1, u16 arg2);
void func_80080190_168250(Vec3f *arg0, Vec3f *arg1, s16 arg2, s16 arg3, f32 arg4);
void CameraFocusOnNpc(void);
void CameraTrackPlayerEnteringExitingRoom(void);
void func_80080770_168830(void);
void func_800808AC_16896C(void);
void func_800808BC_16897C(void);
void func_800808D0_168990(void);
void CameraTrackPlayer(void);
void func_80080E28_168EE8(void);
void func_80080FD8_169098(void);
s32 func_800811DC_16929C(s16 arg0, s32 arg1);
s32 func_800813B4_169474(s16 arg0, s16 arg1, f32 arg2);
void func_80081764_169824(void);
void func_80081A18_169AD8(Unk169EC8Entry *arg0);
void func_80081A24_169AE4(void);
void func_80081AA8_169B68(void);
void func_80081B58_169C18(void);
void func_80081E08_169EC8(s16 arg0);
void func_80081E90_169F50(s16 arg0, s16 arg1, s16 arg2);
void func_8008247C_16A53C(void);
void func_80082AA0_16AB60(void);
void func_80082B04_16ABC4(void);
void func_80082B50_16AC10(void);

// AI - Interior camera render distance threshold
extern f32 D_8008DDF0_175EB0;
// AI - Interior camera constants (room render distance / view thresholds)
extern f32 D_8008DDF4_175EB4;
extern f32 D_8008DDF8_175EB8;
extern f32 D_8008DDFC_175EBC;
extern f64 D_800A4F28_18CFE8;
extern f64 D_800A4F30_18CFF0;
extern s16 D_800E7390;
extern s32 D_800E7398;
extern s32 D_800E739C;
extern s32 D_800E73A0;
extern s32 D_800E73A4;
extern s16 D_800E73A8;
extern s32 D_800E73AC;
extern f32 D_800E73B0;
extern Vec3f D_800E73B8;
extern Vec3f D_800E73C8;
extern s32 D_800E73D4;
extern u16 D_800E73D8;
extern u16 D_800E73DA;
extern s16 D_800E73DC;
extern u8 D_800E73DE;
extern s16 D_800E73E0; // indoorCameraYaw
extern s16 D_800E73E4; // indoorCameraPitch
extern f32 D_800E73E8;
extern Vec3f D_800E73F0;
extern Vec3f D_800E7400;
extern s32 D_800E742C;
extern Vec3f D_800E7430;
extern s16 D_800E744C;
extern s16 D_800E744E;
extern s16 D_800E7450;
extern Vec3f D_800E7458;
extern s32 D_800E7464;
extern s16 D_800E7468;
extern s16 D_800E746A;
extern s32 D_800E746C;
extern s16 D_800E7470;
extern s16 D_800E7472;
extern f32 D_800E7474;
extern f32 D_800E7478;
extern s16 D_800E747C;
extern s32 D_800E7480;
extern s16 D_800E7484;
extern u8 D_800E7486;
extern Unk169EC8Entry *D_800E7488;

#endif
