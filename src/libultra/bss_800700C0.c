/*
 * Unreferenced BSS at the end of core (US), after the libultra objects.
 *
 * Defined in address order so the BSS after them keeps its layout. Variables named
 * by address with no declaration elsewhere are unreferenced space. Move a variable
 * into the C file that uses it when that file's BSS can take it.
 */
#include <ultra64.h>
#include "common.h"

u8 D_800700C0[0x1B0];
