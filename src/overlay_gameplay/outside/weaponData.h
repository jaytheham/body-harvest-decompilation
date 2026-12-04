#ifndef OVERLAY_GAMEPLAY_OUTSIDE_WEAPONDATA_H
#define OVERLAY_GAMEPLAY_OUTSIDE_WEAPONDATA_H

typedef struct { s16 f0; s16 f1; u32 p; } WeaponRefEntry;

extern WeaponType weaponTable[]; // (US D_80145BE0_154B90) (src: GUESS, medium)
extern const WeaponType D_80145C10_154BC0;
extern const WeaponType D_801465B8_155568;
extern s32 D_80145BE8_154B98[][6];
#define D_80146492_155442 ((s16 *)((u8 *)weaponTable + 0x8B2))
extern const WeaponType D_801464C8_155478[];
extern const WeaponRefEntry mapFocusPoints[];
extern s8 D_8014667F_15562F[];
extern s8 D_80146680_155630[];
extern Unk80146688 D_80146688_155638[][0x20];

#endif
