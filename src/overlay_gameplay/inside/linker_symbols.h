#ifndef OVERLAY_GAMEPLAY_INSIDE_LINKER_SYMBOLS_H
#define OVERLAY_GAMEPLAY_INSIDE_LINKER_SYMBOLS_H

extern u8 _overlay_gameplay_insideSegmentStart[];
extern u8 _overlay_gameplay_insideSegmentRomStart[];
extern u8 _overlay_gameplay_insideSegmentRomEnd[];

extern s32 D_800A0964_188A24_target;
extern u8 D_800A5720[];
extern s32 roomGridWidth; // (US D_800E6460) (src: GUESS, high)
extern s32 D_800E6464;
extern f32 D_800E659C;
extern f32 D_800E65A0;
extern f32 D_800E65A4;
// AI - Interior state flags / mode bits (building entered, loading, etc.)
extern s32 interiorStateFlags; // AI - interiorStateFlags: bit 2 is the START menu open, 0x40000 the communicator pose (measured) (US D_800E65A8) (src: TRACE, high)
extern s32 D_800E65AC;
extern s32 D_800E65B8;
extern s16 D_800E6A74;
extern VehicleInstance D_800E6A78;
extern s16 D_800E6A86;
extern f32 D_800E6AC4;
extern f32 D_800E6ACC;
extern f32 D_800E7350[4][4];
// AI - Alias of D_800E65E8 (same interior layout record), used by the interior camera code
extern InteriorRoomData* D_800E7394;
extern u8 D_800E73DF;
extern Vec3f D_800E7410;
extern s32 D_800E7490;
extern s32 D_800EAC90;
extern s32 D_800EAD90;
extern s32 D_800EAE98;

#endif
