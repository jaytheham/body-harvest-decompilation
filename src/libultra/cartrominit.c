/* Reference: reference/ultralib/src/io/cartrominit.c (libultra 2.0I). */
#define BUILD_VERSION 6
#include "bindings.h"
#include "PR/os_version.h"
#include "PRinternal/macros.h"
#include "PR/os_internal.h"
#include "PR/R4300.h"
#include "PR/rcp.h"
#include "PRinternal/piint.h"

OSPiHandle CartRomHandle;

OSPiHandle *osCartRomInit(void) {
    u32 domain = 0;
    u32 saveMask;

    if (CartRomHandle.baseAddress == PHYS_TO_K1(PI_DOM1_ADDR2)) {
        return &CartRomHandle;
    }

    CartRomHandle.type = DEVICE_TYPE_CART;
    CartRomHandle.baseAddress = PHYS_TO_K1(PI_DOM1_ADDR2);
    osPiRawReadIo(0, &domain);
    CartRomHandle.latency = domain & 0xFF;
    CartRomHandle.pulse = (domain >> 8) & 0xFF;
    CartRomHandle.pageSize = (domain >> 0x10) & 0xF;
    CartRomHandle.relDuration = (domain >> 0x14) & 0xF;
    CartRomHandle.domain = PI_DOMAIN1;
    bzero(&CartRomHandle.transferInfo, sizeof(__OSTranxInfo));

    saveMask = __osDisableInt();
    CartRomHandle.next = __osPiTable;
    __osPiTable = &CartRomHandle;
    __osRestoreInt(saveMask);

    return &CartRomHandle;
}
