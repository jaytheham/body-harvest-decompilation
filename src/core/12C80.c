#include <ultra64.h>
#include "common.h"
#include "core/linker_symbols.h"
#include "linker/rom_assets.h"
#include "overlay_gameplay/outside/linker_symbols.h"
#include "core/FD80.h"
#include "core/53F0.h"
#include "core/12C80.h"
#include "core/1050.h"

/* Audio queue, music playback, fade, and volume state. */

/* ====================== .bss ====================== */

s32 sndPlayer;
s16 availableSounds;
Unk80031424 *D_8006AB18[2];
ALCSeq *D_8006AB20[2];
ALCSeq *D_8006AB28;
s32 D_8006AB2C;
s32 D_8006AB30[2];
s32 D_8006AB38;
BhSeqFile *D_8006AB3C;
s32 D_8006AB40;
BhSeqFile *D_8006AB44;
ALBankFile *D_8006AB48;
ALBankFile *D_8006AB4C;
ALSeqpConfig D_8006AB50[2];
s32 D_8006AB88;
ALBank *D_8006AB8C;
ALBank *D_8006AB90;
s32 D_8006AB94;
ALHeap D_8006AB98;
s32 D_8006ABA8;
s32 D_8006ABAC;
s32 D_8006ABB0;
s32 D_8006ABB4;
s32 D_8006ABB8[22];

s32 D_80031CA0_328A0 = 0;
s8 currentMusicCategory = MUSIC_CAT_NONE; // (US D_80031CA4_328A4) (src: GUESS, high)
s16 D_80031CA8_328A8 = 0;
s16 D_80031CAC_328AC = -1;
s16 D_80031CB0_328B0 = 0;
s8 D_80031CB4_328B4 = 0;
s32 D_80031CB8_328B8 = 0;
s32 D_80031CBC_328BC = 0;
s32 D_80031CC0_328C0[] = {0, 0, 0, 0};
s8 pendingSeq[] = {-1, -1}; // (US D_80031CD0_328D0) (src: GUESS, high)
s16 D_80031CD4_328D4 = -1;
s32 D_80031CD8_328D8 = 0;
s16 D_80031CDC_328DC = 0;
s32 D_80031CE0_328E0 = 0;
s32 D_80031CE4_328E4[] = {0, 0};
s32 D_80031CEC_328EC = 0;
s32 D_80031CF0_328F0 = 0;
s32 D_80031CF4_328F4 = 0;
s32 D_80031CF8_328F8 = 0;
s32 D_80031CFC_328FC = 0;
s32 D_80031D00_32900 = 0;
s32 D_80031D04_32904[] = {0, 0, 0};
s32 D_80031D10_32910 = 750000;
s16 D_80031D14_32914 = 10;
s16 D_80031D18_32918 = 20;
s8 D_80031D1C_3291C[] = {-1, -1};
s32 D_80031D20_32920[] = {0, 0};
s8 seqFadeState[] = {0, 0}; // (US D_80031D28_32928) (src: GUESS, high)
f32 seqFadeFramesLeft[] = {0.0f, 0.0f}; // (US D_80031D2C_3292C) (src: GUESS, high)
f32 seqFadeFramesTotal[] = {0.0f, 0.0f}; // (US D_80031D34_32934) (src: GUESS, high)
f32 D_80031D3C_3293C[] = {0.0f, 0.0f};
f32 D_80031D44_32944[] = {0.0f, 0.0f};
s8 D_80031D4C_3294C = 0;
f32 D_80031D50_32950 = 0.0f;
f32 D_80031D54_32954 = 0.0f;
f32 D_80031D58_32958 = 0.0f;
f32 D_80031D5C_3295C = 0.0f;
f32 D_80031D60_32960 = 0.75f;
f32 D_80031D64_32964 = 1.0f;
s16 D_80031D68_32968 = -1;
s32 D_80031D6C_3296C = 0;

s16 D_80031D70_32970 = 1;

/* Music volumes. */
s32 D_80031D74_32974[] = {
	0x5FFF, 0x5FFF, 0x5FFF, 0x5FFF, 0x5FFF, 0x5FFF, 0x5FFF, 0x5FFF, 0x5FFF, 0x5FFF, 0x5FFF, 0x5FFF,
	0x5FFF, 0x5FFF, 0x5FFF, 0x5FFF, 0x5FFF, 0x5FFF, 0x5FFF, 0x5FFF, 0x5FFF, 0x5FFF, 0x5FFF, 0x5FFF,
	0x5FFF, 0x5FFF, 0x5FFF, 0x5FFF, 0x5FFF, 0x5FFF, 0x5FFF, 0x5FFF, 0x5FFF, 0x5FFF, 0x5FFF, 0x5FFF,
	0x5FFF, 0x5FFF, 0x5FFF, 0x5FFF, 0x5FFF, 0x5FFF, 0x5FFF, 0x5FFF, 0x5FFF, 0x5FFF, 0x5FFF, 0x5FFF,
	0x5FFF, 0x5FFF, 0x5FFF, 0x5FFF, 0x5FFF, 0x5FFF, 0x5FFF, 0x5FFF, 0x5FFF, 0x5FFF, 0x5FFF, 0x5FFF,
	0x5FFF, 0x5FFF, 0x5FFF, 0x5FFF, 0x5FFF, 0x5FFF, 0x5FFF, 0x5FFF, 0x5FFF, 0x5FFF, 0x5FFF, 0x5FFF,
	0x5FFF, 0x5FFF, 0x5FFF, 0x5FFF, 0x5FFF, 0x5FFF, 0x5FFF, 0x5FFF, 0x5FFF, 0x5FFF, 0x5FFF, 0x5FFF,
	0x5FFF, 0x5FFF, 0x5FFF, 0x5FFF, 0x5FFF, 0x5FFF, 0x5FFF, 0x5FFF, 0x5FFF, 0x5FFF, 0x5FFF, 0x5FFF,
	0x5FFF, 0x5FFF, 0x5FFF, 0x5FFF,
};

/* Sound volumes. */
s16 D_80031F04_32B04[] = {
	0x6FFF, 0x6FFF, 0x7FFF, 0x6FFF, 0x6FFF, 0x6FFF, 0x6FFF, 0x6FFF, 0x6FFF, 0x6FFF, 0x5FFF, 0x6FFF,
	0x7FFF, 0x6FFF, 0x7FFF, 0x6FFF, 0x6FFF, 0x7FFF, 0x6FFF, 0x6FFF, 0x7FFF, 0x6FFF, 0x7FFF, 0x6FFF,
	0x7FFF, 0x6FFF, 0x6FFF, 0x5FFF, 0x6FFF, 0x5FFF, 0x7FFF, 0x6FFF, 0x6FFF, 0x5FFF, 0x6FFF, 0x6FFF,
	0x6FFF, 0x6FFF, 0x6FFF, 0x6FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF,
	0x3FFF, 0x3FFF, 0x7FFF, 0x7FFF, 0x3AAA, 0x7FFF, 0x3FFF, 0x7FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF,
	0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x6000, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x7FFF, 0x7FFF,
	0x7FFF, 0x7FFF, 0x7FFF, 0x3FFF, 0x3FFF, 0x7FFF, 0x1FFF, 0x6FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF,
	0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x4FFF, 0x6FFF, 0x6FFF,
	0x3FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x3FFF, 0x3FFF, 0x7FFF, 0x7FFF, 0x3FFF, 0x6FFF, 0x6FFF,
	0x3FFF, 0x3FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x5000, 0x5000, 0x5000, 0x5000,
	0x3FFF, 0x3FFF, 0x7FFF, 0x3FFF, 0x6FFF, 0x6FFF, 0x4FFF, 0x4FFF, 0x3FFF, 0x3FFF, 0x6FFF, 0x6FFF,
	0x3FFF, 0x7FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF,
	0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x1FFF, 0x4FFF, 0x6FFF, 0x6FFF, 0x6FFF, 0x3FFF,
	0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x4FFF, 0x4FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF,
	0x3FFF, 0x3FFF, 0x6FFF, 0x6FFF, 0x6CCC, 0x6000, 0x5FFF, 0x7FFF, 0x7FFF, 0x6FFF, 0x6FFF, 0x6FFF,
	0x7FFF, 0x6FFF, 0x6FFF, 0x6FFF, 0x6FFF, 0x6FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF,
	0x6FFF, 0x6FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x5FFF, 0x6FFF, 0x3FFF, 0x7000, 0x7000, 0x7000, 0x7000,
	0x6FFF, 0x5FFF, 0x3FFF, 0x3FFF, 0x7FFF, 0x7FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x6FFF, 0x3FFF, 0x5FFF,
	0x3FFF, 0x5FFF, 0x5FFF, 0x6FFF, 0x4FFF, 0x3FFF, 0x3FFF, 0x5FFF, 0x5FFF, 0x6FFF, 0x3FFF, 0x5FFF,
	0x3FFF, 0x3FFF, 0x7FFF, 0x7FFF, 0x5FFF, 0x7FFF, 0x2FFF, 0x6FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF,
	0x3FFF, 0x3FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x6FFF, 0x6FFF, 0x6FFF, 0x6FFF, 0x6FFF, 0x7FFF, 0x7FFF,
	0x7FFF, 0x7FFF, 0x4FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF,
	0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF,
	0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF,
	0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF,
	0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF,
	0x7FFF, 0x7FFF, 0x7FFF, 0x4FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x6FFF, 0x7FFF,
	0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x5FFF,
	0x5FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x4FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF,
	0x7FFF, 0x7FFF, 0x6FFF, 0x3FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF,
	0x4FFF, 0x3FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x2FFF, 0x7FFF, 0x7FFF, 0x3FFF, 0x7FFF, 0x7FFF, 0x3FFF,
	0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x3FFF, 0x7FFF, 0x7FFF,
	0x7FFF, 0x7FFF, 0x2FFF, 0x7FFF, 0x6FFF, 0x7FFF, 0x7FFF, 0x5FFF, 0x2FFF, 0x7FFF, 0x7FFF, 0x5FFF,
	0x6FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF,
};

/* Sound priorities; D_80032310_32F10 aliases entry 0xE8. */
u8 D_80032228_32E28[] = {
	127, 127, 127, 127, 127, 127, 127, 127, 127, 127, 127, 127,
	127, 127, 127, 127, 127, 127, 127, 127, 127, 127, 127, 127,
	127, 127, 127, 127, 127, 127, 127, 127, 127, 127, 127, 127,
	127, 127, 127, 127, 127, 127, 127, 127, 127, 127, 127, 127,
	127, 127, 127, 127, 127, 127, 127, 127, 127, 127, 127, 127,
	0, 0, 0, 0, 0, 127, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 127, 0, 127, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 125, 125, 125, 125, 125, 125,
	125, 125, 125, 125, 125, 125, 125, 125, 125, 125, 125, 125,
	125, 125, 125, 125, 125, 125, 125, 125, 125, 125, 125, 125,
	125, 125, 125, 125, 125, 125, 127, 127, 125, 125, 127, 127,
	127, 127, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 127, 0, 127, 0, 0, 0, 0, 0, 0, 0, 127,
	0, 0, 0, 0, 127, 125, 0, 0, 0, 0, 0, 0,
	125, 0, 0, 127, 127, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 125, 125, 0, 127, 127, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 125, 125, 125, 125,
	125, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 127, 127, 0, 0, 0, 0, 0, 0, 0, 127, 0,
	125, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	127, 127, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 124, 124, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 127, 0, 0, 127, 0, 0, 0,
	127, 127, 0, 0, 0, 0, 0, 0, 0, 0, 0, 127,
	0, 125, 127, 127, 125, 125, 0, 127, 0, 0, 0, 127,
	127, 0, 0, 0, 0, 0,
};

/* Terrain audio values. */
f32 D_800323BC_32FBC[] = {
	0.3f, 0.3f, 0.1f, 0.1f, 0.3f, 0.2f, 0.15f, 0.2f, 0.1f, 0.3f,
	0.3f, 0.2f, 0.3f, 0.1f, 0.15f, 0.3f, 0.3f, 0.3f, 0.3f, 0.3f,
	0.3f, 0.2f, 0.3f, 0.2f, 0.1f, 0.1f, 0.3f, 0.2f, 0.1f,
};

