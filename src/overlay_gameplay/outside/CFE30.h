#ifndef OVERLAY_GAMEPLAY_OUTSIDE_CFE30_H
#define OVERLAY_GAMEPLAY_OUTSIDE_CFE30_H

#include "core/FD80.h"

u8 CreateChunkTrailEffect(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4);
void CreateAlienKilledScoreEffect(s16 arg0, s16 arg1, s16 arg2, s16 arg3);
void func_800E1D48_F0CF8(u16 arg0, u8 arg1);
void func_800E1F70_F0F20(VehicleInstance *arg0);
void DrawNonZBufferedEffects(void);
u8 CreateJetStreamEffect(s16 arg0, s16 arg1, s16 arg2, s8 arg3, s8 arg4, s8 arg5);
void UpdateJetStreamEffect(s16 arg0, s16 arg1, s16 arg2, u8 arg3);
void StopJetStreamEffect(u8 arg0);
u8 CreateFlameJetEffect(s16 x, s16 y, s16 z, s8 vx, s8 vy, s8 vz);
s32 IsFlameJetEffect(u8 effect);
s32 IsFlameJetEmitting(u8 effect);
void UpdateFlameJetEffect(u8 effect, s16 x, s16 y, s16 z, s8 vx, s8 vy, s8 vz);
s32 FlameJetTouchesSphere(u8 effect, s16 x, s16 y, s16 z, s32 radius);
void func_800E24B8_F1468(u8);
s16 func_800CB19C_DA14C(s16, s16, s16, u8);
void UpdateBubbleEffect(s16, s16, s16, u8, s16, s32);
s32 CreateWaterDropletsEffect(s16 arg0, s16 arg1, s32 arg2, s16 arg3, s16 arg4, s16 arg5);
void CreateRadialSparksEffect(s16 arg0, s16 arg1, s16 arg2, s16 arg3, u8 arg4, u8 arg5, u8 arg6);
void KillPhotonEffect(u8 arg0);
void func_800D4A78_E3A28(s16 arg0);
void KillTripleSpinner(s16 arg0);
void KillMiniPhotonEffect(s16 arg0);
void KillFireBallEffect(s16 arg0);
void AddSpinnerTrailPoint(u8 arg0, s16 arg1, s16 arg2, s16 arg3, u8 arg4, u8 arg5, u8 arg6);
void UpdateSpinnerTrailEffect(u8 arg0);
s16 func_800D951C_E84CC(void *, s16, s16, s16, s16, s16, s16, s16);
void InitSpecialEffects(void);
void func_800E0764_EF714(s16 arg0);
void func_800E0AE0_EFA90(s16, s16, s16, u16);
void func_800E0D28_EFCD8(s16, s16, s16);
void func_800E3928_F28D8(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, s32 arg6, s16 arg7, u8 arg8);
void func_800E4CEC_F3C9C(AlienInstance *arg0, u8 arg1);
void func_800E52E8_F4298(s16, s16, s16, s16, s16, s16, u8);
void AddShield(u8, u8);
void DeleteShieldEntry(u8, u8);
s32 IsShieldActive(u8, u8);
void DisplayLasers(void);
void func_800E1C10_F0BC0(void);
// US func_800E2830_F17E0
void UpdatePrecipitation(void);
void func_800E520C_F41BC(void);
void func_800E5B78_F4B28(void);
void func_800E64B4_F5464(void);
void DisplayFXUnderWater(void);
void DisplayFXOnWater(void);
void func_800E72A0_F6250(void);
void func_800DC18C_EB13C(Vec3f *arg0, u8 *arg1, u8 *arg2, u16 arg3, u8 arg4);
void func_800DC5B8_EB568(Vec3f *arg0, f32 arg1, s8 arg2, s32 arg3);
void func_800D702C_E5FDC(s16 arg0, u8 arg1);
void CreateNukeEffect(s16, s16, s16, s16);
void StepNukePartKeyframe(s16, u8);
void UpdateNukeEffect(u8);
void func_800D3E3C_E2DEC(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, u8 arg6);
void func_800DFA98_EEA48(s8 arg0[][3]);
void func_800DA994_E9944(void);
void func_800DAA1C_E99CC(u8 arg0);
void func_800E049C_EF44C(s16 arg0, s16 arg1, s16 arg2);
void func_800E552C_F44DC(void);
void func_800CBD1C_DACCC(s16);
void func_800E75A0_F6550(s16 arg0, s16 arg1, s16 arg2);
void func_800C978C_D873C(void);
void func_800C1268_D0218(f32 arg0, f32 arg1, f32 arg2);
void CreateEffectInSlot(u8 arg0, u8 arg1, s32 arg2);
void CreateEffectUnit(u8 arg0, s32 arg1, s16 arg2, s32 arg3);
s16 AllocateEffectUnit(u8 arg0, s32 arg1);
s16 func_800C18D0_D0880(u8 arg0);
u8 AllocateDynamicEffect(u8 arg0);
void FreeDoubleEffectUnit(s16 arg0, u8 arg1, s32 arg2);
s16 AllocateDoubleEffectUnit(u8 arg0, s32 arg1);
void FreeEffectUnit(s16 arg0, u8 arg1, s32 arg2);
void func_800C2B90_D1B40(u8 arg0, u8 arg1);
s16 func_800D0614_DF5C4(s16 arg0, s16 arg1, s16 arg2, u16 arg3, u8 arg4, u8 arg5, u8 arg6, s32 arg7);
f32 GetOutsideVec3fMagnitude(Vec3f *arg0);
void func_800DAFCC_E9F7C(void);
void func_800C4CB8_D3C68(void);
void func_800CD7FC_DC7AC(u8 arg0);
void func_800DB350_EA300(void);
void ClearGenericFlatEffects(void);
u8 AllocateGenericFlatEffect(s16 arg0, s16 arg1, s16 arg2, u8 arg3, u16 arg4);
void SetGenericFlatEffectAlpha(u8 arg0, u8 arg1);
/* Word argument view for an already normalized particle ID. */
void func_800DDE1C_ECDCC_S32(s32 arg0, u8 arg1);
void SetGenericFlatEffectDelay(u8 arg0, u8 arg1);
s32 CreateGroupEffect(void *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4);
void func_800D9A8C_E8A3C(s16 arg0, s32 arg1, s16 arg2);
void func_800D9C60_E8C10(s16 arg0);
void func_800D9754_E8704(s16 arg0);
void func_800D3614_E25C4(u8 arg0);
s16 func_800D0DE4_DFD94(s16 arg0, s16 arg1, s16 arg2, u16 arg3, u8 arg4, u8 arg5, u8 arg6);
void func_800D9FF8_E8FA8(s16 arg0, s16 arg1);
void func_800D9704_E86B4(s16 arg0, s16 arg1, s16 arg2, s16 arg3);
void func_800D96B4_E8664(s16 arg0, s16 arg1, s16 arg2, s16 arg3);
void func_800D0F5C_DFF0C(s16 arg0, s16 arg1, s16 arg2, s16 arg3);
void func_800D0FE0_DFF90(s16 arg0, u16 arg1);
void func_800D1054_E0004(s16 arg0);
s32 CreateLightningEffect(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6);
void func_800D19DC_E098C(u8 arg0, u8 arg1);
void func_800DEF2C_EDEDC(s16 arg0, s16 arg1, s16 arg2, u8 arg3, u8 arg4);
void func_800DEB7C_EDB2C(u16 arg0, u8 arg1, s16 arg2);
void func_800DFA34_EE9E4(s16 arg0, s16 arg1, s16 arg2, u16 arg3, u8 arg4);
s16 CreateColoredExplosionEffect(s16 arg0, s16 arg1, s16 arg2, u16 arg3, u8 arg4);
s32 func_800DF9C8_EE978(s16 arg0, s16 arg1, s16 arg2, u16 arg3, u8 arg4, void *arg5);
s16 func_800DF038_EDFE8(s16 arg0, s16 arg1, s16 arg2, u16 arg3, u8 arg4, s8 *arg5);
void func_800DE9B8_ED968(s16 arg0, s16 arg1, s16 arg2, u8 arg3);
void func_800DEA08_ED9B8(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s8 arg4, s8 arg5, u8 arg6, u8 arg7, u8 arg8, u8 arg9, u8 arg10);
void func_800DA510_E94C0(s16 arg0, s16 arg1);
void func_800DABBC_E9B6C(void);
void UpdateGenericFlatEffects(void);
s16 func_800DA6F0_E96A0(s16 arg0, s16 arg1, s16 arg2, s16 arg3);
void func_800DA7CC_E977C(s16 arg0, s16 arg1);
s16 func_800C613C_D50EC(s16 arg0, s16 arg1, s16 arg2, u16 arg3, u8 *arg4);
void func_800D8FA0_E7F50(s16 arg0, s16 arg1, s16 arg2);
void FreeEffect(u8 arg0);
void FreeAllEffectUnits(u8 arg0, s32 arg1);
void KillSmokePuffUnit(s16 arg0, u8 arg1);
void CreateSmokePuffEffect(s16 arg0, s16 arg1, s16 arg2, u8 arg3, u8 arg4);
void ComputeOutsideBillboardAxes(void);
void UpdatePhotonEffect(s16 arg0, s16 arg1, s16 arg2, u8 arg3);
s32 CreatePhotonEffect(s16 arg0, s16 arg1, s16 arg2, u8 arg3, u8 arg4, u8 arg5);
s16 CreateLargeGlowingSparkEffect(s16 arg0, s16 arg1, s16 arg2);
s16 CreateTripleSpinner(s16 arg0, s16 arg1, s16 arg2, u8 arg3, u8 arg4, u8 arg5);
s16 CreateSmallEnergyBallEffect(s16 arg0, s16 arg1, s16 arg2);
s16 CreateJetEngineExhaustEffect(s16 arg0, s16 arg1, s16 arg2, s16 arg3);
s16 func_800DA260_E9210(s16 arg0, s16 arg1, s16 arg2);
s16 func_800DA450_E9400(s16 arg0, s16 arg1, s16 arg2, u8 arg3);
void UpdateRingWeaponBullet(s16 arg0, s16 arg1, s16 arg2, s16 arg3);
void UpdateTripleSpinner(s16 arg0, s16 arg1, s16 arg2, s16 arg3);
void UpdateMiniPhotonEffect(s16 arg0, s16 arg1, s16 arg2, s16 arg3);
void UpdateFireBallEffect(s16 arg0, s16 arg1, s16 arg2, s16 arg3);
s32 func_800C21F0_D11A0(s16 arg0, s16 arg1, s16 arg2, u8 arg3);
void DrawZBufferedEffects(void);
void DrawScreenFlash(void);
void func_800E614C_F50FC(s16 arg0, s16 arg1, s16 arg2, s16 arg3);
void func_800E6A38_F59E8(void);
void SetZBufferedEffectRenderState(void);
void func_800C927C_D822C(u8 arg0);
void func_800CF174_DE124(Vec3f *arg0, u8 arg1);
void SubtractOutsideVec3f(Vec3f *arg0, Vec3f *arg1, Vec3f *arg2);
void AddOutsideVec3f(Vec3f *arg0, Vec3f *arg1, Vec3f *arg2);
void NormalizeOutsideVec3f(Vec3f *arg0, Vec3f *arg1);
void MultiplyOutsideVec3fByScalar(f32 arg0, Vec3f *arg1, Vec3f *arg2);
void func_800CFD84_DED34(void);
void func_800E5538_F44E8(void);
void func_800D9C98_E8C48(s16 arg0, s16 arg1);
void func_800D9E38_E8DE8(s16 arg0, s16 arg1);
void SetGenericFlatEffectColor(u8 arg0, u8 arg1, u8 arg2, u8 arg3);
u8 func_800DEE5C_EDE0C(s16 arg0, s16 arg1, s16 arg2, u8 arg3, s8 arg4);
void CreateLightningWithImpactBubbleEffect(s16 arg0, s16 arg1, s16 arg2, u16 arg3, u8 arg4, u8 arg5, u8 arg6);
void func_800DA3A8_E9358(s16 arg0, s16 arg1);
void SetGenericFlatEffectSize(u8 arg0, u8 arg1);
void SetGenericFlatEffectFadeStep(u8 arg0, s8 arg1);
void SetGenericFlatEffectSteps(u8 arg0, s8 arg1, s8 arg2);
void SetGenericFlatEffectPosition(u8 arg0, s16 arg1, s16 arg2, s16 arg3);
void func_800DDF18_ECEC8(u8 arg0);
void CreateAlienSpawningBeamEffect(s16, s16, s16, s16, u8, u8, u8, u8);
void func_800E05B4_EF564(s16 arg0, s16 arg1, s16 arg2, s16 arg3);
void func_800CD0B0_DC060(u8 arg0);
void func_800DB714_EA6C4(void);
void func_800DBA9C_EAA4C(void);
void UpdateSparksEffect(u8 arg0);
void UpdateSmokeTrailEffect(u8 arg0);
void UpdateChunkTrailEffect(u8 arg0);
void func_800CD42C_DC3DC(u8 arg0);
void UpdateWaterJetEffect(u8 arg0);
void UpdateLightningEffect(u8 arg0);
void func_800C3E2C_D2DDC(void);
void func_800C4AA0_D3A50(void);
void func_800C6558_D5508(void);
void func_800C8294_D7244(void);
void func_800CCB60_DBB10(void);
void func_800CF948_DE8F8(void);
void func_800D0C00_DFBB0(void);
void func_800D25D0_E1580(void);
void func_800D2AB0_E1A60(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, u8 arg6, u8 arg7);
void func_800D36EC_E269C(void);
void func_800D80B4_E7064(void);
void func_800D90A4_E8054(void);
void func_800D9B54_E8B04(void);
// US func_800E2668_F1618
void InitPrecipitation(void);
s16 func_800CDB40_DCAF0(s16 arg0, s16 arg1, s16 arg2);
void func_800CDBF4_DCBA4(void);
void func_800CDD7C_DCD2C(s16 arg0);
void func_800DFBA8_EEB58(s16 arg0, s16 arg1, s16 arg2, u16 arg3, u8 arg4);
void func_800DAF24_E9ED4(u8 arg0);
u8 CreateSpurtEffect(s16, s16, s16, s8, s8, s8, u8, u16, u8, u8, u8, u8, u8, u8);
void func_800CA1B0_D9160(u8 arg0);
void UpdateSpurtEffect(u8 arg0);
s16 CreateExplosionChunk(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, u16 arg5, Gfx *arg6, u8 arg7);
void CreateBridgeExplosionChunks(void);
void func_800C80F0_D70A0(u16 arg0, u16 arg1, u16 arg2, s16 arg3);
void func_800C8184_D7134(s8 arg0, s8 arg1, s8 arg2, s16 arg3);
void func_800C820C_D71BC(s8 arg0, s8 arg1, s8 arg2, s16 arg3);
void SpawnChunkTrailParticle(s16 arg0, s16 arg1, s16 arg2, u8 arg3);
void func_800E093C_EF8EC(s16 arg0, s16 arg1, s16 arg2, u16 arg3);
s16 CreateBuildingFireAndSmokeRingEffect(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6, u8 arg7);
void func_800D25A4_E1554(s16 arg0);
void SpawnSparkParticle(u8 arg0, Vec3f *arg1, u8 arg2, u8 arg3);
void func_800C4900_D38B0(s16 arg0);
void CreateShieldWallRippleEffect(s16 arg0, s16 arg1, s16 arg2, u8 arg3, u8 arg4);
void CreateDirectionalSparksEffect(s16 arg0, s16 arg1, s16 arg2, s8 arg3, s8 arg4, s8 arg5, u8 arg6, u8 arg7, u8 arg8, u8 arg9, u8 arg10, u8 arg11, u8 arg12);
void CreateTntBurningWickAndExplosionEffect(s16 arg0, s16 arg1, s16 arg2, s16 arg3);
void func_800D9F60_E8F10(s32 arg0);
void func_800E5450_F4400(AlienInstance *arg0, s32 arg1);
s16 CreateColoredLightningWithContactSparkEffect(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5);
void CreateResonatorEffect(s16 arg0, s16 arg1, s16 arg2);
void func_800E35E0_F2590(u8);
void CreateWaterSplashEffect(s16 arg0, s16 arg1, u16 arg2, u8 arg3, u8 arg4, u8 arg5, u8 arg6);
void func_800DEADC_EDA8C(s16 arg0, s16 arg1, s16 arg2, s16 arg3);
s32 func_800C2274_D1224(s16, s16, s16, u8);
s16 StartFireEffect(s16, s16, s16, u16, u16, u8, u8, u8);
void MoveFireEffect(s16, s16, s16, s16);
void func_800E0E9C_EFE4C(s16, s16, u16);
void CreateExplosion(s16, s16, s16, s32);
// US func_800E2720_F16D0
void SetPrecipitationIntensity(s32 intensity);
u8 CreateSpinnerTrailEffect(s16, s16, s16, u8, u8, u8);
void func_800D9B14_E8AC4(s16 arg0, s16 arg1, s16 arg2, s16 arg3);
void func_800C8814_D77C4(void);
void func_800CDDE4_DCD94(void);
void SortEffectsByDistance(void);
void DrawGenericFlatEffects(void);
void func_800CB4F8_DA4A8(void);
void func_800C3300_D22B0(u8 arg0);
void func_800C25F8_D15A8(u8 arg0);
void func_800C5D14_D4CC4(u8 arg0);
void func_800CABC8_D9B78(u8 arg0);
void func_800CE6E8_DD698(u8 arg0);
void DrawLightningEffect(u8 arg0);
void DrawSpinnerTrailEffect(u8 arg0);
void func_800D7284_E6234(u8 arg0);
void func_800CC090_DB040(void);
void func_800CCD54_DBD04(void);
void func_800CF2E0_DE290(void);
void func_800D2ECC_E1E7C(void);
void func_800D45B4_E3564(void);
void func_800D4C10_E3BC0(void);
void DrawTripleSpinnerEffects(void);
void func_800D7870_E6820(void);
void func_800D8190_E7140(void);
void func_800D978C_E873C(void);
// US func_800E2ED4_F1E84
void DrawRain(void);
// US func_800E32C4_F2274
void DrawSnow(void);
void func_800C6D80_D5D30(void);
void func_800D10D0_E0080(void);
void func_800D5760_E4710(s16 arg0, u16 arg1, s16 arg2, s16 arg3, u8 arg4);
u8 CreateWaterJetEffect(s16, s16, s16, s16, s16, s16);
s32 AddWaterJetParticle(u8, s16, s16, s16, s16, s16, s16);

