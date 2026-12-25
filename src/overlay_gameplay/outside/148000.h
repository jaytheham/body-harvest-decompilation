#ifndef OVERLAY_GAMEPLAY_OUTSIDE_148000_H
#define OVERLAY_GAMEPLAY_OUTSIDE_148000_H

/* Functions defined in 148000.c. */
void func_801390F4_1480A4(s16);
s32 func_80139150_148100(u8 arg0, u16 arg1);
s32 AddInventoryItem(s32, s16);
void func_801392FC_1482AC(s32);
s32 func_801393A0_148350(s32);
void func_80139460_148410();
void func_801394DC_14848C(void);
void func_8013958C_14853C(void);
void func_801396A8_148658(s32 arg0);
void GiveVehicleWeapon(void);
void InitAmmunition(void);
void func_80139B34_148AE4(void);
void func_80139BF8_148BA8(void);
void func_80139D58_148D08(void);
void func_8013A1CC_14917C(void);
void func_8013A218_1491C8(s16 arg0, s16 arg1, u8 arg2);
void func_8013A4C8_149478(s16 arg0, s16 arg1);
void func_8013A630_1495E0(void);
void func_8013A764_149714(u8);
void DrawHudWeapons(void);
void func_8013B004_149FB4(void);
void func_8013B054_14A004(void);
int CanCurrentVehicleUseWeapon(s16 arg0);
s32 EnsureSelectedWeaponValid(s32 arg0);
void UpdateWeaponSelection(void);
s32 func_8013B8C8_14A878(void);
void ModWeaponCrystalCollected(void);
s32 ModIsFlamethrowerUpgraded(void);

extern u8 D_100ADF0[];
extern s16 D_80140D40_14FCF0[];
extern u8 D_80140D68_14FD18[][3];
extern u8 D_80140D74_14FD24[][3];
extern HudWeaponItem hudWeaponItems[WEAPON_SLOT_COUNT]; // 0x801601B0
extern s32 D_801601CC;
extern s32 D_801601D0; // Current weapon index?
extern s32 D_801601D4;
extern s32 D_801601D8;
extern s32 D_801601DC;
extern s32 D_801601E0;
extern s32 D_801601E4;
extern s32 D_801601E8;

#endif
