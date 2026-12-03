#ifndef OVERLAY_GAMEPLAY_OUTSIDE_MISSIONS_H
#define OVERLAY_GAMEPLAY_OUTSIDE_MISSIONS_H

/* Functions defined in missions.c. */
void func_80073DC0_82D70(s32);
void func_80074204_831B4();
int func_800744E0_83490(u8 arg0);
u8 ReadMissionByte(void);
u8 PeekMissionByte(void);
void func_80074578_83528(u8 *arg0);
s32 func_800745F0_835A0(void);
void ParseRandomObject(void);
void func_80074970_83920(void);
void ParseMissionInfo(void);
void ParseGameConditions(void);
void ParseMissionConditions(void);
void ParseDialogueConditions(void);
void func_800755E0_84590(void);
void func_8007562C_845DC(void);
void ParseMissionFile(void);
void func_80075AA4_84A54(void);
void func_80075E50_84E00(void);
s32 func_80076088_85038(s32 arg0);
s32 func_80076208_851B8(s32 arg0);
void func_8007622C_851DC(s32 arg0);
void func_800762A8_85258();
s32 func_8007643C_853EC(s32 arg0);
s32 func_800765C4_85574(s32 arg0);
void func_8007679C_8574C(s16);
void func_80076820_857D0(void);

extern s32 D_8004D15C; // AI - Mission tile-data-complete set bitmask/pointer
extern s8 D_8004D342; // AI - Dialogue condition counter (initialized to 0)
extern s32 D_8013BAC0_14AA70[][4]; // AI - Level-to-mission-ID mapping table (5 levels, 4 IDs each)
extern s32 D_80149470; // AI - Mission counter (incremented per mission parsed)
extern s16 D_80149474; // AI - Current mission ID (set by flag-clear command, 0xFF = none)
extern s32 D_80149478[16]; // AI - Mission callback function pointers (max 16); the game runs every non-zero entry each frame (measured: writing 0x800734AC, the fly cheat's function, into a free slot made the left stick fly Adam, and Z cleared the slot again)
extern u8* D_801494B8; // AI - Mission data stream pointer
extern u8 D_801494BC; // AI - Current byte from mission data stream
extern MissionCondEntry D_801494C0[]; // AI - Mission condition entries (max 128, 6 bytes each)
extern u8 D_801497BA; // AI - Secondary/special mission entry buffer (6-byte entries, max 128)
extern MissionCondEntry *currentMissionEntry; // AI - Pointer to current mission condition entry (was D_801497C0, src: GUESS, medium)
extern MissionGameCondition *D_801497C4; // AI - Pointer to current game condition entry
extern MissionCommand D_801497C8[]; // AI - Mission command buffer (3-byte entries, max 254)
extern MissionCommand D_80149AC8[]; // AI - Random object scratch space (3-byte entries)
extern u8 D_80149AF8[]; // AI - Wave entry / random object definitions (3-byte entries)
extern s32 D_80149B28; // AI - Number of mission conditions (max 128)
extern s32 D_80149B2C; // AI - Number of game conditions (max 255)
extern s32 D_80149B30; // AI - Number of mission commands (max 254)
extern s32 D_80149B34; // AI - Number of mission info entries (max 64)
extern s32 D_80149B38; // AI - Number of random objects (max 16)
extern s32 D_80149B3C; // AI - Number of dialogue conditions (max 64)
extern s32 D_80149B40; // AI - Number of command objects (max 16)
extern s32 D_80149B44; // AI - Number of characters (max 16)
extern s16 D_80149B48; // AI - Number of missions / current mission ID (max 24)
extern s16 D_80149B4A; // AI - Error flag (set to 1 on any buffer overflow)
extern u8 D_80149B50[]; // AI - Random object weight scratch buffer
extern u8 D_80149B60[][11][50]; // AI - Mission tile/map data per mission per chunk
extern MissionInfo D_8014CEF0[]; // AI - Mission info entries (4 bytes each, max 64)

#endif