extern u8 D_100ACF0[];
extern u8 D_100AD70[];
extern u8 D_100AEF0[];
extern u8 D_100B0F0[];
extern u16 D_100B2F0[];
extern u16 D_100BCF0[];
extern u8 D_100BD00[];
extern u8 D_100C700;
extern u8 D_100D800[];
extern u16 D_100E280[];
extern u8 rainStreakTextures[][0x80]; // US D_100E480
extern u8 D_5039AB0[];
extern u8 D_5039EB0[];
extern u8 D_50474F0[];
extern u8 D_50494F0[];
extern Gfx D_504B640[];
extern u8 D_5055C00;
extern u32 D_8013DC80_14CC30[28];
extern EffectRgb D_8013DF80_14CF30;
extern u8 D_8013DF84_14CF34[];
extern u8 D_8013DFA8_14CF58[][3];
extern u8 D_8013E2EC_14D29C[8];
extern s32 D_8013E2F4_14D2A4[5];
extern s32 D_8013E308_14D2B8[5];
extern u8 D_8013E344_14D2F4;
void ModCreatePlasmaBolt(s16 x, s16 y, s16 z, s16 endX, s16 endY, s16 endZ, u8 index, s32 hit);
extern LaserEntry D_80152D00[64]; /* laser/beam effect pool (0x600 bytes) */
extern Unk800E614CFxSlot D_80153300[4];
extern Unk800E614CFxSlot D_80153300_slotView[4]; /* Same storage; separate compiler address view. */
extern u8 D_80153AB0; // Nuke in progress?
extern Vec3f D_80153AD0;
extern Unk80153AE0Entry D_80153AE0[];
extern EffectRgb D_8013E330_14D2E0[6];
extern u8 D_80153B80;
extern u8 D_80153B84;
extern u8 D_80153B87;
extern s16 D_80153B88;
extern Vec3f D_80153B90;
extern Vec3f D_80153BA0;
extern Vec3f D_80153BB8;
extern void *D_80153BC4;
extern f32 D_80153BC8;
extern u8 D_80153BCC;
extern s8 D_80153BCD;
extern s8 D_80153BCE;
extern PrecipitationParticle precipitationParticles[]; // US D_80153BD0
extern u8 precipitationSpawnTimer; // US D_8013E408_14D3B8
extern VehicleSpawnOffset D_8013DB10_14CAC0[4][23];
extern s8 precipitationSlant; // US D_80154080
extern EffectRgb precipitationTargetColor; // US D_80154082
extern EffectSlot D_80154088[]; // Special effects
extern EffectRgb precipitationColor; // US D_801541F0
extern EffectSlot D_801541F8[];
extern s16 D_8015420A;
extern u8 D_80154214;
extern s16 D_80154216;
extern u8 D_80154220;
extern s16 D_80154222;
extern s16 D_8015422E;
extern u8 D_80154238;
extern s16 D_8015423A;
extern u8 D_80154244;
extern s16 D_80154246;
extern s16 D_80154252;
extern s16 D_8015425E;
extern s16 D_8015426A;
extern s16 D_80154276;
extern s16 D_80154282;
extern s16 D_8015428E;
extern s16 D_8015429A;
extern s16 D_801542A6;
extern s16 D_801542B2;
extern s16 D_801542BE;
extern s16 D_801542CA;
extern s16 D_801542D6;
extern s16 D_801542E2;
extern s16 D_801542EE;
extern s16 D_801542FA;
extern u8 D_80154304;
extern s32 precipitationTargetCount; // US D_80154308
extern u8 D_8015430C;
extern s16 D_8015430E;
extern s16 D_80154310;
extern u8 D_80156ED8;
extern u8 D_80156ED9;
extern s16 D_80156EDA;
extern volatile s16 D_80156EDA_Draw;
extern Unk800311A0 D_80156EDC;
extern Unk800311A0 D_80156EE4;
extern EffectParticleConfig D_8013DFF4_14CFA4[15];
extern u32 D_8013E0C0_14D070[15];
extern EffectColorPalette D_8013E0FC_14D0AC;
extern u8 D_8013E06C_14D01C[0x3C];
extern UnkFC8E8Entry D_80156EF0[];
extern u8 D_80157530;
extern u8 D_80157531;
extern u8 D_80157532;
extern u8 D_80157533;
extern u8 D_80157534;
extern s16 D_80157536;
extern s16 D_80157538;
extern s16 D_8015753A;
extern u8 D_8015753C;
extern u8 D_80157540[];
extern u8 *D_80157560;
extern Gfx D_A003F40[];
extern EffectRgb D_8013E40C_14D3BC;
extern Gfx D_5033E00[];
extern RingPaletteTable D_8013E108_14D0B8;