/* Sound distance limits. */
f32 D_80032430_33030[] = {
	8e+02f, 8e+02f, 8e+02f, 8e+02f, 8e+02f, 8e+02f, 8e+02f, 8e+02f,
	8e+02f, 8e+02f, 8e+02f, 8e+02f, 8e+02f, 8e+02f, 8e+02f, 8e+02f,
	4e+03f, 8e+02f, 8e+02f, 8e+02f, 8e+02f, 8e+02f, 8e+02f, 8e+02f,
	8e+02f, 8e+02f, 8e+02f, 8e+02f, 4e+03f, 4e+03f, 1e+03f, 5e+03f,
	5e+03f, 5e+03f, 5e+03f, 5e+03f, 5e+03f, 5e+03f, 5e+03f, 2e+03f,
	2e+03f, 2e+03f, 2e+03f, 2e+03f, 2e+03f, 2e+03f, 2e+03f, 2e+03f,
	2e+03f, 2e+03f, 4e+03f, 2e+03f, 2e+03f, 1e+03f, 2e+03f, 2e+03f,
	2e+03f, 2e+03f, 2e+03f, 2e+03f, 2e+03f, 2e+03f, 2e+03f, 2e+03f,
	2e+03f, 2e+03f, 2e+03f, 2e+03f, 2e+03f, 2e+03f, 2e+03f, 2e+03f,
	2e+03f, 2e+03f, 2e+03f, 2e+03f, 2e+03f, 2e+03f, 4e+03f, 2e+03f,
	2e+03f, 2e+03f, 2e+03f, 2e+03f, 2e+03f, 2e+03f, 2e+03f, 2e+03f,
	2e+03f, 2e+03f, 4e+03f, 4e+03f, 5e+03f, 3e+03f, 3e+03f, 3e+03f,
	3.5e+03f, 4.5e+03f, 4.5e+03f, 4.5e+03f, 4e+03f, 101.0f, 102.0f, 103.0f,
	3.5e+03f, 8e+03f, 5e+03f, 4.5e+03f, 108.0f, 109.0f, 2e+03f, 4e+03f,
	5e+03f, 113.0f, 114.0f, 115.0f, 3e+03f, 3.5e+03f, 4e+03f, 4.5e+03f,
	4.5e+03f, 4.5e+03f, 8e+03f, 4.5e+03f, 5e+03f, 5e+03f, 5e+02f, 5e+02f,
	128.0f, 129.0f, 3.5e+03f, 4e+03f, 4.5e+03f, 5e+03f, 134.0f, 135.0f,
	136.0f, 137.0f, 138.0f, 139.0f, 1e+03f, 1e+03f, 4e+03f, 1e+03f,
	1e+03f, 2e+03f, 146.0f, 147.0f, 148.0f, 149.0f, 1e+03f, 1e+03f,
	2e+03f, 2e+03f, 2e+03f, 155.0f, 156.0f, 157.0f, 158.0f, 159.0f,
	2e+03f, 2e+03f, 162.0f, 163.0f, 164.0f, 165.0f, 166.0f, 167.0f,
	168.0f, 169.0f, 8e+03f, 4e+03f, 5e+02f, 5e+02f, 5e+03f, 3e+03f,
	4e+03f, 4e+03f, 4e+03f, 6e+03f, 8e+03f, 4e+03f, 4e+03f, 183.0f,
	2e+03f, 7e+03f, 186.0f, 187.0f, 188.0f, 189.0f, 1.9e+02f, 191.0f,
	2e+03f, 2e+03f, 2e+03f, 2e+03f, 4e+03f, 2e+03f, 2e+03f, 199.0f,
	2e+03f, 2e+03f, 2e+03f, 2e+03f, 2e+03f, 3e+03f, 3e+03f, 4e+03f,
	2.5e+03f, 4e+03f, 2.5e+03f, 4e+03f, 4e+03f, 2.5e+03f, 2.5e+03f, 215.0f,
	216.0f, 2.5e+03f, 2.5e+03f, 6e+03f, 1e+04f, 4e+03f, 2.5e+03f, 2.5e+03f,
	2.5e+03f, 2.5e+03f, 2.5e+03f, 2e+03f, 2e+03f, 229.0f, 6e+03f, 4e+03f,
	5.5e+03f, 5e+03f, 4.5e+03f, 8e+03f, 236.0f, 237.0f, 3e+03f, 3e+03f,
	3e+03f, 2.5e+03f, 4e+03f, 8e+03f, 8e+03f, 2e+03f, 2e+03f, 2e+03f,
	2e+03f, 249.0f, 2e+03f, 2e+03f, 2e+03f, 2e+03f, 2e+03f, 2e+03f,
	2e+03f, 2e+03f, 2e+03f, 2e+03f, 6e+03f, 6e+03f, 6e+03f, 6e+03f,
	1e+04f, 2e+03f, 2e+03f, 2e+03f, 268.0f, 269.0f, 2.7e+02f, 271.0f,
	272.0f, 273.0f, 274.0f, 275.0f, 276.0f, 2e+03f, 2e+03f, 2e+03f,
	2e+03f, 2e+03f, 2e+03f, 2e+03f, 2e+03f, 2e+03f, 286.0f, 287.0f,
	288.0f, 289.0f, 2.9e+02f, 291.0f, 292.0f, 293.0f, 294.0f, 295.0f,
	296.0f, 297.0f, 298.0f, 299.0f, 2e+03f, 2e+03f, 2e+03f, 2e+03f,
	2e+03f, 2e+03f, 2e+03f, 2e+03f, 2e+03f, 2e+03f, 2e+03f, 2e+03f,
	3.5e+03f, 2e+03f, 2e+03f, 2e+03f, 2e+03f, 2e+03f, 2e+03f, 4e+03f,
	2e+03f, 2e+03f, 322.0f, 323.0f, 324.0f, 325.0f, 326.0f, 327.0f,
	328.0f, 329.0f, 4e+03f, 2e+03f, 4e+03f, 4e+03f, 4e+03f, 2e+03f,
	4e+03f, 4e+03f, 338.0f, 339.0f, 2e+03f, 2e+03f, 5e+03f, 343.0f,
	344.0f, 345.0f, 346.0f, 347.0f, 348.0f, 349.0f, 4e+03f, 4e+03f,
	352.0f, 353.0f, 354.0f, 355.0f, 356.0f, 357.0f, 358.0f, 359.0f,
	2e+03f, 2e+03f, 2e+03f, 6e+03f, 6e+03f, 2e+03f, 2e+03f, 2e+03f,
	2e+03f, 2e+03f, 2e+03f, 2e+03f, 2e+03f, 1e+03f, 2e+03f, 2e+03f,
	2e+03f, 2e+03f, 2e+03f, 2e+03f, 2e+03f, 5e+03f, 2e+03f, 3e+03f,
	2e+03f, 8e+03f, 6e+03f, 6e+03f, 4e+03f, 4e+03f, 8e+03f, 4e+03f,
	4e+03f, 8e+03f, 8e+03f, 3e+03f, 6e+03f, 2e+03f, 2e+03f, 2e+03f,
	4e+02f, 401.0f,
};

/* Sound pitch values. */
f32 D_80032A78_33678[] = {
	0.5f, 0.5f, 0.4375f, 0.5f, 4.0f, 5.0f, 0.5f, 7.0f,
	8.0f, 0.5f, 1.0f, 0.5f, 0.5f, 0.4375f, 0.9375f, 15.0f,
	0.5f, 0.875f, 18.0f, 0.875f, 0.5f, 21.0f, 0.4375f, 23.0f,
	0.4375f, 25.0f, 26.0f, 0.05f, 1.0f, 0.25f, 1.0f, 31.0f,
	32.0f, 0.4375f, 34.0f, 35.0f, 36.0f, 37.0f, 0.75f, 0.4375f,
	4e+01f, 41.0f, 42.0f, 43.0f, 44.0f, 45.0f, 46.0f, 47.0f,
	48.0f, 49.0f, 0.3f, 1.0f, 0.25f, 0.21875f, 0.328125f, 0.4375f,
	56.0f, 57.0f, 58.0f, 59.0f, 0.594594f, 0.4375f, 0.25f, 0.5f,
	64.0f, 65.0f, 66.0f, 67.0f, 68.0f, 69.0f, 7e+01f, 71.0f,
	72.0f, 73.0f, 74.0f, 75.0f, 76.0f, 77.0f, 78.0f, 79.0f,
	8e+01f, 81.0f, 82.0f, 83.0f, 84.0f, 85.0f, 86.0f, 87.0f,
	88.0f, 89.0f, 0.4375f, 0.3535f, 0.280594f, 1.0f, 0.5f, 0.5f,
	0.5f, 0.5f, 0.5f, 0.5f, 0.4375f, 101.0f, 102.0f, 103.0f,
	0.3f, 0.4f, 0.4375f, 0.875f, 108.0f, 109.0f, 0.5f, 0.625f,
	0.625f, 113.0f, 114.0f, 115.0f, 1.0f, 1.0f, 0.875f, 0.875f,
	0.5f, 0.5f, 0.5f, 0.5f, 0.25f, 0.4375f, 0.4375f, 0.4375f,
	128.0f, 129.0f, 1.0f, 1.0f, 1.0f, 1.0f, 134.0f, 135.0f,
	136.0f, 137.0f, 138.0f, 139.0f, 0.4375f, 0.4375f, 0.4375f, 143.0f,
	0.4375f, 0.4375f, 0.71875f, 147.0f, 148.0f, 149.0f, 1.0f, 1.0f,
	0.25f, 0.5f, 0.5f, 155.0f, 156.0f, 157.0f, 158.0f, 159.0f,
	1.0f, 1.0f, 162.0f, 163.0f, 164.0f, 165.0f, 166.0f, 167.0f,
	168.0f, 169.0f, 0.4375f, 1.0f, 1.0f, 1.0f, 0.75f, 0.375f,
	0.5f, 0.5f, 1.0f, 0.25f, 0.219969f, 1.0f, 0.4375f, 0.25f,
	1.0f, 1.0f, 186.0f, 187.0f, 188.0f, 189.0f, 0.5f, 1.0f,
	0.875f, 0.875f, 1.0f, 0.689063f, 0.689063f, 0.21875f, 0.25f, 0.5f,
	0.38275f, 0.327719f, 0.347219f, 0.875f, 1.0f, 0.25f, 206.0f, 0.5f,
	0.4375f, 0.4375f, 0.4375f, 0.5f, 0.5f, 213.0f, 0.5f, 1.0f,
	0.53125f, 0.4375f, 0.5f, 0.328125f, 2.2e+02f, 221.0f, 0.5f, 223.0f,
	224.0f, 0.4375f, 226.0f, 227.0f, 0.4375f, 229.0f, 0.3125f, 0.3125f,
	1.0f, 0.3125f, 0.4375f, 0.5f, 236.0f, 237.0f, 0.4375f, 0.4375f,
	0.4375f, 1.0f, 0.5f, 0.25f, 1.0f, 245.0f, 1.0f, 0.5f,
	248.0f, 249.0f, 1.0f, 0.5f, 0.5f, 0.328125f, 0.689063f, 255.0f,
	1.0f, 0.689063f, 258.0f, 259.0f, 0.5f, 0.5f, 0.5f, 0.5f,
	1.0f, 265.0f, 266.0f, 267.0f, 268.0f, 269.0f, 2.7e+02f, 271.0f,
	272.0f, 273.0f, 274.0f, 275.0f, 276.0f, 277.0f, 278.0f, 279.0f,
	2.8e+02f, 281.0f, 282.0f, 283.0f, 284.0f, 285.0f, 286.0f, 287.0f,
	288.0f, 289.0f, 2.9e+02f, 291.0f, 292.0f, 293.0f, 294.0f, 295.0f,
	296.0f, 297.0f, 298.0f, 299.0f, 0.5f, 0.25f, 0.5f, 0.689063f,
	304.0f, 305.0f, 0.5f, 0.5f, 308.0f, 309.0f, 3.1e+02f, 0.344531f,
	0.25f, 0.5f, 1.0f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f,
	3.2e+02f, 321.0f, 322.0f, 323.0f, 324.0f, 325.0f, 326.0f, 327.0f,
	328.0f, 329.0f, 3.3e+02f, 0.5f, 332.0f, 333.0f, 0.5f, 0.5f,
	336.0f, 0.689063f, 0.5f, 339.0f, 1.0f, 341.0f, 1.0f, 343.0f,
	344.0f, 345.0f, 346.0f, 347.0f, 348.0f, 349.0f, 0.5f, 1.0f,
	352.0f, 353.0f, 354.0f, 355.0f, 356.0f, 357.0f, 358.0f, 359.0f,
	0.25f, 361.0f, 1.0f, 363.0f, 0.689063f, 0.689063f, 0.5f, 367.0f,
	1.0f, 369.0f, 3.7e+02f, 0.5f, 0.344531f, 0.75f, 0.689063f, 0.5f,
	0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.344531f, 0.5f,
	0.75f, 0.25f, 0.25f, 0.15625f, 1.0f, 0.328125f, 0.625f, 0.75f,
	0.75f, 0.25f, 0.25f, 0.53125f, 0.375f, 0.75f,
};

