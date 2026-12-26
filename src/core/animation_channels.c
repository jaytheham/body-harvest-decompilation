#include <ultra64.h>
#include "common.h"
#include "core/1050.h"
#include "core/linker_symbols.h"
#include "linker/rom_assets.h"
#include "core/animation_channels.h"
#include "core/loader.h"
#include "core/FD80.h"
#include "linker/segmented_assets.h"

void func_8000C790_D390(AnimChannelState *channels, s16 *arg1, s32 count) {
	s32 index;
	AnimChannelState *elem;

	channels[0].unk0 = 0;
	channels[0].unk2 = 0;
	channels[0].unk4 = 0;
	index = 1;
	channels[0].posX = 0.0f;
	channels[0].posY = 0.0f;
	channels[0].posZ = 0.0f;
	if (count != 1) {
		do {
			elem = &channels[index];
			elem->posX = (f32)arg1[0];
			elem->posY = (f32)arg1[1];
			elem->posZ = (f32)arg1[2];
			elem->unk0 = 0;
			elem->unk2 = 0;
			elem->unk4 = 0;
			index = (index + 1) & 0xFF;
			arg1 += 8;
		} while (count != index);
	}
}

void func_8000C81C_D41C(s32 *arg0, s16 *arg1, s16 *arg2, Mtx *arg3) {
	s32 cosX, sinX, cosY, sinY, cosZ, sinZ;
	s32 sinXSinZ, sinXCosZ;
	s32 xx, xy, xz, yx, yy, yz, zx, zy, zz;
	s32 pair, scale;
	s32 translateX = 0, translateY = 0, translateZ = 0;

	if (arg0 != NULL) {
		translateX = arg0[0];
		translateY = arg0[1];
		translateZ = arg0[2];
	}

	if (arg1 != NULL) {
		pair = sinsCoss(arg1[0]);
		sinX = SINCOS_SIN(pair);
		cosX = SINCOS_COS(pair);
		pair = sinsCoss(arg1[2]);
		sinZ = SINCOS_SIN(pair);
		cosZ = SINCOS_COS(pair);
		pair = sinsCoss(arg1[1]);
		sinY = SINCOS_SIN(pair);
		cosY = SINCOS_COS(pair);

		sinXSinZ = (sinX * sinZ) >> 15;
		sinXCosZ = (sinX * cosZ) >> 15;
		xx = ((cosX * cosY) >> 15) * 2;
		xy = ((cosX * sinY) >> 15) * 2;
		xz = -sinX * 2;
		yx = (((-cosZ * sinY) >> 15) + ((sinXSinZ * cosY) >> 15)) * 2;
		yy = (((cosZ * cosY) >> 15) + ((sinXSinZ * sinY) >> 15)) * 2;
		yz = ((sinZ * cosX) >> 15) * 2;
		zx = (((sinZ * sinY) >> 15) + ((sinXCosZ * cosY) >> 15)) * 2;
		zy = (((-sinZ * cosY) >> 15) + ((sinXCosZ * sinY) >> 15)) * 2;
		zz = ((cosX * cosZ) >> 15) * 2;
	} else {
		xx = yy = zz = 0x10000;
		xy = xz = yx = yz = zx = zy = 0;
	}

	if (arg2 != NULL) {
		scale = arg2[0];
		xx = (xx * scale) >> 8;
		xy = (xy * scale) >> 8;
		xz = (xz * scale) >> 8;
		scale = arg2[1];
		yx = (yx * scale) >> 8;
		yy = (yy * scale) >> 8;
		yz = (yz * scale) >> 8;
		scale = arg2[2];
		zx = (zx * scale) >> 8;
		zy = (zy * scale) >> 8;
		zz = (zz * scale) >> 8;
	}

	/* All 64 bytes of the matrix are written below; the inputs have been read. Whole parts first, then fractions. */
	CacheCreateLines(arg3, sizeof(Mtx));
	arg3->m[0][0] = (xx & 0xFFFF0000) | ((u32)xy >> 16);
	arg3->m[0][1] = xz & 0xFFFF0000;
	arg3->m[0][2] = (yx & 0xFFFF0000) | ((u32)yy >> 16);
	arg3->m[0][3] = yz & 0xFFFF0000;
	arg3->m[1][0] = (zx & 0xFFFF0000) | ((u32)zy >> 16);
	arg3->m[1][1] = zz & 0xFFFF0000;
	arg3->m[1][2] = (translateX & 0xFFFF0000) | ((u32)translateY >> 16);
	arg3->m[1][3] = (translateZ & 0xFFFF0000) | 1;
	arg3->m[2][0] = (xx << 16) | (xy & 0xFFFF);
	arg3->m[2][1] = xz << 16;
	arg3->m[2][2] = (yx << 16) | (yy & 0xFFFF);
	arg3->m[2][3] = yz << 16;
	arg3->m[3][0] = (zx << 16) | (zy & 0xFFFF);
	arg3->m[3][1] = zz << 16;
	arg3->m[3][2] = (translateX << 16) | (translateY & 0xFFFF);
	arg3->m[3][3] = translateZ << 16;
}