void SendOutdoorDisplayList(OSMesgQueue *queue, OSMesg message, s32 flags);
void FadeSkyPalette(f32 lightFactor);
void SetTerrainFade(f32 scale);
void SetTerrainCombine(void);
void UpdateTerrainFade(void);
/* What UpdateChangedTerrainBaseColors needs of BF9C0.c's cached ring colors. */
typedef struct TerrainBaseColorPatch {
	u8 *indices;  /* cached color indices, indexStride bytes per row */
	u8 *rgb;      /* cached base colors, ringStride entries of 3 bytes per row */
	u32 *stamps;  /* ring color stamps, ringStride per row */
	s32 indexStride, ringStride;
	s32 first, rows, columns, x, z, top, left, size;
} TerrainBaseColorPatch;
void UpdateChangedTerrainBaseColors(TerrainBaseColorPatch *patch);
typedef struct TerrainBaseColorShift {
	u8 *indices;  /* cached color indices of the old window, indexStride bytes per row */
	u8 *rgb;      /* cached base colors, ringStride entries of 3 bytes per row */
	s32 indexStride, ringStride;
	s32 oldX, oldZ, x, z, size;
} TerrainBaseColorShift;
s32 ShiftTerrainBaseColors(TerrainBaseColorShift *shift);

/* The terrain visibility cache of BF9C0.c. A slot is 0 when not tested yet, otherwise 1 plus the
 * result, so 1 marks a patch as not visible. */
