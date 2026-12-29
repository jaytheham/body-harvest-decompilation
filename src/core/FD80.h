#ifndef CORE_FD80_H
#define CORE_FD80_H

/* Functions defined in FD80.c. */
void InitVideoAndStartThreads(void *);
void StartLoadingThread(void (*arg0)(void *));
void StopLoadingThread(void);
void CreateMessageQueues(void);
void func_8000F478_10078(BhGfxTask *arg0);
void ReadAudioRomData(s32 arg0, void *arg1, s32 arg2);
void InitTextAndViFeatures(void);
void func_8000F6B0_102B0(void *);
void GameThreadMain(void *);
void func_8000FF40_10B40(void);
void func_8000FF88_10B88(void);
void setVideoInterfaceXSize(s32 width);
void setVideoInterfaceYSize(s32 height);

extern s32 widescreenEnabled;
#define ASPECT_RATIO_4_3 1.3333334f
#define ASPECT_RATIO_16_9 (16.0f / 9.0f)
#define GAMEPLAY_ASPECT_RATIO (widescreenEnabled ? ASPECT_RATIO_16_9 : ASPECT_RATIO_4_3)

/* FPS counter in the top left of outside gameplay (pause menu option, not saved). */
extern s32 showFpsEnabled;
#define OUTDOOR_FRAME_INTERVAL 3 /* TV fields per outdoor frame: 20 FPS on NTSC and 16.7 on PAL */

/* Outdoor terrain distance, saved globally and limited by available RDRAM. */
extern s32 terrainDistanceMultiplier;
s32 SubmitSceneTask(void);
extern volatile u32 sc64GpuTicks; /* sched.c: total time that graphics tasks have taken */
#define TERRAIN_DISTANCE_MAX 3
#define TERRAIN_DISTANCE_ADAPTIVE TERRAIN_DISTANCE_MAX /* GetTerrainDistanceSetting's value after 1x to 3x */
#define TERRAIN_DISTANCE_SETTING_COUNT (TERRAIN_DISTANCE_MAX + 1)
s32 GetTerrainDistanceSetting(void);

/* Keep the expanded terrain buffers below the normal framebuffers in banks 6 and 7. */
#define EXPANSION_GFX_END 0x805C2000
#define EXPANSION_FRAMEBUFFER_A 0x804C0000
#define EXPANSION_FRAMEBUFFER_B 0x80700000
#define EXPANSION_FRAMEBUFFER_C 0x80680000

/* The saved menu choice is independent of the width being rendered. */
#define RESOLUTION_ADAPTIVE 3
#define HIRES_SIZE_COUNT 5
extern s32 hiresMode; /* 0 for retail, 1 through HIRES_SIZE_COUNT for 320 to 640 in steps of 80 */
s32 IsHiresAvailable(void);
s32 GetHiresSetting(void);
void CycleResolution(void);
const char *GetResolutionLabel(void);
u8 PackExtraDisplaySettings(u16 settings);
u16 UnpackExtraDisplaySettings(u8 packed);
void *HiresDisplayImage(void *framebuffer);
void SwapToRenderedImage(void *image);
void PrepareFrameForSubmit(void *framebuffer);
void BeginLegacyLinePass(void);
s32 CopyHiresFramebuffer(void *from, void *to);
s32 TileHiresFramebuffer(void *from, u16 (*tiles)[32][32], s32 rows);
void InitHiresSizes(void);
void ClearHiresFramebuffers(void);

extern s16 D_80031B50_32750; // if this is set to 1, cutscenes at start of levels are skippable by holding A or Start; but this is never set in final game
extern u8 D_80031B58_32758;
extern Vp D_80031B60_32760[];
extern s32 D_80031B80_32780;
extern s32 D_80031B84_32784;
extern s32 D_8005BB28;
extern s32 D_8005BB40;
extern u64 D_8005BB50;
extern u64 D_8005BF58;
extern u64 D_8005C760;
extern u64 D_8005CF68;
extern u8 D_8005CF70[0x8000]; /* the game thread's stack */
extern u64 D_80064F70;
extern u64 D_80065F78;
extern u64 D_80066780;
extern OSThread idleThread;
extern OSThread graphicsThread;
extern OSThread gameThread;
extern OSThread controllerThread;
extern OSThread loadingThread;
extern OSThread D_80067DA8;
extern OSMesgQueue spEventMesgQueue;
extern OSMesgQueue viRetraceMesgQueue;
extern OSMesgQueue audioRomDmaMesgQueue;
extern OSMesg spEventMesgBuffer;
extern OSMesg viRetraceMesgBuffer;
extern OSMesg piDmaMesgBuffer[];
extern OSMesg levelLoadDoneMesgBuffer;
extern OSMesg audioRomDmaMesgBuffer;
extern OSMesg piManagerCommandBuffer[];
extern OSMesgQueue piManagerCommandQueue;
extern s32 D_8006807C;
extern f32 videoInterfaceXScale; // US0x8006808C EU0x800680BC
extern f32 videoInterfaceYScale; // US0x80068090 EU0x800680C0
extern f32 D_80068094;
extern f32 D_80068098;
extern s32 D_8006809C;
extern u64 D_80068328;
extern OSMesg audioDmaMesgBuffer[];
extern OSMesg displayListDoneMesgBuffer;
extern OSMesg frameStartMesgBuffer;
extern OSMesg controllerInitDoneMesgBuffer;
extern OSMesgQueue gfxSchedulerMesgQueue;
extern OSMesg gfxSchedulerMesgBuffer[];
extern BhGfxTask D_8006A940[];
extern u64 D_80160300[];
extern u64 D_80160B00[];
extern u64 D_80161700[];
extern u64 D_80165700[];
extern u8 D_801CE710;
extern s16 FrameBufferB[]; // 0x8028C880
extern OSMesgQueue __osSiAccessQueue;
extern s32 __osSiAccessQueueEnabled;
extern OSMesg siacs_bss_0000;

#endif
