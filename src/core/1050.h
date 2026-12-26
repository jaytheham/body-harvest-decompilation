#ifndef CORE_1050_H
#define CORE_1050_H

/* Functions defined in 1050.c. */
void checkForRumblePak(void);
void func_80000450_1050(ALSynConfig *arg0, s32 arg1);
void func_80000730_1330(s32 arg0);
s32 func_8000091C_151C(BhAudioTask *arg0, BhAudioBuf *arg1);
void func_80000AD4_16D4(BhAudioBuf *arg0);
s32 func_80000B14_1714(s32 addr, s32 len, void *state);
void* (*func_80000CD4_18D4(Unk80042DA8** arg0))(void);
void func_80000D0C_190C(void);
void func_80000ED4_1AD4(void);
void func_80001050_1C50(s32);
void QueueRumbleStop(s32);
void func_800010C4_1CC4(s32);
void StopRumbleOnReset(void);
void func_80001144_1D44(u8 arg0, u8 arg1, u8 arg2);
void func_80001190_1D90(void);
void func_80001424_2024(void);
void func_800015B4_21B4(s32 arg0, s32 arg1);
void WriteHighScoresToSaveBuffer(void);
void WriteDefaultHighScoresToSaveBuffer(void);
void func_80001984_2584(void);
void func_800020E0_2CE0(s32 arg0, s32 arg1);
void func_800021CC_2DCC(s32 arg0);
s32 GetSaveFileLevel(s32 arg0);
s32 GetSaveFileTotalScore(s32 arg0);
void func_80002EF8_3AF8(void *);
void func_80003064_3C64(void);
void ClearHeldButtons(u16 arg0, s32 arg1);
void func_8000345C_405C(u16 arg0);
void func_800035D8_41D8(s16 arg0);
s16 func_80003680_4280(f32 arg0);
s16 func_80003740_4340(f32 arg0);
s16 Atan2s(f32, f32);
s32 func_800038E0_44E0();
void func_800039D0_45D0(Unk80052B40 *, Unk80052B40 *, Unk80052B40 *, Mtx *);
void func_80004214_4E14(s16 arg0, s32 arg1);
s32 func_80004254_4E54(f32 arg0, s32 arg1, s32 *arg2, s32 *arg3);
extern s32 func_80004498_5098(f32 arg0);
void func_800044D4_50D4(s16 *arg0, s32 *arg1, s16 *arg2);
void getSaveFileName(s32, u8*);
void guess_deleteSavedData(void);
void ApplyDisplaySettings(void);
void ToggleDisplaySetting(s32 bit);
void CycleTerrainDistance(void);
void LoadDisplaySettings(void);
void guess_loadSavedGame(s32 arg0);
void guess_prepareToSaveGame(s32 arg0);
void guess_restoreSavedData(void);
s32 isButtonNewlyPressed(s32 controllerNum, u16 buttonMask);
void osViExtendVStart(s32 arg0);
void setRandomSeed(s32 arg0);
s32 validateSaveVersionAndChecksum(s32 arg0, s32 arg1);

u16 func_800038E0_44E0_U16(void);

extern s32 D_80031120;
extern Mtx D_80031120_31D20;
extern Mtx D_80031160;
extern Unk800311A0 D_800311A0;
extern Gfx D_800311A8[];
extern Gfx D_800311D0[];
extern Gfx D_80031200[];
extern Gfx D_80031230[];
extern Gfx D_80031260[];
extern u32 D_800312F0_31EF0;
extern s32 D_800312F4_31EF4;
extern u32 D_800312F8_31EF8;
extern u32 D_800312FC_31EFC;
extern u32 D_80031300_31F00;
extern s32 D_80031304;
extern SaveSummary D_80031310_31F10[5];
extern s32 D_80031374_31F74[]; /* weapon damage shift table */
extern s32 D_800313C4_31FC4;
extern s16 D_800313C8;
extern s16 D_800313C8;
extern s32 D_800313CC;
extern s32 D_800313CC;
extern OSMesgQueue audioSchedulerMesgQueue;
extern OSMesg audioSchedulerMesgBuffer[8];
extern OSMesgQueue audioTaskDoneMesgQueue;
extern OSMesg audioTaskDoneMesgBuffer[8];
extern ALGlobals D_8003FD58;
extern Unk80042DA8 D_80042DA8;
extern Unk80042DB8 D_80042DB8[]; // actually ALLink[] ?
extern Unk80042DB8 D_80042DCC[]; // actually ALLink[] ?
extern u32 D_800431A0;
extern s32 D_800431A4;
extern s32 audioBufferCursor; // (US D_800431A8) (src: GUESS, medium)
extern s32 D_800431AC;
extern f32 D_800431B4;
extern u8 saveFileBuffer[0x1BD]; // Save file data. 0x4F bytes, then 0x7A per save slot (US D_800431C0) (src: GUESS, high)
extern u8 D_8004337D;
extern OSMesgQueue motorMesgQueue; // (US D_80043388) (src: GUESS, medium)
extern OSMesg D_800433A0;
extern OSMesg D_800433A4;
extern OSMesgQueue rumbleCommandMesgQueue;
extern OSMesg rumbleCommandMesgBuffer;
extern OSThread rumbleThread;
extern Unk80047578 D_80047578;
extern OSContPad D_800475A0[4]; // When button is held these values sometimes reset to 0 next frame?
extern OSContPad D_800475B8[4]; // AI - rawPadBuffer: the pad the SI thread filled last, buttons in the high halfword then stick X and Y (measured)
extern OSContPad D_800475D0;
extern u16 controllerButtonStates[4]; // Controller button states (US D_800475D8) (src: GUESS, medium)
extern u16 previousControllerButtonStates[4]; // 0x800475E0
extern s32 D_800475E8;
extern s32 D_800475EC;
extern s32 D_800475F4;
extern u32 D_800475F8;
extern u32 D_800475FC;
extern s32 D_80047600;
extern s32 D_80047604;
extern u8 D_80047608;
extern OSPfs D_80047610;
extern u8 D_80047678;
extern s32 D_8004767C;
extern s32 D_80047680;
extern s32 D_80047684;
extern s32 D_80047688;
extern s32 D_8004768C;
extern s32 D_80047690;
extern s32 D_80047694;
extern u32 D_80047698;
extern s32 D_800476A4;
extern s32 D_800476A8;
extern s32 D_800476AC;
extern s32 D_800476B0;
extern s32 D_800476C0;
extern Unk800476C8 D_800476C8[2];
extern s32 D_80047708;
extern u8 D_800431C8;

