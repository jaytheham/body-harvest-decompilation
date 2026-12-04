#ifndef CORE_E830_H
#define CORE_E830_H

void CopyFramebuffer(s32, s32);
void func_8000DCCC_E8CC(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8000E048_EC48(s16 arg0, s16 arg1, s16 arg2, s16 arg3);
void func_8000E4C4_F0C4(s32 arg0);
s32 DrawFramebufferTransition(void);
void setProjectionDimensions(s32 width, s32 height);
void func_8000DC30_E830(s32 arg0, s32 arg1);

extern UnkE830ModeEntry D_80031A90[];
extern s32 D_80031A80_32680[];
extern UnkE830ModeEntry D_80031A90_32690[];
extern s16 effectOffsetX; // (US D_80059CD2) (src: GUESS, medium)
extern s16 effectOffsetY; // (US D_80059CD4) (src: GUESS, medium)
extern s16 D_80059CD6;
extern s16 D_80059CD8;
extern UnkE830ModeEntry *D_80059CDC;
extern f32 D_80059CE0;
extern Unk8005BAE8 *D_8005BAE8;
extern s32 D_8005BAEC;
extern s32 gameTime; /* game "current time" (distinct from libultra __osCurrentTime) */ // (US D_8005BAF0) (src: GUESS, medium)

#endif
