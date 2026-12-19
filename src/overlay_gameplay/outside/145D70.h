#ifndef OVERLAY_GAMEPLAY_OUTSIDE_145D70_H
#define OVERLAY_GAMEPLAY_OUTSIDE_145D70_H

/* Functions defined in 145D70.c. */
f32 func_80136DC0_145D70(s16 arg0, s16 arg1, s16 arg2);
s16 func_80136ECC_145E7C(s16 arg0, s16 arg1, s16 arg2);
void func_80137130_1460E0(s32, s16, s16, s16, s16);
void func_801371B8_146168(void *, s16, s16, s16, s16, f32);
void func_80137234_1461E4(s16 arg0, s16 arg1, s16 arg2, s16 arg3, u32 unused);
void func_801372B4_146264(s16 arg0, s16 arg1, s16 arg2, u8 arg3);
void func_80137368_146318(s16 arg0, s16 arg1, s16 arg2, u8 arg3, s16 arg4);
void func_80137468_146418(s32, s32);

extern Struct_80140D00 D_80140D00_14FCB0;
extern Struct_80140D10 D_80140D10_14FCC0;
extern u8 D_80140D30_14FCE0[16];

/* Nearest-sources limit for looping positional sounds (CFE30.c). Lives in the overlay's last BSS
 * object (F7870_empty.c) so that no other variable moves. */
#define LOOP_SOUND_VOICE_CAP 3
#define LOOP_SOUND_CAP_IDS 6
typedef struct LoopSoundCap {
	s32 soundIdPlusOne; /* 0: unused */
	s32 frame;          /* update the nearest list belongs to */
	s32 count;          /* requests seen on that update */
	s32 limit;          /* cap-th nearest distance on the update before */
	s32 nearest[LOOP_SOUND_VOICE_CAP]; /* ascending */
} LoopSoundCap;
extern LoopSoundCap loopSoundCaps[LOOP_SOUND_CAP_IDS];
void PlayAlienPositionalSound(s32 source, s16 soundId, f32 dist, s16 pan, f32 pitch);
void PlayCappedLoopSound(s32 source, s16 soundId, f32 dist, s16 pan, f32 pitch);

#endif
