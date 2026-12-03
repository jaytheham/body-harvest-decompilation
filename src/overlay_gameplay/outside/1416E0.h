#ifndef OVERLAY_GAMEPLAY_OUTSIDE_1416E0_H
#define OVERLAY_GAMEPLAY_OUTSIDE_1416E0_H

/* Functions defined in 1416E0.c. */
s16 func_80132730_1416E0(s32 arg0, s32 arg1);
void func_80132740_1416F0(CameraState *arg0);
void func_80132980_141930(CameraState *arg0, Unk80052B2C *arg1);
void func_801330E4_142094(CameraState *arg0);
void func_80133260_142210(CameraState *arg0);
void func_80133288_142238(CameraState *arg0);
void func_801333D0_142380(CameraState *arg0);
void func_801336CC_14267C(CameraState *arg0, Vec3f *arg1);
void func_80133934_1428E4(CameraState *arg0);
void func_80133A54_142A04(CameraState *arg0);
void func_80133C9C_142C4C(Vec3f *arg0, Vec3f *arg1, void *arg2, s16 arg3, u32 arg4, s32 arg5, s16 arg6);
extern void func_80133E94_142E44(s32 arg0);
void func_80133EBC_142E6C(CameraState *arg0);
void func_80133F28_142ED8(CameraState *arg0);
void func_801343D8_143388(CameraState *arg0);
void func_8013493C_1438EC(CameraState *arg0, Unk80052B2C *arg1);
void func_80134CCC_143C7C(CameraState *arg0, Unk80052B2C *arg1);
void func_80134D44_143CF4(CameraState *arg0);
void func_801351DC_14418C(CameraState *arg0);
void func_80135380_144330(CameraState *arg0);
void func_801354C0_144470(CameraState *arg0);
void func_80135630_1445E0(CameraState *arg0);
void func_801356F4_1446A4(CameraState *arg0);
void func_801357EC_14479C(CameraState *arg0);
void func_801358E8_144898(CameraState *arg0, s16 arg1, s16 arg2);
void func_80135CB8_144C68(void);
void func_80135D08_144CB8(f32, s16, s16, s16);
void func_80135D44_144CF4(s32, s32, s32, f32);
void func_80135F0C_144EBC(void);
void func_80136198_145148(s32 arg0);
s16 func_801361A4_145154(CameraState *arg0);
void func_80136214_1451C4(CameraState *arg0);
void DisplaySignposts(void);
void func_80136B50_145B00(s32 arg0, s16 arg1);

void func_80135D44(s32, s32, s32, f32);

extern Gfx D_504D1D0[];
extern s32 D_801600F0;
extern Vec3f D_801600F8;
extern s16 D_80160104;
extern Vec3f D_80160108;
extern s32 D_80160114;
extern s16 D_80160118;
extern s16 D_8016011A;
extern f32 D_8016011C;
extern f32 D_80160120;
extern f32 D_80160124;
extern f32 D_80160128;
extern CameraInterpolationStep D_8016012C;
extern f32 D_80160130;
extern CameraInterpolationStep D_80160134;
extern CameraInterpolationStep D_80160138;
extern s32 D_8016013C;
extern s32 D_80160140;
extern s16 D_80160144;
extern s16 D_80160146;
extern s16 cameraRotationVelocity; // AI - cameraRotationVelocity: on-foot camera turn from C-LEFT and C-RIGHT, ramps 320 to 1024 (measured) (was D_80160148, src: TRACE, high)
extern s8 vehicleCameraViewIndex; // AI - vehicleCameraViewIndex 0-7: one C-LEFT or C-RIGHT tap is one step (measured) (was D_8016014A, src: TRACE, high)
extern s32 D_8016014C;
extern s32 D_80160154;
extern s32 D_80160158;
extern s16 D_8016015C;
extern u8 D_8016015E;
extern const CameraFadeScale D_801456E8_154698;
extern const CameraFadeScale D_801456F0_1546A0;
extern s8 D_8016015F;
extern s32 D_80160160;
extern s16 D_80160164;
extern s16 D_80160166;
extern s16 D_80160168;
extern f32 D_80160170;
extern f32 D_80160174;
extern f32 D_80160178;
extern s32 D_8016017C;
extern s32 D_80160180;
extern s16 D_80160184;
extern s32 D_80160188;
extern s32 D_80160190;
extern f32 viewEyeQuarterUnits; // AI - viewEyeQuarterUnits: the eye in quarter world units, what guLookAt is given (read) (was D_80160194, src: GUESS, medium)
extern f32 D_80160198;
extern f32 D_8016019C;
extern f32 viewTargetQuarterUnits; // AI - viewTargetQuarterUnits: the look-at point in quarter world units (read) (was D_801601A0, src: GUESS, medium)
extern f32 D_801601A4;
extern f32 D_801601A8;

#endif
