#ifndef CORE_12C80_H
#define CORE_12C80_H

/* Functions defined in 12C80.c. */
void func_80012080_12C80(s32 arg0);
s32 func_800121B4_12DB4(SoundNode arg0, SoundNode **arg1, SoundNode **arg2);
void StopSeqPlayer(s8 arg0);
void func_80015388_15F88(s16 arg0);
void func_800137D8(void);
void func_800137E0(void);
void func_80012A74_13674(void);
void PlayIntroTextCrawlMusic(void);
void func_80013818_14418(void);
void __dummy(void);
void func_80012EC4_13AC4(s8 arg0, s8 arg1);
void PlayIntroMovieCueB(s16 cue);
void PlayIntroMovieCueA(s16 cue);
void PlayTitleMusic(void);
void PlayNextOutsideMusic(void);
void PlayNextAlienMusic(void);
void PlayBossAlienMusic(void);
void PlayHighScoresMusic(void);
void func_80013460(void);
void PlayDmaLogoMusic(void);
void PlayLevelTransitionMusic(void);
void PlayGameCompletedMusic(void);
void ResumeOutsideMusic(void);
void PlayHouseMusic(void);
void func_80014180_14D80(s8 arg0);
void func_80014208_14E08(s32 arg0, s16 arg1, s32 arg2);
void func_80014A3C_1563C(s32 arg0, s16 arg1, f32 arg2, s16 arg3, f32 arg4);
void func_800153D8_15FD8(s16);
void func_80015860_16460(s16 arg0);
void StopSound(s16);
void func_800156C8_162C8(u8 arg0);
void func_8001599C_1659C(void);
s32 FadeOutCurrentMusic(void);
s8 GetFreeSeqPlayer(void);
void QueueSeqOnPlayer(s8 seq, s8 slot);
void func_80016B74_17774(s8 arg0, s8 arg1);
void StartSeqPlayerFade(s8 slot, f32 frames, f32 fromLevel, f32 toLevel);
void ClearSeqPlayerSlot(s8 arg0);
void func_80013810_14410(s8 arg0);
s16 func_80013B48_14748(SoundNode *arg0, s16 arg1);
s16 func_80013F64_14B64(void);
void func_80013FC4_14BC4(s32 arg0);
void func_80016CD8_178D8(s8 arg0);
void StepSoundVolumeFade(void);
void SetSfxVolumeLevel(s16 arg0);
void SetMusicVolumeLevel(s16 arg0);
void func_80017224_17E24(void);
void OnAlienSpottedMusic(s32);
void func_8001593C_1653C(void *);
void RequestMusic(s8 seq, s8 category);
void n_alSynFreeFX(s32 arg0);
void func_80015674_16274(s16 arg0);
void func_80015380_15F80(u8 arg0);
void PlayLevelEndMusic(void);
SoundNode *func_80012128_12D28();
void func_80013314_13F14(void);
void func_80014508_15108(VehicleInstance *arg0, s16 arg1, s16 arg2);
void PlayGameOverMusic(void);
void PlayCutsceneMusic(s16 cutscene);
SoundNode *func_80012778_13378(s32 arg0);
void PlayMapMusic(void);
void PlayInventoryMusic(void);

extern s32 D_80031CA0_328A0;
extern s8 currentMusicCategory; // (US D_80031CA4_328A4) (src: GUESS, high)
extern s16 D_80031CA8_328A8;
extern s16 D_80031CAC_328AC;
extern s16 D_80031CB0_328B0;
extern s8 D_80031CB4_328B4;
extern s32 D_80031CB8_328B8;
extern s32 D_80031CBC_328BC;
extern s8 pendingSeq[]; // (US D_80031CD0_328D0) (src: GUESS, high)
extern s16 D_80031CD4_328D4;
extern s32 D_80031CD8_328D8;
extern s16 D_80031CDC_328DC;
extern s32 D_80031CE0_328E0;
extern s32 D_80031CE4_328E4[];
extern s32 D_80031CEC_328EC;
extern s32 D_80031CF0_328F0;
extern s32 D_80031CF8_328F8;
extern s32 D_80031CFC_328FC;
extern s32 D_80031D00_32900;
extern s32 D_80031D10_32910;
extern s16 D_80031D14_32914;
extern s16 D_80031D18_32918;
extern s8 D_80031D1C_3291C[];
extern s32 D_80031D20_32920[];
extern s8 seqFadeState[]; // (US D_80031D28_32928) (src: GUESS, high)
extern f32 seqFadeFramesLeft[]; // (US D_80031D2C_3292C) (src: GUESS, high)
extern f32 seqFadeFramesTotal[]; // (US D_80031D34_32934) (src: GUESS, high)
extern f32 D_80031D3C_3293C[];
extern f32 D_80031D44_32944[];
extern s8 D_80031D4C_3294C;
extern f32 D_80031D50_32950;
extern f32 D_80031D54_32954;
extern f32 D_80031D58_32958;
extern f32 D_80031D5C_3295C;
extern f32 D_80031D60_32960;
extern f32 D_80031D64_32964;
extern s16 D_80031D70_32970;
extern s32 D_80031D74_32974[];
extern s16 D_80031F04_32B04[];
extern u8 D_80032228_32E28[];
#define D_80032310_32F10 (*(s8 *)&D_80032228_32E28[0xE8])
extern f32 D_800323BC_32FBC[];
extern f32 D_80032430_33030[];
extern f32 D_80032A78_33678[];
extern VehicleAudioSpec D_800330B0_33CB0[][21];
extern s16 D_80033A88_34688[][16];
extern s16 D_80033B28_34728[];
extern s16 D_80033B4C_3474C;
extern BhAudioGlobals D_80033B54_34754;
extern s8 D_80033C5C_3485C[];
extern u8 D_80033C6C_3486C;
extern u8 D_80033C6C_3486C_W; // write alias preserving the matching compiler access pattern
extern s8 D_80033C70_34870[];
extern u8 D_80033C80_34880;
extern u8 D_80033C80_34880_W; // write alias preserving the matching compiler access pattern
extern s8 D_80033C84_34884[];
extern s16 D_80033C90_34890;
extern Float4 D_80033C9C_3489C;
extern f32 D_80033CAC_348AC[];
extern SaveSummary D_8004801C;
extern s32 D_80048020;
extern SoundNode *D_8006AA80;
extern SoundNode *D_8006AA84;
extern SoundNode *D_8006AA88[0x10];
extern s32 D_8006AAD0[];
extern s32 sndPlayer; // (US D_8006AB10) (src: GUESS, medium)
extern s16 D_8006AB14;
extern Unk80031424 *D_8006AB18[2]; // ALCSPlayer*?
extern ALCSeq *D_8006AB20[2];
extern s32 D_8006AB30[2];
extern BhSeqFile *D_8006AB3C;
extern BhSeqFile *D_8006AB44;
extern ALBankFile *D_8006AB48;
extern ALBankFile *D_8006AB4C;
extern ALSeqpConfig D_8006AB50[2];
extern ALBank *D_8006AB8C;
extern ALBank *D_8006AB90;
extern ALHeap D_8006AB98;
extern s32 D_8006ABA8;
extern s32 D_8006ABB8[22];
extern u8 D_80165710[0x46500];