#define RETAIL_TERRAIN_RING_SIZE 19
#define TERRAIN_MAX_WIDTH (RETAIL_TERRAIN_RING_SIZE * TERRAIN_DISTANCE_MAX)
#define TERRAIN_MAX_PATCH (TERRAIN_MAX_WIDTH + 1)
#define TERRAIN_MAX_BLOCKS ((TERRAIN_MAX_WIDTH + 6) / 4)
typedef struct TerrainVisibilityGrid {
	s16 eyeX, eyeZ, yaw;
	u16 cone;
	s16 scrollX, scrollZ, mapX, mapZ;
	u8 ringSize;
	/* Each patch has one parent and at most sixteen single-tile tests. */
	u8 patches[TERRAIN_MAX_BLOCKS][TERRAIN_MAX_BLOCKS][17];
} TerrainVisibilityGrid;
extern TerrainVisibilityGrid terrainVisibilityGrid;
extern s32 sTerrainPatchSize;
void prepareTerrainVisibility(void);
void PrepareTerrainVisibilityInArena(void);

/* The terrain tiles to draw, in a list per texture (BF9C0.c). */
#define TERRAIN_PALETTE_COUNT 16
#define TERRAIN_TEXTURES_PER_PALETTE 8
typedef struct {
	s16 next;
	u16 vertex;
	u16 flags;
} TerrainDrawTile;

