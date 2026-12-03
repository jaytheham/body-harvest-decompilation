#ifndef OVERLAY_GAMEPLAY_ENTRY_H
#define OVERLAY_GAMEPLAY_ENTRY_H

/* All gameplay overlays share the entry address 0x80070270. */
#ifdef OVERLAY_ENTRY_AS_FUNC
s32 func_80070270(s32 arg0);
#else
extern u8 func_80070270[];
#endif

#endif
