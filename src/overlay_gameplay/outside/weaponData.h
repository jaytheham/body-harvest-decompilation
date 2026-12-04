#ifndef OVERLAY_GAMEPLAY_OUTSIDE_WEAPONDATA_H
#define OVERLAY_GAMEPLAY_OUTSIDE_WEAPONDATA_H

extern WeaponType weaponTable[]; // (US D_80145BE0_154B90) (src: GUESS, medium)
extern const WeaponType D_80145C10_154BC0;
extern const WeaponType D_801465B8_155568;
extern s32 D_80145BE8_154B98[][6];
extern const WeaponType D_801464C8_155478[];
extern Unk80146688 mapFocusPoints[];
extern s8 D_80146680_155630[];
#define D_80146688_155638 ((Unk80146688 (*)[0x20])mapFocusPoints) /* [currentLevel - 1][zone] */

#endif