typedef struct {
	s16 first;
	s16 last;
} TerrainTextureBatch;

typedef struct {
	TerrainTextureBatch batches[TERRAIN_PALETTE_COUNT][TERRAIN_TEXTURES_PER_PALETTE];
	TerrainDrawTile *tiles;
	s32 tileCount;
	s32 roadCount;
	s32 roadLimit;
} TerrainDrawQueue;
void DrawTerrainTextureBatches(TerrainDrawQueue *queue, Vtx *vertices);
void DrawUnhiddenArenaTerrain(TerrainDrawQueue *queue, Vtx *vertices);

#define ARENA_MAP_SIZE 96 /* tiles, a multiple of 32 */
/* What PrepareTerrainVisibilityInArena knows of the boss arena. */
typedef struct ArenaMap {
	s32 generation; /* sceneryScanGeneration of the last frame that used the map */
	u8 level;       /* currentLevel it was made for, or 0 */
	u8 rim;         /* height of the lowest way out, in map units of 32, or 0 for none */
	u8 x, z;        /* tile of the map's corner, a multiple of 4 */
	u8 marked;      /* the visibility cache has blocks marked as hidden */
	u32 inside[ARENA_MAP_SIZE][ARENA_MAP_SIZE / 32]; /* corners that a flood below the rim reaches */
	u32 hidden[ARENA_MAP_SIZE / 4]; /* 4x4 blocks that cannot be seen over the rim, a bit each */
} ArenaMap;
extern ArenaMap arenaMap;

