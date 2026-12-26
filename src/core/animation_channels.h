#ifndef CORE_ANIMATION_CHANNELS_H
#define CORE_ANIMATION_CHANNELS_H

void func_8000C790_D390(AnimChannelState *channels, s16 *arg1, s32 count);
void func_8000CF4C_DB4C(Unk8007F878_404 *arg0, AnimChannelState *arg1, s32 arg2, f32 arg3);
s32 func_8000D71C_E31C(Unk8007F878_404 *arg0, Unk8007F878_404 *arg1, AnimChannelState *arg2, s32 arg3, s32 arg4, s32 arg5, f32 arg6, s32 arg7);
void func_8000CD54_D954(Unk8007F878_404 *arg0, AnimChannelState *arg1, u8 arg2);
s32 func_8000CDFC_D9FC(Unk8007F878_404 *arg0, AnimChannelState *arg1, s32 arg2, s32 arg3, s32 arg4);
void func_8000D384_DF84(AnimFrameData *arg0, AnimFrameData *arg1, f32 arg2, AnimFrameData *arg3);
void func_8000D588_E188(Unk8007F878_404 *arg0, Unk8007F878_404 *arg1, AnimChannelState *arg2, u8 arg3, f32 arg4);
void func_8000D8DC_E4DC(Unk8007F878_404 *arg0, Unk8007F878_404 *arg1, AnimChannelState *arg2, s32 arg3, f32 arg4, f32 arg5);
void func_8000C81C_D41C(s32 *arg0, s16 *arg1, s16 *arg2, Mtx *arg3);
void func_8000CC3C_D83C(AnimChannelState *arg0, s32 arg1);

/* The player as Adam or Daisy, by DISPLAY_SETTING_DAISY. PosePlayerModel makes the matrices for the 15 joints below the
 * root, which segment 7 has to point to, from Adam's animation; the caller adds the one that scales the weapon. */
void PosePlayerModel(AnimChannelState *channels, s32 count);
/* Draw the posed model, with the weapon that segment 6 points to, given by its address in segment 1. */
void DrawPlayerModel(u32 weapon);
/* Draw the player in or on a vehicle, in place of one of Adam's models for that. */
void DrawPlayerDriver(u8 *adam);
/* How far up the root is for the player's legs, given Adam's. */
f32 GetPlayerHipHeight(f32 adamHeight);

extern Unk800476C8 D_80059C90[2];
extern s32 D_80059C90_words[16];

#endif
