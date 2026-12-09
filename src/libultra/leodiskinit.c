/* Reference: reference/ultralib/src/io/leodiskinit.c (libultra 2.0I). */
#define BUILD_VERSION 6
#include "bindings.h"
#include "PR/os_version.h"
#include "PRinternal/macros.h"
#include "PR/os_internal.h"
#include "PR/R4300.h"
#include "PR/rcp.h"
#include "PRinternal/piint.h"

OSPiHandle LeoDiskHandle;
OSPiHandle *__osDiskHandle;