void func_8000CC3C_D83C(AnimChannelState *arg0, s32 arg1)
{
	u8 var_s0;
	s16 sp48[3];
	s32 sp3C[3];
	Mtx *val;

	for (var_s0 = 1; arg1 != var_s0; var_s0++)
	{
		sp3C[0] = (arg0 + var_s0)->posX * 65536.0f;
		sp3C[1] = (arg0 + var_s0)->posY * 65536.0f;
		sp3C[2] = (arg0 + var_s0)->posZ * 65536.0f;
		sp48[0] = (arg0 + var_s0)->unk2 * 8;
		sp48[1] = (arg0 + var_s0)->unk4 * 8;
		sp48[2] = (arg0 + var_s0)->unk0 * 8;
		val = matrixCursor;
		matrixCursor += 1;
		func_8000C81C_D41C(sp3C, sp48, 0, val);
	}
}

/*
 * Daisy's model is the one that stands in the Alpha I on the Comet. Its 15 joints below the root are not quite Adam's:
 * the hair has one, and the right hand has none. The matrices after them are for the weapon in that hand.
 */
#define DAISY_JOINTS 15
#define DAISY_TORSO 6 /* matrix indices */
#define DAISY_UPPER_ARM 13
#define DAISY_LOWER_ARM 14
#define DAISY_HAND 15
#define DAISY_WEAPON 16
#define DAISY_MODEL_LIST SEGMENT_ADDR(DAISY_MODEL_SEGMENT, 0xF650)
#define DAISY_LEG_LENGTH 124.0f
#define ADAM_LEG_LENGTH 132.0f
#define ADAM_BARE_HAND 0x01001B50 /* the "weapon" for none */
#define JOINT_MATRIX(index) SEGMENT_ADDR(7, (index) * sizeof(Mtx))
#define G_CC_PLAYER_PLAIN PRIMITIVE, 0, SHADE, 0, PRIMITIVE, 0, SHADE, 0 /* untextured parts of the player models */

typedef struct DaisyJoint {
	s8 source; /* Adam's joint that turns it, or 0 for none */
	s8 x, y, z;
	s8 seated; /* how far it is bent forward when driving, in 1/256 turns */
} DaisyJoint;

static const DaisyJoint daisyJoints[DAISY_JOINTS + 1] = {
	{ 1, -13, -6, -4, 42 }, { 2, -3, -52, -1, -26 }, { 3, -5, -66, -2, 0 }, /* legs */
	{ 4, 11, -2, -5, 42 }, { 5, 5, -55, 0, -26 }, { 6, 5, -68, -2, 0 },
	{ 7, 0, 14, 0, 0 }, { 8, 0, 46, -4, 0 }, { 9, 1, 23, 1, 0 }, { 0, 0, 0, -14, 0 }, /* torso, neck, head, hair */
	{ 13, 17, 39, -7, 14 }, { 14, 6, -28, 3, 44 }, { 15, 7, -28, 21, 0 }, /* left arm */
	{ 10, -17, 41, -5, 14 }, { 11, -5, -31, 0, 44 }, { 12, -7, -28, 21, 0 }, /* right arm */
};

f32 GetPlayerHipHeight(f32 adamHeight) {
	return (loadedPlayerModel == PLAYER_MODEL_DAISY) ? adamHeight * (DAISY_LEG_LENGTH / ADAM_LEG_LENGTH) : adamHeight;
}