/* Vehicle audio settings, 21 entries per level. */
VehicleAudioSpec D_800330B0_33CB0[5][21] = {
	{
		{-1, -1, {255, 255, 0, 0}, 0.21875f, 0.175f, {0, 100, 0, 50}, 3.5f},
		{19, -1, {255, 255, 0, 0}, 0.21875f, 0.875f, {0, 100, 0, 50}, 0.4375f},
		{20, -1, {255, 255, 0, 0}, 0.21875f, 0.4375f, {0, 100, 0, 50}, 0.41f},
		{20, -1, {255, 255, 0, 0}, 0.21875f, 0.4375f, {0, 100, 0, 50}, 0.41f},
		{30, -1, {255, 255, 0, 0}, 0.25f, 0.6f, {0, 100, 0, 50}, 0.6f},
		{22, -1, {255, 255, 0, 0}, 0.21875f, 0.4375f, {0, 100, 0, 50}, 0.2f},
		{24, -1, {255, 255, 0, 0}, 0.21875f, 0.4375f, {0, 100, 0, 50}, 0.21875f},
		{22, -1, {255, 255, 0, 0}, 0.21875f, 0.4375f, {0, 100, 0, 50}, 0.21875f},
		{22, -1, {255, 255, 0, 0}, 0.21875f, 0.4375f, {0, 100, 0, 50}, 0.21875f},
		{17, -1, {255, 255, 0, 0}, 0.21875f, 0.75f, {0, 100, 0, 50}, 0.4f},
		{24, -1, {255, 255, 0, 0}, 0.21875f, 0.75f, {0, 100, 0, 50}, 0.31f},
		{10, 170, {255, 255, 0, 0}, 0.21875f, 1.0f, {0, 100, 0, 50}, 0.5f},
		{24, -1, {255, 255, 0, 0}, 0.21875f, 0.4375f, {0, 100, 0, 50}, 0.25f},
		{20, -1, {255, 255, 0, 0}, 0.21875f, 0.4375f, {0, 100, 0, 50}, 0.4f},
		{10, -1, {255, 255, 0, 0}, 0.21875f, 1.0f, {0, 100, 0, 50}, 0.4f},
		{24, -1, {255, 255, 0, 0}, 0.21875f, 0.4375f, {0, 100, 0, 50}, 0.30625f},
		{30, -1, {255, 255, 0, 0}, 0.2f, 0.5f, {0, 100, 0, 50}, 0.5f},
		{-1, -1, {255, 255, 0, 0}, 0.21875f, 0.4375f, {0, 100, 0, 50}, 0.21875f},
		{-1, -1, {255, 255, 0, 0}, 0.21875f, 0.4375f, {0, 100, 0, 50}, 0.21875f},
		{38, -1, {255, 255, 0, 0}, 0.21875f, 0.4375f, {0, 100, 0, 50}, 0.21875f},
		{-1, -1, {255, 255, 0, 0}, 0.21875f, 0.4375f, {0, 100, 0, 50}, 0.21875f},
	},
	{
		{-1, -1, {255, 255, 0, 0}, 0.21875f, 0.175f, {0, 100, 0, 50}, 3.5f},
		{-1, -1, {255, 255, 0, 0}, 0.21875f, 0.4375f, {0, 100, 0, 50}, 0.21875f},
		{33, -1, {255, 255, 0, 0}, 0.21875f, 0.4375f, {0, 100, 0, 50}, 0.21875f},
		{24, -1, {255, 255, 0, 0}, 0.2f, 0.8f, {0, 100, 0, 50}, 0.30625f},
		{20, -1, {255, 255, 0, 0}, 0.1f, 0.4375f, {0, 100, 0, 50}, 0.5f},
		{22, -1, {255, 255, 0, 0}, 0.21875f, 0.4375f, {0, 100, 0, 50}, 0.21875f},
		{27, -1, {255, 255, 0, 0}, 0.1f, 0.35f, {1, 194, 0, 250}, 0.875f},
		{22, -1, {255, 255, 0, 0}, 0.21875f, 0.4375f, {0, 100, 0, 50}, 0.21875f},
		{22, -1, {255, 255, 0, 0}, 0.21875f, 0.4375f, {0, 100, 0, 50}, 0.21875f},
		{12, -1, {255, 255, 0, 0}, 0.1f, 0.4375f, {0, 100, 0, 50}, 0.16f},
		{30, -1, {255, 255, 0, 0}, 0.21875f, 0.21875f, {0, 100, 0, 50}, 0.3785f},
		{12, -1, {255, 255, 0, 0}, 0.31875f, 0.8375f, {0, 100, 0, 50}, 0.295f},
		{30, -1, {255, 255, 0, 0}, 0.13125f, 0.675625f, {0, 100, 0, 50}, 0.5f},
		{20, -1, {255, 255, 0, 0}, 0.1f, 0.4375f, {0, 100, 0, 50}, 0.25f},
		{22, -1, {255, 255, 0, 0}, 0.21875f, 0.4375f, {0, 100, 0, 50}, 0.21875f},
		{24, -1, {255, 255, 0, 0}, 0.21875f, 0.4375f, {0, 100, 0, 50}, 0.21875f},
		{30, -1, {255, 255, 0, 0}, 0.0875f, 0.21484663f, {0, 100, 0, 50}, 0.4444f},
		{20, -1, {255, 255, 0, 0}, 0.1f, 0.4375f, {0, 100, 0, 50}, 0.25f},
		{-1, -1, {255, 255, 0, 0}, 0.21875f, 0.4375f, {0, 100, 0, 50}, 0.21875f},
		{38, -1, {255, 255, 0, 0}, 0.21875f, 0.4375f, {0, 100, 0, 50}, 0.21875f},
		{-1, -1, {255, 255, 0, 0}, 0.21875f, 0.4375f, {0, 100, 0, 50}, 0.21875f},
	},
	{
		{-1, -1, {255, 255, 0, 0}, 0.21875f, 0.175f, {0, 100, 0, 50}, 3.5f},
		{11, -1, {255, 255, 0, 0}, 0.21875f, 0.4375f, {0, 100, 0, 50}, 0.25f},
		{11, -1, {255, 255, 0, 0}, 0.21875f, 0.4375f, {0, 100, 0, 50}, 0.21875f},
		{10, -1, {255, 255, 0, 0}, 0.21875f, 0.6375f, {0, 100, 0, 50}, 0.5f},
		{11, -1, {255, 255, 0, 0}, 0.21875f, 1.0f, {0, 100, 0, 50}, 0.25f},
		{12, -1, {255, 255, 0, 0}, 0.21875f, 0.6375f, {0, 100, 0, 50}, 0.21875f},
		{11, -1, {255, 255, 0, 0}, 0.21875f, 0.4375f, {0, 100, 0, 50}, 0.25f},
		{28, -1, {255, 255, 0, 0}, 0.1f, 0.4375f, {0, 100, 0, 50}, 0.21875f},
		{29, -1, {255, 255, 0, 0}, 0.1f, 0.4375f, {0, 100, 0, 50}, 0.21875f},
		{14, -1, {255, 255, 0, 0}, 0.21875f, 0.4375f, {0, 100, 0, 50}, 0.25f},
		{12, -1, {255, 255, 0, 0}, 0.21875f, 0.8375f, {0, 100, 0, 50}, 0.3f},
		{24, -1, {255, 255, 0, 0}, 0.21875f, 0.4375f, {0, 100, 0, 50}, 0.25f},
		{17, -1, {255, 255, 0, 0}, 0.21875f, 0.4375f, {0, 100, 0, 50}, 0.25f},
		{16, -1, {255, 255, 0, 0}, 0.21875f, 0.4375f, {0, 100, 0, 50}, 0.21875f},
		{22, -1, {255, 255, 0, 0}, 0.21875f, 0.4375f, {0, 100, 0, 50}, 0.21875f},
		{12, -1, {255, 255, 0, 0}, 0.21875f, 0.4375f, {0, 100, 0, 50}, 0.21875f},
		{17, -1, {255, 255, 0, 0}, 0.21875f, 0.4375f, {0, 100, 0, 50}, 0.5f},
		{388, -1, {255, 255, 0, 0}, 0.1f, 0.18f, {0, 100, 0, 50}, 0.11875f},
		{19, -1, {255, 255, 0, 0}, 0.21875f, 0.4375f, {0, 100, 0, 50}, 0.21875f},
		{38, -1, {255, 255, 0, 0}, 0.21875f, 0.4375f, {0, 100, 0, 50}, 0.21875f},
		{22, -1, {255, 255, 0, 0}, 0.21875f, 0.4375f, {0, 100, 0, 50}, 0.21875f},
	},
	{
		{-1, -1, {255, 255, 0, 0}, 0.21875f, 0.175f, {0, 100, 0, 50}, 3.5f},
		{22, -1, {255, 255, 0, 0}, 0.21875f, 0.4375f, {0, 100, 0, 50}, 0.21875f},
		{22, -1, {255, 255, 0, 0}, 0.21875f, 0.4375f, {0, 100, 0, 50}, 0.25f},
		{-1, -1, {255, 255, 0, 0}, 0.21875f, 0.4375f, {0, 100, 0, 50}, 0.25f},
		{22, -1, {255, 255, 0, 0}, 0.21875f, 0.4375f, {0, 100, 0, 50}, 0.21875f},
		{28, -1, {255, 255, 0, 0}, 0.1f, 0.4375f, {0, 100, 0, 50}, 0.21875f},
		{22, -1, {255, 255, 0, 0}, 0.1378f, 0.4375f, {1, 94, 0, 250}, 0.1378f},
		{30, -1, {255, 255, 0, 0}, 0.13125f, 0.675625f, {0, 100, 0, 50}, 0.5f},
		{16, -1, {255, 255, 0, 0}, 0.1f, 0.5375f, {0, 100, 0, 50}, 0.2f},
		{29, -1, {255, 255, 0, 0}, 0.1f, 0.4375f, {0, 100, 0, 50}, 0.21875f},
		{33, -1, {255, 255, 0, 0}, 0.551216f, 0.875f, {1, 214, 0, 250}, 2.5f},
		{10, -1, {255, 255, 0, 0}, 0.21875f, 0.4375f, {0, 100, 0, 50}, 0.25f},
		{24, -1, {255, 255, 0, 0}, 0.11875f, 0.5375f, {0, 100, 0, 50}, 0.325f},
		{22, -1, {255, 255, 0, 0}, 0.23179f, 0.45f, {1, 194, 0, 250}, 0.275f},
		{16, -1, {255, 255, 0, 0}, 0.21875f, 0.4375f, {0, 100, 0, 50}, 0.21875f},
		{22, -1, {255, 255, 0, 0}, 0.21875f, 0.4375f, {0, 100, 0, 50}, 0.21875f},
		{17, -1, {255, 255, 0, 0}, 0.21875f, 0.4375f, {0, 100, 0, 50}, 0.21875f},
		{39, -1, {255, 255, 0, 0}, 0.21875f, 0.4375f, {0, 100, 0, 50}, 0.25f},
		{24, -1, {255, 255, 0, 0}, 0.21875f, 0.4375f, {0, 100, 0, 50}, 0.21875f},
		{38, -1, {255, 255, 0, 0}, 0.21875f, 0.4375f, {0, 100, 0, 50}, 0.25f},
		{-1, -1, {255, 255, 0, 0}, 0.21875f, 0.4375f, {0, 100, 0, 50}, 0.25f},
	},
	{
		{-1, -1, {255, 255, 0, 0}, 0.21875f, 0.4375f, {0, 100, 0, 50}, 3.5f},
		{38, -1, {255, 255, 0, 0}, 0.21875f, 0.4375f, {0, 100, 0, 50}, 0.21875f},
		{38, -1, {255, 255, 0, 0}, 0.21875f, 0.4375f, {0, 100, 0, 50}, 0.21875f},
		{38, -1, {255, 255, 0, 0}, 0.21875f, 0.4375f, {0, 100, 0, 50}, 0.21875f},
		{38, -1, {255, 255, 0, 0}, 0.21875f, 0.4375f, {0, 100, 0, 50}, 0.21875f},
		{38, -1, {255, 255, 0, 0}, 0.21875f, 0.4375f, {0, 100, 0, 50}, 0.21875f},
		{38, -1, {255, 255, 0, 0}, 0.21875f, 0.4375f, {0, 100, 0, 50}, 0.21875f},
		{-1, -1, {255, 255, 0, 0}, 0.21875f, 0.4375f, {0, 100, 0, 50}, 0.21875f},
		{-1, -1, {255, 255, 0, 0}, 0.21875f, 0.4375f, {0, 100, 0, 50}, 0.21875f},
		{-1, -1, {255, 255, 0, 0}, 0.21875f, 0.4375f, {0, 100, 0, 50}, 0.21875f},
		{-1, -1, {255, 255, 0, 0}, 0.21875f, 0.4375f, {0, 100, 0, 50}, 0.21875f},
		{-1, -1, {255, 255, 0, 0}, 0.21875f, 0.4375f, {0, 100, 0, 50}, 0.21875f},
		{-1, -1, {255, 255, 0, 0}, 0.21875f, 0.4375f, {0, 100, 0, 50}, 0.21875f},
		{-1, -1, {255, 255, 0, 0}, 0.21875f, 0.4375f, {0, 100, 0, 50}, 0.21875f},
		{-1, -1, {255, 255, 0, 0}, 0.21875f, 0.4375f, {0, 100, 0, 50}, 0.21875f},
		{-1, -1, {255, 255, 0, 0}, 0.21875f, 0.4375f, {0, 100, 0, 50}, 0.21875f},
		{-1, -1, {255, 255, 0, 0}, 0.21875f, 0.4375f, {0, 100, 0, 50}, 0.21875f},
		{-1, -1, {255, 255, 0, 0}, 0.21875f, 0.4375f, {0, 100, 0, 50}, 0.21875f},
		{-1, -1, {255, 255, 0, 0}, 0.21875f, 0.4375f, {0, 100, 0, 50}, 0.21875f},
		{38, -1, {255, 255, 0, 0}, 0.21875f, 0.4375f, {0, 100, 0, 50}, 0.21875f},
		{-1, -1, {255, 255, 0, 0}, 0.21875f, 0.4375f, {0, 100, 0, 50}, 0.21875f},
	},
};