/* Global pause-menu options, saved in global EEPROM byte 0x005. */
#define SAVE_DISPLAY_SETTINGS_OFFSET 5
#define DISPLAY_SETTING_ANTIALIAS_OFF 0x01
#define DISPLAY_SETTING_DITHER_OFF 0x02
#define DISPLAY_SETTING_WIDESCREEN 0x04
#define DISPLAY_SETTING_HIRES 0x08 /* Hi-res mode; only applied with an Expansion Pak */
#define DISPLAY_SETTING_TERRAIN_2X 0x10 /* Only applied with an Expansion Pak */
#define DISPLAY_SETTING_STICK_CURVE_MASK 0xE0
#define DISPLAY_SETTING_TERRAIN_3X 0x100 /* Modifier for the extended terrain setting */
#define DISPLAY_SETTING_HIRES_SIZE_SHIFT 9
#define DISPLAY_SETTING_HIRES_SIZE_MASK 0x600 /* Hi-res width: 0 = 480, 1 = 640 */
#define DISPLAY_SETTING_TERRAIN_ADAPTIVE 0x800 /* With TERRAIN_2X: UpdateAdaptiveRenderDistance picks 1x to 3x */
#define DISPLAY_SETTING_DAISY 0x1000 /* Play as Daisy (animation_channels.c, loader.c) */
#define DISPLAY_SETTINGS_MASK (DISPLAY_SETTING_ANTIALIAS_OFF | DISPLAY_SETTING_DITHER_OFF | \
                               DISPLAY_SETTING_WIDESCREEN | DISPLAY_SETTING_HIRES | DISPLAY_SETTING_TERRAIN_2X | \
                               DISPLAY_SETTING_STICK_CURVE_MASK)
extern u16 displaySettings;
extern s32 displaySettingsSavePending;
void SetStickInputCurve(s32 adjustment);
s32 GetStickInputCurve(void);
s16 ApplyStickInputCurve(s16 value);
void ApplyStickInputCurveToPad(OSContPad *pad);
extern u8 D_80043243;
extern s32 D_800476C8_words[16]; // Word view of the same matrix scratch buffer.
extern s32 D_800476F0; // Scratch matrix entry at byte offset 0x28.
extern s32 __osActiveQueue2;
/* Scalar reads preserve the original IDO access and register-allocation patterns. */

/* Allocate every 16-byte data cache line that lies entirely inside [start, start + bytes)
 * without reading it from RDRAM (Create Dirty Exclusive). Only for KSEG0 memory that the
 * caller then overwrites completely, such as a run of Vtx (one line each): a store miss would
 * otherwise read each line first. src/core/cachelines.s */
void CacheCreateLines(void *start, s32 bytes);
/* Zero whole cache lines (16 bytes, aligned) without reading them first, and at least one. For large buffers. */
void CacheZeroLines(void *start, s32 bytes);
void ZeroLargeBuffer(void *start, s32 bytes);
/* Sine and cosine of one angle in one call (src/libultra/sins.c). */
s32 sinsCoss(u16 angle);
#define SINCOS_SIN(pair) ((pair) >> 16)
#define SINCOS_COS(pair) ((s16)(pair))

#endif