/* What FadeSkyPalette last read and wrote. */
typedef struct SkyFade {
	f32 lightFactor;
	s32 half;
	u32 source, result;
} SkyFade;
extern SkyFade skyFade;

/* Lock-on aiming on foot (CFE30.c): tap R to lock on to the alien ahead, and again to let go. */
typedef struct LockOn {
	AlienInstance *target; /* NULL when not locked on */
	s32 frame;             /* D_80052A8C of the last on-foot update */
	u8 targetType;         /* the target's typeIndex: another one means its slot was reused */
	u8 heldUpdates;        /* updates that R has been held for, up to LOCK_ON_TAP_UPDATES + 1 */
	u8 backpedal;          /* the legs face away from the way the player moves */
	s16 facing;            /* where the player's upper body and gun point */
	s16 twist;             /* facing relative to the legs (VehicleInstance.direction) */
	s16 moveDirection;     /* the way the player moves */
	f32 armsWeight;        /* how much of the arms' own animation to show, 0 to 1 */
	Unk80157600 arms;      /* the aiming or shooting animation, shown above the waist */
	u64 armsFrames[2][0xE58 / 8]; /* its keyframes; the ROM reads need 8-byte alignment */
} LockOn;
extern LockOn lockOn;
void UpdatePlayerOnFoot(VehicleInstance *player, OSContPad *pad);
void MovePlayerByAnimation(VehicleInstance *player);
void UpdateAimReticle(void);
void UpdateOnFootCameraYaw(CameraState *camera);
void DrawPlayerJoints(AnimChannelState *channels, s32 count);
/* The size of each building model and of the solid box inside it (tools/building_bounds.py). */
typedef struct BuildingBounds {
	u32 model;
	s16 minX, maxX, minZ, maxZ, minY, maxY; /* of the model and the damaged model */
	s16 solidMinX, solidMaxX, solidMinZ, solidMaxZ, solidTop; /* all 0 without a solid box */
} BuildingBounds;
#define BUILDING_BOUNDS_COUNT 110
extern const BuildingBounds buildingBounds[BUILDING_BOUNDS_COUNT];

