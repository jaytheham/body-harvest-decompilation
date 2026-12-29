#ifndef OVERLAY_GAMEPLAY_OUTSIDE_884C0_H
#define OVERLAY_GAMEPLAY_OUTSIDE_884C0_H

#include <ultra64.h>

void func_80081BB0_90B60(u8 arg0);

void func_8007ED9C_8DD4C(u8 arg0);
s32 func_80085340_942F0(u8 arg0, u16 arg1);
s32 func_800825E8_91598(s16, s16, s32 *);
void func_8008741C_963CC(u8 arg0, s16 arg1);
s32 func_80088154_97104(AlienInstance *arg0, s16 arg1, s16 arg2);
void func_80083EF4_92EA4(AlienInstance *arg0, void *arg1, s16 arg2, s16 arg3);
s32 func_800859F4_949A4(u8 arg0);
void func_80087F08_96EB8(void);
void func_8008B108_9A0B8(u8 arg0);
void MoveAlienToScreenEdge(u8 arg0);
s32 func_8007E608_8D5B8(AlienInstance *arg0, EntityInstance *arg1);
s32 func_8007FB08_8EAB8(u8 arg0, u8 arg1);
s32 func_80080D98_8FD48(u8 arg0, u8 arg1);
s32 func_8007B9CC_8A97C(u8 arg0);
void DrawComplexObjectShadows(void);
#define ALIENS_NOT_DRAWN (-1) /* for DrawComplexObjects, without a call of DrawPlainAliens before it */
s32 DrawPlainAliens(void);
void DrawComplexObjects(s32 left);
s32 func_80082A98_91A48(u8 arg0);
s32 func_800828F0_918A0(u8 arg0, u16 arg1, u16 arg2);
s32 func_80082B30_91AE0(u8 arg0);
s32 func_80082990_91940(s16 arg0, s16 arg1);
s16 func_800829EC_9199C(u8 arg0, s32 arg1);
s32 func_80082C04_91BB4(u8 arg0);
s32 func_800826E4_91694(u8 arg0);
s32 func_80082CA0_91C50(u8 arg0);
s32 func_80082E38_91DE8(u8 arg0, s16 arg1);
s32 func_8007956C_8851C(u8);
void RemoveAlien(s32); // AI - removes an alien: leaves its wave, drops an item only if ALIEN_FLAG_UNKL is set and DESPAWNING is not, clears typeIndex and decrements D_8014ECC8 (read from the code)
s32 FreeActiveObject(s32 arg0);
s16 AllocateActiveObjectComponentTree(Unk8014DD50 *arg0);
s32 AddActiveObjectComponent(s32 arg0);
void FreeActiveObjectComponentTree(s32 arg0);
s32 AddActiveObject(s32 arg0);
void func_800797A4_88754(s32 arg0, u8 arg1);
s32 SetActiveObjectYPos(s32 arg0);
s32 ModPlayerIsInSiberiaLake(void);
void func_8007E980_8D930(AlienInstance *arg0, s16 arg1, s16 arg2);
s32 ResolveAlienCollisions(u8, u8, u8);
s32 func_8007EB74_8DB24(AlienInstance *, AlienInstance *);
s32 func_800831A4_92154(u8 arg0, s16 *arg1, s16 *arg2, u8 *arg3);
s32 func_800836D0_92680(u8 arg0, s16 *arg1, s16 *arg2);
void func_8007AA0C_899BC(void);
void func_8007AAEC_89A9C(void);
void func_8008064C_8F5FC(u8);
void func_8008076C_8F71C(u8);
s32 func_80080418_8F3C8(s32, s32, s32);
void func_8008554C_944FC(u8);
s32 func_8008751C_964CC(u8, s16, s16);
s32 func_800862B4_95264(s32, s32, s32, s32, s32, s32, s32);
s32 func_800865F4_955A4(u8, s32, s32, s32, s32);
s32 func_80080840_8F7F0(u8, s32);
s32 func_800808F0_8F8A0(u8, s16 *);
s16 func_80081390_90340(u8);
void func_80080B44_8FAF4(u8, u8);
s32 func_80080A54_8FA04(u8, s16, s16);
void func_80081C84_90C34(u8, Unk8014DD50 *);
void func_80081CF0_90CA0(Unk8014DD50 *, Unk8014DD50 *, s16);
void func_80081E5C_90E0C(s16);
s8 func_80081F18_90EC8(u8, u8, u8, s16 *, Unk8014DD50 **);
void func_800821F0_911A0(s32, s32, s32, u8 *);
void func_800822BC_9126C(s32, s32, s32, s32, s32);
s16 func_80082394_91344(s16, s16, s32);
s32 func_80085E2C_94DDC(u8, s16, s32);
s16 func_800860CC_9507C(s16, s16, s16);
void func_80086164_95114(u8, s16);
s32 func_800851C8_94178(u8, u8, u16);
s32 func_80085F68_94F18(u8, s16, s32);
s32 func_80086230_951E0(u8, s16, s32);
s32 func_80086D70_95D20(u8, s32, s16);
s32 func_800868A4_95854(u8, s32, s16, s16);
s32 func_80086A34_959E4(u8, s32, s16);
s32 func_800870D8_96088(s32, s32);
s32 func_800871CC_9617C(u8, s32, s32);
void func_800800DC_8F08C(u8);
s32 func_80085838_947E8(u8);
void func_8008735C_9630C(u8);
void func_800873A8_96358(u8);
void OnDeathHandlerHuman(u8 arg0);
void func_80089A2C_989DC(u8 arg0);
void func_80089C40_98BF0(u8 arg0);
void func_80089D04_98CB4(u8 arg0);
void func_80089FAC_98F5C(u8 arg0);
void func_8008A3EC_9939C(u8 arg0);
void OnDeathHandlerScout(u8 arg0);
void func_8008B190_9A140(u8 arg0);
void OnDeathHandlerProcessor(u8 arg0);
void func_8008BC58_9AC08(u8 arg0);
void func_8008BF8C_9AF3C(u8 arg0);
void func_8008C0F8_9B0A8(u8 arg0);
void func_8008C8B8_9B868(u8 arg0);
void func_8008CF50_9BF00(u8 arg0);
void func_8008CF8C_9BF3C(u8 arg0);
void func_800847D0_93780(u8 arg0);
void func_80087AFC_96AAC(u8 arg0); // AI - the per-frame part of that countdown: counts unk2C down and spawns explosion effects (read from the code)
void func_80087AAC_96A5C(u8); // AI - starts the alien removal countdown (about 2 seconds) by setting ALIEN_FLAG_DESPAWNING; no item drops (read from the code)
s32 func_80087E30_96DE0(void);
void func_80088760_97710(AlienInstance*); // AI - kills an alien: sets ALIEN_FLAG_UNKL last and returns early if the alien is already dead or despawning (read from the code)
s32 func_80085900_948B0(u8, s32);
s32 func_800850DC_9408C(u8, u16);
void func_80081AD4_90A84(u8, u8);
s16 func_80085A9C_94A4C(s16, s16, s32, s32, s16);
s32 func_80085B14_94AC4(u8, s16, s32, s16, s16);
s16 func_80085C50_94C00(s16, s16, s16, s16, s16, s16);
void func_80085CE0_94C90(u8, s16, s16, s16, s16);
void func_80085DC8_94D78(u8, s16, s16, s16, s16);
void func_80089EB4_98E64(u8, s32, s32, s32, s32);
void func_800893C8_98378(u8, s16, s16, s16, s16, s16, s16, s32, s32);
s32 func_8008AAFC_99AAC(u8, s32, s32);
void func_8008AC5C_99C0C(u8);
void func_8008B02C_99FDC(u8);
s32 func_80085448_943F8(u8);
void func_80084904_938B4(u8);
void func_80084D80_93D30(u8 arg0);
s32 func_80084E54_93E04(EntityInstance *, EntityInstance *);
s32 func_80084F00_93EB0(EntityInstance *, EntityInstance *);
s32 func_8007E500_8D4B0(EntityInstance *, EntityType *, EntityInstance *, EntityType *);
s32 func_8007E734_8D6E4(AlienInstance *, s16);
s32 func_8008199C_9094C(u8 arg0);
s32 IsAlienOnInvalidTile(u8, u8);
s32 func_80084FE8_93F98(u8, u16);
void func_80085690_94640(u8, s16);
void func_80087720_966D0(u8 arg0, s32 arg1);
s32 func_800877E8_96798(u8, s16, s16);
void func_80088000_96FB0(s16 arg0);
s32 IsAnyHarvesterAboutToMutate(void);
void func_8007FDD8_8ED88(void);
void ProcessAliens(void);
void func_8007D690_8C640(void);
void func_8007AF8C_89F3C(void);
void func_80089200_981B0(u8 arg0, u32 arg1, s32 arg2);
void func_800800E4_8F094(u8 arg0);
s32 ForceAddActiveObject(s32 arg0);
void func_80080510_8F4C0(u8 arg0);
s8 func_80082084_91034(u8 arg0, u8 arg1, u8 arg2, s16 *arg3, Unk8014DD50 **arg4);
s32 func_800879A4_96954(u8 arg0, s16 arg1, u8 arg2);
s32 func_80085780_94730(u8 arg0);
void func_80088E10_97DC0(s16 arg0);
void func_80088E40_97DF0(u8 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s8 arg5, s8 arg6, s8 arg7);
void ResetAlienWaitCounter(u8 arg0);
void func_80087C74_96C24(u8 arg0);
s32 func_80088FFC_97FAC(s8 **arg0, s16 arg1, s16 arg2);
s32 func_8008916C_9811C(u8 arg0, s16 arg1);
s32 func_80087188_96138(u8, s32, s32);
void func_8007B370_8A320(u8 arg0);
void func_8008030C_8F2BC(u8 arg0);