/* Music categories accepted by RequestMusic (category). The active one is kept in currentMusicCategory. */
#define MUSIC_CAT_NONE             -1 /* nothing playing */
#define MUSIC_CAT_DMA_LOGO         0
#define MUSIC_CAT_INTRO_CRAWL      1
#define MUSIC_CAT_INTRO_CUTSCENE   2
#define MUSIC_CAT_OUTSIDE          3
#define MUSIC_CAT_ALIEN            4
#define MUSIC_CAT_CUTSCENE         5
#define MUSIC_CAT_HOUSE            6
#define MUSIC_CAT_UNUSED_7         7
#define MUSIC_CAT_MAP              8
#define MUSIC_CAT_INVENTORY        9
#define MUSIC_CAT_LEVEL_TRANSITION 10
#define MUSIC_CAT_TITLE            11
#define MUSIC_CAT_HIGH_SCORES      12
#define MUSIC_CAT_GAME_COMPLETED   13
#define MUSIC_CAT_UNUSED_14        14
#define MUSIC_CAT_GAME_OVER        15
#define MUSIC_CAT_LEVEL_END        16

/* Sequence numbers passed to RequestMusic (seq): entries of the audio_sequences directory,
 * named to match assets/audio/sequences/0xNN_<name>.bin. */
/* Shared by both regions */
#define SEQ_OUTSIDE_01            0x00 /* 0x00-0x0E: outside music, cycled by PlayNextOutsideMusic (index from D_80033C5C_3485C) */
#define SEQ_ALIEN_01              0x0F /* 0x0F-0x1E: alien-on-scanner music, cycled by PlayNextAlienMusic */
#define SEQ_HOUSE_01              0x1F /* 0x1F-0x22: house interior music, cycled by PlayHouseMusic */
#define SEQ_LEVEL_END             0x23 /* end-of-level / trigger jingle */
#define SEQ_GAME_OVER             0x24
#define SEQ_LANDING_BASE          0x24 /* + currentLevel (LEVEL_GREECE=1): Alpha-1 landing cutscene, 0x25-0x29 */
#define SEQ_CUTSCENE_BASE         0x29 /* + cutscene id 1-0x11: in-level cutscenes, 0x2A-0x3A */
/* NTSC (US, D_80031B58_32758 == 0) */
#define SEQ_INTRO_A_00_NTSC       0x3B /* + n: intro movie layer A, 0x3B-0x45 */
#define SEQ_INTRO_B_00_NTSC       0x46 /* + n: intro movie layer B, 0x46-0x4D */
#define SEQ_TITLE_NTSC            0x4E
#define SEQ_HIGH_SCORES_NTSC      0x4F
#define SEQ_INTRO_CRAWL_NTSC      0x50
#define SEQ_DMA_LOGO_NTSC         0x51
#define SEQ_MAP_NTSC              0x52
#define SEQ_INVENTORY_NTSC        0x53
#define SEQ_LEVEL_TRANSITION_NTSC 0x54
#define SEQ_GAME_COMPLETED_NTSC   0x55
#define SEQ_BOSS_ALIEN_NTSC       0x56
/* PAL (EU, D_80031B58_32758 == 1) */
#define SEQ_INTRO_A_PAL           0x3B /* intro movie layer A */
#define SEQ_INTRO_B_00_PAL        0x3C /* + 0: intro movie layer B, first cue */
#define SEQ_INTRO_B_03_PAL        0x3D /* intro movie layer B, cue 3 */
#define SEQ_TITLE_PAL             0x3E
#define SEQ_HIGH_SCORES_PAL       0x3F
#define SEQ_INTRO_CRAWL_PAL       0x40
#define SEQ_DMA_LOGO_PAL          0x41
#define SEQ_MAP_PAL               0x42
#define SEQ_INVENTORY_PAL         0x43
#define SEQ_LEVEL_TRANSITION_PAL  0x44
#define SEQ_GAME_COMPLETED_PAL    0x45
#define SEQ_BOSS_ALIEN_PAL        0x46

#endif
