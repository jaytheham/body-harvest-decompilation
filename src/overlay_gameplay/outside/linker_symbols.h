#ifndef OVERLAY_GAMEPLAY_OUTSIDE_LINKER_SYMBOLS_H
#define OVERLAY_GAMEPLAY_OUTSIDE_LINKER_SYMBOLS_H

extern u8 _overlay_gameplay_outsideSegmentStart[];
extern u8 _overlay_gameplay_outsideSegmentRomStart[];
extern u8 _overlay_gameplay_outsideSegmentRomEnd[];

extern u8 D_8013C1A7[];
extern Unk8014DD50 *D_8013C738;
extern Unk8014DD50 D_8013CA24[];
extern Unk8014DD50 *D_8013CB8C;
extern u8 D_8013CBA4;
extern s16 D_8013CBB4;
extern u8 D_8013CBBC;
extern DebugPropEntry D_8013CBC0[];
extern Unk80157600 D_8013D1B0;
extern s32 D_8013D580;
extern Unk80052B40 D_8013D588;
extern Vtx D_8013D5E8[4];
extern EffectRgb D_8013E3C0_14D370[5];
extern s32 D_8013E450;
extern Unk8013E45C D_8013E45C[];
extern u8 D_80140768[];
extern u8 D_80140C70[4];
extern u8 D_80140C74[4];
extern s32 D_80140C78;
extern s32 D_80140C84;
extern s32 D_80140C88;
extern s32 D_80140C8C;
extern s32 D_80140C90;
extern s32 D_80140C94;
extern s32 D_80140C98;
extern s32 D_80140C9C;
extern s32 D_80140CA0;
extern u8 D_80140DA8[];
extern u8 D_80140DC0[];
extern char D_80140DD8[];
extern char D_80140DEC[];
extern char D_80140E08[];
extern char D_80140E1C[];
extern char D_80140E3C[];
extern char D_80140E58[];
extern char D_80140E6C[];
extern char D_80140E88[];
extern char D_80140EA0[];
extern char D_80140EC0[];
extern char D_80140ED0[];
extern char D_80140EE4[];
extern char D_80140EF8[];
extern char D_80140F10[];
extern char D_80140F28[];
extern char D_80140F40[];
extern char D_80140F58[];
extern char D_80140F70[];
extern char D_80140F84[];
extern char D_80140F98[];
extern char D_80140FB0[];
extern char D_80140FC4[];
extern char D_80140FDC[];
extern char D_80140FF4[];
extern char D_8014100C[];
extern char D_80141020[];
extern char D_80141034[];
extern char D_80141050[];
extern char D_80141068[];
extern char D_8014107C[];
extern char D_80141090[];
extern char D_801410A4[];
extern char D_801410BC[];
extern char D_801410C0[];
extern char D_801410C8[];
extern char D_801410DC[];
extern char D_801410F8[];
extern f32 D_801411A0;
extern f32 D_801411A4;
extern f32 D_801424E0;
extern char D_80144828[];
extern char D_80144840[];
extern char D_80144868;
extern char D_80144880;
extern TileCoord D_801475F0[];
extern s16 D_80148690;
extern s32 D_80149380;
extern s32 D_80149398;
extern s32 D_8014939C;
extern s32 D_801493A0;
extern s32 D_801493A4;
extern s16 D_801493A8;
extern s32 D_801493AC;
extern s32 D_801493B0;
extern s32 D_801493B4;
extern s32 D_801493B8;
extern s32 D_801493BC;
extern s32 D_801493C0;
extern s32 D_801493C4;
extern s32 D_801493C8;
extern s32 D_801493CC;
extern s32 D_801493D0;
extern u16 D_801493D6;
extern s16 D_801493D8;
extern s16 D_801493DC;
extern s16 D_801493E0;
extern s16 D_801493E2;
extern s16 D_80149404;
extern s16 D_8014940E;
extern s16 loadWindowCenterX; // AI - loadWindowCenterX: centre X of the 19x19 terrain window, copied each frame from the camera record +0x3C (measured) (US D_80149434) (src: TRACE, high)
extern s16 loadWindowCenterZ; // AI - loadWindowCenterZ: centre Z of the same window, copied from the camera record +0x3E (measured) (US D_80149436) (src: TRACE, high)
extern s16 D_80149440;
extern s32 D_801494B4; // AI - Mission callback active flag / callback count
extern u8 D_80149B25; // AI - Mission flag init byte (initialized to 0xFF)
extern u8 D_8014CCCA; // AI - Mission info initialization source data
extern u8 D_8014CFF0[]; // AI - Random object weight pair buffer
extern u8 D_8014D16E; // AI - Mission condition data byte
extern s16 D_8014D17C; // AI - Mission completed set pointer
extern s16 D_8014D17E; // AI - Mission random object count
extern s16 D_8014D180; // AI - Selected random object entries pointer
extern s16 D_8014D188[]; // AI - Mission info continuation counts per mission
extern s16 D_8014D1B6; // AI - Mission counter (initialized to 0)
extern u32 D_8014D1B8[]; // AI - Mission object/alien used bitmask (7 entries)
extern u8 D_8014D408[];
extern u8 D_8014D507;
extern u8 D_8014D509;
extern u8 D_8014D50A;
extern u8 D_8014D510[]; // AI - the active-object list: indices of the aliens with ALIEN_FLAG_UNKB set, at most 0x40, D_8014ECCC of them in use (read from the code)
extern Unk8014DD50 D_8014DD50[];
extern Unk8014DD5C D_8014DD5C[];
extern u32 D_8014ECCC; // AI - number of entries in use in D_8014D510 (read from the code)
extern s16 D_8014ECF0;
extern s32 D_8014ED04;
extern s32 D_8014ED08;
extern f32 D_8014ED10;
extern f32 D_8014ED14;
extern s16 D_8014ED42;
extern s16 D_8014ED44;
extern s16 D_8014ED46;
extern s16 D_8014ED48;
extern s16 D_8014ED4A;
extern s16 D_8014ED50;
extern s16 pauseMenuQuitConfirm;
extern s16 pauseMenuAlpha;
extern Mtx D_8014ED98;
extern s16 D_8014EDD8;
extern u16 D_8014EDDC;
extern u16 D_8014EDDE;
extern s16 pauseMenuAlpha_Text2;
extern s16 pauseMenuAlpha_Write;
extern ScannerTexture D_8014EDE0;
extern f32 D_8014F1E4;
extern f32 D_8014F1E8;
extern f32 D_8014F1EC;
extern f32 D_8014F1F0;
extern s16 D_8014F1FA;
extern u32 D_8014F20C;
extern u32 D_8014F210[0x20][8];
extern u32 D_8014F5F0[8];
extern s32 D_8014F610;
extern s32 D_8014F6C8;
extern s32 D_8014F7F0;
extern u32 D_8014F820;
extern s32 D_8014F828;
extern u8 D_80151DD0; // state tracker for effects used by human meter/game over and black adam death
extern u8 D_8015273E;
extern s16 D_80152C96; // AI - number of entries in D_80152CA0 (measured: 0, then 1 after the invincibility cheat's shield was added)
extern Unk80152CA0Entry D_80152CA0[]; // AI - the shield list, 3 bytes per entry; the invincibility cheat adds one and sets VEHICLE_FLAG_SHIELDED on the player
extern Unk800E614CFxSlot D_801538C4;
extern CameraBasis D_80153AB8;
extern s16 D_80153BAC;
extern s16 D_80153BAE;
extern s16 D_80153BB0;
extern s32 precipitationParticleCount; // US D_80154300
extern Unk80154318Entry effectUnits[]; // (US D_80154318) (src: GUESS, high)
extern s32 D_80157570;
extern s16 D_80157574;
extern s16 D_80157576;
extern s16 D_80157578;
extern s16 D_80157580; // outside camera x?
extern s16 D_80157582; // outside camera y?
extern s16 D_80157584; // outside camera z?
extern s16 D_80157586;
extern s16 D_80157588;
extern s16 D_8015758A;
extern s16 cullDisabled; // AI - cullDisabled: non-zero makes the culls report everything visible (read in IsRectangleVisibleFromCamera / func_800B960C_C85BC); it held 3 during the Greece opening cutscene and 0 after, so it is not a boolean (measured) (US D_80157590) (src: TRACE, high)
extern Gfx* D_801575A8;
extern Gfx* D_801575AC;
extern f32 D_801575C4;
extern s32 D_801575CC;
extern Unk80157600 D_80157600;
extern s32 playerStateFlags; // Player state bitflags (see PlayerStateFlags in structs.h) (US D_80157A28) (src: GUESS, high)
extern s16 D_80157A2C;
extern s32 D_80157A38;
extern s16 D_80157A3C;
extern s16 D_80157E74;
extern s32 D_80157E7C;
extern Unk80052B2C D_80157F08;
extern s16 D_80157F68;
extern f32 D_80157F78;
extern f32 D_80157F7C;
extern f32 D_80157F80;
extern f32 D_80157F84;
extern f32 D_80157F88;
extern s16 D_80157F8E; // used often as a timer for state switching/progression in cutscenes
extern s16 D_80157F92;
extern s16 D_80157F94;
extern s16 D_80157F96;
extern u8 D_80157FA0;
extern BuildingInstance *D_80157FA4;
extern s32 D_80157FA8;
extern s16 D_80157FAC;
extern s16 D_80157FAE;
extern s16 D_80157FB0;
extern s16 D_80158BC8[];
extern u8 vehicleLockCategory[]; // AI - vehicleLockCategory: one byte per vehicle slot; 0 always enterable, 2 never, the rest wait on a mission flag (measured) (US D_80158BD0) (src: TRACE, high)
extern s8 D_80158C43;
extern s8 D_80158C49;
extern s8 D_80158C4F;
extern VehicleInstance *D_80158E78;
extern u8 D_80158E80[];
extern u8 D_80158E82;
extern u8 D_80158F00[];
extern s16 *D_80158F90;
extern s16 D_80158FD8;
extern s16 D_80158FE0;
extern VehicleInstance *D_80158FE4;
extern BuildingInstance *D_80158FE8;
extern AlienInstance *D_80158FEC; // Target alien instance
extern s32 D_80158FF0;
extern s16 *D_80158FF4;
extern VehicleInstance *D_80159020;
extern s16 D_8015904C;
extern Vec3s D_80159050[];
extern s32 D_801591A8;
extern s32 D_801591AC;
extern s32 D_801591B4;
extern s32 D_801591B8;
extern s32 D_801591BC;
extern s16 D_801591C0;
extern s16 D_801591C4; // counter used to track humans during Java 3 old freighter and Siberia 3 oil rig missions
extern Unk8015F9D0 D_801591F8;
extern Vec3s D_80159218;
extern s16 D_80159226;
extern s16 D_80159236;
extern s16 D_80159260;
extern s16 D_80159262;
extern s16 D_8015929C;
extern LookAt D_801592A0;
extern s32 D_80159300;
extern s16 D_8015930E;
extern s16 D_80159318;
extern s16 drowningCounter; // (US D_8015931A) (src: TRACE, high)
extern s32 D_80159320; // Bitflags? 0x80=Surreal cheat mode enabled.
extern f32 vehicleCornerOffsetX[8]; // US D_80159D78, X corner offsets (vehicle 1: 0-3, vehicle 2: 4-7)
extern f32 vehicleCornerOffsetZ[8]; // US D_80159D98, Z corner offsets (vehicle 1: 0-3, vehicle 2: 4-7)
extern u8 D_80159DDF;
extern s16 D_80159DE0;
extern s16 D_80159DE4;
extern u16 D_80159DE2;
extern s32 D_8015EA14;
extern s32 D_8015EA1C;
extern s32 D_8015EA20;
extern s32 D_8015EA24;
extern u8 D_8015EA28;
extern f32 D_8015EA2C;
extern f32 D_8015EA30;
extern f32 D_8015EA34;
extern f32 D_8015EA38;
extern u8 D_8015EB67;
extern u16 D_8015EB84;
extern s8 D_8015EB87;
extern s32 D_8015F9EC;
extern Unk8015FAD0 D_8015FAD0[0x19];
extern s32 D_80160064;
extern CameraState D_80160080;
extern f32 D_8016016C;
extern s32 D_8016018C;
extern Unk801601F0 D_801601F0[12];
extern u8 D_801ABC10;
extern u8 D_801F1210[];
extern u8 D_801FEA10[];
/* Map texture row: 256 u16 values = 512 bytes per row.
   The heightmap (256x256) is stored across these rows; every second byte
   is non-height data.  The lower 6 bits encode four overlapping ranges:
   00-3f, 40-7f, 80-Bf, C0-FF. */
