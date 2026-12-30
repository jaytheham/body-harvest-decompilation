/*
 * Core's uninitialised globals (continued from commons.c; IDO stops laying out BSS in
 * definition order past about 256 variables in one file) that no other core C file defines yet.
 *
 * In the original these were common symbols, which the linker gathered after loader.o's
 * BSS. They are defined here in address order so the BSS after them keeps its layout.
 * Variables named by address with no declaration elsewhere are unreferenced space.
 * Move a variable into the C file that uses it when that file's BSS can take it.
 */
#include <ultra64.h>
#include "common.h"

Flags2x32 D_8004DC50;
s16 D_8004DC58;
u8 D_8004DC5A[0x2];
u8 D_8004DC5C;
u8 D_8004DC5D;
u16 D_8004DC5E;
s16 D_8004DC60;
u8 D_8004DC62[0x3];
u8 D_8004DC65;
u8 D_8004DC66[0x2];
s32 callbackFunctions[4];
u8 D_8004DC78[0x30];
s16 D_8004DCA8;
u8 D_8004DCAA[0x2];
f32 D_8004DCAC;
f32 D_8004DCB0;
f32 D_8004DCB4;
f32 D_8004DCB8;
s16 D_8004DCBC;
u8 D_8004DCBE[0x2];
f32 D_8004DCC0;
f32 D_8004DCC4;
f32 D_8004DCC8;
u8 D_8004DCCC[0x4];
VehicleInstance vehicleInstances[0x80];
s32 D_80050AD0;
s32 D_80050AD4;
BuildingInstance buildingInstances[0xFF];
Unk800522C0 doors[0x20]; // (US D_800522C0) (src: EXE, high)
s32 D_80052540;
s32 D_80052544;
u32 buildingInteriorToLoadId;
s32 D_8005254C;
s32 D_80052550;
s16 D_80052554;
u8 D_80052556[0x2];
s32 D_80052558;
u8 D_8005255C[0x4];
BuildingCollisionVolume bcPoints[0x6D]; // (US D_80052560) (src: EXE, high)
u8 D_80052AAC[0x4];
u8 D_80052A80[0x8];
s32 D_80052A88;
s32 D_80052A8C;
u32 D_80052A90;
D_801FEA30_Row *terrainHeightmap;
Unk80052A98 D_80052A98[1];
u8 D_80052AA0[0x4];
u8 D_80052AA4[0x4];
u8 D_80052AA8[0x20];
s16 transitionRequest;
u8 D_80052ACA;
u8 D_80052ACB;
u8 D_80052ACC;
u8 gameInfoFlags;
u8 D_80052ACE[0x2];
s32 D_80052AD0;
s32 D_80052AD4;
s32 D_80052AD8;
s32 gameplayMode;
s32 D_80052AE0;
u8 D_80052AE4[0x4];
Unk80052B2C D_80052AE8;
Unk80052B2C *D_80052B2C;
u8 D_80052B30[0x4];
VehicleInstance *CurrentPlayerVehicle;
s32 cpuFramePrepTime;
s32 gfxTaskLatency;
Unk80052B40 D_80052B40;
u8 D_80052B46[0x2];
Unk80052B48 D_80052B48;
u8 D_80052B4E[0x2];
Unk80052B40 D_80052B50;
u8 D_80052B56[0x2];
s32 D_80052B58;
u8 D_80052B5C[0x4];
Mtx D_80052B60;
Mtx D_80052BA0;
s8 D_80052BE0[0x1000];
s16 D_80053BE0;
s16 D_80053BE2;
s16 D_80053BE4;
u8 D_80053BE6[0x2];
f32 D_80053BE8;
f32 D_80053BEC;
s16 D_80053BF0;
s16 D_80053BF2;
s16 D_80053BF4;
s16 D_80053BF6;
s16 D_80053BF8;
s16 D_80053BFA;
s16 D_80053BFC;
s16 D_80053BFE;
u8 D_80053C00[0x80];
s16 D_80053C80;
s16 D_80053C82;
s16 D_80053C84;
s16 D_80053C86;
s16 D_80053C88;
u8 D_80053C8A[0x2];
s32 D_80053C8C;
s16 D_80053C90;
s16 D_80053C92;
s16 D_80053C94;
s16 D_80053C96;
s32 D_80053C98;
u8 D_80053C9C[0x4];
u8 D_80053CA0[0x9C8];
s32 D_80054668[6];
s32 D_80054680;
u8 D_80054684[0x4];
u8 D_80054688[0x5608];
Unk800476C8 D_80059C90[2];
s16 D_80059CD0;
s16 effectOffsetX;
s16 effectOffsetY;
s16 D_80059CD6;
s16 D_80059CD8;
u8 D_80059CDA[0x2];
UnkE830ModeEntry *D_80059CDC;
f32 D_80059CE0;
u8 D_80059CE4[0x4];
u8 D_80059CE8[0x1E00];
Unk8005BAE8 *D_8005BAE8;
s32 D_8005BAEC;
s32 gameTime;
u8 D_8005BAF4[0x4];
u8 D_8005BAF8[0x8];
OSMesg siacs_bss_0000;
u8 D_8005BB04[0x4];
OSMesgQueue __osSiAccessQueue;
u8 *D_8005BB20;
Vp *currentViewport; // (US D_8005BB24) (src: GUESS, high)
s32 D_8005BB28;
Gfx *displayListCursor;
Gfx *D_8005BB30;
Vtx *vertexCursor;
Mtx *matrixCursor;
s32 D_8005BB3C;
s32 D_8005BB40;
u8 D_8005BB44[0x4];
s32 D_8005BB48[1];
s32 D_8005BB4C[1];
u64 D_8005BB50;
u8 D_8005BB58[0x400];
u64 D_8005BF58;
u8 D_8005BF60[0x800];
u64 D_8005C760;
u8 D_8005C768[0x800];
u64 D_8005CF68;
u8 D_8005CF70[0x8000];
u64 D_80064F70;
u8 D_80064F78[0x1000];
u64 D_80065F78;
u8 D_80065F80[0x800];
u64 D_80066780;
u8 D_80066788[0xC00];
OSThread idleThread; // (US D_80067388) (src: GUESS, high)
OSThread graphicsThread; // (US D_80067538) (src: GUESS, high)
OSThread gameThread; // (US D_800676E8) (src: GUESS, medium)
OSThread controllerThread; // (US D_80067898) (src: GUESS, high)
OSThread loadingThread; // (US D_80067A48) (src: GUESS, medium)
u8 D_80067BF8[0x1B0];
OSThread D_80067DA8;
OSMesgQueue audioDmaMesgQueue; // (US D_80067F58) (src: GUESS, high)
OSMesgQueue piDmaMesgQueue; // (US D_80067F70) (src: GUESS, high)
OSMesgQueue levelLoadDoneMesgQueue; // (US D_80067F88) (src: GUESS, high)
OSMesgQueue spEventMesgQueue; // (US D_80067FA0) (src: GUESS, high)
OSMesgQueue viRetraceMesgQueue; // (US D_80067FB8) (src: GUESS, high)
OSMesgQueue audioRomDmaMesgQueue; // (US D_80067FD0) (src: GUESS, high)
OSMesg spEventMesgBuffer; // (US D_80067FE8) (src: GUESS, high)
OSMesg viRetraceMesgBuffer; // (US D_80067FEC) (src: GUESS, high)
OSMesg piDmaMesgBuffer[0x10]; // (US D_80067FF0) (src: GUESS, high)
OSMesg levelLoadDoneMesgBuffer; // (US D_80068030) (src: GUESS, high)
OSMesg audioRomDmaMesgBuffer; // (US D_80068034) (src: GUESS, high)
OSMesg D_80068038;
u8 D_8006803C[0x4];
OSMesg piManagerCommandBuffer[8]; // (US D_80068040) (src: GUESS, high)
OSMesgQueue piManagerCommandQueue; // (US D_80068060) (src: GUESS, high)
s16 D_80068078;
u8 D_8006807A[0x2];
s32 D_8006807C;
s32 D_80068080;
s32 displayWidth;
s32 screenHeight;
f32 videoInterfaceXScale;
f32 videoInterfaceYScale;
f32 D_80068094;
f32 D_80068098;
s32 D_8006809C;
OSSched scheduler;
u64 D_80068328;
u8 D_80068330[0x108C];
u8 __osContPifRam[0x4];
u8 D_800693C0[0xF70];
OSIoMesg D_8006A330[0x32];
OSMesg audioDmaMesgBuffer[0x32]; // (US D_8006A7E0) (src: GUESS, high)
OSMesg displayListDoneMesgBuffer; // (US D_8006A8A8) (src: GUESS, high)
u8 D_8006A8AC[0x4];
OSMesgQueue displayListDoneMesgQueue; // (US D_8006A8B0) (src: GUESS, high)
OSMesg frameStartMesgBuffer; // (US D_8006A8C8) (src: GUESS, high)
u8 D_8006A8CC[0x4];
OSMesgQueue frameStartMesgQueue; // (US D_8006A8D0) (src: GUESS, high)
OSMesg controllerInitDoneMesgBuffer; // (US D_8006A8E8) (src: GUESS, medium)
u8 D_8006A8EC[0x4];
OSMesgQueue controllerInitDoneMesgQueue; // (US D_8006A8F0) (src: GUESS, medium)
OSMesgQueue gfxSchedulerMesgQueue; // (US D_8006A908) (src: GUESS, high)
OSMesg gfxSchedulerMesgBuffer[8]; // (US D_8006A920) (src: GUESS, high)
BhGfxTask D_8006A940[2];
s32 unpackedSize;
s32 D_8006AA64;
u8 *D_8006AA68;
s32 D_8006AA6C;
s32 D_8006AA70;
s32 D_8006AA74;
u8 D_8006AA78[0x8];
SoundNode *D_8006AA80;
SoundNode *D_8006AA84;
SoundNode *D_8006AA88[0x10];
SoundNode *D_8006AAC8;
u8 D_8006AACC[0x4];
s32 D_8006AAD0[0x10];
