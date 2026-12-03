#ifndef OVERLAY_GAMEPLAY_OUTSIDE_857E0_H
#define OVERLAY_GAMEPLAY_OUTSIDE_857E0_H


typedef struct TreeCollisionIndex {
	u32 frame;
	u8 valid, count;
	u8 slots[150];
} TreeCollisionIndex;

extern TreeCollisionIndex treeCollisionIndex;
s32 collisionTreeCount(void);

extern const s16 D_801416A0_150650[4];
extern const s16 D_801416A8_150658[4];

s32 func_80078828_877D8(s16 arg0, s16 arg1, u16 arg2, s32 arg3);
s32 func_80078D64_87D14(s16 arg0, s16 arg1, s32 arg2);
u16 func_80078530_874E0(s16 arg0, s16 arg1);
void AnimateFallingTree(s32 arg0);
void func_800772EC_8629C(s32 arg0);
void DisplayTrees(void);
void func_80076868_85818(s32 arg0);
void func_800769A8_85958(s32 arg0);
void func_80076A10_859C0(s16 arg0, s16 arg1, s16 arg2);
void func_80076FCC_85F7C(s32, s32);
u16* func_800785B4_87564(s16, s16, s32*);
s32 func_80078BC8_87B78(s16 arg0, s16 arg1);
s32 func_80078FE0_87F90(u8 *arg0, VehicleInstance *arg1, s32 *arg2);
s32 func_800792E0_88290(u8 *arg0, s32 arg1);
s32 func_80078B58_87B08(s16 arg0, s16 arg1);
void func_80078720_876D0(AlienInstance *alien);
s32 func_800794F8_884A8(s32 arg0, s32 arg1);

extern const s16 D_801416B0_150660[4][2];
extern const s16 D_801416C0_150670[4][2];
extern s16 D_8013BB6C_14AB1C[];
extern u8 D_8014D200[];
extern Unk_8014D298 D_8014D298[];
extern s32 D_8014D2E8;
extern s32 D_8014D2EC;
extern s32 D_8014D2F0;
extern s32 D_8014D2F4;
extern Unk80259D90 D_8025CC70[];
extern s16 D_8013BB14_14AAC4[46];

#endif
