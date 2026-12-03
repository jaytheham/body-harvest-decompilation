#ifndef OUTSIDE_TRIG_H
#define OUTSIDE_TRIG_H

/* The native US performance link expands the original libultra samples.
 * Keep the unsigned 16-bit phase wrap before selecting the 12-bit index. */
#ifdef VERSION_US
extern const s16 outsideSine[4096];
#define sins(phase) (outsideSine[(u16)(phase) >> 4])
#define coss(phase) (outsideSine[(u16)((u16)(phase) + 0x4000) >> 4])
#endif

#endif
