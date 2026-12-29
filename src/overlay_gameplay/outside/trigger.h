#ifndef TRIGGER_H
#define TRIGGER_H

/* Functions defined in trigger.c. */
void func_800AE2C0_BD270(void);
void func_800AE3AC_BD35C(Unk80222A78 *arg0);
s32 AddTrigger(Unk80222A78 *);
void func_800AE588_BD538(void);
void func_800AE6CC_BD67C(void);
void func_800AEC34_BDBE4(void *arg0);
s32 ModCanGetWaveExtra(u8 type); // Mod
u8 func_800AEE5C_BDE0C(s16, s16, u8, u8);
void func_800AF0C0_BE070(s16, s16, u8);
void func_800AF1F8_BE1A8(s16, s16, u8);
void func_800AF348_BE2F8(s32);
void SetWaveFailed(s32 arg0);
void OnHarvesterWaveKilled(Unk80222A78 *arg0);
void func_800AF764_BE714(s16 arg0);
void func_800AF9C0_BE970(Unk80222A78 *);
void func_800AFA98_BEA48(Unk80222A78 *);
void func_800AFB38_BEAE8(s16, s16, s32, s32, s32);
void QueueMutantSpawn(s16, s16);
void func_800AFD48_BECF8(Unk80222A78 *);
void func_800AFE68_BEE18(Unk80222A78 *);
void func_800AFF9C_BEF4C(s32 arg0, s32 arg1, s32 arg2);
void func_800AFFF0_BEFA0(s32 arg0);
void func_800B0068_BF018(void *);
void func_800B01E4_BF194(void *);
void func_800B034C_BF2FC(void);
void func_800B0390_BF340(Unk80222A78 *arg0);
u8 AddBossComponent(u8, s16, s16);
void func_800B0710_BF6C0(s16 arg0, s16 arg1);
void func_800B0830_BF7E0(s32);
void DeleteWaves(s32);

extern u8 D_8014CFF1[]; // AI - Overlaps D_8014CFF0, weight pair data
extern s32 D_8014F824;

#endif