/* With no channels, seated. */
static void PoseDaisy(AnimChannelState *channels) {
	const DaisyJoint *joint;
	s32 offset[3];
	s16 rotation[3];

	for (joint = daisyJoints; joint < &daisyJoints[DAISY_JOINTS + 1]; joint++) {
		offset[0] = joint->x << 16;
		offset[1] = joint->y << 16;
		offset[2] = joint->z << 16;
		rotation[0] = rotation[1] = rotation[2] = 0;
		if (channels == NULL) {
			rotation[2] = -joint->seated << 8;
		} else if (joint->source != 0) {
			rotation[0] = channels[joint->source].unk2 * 8;
			rotation[1] = channels[joint->source].unk4 * 8;
			rotation[2] = channels[joint->source].unk0 * 8;
		}
		func_8000C81C_D41C(offset, rotation, NULL, matrixCursor++);
	}
}

static void DrawDaisy(void) {
	gSPSegment(displayListCursor++, DAISY_MODEL_SEGMENT, K0_TO_PHYS(GetDaisyModelBase()));
	gDPPipeSync(displayListCursor++);
	gSPTexture(displayListCursor++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_OFF);
	gDPSetCombineMode(displayListCursor++, G_CC_PLAYER_PLAIN, G_CC_PASS2);
	gSPDisplayList(displayListCursor++, DAISY_MODEL_LIST);
	gDPPipeSync(displayListCursor++);
}

/* The Comet's own models use the same segment. */
static void RestoreDaisySegment(void) {
	if (currentLevel == LEVEL_COMET) {
		gSPSegment(displayListCursor++, DAISY_MODEL_SEGMENT, K0_TO_PHYS(D_8006AA70));
	}
}

void PosePlayerModel(AnimChannelState *channels, s32 count) {
	if (loadedPlayerModel == PLAYER_MODEL_DAISY) {
		PoseDaisy(channels);
	} else {
		func_8000CC3C_D83C(channels, count);
	}
}

void DrawPlayerModel(u32 weapon) {
	if (loadedPlayerModel == PLAYER_MODEL_ADAM) {
		gSPDisplayList(displayListCursor++, K0_TO_PHYS(&D_10031E0));
	}
	if (loadedPlayerModel != PLAYER_MODEL_DAISY) {
		return;
	}
	DrawDaisy();
	if (weapon != ADAM_BARE_HAND) {
		gSPMatrix(displayListCursor++, JOINT_MATRIX(DAISY_TORSO), G_MTX_PUSH | G_MTX_MUL | G_MTX_MODELVIEW);
		gSPMatrix(displayListCursor++, JOINT_MATRIX(DAISY_UPPER_ARM), G_MTX_NOPUSH | G_MTX_MUL | G_MTX_MODELVIEW);
		gSPMatrix(displayListCursor++, JOINT_MATRIX(DAISY_LOWER_ARM), G_MTX_NOPUSH | G_MTX_MUL | G_MTX_MODELVIEW);
		gSPMatrix(displayListCursor++, JOINT_MATRIX(DAISY_HAND), G_MTX_NOPUSH | G_MTX_MUL | G_MTX_MODELVIEW);
		gSPMatrix(displayListCursor++, JOINT_MATRIX(DAISY_WEAPON), G_MTX_NOPUSH | G_MTX_MUL | G_MTX_MODELVIEW);
		gSPDisplayList(displayListCursor++, SEGMENT_ADDR(6, 0));
		gSPPopMatrix(displayListCursor++, G_MTX_MODELVIEW);
	}
	RestoreDaisySegment();
}

void DrawPlayerDriver(u8 *adam) {
	s32 seat[3];

	if (loadedPlayerModel != PLAYER_MODEL_DAISY) {
		gSPDisplayList(displayListCursor++, adam);
		return;
	}
	/* One of Adam's models starts at his hips and the other one at his feet. */
	seat[0] = seat[2] = 0;
	seat[1] = ((adam == D_9043D50) ? 148 : -3) << 16;
	func_8000C81C_D41C(seat, NULL, NULL, matrixCursor);
	gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_PUSH | G_MTX_MUL | G_MTX_MODELVIEW);
	gSPSegment(displayListCursor++, 0x07, K0_TO_PHYS(matrixCursor));
	PoseDaisy(NULL);
	DrawDaisy();
	gSPPopMatrix(displayListCursor++, G_MTX_MODELVIEW);
	RestoreDaisySegment();
}

