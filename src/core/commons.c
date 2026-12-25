/*
 * Core's uninitialised globals that no other core C file defines yet.
 *
 * Core's shared BSS block, from the start of core's BSS (the original links it as one
 * block: its variables belong to 1050.c, 53F0.c and others, interleaved). Defined here in
 * address order so the BSS after it keeps its layout.
 * Variables named by address with no declaration elsewhere are unreferenced space.
 * Move a variable into the C file that uses it when that file's BSS can take it.
 */
#include <ultra64.h>
#include "common.h"

Acmd *audioCmdBuffers[5]; /* two command lists, then three BhAudioTask */
u8 D_8003FB34[0x4];
OSThread audioThread; // (US D_8003FB38) (src: GUESS, high)
OSMesgQueue audioSchedulerMesgQueue; // (US D_8003FCE8) (src: GUESS, high)
OSMesg audioSchedulerMesgBuffer[8]; // (US D_8003FD00) (src: GUESS, high)
OSMesgQueue audioTaskDoneMesgQueue; // (US D_8003FD20) (src: GUESS, high)
OSMesg audioTaskDoneMesgBuffer[8]; // (US D_8003FD38) (src: GUESS, high)
ALGlobals D_8003FD58;
u8 D_8003FDA4[0x4];
u8 D_8003FDA8[0x3000];
Unk80042DA8 D_80042DA8;
u8 D_80042DB4[0x4];
Unk80042DB8 D_80042DB8[1];
u8 D_80042DCC[0x4];
u8 D_80042DD0[0x3D0];
u32 D_800431A0;
s32 D_800431A4;
s32 audioBufferCursor;
s32 D_800431AC;
u8 D_800431B0[0x4];
f32 D_800431B4;
u8 D_800431B8[0x8];
u8 saveFileBuffer[0x1BD];
u8 D_8004337D;
u8 D_8004337E[0x2];
s32 __additional_scanline;
u8 D_80043384[0x4];
OSMesgQueue motorMesgQueue;
OSMesg D_800433A0;
OSMesg D_800433A4;
OSMesgQueue rumbleCommandMesgQueue; // (US D_800433A8) (src: GUESS, high)
OSMesg rumbleCommandMesgBuffer; // (US D_800433C0) (src: GUESS, high)
u8 D_800433C4[0x4];
OSThread rumbleThread; // (US D_800433C8) (src: GUESS, high)
u8 D_80043578[0x4000];
Unk80047578 D_80047578;
u8 D_80047580[0x4];
s32 D_80047584;
OSContPad currentControllerStates[4];
OSContPad D_800475A0[4];
OSContPad D_800475B8[4];
OSContPad D_800475D0;
u8 D_800475D6[0x2];
u16 controllerButtonStates[4];
u16 previousControllerButtonStates[4];
s32 D_800475E8;
s32 D_800475EC;
s32 D_800475F0;
s32 D_800475F4;
u32 D_800475F8;
u32 D_800475FC;
s32 D_80047600;
s32 D_80047604;
u8 D_80047608;
u8 D_80047609;
u8 D_8004760A[0x3];
u8 D_8004760D;
u8 D_8004760E[0x2];
OSPfs D_80047610;
u8 D_80047678;
u8 D_80047679;
u8 D_8004767A[0x2];
s32 D_8004767C;
s32 D_80047680;
s32 D_80047684;
s32 D_80047688;
s32 D_8004768C;
s32 D_80047690;
s32 D_80047694;
u32 D_80047698;
s32 __osActiveQueue2;
s16 D_800476A0;
s16 D_800476A2;
s32 D_800476A4;
s32 D_800476A8;
s32 D_800476AC;
s32 D_800476B0;
u8 D_800476B4[0x4];
u8 D_800476B8[0x8];
s32 D_800476C0;
u8 D_800476C4[0x4];
Unk800476C8 D_800476C8[2];
s32 D_80047708;
s32 D_8004770C;
s16 D_80047710;
s16 D_80047712;
s16 D_80047714;
s16 D_80047716;
s16 D_80047718;
u16 D_8004771A;
s16 D_8004771C;
s16 D_8004771E;
s16 D_80047720;
s16 D_80047722;
s16 D_80047724;
s16 D_80047726;
s16 D_80047728;
u8 D_8004772A[0x2];
s32 D_8004772C;
s32 D_80047730;
s32 D_80047734;
u8 D_80047738;
u8 D_80047739;
u8 D_8004773A;
u8 D_8004773B;
Unk8004773C D_8004773C;
u8 D_8004773F;
Unk8004773C D_80047740;
u8 D_80047743;
u8 D_80047744;
u8 D_80047745;
u8 D_80047746[0x2];
u16 D_80047748;
u8 D_8004774A[0x3];
u8 D_8004774D;
u8 D_8004774E[0x2];
u8 D_80047750[0x1F8];
s16 weaponSelect; // (US D_80047948) (src: EXE, high)
s16 inventorySelect; // (US D_8004794A) (src: EXE, high)
u8 D_8004794C;
u8 D_8004794D;
s16 D_8004794E;
s16 cameraViewYaw;
u8 D_80047952[0x2];
f32 D_80047954;
f32 D_80047958;
f32 D_8004795C;
f32 D_80047960;
s16 D_80047964;
u8 D_80047966[0x2];
s32 D_80047968;
u8 D_8004796C[0x4];
s16 D_80047970[256];
Unk158330SavedRoomState D_80047B70;
s16 D_80047D40[0x100];
s32 D_80047F40[8];
s16 D_80047F60[0xF];
s16 D_80047F7E;
u8 D_80047F80;
u8 D_80047F81;
u8 D_80047F82[0x2];
s32 currentSaveFileIndex;
s32 D_80047F88;
s32 D_80047F8C;
s32 currentLevel;
s32 currentShieldWallIndex;
s32 beaconsDeployed;
s32 warpPointNumber; // (US D_80047F9C) (src: EXE, high)
s32 levelsCompleted; // (US D_80047FA0) (src: EXE, medium)
u8 D_80047FA4[0x4];
u8 D_80047FA8[6];
u8 D_80047FAE;
u8 D_80047FAF;
u8 D_80047FB0[0x8];
SaveSummary D_80047FB8[5];
u8 D_8004801C[0x4];
s32 D_80048020;
u8 D_80048024;
u8 D_80048025;
s16 alienArtefacts; // (US D_80048026) (src: EXE, high)
s16 D_80048028;
u8 D_8004802A[0x2];
s32 D_8004802C;
u8 currentObjective; // (US D_80048030) (src: EXE, high)
u8 D_80048031;
u8 D_80048032[0x2];
s32 showDemoText;
u8 D_80048038[0x100];
u8 weaponSlots[WEAPON_SLOT_COUNT]; // Mod: was [7], and the last byte was the unused D_8004813F
s16 aAmmunition[0x14]; // Mod: was [0x12], though InitAmmunition always wrote [18] and [19]; [18] is the flamethrower's. // (US D_80048140) (src: EXE, high). [11] was D_80048156, [14..17] the alpha tank ammos (were D_8004815C/5E/60/62)
u8 D_80048164[0x4];
s8 D_80048168;
u8 D_80048169;
s16 D_8004816A;
s16 D_8004816C;
s16 D_8004816E;
s16 D_80048170;
s16 D_80048172;
s16 D_80048174;
s16 D_80048176;
s32 D_80048178;
s32 D_8004817C;
s32 D_80048180;
s32 D_80048184;
s32 D_80048188;
s32 D_8004818C;
s32 D_80048190;
s32 D_80048194;
AlienInstance alienInstances[0xFF];
s32 D_8004D148;
s32 D_8004D14C;
s32 D_8004D150;
s32 missionCompleteSet;
s32 missionFailSet;
s32 D_8004D15C;
u8 D_8004D160[1];
u8 D_8004D161;
u8 D_8004D162[0x3];
u8 D_8004D165;
u8 D_8004D166[0x2];
u8 D_8004D168[0x18];
MissionCommand D_8004D180[0x10];
u8 D_8004D1B0[1];
u8 D_8004D1B1;
u8 D_8004D1B2;
u8 D_8004D1B3;
u8 D_8004D1B4[0x4];
u8 D_8004D1B8;
u8 D_8004D1B9;
u8 D_8004D1BA[0x3];
u8 D_8004D1BD;
u8 D_8004D1BE[0x2];
s16 D_8004D1C0;
u8 D_8004D1C2[0x3];
u8 D_8004D1C5;
u8 D_8004D1C6[0x2];
MissionCondEntry D_8004D1C8[0x3F];
s8 D_8004D342;
u8 D_8004D343;
u8 D_8004D344[0x4];
MissionGameCondition D_8004D348[1];
u8 D_8004D351;
u8 D_8004D352[0x3];
u8 D_8004D355;
u8 D_8004D356[0x2];
u8 D_8004D358[0x8E8];
s32 D_8004DC40;
u8 D_8004DC44[0x4];
BitFlags64 D_8004DC48;
