/* Reference: reference/ultralib/src/io/aigetlen.c (libultra 2.0I). */
#define BUILD_VERSION 6
#include "bindings.h"
#include "PR/os_version.h"
#include "PR/rcp.h"

// TODO: this comes from a header
#ident "$Revision: 1.17 $"

/**
 * Returns the number of bytes remaining in a currently ongoing audio DMA.
 *
 * Note that audio DMA is double-buffered, a DMA can be queued while another is in-progress. This only returns
 * information about the currently in-progress DMA.
 */
u32 osAiGetLength(void) {
    return IO_READ(AI_LEN_REG);
}

#ifndef __clang__
/* AudioCmdCreateLines (declared in synthInternals.h), the envelope mixer's per-voice helper. It
 * is assembled here rather than at the start of core: the link order places this object at an
 * instruction cache index that no per-voice audio routine uses, whereas at the start of core it
 * shared cache lines with the envelope mixer that calls it. */
#pragma GLOBAL_ASM("src/core/audiocmdlines.s")
#endif