void func_8000CD54_D954(Unk8007F878_404 *arg0, AnimChannelState *arg1, u8 arg2) {
	typedef struct { s16 a; s16 b; s16 c; s16 d; s16 e; s16 f; } AnimFrame12;
	s32 temp_v0;

	if (arg1->keyframeCount > (temp_v0 = arg1->keyframeIndex)) {
		s32 start_frame = *(u16 *)((s32)arg0 + arg2 * 4 + 0xC);

		start_frame += temp_v0;
		*(AnimFrameData14 *)&arg1->unk24 = *(AnimFrameData14 *)((s32)arg0 + (start_frame & 0xFFFF) * 0xE + 0x50);
		arg1->elapsedTime = 0.0f;
		arg1->duration = (f32)(u32)arg1->unk30;
	}
}

s32 func_8000CDFC_D9FC(Unk8007F878_404 *arg0, AnimChannelState *arg1, s32 arg2, s32 arg3, s32 arg4)
{
	AnimChannelState *ch;
	s32 s1;
	arg0->unkE50 = arg3;
	func_800101F0_10DF0(((s32)arg0) + 8, (s32)(_animation_dataSegmentRomStart + (arg3 & 0xFFFFFF)), 0x48);
	func_800101F0_10DF0(((s32)arg0) + 0x50, ((s32)(_animation_dataSegmentRomStart + (arg3 & 0xFFFFFF))) + 0x48, arg0->unk8 * 0xE);
	s1 = 0;
	if (arg2 != 0)
	{
		do
		{
			ch = &arg1[s1];
			ch->keyframeIndex = 0;
			ch->keyframeCount = *((u16 *)((((s32)arg0) + (s1 * 4)) + 0xE));
			func_8000CD54_D954(arg0, ch, s1 ^ 0);
			if (arg4 != 0)
			{
				ch->unk0 = ch->unk2A;
				ch->unk2 = ch->unk2C;
				ch->unk4 = ch->unk2E;
				ch->posX = ch->unk24;
				ch->posY = ch->unk26;
				ch->posZ = ch->unk28;
				ch->keyframeIndex = ch->keyframeIndex + 1;
				func_8000CD54_D954(arg0, ch, s1);
			}
			s1 = (s1 + 1) & 0xFF;
		} while (arg2 != s1);
	}
	return arg3;
}

void func_8000CF4C_DB4C(Unk8007F878_404 *arg0, AnimChannelState *arg1, s32 arg2, f32 arg3)
{
	f32 z, x, y;
	f32 elapsed, duration;
	f32 targetRotation[3];
	f32 rotation[3];
	f32 fraction;
	f32 scale;
	f64 units, degrees;
	u8 i;
	AnimChannelState *channel;

	i = 0;
	if (arg2 != 0)
	{
		scale = 4096.0f;
		units = 4096.0;
		if (scale)
		{
		}
		if (units)
		{
		}
		degrees = 180.0;
		do
		{
			channel = &arg1[i];
			if (channel->keyframeCount != 0)
			{
				elapsed = channel->elapsedTime;
				duration = channel->duration;
				fraction = arg3 / (duration - elapsed);
				y = fraction;
				x = fraction;
				targetRotation[0] = ((f32)channel->unk2A * degrees) / units;
				targetRotation[1] = ((f32)channel->unk2C * degrees) / units;
				targetRotation[2] = ((f32)channel->unk2E * degrees) / units;
				rotation[0] = ((f32)channel->unk0 * degrees) / units;
				rotation[1] = ((f32)channel->unk2 * degrees) / units;
				rotation[2] = ((f32)channel->unk4 * degrees) / units;
				rotation[0] = rotation[0] + ((targetRotation[0] - rotation[0]) * y);
				rotation[1] = rotation[1] + ((targetRotation[1] - rotation[1]) * y);
				rotation[2] = rotation[2] + ((targetRotation[2] - rotation[2]) * x);
				x = channel->posX;
				y = channel->posY;
				z = channel->posZ;
				channel->unk0 = (rotation[0] * scale) / degrees;
				channel->unk2 = (rotation[1] * scale) / degrees;
				channel->unk4 = (rotation[2] * scale) / degrees;
				channel->posX = (((f32)channel->unk24 - x) * fraction) + x;
				channel->posY = (((f32)channel->unk26 - y) * fraction) + y;
				x = channel->unk28;
				channel->posZ = ((x - z) * fraction) + z;
				channel->elapsedTime += arg3;
				if (channel->duration <= channel->elapsedTime)
				{
					channel->posX = channel->unk24;
					channel->posY = ((volatile AnimChannelState *)channel)->unk26;
					channel->posZ = x;
					channel->unk0 = channel->unk2A;
					channel->unk2 = channel->unk2C;
					channel->unk4 = channel->unk2E;
					channel->keyframeIndex++;
					if (channel->keyframeCount == channel->keyframeIndex)
					{
						channel->keyframeCount = 0;
						channel->keyframeIndex = 0;
						if (i == 0)
						{
							arg0->unkE50 = 0;
						}
					}
					else
					{
						func_8000CD54_D954(arg0, channel, i);
					}
				}
			}
			i++;
		} while (arg2 != i);
	}
}

