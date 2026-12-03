#ifndef LIBULTRA_PFSISPLUG_H
#define LIBULTRA_PFSISPLUG_H

/* Older controller-pak status packets query all controllers. */
void __osPfsRequestData(u8 cmd);
void __osPfsGetInitData(u8* pattern, OSContStatus* data);

#endif
