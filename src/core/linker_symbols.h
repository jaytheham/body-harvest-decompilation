#ifndef CORE_LINKER_SYMBOLS_H
#define CORE_LINKER_SYMBOLS_H

extern s16 D_80047710; // the outside debug menu's "TestNum1" (A40B0.c), as are the next seven
extern s16 D_80047712;
extern s16 D_80047714;
extern s16 D_80047716;
extern s16 D_80047718;
extern u16 D_8004771A;
extern s16 D_8004771C;
extern s16 D_8004771E;
extern s16 D_80047720;
extern s16 D_80047722;
extern s16 D_80047724;
extern s16 D_80047726;
extern u64 D_8002DEE0_2EAE0[];
extern u64 D_8002F310_2FF10[];
extern u8 D_800431C9;
extern s32 D_80047584;
extern s8 D_8004758B;
extern OSContPad currentControllerStates[4]; // 0x80047588
extern s32 D_800475F0;
extern s16 D_800476A0;
extern s16 D_800476A2; // enables input?
extern s16 D_80047712;
extern s16 D_80047714;
extern s16 D_8004771E;
extern s32 D_8004772C;
extern s32 D_80047730;
extern s32 D_80047734;
extern u8 D_80047738;
extern u8 D_80047739;
extern u8 D_8004773A;
extern u8 D_80047743; // World fog red value
extern u8 D_80047744; // World fog green value
extern u8 D_80047745; // World fog blue value
extern s16 weaponSelect; // Current selected weapon slot?
extern s16 inventorySelect;
extern u8 D_8004794C;
extern s16 D_8004794E;
extern s16 cameraViewYaw; // AI - cameraViewYaw: the direction the camera looks in, read by the terrain and object culls (measured) (US D_80047950) (src: TRACE, high)
extern f32 D_80047954;
extern f32 D_80047958;
extern f32 D_8004795C;
extern f32 D_80047960;
extern s16 D_80047964;
extern s32 D_80047968;
extern s16 D_80047970[256];
extern Unk158330SavedRoomState D_80047B70;
extern s32 D_80047D30;
extern s16 D_80047D40[0x100];
extern s32 D_80047F40[8];
extern s16 D_80047F7E; // Last item of an array of powerup values?
extern u8 D_80047F80;
extern s32 currentSaveFileIndex; // 0x80047F84
extern s32 D_80047F88;
extern s32 D_80047F8C;
extern s32 currentLevel; // 80047f90
extern s32 currentShieldWallIndex; // Current stage of level? (US D_80047F94) (src: GUESS, medium)
extern s32 beaconsDeployed; // beacon states - how many save beacons have been deployed (US D_80047F98) (src: TRACE, high)
extern s32 warpPointNumber; // WarpPointNumber
extern s32 levelsCompleted; // stage of level
extern u8 D_80047FA8[6]; /* save data bytes */
extern u8 D_80047FAE;
extern SaveSummary D_80047FB8[5];
extern SaveSummary D_80048008;
extern u8 D_80048025;
extern s16 alienArtefacts; // alien artifacts
extern s16 D_80048028;
extern s32 D_8004802C;
extern u8 currentObjective; // Current objective
extern s32 showDemoText; // 0x80048034
extern u8 D_80048038[];
extern u8 D_8004813F;
extern s16 aAmmunition[]; // current ammo counts array
extern s8 D_80048168; // numHumansEatenToSpawnMutant
extern s16 D_8004816A; // numHumansKilled - Human Meter total
extern s16 D_8004816C;
extern s16 D_8004816E; // living humans "harvested" - a dead human eaten by harvester does NOT increase this
extern s16 D_80048170; // humans "killed" not harvested
extern s16 D_80048176;
extern s32 D_8004817C; // bookkeeping for Doodlebugs during Greece ambulance mission
extern s32 D_80048180;
extern s32 D_80048184;
extern s32 D_80048188;
extern s32 D_8004818C;
extern s32 D_80048190;
extern s16 D_800481A4; // 0x800481A4 = alienInstances[0].unk0C
extern u8 D_800481CE; // 0x800481CE = alienInstances[0].unk36
extern AlienInstance alienInstances[0xFF]; // 0x80048198
extern s32 D_8004D148; // is Snared cheat disabled
extern s32 D_8004D14C; // AI - Mission active/completion flag (set to 0x73 on complete)
extern s32 D_8004D150; // AI - Mission completed set bitmask/pointer
extern s32 missionCompleteSet; // AI - Mission failure set bitmask/pointer (US D_8004D154) (src: EXE, high)
extern s32 missionFailSet; // AI - Mission success set bitmask/pointer (US D_8004D158) (src: EXE, high)
extern u8 D_8004D160[]; // AI - Mission character/actor ID pairs [id, spawnedInstance]
extern u8 D_8004D17E; // AI - Mission random object count
extern MissionCommand D_8004D180[]; // AI - Selected random object entries (3-byte each, max 16)
extern u8 D_8004D1AD; // AI - Mission init flag (initialized to 0xFF)
extern u8 D_8004D1B0[]; // AI - Mission flag array (cleared by command opcode 0xA3)
extern u8 D_8004D1B2; // AI - Part of mission flag array D_8004D1B0
extern u8 D_8004D1BE; // AI - Mission slot age counter (incremented periodically)
extern u8 D_8004D1BF; // AI - Mission init marker (initialized to 0xFF)
extern s16 D_8004D1C0; // AI - Mission state flag (reset on flag-clear command)
extern MissionCondEntry D_8004D1C8[]; // AI - Dialogue condition entries (max 64, 6 bytes each)
extern MissionGameCondition D_8004D348[]; // AI - Game condition entries (9 bytes each, max 255)
extern s32 D_8004DC40; // AI - Mission state (-1 = uninitialized)
extern u32 D_8004DC54; // same address as D_8004DC50.unk4
extern s16 D_8004DC58; // counter used for some events like Greece suburbs fire and plane training
extern u8 D_8004DC5C; // weapon crystal count
extern u16 D_8004DC5E; // total alien artifact count
extern s16 D_8004DC60;
extern s16 D_8004DCA8;
extern f32 D_8004DCAC;
extern f32 D_8004DCB0;
extern f32 D_8004DCB4;
extern f32 D_8004DCB8;
extern s16 D_8004DCBC;
extern f32 D_8004DCC0;
extern VehicleInstance vehicleInstances[0x80]; // 8004DCD0
extern s16 D_8004DCD2;
extern s16 D_8004DCD4;
extern s16 D_8004DCEC;
extern u16 D_8004DCF0;
extern f32 D_8004DD00;
extern f32 D_8004DD04;
extern f32 D_8004DD08;
extern s32 D_80050AD0;
extern s32 D_80050AD4; // AI - the pause menu's chosen item, also used as the selected weapon slot (stored in AAA70.c and 173B60.c); 101840.c turns 3, 0xD and 0xC into modes 0, 0x10 and 8 (read from the code)
extern BuildingInstance buildingInstances[0xFF]; // 0x80050AD8
extern Unk800522C0 doors[0x20];
extern s32 D_80052540;
extern s32 D_80052544;
extern u32 buildingInteriorToLoadId; // 0x80052548
extern s32 D_8005254C;
extern s32 D_80052550;
extern s16 D_80052554; // value seems generally used for bridges being animated in Greece (lowering or being destroyed)
extern BuildingCollisionVolume bcPoints[];
extern u8 D_80052A7C[];
extern s32 D_80052A88;
extern s32 D_80052A8C;
extern u32 D_80052A90; // millseconds played in current level
extern D_801FEA30_Row *terrainHeightmap; // AI - Pointer to the center cell [0x80][0x80] of the terrain tile grid. (US D_80052A94) (src: GUESS, medium)
extern Unk80052A98 D_80052A98[]; // LevelStats
extern s16 transitionRequest; // (US D_80052AC8) (src: GUESS, medium)
extern u8 D_80052ACA; // GamePhase
extern u8 D_80052ACB; // Rendering Flags? 1=Shadows 2=Objects
extern u8 D_80052ACC; // Force 30/25 FPS max (NTSC/PAL)
typedef enum D_80052ACDFlags {
	D_80052ACD_FLAG_USE_BLACK_ADAM_MODEL = 0x2,
	D_80052ACD_FLAG_CHEAT_SNUFFLE = 4,
	D_80052ACD_FLAG_SUPERHERO_MODE = 0x20, // Superhero difficulty, saved with the slot. Hero mode (EASY_SELECTED clear) is always its base
	D_80052ACD_FLAG_EASY_MODE = 0x40,
	D_80052ACD_FLAG_EASY_SELECTED = 0x80, // Easy/Zero chosen on the difficulty screen, saved with the slot; clear = Hero
} D_80052ACDFlags;
extern u8 gameInfoFlags; // Bitflags. See D_80052ACDFlags. (US D_80052ACD) (src: EXE, high)
extern s32 D_80052AD0;
extern s32 D_80052AD4;
extern s32 D_80052AD8;
extern s32 gameplayMode; // 80052adc
extern s32 D_80052AE0;
extern Unk80052B2C D_80052AE8;
extern Unk80052B2C* D_80052B2C;
extern VehicleInstance *D_80052B34_Read;
extern VehicleInstance* D_80052B34; // Ptr to active vehicle instance
extern s32 cpuFramePrepTime; // CPU frame preparation time: elapsed time from the scheduler starting a frame until the gameplay thread signals that its work is complete, before graphics-task submission. (US D_80052B38) (src: GUESS, medium)
extern s32 gfxTaskLatency; // Graphics-task completion latency: elapsed time from just after graphics-task submission until the scheduler receives its completion message. (US D_80052B3C) (src: GUESS, medium)
extern Unk80052B40 D_80052B40;
extern s16 D_80052B40_HudX;
extern s16 D_80052B44;
extern Unk80052B48 D_80052B48;
extern Unk80052B48 D_80052B48_Reset;
extern Unk80052B40 D_80052B50;
extern s16 D_80052B54;
extern s16 D_80053BF0;
extern u8 D_80053BF1;
extern s16 D_80053BF2;
extern u8 D_80053BF3;
extern s16 D_80053BF4;
extern u8 D_80053BF5;
extern s16 D_80053BF6;
extern s16 D_80053BF8;
extern u8 D_80053BF9;
extern s16 D_80053BFA;
extern u8 D_80053BFB;
extern s16 D_80053BFC;
extern u8 D_80053BFD;
extern s16 D_80053BFE;
extern s32 D_80053C8C;
extern s16 D_80059CD0;
extern u8* D_8005BB20;
extern Vp *currentViewport; // (US D_8005BB24) (src: GUESS, high)
extern Gfx *displayListCursor; // (US D_8005BB2C) (src: GUESS, high)
extern Gfx *D_8005BB30;
extern Vtx *vertexCursor; // (US D_8005BB34) (src: GUESS, high)
extern Mtx *matrixCursor; // (US D_8005BB38) (src: GUESS, high)
extern s32 D_8005BB3C;
extern s32 D_8005BB48[]; // ptr to framebuffer A
extern s32 D_8005BB54;
extern s32 D_8005BF5C;
extern s32 D_8005C764;
extern s32 D_8005CF6C;
extern s32 D_80064F74;
extern s32 D_80065F7C;
extern s32 D_80066784;
extern OSMesgQueue audioDmaMesgQueue;
extern OSMesgQueue piDmaMesgQueue;
extern OSMesgQueue levelLoadDoneMesgQueue;
extern OSMesg D_80068038;
extern s16 D_80068078;
extern s32 D_80068080;
extern s32 displayWidth; // (US D_80068084) (src: GUESS, high)
extern s32 D_80068084_TextRead;
extern s32 screenHeight; // (US D_80068088) (src: GUESS, high)
extern OSSched scheduler; // (US D_800680A0) (src: GUESS, high)
extern s32 D_8006832C;
extern OSIoMesg D_8006A330[];
extern OSMesgQueue displayListDoneMesgQueue;
extern OSMesgQueue frameStartMesgQueue;
extern OSMesgQueue controllerInitDoneMesgQueue;
extern s32 D_8006AA6C;
extern s32 D_8006AA70;
extern SoundNode *D_8006AAC8;
extern ALCSeq *D_8006AB28;
extern s32 D_8006AB38;
extern s32 D_8006AB88;
extern u8 commsMessages[0x1800]; // english comms strings
extern u8 commsSentenceInfo[0x40];
extern u8 commsDialogueOffsets[0x100]; // english comms strings offsets (accessed as u16[] via dialogueOffsets)
extern u16 *dialogueOffsets;
extern u16 *D_8006C554;
extern s16 talkyIndex;
extern s8 wayPointX;
extern s8 wayPointZ;
extern u16 D_8006C6C4;
extern u16 D_8006C6C6;
extern u8 D_800481BC; // alienInstances[0].unk24

#endif
