#ifndef OVERLAY_GAMEPLAY_OUTSIDE_CHEATS_H
#define OVERLAY_GAMEPLAY_OUTSIDE_CHEATS_H

/* Functions defined in cheats.c. */
void CheatKillNearbyAliens(void);
void CheatCompleteLevel(void);
void CheatGiveWeapons(void);
void CheatRestorePlayerVehicle(void);
void func_800734AC_8245C(void);
void CheatEnableWanderMode(void);
void CheatFreezeAliens(void);
void CheatUnfreezeAliens(void);
void CheatSpawnAlphaWeaponPowerUps(void);
void CheatToggleAlternateWeapons(void);
void CheatUnlockAllLevels(void);
void CheatToggleWobblingBuildings(void);
void CheatToggleShield(void);
void CheatDamagePlayerVehicle(void);
void CheatTurnHarvestersIntoMutants(void);
void CheatToggleBlackAdamModel(void);
void CheatCollectAlienArtifacts(void);
void CheatMakeAdamShort(void);
void CheatMakeAdamTall(void);
void CheatPlayScottishDance(void);
void CheatEnableFatAlienLegs(void);
void CheatToggleWeakAliens(void);
void func_80073A74_82A24(void);
void func_80073B30_82AE0(s32 arg0);
void func_80073B78_82B28(void);

extern char D_8013BA80_14AA30[]; // AI - Mission-related format string buffer
extern u8 D_80149441;
extern u8 cheatInputBuffer[0xA]; // 0x80149450
extern s32 D_8014945C;
extern s32 isCheatingEnabled; // 80149460

#endif
