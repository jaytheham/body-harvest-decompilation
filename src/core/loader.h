#ifndef CORE_LOADER_H
#define CORE_LOADER_H

/* Functions defined in loader.c. */
void __osInitialize_emu(void);
s32 destroyThreadIfMessageInQueue(void);
s32 ReadRomData(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 func_800101F0_10DF0(s32 arg0, s32 arg1, s32 arg2);
s32 func_80010290_10E90(s32 arg0);
s32 LoadMio0Block();
s32 func_800104AC_110AC(u8 arg0);
s32 func_800105F0_111F0(void *arg0, s32 *arg1, s32 *arg2, s32 arg3, u8 arg4, s32 *arg5);
void LoadOutsideGameplayOverlay(void);
void func_800117D8_123D8(void);
void func_800118F8_124F8(void);
s32 func_800119A8_125A8();
s32 func_800119F4_125F4();
s32 func_80011A40_12640(u8 arg0, s32 arg1);
s32 func_80011AC8_126C8();
s32 func_80011B14_12714();
s32 func_80011B60_12760(u8 arg0, s32 arg1);
s32 func_80011BE8_127E8();
void LoadFrontendModels(void);
/* Mod: where the publisher's logo (D_040AAE40) is in the intro models. tools/check_memory_limits.py relies on it too. */
#define INTRO_MODELS_LOGO_OFFSET 0xAAE40
void LoadPublisherLogo(void);
s32 func_80011D6C_1296C(s32 arg0);
s32 func_80011DBC_129BC();
void func_80011E14_12A14(u8 arg0);
s32 func_80011F90_12B90(void *arg0);
s32 func_80011FAC_12BAC(void *arg0);
s32 func_80012000_12C00(s32 arg0);
void loadFrontendData(void);
void loadLevel(s32 arg0);
void loadLevelCode(u8 arg0);
void loadLevelData(u8 arg0);

void func_80011858_12458(int arg0, s32 arg1);

extern void (*__printfunc)(s32, s32);

extern s32 D_80031B90_32790[];
extern s32 D_80031BAC_327AC[];
extern s32 D_80031BC4_327C4[];
extern s32 D_80031BDC_327DC[];
extern s32 D_80031BF0_327F0[];
extern s32 D_80031C04_32804[];
extern s32 D_80031C18_32818[];
extern s32 D_80031C2C_3282C[];
extern u8 *D_80031C40_32840[];
extern u8 *D_80031C50_32850[];
extern s32 D_80031C68_32868[];
extern Unk8031C88 D_80031C88_32888;
extern s32 unpackedSize; // (US D_8006AA60) (src: EXE, medium)
extern s32 D_8006AA64;
extern u8 *D_8006AA68;
extern s32 D_8006AA74;

/* The player's model in memory (loader.c). */
#define PLAYER_MODEL_ADAM 0
#define PLAYER_MODEL_DAISY 1
#define PLAYER_MODEL_NONE 2 /* about to be replaced */
#define DAISY_MODEL_SEGMENT 13
extern s32 loadedPlayerModel;
void UpdatePlayerModel(void);
s32 GetDaisyModelBase(void);

#endif
