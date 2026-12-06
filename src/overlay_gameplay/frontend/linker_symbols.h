#ifndef OVERLAY_GAMEPLAY_FRONTEND_LINKER_SYMBOLS_H
#define OVERLAY_GAMEPLAY_FRONTEND_LINKER_SYMBOLS_H

extern u8 _overlay_gameplay_frontendSegmentStart[];
extern u8 _overlay_gameplay_frontendSegmentRomStart[];
extern u8 _overlay_gameplay_frontendSegmentRomEnd[];

extern InterfaceItem D_800909B0_60E60[42];
extern s32 D_80094900_64DB0;
extern u8 *D_800AED70;
extern u8 D_800D7970;
extern u8 D_800D7971;
extern f32 D_800D7974;
extern s32* frontendCamState; // (US D_800D7A18) (src: GUESS, high)
extern f32 D_800D8510;
extern Unk800311A0 D_800DE0B0;

#endif