extern u32 D_8013C2E0_14B290[];
extern Unk8014DD50 D_8013C3F4_14B3A4[];
extern Unk8014DD50 D_8013C544_14B4F4[];
extern Unk8014DD50 D_8013C5B0_14B560[];
extern u8 D_5041680[];
extern u8 D_5041880[];
extern s32 D_80048194;
extern s16 D_8013BB8C_14AB3C[];
extern s16 D_8013BC0C_14ABBC[16];
extern s16 D_8013BC2C_14ABDC[];
extern u32 D_8013BCCC_14AC7C;
extern Unk80052B40 D_8013BCCC_Vector;
extern Unk80052B40 D_8013C23C_14B1EC;
extern Unk80052B40 D_8013C244_14B1F4;
extern AlienRenderScales D_8013C24C_14B1FC;
extern Unk80052B40 D_8013C260_14B210;
extern Unk80052B40 D_8013C268_14B218;
extern Gfx D_50509D8[];
extern u16 D_8013BCD0_14AC80;
extern u32 D_8013BCD4_14AC84;
extern Unk80052B40 D_8013BCD4_Vector;
extern u16 D_8013BCD8_14AC88;
extern u8 D_8013BCDC_14AC8C[0x24];
extern u8 D_8013BD00_14ACB0[4]; // used for bookkeeping Burrowers/sandworms in America
extern s32 D_8013BD04_14ACB4;
extern s32 D_8013C16C_14B11C;
extern u8 D_8013C1B8_14B168[];
extern s16 D_8013C2BC_14B26C[];
extern Unk8014DD50 D_8013C2D0_14B280;
extern Unk8014DD50 *D_8013C514_14B4C4[];
extern s32 D_8014D300;
extern s32 D_8014D304;
extern u8 D_8014D308[];
extern u8 D_8014D508;
extern LookAt D_8014D550[];
extern Unk8014DD50 D_8014E4D0[];
extern s8 D_8014EC50[];
extern s32 D_8014ECC8; // number of active in alieninstances
extern s32 D_8014ECD0;
extern s32 D_8014ECD4;
extern s32 D_8014ECD8;

extern u32 alienActivationCount;
extern u32 alienSlotUsed[8];
/* Whether alien slot i is allocated; a slot that is not has typeIndex ALIEN_NULL. */
#define ALIEN_SLOT_USED(i) (alienSlotUsed[(i) >> 5] & (1U << ((i) & 31)))

/* Mod: new alien types (see sModAlienLooks) */
s32 ModIsNewAlienType(u8 type);
/* Mod: how a new alien type looks (sModAlienLooks) */
typedef struct ModAlienLook {
	u8 baseType;
	u8 scale16;
	u8 raise; /* how far the body is drawn above its legs' joints; 0 for most types */
	u8 swell; /* added to scale16 by the end of its death (MOD_QUEEN_SWELL_FRAMES); 0 for most types */
} ModAlienLook;
#define MOD_QUEEN_SWELL_FRAMES 45 // how long a Spyder Queen swells before she bursts
const ModAlienLook *ModGetAlienLook(u8 type);
u8 ModAlienBaseType(u8 type);
s32 ModAlienScale16(u8 type);

#endif