/* FindDrawnBuildings (CFE30.c): the buildings in view that are not wholly behind others. */
typedef struct HiddenBuilding {
	f32 nearest;          /* depth of its nearest corner */
	f32 left, right, top; /* of its bounds, on a screen at a depth of 1 */
	s16 index;            /* in buildingInstances */
	s16 state;            /* HIDDEN_FIXED, HIDDEN_PLACED or HIDDEN_OFF_SCREEN */
} HiddenBuilding;
/* The upright rectangle that stands for the solid part of a building. */
typedef struct HiddenSolid {
	f32 farthest; /* depth of its farther side */
	f32 left, leftTop, right, rightTop;
} HiddenSolid;
typedef struct HiddenBuildings {
	u32 drawn[8];         /* a bit for each building to draw */
	u8 boundsOfType[32];  /* the row of buildingBounds last found for each building type */
	u8 byNearest[64], byFarthest[64]; /* indexes into the arrays below, in order of depth */
	HiddenBuilding buildings[64];
	HiddenSolid solids[64];
	f32 skyline[64];
} HiddenBuildings;
extern HiddenBuildings hiddenBuildings;
void FindDrawnBuildings(BuildingInstance *building, s32 minX, s32 minZ, s32 extra, s32 near1, s32 near2, s32 near3);

