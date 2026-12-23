#ifndef GREECE_18D7E0_H
#define GREECE_18D7E0_H

/* Functions defined in the greece level overlay (18D7E0.c). */
void RunGreeceMissionFunction(s32, s32);
/* Each level overlay defines its own mission function (RunGreeceMissionFunction, RunJavaMissionFunction, ...) at this
 * same RAM address. Code outside the overlays calls whichever one is loaded, so it uses this name. */
#define RunLevelMissionFunction RunGreeceMissionFunction
void func_802D4ECC_18D9DC(void);
void ExecuteAirportTraining(void);
void ExecutePollsturaHouseFires(void);
void ExecuteAmbulanceOnBridge(void);
s32 ExecuteAtlantisRaisingCutscene(void);
void func_802D5660_18E170(void);
s32 ExecuteBlackAdamDestroysBridgeCutscene(void);
s32 ExecuteBlackAdamDestroysAirplanesCutscene(void);
void func_802D6D20_18F830(void);
void func_802D6F7C_18FA8C(void);
void func_802D7334_18FE44(void);
void func_802D7360_18FE70(void);
s32 func_802D7D08_190818(u8, s32, s32);
void func_802D962C_19213C(u8 arg0, s16 arg1, s16 arg2);
void func_802D9C60_192770(u8 arg0);
s32 func_802DB16C_193C7C(u8 arg0, Unk8014DD50 **arg1, Unk8014DD50 **arg2);
void func_802DC2E4_194DF4(u8 arg0);
void func_802DC500_195010(u8 arg0);

/* Alien type handlers defined in the greece level overlay (18D7E0.c). */
void func_802D738C_18FE9C(u8 arg0);
void func_802D775C_19026C(u8 arg0);
void func_802D7FC0_190AD0(u8 arg0);
void func_802D8150_190C60(u8 arg0);
void func_802D85F8_191108(u8 arg0);
void func_802D8724_191234(u8 arg0);
void func_802D8898_1913A8(u8 arg0);
void func_802D8BAC_1916BC(u8 arg0);
void func_802D8D84_191894(u8 arg0);
void func_802D90C8_191BD8(u8 arg0);
void func_802D911C_191C2C(u8 arg0);
void func_802D9964_192474(u8 arg0);
void OnDeathHandlerWarrior2(u8 arg0);
void func_802DA3EC_192EFC(u8 arg0);
void func_802DBA00_194510(u8 arg0);
void func_802DBBBC_1946CC(u8 arg0);
void func_802DBDDC_1948EC(u8 arg0);
void func_802DBF98_194AA8(u8 arg0);
void OnDeathHandlerCrabBossLowerLeftArm(u8 arg0);
void func_802DC98C_19549C(u8 arg0);
void func_802DC9FC_19550C(u8 arg0);
void func_802DCA6C_19557C(u8 arg0);
void OnDeathHandlerCrabBoss(u8 arg0);

void func_802D4E28_18D938(void);
void func_802D4F50_18DA60(void);
void StartAirportTraining(void);
void StartParenthosBridgeLoweringCutscene(void);
void func_802D5434_18DF44(void);
void StartPollsturaHouseFires(void);
void FailPollsturaHouseFires(void);
void StartAmbulanceOnBridge(void);
void func_802D56E8_18E1F8(void);
void StartBlackAdamDestroysBridgeCutscene(void);
void StartBlackAdamDestroysAirplanesCutscene(void);

extern Unk8014DD50 D_802DDE30_196940[];
extern Unk8014DD50 D_802DDF18_196A28[];
extern Unk8014DD50 D_802DE0CC_196BDC[];
extern u8 D_8004D1B9; // AI - Mission byte (initialized separately from D_8004D1B0)
extern s16 D_8014D182; // AI - Alias/overlap with random object data
extern s16 D_80157F76;
extern s16 greeceTntExplosionA; // (US D_80157F98) (src: GUESS, medium)
extern s16 greeceTntExplosionB; // (US D_80157F9A) (src: GUESS, medium)
extern void (*greeceMissionEventTable[])(void); // (US D_802DDBF4_196704) (src: GUESS, high)
extern Unk8014DD50 *D_802DDC88_196798[2];
extern Unk8014DD50 *D_802DDCD0_1967E0[2];
extern s32 D_802DDCD8_1967E8;
extern Unk8014DD50 D_802DDCF8_196808[];
extern Unk8014DD50 *D_802DDE18_196928;
extern Unk8014DD50 *D_802DDE24_196934;
extern Unk8014DD50 *D_802DDF00_196A10;
extern Unk8014DD50 *D_802DDF0C_196A1C;
extern Unk8014DD50 *D_802DE0A8_196BB8;
extern Unk8014DD50 *D_802DE0B4_196BC4;
extern Unk8014DD50 *D_802DE0C0_196BD0;
extern Unk8014DD50 *D_802DE25C_196D6C;
extern Unk8014DD50 *D_802DE268_196D78;
extern Unk8014DD50 *D_802DE274_196D84;
extern u8 D_802DE280_196D90[];
extern const f64 D_802DE400_196F10[];
extern const f32 D_802DE408_196F18[];
extern const f64 D_802DE410_196F20[];
extern const f64 D_802DE418_196F28[];
extern const f64 D_802DE420_196F30[];
extern const f64 D_802DE428_196F38[];
extern const f64 D_802DE430_196F40[];
extern const f32 D_802DE438_196F48[];
extern const f32 D_802DE43C_196F4C[];
extern s16 greeceAirportTrainingTimer; // only used during Greece airport training mission (US D_802DE460) (src: GUESS, medium)
extern s16 greeceTrainingVehicleIndex; // (US D_802DE462) (src: GUESS, medium)
extern s16 greecePollsturaFireTimer; // (US D_802DE464) (src: GUESS, medium)
extern u16 greeceAmbulanceBridgeTimer; // (US D_802DE466) (src: GUESS, medium)
extern s16 greeceAtlantisOffsetX; // (US D_802DE468) (src: GUESS, medium)
extern s16 greeceAtlantisOffsetZ; // (US D_802DE46A) (src: GUESS, medium)
extern u8 D_9052A00[];
extern u8 D_9052AC0[];
extern Gfx D_9052C10[];
extern Gfx D_9052C70[];

void ModGreeceQueenDeath(u8 arg0); // Mod

#endif