/* Per-level sound IDs. */
s16 D_80033A88_34688[5][16] = {
	{217, 217, 217, 217, 217, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
	{217, 217, 217, 217, 217, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
	{217, 217, 217, 217, 217, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
	{217, 217, 217, 217, 217, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
	{225, 225, 225, 225, 225, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
};

/* Weapon sound remap: indexed by weapon sound ID - 90 (WeaponType.unkC) in func_80015674_16274. */
s16 D_80033B28_34728[] = {
	140, 140, 140, -1, 141, 142, -1, -1, -1, -1, -1, -1, -1, -1, 144, 144, -1, 145,
};

s16 D_80033B4C_3474C = -1;

s32 D_80033B50_34750 = 0;

/* Synthesizer effect parameters copied into synData at audio initialization. */
BhAudioGlobals D_80033B54_34754 = {{
	0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x38, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x60,
	0x00, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0xD9, 0x9A, 0x00, 0x00, 0x0E, 0x10, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x60, 0x00, 0x00, 0x02, 0x20,
	0x00, 0x00, 0x26, 0x66, 0xFF, 0xFF, 0xD9, 0x9A, 0x00, 0x00, 0x2B, 0x84, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x50, 0x00, 0x00, 0x00, 0x07, 0x00, 0x00, 0x00, 0x16, 0x00,
	0x00, 0x00, 0x40, 0x00, 0xFF, 0xFF, 0xC0, 0x00, 0x00, 0x00, 0x11, 0xEB, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x07, 0xC0, 0x00, 0x00, 0x11, 0xC0,
	0x00, 0x00, 0x20, 0x00, 0xFF, 0xFF, 0xE0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1B, 0xE0, 0x00, 0x00, 0x30, 0xA0,
	0x00, 0x00, 0x40, 0x00, 0xFF, 0xFF, 0xC0, 0x00, 0x00, 0x00, 0x11, 0xEB, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x60, 0x00, 0x00, 0x00, 0x1C, 0xA0, 0x00, 0x00, 0x29, 0x00,
	0x00, 0x00, 0x20, 0x00, 0xFF, 0xFF, 0xE0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x29, 0x00, 0x00, 0x00, 0x2E, 0x20,
	0x00, 0x00, 0x20, 0x00, 0xFF, 0xFF, 0xE0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x33, 0x80,
	0x00, 0x00, 0x46, 0x50, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x70, 0x00,
}};

/* Sound variation cycles and their current indices. */
s8 D_80033C5C_3485C[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14};
u8 D_80033C6C_3486C = 0;
s8 D_80033C70_34870[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15};
u8 D_80033C80_34880 = 0;
s8 D_80033C84_34884[] = {0, 1, 2, 3};

void func_80012080_12C80(s32 arg0)
{
	s32 *v0;
	s32 *v1;
	if (D_8006AB88 == 0)
	{
		return;
	}
	if (arg0 == -1)
	{
		v0 = D_8006AAD0; v1 = D_8006ABB8;
		for (arg0 = 0; arg0 != 0x10; arg0++)
		{
			v0[arg0] = arg0;
			v1[arg0] = 0;
		}

		D_80031CA0_328A0 = 0;
		return;
	}
	D_8006AAD0[arg0] = arg0;
	D_80031CA0_328A0 -= 1;
}

SoundNode *func_80012128_12D28() {
	s32 i;
	s32 j;
	s32 *slot;
	SoundNode **entry;

	if (D_8006AB88 == 0) {
		return NULL;
	}
	i = 0;
	j = 0;
	if (D_80031CA0_328A0 >= 0x11) {
		return NULL;
	}
	slot = D_8006AAD0;
	do {
		if (*slot != -1) {
			*slot = -1;
			break;
		}
		i++;
		j += 4;
		slot++;
	} while (i != 0x10);
	entry = (SoundNode **)((char *)D_8006AA88 + j);
	(*entry)->unk4 = i;
	return *entry;
}

s32 func_800121B4_12DB4(SoundNode arg0, SoundNode **arg1, SoundNode **arg2)
{
	SoundNode *node;
	SoundNode *src;
	SoundNode *prev;
	s16 *counter;
	s16 savedIndex;
	s32 diff;
	s16 value;

	if (D_8006AB88 == 0)
	{
		return -1;
	}
	src = *arg1;
	D_80031CA0_328A0 += 1;
	if (D_80031CA0_328A0 >= 0x11)
	{
		D_80031CA0_328A0 -= 1;
		return -1;
	}
	node = func_80012128_12D28();
	if (node == NULL)
	{
		return -1;
	}
	savedIndex = node->unk4;
	*node = arg0;
	counter = &D_80033B4C_3474C;
	node->unk4 = savedIndex;
	if (*arg2 == NULL)
	{
		s16 id;

		value = *counter;
		node->unk34 = NULL;
		node->unk30 = NULL;
		node->unk10 = id = ++value;
		*arg2 = node;
		*arg1 = node;
		*counter = id;
		return id;
	}
	prev = NULL;
	while (src != NULL)
	{
		value = node->unk2;
		diff = src->unk2 - value;
		if (diff < 0)
		{
			prev = src;
			src = src->unk34;
		}
		else
		{
			if (src->unk30 != NULL)
			{
				s16 id;

				value = *counter;
				src->unk30->unk34 = node;
				node->unk34 = src;
				node->unk30 = src->unk30;
				src->unk30 = node;
				node->unk10 = id = ++value;
				*counter = id;
				return id;
			}
			else
			{
				s16 id;

				value = *counter;
				node->unk34 = src;
				node->unk30 = NULL;
				src->unk30 = node;
				node->unk10 = id = ++value;
				*arg1 = node;
				*counter = id;
				return id;
			}
		}
	}
	{
		s16 id;

		value = *counter;
		prev->unk34 = node;
		node->unk34 = NULL;
		node->unk30 = prev;
		node->unk10 = id = ++value;
		*arg2 = node;
		*counter = id;
		return id;
	}
}

void func_800123A4_12FA4(SoundNode *arg0, SoundNode **arg1, SoundNode **arg2) {
	if (D_8006AB88 != 0 && arg0 != NULL) {
		func_80012080_12C80(arg0->unk4);
		if (arg0 == *arg1) {
			*arg1 = arg0->unk34;
			if (*arg1 != NULL) {
				(*arg1)->unk30 = NULL;
				return;
			}
			*arg2 = NULL;
			return;
		}
		arg0->unk30->unk34 = arg0->unk34;
		if (arg0 != *arg2) {
			arg0->unk34->unk30 = arg0->unk30;
			return;
		}
		*arg2 = arg0->unk30;
	}
}

SoundNode *func_8001244C_1304C(s16 arg0) {
	SoundNode *var_v1;

	if (D_8006AB88 == 0) {
		return NULL;
	}
	var_v1 = D_8006AA80;
	while (var_v1 != NULL) {
		if (arg0 == var_v1->slot) {
			return var_v1;
		}
		var_v1 = var_v1->unk34;
	}
	return NULL;
}

SoundNode *func_800124A8_130A8(u16 arg0) {
	SoundNode *var_v1;

	if (D_8006AB88 == 0) {
		return NULL;
	}
	var_v1 = D_8006AA84;
	while (var_v1 != NULL) {
		if (arg0 == var_v1->soundId) {
			return var_v1;
		}
		var_v1 = var_v1->unk30;
	}
	return NULL;
}

SoundNode *func_80012508_13108(u16 arg0) {
	SoundNode *var_v1;

	if (D_8006AB88 == 0) {
		return NULL;
	}
	var_v1 = D_8006AA84;
	while (var_v1 != NULL) {
		if (arg0 == var_v1->unk10) {
			return var_v1;
		}
		var_v1 = var_v1->unk30;
	}
	return NULL;
}

SoundNode *func_80012568_13168(void) {
	SoundNode *var_v1;

	if (D_8006AB88 == 0) {
		return NULL;
	}
	var_v1 = D_8006AA80;
	while (var_v1 != NULL) {
		if (var_v1->soundId >= 0x82 && var_v1->soundId < 0x86 && var_v1->slot != -1) {
			return var_v1;
		}
		var_v1 = var_v1->unk34;
	}
	return NULL;
}

SoundNode *func_800125D8_131D8(void) {
	SoundNode *var_v1;

	if (D_8006AB88 == 0) {
		return NULL;
	}
	var_v1 = D_8006AA80;
	while (var_v1 != NULL) {
		if (var_v1->soundId >= 0xA && var_v1->soundId < 0x33) {
			return var_v1;
		}
		var_v1 = var_v1->unk34;
	}
	return NULL;
}

SoundNode *func_80012638_13238(u16 arg0, s32 arg1) {
	SoundNode *var_v1;
	s32 temp;

	if (D_8006AB88 == 0) {
		return NULL;
	}
	var_v1 = D_8006AA80;
	if (var_v1 != NULL) {
		do {
			if (arg0 == var_v1->soundId) {
				temp = arg1 - var_v1->ticks;
				if (temp < 0x30D40) {
					return var_v1;
				}
			}
			var_v1 = var_v1->unk34;
		} while (var_v1 != NULL);
	}
	return NULL;
}

s32 func_800126B0_132B0(void) {
	SoundNode *var_v0;

	if (D_8006AB88 == 0) {
		return 0;
	}
	var_v0 = D_8006AA80;
	while (var_v0 != NULL) {
		if (var_v0->soundId >= 0xFA && var_v0->soundId < 0x109 && var_v0->slot != -1) {
			return 1;
		}
		var_v0 = var_v0->unk34;
	}
	return 0;
}

SoundNode *func_80012720_13320(void) {
	SoundNode *v1;

	if (D_8006AB88 == 0) {
		return NULL;
	}
	v1 = D_8006AA80;
	while (v1 != NULL) {
		if (v1->slot == -1) {
			return v1;
		}
		v1 = v1->unk34;
	}
	return NULL;
}

SoundNode *func_80012778_13378(s32 arg0) {
	SoundNode *v1;

	if (D_8006AB88 == 0) {
		return NULL;
	}
	v1 = D_8006AA80;
	while (v1 != NULL) {
		if (arg0 == v1->sourceObject) {
			return v1;
		}
		v1 = v1->unk34;
	}
	return NULL;
}

SoundNode *func_800127CC_133CC(s32 arg0, s16 arg1) {
	SoundNode *v1;

	if (D_8006AB88 == 0) {
		return NULL;
	}
	v1 = D_8006AA80;
	while (v1 != NULL) {
		if (arg0 == v1->sourceObject && arg1 == v1->soundId) {
			return v1;
		}
		v1 = v1->unk34;
	}
	return NULL;
}

void *func_80012834_13434(void *arg0) {
	void *v1;
	if (D_8006AB88 == 0) {
		return 0;
	}
	v1 = *(void **)((char *)arg0 + 0x30);
	if (*(u16 *)v1 == *(u16 *)arg0) {
		return v1;
	}
}

// US func_8001286C_1346C (src: GUESS, high)
// EU func_8001289C_1349C
void PrintActiveSounds(void) {
	SoundNode *node;

	osSyncPrintf("Sounds playing");
	node = D_8006AA80;
	if (node != NULL) {
		do {
			if (node->slot >= 0) {
				alSndpSetSound(sndPlayer, node->slot);
				osSyncPrintf(" ID%d obj %lx Slot%d State%d Vol %d T %ld Ct %d\n", node->soundId, node->sourceObject, node->slot, alSndpGetState(sndPlayer), (s32) node->volume, node->ticks, (s32) node->count);
			}
			node = node->unk34;
		} while (node != NULL);
		node = D_8006AA80;
	}
	osSyncPrintf("\nSounds pending\n");
	if (node != NULL) {
		do {
			if (node->slot == -1) {
				osSyncPrintf(" Snd ID%d obj %lx Slot%d State%d Vol %d\n", node->soundId, node->sourceObject, node->slot, alSndpGetState(sndPlayer), (s32) node->volume);
			}
			node = node->unk34;
		} while (node != NULL);
	}
	node = D_8006AA80;
	osSyncPrintf("\nSounds to be deleted\n");
	if (node != NULL) {
		do {
			if (node->slot == -2) {
				osSyncPrintf(" Snd ID%d obj %lx Slot%d State%d Vol %d\n", node->soundId, node->sourceObject, node->slot, alSndpGetState(sndPlayer), (s32) node->volume);
			}
			node = node->unk34;
		} while (node != NULL);
	}
	osSyncPrintf("\n");
}

void func_800129FC_135FC(s8 arg0, s8 arg1) {
	s32 devAddr;
	s16 var_a2;

	if (D_8006AB88 != 0) {
		devAddr = D_8006AB44->seqArray[arg0].offset;
		var_a2 = D_8006AB44->seqArray[arg0].len;
		if (var_a2 & 1) {
			var_a2 += 1;
		}
		ReadAudioRomData(devAddr, D_8006AB30[arg1], var_a2);
	}
}

void func_80012A74_13674(void)
{
	s32 i;
	ALSynConfig synConfig;
	ALSndpConfig sndpConfig;
	s16 maxSeqLen;
	u8 *seqRom;
	s32 j;
	BhAudioGlobals synData;
	s16 seqFileSize;

	synData = D_80033B54_34754;
	D_8006AB88 = 1;

	for (i = 0; i < ARRAY_COUNT(D_80165710); i++)
	{
		D_80165710[i] = 0;
	}

	alHeapInit(&D_8006AB98, D_80165710, sizeof(D_80165710));
	D_8006AB4C = D_8006AB48 = alHeapDBAlloc(0, 0, &D_8006AB98, 1, (_audio_bank_controlSegmentRomEnd - _audio_bank_controlSegmentRomStart));
	ReadAudioRomData(_audio_bank_controlSegmentRomStart, D_8006AB48, (_audio_bank_controlSegmentRomEnd - _audio_bank_controlSegmentRomStart));
	alBnkfNew(D_8006AB48, _audio_samplesSegmentRomStart);
	D_8006AB8C = D_8006AB48->bankArray[0];
	D_8006AB90 = D_8006AB48->bankArray[1];
	synConfig.maxVVoices = 0x50;
	synConfig.maxPVoices = 0x18;
	synConfig.maxUpdates = 0x200;
	synConfig.dmaproc = 0;
	synConfig.fxType = 6;
	synConfig.outputRate = osAiSetFrequency(0x7D00);
	synConfig.heap = &D_8006AB98;
	synConfig.params = (s32 *)(&synData);
	func_80000450_1050(&synConfig, 0xA);
	for (i = 0; i < ARRAY_COUNT(D_8006AB50); i++)
	{
		D_8006AB50[i].maxVoices = 0x40;
		D_8006AB50[i].maxEvents = 0x80;
		D_8006AB50[i].maxChannels = 0x10;
		D_8006AB50[i].heap = &D_8006AB98;
		D_8006AB50[i].initOsc = 0;
		D_8006AB50[i].updateOsc = 0;
		D_8006AB50[i].stopOsc = 0;
		D_8006AB50[i].debugFlags = 7;
		D_8006AB18[i] = alHeapDBAlloc(0, 0, &D_8006AB98, 1, 0x7C);
		alCSPNew((ALCSPlayer *)D_8006AB18[i], &D_8006AB50[i]);
		(D_8006AB18[i])->unk2C = 0;
		D_8006AB20[i] = alHeapDBAlloc(0, 0, &D_8006AB98, 1, 0xF8);
	}
	sndpConfig.maxSounds = 0x10;
	sndpConfig.maxEvents = 0x80;
	sndpConfig.heap = &D_8006AB98;
	sndPlayer = (s32)alHeapDBAlloc(0, 0, &D_8006AB98, 1, 0x54);
	alSndpNew((ALSndPlayer *)sndPlayer, &sndpConfig);
	for (i = 0; i < ARRAY_COUNT(D_8006AA88); i++)
	{
		D_8006AA88[i] = alHeapDBAlloc(0, 0, &D_8006AB98, 1, 0x38);
	}
	D_8006AA80 = D_8006AA84 = 0;
	func_80012080_12C80(-1);

	seqRom = _audio_sequencesSegmentRomStart;
	D_8006AB3C = alHeapDBAlloc(0, 0, &D_8006AB98, 1, 4);
	ReadAudioRomData(seqRom, D_8006AB3C, 8);
	{

		seqFileSize = (D_8006AB3C->seqCount * 8) + 4;

		D_8006AB44 = alHeapDBAlloc(0, 0, &D_8006AB98, 1, (D_8006AB3C->seqCount * 8) + 4);
		ReadAudioRomData(seqRom, D_8006AB44, seqFileSize);
		alSeqFileNew((ALSeqFile *)D_8006AB44, seqRom);

		{
			maxSeqLen = 0;

			for (j = 0; j < ((s32)((ALSeqFile *)D_8006AB44)->seqCount); j++)
			{
				if (maxSeqLen < ((ALSeqFile *)D_8006AB44)->seqArray[j].len)
				{
					maxSeqLen = ((ALSeqFile *)D_8006AB44)->seqArray[j].len;
				}
			}
			if (maxSeqLen & 1)
			{
				maxSeqLen++;
			}
			for (j = 0; j < ARRAY_COUNT(D_8006AB30); j++)
			{
				D_8006AB30[j] = (s32)alHeapDBAlloc(0, 0, &D_8006AB98, 1, (s32)maxSeqLen);
			}
		}
	}
	*((s32 *)(&D_8004801C)) = 6;
	D_80048020 = 8;
}

s32 func_80012E88_13A88(s8 arg0) {
	if (D_8006AB88 == 0) {
		return 0;
	}
	return D_8006AB18[arg0]->unk2C;
}

void func_80012EC4_13AC4(s8 arg0, s8 arg1)
{
	s16 var_a1;
	if ((D_8006AB88 != 0) && (func_80012E88_13A88(arg1) == 0))
	{
		if (!arg0)
		{
		}
		func_800129FC_135FC(arg0, arg1);
		alSeqpSetBank((ALSeqPlayer *) D_8006AB18[arg1], D_8006AB90);
		alCSeqNew(D_8006AB20[arg1], (u8 *) D_8006AB30[arg1]);
		alSeqpSetSeq((ALSeqPlayer *) D_8006AB18[arg1], (ALSeq *) D_8006AB20[arg1]);
		if (seqFadeState[arg1] == 0)
		{
			if (currentMusicCategory != MUSIC_CAT_CUTSCENE)
			{
				var_a1 = D_80031D74_32974[arg0] * D_80031D64_32964;
			}
			else
			{
				var_a1 = D_80031D74_32974[arg0] * D_80031D60_32960;
			}
		}
		else if (currentMusicCategory != MUSIC_CAT_CUTSCENE)
		{
			var_a1 = ((((D_80031D3C_3293C[arg1] * D_80031D74_32974[arg0]) + ((D_80031D44_32944[arg1] * (D_80031D74_32974[arg0] * seqFadeFramesLeft[arg1])) / seqFadeFramesTotal[arg1])) * D_80031D64_32964));
		}
		else
		{
			var_a1 = ((D_80031D3C_3293C[arg1] * D_80031D74_32974[arg0]) + ((D_80031D44_32944[arg1] * (D_80031D74_32974[arg0] * seqFadeFramesLeft[arg1])) / seqFadeFramesTotal[arg1])) * D_80031D60_32960;
		}
		D_80031D1C_3291C[arg1] = arg0;
		alSeqpSetVol((ALSeqPlayer *) D_8006AB18[arg1], var_a1);
		alSeqpPlay((ALSeqPlayer *) D_8006AB18[arg1]);
		D_80031CE4_328E4[arg1] = 1;
	}
}

// US func_80013178_13D78 (src: GUESS, high)
// EU func_800131A8_13DA8
void PlayIntroCutsceneSeq(s8 seq) {
	RequestMusic(seq, MUSIC_CAT_INTRO_CUTSCENE);
}

// US func_800131A4_13DA4 (src: GUESS, high)
// EU func_800131D4_13DD4
void PlayIntroMovieCueB(s16 cue) {
	if (D_80031B58_32758 == 1) {
		if (cue == 0) {
			RequestMusic((s8)(cue + SEQ_INTRO_B_00_PAL), MUSIC_CAT_INTRO_CUTSCENE);
		}
		if (cue == 3) {
			RequestMusic(SEQ_INTRO_B_03_PAL, MUSIC_CAT_INTRO_CUTSCENE);
		}
	} else {
		RequestMusic((s8)(cue + SEQ_INTRO_B_00_NTSC), MUSIC_CAT_INTRO_CUTSCENE);
	}
}

// US func_8001322C_13E2C (src: GUESS, high)
// EU func_8001325C_13E5C
void PlayIntroMovieCueA(s16 cue) {
	if (D_80031B58_32758 == 1) {
		if (cue == 0) {
			RequestMusic((s8)(cue + SEQ_INTRO_A_PAL), MUSIC_CAT_INTRO_CUTSCENE);
			RequestMusic(SEQ_INTRO_A_PAL, MUSIC_CAT_INTRO_CUTSCENE);
		}
	} else {
		RequestMusic((s8)(cue + SEQ_INTRO_A_00_NTSC), MUSIC_CAT_INTRO_CUTSCENE);
		if (cue + 0x3B == 0x3B) {
			RequestMusic((s8)(cue + SEQ_INTRO_A_00_NTSC), MUSIC_CAT_INTRO_CUTSCENE);
		}
	}
}

// US func_800132CC_13ECC (src: GUESS, high)
// EU func_800132FC_13EFC
void PlayTitleMusic(void) {
	if (D_80031B58_32758 == 1) {
		RequestMusic(SEQ_TITLE_PAL, MUSIC_CAT_TITLE);
		return;
	}
	RequestMusic(SEQ_TITLE_NTSC, MUSIC_CAT_TITLE);
}

void func_80013314_13F14(void) {
	currentMusicCategory = MUSIC_CAT_NONE;
}

// US func_80013324_13F24 (src: GUESS, high)
// EU func_80013354_13F54
void PlayNextOutsideMusic(void)
{
	s8 arr_val;
	if (D_8006AB88 == 0)
	{
		return;
	}
	if (currentMusicCategory != MUSIC_CAT_OUTSIDE)
	{
		arr_val = D_80033C6C_3486C % 15;
		arr_val = D_80033C5C_3485C[arr_val];
		D_80033C6C_3486C_W = D_80033C6C_3486C + 1;
		RequestMusic(arr_val, MUSIC_CAT_OUTSIDE);
	}
}

// US func_80013398_13F98 (src: GUESS, high)
// EU func_800133C8_13FC8
void PlayNextAlienMusic(void)
{
	s8 arr_val;
	s8 idx;
	u8 newVal;
	if (currentMusicCategory != MUSIC_CAT_ALIEN)
	{
		arr_val = D_80033C80_34880 % 16;
		idx = (s8)arr_val;
		newVal = D_80033C80_34880 + 1;
		arr_val = D_80033C70_34870[idx] + SEQ_ALIEN_01;
		D_80033C80_34880_W = newVal;
		RequestMusic(arr_val, MUSIC_CAT_ALIEN);
	}
}

// US func_80013410_14010 (src: GUESS, high)
// EU func_80013440_14040
void PlayBossAlienMusic(void) {
	if (D_80031B58_32758 == 1) {
		RequestMusic(SEQ_BOSS_ALIEN_PAL, MUSIC_CAT_ALIEN);
		return;
	}
	RequestMusic(SEQ_BOSS_ALIEN_NTSC, MUSIC_CAT_ALIEN);
}

void __dummy(void) {
}

void func_80013460(void) {
}

// US func_80013468_14068 (src: GUESS, high)
// EU func_80013498_14098
void PlayCutsceneMusic(s16 cutscene) {
	if (cutscene == 0) {
		RequestMusic((s8)(currentLevel + SEQ_LANDING_BASE), MUSIC_CAT_CUTSCENE);
		return;
	}
	RequestMusic((s8)(cutscene + SEQ_CUTSCENE_BASE), MUSIC_CAT_CUTSCENE);
}

// US func_800134CC_140CC (src: GUESS, high)
// EU func_800134FC_140FC
void PlayHighScoresMusic(void) {
	if (D_80031B58_32758 == 1) {
		RequestMusic(SEQ_HIGH_SCORES_PAL, MUSIC_CAT_HIGH_SCORES);
		return;
	}
	RequestMusic(SEQ_HIGH_SCORES_NTSC, MUSIC_CAT_HIGH_SCORES);
}

// US func_80013514_14114 (src: GUESS, high)
// EU func_80013544_14144
void PlayIntroTextCrawlMusic(void) {
	if (D_80031B58_32758 == 1) {
		RequestMusic(SEQ_INTRO_CRAWL_PAL, MUSIC_CAT_INTRO_CRAWL);
		return;
	}
	RequestMusic(SEQ_INTRO_CRAWL_NTSC, MUSIC_CAT_INTRO_CRAWL);
}

// US func_8001355C_1415C (src: GUESS, high)
// EU func_8001358C_1418C
void PlayDmaLogoMusic(void) {
	if (D_80031B58_32758 == 1) {
		RequestMusic(SEQ_DMA_LOGO_PAL, MUSIC_CAT_DMA_LOGO);
		return;
	}
	RequestMusic(SEQ_DMA_LOGO_NTSC, MUSIC_CAT_DMA_LOGO);
}

static void func_800135A4_stub(void) {
}

// US func_800135AC_141AC (src: GUESS, high)
// EU func_800135DC_141DC
void PlayMapMusic(void) {
	if (D_80031B58_32758 == 1) {
		RequestMusic(SEQ_MAP_PAL, MUSIC_CAT_MAP);
		return;
	}
	RequestMusic(SEQ_MAP_NTSC, MUSIC_CAT_MAP);
}

// US func_800135F4_141F4 (src: GUESS, high)
// EU func_80013624_14224
void PlayInventoryMusic(void) {
	if (D_80031B58_32758 == 1) {
		RequestMusic(SEQ_INVENTORY_PAL, MUSIC_CAT_INVENTORY);
		return;
	}
	RequestMusic(SEQ_INVENTORY_NTSC, MUSIC_CAT_INVENTORY);
}

// US func_8001363C_1423C (src: GUESS, high)
// EU func_8001366C_1426C
void PlayLevelTransitionMusic(void) {
	if (D_80031B58_32758 == 1) {
		RequestMusic(SEQ_LEVEL_TRANSITION_PAL, MUSIC_CAT_LEVEL_TRANSITION);
		return;
	}
	RequestMusic(SEQ_LEVEL_TRANSITION_NTSC, MUSIC_CAT_LEVEL_TRANSITION);
}

// US func_80013684_14284 (src: GUESS, medium)
// EU func_800136B4_142B4
void PlayGameCompletedMusic(void) {
	if (D_80031B58_32758 == 1) {
		RequestMusic(SEQ_GAME_COMPLETED_PAL, MUSIC_CAT_GAME_COMPLETED);
		return;
	}
	RequestMusic(SEQ_GAME_COMPLETED_NTSC, MUSIC_CAT_GAME_COMPLETED);
}

// US func_800136CC_142CC (src: GUESS, high)
// EU func_800136FC_142FC
void PlayLevelEndMusic(void) {
	RequestMusic(SEQ_LEVEL_END, MUSIC_CAT_LEVEL_END);
}

// US func_800136F0_142F0 (src: GUESS, high)
// EU func_80013720_14320
void ResumeOutsideMusic(void) {
	if (D_8006AB88 != 0) {
		PlayNextOutsideMusic();
	}
}

/* Cycle the house music variation. The index is function-private data. */
// US func_80013720_14320 (src: GUESS, high)
// EU func_80013750_14350
void PlayHouseMusic(void)
{
	static u8 D_80033C88_34888 = 0;
	s8 index;

	if (D_8006AB88 != 0)
	{
		index = D_80033C88_34888 % 4;
		D_80033C88_34888++;
		osSyncPrintf("house offset %d\n", index);
		index = D_80033C84_34884[index] + SEQ_HOUSE_01;
		RequestMusic(index, MUSIC_CAT_HOUSE);
	}
}

/* Keep these definitions after the private index to preserve data order. */
s32 D_80033C8C_3488C = 0;
s16 D_80033C90_34890 = 0;

// US func_800137AC_143AC (src: GUESS, high)
// EU func_800137DC_143DC
void PlayGameOverMusic(void) {
	RequestMusic(SEQ_GAME_OVER, MUSIC_CAT_GAME_OVER);
}

static void func_800137D0_stub(void) {
}

void func_800137D8(void) {
}

void func_800137E0(void) {
}

void n_alSynFreeFX(s32 arg0) {
}

void func_800137F0_143F0(s32 arg0) {
	if (D_8006AB88 != 0) {
		D_8006ABA8 = arg0;
	}
}

// US func_80013810_14410
void OnPauseSelectionChanged(s8 arg0) {
}

/* Advance audio fades and timers, then process queued sounds. */
void func_80013818_14418(void)
{
	static s16 D_80033C94_34894 = -1;
	s16 count;
	s16 slot;
	f32 pitch;
	f32 dx;
	f32 dz;
	f32 dy;

	if (D_8006AB88 == 0)
	{
		return;
	}
	func_80017224_17E24();
	for (slot = 0; slot < 2; slot++)
	{
		if (seqFadeState[slot] != 0)
		{
			func_80016CD8_178D8(slot);
		}
	}

	if (D_80031D4C_3294C != 0)
	{
		StepSoundVolumeFade();
	}
	if (D_80031CD4_328D4 != -1U)
	{
		D_80031CD4_328D4 -= 1;
		if (D_80031CD4_328D4 == -1U)
		{
			PlayNextOutsideMusic();
		}
	}
	if ((D_80052ACA == NORMAL_GAMEPLAY || D_80052ACA == GAME_PHASE_UNKNOWN || D_80052ACA == GAME_PHASE_BOSS) && gameplayMode == GAMEPLAY_MODE_NORMAL)
	{
		if (D_80033C94_34894 > 0)
		{
			D_80033C94_34894--;
		}
		if (D_80033C94_34894 == 0)
		{
			D_80033C94_34894 = -1;
			pitch = D_800323BC_32FBC[GetTerrainSurfaceType(currentPlayerVehicle->positionX, currentPlayerVehicle->positionZ)];
			dx = (f32)currentPlayerVehicle->positionX / 4 - D_80047954;
			dy = (f32)currentPlayerVehicle->positionY / 4 - D_80047958;
			dz = (f32)currentPlayerVehicle->positionZ / 4 - D_8004795C;
			func_80014A3C_1563C((s32)currentPlayerVehicle, 0x97, sqrtf(dx * dx + dy * dy + dz * dz), 0, pitch);
		}
		if (currentLevel == LEVEL_AMERICA && gameplayMode == GAMEPLAY_MODE_NORMAL && D_80052ACA != GAME_PHASE_FRONTEND && currentPlayerVehicle->typeIndex == VEHICLE_AMERICA_MR_LOLLY && (currentControllerStates[0].button & BUTTON_Z))
		{
			func_80014A3C_1563C((s32)currentPlayerVehicle, 0x35, 0.0f, 0, -1.0f);
		}
	}
	if (D_80031CD4_328D4 != -1U)
	{
		D_80031CD4_328D4 -= 1;
		if (D_80031CD4_328D4 == -1U)
		{
			PlayNextOutsideMusic();
		}
	}
	func_80013FC4_14BC4(sndPlayer);
	count = func_80013F64_14B64();
	availableSounds = count;

	if (count > 0)
	{
		SoundNode *node;

		slot = 0;
		if (slot < count)
		{
			do
			{
				node = func_80012720_13320();
				if (node == NULL)
				{
					break;
				}
				if (func_80013B48_14748(node, D_80033C90_34890) != -1U && node->soundId == 0x96)
				{
					D_80033C94_34894 = 1;
				}
			} while (++slot < availableSounds);
		}
	}
}

/* These follow the function-private countdown in the data section. */
s32 D_80033C98_34898 = 0;

Float4 D_80033C9C_3489C = {0.0f, 0.4f, 0.55f, 0.75f};
f32 D_80033CAC_348AC[] = {0.0f, 0.333f, 0.666f, 1.0f};
s32 D_80033CBC_348BC = 0;

s16 func_80013B48_14748(SoundNode *arg0, s16 arg1)
{
	s32 phantom1;
	f32 var_f2;
	s32 phantom2;
	s16 sp22;
	s32 temp_rand;
	sp22 = 0;
	if (D_8006AB88 == 0)
	{
		return 0;
	}
	if (arg0->unk0C >= 0)
	{
		arg0->unk0C = arg0->unk0C - 1;
	}
	{
		s16 id;
		id = alSndpAllocate(sndPlayer, D_8006AB8C->instArray[arg0->soundId]->soundArray[0]);
		if (id >= 0)
		{
			s16 var_a1;
			arg0->slot = id;
			D_8006ABB8[arg0->slot] = 1;
			alSndpSetPriority(sndPlayer, arg0->slot, D_80032228_32E28[arg0->soundId]);
			alSndpSetSound(sndPlayer, arg0->slot);
			var_f2 = arg0->unk24;
			if (arg0->soundId == 0xD3)
			{
				var_f2 += ((f32)func_800038E0_44E0()) / 171000.0f;
			}
			if (arg0->soundId == 0x97)
			{
				temp_rand = func_800038E0_44E0();
				sp22 = temp_rand / ((f32)D_80031D14_32914);
				var_f2 += ((f32)temp_rand) / ((f32)D_80031D10_32910);
				sp22 = temp_rand / ((f32)D_80031D14_32914);
			}
			if (arg0->soundId == 0x96)
			{
				sp22 = (s16)((s32)(((f32)func_800038E0_44E0()) / ((f32)D_80031D18_32918)));
			}
			if (arg0->soundId == 0xEB)
			{
				alSndpSetFXMix(sndPlayer, 0x50);
			}
			if (0.1 < ((f64)var_f2))
			{
				alSndpSetPitch(sndPlayer, var_f2);
			}
			if (D_80031D4C_3294C == 1)
			{
				var_a1 = ((((arg0->volume * D_80031D58_32958) + ((D_80031D5C_3295C * (arg0->volume * D_80031D50_32950)) / D_80031D54_32954)) * D_80031D60_32960));
			}
			else
			{
				var_a1 = (s16)((s32)(((f32)arg0->volume) * D_80031D60_32960));
			}
			if (sp22 < var_a1)
			{
				var_a1 -= sp22;
			}
			alSndpSetVol(sndPlayer, var_a1);
			alSndpSetPan(sndPlayer, arg0->unk22);
			alSndpPlay(sndPlayer);
			arg0->unk8 = 9;
			return arg0->slot;
		}
		return -1;
	}
}

void func_80013E44_14A44(void *arg0) {
	if (D_8006AB88 != 0) {
		((struct Unk80013E44_arg0 *)arg0)->unk8 = 1;
	}
}

// US func_80013E64_14A64 (src: GUESS, high)
// EU func_80013E94_14A94
void StopSeqPlayer(s8 arg0) {
	if (D_8006AB88 != 0) {
		if (arg0 < 0 || arg0 >= 4) {
			func_8001599C_1659C();
			return;
		}
		if (D_8006AB18[arg0]->unk2C == 0) {
			ClearSeqPlayerSlot(arg0);
			return;
		}
		alSeqpStop(D_8006AB18[arg0]);
		pendingSeq[arg0] = -1;
		D_80031CE4_328E4[arg0] = 0;
		D_80031D1C_3291C[arg0] = -1;
		seqFadeState[arg0] = 0;
		seqFadeFramesLeft[arg0] = 0.0f;
		seqFadeFramesTotal[arg0] = 0.0f;
		D_80031D3C_3293C[arg0] = 0.0f;
		D_80031D44_32944[arg0] = 0.0f;
	}
}

s16 func_80013F64_14B64(void) {
	s16 var_v1;
	SoundNode *var_v0;

	var_v1 = 0;
	if (D_8006AB88 == 0) {
		return -1;
	}
	var_v0 = D_8006AA80;
	if (var_v0 != NULL) {
		do {
			if (var_v0->slot == -1) {
				var_v1 += 1;
			}
			var_v0 = var_v0->unk34;
		} while (var_v0 != NULL);
	}
	return var_v1;
}

void func_80013FC4_14BC4(s32 arg0) {
	SoundNode *node;
	s16 unk6;
	s16 neg2;

	if (D_8006AB88 != 0) {
		node = D_8006AA80;
		if (node != NULL) {
			neg2 = -2;
			do {
				unk6 = node->slot;
				if (unk6 < 0) {
					if (neg2 == unk6) {
						func_800123A4_12FA4(node, &D_8006AA80, &D_8006AA84);
					} else {
						if (node->unk0C++ >= 0x10) {
							func_800123A4_12FA4(node, &D_8006AA80, &D_8006AA84);
						}
					}
				} else {
					alSndpSetSound(arg0, unk6);
					if (alSndpGetState(arg0) != 0) {
						if (node->sourceObject != 0) {
							if (node->count >= 0) {
								node->count = node->count - 1;
							}
							if (node->count == 0) {
								StopSound(node->slot);
							}
						}
						if (node->unk8 == 9) {
							func_80013E44_14A44(node);
						}
						D_8006ABB8[node->slot] = 0;
					} else if (D_8006ABB8[node->slot] == 0 && alSndpGetState(arg0) == 0) {
						alSndpDeallocate(arg0, node->slot);
						if (node->unk8 == 9) {
							node->slot = -1;
							node->unk8 = 0;
							node->unk0C = 0;
						} else {
							func_800123A4_12FA4(node, &D_8006AA80, &D_8006AA84);
						}
					}
				}
				node = node->unk34;
			} while (node != NULL);
		}
	}
}

void func_80014180_14D80(s8 arg0)
{
	if (D_8006AB88) {
		arg0 /= 3.0f;
		PlaySound2D(D_80033A88_34688[currentLevel - 1][arg0]);
	}
}

s32 osBbUsbDevGetHandle(void) {
	return -1;
}

void func_80014208_14E08(s32 arg0, s16 arg1, s32 arg2) {
	s32 pad1;
	s32 pad2;
	f32 sp24;

	if (D_8006AB88 != 0) {
		func_80014A3C_1563C((s32) &sp24, 0xC4, 0, 0,
			sp24 = D_80032A78_33678[0xC4] + ((f32) arg1 / 1100.0f));
	}
}

s32 func_80014278_14E78(void)
{
	SoundNode sp50;
	s16 soundId;
	u16 soundIdU;

	if (D_8006AB88 == 0)
	{
		return -1;
	}
	soundId = D_800330B0_33CB0[currentLevel - 1][currentPlayerVehicle->typeIndex].unk2;
	if (soundId == -1)
	{
		return -1;
	}
	soundIdU = (sp50.soundId = soundId);
	sp50.unk2 = D_80032228_32E28[soundIdU];
	sp50.unk24 = D_80032A78_33678[soundIdU];
	sp50.slot = -1;
	sp50.volume = D_80031F04_32B04[soundId];
	sp50.unk0C = 0;
	sp50.unk8 = 0;
	sp50.count = -1;
	sp50.unk22 = 0x40;
	sp50.unk0F = -1;
	return func_800121B4_12DB4(sp50, &D_8006AA80, &D_8006AA84);
}

s32 func_800143C4_14FC4(s16 arg0)
{
	SoundNode sp58;
	s32 sp54;
	s16 soundId;
	u16 soundIdU;

	if (D_8006AB88 == 0)
	{
	return -1;
	}
	if (func_80012638_13238(arg0, D_8006AB18[0]->unk1C) != NULL)
	{
	return -1;
	}
	soundId = arg0;
	soundIdU = (sp58.soundId = soundId);
	sp58.unk2 = D_80032228_32E28[soundIdU];
	sp58.unk24 = D_80032A78_33678[soundIdU];
	sp58.slot = -1;
	sp58.volume = D_80031F04_32B04[soundId];
	sp58.unk0C = 0;
	sp58.unk8 = 0;
	sp58.count = -1;
	sp58.ticks = D_8006AB18[0]->unk1C;
	sp58.unk22 = 0x40;
	sp58.unk0F = -1;
	return func_800121B4_12DB4(sp58, &D_8006AA80, &D_8006AA84);
}

void func_80014508_15108(VehicleInstance *arg0, s16 arg1, s16 arg2)
{
	f32 temp_f14;
	VehicleType *type;
	f32 temp_f12;
	f32 temp_f2;
	type = &vehicleTypes[arg0->typeIndex];
	if (!D_8006AB88)
	{
		return;
	}
	if (arg0->fuel <= 0)
	{
		return;
	}
	if (D_800330B0_33CB0[currentLevel - 1][arg0->typeIndex].soundId == (-1))
	{
		return;
	}
	if (D_800330B0_33CB0[currentLevel - 1][arg0->typeIndex].soundId == 0x27)
	{
		if (arg0->speed < 0x14)
		{
			f32 dist = sqrtf(((((((f32)arg0->positionX) / 4) - D_80047954) * ((((f32)arg0->positionX) / 4) - D_80047954)) + (((((f32)arg0->positionY) / 4) - D_80047958) * ((((f32)arg0->positionY) / 4) - D_80047958))) + (((((f32)arg0->positionZ) / 4) - D_8004795C) * ((((f32)arg0->positionZ) / 4) - D_8004795C)));
			s16 temp_v0 = arg0->speed;
			s32 temp_v1;
			if (temp_v0 >= 0)
			{
				temp_v1 = temp_v0;
			}
			else
			{
				temp_v1 = -temp_v0;
			}
			func_80014A3C_1563C((s32)currentPlayerVehicle, 0x170, ((f32)(temp_v1 * 100)) + dist, 0, -1.0f);
			if (arg0->speed == 0)
			{
				return;
			}
		}
	}
	if (arg1 != 0)
	{
		switch (type->engineMode)
		{
		case 0:
			temp_f14 = D_800330B0_33CB0[currentLevel - 1][arg0->typeIndex].pitchFactor * (((f32)arg2) / ((f32)1));
			temp_f2 = D_800330B0_33CB0[currentLevel - 1][arg0->typeIndex].maxPitch;
			temp_f12 = D_800330B0_33CB0[currentLevel - 1][arg0->typeIndex].minPitch;
			break;

		case 1:
			temp_f14 = D_800330B0_33CB0[currentLevel - 1][arg0->typeIndex].pitchFactor * (((f32)arg2) / 24382.0f);
			temp_f2 = D_800330B0_33CB0[currentLevel - 1][arg0->typeIndex].maxPitch;
			temp_f12 = D_800330B0_33CB0[currentLevel - 1][arg0->typeIndex].minPitch;
			break;

		case 3:
			temp_f2 = D_800330B0_33CB0[currentLevel - 1][arg0->typeIndex].maxPitch;
			temp_f12 = D_800330B0_33CB0[currentLevel - 1][arg0->typeIndex].minPitch;
			temp_f14 = (temp_f2 - D_800330B0_33CB0[currentLevel - 1][arg0->typeIndex].minPitch) * ((f32)arg2 / 9753.0f);
			temp_f14 += temp_f12;
			break;

		case 7:
			temp_f2 = D_800330B0_33CB0[currentLevel - 1][arg0->typeIndex].maxPitch;
			temp_f12 = D_800330B0_33CB0[currentLevel - 1][arg0->typeIndex].minPitch;
			temp_f14 = (temp_f2 - D_800330B0_33CB0[currentLevel - 1][arg0->typeIndex].minPitch) * ((f32)arg2 / 4500.0f);
			temp_f14 += temp_f12;
			break;

		case 5:
			temp_f14 = D_800330B0_33CB0[currentLevel - 1][arg0->typeIndex].pitchFactor * (((f32)arg2) / 25.0f);
			temp_f2 = D_800330B0_33CB0[currentLevel - 1][arg0->typeIndex].maxPitch;
			temp_f12 = D_800330B0_33CB0[currentLevel - 1][arg0->typeIndex].minPitch;
			break;

		default:
			temp_f14 = D_800330B0_33CB0[currentLevel - 1][arg0->typeIndex].pitchFactor * (((f32)arg2) / ((f32)1));
			temp_f2 = D_800330B0_33CB0[currentLevel - 1][arg0->typeIndex].maxPitch;
			temp_f12 = D_800330B0_33CB0[currentLevel - 1][arg0->typeIndex].minPitch;
			break;
		}
	}
	else
	{
		if (((s32)(type->typeFlags << 9)) >= 0)
		{
			if ((type->engineMode == 3) || (type->engineMode == 7))
			{
				temp_f2 = D_800330B0_33CB0[currentLevel - 1][arg0->typeIndex].maxPitch;
				temp_f14 = temp_f2;
			}
			else
			{
				temp_f14 = D_800330B0_33CB0[currentLevel - 1][arg0->typeIndex].pitchFactor * D_8004DCC0;
				temp_f2 = D_800330B0_33CB0[currentLevel - 1][arg0->typeIndex].maxPitch;
			}
			temp_f12 = D_800330B0_33CB0[currentLevel - 1][arg0->typeIndex].minPitch;
		}
		else
		{
			f32 spd = sqrtf((arg0->incrementX * arg0->incrementX) + (arg0->incrementZ * arg0->incrementZ));
			temp_f14 = (f32)(((f64)spd) / 60.0);
			temp_f2 = D_800330B0_33CB0[currentLevel - 1][arg0->typeIndex].maxPitch;
			temp_f12 = D_800330B0_33CB0[currentLevel - 1][arg0->typeIndex].minPitch;
		}
	}
	if (temp_f2 < temp_f14)
	{
		temp_f14 = temp_f2;
	}
	if (temp_f14 < temp_f12)
	{
		temp_f14 = temp_f12;
	}
	if (((f64)temp_f14) < 0.1)
	{
		temp_f14 = 0.1f;
	}
	{
		f32 dist = sqrtf(((((((f32)arg0->positionX) / 4) - D_80047954) * ((((f32)arg0->positionX) / 4) - D_80047954)) + (((((f32)arg0->positionY) / 4) - D_80047958) * ((((f32)arg0->positionY) / 4) - D_80047958))) + (((((f32)arg0->positionZ) / 4) - D_8004795C) * ((((f32)arg0->positionZ) / 4) - D_8004795C)));
		func_80014A3C_1563C((s32)(&vehicleTypes[arg0->typeIndex]), D_800330B0_33CB0[currentLevel - 1][arg0->typeIndex].soundId, dist, 0, temp_f14);
	}
}

void func_80014A3C_1563C(s32 arg0, s16 arg1, f32 arg2, s16 arg3, f32 arg4)
{
	SoundNode *node;
	SoundNode sp6C;
	s16 vol;
	u8 pan;
	u32 pan_u32;
	s16 soundIdx;
	if (((D_8006AB88 != 0) && (arg1 != -1)) && (arg1 != -1))
	{
		if (arg1 == 0x3E7)
		{
			if (gameplayMode != GAMEPLAY_MODE_INSIDE)
			{
				GetTerrainSurfaceType(currentPlayerVehicle->positionX, currentPlayerVehicle->positionZ);
			}
			arg1 = 0x96;
			if (((f64)currentPlayerVehicle->speed) < 26.0)
			{
				D_8006AB8C->instArray[0x96]->soundArray[0]->envelope->decayTime = 0x81A57 - (currentPlayerVehicle->speed * 0x4E20);
			}
		}
		if ((((gameplayMode == GAMEPLAY_MODE_NORMAL) && (currentPlayerVehicle->typeIndex == VEHICLE_AMERICA_MR_LOLLY)) && (currentLevel == LEVEL_AMERICA)) && (arg1 == 0x5E))
		{
			return;
		}
		if (arg1 == 0xB3)
		{
			if ((D_80052ACA == GAME_PHASE_BOSS) || (currentLevel == LEVEL_COMET))
			{
				D_80032430_33030[0xB3] = 6000.0f;
				D_80031F04_32B04[0xB3] = 0x7FFF;
			}
			else
			{
				D_80032430_33030[0xB3] = 3000.0f;
				D_80031F04_32B04[0xB3] = 0x5FFF;
			}
		}
		if ((arg1 == 0xE8) && (((f64)arg4) <= 0.8))
		{
			D_80032310_32F10 = 0x7D;
			D_80031F04_32B04[0xE8] = 0x7FFF;
		}
		else
		{
			D_80031F04_32B04[0xE8] = 0x3FFF;
			D_80032310_32F10 = 0;
		}
		if (arg1 == 0x17F)
		{
			if (currentLevel == LEVEL_COMET)
			{
				D_80032430_33030[0x17F] = 1000.0f;
			}
			else
			{
				D_80032430_33030[0x17F] = 6000.0f;
			}
		}
		if (arg2 < D_80032430_33030[arg1])
		{

			vol = (s32)(D_80031F04_32B04[arg1] * ((D_80032430_33030[arg1] - arg2) / D_80032430_33030[arg1]));
			if (arg3 < -0x4000)
			{
				arg3 = -0x8000 - arg3;
			}
			else if (arg3 >= 0x4001)
			{
				arg3 = 0x8000 - arg3;
			}

			pan = pan_u32 = ((((f32)arg3 + 16384.0) / 16384.0) * 64.0);
			if (arg4 < 0.0)
			{
				if (arg4 == -1.0)
				{
					arg4 = D_80032A78_33678[arg1];
				}
				else if (arg4 < -1.0)
				{
					arg4 = D_80032A78_33678[arg1] + arg4 + 1.0;
				}
			}
			if (arg0 != 0)
			{
				node = func_800127CC_133CC(arg0, arg1);
				if (node != NULL)
				{
					node->unk0F++;
					if (node->slot >= 0)
					{
						alSndpSetSound(sndPlayer, node->slot);
						if (alSndpGetState(sndPlayer) == 1)
						{
							if (((u8)pan_u32) != ((u8)node->unk22))
							{
								if (((u8)pan_u32) > 0)
								{
									if (((u8)pan_u32) < 0x7F)
									{
										if (((s16)(pan - ((u8)node->unk22))) >= 0xB)
										{
											pan = ((u8)node->unk22) + 0xA;
										}
										else if (((s16)(pan - ((u8)node->unk22))) < (-0xA))
										{
											pan = ((u8)node->unk22) - 0xA;
										}
										alSndpSetPan(sndPlayer, pan);
										node->unk22 = pan;
									}
								}
							}
							if (arg4 != node->unk24)
							{
								if ((((f64)0.1) < ((f64)arg4)) && (((f64)arg4) < 2.0))
								{
									alSndpSetPitch(sndPlayer, arg4);
									node->unk24 = arg4;
								}
							}
							if ((vol != node->volume) && (vol > 0))
							{
								if (vol < 0x7FFF)
								{
									if (((s16)(vol - node->volume)) >= 0x101)
									{
										vol = node->volume + 0x100;
									}
									else if (((s16)(vol - node->volume)) < (-0x100))
									{
										vol = node->volume - 0x100;
									}
									node->volume = vol;
									if (D_80031D4C_3294C == 1)
									{
										vol = (s16)((s32)(((((f32)vol) * D_80031D58_32958) + ((D_80031D5C_3295C * (((f32)vol) * D_80031D50_32950)) / D_80031D54_32954)) * D_80031D60_32960));
									}
									else
									{
										vol = (s16)((s32)(((f32)vol) * D_80031D60_32960));
									}
									alSndpSetVol(sndPlayer, vol);
								}
							}
							node->count = 0xF;
							return;
						}
						if (node->unk8 != 1)
						{
							return;
						}
						StopSound(node->slot);
					}
				}
			}
			else
			{
				arg1 = arg1;
			}
			{
				soundIdx = arg1;
				if (func_80012638_13238(soundIdx, D_8006AB18[0]->unk1C) == 0)
				{
					sp6C.soundId = soundIdx;
					sp6C.volume = vol;
					sp6C.unk1C = arg2;
					sp6C.unk2 = D_80032228_32E28[arg1];
					sp6C.unk18 = arg3;
					sp6C.unk22 = (s8)pan_u32;
					sp6C.unk24 = arg4;
					sp6C.sourceObject = arg0;
					sp6C.ticks = D_8006AB18[0]->unk1C;
					sp6C.unk0F = 0;
					sp6C.count = (arg0 != 0) ? (0xF) : (-1);
					sp6C.slot = -1;
					sp6C.unk0C = 0;
					func_800121B4_12DB4(sp6C, &D_8006AA80, &D_8006AA84);
				}
			}
		}
	}
}

void func_80015210_15E10(s16 arg0, s32 arg1, s32 arg2, s32 arg3, u16 arg4)
{
	SoundNode sp50;
	if (D_8006AB88 != 0)
	{
		sp50.unk2 = D_80032228_32E28[arg0 & 0xFFFF];
		sp50.unk24 = D_80032A78_33678[arg0 & 0xFFFF];
		sp50.slot = -1;
		sp50.unk0C = 0;
		sp50.unk8 = 0;
		sp50.volume = D_80031F04_32B04[arg0] * (arg4 / 200.0f);

		sp50.soundId = arg0 & 0xFFFF;
		sp50.volume = sp50.volume < 0x2FFF ? sp50.volume + 0x2FFF : 0x7FFF;
		sp50.count = -1;
		sp50.unk22 = 0x40;
		func_800121B4_12DB4(sp50, &D_8006AA80, &D_8006AA84);
	}
}

void func_80015380_15F80(u8 arg0) {
}

void func_80015388_15F88(s16 arg0) {
	void *sp24;
	sp24 = (void **)&sp24 + arg0;
	func_80014A3C_1563C((s32)sp24, arg0, 0, 0, -1.0f);
}

// Play sound effect
// US func_800153D8_15FD8
void PlaySound2D(s16 arg0)
{
	SoundNode sp60;
	s32 pad1;
	s32 pad2;
	s32 pad3;
	if (D_8006AB88 != 0 && arg0 != -1 && arg0 != -1)
	{
		if (arg0 == 0xC6)
		{
			arg0 = 0xCD;
		}
		sp60.soundId = arg0;
		sp60.unk2 = D_80032228_32E28[arg0];
		sp60.unk24 = D_80032A78_33678[arg0 & 0xFFFF];
		sp60.slot = -1;
		sp60.unk0C = 0;
		sp60.unk8 = 0;
		sp60.volume = D_80031F04_32B04[arg0];
		sp60.unk22 = 0x40;
		sp60.count = -1;
		sp60.sourceObject = 0;
		func_800121B4_12DB4(sp60, &D_8006AA80, &D_8006AA84);
	}
}

// US func_80015500_16100 (src: GUESS, high)
// EU func_80015530_16130
void SetSoundVolume(s16 arg0, s16 arg1) {
	s16 sp1E;

	if ((D_8006AB88 != 0) && (arg0 >= 0) && (D_80031D4C_3294C == 0)) {
		sp1E = (s16) ((f32) arg1 * D_80031D60_32960);
		alSndpSetSound(sndPlayer, arg0);
		if (alSndpGetState(sndPlayer) == 1) {
			alSndpSetVol(sndPlayer, sp1E);
		}
	}
}

// US func_800155B0_161B0 (src: GUESS, high)
// EU func_800155E0_161E0
void SetSoundPitch(s16 arg0, f32 arg1) {
	if ((D_8006AB88 != 0) && (arg0 >= 0)) {
		alSndpSetSound(sndPlayer, arg0);
		alSndpSetPitch(sndPlayer, arg1);
	}
}

// US func_80015600_16200 (src: GUESS, high)
// EU func_80015630_16230
void SetSoundPan(s16 arg0, u8 arg1) {
	if ((D_8006AB88 != 0) && (arg0 >= 0)) {
		alSndpSetSound(sndPlayer, arg0);
		if (alSndpGetState(sndPlayer) == 1) {
			alSndpSetPan(sndPlayer, arg1);
		}
	}
}

void func_80015674_16274(s16 arg0) {
	if ((D_8006AB88 != 0) && (arg0 != -1) && (arg0 < 0x74)) {
		PlaySound2D(D_80033B28_34728[arg0 - 90]);
	}
}

void func_800156C8_162C8(u8 arg0) {
	SoundNode *node;
	SoundNode *node2;

	if ((D_8006AB88 != 0) && ((node = func_800124A8_130A8(arg0)) != NULL)) {
		if (node->slot >= 0) {
			if (node->unk8 == 1) {
				if (D_8006ABB8[node->slot] != 1) {
					alSndpSetSound(sndPlayer, node->slot);
					alSndpStop(sndPlayer);
				}
			} else {
				node2 = func_80012834_13434(node);
				if ((node2 != NULL) && (node2->slot >= 0)) {
					if (node2->unk8 == 1) {
						if (D_8006ABB8[node2->slot] != 1) {
							alSndpSetSound(sndPlayer, node2->slot);
							alSndpStop(sndPlayer);
						}
					} else {
						node2->slot = -2;
					}
				}
			}
		} else {
			node->slot = -2;
		}
	}
}

// US func_800157D4_163D4 (src: GUESS, high)
// EU func_80015804_16404
void StopSound(s16 arg0) {
	SoundNode *node;

	if ((D_8006AB88 != 0) && (arg0 >= 0)) {
		node = func_8001244C_1304C(arg0);
		if (node != NULL) {
			node->unk8 = 0;
			node->sourceObject = 0;
		}
		alSndpSetSound(sndPlayer, arg0);
		if (arg0 == D_80031CAC_328AC) {
			D_80031CAC_328AC = -1;
		}
		alSndpStop(sndPlayer);
	}
}

void func_80015860_16460(s16 arg0) {
	SoundNode *node;

	if (D_8006AB88 != 0 && (node = func_80012508_13108((u16)arg0)) != NULL) {
		if (node->slot != -1) {
			StopSound(node->slot);
			return;
		}
		node->slot = -2;
	}
}

void func_800158C8_164C8(s16 arg0) {
	SoundNode *node;

	if (D_8006AB88 != 0 && arg0 != -1 && (node = func_80012508_13108((u16)arg0)) != NULL) {
		if (node->slot != -1) {
			StopSound(node->slot);
			return;
		}
		node->slot = -2;
	}
}

void func_8001593C_1653C(void *arg0) {
}

void func_80015944_16544(s8 arg0, s16 arg1) {
	if ((D_8006AB88 != 0) && (func_80012E88_13A88(arg0) == 1)) {
		alSeqpSetVol((ALSeqPlayer *)D_8006AB18[arg0], arg1);
	}
}

void func_8001599C_1659C(void)
{
	SoundNode *temp_v0;
	u8 var_s0;
	SoundNode sp70;

	if (D_8006AB88 != 0)
	{
		D_80031CA8_328A8 = 0;
		D_80031CB4_328B4 = 0;
		D_80031CB8_328B8 = 0;
		D_80031CBC_328BC = 0;
		D_80031CD8_328D8 = 0;
		D_80031CDC_328DC = 0;
		D_80031CE0_328E0 = 0;
		D_80031CFC_328FC = 0;
		D_80031CF8_328F8 = 0;
		D_80031D00_32900 = 0;
		D_80031CEC_328EC = 0;
		D_800314C8_320C8 = 0;
		D_80031CF0_328F0 = 0;
		D_80031CAC_328AC = -1;
		D_80031CB0_328B0 = 0;
		currentMusicCategory = MUSIC_CAT_NONE;
		for (var_s0 = 0; var_s0<0x10; var_s0++)
		{
			alSndpSetSound(sndPlayer, var_s0);
			if (alSndpGetState(sndPlayer) != 0)
			{
				temp_v0 = func_8001244C_1304C(var_s0);
				if (temp_v0 == NULL)
				{
					sp70.slot = var_s0;
					func_800121B4_12DB4(sp70, &D_8006AA80, &D_8006AA84);
				}
				else
				{
					temp_v0->unk8 = 0;
				}
				alSndpStop(sndPlayer);
			}
		}

		for (var_s0 = 0;var_s0 < 2; var_s0++)
		{
			D_80031CE4_328E4[var_s0] = 1;
			StopSeqPlayer(var_s0);
			pendingSeq[var_s0] = -1;
			D_80031CD4_328D4 = -1;
		}
	}
}

// US func_80015BCC_167CC (src: GUESS, high)
// EU func_80015BFC_167FC
void OnAlienSpottedMusic(s32 alienType) {
	if ((D_8006AB88 != 0) && (gameplayMode == GAMEPLAY_MODE_NORMAL)) {
		if (currentMusicCategory != MUSIC_CAT_ALIEN) {
			if (D_80052ACA == GAME_PHASE_BOSS) {
				PlayBossAlienMusic();
				return;
			}
			PlayNextAlienMusic();
			return;
		}
		D_80031CD4_328D4 = 0xFA;
	}
}

void func_80015C58_16858(u8 arg0) {
	if (D_8006AB88 != 0) {
		alSeqpSetChlVol((ALSeqPlayer *)D_8006AB18[0], arg0, 0);
	}
}

// US func_80015C94_16894 (src: GUESS, high)
// EU func_80015CC4_168C4
void RequestMusic(s8 seq, s8 category) {
	s8 slot;

	if (D_8006AB88 == 0) {
		return;
	}
	if (category != MUSIC_CAT_LEVEL_END && currentMusicCategory == MUSIC_CAT_LEVEL_END) {
		return;
	}
	switch (category) {
	case MUSIC_CAT_DMA_LOGO:
		D_80031CD4_328D4 = -1;
		if (currentMusicCategory == MUSIC_CAT_DMA_LOGO) {
			return;
		}
		currentMusicCategory = MUSIC_CAT_DMA_LOGO;
		if (FadeOutCurrentMusic() == 1) {
			slot = GetFreeSeqPlayer();
			StartSeqPlayerFade(slot, 60.0f, 0.0f, 20.0f);
			QueueSeqOnPlayer(seq, slot);
		} else {
			QueueSeqOnPlayer(seq, GetFreeSeqPlayer());
		}
		break;
	case MUSIC_CAT_INTRO_CRAWL:
		D_80031CD4_328D4 = -1;
		if (currentMusicCategory == MUSIC_CAT_INTRO_CRAWL) {
			return;
		}
		currentMusicCategory = MUSIC_CAT_INTRO_CRAWL;
		if (FadeOutCurrentMusic() == 1) {
			slot = GetFreeSeqPlayer();
			StartSeqPlayerFade(slot, 60.0f, 0.0f, 20.0f);
			QueueSeqOnPlayer(seq, slot);
		} else {
			QueueSeqOnPlayer(seq, GetFreeSeqPlayer());
		}
		break;
	case MUSIC_CAT_INTRO_CUTSCENE:
		D_80031CD4_328D4 = -1;
		if (currentMusicCategory != MUSIC_CAT_INTRO_CUTSCENE) {
			currentMusicCategory = MUSIC_CAT_INTRO_CUTSCENE;
			if (FadeOutCurrentMusic() == 1) {
				slot = GetFreeSeqPlayer();
				StartSeqPlayerFade(slot, 60.0f, 0.0f, 20.0f);
				QueueSeqOnPlayer(seq, slot);
			} else {
				QueueSeqOnPlayer(seq, GetFreeSeqPlayer());
			}
		} else {
			if (D_80031B58_32758 == 1) {
				if (seq >= 0x3C && seq < 0x3E) {
					func_80016B74_17774(0x3C, 0x3E);
					pendingSeq[GetFreeSeqPlayer()] = seq;
					return;
				}
				func_80016B74_17774(0x3B, 0x3C);
				pendingSeq[GetFreeSeqPlayer()] = seq;
				return;
			}
			if (seq >= 0x46 && seq < 0x4E) {
				func_80016B74_17774(0x46, 0x4E);
				pendingSeq[GetFreeSeqPlayer()] = seq;
				return;
			}
			func_80016B74_17774(0x3B, 0x46);
			pendingSeq[GetFreeSeqPlayer()] = seq;
			return;
		}
		break;
	case MUSIC_CAT_TITLE:
		D_80031CD4_328D4 = -1;
		if (currentMusicCategory == MUSIC_CAT_TITLE) {
			return;
		}
		currentMusicCategory = MUSIC_CAT_TITLE;
		if (FadeOutCurrentMusic() == 1) {
			slot = GetFreeSeqPlayer();
			StartSeqPlayerFade(slot, 60.0f, 0.0f, 20.0f);
			QueueSeqOnPlayer(seq, slot);
		} else {
			QueueSeqOnPlayer(seq, GetFreeSeqPlayer());
		}
		break;
	case MUSIC_CAT_CUTSCENE:
		D_80031CD4_328D4 = -1;
		if (currentMusicCategory == MUSIC_CAT_CUTSCENE) {
			return;
		}
		currentMusicCategory = MUSIC_CAT_CUTSCENE;
		FadeOutCurrentMusic();
		QueueSeqOnPlayer(seq, GetFreeSeqPlayer());
		break;
	case MUSIC_CAT_OUTSIDE:
		if (currentMusicCategory == MUSIC_CAT_OUTSIDE) {
			return;
		}
		currentMusicCategory = MUSIC_CAT_OUTSIDE;
		if (FadeOutCurrentMusic() == 1) {
			slot = GetFreeSeqPlayer();
			StartSeqPlayerFade(slot, 60.0f, 0.0f, 20.0f);
			QueueSeqOnPlayer(seq, slot);
		} else {
			QueueSeqOnPlayer(seq, GetFreeSeqPlayer());
		}
		break;
	case MUSIC_CAT_ALIEN:
		if (currentMusicCategory == MUSIC_CAT_ALIEN) {
			return;
		}
		currentMusicCategory = MUSIC_CAT_ALIEN;
		if (FadeOutCurrentMusic() == 1) {
			slot = GetFreeSeqPlayer();
			StartSeqPlayerFade(slot, 60.0f, 0.0f, 20.0f);
			QueueSeqOnPlayer(seq, slot);
		} else {
			QueueSeqOnPlayer(seq, GetFreeSeqPlayer());
		}
		break;
	case MUSIC_CAT_HOUSE:
		D_80031CD4_328D4 = -1;
		if (currentMusicCategory == MUSIC_CAT_HOUSE) {
			return;
		}
		currentMusicCategory = MUSIC_CAT_HOUSE;
		FadeOutCurrentMusic();
		QueueSeqOnPlayer(seq, GetFreeSeqPlayer());
		break;
	case MUSIC_CAT_MAP:
		D_80031CD4_328D4 = -1;
		if (currentMusicCategory == MUSIC_CAT_MAP) {
			return;
		}
		currentMusicCategory = MUSIC_CAT_MAP;
		if (FadeOutCurrentMusic() == 1) {
			slot = GetFreeSeqPlayer();
			StartSeqPlayerFade(slot, 60.0f, 0.0f, 20.0f);
			QueueSeqOnPlayer(seq, slot);
		} else {
			QueueSeqOnPlayer(seq, GetFreeSeqPlayer());
		}
		break;
	case MUSIC_CAT_INVENTORY:
		D_80031CD4_328D4 = -1;
		if (currentMusicCategory == MUSIC_CAT_INVENTORY) {
			return;
		}
		currentMusicCategory = MUSIC_CAT_INVENTORY;
		if (FadeOutCurrentMusic() == 1) {
			slot = GetFreeSeqPlayer();
			StartSeqPlayerFade(slot, 60.0f, 0.0f, 20.0f);
			QueueSeqOnPlayer(seq, slot);
		} else {
			QueueSeqOnPlayer(seq, GetFreeSeqPlayer());
		}
		break;
	case MUSIC_CAT_LEVEL_TRANSITION:
		D_80031CD4_328D4 = -1;
		if (currentMusicCategory == MUSIC_CAT_LEVEL_TRANSITION) {
			return;
		}
		currentMusicCategory = MUSIC_CAT_LEVEL_TRANSITION;
		if (FadeOutCurrentMusic() == 1) {
			slot = GetFreeSeqPlayer();
			StartSeqPlayerFade(slot, 60.0f, 0.0f, 20.0f);
			QueueSeqOnPlayer(seq, slot);
		} else {
			QueueSeqOnPlayer(seq, GetFreeSeqPlayer());
		}
		break;
	case MUSIC_CAT_HIGH_SCORES:
		D_80031CD4_328D4 = -1;
		if (currentMusicCategory == MUSIC_CAT_HIGH_SCORES) {
			return;
		}
		currentMusicCategory = MUSIC_CAT_HIGH_SCORES;
		FadeOutCurrentMusic();
		QueueSeqOnPlayer(seq, GetFreeSeqPlayer());
		break;
	case MUSIC_CAT_GAME_COMPLETED:
		D_80031CD4_328D4 = -1;
		if (currentMusicCategory == MUSIC_CAT_GAME_COMPLETED) {
			return;
		}
		currentMusicCategory = MUSIC_CAT_GAME_COMPLETED;
		if (FadeOutCurrentMusic() == 1) {
			slot = GetFreeSeqPlayer();
			StartSeqPlayerFade(slot, 60.0f, 0.0f, 20.0f);
			QueueSeqOnPlayer(seq, slot);
		} else {
			QueueSeqOnPlayer(seq, GetFreeSeqPlayer());
		}
		break;
	case MUSIC_CAT_GAME_OVER:
		D_80031CD4_328D4 = -1;
		if (currentMusicCategory == MUSIC_CAT_GAME_OVER) {
			return;
		}
		currentMusicCategory = MUSIC_CAT_GAME_OVER;
		FadeOutCurrentMusic();
		QueueSeqOnPlayer(seq, GetFreeSeqPlayer());
		break;
	case MUSIC_CAT_LEVEL_END:
		D_80031CD4_328D4 = -1;
		if (currentMusicCategory == MUSIC_CAT_LEVEL_END) {
			return;
		}
		currentMusicCategory = MUSIC_CAT_LEVEL_END;
		FadeOutCurrentMusic();
		QueueSeqOnPlayer(seq, GetFreeSeqPlayer());
		break;
	case MUSIC_CAT_UNUSED_7:
	case MUSIC_CAT_UNUSED_14:
		break;
	}
}

// US func_800164C4_170C4 (src: GUESS, high)
// EU func_800164F4_170F4
s32 FadeOutCurrentMusic(void) {
	s32 wasPlaying;
	s8 slot;

	wasPlaying = 0;
	for (slot = 0; slot < 2; slot++) {
		if (D_80031CE4_328E4[slot] == 1) {
			if ((f64)D_80031D44_32944[slot] > 0.0 && seqFadeState[slot] >= 2) {
				return 1;
			}
			StartSeqPlayerFade(slot, 60.0f, 20.0f, 0.0f), wasPlaying = 1;
		}
	}
	return wasPlaying;
}

// Picks an available slot, activating or releasing slots as needed.
// US func_800165EC_171EC (src: EXE, high)
// EU func_8001661C_1721C
s8 GetFreeSeqPlayer(void)
{
	s8 i;
	s16 score;
	s32 age;
	s32 maximumAge;
	s16 minimumScore;
	s8 selectedSlot;
	s8 unavailableCount;

	selectedSlot = -1;
	unavailableCount = 0;
	minimumScore = 0x7FFF;
	if (currentMusicCategory != MUSIC_CAT_INTRO_CUTSCENE)
	{
		for (i = 0; i < 2; i++)
		{
			if ((pendingSeq[i] != (-1)) && (D_80031CE4_328E4[i] == 0))
			{
				ClearSeqPlayerSlot(i);
			}
			if ((D_80031CE4_328E4[i] == 1) && (func_80012E88_13A88(i) == 0))
			{
				StopSeqPlayer(i);
			}
		}
	}
	for (i = 0; i < 2; i++)
	{
		if ((pendingSeq[i] != (-1)) && (currentMusicCategory != MUSIC_CAT_INTRO_CUTSCENE))
		{
			ClearSeqPlayerSlot(i);
			return i;
		}
		if (((func_80012E88_13A88(i) == 0) && (D_80031CE4_328E4[i] == 0)) && (pendingSeq[i] == (-1)))
		{
			ClearSeqPlayerSlot(i);
			return i;
		}
		unavailableCount++;
	}

	if (unavailableCount == 2)
	{
		for (i = 0; i < 2; i++)
		{
			if ((D_80031CE4_328E4[i] == 1) && (func_80012E88_13A88(i) == 0))
			{
				StopSeqPlayer(i);
				return i;
			}
		}

		for (i = 0; i < 2; i++)
		{
			if ((D_80031CE4_328E4[i] == 0) && (func_80012E88_13A88(i) != 0))
			{
				ClearSeqPlayerSlot(i);
				return i;
			}
		}

		for (i = 0; i < 2; i++)
		{
			if ((D_80031CE4_328E4[i] == 1) && (func_80012E88_13A88(i) == 1U))
			{
				if (seqFadeState[i] == 1)
				{
					score = (((D_80031D3C_3293C[i] * (D_80031D74_32974[D_80031D1C_3291C[i]])) + ((D_80031D44_32944[i] * ((D_80031D74_32974[D_80031D1C_3291C[i]]) * seqFadeFramesLeft[i])) / seqFadeFramesTotal[i])) * D_80031D64_32964);
				}
				else
				{
					score = ((D_80031D74_32974[D_80031D1C_3291C[i]]) * D_80031D64_32964);
				}
				if (score < minimumScore)
				{
					minimumScore = score;
					selectedSlot = i;
				}
			}
		}

		if (selectedSlot != (-1))
		{
			StopSeqPlayer(selectedSlot);
			return selectedSlot;
		}
		for (i = 0; i < 2; i++)
		{
			age = 0x7FFFFFFF;
			if (D_8006AB18[0]->unk1C >= D_80031D20_32920[i])
			{
				age = D_8006AB18[0]->unk1C - D_80031D20_32920[i];
			}
			else if (D_8006AB18[0]->unk1C >= 0)
			{
				age = (D_8006AB18[0]->unk1C + age) - D_80031D20_32920[i];
			}
			else
			{
				age = (age - D_80031D20_32920[i]) - D_8006AB18[0]->unk1C;
			}
			while (maximumAge < age)
			{
				maximumAge = age;
				selectedSlot = i;
			}
		}

		if (selectedSlot != (-1))
		{
			StopSeqPlayer(selectedSlot);
			return selectedSlot;
		}
		osSyncPrintf("Error:GetFreeSeqPlayer - Tell Ciaran\n");
	}
	else
	{
		osSyncPrintf("Error: GetFreeSeqPlayer2 - Tell Ciaran\n");
	}
}

// US func_80016ABC_176BC (src: GUESS, medium)
// EU func_80016AEC_176EC
void ClearSeqPlayerSlot(s8 arg0) {
	pendingSeq[arg0] = -1;
	D_80031CE4_328E4[arg0] = 0;
	D_80031D1C_3291C[arg0] = -1;
	seqFadeState[arg0] = 0;
	seqFadeFramesLeft[arg0] = 0.0f;
	seqFadeFramesTotal[arg0] = 0.0f;
	D_80031D3C_3293C[arg0] = 0.0f;
	D_80031D44_32944[arg0] = 0.0f;
}

// US func_80016B38_17738 (src: GUESS, high)
// EU func_80016B68_17768
void QueueSeqOnPlayer(s8 seq, s8 slot) {
	D_80031D20_32920[slot] = D_8006AB18[0]->unk1C;
	pendingSeq[slot] = seq;
}

void func_80016B74_17774(s8 arg0, s8 arg1) {
	s8 i;

	for (i = 0; i < 2; i++) {
		if (D_80031D1C_3291C[i] >= arg0 && D_80031D1C_3291C[i] < arg1) {
			StopSeqPlayer(i);
		}
	}
}

// US func_80016C14_17814 (src: GUESS, high)
// EU func_80016C44_17844
void StartSeqPlayerFade(s8 slot, f32 frames, f32 fromLevel, f32 toLevel) {
	seqFadeFramesLeft[slot] = frames;
	seqFadeFramesTotal[slot] = frames;
	D_80031D3C_3293C[slot] = toLevel / 20.0f;
	D_80031D44_32944[slot] = (fromLevel - toLevel) / 20.0f;
	seqFadeState[slot] = 1;
}

void func_80016C8C_1788C(f32 arg0, f32 arg1, f32 arg2) {
	D_80031D50_32950 = arg0;
	D_80031D54_32954 = arg0;
	D_80031D58_32958 = arg2 / 20.0f;
	D_80031D5C_3295C = (arg1 - arg2) / 20.0f;
	D_80031D4C_3294C = 1;
}

void func_80016CD8_178D8(s8 arg0) {
	f32 temp_f0;

	if (D_80031CE4_328E4[arg0] == 1 && seqFadeState[arg0] == 1) {
		temp_f0 = (f32)D_80031D74_32974[D_80031D1C_3291C[arg0]];
		alSeqpSetVol((ALSeqPlayer *)D_8006AB18[arg0],
			(s16)(s32)((D_80031D3C_3293C[arg0] * temp_f0 + D_80031D44_32944[arg0] * (temp_f0 * seqFadeFramesLeft[arg0]) / seqFadeFramesTotal[arg0]) * D_80031D64_32964));
	}
	seqFadeFramesLeft[arg0] = seqFadeFramesLeft[arg0] - 1.0f;
	if (seqFadeFramesLeft[arg0] == 0.0f) {
		if ((f64)D_80031D44_32944[arg0] > 0.0) {
			StopSeqPlayer(arg0);
			return;
		}
		seqFadeState[arg0] = 0;
	}
}

// US func_80016E54_17A54 (src: GUESS, medium)
// EU func_80016E84_17A84
void StepSoundVolumeFade(void) {
	SoundNode *node;
	f32 temp_f0;
	s16 temp_vol;

	if (D_8006AB88 != 0) {
		node = D_8006AA80;
		if (node != NULL) {
			do {
				if (node->slot >= 0 && D_80031D4C_3294C == 1) {
					temp_f0 = (f32) node->volume;
					temp_vol = (s16)(s32)((temp_f0 * D_80031D58_32958 + D_80031D5C_3295C * (temp_f0 * D_80031D50_32950) / D_80031D54_32954) * D_80031D60_32960);
					alSndpSetSound(sndPlayer, node->slot);
					alSndpSetVol(sndPlayer, temp_vol);
				}
				node = node->unk34;
			} while (node != NULL);
		}
		if (D_80031D50_32950 == 0.0f) {
			D_80031D4C_3294C = 0;
			return;
		}
		D_80031D50_32950 -= 1.0f;
	}
}

// US func_80016FD0_17BD0 (src: GUESS, high)
// EU func_80017000_17C00
void SetSfxVolumeLevel(s16 arg0) {
	SoundNode *node;
	s16 temp_vol;
	Float4 sp38;

	sp38 = D_80033C9C_3489C;

	if (D_8006AB88 == 0) {
		return;
	}

	D_80031D60_32960 = ((f32 *)&sp38)[arg0];
	node = D_8006AA80;
	if (node != NULL) {
		do {
			if (node->slot >= 0 && D_80031D4C_3294C == 0) {
				temp_vol = (s16) ((f32) node->volume * D_80031D60_32960);
				alSndpSetSound(sndPlayer, node->slot);
				alSndpSetVol(sndPlayer, temp_vol);
			}
			node = node->unk34;
		} while (node != NULL);
	}
}

// US func_800170F4_17CF4 (src: GUESS, high)
// EU func_80017124_17D24
void SetMusicVolumeLevel(s16 arg0) {
	s16 var_s0;
	s16 temp_vol;

	D_80031D64_32964 = D_80033CAC_348AC[arg0];
	for (var_s0 = 0; var_s0 < 2; var_s0++) {
		if (D_80031CE4_328E4[var_s0] == 1 && seqFadeState[var_s0] == 0) {
			temp_vol = (s16)(s32)((f32)D_80031D74_32974[D_80031D1C_3291C[var_s0]] * D_80031D64_32964);
			alSeqpSetVol((ALSeqPlayer *)D_8006AB18[var_s0], temp_vol);
		}
	}
}

void func_80017224_17E24(void) {
	s8 i;

	for (i = 0; i < 2; i++) {
		if (pendingSeq[i] != -1 && D_80031CE4_328E4[i] == 0 && func_80012E88_13A88(i) == 0) {
			func_80012EC4_13AC4(pendingSeq[i], i);
			pendingSeq[i] = -1;
		}
	}
}