void func_8000D384_DF84(AnimFrameData *arg0, AnimFrameData *arg1, f32 arg2, AnimFrameData *arg3) {
	s16 tmp;

	tmp = ((AnimFrameData14 *)arg0)->d;
	((AnimFrameData14 *)arg3)->d = (s16)(s32)((f32)tmp + (f32)(((AnimFrameData14 *)arg1)->d - tmp) * arg2);
	((AnimFrameData14 *)arg3)->e = (s16)(s32)((f32)((AnimFrameData14 *)arg0)->e + (f32)(((AnimFrameData14 *)arg1)->e - ((AnimFrameData14 *)arg0)->e) * arg2);
	((AnimFrameData14 *)arg3)->f = (s16)(s32)((f32)((AnimFrameData14 *)arg0)->f + (f32)(((AnimFrameData14 *)arg1)->f - ((AnimFrameData14 *)arg0)->f) * arg2);
	((AnimFrameData14 *)arg3)->a = (s16)(s32)((f32)((AnimFrameData14 *)arg0)->a + (f32)(((AnimFrameData14 *)arg1)->a - ((AnimFrameData14 *)arg0)->a) * arg2);
	((AnimFrameData14 *)arg3)->b = (s16)(s32)((f32)((AnimFrameData14 *)arg0)->b + (f32)(((AnimFrameData14 *)arg1)->b - ((AnimFrameData14 *)arg0)->b) * arg2);
	((AnimFrameData14 *)arg3)->c = (s16)(s32)((f32)((AnimFrameData14 *)arg0)->c + (f32)(((AnimFrameData14 *)arg1)->c - ((AnimFrameData14 *)arg0)->c) * arg2);
	((AnimFrameData14 *)arg3)->g = (u16)((f32)(u32)((AnimFrameData14 *)arg0)->g + (f32)(((AnimFrameData14 *)arg1)->g - ((AnimFrameData14 *)arg0)->g) * arg2);
}

void func_8000D588_E188(Unk8007F878_404 *arg0, Unk8007F878_404 *arg1, AnimChannelState *arg2, u8 arg3, f32 arg4)
{
	u16 frame0;
	u16 frame1;
	AnimFrameData14 sp44;
	AnimFrameData14 sp34;
	AnimFrameData14 sp24;

	frame0 = arg0->channels[arg3].frameOffset;
	frame0 += arg2->keyframeIndex;
	sp44 = arg0->frames[frame0];
	frame1 = arg1->channels[arg3].frameOffset;
	frame1 += arg2->keyframeIndex;
	sp34 = arg1->frames[frame1];

	func_8000D384_DF84((AnimFrameData *)&sp44, (AnimFrameData *)&sp34, arg4, (AnimFrameData *)&sp24);

	arg2->frame = sp24;
	arg2->elapsedTime = 0.0f;

	arg2->duration = (u32)sp24.g;

	arg2->unk32 = arg2->unk0;
	arg2->unk34 = arg2->unk2;
	arg2->unk36 = arg2->unk4;
	arg2->unk38 = arg2->posX;
	arg2->unk3A = arg2->posY;
	arg2->unk3C = arg2->posZ;
}

