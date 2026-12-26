#ifndef OVERLAY_GAMEPLAY_OUTSIDE_1312D0_H
#define OVERLAY_GAMEPLAY_OUTSIDE_1312D0_H

void func_80123E90_132E40(VehicleInstance *arg0, s16 arg1);
Unk80259D90 *func_80125D70_134D20(s16, s16, s16, s32 *, s32 *, s32 *, f32 *);
s32 func_80126268_135218(s16, s16, s16, s32 *, s32 *, s32 *, s32, s32);
s32 func_8012E114_13D0C4(s16, s16, s16);
s32 GetSquaredDistanceToLine(s64, s64, s64, s64, s64, s64);
void func_80126B80_135B30(void *, s32, s32, s32, s32 *, s32 *, s32 *);
s32 func_80127C08_136BB8(void *, s16, s16, s16, s16, s16, s16, s32 *);
void func_80124D60_133D10(void);
void func_801238DC_13288C(s16);
void func_80124170_133120(s16, s16, s16, s32, s32, void *);
void func_80124C40_133BF0(EntityInstance *, s32, s16, s16);
void func_80124BA8_133B58(void);
int func_8012235C_13130C(Unk8004D0F8 *);
void func_80128504_1374B4(AlienInstance *arg0, s32 arg1, s32 *arg2, s32 *arg3, s32 *arg4);
void func_80124B5C_133B0C(s16, s16, s16, s32, s32);
Projectile *func_80129354_138304(EntityInstance *, s32, s32, s32, s32);
void ResetFlamethrower(void);
void UpdateFlamethrower(void);
Projectile *func_80129864_138814(EntityInstance *, s32, s32, s32, s32);
void func_8012B26C_13A21C(void);
void func_8012D808_13C7B8(s32);
void func_8012D824_13C7D4(void);
void func_8012D84C_13C7FC();
void func_8012E258_13D208(void);
s32 func_801223B0_131360(EntityInstance *arg0, s16 arg1, s16 arg2, s16 arg3);
void func_80122524_1314D4(EntityInstance *arg0, s16 arg1, s16 arg2, s16 arg3);
s16 func_801225C4_131574(Projectile *arg0);
void func_80123AC4_132A74(VehicleInstance *arg0);
s32 func_8012D700_13C6B0(u8 arg0, u16 arg1, s16 arg2, s16 arg3, s16 arg4, s32 arg5, s32 arg6, s32 arg7, s16 arg8, s16 arg9, s16 arg10, void *arg11, void *arg12);
void func_8012D684_13C634(s32 arg0);
void func_8012E1F8_13D1A8(s32 arg0, s32 arg1);
s32 func_8012DDA8_13CD58(s16 arg0, s16 arg1, s16 arg2, s16 arg3, void *arg4, s32 arg5, s32 *arg6);
s32 func_8012DF90_13CF40(Unk8015FAD0 *arg0, void *arg1, s32 arg2);
void func_80128288_137238(VehicleInstance *arg0, s16 arg1, s16 arg2, s16 arg3);
void func_80128428_1373D8(AlienInstance *arg0, s16 arg1, s16 arg2, s16 arg3, s32 *arg4, s32 *arg5, s32 *arg6);
void func_8012B21C_13A1CC(void);
void func_80124118_1330C8(VehicleInstance *arg0, s16 arg1);
void func_80125CA0_134C50(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
void func_80127D88_136D38(BuildingInstance *arg0, VehicleInstance *arg1, s16 arg2, s16 arg3, s16 arg4, s32 arg5, s32 arg6, s32 arg7);
void func_8012E204_13D1B4(s16 arg0, s32 arg1);
void func_80128E48_137DF8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
void func_80128650_137600(Projectile *arg0, s32 arg1);
Projectile *func_801226F8_1316A8(VehicleInstance *arg0, WeaponType *arg1, s16 arg2, s16 arg3, s16 arg4, f32 arg5, f32 arg6, f32 arg7);
void func_801236F0_1326A0(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5);
void func_8012B150_13A100(s32 arg0, s32 arg1, Vec3s *arg2, s32 arg3);

extern AlienInstance *D_80140AB0_14FA60[];
extern AlienInstance *D_80140AC4_14FA74;
extern s32 D_80140AC8_14FA78;
extern u32 D_80140AD8_14FA88[24];
extern ProjectileTrailColors D_80140B44_14FAF4[4];
extern EffectRgb D_80140B7C_14FB2C[12];
extern s16 D_80158F84;
extern s16 D_80159220[];
extern Projectile D_8015EB90[64];
extern Unk8015F790 D_8015F790[16]; // Projectile trails?
extern Unk8015F9D0 D_8015F9D0;
extern Unk8015F9D0 CollisionHitRecord; /* Linker alias of D_8015F9D0. */
extern s32 D_8015F9E4;
extern s32 D_8015F9E8;
extern s16 D_8015F9F8[8][4];
extern s16 D_8015FA38;
extern Vec3s D_8015FA40[24];
extern AlienType D_802566E8; // aliases alienTypes[1]
extern AlienType D_80256750; // aliases alienTypes[2]
extern AlienType D_80256DD0; // aliases alienTypes[18]
extern u8 D_D03E780[];
extern const f64 D_801451B8_154168[1];

/* Changes whenever the D_80259D90 slots func_80125D70_134D20 looks for may have changed:
 * at the start of each outdoor frame and on each write of a slot's unk0. */
extern s32 sceneryScanGeneration;
/* The slots found, highest first. Call RefreshSceneryList before reading them. */
extern s32 sceneryListCount;
extern u8 sceneryList[0x96];
void RefreshSceneryList(void);

#endif