extern u16 postData[0x100][0x100]; // 256 rows of 512 bytes each (heightmap + texture data) (US D_801FEA30) (src: EXE, high)
extern u8 texBlockMap[0x1000]; // Texture map (US D_8021EA30) (src: EXE, high)
extern u16 treeStructs[][0x10]; // Terrain objects 0x1f20 total size (US D_8021FA30) (src: EXE, high)
extern u8 trees[][0x40]; // Terrain object groups 0x1000 total size (US D_80221A30) (src: EXE, high)
extern u32 treeGfx[]; // terrain object model pointers (US D_80222A30) (src: EXE, high)
extern s32 waterLevel; // AI - waterLevel: 448 in Greece; a swimming player's Y stays at it (measured) (US D_80222A70) (src: TRACE, high)
extern Unk80222A78 triggers[0xD0]; // AI - trigger array (does it start at 70 or 74?): a kind 3 entry fires its callback once alienInstances[unk8] has ALIEN_FLAG_UNKL or ALIEN_FLAG_DESPAWNING set, i.e. the alien is dead or dying; see trigger.c (read) (US D_80222A78) (src: GUESS, high)
extern s32 nextTrigger; // (US D_80223778) (src: EXE, high)
extern AlienWaveInstance alienWaves[0xC0]; // Alien Wave Instances 80223780 (US D_80223780) (src: GUESS, high)
extern u8 missions; // missions? (US D_80224680) (src: EXE, high)
extern u8 terrainTextures[]; // (US D_80224E80) (src: EXE, high)
extern u8 terrainCMAP[]; // Tile palette data (US D_80254E80) (src: EXE, high)
extern AlienType alienTypes[0x30]; // 80256680
extern u16 D_8025668C[]; // 8025668C (aliases alienTypes[0].unkC)
extern u16 D_802566BA[]; // 802566BA
extern s32 D_80256DEC;
extern VehicleType vehicleTypes[0x14]; // 0x80257A00
extern SignpostData signposts[0x20]; // signposts (US D_80258330) (src: EXE, high)
extern s32 signStrings; // English sign strings (US D_80258390) (src: EXE, high)
extern s32 signsDialogueOffsets; // English sign string offsets (accessed as u16[] via dialogueOffsets) (US D_80258F90) (src: EXE, high)
extern BuildingType buildingTypes[0x20]; // 0x80259090
extern u8 D_80259470[];
extern Unk80259490 vehicleStartInfos[128]; // vehicle instances as loaded from ROM, how is different from 8004DCD0? (US D_80259490) (src: EXE, high)
extern u8 D_80259D7E[];
extern Unk80259D90 D_80259D90[0x97];
extern u8 D_8025CCC0[];
extern u8 D_8025F540;
extern u8 D_8025F780;
extern u8 D_80260500[];
extern u8 landscapeColours[128][128]; // Landscape colors (US D_80260700) (src: EXE, high)
extern TerrainPaletteColor landscapePalette[256]; // Landscape palettes (US D_80264700) (src: EXE, high)
extern u8 D_80264B00[6][24][24];
extern u16 D_80265880[256];
extern s16 D_80267080[];
extern u16 D_802B2080[];
extern u8 skyBackDrop; // (US D_802CA8D0) (src: EXE, high)
extern u8 D_802D48CF;
extern u16 skyBackDropCMAP[0x26]; // (US D_802D48D0) (src: EXE, high)
extern u16 D_802D4AD0[256];
extern u32 jtbl_801411A8[];

#endif