s32 func_8000D71C_E31C(Unk8007F878_404 *arg0, Unk8007F878_404 *arg1, AnimChannelState *arg2, s32 arg3, s32 arg4, s32 arg5, f32 arg6, s32 arg7)
{
	s32 var_s1;
	u8(*new_var2)[];
	s32 base;
	AnimChannelState *ch;
	int new_var;
	arg0->unkE50 = arg4;
	base = (arg4 & 0xFFFFFF) + ((s32)(_animation_dataSegmentRomStart));
	func_800101F0_10DF0(((s32)arg0) + 8, base, 0x48);
	new_var2 = _animation_dataSegmentRomStart;
	func_800101F0_10DF0(((s32)arg0) + 0x50, base + 0x48, arg0->unk8 * 0xE);
	arg1->unkE50 = arg5;
	base = (arg5 & 0xFFFFFF) + ((s32)new_var2);
	func_800101F0_10DF0(((s32)arg1) + 8, base, 0x48);
	func_800101F0_10DF0(((s32)arg1) + 0x50, base + 0x48, arg1->unk8 * 0xE);
	var_s1 = 0;
	if (arg3 != 0)
	{
		do
		{
			ch = &arg2[var_s1];
			ch->keyframeIndex = 0;
			new_var = var_s1 ^ 0;
			ch->keyframeCount = *((u16 *)((((s32)arg0) + (var_s1 * 4)) + 0xE));
			func_8000D588_E188(arg0, arg1, ch, new_var, arg6);
			if (arg7 != 0)
			{
				ch->unk0 = ch->unk2A;
				ch->unk2 = ch->unk2C;
				ch->unk4 = ch->unk2E;
				ch->posX = (f32)ch->unk24;
				ch->posY = (f32)ch->unk26;
				ch->posZ = (f32)ch->unk28;
				ch->keyframeIndex = ch->keyframeIndex + 1;

				func_8000D588_E188(arg0, arg1, ch, var_s1, arg6);
			}
			var_s1 = (var_s1 + 1) & 0xFF;
		} while (arg3 != var_s1);
	}
	return arg4;
}

void func_8000D8DC_E4DC(Unk8007F878_404 *arg0, Unk8007F878_404 *arg1, AnimChannelState *arg2, s32 arg3, f32 arg4, f32 arg5) {
	s32 var_s0;
	AnimChannelState *ch;
	f32 duration;
	f32 elapsed;
	f32 t;

	var_s0 = 0;
	if (arg3 != 0) {
		do {
			ch = &arg2[var_s0];
			if (ch->keyframeCount != 0) {
				elapsed = ch->elapsedTime;
				duration = ch->duration;
				t = arg5 / (duration - elapsed);

				ch->unk0 = (s16)(s32)(((f32)(ch->unk2A - ch->unk0)) * t + (f32)ch->unk0);
				ch->unk2 = (s16)(s32)(((f32)(ch->unk2C - ch->unk2)) * t + (f32)ch->unk2);
				ch->unk4 = (s16)(s32)(((f32)(ch->unk2E - ch->unk4)) * t + (f32)ch->unk4);
				ch->posX = ((f32)ch->unk24 - ch->posX) * t + ch->posX;
				ch->posY = ((f32)ch->unk26 - ch->posY) * t + ch->posY;
				ch->posZ = ((f32)ch->unk28 - ch->posZ) * t + ch->posZ;
				ch->elapsedTime += arg5;

				if (ch->duration <= ch->elapsedTime) {
					ch->posX = (f32)ch->unk24;
					ch->posY = (f32)ch->unk26;
					ch->posZ = (f32)ch->unk28;
					ch->unk0 = (s16)ch->unk2A;
					ch->unk2 = (s16)ch->unk2C;
					ch->unk4 = (s16)ch->unk2E;
					ch->keyframeIndex = ch->keyframeIndex + 1;
					if (ch->keyframeCount == ch->keyframeIndex) {
						ch->keyframeCount = 0;
						ch->keyframeIndex = 0;
						if (var_s0 == 0) {
							arg1->unkE50 = 0;
							arg0->unkE50 = 0;
						}
					} else {
						func_8000D588_E188(arg0, arg1, ch, (u8)var_s0, arg4);
					}
				}
			}
			var_s0++;
			var_s0 &= 0xFF;
		} while (arg3 != var_s0);
	}
}

