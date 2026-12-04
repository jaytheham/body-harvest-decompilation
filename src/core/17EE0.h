#ifndef CORE_17EE0_H
#define CORE_17EE0_H

u8 func_8001A114_1AD14(void);
void func_8001A068_1AC68(void);
void func_80017AAC_186AC(void);
void func_80017AE0_186E0(void);
void func_8001A024_1AC24(void);
void DrawDialogueText(u8 *arg0);
s32 func_80018A58_19658(void);
void func_80018D14_19914();
void InitCommsMessages(void);
void SetTalkyIndex(s32 arg0);
void SetMailMessageIndex(u8 arg0);
s32 ParseKeyNumber(char *arg0);
void PlayDialogue(u16 arg0);
void func_80019ABC_1A6BC();
void func_8001A130_1AD30();
u16 func_80017B78_18778(void);
s16 UpdateDialogue(void);
s16 func_800172E0_17EE0(u8 *arg0);
s16 MeasureDialogueTextWidth(u8 *arg0, s16 arg1);
s32 func_80018AA0_196A0(void);
s32 IsDialogueBoxVisible(void);
s32 func_80018AEC_196EC(s32 arg0, s32 arg1, s32 arg2);
void func_80018D58_19958(void);
void DrawYesNoPrompt(void);
void DrawDialoguePortrait(s32 arg0, s32 arg1, u16 arg2, u16 arg3, u16 arg4);

extern u8 D_80033CC0_348C0[6][250];
extern Unk800190D4 D_8003429C_34E9C[];
extern s32 D_8003445C_3505C;
extern u8 *D_80034460_35060;
extern u8 *D_80034464_35064;
extern u8 *D_80034468_35068;
extern u8 *D_8003446C_3506C;
extern s32 D_80034470_35070;
extern s32 D_80034474_35074;
extern s32 D_80034478_35078;
extern s32 D_8003447C_3507C;
extern u16 queuedDialogueId; // (US D_80034480_35080) (src: GUESS, high)
extern s32 D_80034484_35084;
extern s32 D_80034488_35088;
extern s32 D_80034490_35090;
extern s32 D_80034494_35094;
extern s32 D_80034498_35098;
extern s32 D_8003449C_3509C;
extern s32 D_800344A4_350A4;
extern u16 D_8006C55A;
extern u16 talkyFrameCounter; // (US D_8006C55C) (src: GUESS, medium)
extern u16 talkyState; // (US D_8006C55E) (src: GUESS, medium)
extern u16 D_8006C560;
extern u16 D_8006C564;
extern u16 D_8006C566;
extern u16 D_8006C568;
extern u16 D_8006C56A;
extern u8 D_8006C56C;
extern s32 D_8006C570;
extern u8 D_801FE810[];
extern u8 D_80265A80[];
extern u8 D_80266E80[];
extern s32 gzip_data_0000;

#endif