/* Running the game's logic at 20 Hz whatever the frame rate (end of CFE30.c), for the frame loop in 7F220.c. */
/* The HUD part of the last tick's display lists: from after the scene to the end of the text. */
typedef struct {
	Gfx *start;
	Gfx *end;
	Gfx *lineStart;
	Gfx *lineEnd;
	Vtx *vertexStart;
	Vtx *vertexEnd;
	Mtx *matrixStart;
	Mtx *matrixEnd;
	s32 count;     /* commands from start and lineStart */
	s32 lineCount;
	Gfx *copy; /* both lists, unmodified, at the end of the same frame's display list memory; NULL if not kept */
	u8 *frame;
	s32 frameIndex;
} HudReplay;
#define MAX_TICKS_PER_FRAME 3 /* slower than this, the game slows down */
extern HudReplay hudReplay;
extern s32 sceneTicks;   /* ticks that the scene being drawn stands for: 0 when the last tick's is drawn again */
extern s32 sceneSkipped; /* this tick's scene is not drawn */
extern s32 tickRanScene; /* the last tick was in a mode that draws the scene, and ran no frames of its own */
extern s32 tickLead;
extern s32 tickClockReset;
extern s32 effectUpdates;
extern f32 poseLag;      /* ticks of movement that effects are ahead of the scene being drawn: they go back by their velocity */
s32 GetPoseLagStep(s32 step);
extern s32 poseWeight;
extern s32 posesValid;
s32 TickUnits(void);
s32 IsTickedMode(void);
s32 CountDueTicks(void);
void SampleTickInput(void);
void BeginScenePoses(void);
void EndScenePoses(void);
s16 *GetTickPosition(VehicleInstance *vehicle);
void RoundPlayerPosition(VehicleInstance *vehicle);
void MarkHudStart(void);
void DrawTickText(void);
void KeepHudForRedraw(void);
void ReplayHud(void);
s32 CanRedrawScene(void);

#endif
