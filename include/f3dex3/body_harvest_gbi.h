#ifndef BODY_HARVEST_F3DEX3_GBI_H
#define BODY_HARVEST_F3DEX3_GBI_H

#define F3DEX2_SEGMENTS
#include <f3dex3/gbi.h>

/* The SDK declares the legacy sprite API even though this renderer uses triangles and rectangles. */
typedef union uSprite uSprite;

/* Positional lights are disabled, so this is the original directional-light ABI. */
#undef gSPSetLights1
#define gSPSetLights1(pkt, lights) do { \
    gSPNumLights(pkt, NUMLIGHTS_1); \
    gSPLight(pkt, &(lights).l[0], LIGHT_1); \
    gSPAmbient(pkt, &(lights).a, LIGHT_2); \
} while (0)

#undef gSPSetLights2
#define gSPSetLights2(pkt, lights) do { \
    gSPNumLights(pkt, NUMLIGHTS_2); \
    gSPLight(pkt, &(lights).l[0], LIGHT_1); \
    gSPLight(pkt, &(lights).l[1], LIGHT_2); \
    gSPAmbient(pkt, &(lights).a, LIGHT_3); \
} while (0)

/* Opcode 0x09 is ignored by F3DEX3. The line task changes it to L3DEX's
 * line opcode after the frame has been built.
 */
#define G_BH_LINE3D 0x09
#define gSPLine3D(pkt, v0, v1, flag) gSPLineW3D(pkt, v0, v1, 0, flag)
#define gSPLineW3D(pkt, v0, v1, width, flag) \
    gImmp1(pkt, G_BH_LINE3D, \
           _SHIFTL(((flag) ? (v1) : (v0)) * 2, 16, 8) | \
           _SHIFTL(((flag) ? (v0) : (v1)) * 2, 8, 8) | _SHIFTL(width, 0, 8))

void EmitF3dex3LookAt(Gfx *gfx, const LookAt *lookAt);
#define gSPLookAt(pkt, lookAt) EmitF3dex3LookAt((pkt), (lookAt))

#endif
