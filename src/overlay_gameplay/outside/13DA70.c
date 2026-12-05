#include <ultra64.h>
#include "common.h"
#include "core/linker_symbols.h"
#include "linker/segmented_assets.h"
#include "overlay_gameplay/outside/AAA70.h"
#include "overlay_gameplay/outside/linker_symbols.h"
#include "core/AD60.h"
#include "overlay_gameplay/outside/13DA70.h"
#include "core/53F0.h"
#include "core/12C80.h"
#include "core/1050.h"

u32 D_80140BA0_14FB50[] = {
	0x05059CA0, 0x05058AA0, 0x05058CA0, 0x05058EA0, 0x050590A0,
	0x050592A0, 0x050594A0, 0x050596A0, 0x050598A0, 0x05059AA0,
};

u32 D_80140BC8_14FB78[] = {
	0x05055CA0, 0x05055EA0, 0x050560A0, 0x050562A0, 0x050564A0,
	0x050566A0, 0x050568A0, 0x05056AA0, 0x05056CA0, 0x05056EA0,
	0x050570A0, 0x050572A0, 0x050574A0, 0x050576A0, 0x050578A0,
	0x05057CA0, 0x00000000, 0x05057AA0, 0x05057EA0, 0x050580A0,
	0x050582A0, 0x050584A0, 0x00000000, 0x00000000, 0x050586A0,
	0x050588A0,
};

Lights1 D_80140C30_14FBE0 = {
	{ { { 0x7F, 0x7F, 0x7F }, 0, { 0x7F, 0x7F, 0x7F }, 0 } },
	{ { { { 0xFF, 0xFF, 0xFF }, 0, { 0xFF, 0xFF, 0xFF }, 0, { 40, 100, 20 }, 0 } } }
};

u32 D_80140C48_14FBF8[] = {
	0x0501FE08, 0x0501F6C0, 0x0501EF78, 0x0501E830,
	0x0501E0E8, 0x0501D9A0, 0x0501D258, 0x0501CB10,
};

TextAnimationScale D_80140C68_14FC18 = { { 0x33, 0x33, 0x33 }, 0 };
u8 D_80140C70_14FC20[] = { 0xD7, 0xD7, 0xFF, 0x00 };
u8 D_80140C74_14FC24[] = { 0xFF, 0x00, 0x00, 0x00 };
void func_8012EAC0_13DA70(s32 arg0, u8 *arg1)
{
	int power;
	s16 k;
	s16 numDigits = 0;
	s32 v = arg0;
	s32 digit;
	s16 new_var;
	s16 j;
	if (arg0 > 0)
	{
		do
		{
			v = (s32) ((((f32) v) * 1.0f) / 10.0f);
			numDigits++;
		}
		while (v > 0);
	}
	new_var = numDigits;
	for (j = 0; j < new_var; j++)
	{
		power = 1;
		k = 0;
		if (j > 0)
		{
			do
			{
				k++;
				power *= 0xA;
			}
			while (k < j);
		}
		digit = (s32) (((f32) arg0) / ((f32) power));
		*(((arg1 + new_var) - j) - 1) = (u8) ((digit - (((s32) (((f32) digit) / 10.0f)) * 0xA)) + 0x30);
	}

	arg1[numDigits] = 0;
}

/* Concatenates two strings (arg0 + arg1) into the output buffer arg2 */
// US func_8012EBC0_13DB70 (src: GUESS, high)
// EU func_8012EBF0_13E6D0
void ConcatStrings(u8 *arg0, u8 *arg1, u8 *arg2) {
	s16 i;
	s16 j;

	i = 0;
	if (*arg0 != 0) {
		do {
			arg2[i] = arg0[i], i++;
		} while (arg0[i] != 0);
	}
	j = i;
	i = 0;
	do {
		arg2[j + i] = arg1[i];
	} while (arg1[i++] != 0U);
}

// Load letter textures for end of stage window
s32 func_8012EC3C_13DBEC(u8 ch)
{
	s32 index;
	if (ch == 0x20)
	{
		return 0;
	}
	if (ch == 0xE9)
	{
		gDPLoadTextureBlock_4b(displayListCursor++, K0_TO_PHYS(D_505A0A0), 3, 32, 32, 0, 0 | 0, 0 | 0, 0, 0, 0, 0);
		return 1;
	}
	else if (ch == 0xE8)
	{
		gDPLoadTextureBlock_4b(displayListCursor++, K0_TO_PHYS(D_505A2A0), 3, 32, 32, 0, 0 | 0, 0 | 0, 0, 0, 0, 0);
		return 1;
	}
	else if (ch == 0x26)
	{
		gDPLoadTextureBlock_4b(displayListCursor++, K0_TO_PHYS(D_5059EA0), 3, 32, 32, 0, 0 | 0, 0 | 0, 0, 0, 0, 0);
		return 1;
	}
	else if (ch == 0x3A)
	{
		gDPLoadTextureBlock_4b(displayListCursor++, K0_TO_PHYS(D_505A4A0), 3, 32, 32, 0, 0 | 0, 0 | 0, 0, 0, 0, 0);
		return 1;
	}
	if ((ch >= 0x41) && (ch < 0x5B))
	{
		index = ch - 0x41;
	}
	else
	{
		index = ch - 0x61;
	}
	if ((index >= 0) && (index < 0x1A))
	{
		u32 *texture;
		texture = &D_80140BC8_14FB78[index];
		if ((*texture) != 0)
		{
			gDPLoadTextureBlock_4b(displayListCursor++, K0_TO_PHYS(*texture), 3, 32, 32, 0, 0 | 0, 0 | 0, 0, 0, 0, 0);
			return 1;
		}
		return 0;
	}
	index = ch - 0x30;
	if ((index >= 0) && (index < 0xA))
	{
		u32 *texture;
		texture = &D_80140BA0_14FB50[index];
		if ((*texture) != 0)
		{
			gDPLoadTextureBlock_4b(displayListCursor++, K0_TO_PHYS(*texture), 3, 32, 32, 0, 0 | 0, 0 | 0, 0, 0, 0, 0);
			return 1;
		}
	}
	return 0;
}

u8 D_8015FF80;

// US func_8012F24C_13E1FC (src: GUESS, medium)
// EU func_8012F27C_13ED5C
void CycleRainbowColor(u8 *arg0, s32 arg1)
{
	static s32 D_8015FF84;
	s32 rem;
	rem = D_8015FF84 % 300;
	if (rem < 0x64) {
		arg0[0] = 0xFA - rem;\
		arg0[1] = rem + 0x96;\
		arg0[2] = 0x96;
	} else if (rem < 0xC8) {
		arg0[0] = 0x96;\
		arg0[1] = 0x15E - rem;\
		arg0[3] = rem + 0x32;
	} else {
		arg0[0] = rem - 0x32;\
		arg0[1] = 0x96;\
		arg0[3] = 0x1C2 - rem;
	}
	D_8015FF84 += arg1;
}

// US func_8012F2DC_13E28C (src: GUESS, medium)
// EU func_8012F30C_13EDEC
void PulseColorToWhite(u8 *src, u8 *dst, s32 increment)
{
	static u32 D_80140C78_14FC28 = 0;
	f32 cosVal;
	u8 i;

	cosVal = ((f32)coss((u16)(D_80140C78_14FC28 * 1000)) / 32768.0 >= 0.0)
		? (f32)coss((u16)(D_80140C78_14FC28 * 1000)) / 32768.0
		: -((f32)coss((u16)(D_80140C78_14FC28 * 1000)) / 32768.0);

	for (i = 0; i < 3; i++) {
		dst[i] = src[i] + (u8)(u32)((0xFF - src[i]) * cosVal);
	}

	D_80140C78_14FC28 += increment;
}

// US func_8012F4E0_13E490 (src: EXE, high)
// EU func_8012F510_13EFF0
s32 DrawStretchyWord(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, u8 *arg4, s32 arg5, s32 arg6, u8 arg7)
{
	static s32 D_8015FF88;
	static s32 D_8015FF90[48];
	s32 idx;
	s32 x;
	s32 halfWPad;
	s32 bottom;
	s32 alpha;
	s32 sHalf;
	s32 rowBasePad;
	s32 stackPad1;
	s32 band;
	s32 i;
	s32 textWidth;
	u8 textLen;
	s32 allMatched;
	u8 pulseColor[12];

	allMatched = 1;

	if (arg6 != 0) {

		if ((arg7 & 4) != 0) {
			D_8015FF88 = 100;
		} else {
			D_8015FF88 = 0;
		}

		for (idx = 0; idx < 48; idx++) {
			if ((arg7 & 4) != 0) {
				D_8015FF90[idx] = 100;
			} else {
				D_8015FF90[idx] = 0;
			}
		}
	}

	if (arg5 != 0) {
		for (i = 46; i >= 0; i--) {
			D_8015FF90[i + 1] = D_8015FF90[i];
		}
		D_8015FF90[0] = D_8015FF88;
	}

	if ((arg7 & 0x20) != 0) {
		PulseColorToWhite(arg4, pulseColor, 5);
	}

	textLen = 0;
	textWidth = 0;
	while (arg0[textLen] != 0U) {
		textWidth += arg1 + 2;
		if ((arg0[textLen] == 'i') || (arg0[textLen] == 'I') || (arg0[textLen] == '1')) {
			textWidth -= arg1 >> 1;
		}
		textLen++;
	}

	x = (displayWidth / 2) - (textWidth >> 1);

	i = 0;
	if (textLen > 0) {
		do {
			if (func_8012EC3C_13DBEC(arg0[i]) == 0) {
				x += arg1 + 2;
			} else {
				if ((arg0[i] == 'i') || (arg0[i] == 'I') || (arg0[i] == '1')) {
					x -= arg1 >> 1;
				}

				if (arg1) {}
				if (arg5 != 0) {
					for (band = 7; band >= 0; band--) {
						if (band) {}
						if ((i * 2) + band >= 0x30) {
							osSyncPrintf("*** DrawStretchyWord() needs a bigger stretch array!! (see John G) ***\n");
						} else {

							if ((arg7 & 0x10) != 0) {
								alpha = D_8015FF90[band + (i * 2)];
							} else {
								alpha = D_8015FF90[band];
							}

							if (((arg7 & 4) != 0) && (arg5 != 0) && (alpha == 0x5A) && ((arg7 & 4) != 0) && ((arg7 & 0x10) != 0) && (band == 6)) {
								func_800153D8_15FD8(0xCD);
							}

							if (alpha != ((arg7 & 4) ? 0 : 100)) {
								allMatched = 0;
							}
						}

						textWidth = (arg1 >> 1) - (s32)(((f32)alpha / 100.0f) * (f32)(arg1 >> 1));
						if (textWidth <= 0) {
							sHalf = 1;
						} else {
							sHalf = textWidth;
						}

						if ((((arg7 & 4) != 0) && (alpha == ((arg7 & 4) ? 0 : 100))) || (((arg7 & 4) == 0) && (alpha == ((arg7 & 4) ? 100 : 0)))) {
							gDPSetPrimColor(displayListCursor++, 0, 0, arg4[0], arg4[1], arg4[2], 0xFF);
						} else if (arg7 & 8) {
							gDPSetPrimColor(displayListCursor++, 0, 0, arg4[0], arg4[1], arg4[2], 0xFF);
						} else {
							CycleRainbowColor(pulseColor, 5);
							gDPSetPrimColor(displayListCursor++, 0, 0, pulseColor[0], pulseColor[1], pulseColor[2], (u8)(u32)((((f32) (7 - band)) / 7.0f) * 255.0f));
						}

						if ((arg7 & 8) != 0) {
							if (arg7 & 4) {
								alpha = (arg7 & 4) ? 0 : 100;
							} else {
								alpha = (arg7 & 4) ? 100 : 0;
							}
						}
						bottom = arg3 + arg2;
						gDPPipeSync(displayListCursor++);
						gSPTextureRectangle(
							(textWidth = (((u32)x + (arg1 >> 1)) + sHalf) * 4, displayListCursor++),
							(((u32)x + (arg1 >> 1)) - sHalf) * 4,
							(arg3 - alpha) * 4,
							textWidth,
							(bottom + alpha) * 4,
							G_TX_RENDERTILE,
							0,
							((u32)arg3 - (u32)sHalf) * 0U,
							(s32) ((1.0f / (((f32) (sHalf * 2)) / 32)) * 1024.0f),
							(s32)((1.0f / ((f32)((alpha * 2) + arg2) / 32)) * 1024.0f)
						);
					}
				} else {
					if ((arg7 & 0x20) != 0) {
						gDPSetPrimColor(displayListCursor++, 0, 0, pulseColor[0], pulseColor[1], pulseColor[2], 0xFF);
					} else {
						gDPSetPrimColor(displayListCursor++, 0, 0, arg4[0], arg4[1], arg4[2], 0xFF);
					}

					bottom = arg3 + arg2;
					gDPPipeSync(displayListCursor++);
					gSPTextureRectangle(
						displayListCursor++,
						x * 4,
						arg3 * 4,
						(x + arg1) * 4,
						bottom * 4,
						G_TX_RENDERTILE,
						0,
						0,
						(s32) ((1.0f / (((f32) arg1) / 32)) * 1024.0f),
						(s32) ((1.0f / (((f32) arg2) / 32)) * 1024.0f)
					);
				}

				x += arg1 + 2;
			}
		} while (++i != textLen);
	}

	if (arg5 != 0) {
		if (arg7 & 4) {
			D_8015FF88 = D_8015FF88 - 10 < ((arg7 & 4) ? 0 : 100)
			? ((arg7 & 4) ? 0 : 100) : D_8015FF88 - 10;
		} else {
			D_8015FF88 = D_8015FF88 + 10 > ((arg7 & 4) ? 0 : 100)
			? ((arg7 & 4) ? 0 : 100) : D_8015FF88 + 10;
		}
	}

	return allMatched;
}

// US func_8012FE6C_13EE1C (src: GUESS, medium)
// EU func_8012FE9C_13F97C
void DrawEndOfLevelDimOverlay(s16 arg0) {
	gDPPipeSync(displayListCursor++);
	gDPSetCycleType(displayListCursor++, G_CYC_1CYCLE);
	gSPClearGeometryMode(displayListCursor++, G_ZBUFFER | G_FOG);
	gDPSetRenderMode(displayListCursor++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
	gDPSetTextureLUT(displayListCursor++, G_TT_NONE);
	gDPSetCombineMode(displayListCursor++, G_CC_PRIMITIVE, G_CC_PRIMITIVE);
	gDPSetPrimColor(displayListCursor++, 0, 0, 0, 0, 0, arg0);
	gDPPipeSync(displayListCursor++);
	gDPFillRectangle(displayListCursor++, 0, 0, displayWidth, screenHeight);
}

// Saves current level's score and returns the total score across all levels.
// US func_8012FFB0_13EF60 (src: GUESS, medium)
// EU func_8012FFE0_13FAC0
s32 StoreCurrentLevelScoreAndGetTotalScore(void)
{
	s32 score;
	s32 i;
	
	D_80052A98[currentLevel - 1].score = D_80052B2C->unk30;

	score = 0;
	for (i = 0; i < 6; i++) {
		score += D_80052A98[i].score;
	}
	return score;
}

// End of level state manager
// US func_8013001C_13EFCC (src: GUESS, high)
// EU func_8013004C_13FB2C
void DrawEndOfLevelScreen(void)
{
	static s32 D_80160050;
	static s32 D_80140C7C_14FC2C = 0;
	static u32 D_80140C80_14FC30 = 0;
	s16 rectLeft;           // Left edge of the fade rectangle
	s16 rectRight;          // Right edge of the fade rectangle
	s16 rectTop;            // Top edge of the fade rectangle
	s16 rectBottom;         // Bottom edge of the fade rectangle
	s32 language;           // Language index (0=English, 1=French, 2=German)
	u8* levelName;          // Pointer to the localized stage/level name string
	s32 stackPad0;
	s32 fadeSum;
	s32 fadeCopy;
	u8 levelText[0x24];     // Buffer for assembling stage/level name text

	if (gameplayMode == GAMEPLAY_MODE_END_OF_LEVEL) {
		if (D_80140C80_14FC30 != 0) {
			// Fade-out in progress: once the fade finishes, move to the next state
			if (D_80140C7C_14FC2C > 0) {
				D_80160050 = -0x1000;
			} else {
				D_8013D580_14C530 = 1;
				D_80140C80_14FC30 = 0;
			}
		} else if (D_80140C7C_14FC2C == 0) {
			// Start fade-in and choose which end-of-level screen to show
			if (D_80052ACA == GAME_PHASE_BOSS) {
				D_8015FF80 = 5;
			} else {
				D_8015FF80 = 1;
			}
			D_80140C7C_14FC2C = 0x400;
			D_80160050 = 0x1000;
		}
	}

	// Animate the fade (either fading in or fading out)
	if (D_80140C7C_14FC2C > 0) {

		// Convert the fade phase to a brightness value (0–180) for the screen
		DrawEndOfLevelDimOverlay((s16)(((f32)D_80140C7C_14FC2C / 65535.0f) * 180.0f));

		// Configure RDP for simple 2D rendering (no lighting, culling, or fog)
		gDPPipeSync(displayListCursor++);
		gDPTileSync(displayListCursor++);
		gSPClearGeometryMode(displayListCursor++, G_ZBUFFER | G_CULL_BOTH | G_FOG | G_LIGHTING);
		gDPSetTextureLUT(displayListCursor++, G_TT_NONE);
		gDPSetTexturePersp(displayListCursor++, G_TP_NONE);
		gSPTexture(displayListCursor++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
		gDPSetRenderMode(displayListCursor++, G_RM_TEX_EDGE, G_RM_TEX_EDGE2);

		// Draw a coloured rectangle that shrinks/grows with the fade
		rectLeft   = LerpS16((s16)(displayWidth * 2), 0x70, (u16)D_80140C7C_14FC2C);
		rectTop    = LerpS16(0, (s16)((displayWidth * 4) - 0xE0), (u16)D_80140C7C_14FC2C);
		rectTop = rectLeft + rectTop;
		rectRight  = LerpS16((s16)(screenHeight * 2), 0x60, (u16)D_80140C7C_14FC2C);
		rectBottom = LerpS16(0, (s16)((screenHeight * 4) - 0xC0), (u16)D_80140C7C_14FC2C);
		rectBottom = rectRight + rectBottom;
		gDPSetPrimColor(displayListCursor++, 0, 0, 0x8C, 0x96, 0xF0, 0xAA);
		func_800092B8_9EB8(rectLeft, rectRight, rectTop, rectBottom, 0);

		// Advance the fade phase by the current step direction
		fadeCopy = D_80140C7C_14FC2C + D_80160050;
		fadeSum = fadeCopy;
		if ((fadeSum >= 0x10000) && (D_80160050 > 0)) {
			D_80160050 = 0;
			D_80140C7C_14FC2C = 0xFFFF;
		} else if ((fadeSum <= 0) && (D_80160050 < 0)) {
			D_80160050 = 0;
			D_80140C7C_14FC2C = 0;
		} else {
			D_80140C7C_14FC2C = fadeCopy;
		}
	}

	// If the fade hasn't reached its fully-lit target (0xFFFF), keep drawing
	if (D_80140C7C_14FC2C != 0xFFFF) {
		return;
	}

	// -- Fade complete: draw the end-of-level screen content --
	gDPSetCombineMode(displayListCursor++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
	drawText("%X%Y\n", 0, 0);
	drawText("%W",
		(s16)((displayWidth >> 1) - 0x82),
		(s16)((screenHeight >> 1) - 0x64),
		(s16)((displayWidth >> 1) + 0x82),
		(s16)((screenHeight >> 1) + 0x64));

	// Dispatch based on which end-of-level screen state is active
	switch (D_8015FF80) {
	case 0:
		// Initial state — signal fade-out on the next frame
		D_80140C80_14FC30 = 1;
		break;

	case 1:
		language = D_800313D0_31FD0;
		switch (language) {
		case 0:
		default:
			DrawEndOfLevelDestroyedBonus("processor destroyed");
			break;
		case 2:
			DrawEndOfLevelDestroyedBonus("prozessor zerst\x3Art");
			break;
		case 1:
			DrawEndOfLevelDestroyedBonus("processeur d\xe9truit");
			break;
		}
		return;

	case 2:
		// Show the bonus/score tally screen
		DrawEndOfLevelPeopleBonus();
		return;

	case 3:
		break;

	case 4:
		language = D_800313D0_31FD0;
		switch (language) {
		case 0:
		default:
			levelName = D_800314F0_320F0[currentLevel];
			ConcatStrings(levelName, " stage ", levelText);
			break;
		case 2:
			levelName = D_80031520_32120[currentLevel];
			ConcatStrings(levelName, " level ", levelText);
			break;
		case 1:
			levelName = D_80031508_32108[currentLevel];
			ConcatStrings(levelName, " niveau ", levelText);
			break;
		}

		// Append the stage number digit
		if ((currentLevel == LEVEL_SIBERIA) && (func_8000726C_7E6C((u64)0x14) != 0)) {
			levelText[0x14] = '4';
		} else {
			levelText[0x14] = (u8)(currentShieldWallIndex + '1');
		}
		levelText[0x15] = '\0';
		ConcatStrings(levelText, &levelText[0x14], levelText);
		DrawEndOfLevelTotalScore(levelText);
		return;

	case 5:
		language = D_800313D0_31FD0;
		switch (language) {
		case 0:
		default:
			DrawEndOfLevelDestroyedBonus("boss destroyed");
			break;
		case 2:
			DrawEndOfLevelDestroyedBonus("bo\x26 zerst\x3Art");
			break;
		case 1:
			DrawEndOfLevelDestroyedBonus("boss d\xe9truit");
			break;
		}
		return;

	case 6:
		language = D_800313D0_31FD0;
		switch (language) {
		case 0:
		default:
			levelName = D_800314F0_320F0[currentLevel];
			ConcatStrings(levelName, " complete", levelText);
			break;
		case 2:
			levelName = D_80031520_32120[currentLevel];
			ConcatStrings(levelName, " beendet", levelText);
			break;
		case 1:
			levelName = D_80031508_32108[currentLevel];
			ConcatStrings(levelName, " termin\xe9", levelText);
			break;
		}
		DrawEndOfLevelTotalScore(levelText);
		break;

	default:
		break;
	}
}

u32 D_80140C84_14FC34 = 1;
u32 D_80140C88_14FC38 = 0;
u32 D_80140C8C_14FC3C = 0;
u32 D_80140C90_14FC40 = 0;
u32 D_80140C94_14FC44 = 0;
u32 D_80140C98_14FC48 = 0;
u32 D_80140C9C_14FC4C = 0;
u32 D_80140CA0_14FC50 = 0;
// US func_801306C4_13F674 (src: GUESS, medium)
// EU func_801306F4_1401D4
void DrawEndOfLevelDestroyedBonus(u8 *arg0)
{
	u8 scoreText[0x18];
	u8 pad[8];
	char *new_var;
	u32 temp;
	if (D_80140C84_14FC34)
	{
		D_80140C84_W = 0;
		D_80052B2C->unk30 = D_80052B2C->unk30 + 0x2710;
		D_80140C88_14FC38 = 0;
		D_80140C8C_14FC3C = 0;
		D_80140C90_14FC40 = 0;
		D_80140C94_14FC44 = 0;
		D_80140C98_14FC48 = 0;
		D_80140C9C_14FC4C = 0;
		D_80140CA0_14FC50 = 0;
	}
	func_8012EAC0_13DA70(0x2710, scoreText);
	if (D_80140C88_14FC38 == 0)
	{
		temp = DrawStretchyWord(arg0, 0xA, 0x14, 0x47, D_80140C70_14FC20, D_80140C98_14FC48 == 0, D_80140C8C_14FC3C == 0, 0x14);
		D_80140C98_14FC48 = temp;
		D_80140C8C_14FC3C = 1;
		if (temp != 0)
		{
			switch (D_800313D0_31FD0)
			{
			case 0:

			default:
				D_80140C9C_14FC4C = DrawStretchyWord("score", 0x12, 0x18, 0x82, D_80140C70_14FC20, D_80140C9C_14FC4C == 0, D_80140C90_14FC40 == 0, 0xC);
				break;

			case 2:
				D_80140C9C_14FC4C = DrawStretchyWord("punkte", 0x12, 0x18, 0x82, D_80140C70_14FC20, D_80140C9C_14FC4C == 0, D_80140C90_14FC40 == 0, 0xC);
				break;

			case 1:
				D_80140C9C_14FC4C = DrawStretchyWord("score", 0x12, 0x18, 0x82, D_80140C70_14FC20, D_80140C9C_14FC4C == 0, D_80140C90_14FC40 == 0, 0xC);
				break;
			}

			D_80140C90_14FC40 = 1;
		}
		if (D_80140C9C_14FC4C != 0)
		{
			D_80140CA0_14FC50 = DrawStretchyWord(scoreText, 0x14, 0x1E, 0xA2, D_80140C74_14FC24, D_80140CA0_14FC50 == 0, D_80140C94_14FC44 == 0, 0x34);
			D_80140C94_14FC44 = 1;
		}
	}
	else
	{
		D_80140C98_14FC48 = DrawStretchyWord(arg0, 0xA, 0x14, 0x47, D_80140C70_14FC20, D_80140C98_14FC48 == 0, D_80140C8C_14FC3C == 0, 8);
		D_80140C8C_14FC3C = 1;
		switch (D_800313D0_31FD0)
		{
		case 0:

		default:
			DrawStretchyWord("score", 0x12, 0x18, 0x82, D_80140C70_14FC20, 0, 0, 0);
			break;

		case 2:
			new_var = "punkte";
			DrawStretchyWord(new_var, 0x12, 0x18, 0x82, D_80140C70_14FC20, 0, 0, 0);
			break;

		case 1:
			DrawStretchyWord("score", 0x12, 0x18, 0x82, D_80140C70_14FC20, 0, 0, 0);
			break;
		}

		DrawStretchyWord(scoreText, 0x14, 0x1E, 0xA2, D_80140C74_14FC24, 0, 0, 0x20);
	}
	ClearHeldButtons(0xD000, 0);
	temp = 1;
	if (((currentControllerStates[0].button & (BUTTON_A | BUTTON_B | BUTTON_START)) != 0) && (D_80140C88_14FC38 == 0))
	{
		if (((D_80140C98_14FC48 == 0) || (D_80140C9C_14FC4C == 0)) || (D_80140CA0_14FC50 == 0))
		{
			D_80140CA0_14FC50 = temp;
			D_80140C9C_14FC4C = temp;
			D_80140C98_14FC48 = temp;
			D_80140C94_14FC44 = 0;
			D_80140C90_14FC40 = 0;
			D_80140C8C_14FC3C = 0;
		}
		else
		{
			D_80140C88_14FC38 = temp;
			D_80140C98_14FC48 = 0;
		}
	}
	if ((D_80140C88_14FC38 != 0) && (D_80140C98_14FC48 != 0))
	{
		D_80140C84_14FC34 = temp;
		if (D_8015FF80 == 5)
		{
			D_8015FF80 = 6;
			return;
		}
		if ((D_8004816E == 0) || (D_80048170 == 0))
		{
			D_8015FF80 = 2;
			return;
		}
		D_8015FF80 = 4;
	}
}

// US func_80130BA0_13FB50 (src: GUESS, high)
// EU func_80130BD0_1406B0
void DrawEndOfLevelPeopleBonus(void)
{
	static u32 D_80140CA4_14FC54 = 1;
	static u32 D_80140CA8_14FC58 = 0;
	static u32 D_80140CAC_14FC5C = 0;
	static u32 D_80140CB0_14FC60 = 0;
	static s32 bonusPrefix;
	static u8 D_80160058;
	static s32 D_8016005C;
	extern s32 firstBonusScore;
	/* Referencing firstBonusScore here, between the statics, gives it its BSS slot after D_8016005C. */
	s32 stageScore = firstBonusScore;
	static s32 secondBonusScore;
	static s32 bonusPadding;
	static u8 D_8016006C;
	static u8 bonusAlpha;
	static s32 D_80160070;

	s32 baseScore;
	s32 bonusScore;
	u8 scoreText[8];
	s32 width;
	s32 score;
	Unk80052B2C *player;

	if (D_80140CA4_14FC54 != 0) {
		D_80140CA8_14FC58 = 0;
		D_8016006C = 0;
		D_80160058 = 0;
		D_80140CA4_14FC54 = 0;
		D_80160070 = bonusScore = D_80052B2C->unk30;
		D_80140CAC_14FC5C = 0;
		D_80140CB0_14FC60 = 0;
		bonusAlpha = 0;
		/* Award 5000 points when no humans were killed. */
		score = bonusScore;
		stageScore = bonusScore;
		baseScore = bonusScore;
		if (D_80048170 == 0) {
			D_8016005C = stageScore;
			stageScore = score + 0x1388;
		} else {
			D_8016005C = score;
			bonusScore = stageScore = score;
		}
		/* Award 5000 points when no humans were harvested. */
		score = stageScore + 0x1388;
		if (D_8004816E == 0) {
			firstBonusScore = stageScore;
			secondBonusScore = score;
		} else {
			firstBonusScore = stageScore;
			secondBonusScore = stageScore;
		}
		if (bonusScore) {}
	}

	player = D_80052B2C;
	bonusScore = player->unk30;
	if ((D_80160070 == player->unk30) && (D_8016006C == 0x1E)) {
		D_8016006C = 0;
		bonusAlpha = 0;
		if (D_80160058 + 1 < 4) {
			D_80160058 = D_80160058 + 1;
		} else {
			D_80160058 = 4;
		}
	}

	if (D_80160070 == bonusScore) {
		if (D_8016006C + 1 < 0x1E) {
			D_8016006C = D_8016006C + 1;
		} else {
			D_8016006C = 0x1E;
		}
	} else {
		stageScore = bonusScore + 0x64;
		if (D_80160070 < stageScore) {
			player->unk30 = D_80160070;
		} else {
			player->unk30 = stageScore;
		}
		func_800153D8_15FD8(0xCD);
		D_8016006C = 0;
	}

	drawText("%H%V", 0x400, 0x400);
	drawText("%C%a", 0x7F, 0xC8, 0xDC, 0xFF);

	if (D_80160058 > 0) {
		if (D_80160058 == 1) {
			SetRainbowTextColor();
			stageScore = firstBonusScore;
			D_80160070 = stageScore;
#ifdef NON_MATCHING
			baseScore = bonusAlpha;
#else
			/* A second symbol for bonusAlpha (undefined_syms) keeps IDO from reusing its address. */
			baseScore = D_8016006D;
#endif
			if (baseScore < 0x15) {
				width = baseScore * 12; baseScore = (u8)(baseScore + 1); drawText("%a",
					width + ((bonusAlpha = baseScore) != (u8)baseScore), baseScore);
			} else {
				drawText("%a", 0xFF);
			}
		}
		bonusScore = D_800313D0_31FD0; switch (bonusScore) {
		case 0:
		default:
			drawText("%@No people killed:\n", 2, 2);
			break;
		case 2:
			drawText("%@Keine toten:\n", 2, 2);
			break;
		case 1:
			drawText("%@Pas de mort:\n", 2, 2);
			break;
		}
		if (D_80048170 == 0) {
			drawText("%@%d\n", 0x1D, 2, 0x1388);
		} else {
			drawText("%@%d\n", 0x1D, 2, 0);
		}
	}

	if (D_80160058 >= 2) {
		if (D_80160058 == 2) {
			SetRainbowTextColor();
			D_80160070 = secondBonusScore;
#ifdef NON_MATCHING
			baseScore = bonusAlpha;
#else
			/* A second symbol for bonusAlpha (undefined_syms) keeps IDO from reusing its address. */
			baseScore = D_8016006D;
#endif
			if (baseScore < 0x15) {
				width = baseScore * 12; baseScore = (u8)(baseScore + 1); drawText("%a",
					width + ((bonusAlpha = baseScore) != (u8)baseScore), baseScore);
			} else {
				drawText("%a", 0xFF);
			}
		}
		bonusScore = D_800313D0_31FD0; switch (bonusScore) {
		case 0:
		default:
			drawText("%@No people harvested:\n", 2, 3);
			break;
		case 2:
			drawText("%@Keine gesammelten:\n", 2, 3);
			break;
		case 1:
			drawText("%@Pas de prisonnier:\n", 2, 3);
			break;
		}
		if (D_8004816E == 0) {
			drawText("%@%d\n", 0x1D, 3, 0x1388);
		} else {
			drawText("%@%d\n", 0x1D, 3, 0);
		}
	}

	if (D_80140CA8_14FC58 == 0) {
		D_80140CB0_14FC60 = DrawStretchyWord("bonus", 0xA, 0x14, 0x26, D_80140C70_14FC20,
			D_80140CB0_14FC60 == 0, D_80140CAC_14FC5C == 0, 0x14);
		D_80140CAC_14FC5C = 1;
	} else {
		D_80140CB0_14FC60 = DrawStretchyWord("bonus", 0xA, 0x14, 0x26, D_80140C70_14FC20,
			D_80140CB0_14FC60 == 0, D_80140CAC_14FC5C == 0, 8);
		D_80140CAC_14FC5C = 1;
	}

	func_8012EAC0_13DA70(StoreCurrentLevelScoreAndGetTotalScore(), scoreText);

	bonusScore = D_800313D0_31FD0; switch (bonusScore) {
	case 0:
	default:
		DrawStretchyWord("score", 0x12, 0x18, 0x82, D_80140C70_14FC20, 0, 0, 0);
		break;
	case 2:
		DrawStretchyWord("punkte", 0x12, 0x18, 0x82, D_80140C70_14FC20, 0, 0, 0);
		break;
	case 1:
		DrawStretchyWord("score", 0x12, 0x18, 0x82, D_80140C70_14FC20, 0, 0, 0);
		break;
	}

	DrawStretchyWord(scoreText, 0x14, 0x1E, 0xA2, D_80140C74_14FC24, 0, 0, 0x20);

	if (isButtonNewlyPressed(0, 0xD000) != 0) {
		if ((D_80140CB0_14FC60 == 0) || (D_80160058 < 3)) {
			D_80140CB0_14FC60 = 1;
			D_80140CAC_14FC5C = 0;
			score = secondBonusScore;
			D_80160058 = 3;
			D_80160070 = score;
			D_80052B2C->unk30 = score;
		} else {
			D_80140CA8_14FC58 = 1;
			D_80140CB0_14FC60 = 0;
			D_80160058 = 3;
		}
	}

	if ((D_80140CA8_14FC58 != 0) && (D_80140CB0_14FC60 != 0)) {
		D_80140CA4_14FC54 = 1;
		D_8015FF80 = 4;
	}
}

/* ====================== .bss ====================== */

s32 firstBonusScore;

// US func_80131280_140230 (src: GUESS, high)
// EU func_801312B0_140D90
void DrawEndOfLevelTotalScore(u8 *arg0)
{
	static u32 D_80140CB4_14FC64 = 1;
	static u32 D_80140CB8_14FC68 = 0;
	static u32 D_80140CBC_14FC6C = 0;
	static u32 D_80140CC0_14FC70 = 0;
	static u32 D_80140CC4_14FC74 = 0;
	static u32 D_80140CC8_14FC78 = 0;
	static u32 D_80140CCC_14FC7C = 0;
	static u32 D_80140CD0_14FC80 = 0;
	static u32 D_80140CD4_14FC84 = 0;
	static u32 D_80140CD8_14FC88 = 0;
	static s32 D_80140CDC_14FC8C = 0x82;
	u8 scoreText[0x18];
	s32 temp;

	if (D_80140CB4_14FC64 != 0) {
		D_80140CB4_14FC64 = 0;
		D_80140CB8_14FC68 = 0;
		D_80140CBC_14FC6C = 0;
		D_80140CC0_14FC70 = 0;
		D_80140CC4_14FC74 = 0;
		D_80140CC8_14FC78 = 0;
		D_80140CD4_14FC84 = 0;
		D_80140CD8_14FC88 = 0;
		D_80140CCC_14FC7C = 0;
		D_80140CD0_14FC80 = 0;
		D_80140CDC_14FC8C = 0x82;
	}

	{
		s32 *countdown = &D_80140CDC_14FC8C;
		if ((*countdown >= 0x6F) && (D_80140CC0_14FC70 != 0)) {
			D_80140CDC_14FC8C = *countdown - 2;
		}
	}

	func_8012EAC0_13DA70(StoreCurrentLevelScoreAndGetTotalScore(), scoreText);

	if (D_80140CB8_14FC68 == 0) {
		temp = DrawStretchyWord(arg0, 0xA, 0x14, 0x28, D_80140C70_14FC20, D_80140CC0_14FC70 == 0, D_80140CBC_14FC6C == 0, 0x14);
		D_80140CC0_14FC70 = temp;
		D_80140CBC_14FC6C = 1;
		if (temp != 0) {
			switch (D_800313D0_31FD0) {
			case 0:
			default:
				D_80140CC8_14FC78 = DrawStretchyWord("total", 0x12, 0x18, 0x50, D_80140C70_14FC20, D_80140CC8_14FC78 == 0, D_80140CC4_14FC74 == 0, 0x14);
				break;
			case 2:
				D_80140CC8_14FC78 = DrawStretchyWord("gesamtpunkte", 0xF, 0x18, 0x6E, D_80140C70_14FC20, D_80140CC8_14FC78 == 0, D_80140CC4_14FC74 == 0, 0x14);
				break;
			case 1:
				D_80140CC8_14FC78 = DrawStretchyWord("score", 0x12, 0x18, 0x6E, D_80140C70_14FC20, D_80140CC8_14FC78 == 0, D_80140CC4_14FC74 == 0, 0x14);
				break;
			}

			D_80140CC4_14FC74 = 1;
		}

		switch (D_800313D0_31FD0) {
		case 0:
		default:
			DrawStretchyWord("score", 0x12, 0x18, D_80140CDC_14FC8C, D_80140C70_14FC20, 0, 0, 0);
			break;
		case 1:
			break;
		case 2:
			break;
		}

		D_80140CD4_14FC84 = func_80131858_140808(scoreText, 0x14, 0x1E, 0xA0, D_80140CD4_14FC84 == 0, D_80140CD8_14FC88 == 0);
		D_80140CD8_14FC88 = 1;
	} else {
		u32 *textDone = &D_80140CC0_14FC70;

		if (!*textDone) {
			D_80140CC0_14FC70 = DrawStretchyWord(arg0, 0xA, 0x14, 0x28, D_80140C70_14FC20, *textDone == 0, D_80140CBC_14FC6C == 0, 8);
			D_80140CBC_14FC6C = 1;

			switch (D_800313D0_31FD0) {
			case 0:
			default:
				DrawStretchyWord("total", 0x12, 0x18, 0x50, D_80140C70_14FC20, 1, 0, 8);
				DrawStretchyWord("score", 0x12, 0x18, 0x6E, D_80140C70_14FC20, 1, 0, 8);
				break;
			case 2:
				DrawStretchyWord("gesamtpunkte", 0xF, 0x18, 0x6E, D_80140C70_14FC20, 1, 0, 8);
				break;
			case 1:
				DrawStretchyWord("score", 0x12, 0x18, 0x50, D_80140C70_14FC20, 1, 0, 8);
				DrawStretchyWord("total", 0x12, 0x18, 0x6E, D_80140C70_14FC20, 1, 0, 8);
				break;
			}

			DrawStretchyWord(scoreText, 0x14, 0x1E, 0x91, D_80140C74_14FC24, 1, 0, 0x28);
		}
	}

	if (isButtonNewlyPressed(CONTROLLER_ONE, BUTTON_START | BUTTON_B | BUTTON_A) != 0) {
		if ((D_80140CC0_14FC70 == 0) || (D_80140CC8_14FC78 == 0) || (D_80140CDC_14FC8C >= 0x6F) || (D_80140CD4_14FC84 == 0)) {
			D_80140CC0_14FC70 = 1;
			D_80140CBC_14FC6C = 0;
			D_80140CC8_14FC78 = 1;
			D_80140CC4_14FC74 = 0;
			D_80140CDC_14FC8C = 0x6E;
			D_80140CD4_14FC84 = 1;
		} else {
			D_80140CB8_14FC68 = 1;
			D_80140CBC_14FC6C = 0;
			D_80140CC0_14FC70 = 0;
			D_80140CC4_14FC74 = 0;
			D_80140CC8_14FC78 = 0;
			D_80140CCC_14FC7C = 0;
			D_80140CD0_14FC80 = 0;
		}
	}

	if ((D_80140CB8_14FC68 != 0) && (D_80140CC0_14FC70 != 0)) {
		D_80140CB4_14FC64 = 1;
		D_8015FF80 = 0;
	}
}

s32 func_80131858_140808(u8 *text, s32 charWidth, s32 charHeight, s32 yPos, s32 arg4, s32 arg5)
{
	static s32 D_80140CE0_14FC90 = 0;
	s32 charIndex;
	s32 halfWidth = charWidth >> 1;
	s32 charScreenX;
	s32 renderX;
	s32 glyphX;
	Unk80052B40 pos;
	Unk80052B40 result;
	s32 *screenWidth = &displayWidth;
	s32 glyphThreshold;
	s32 currentSway;
	s32 renderWidth;
	s32 uly;
	s32 lry;
	s16 digitPadding;
	s16 digitOne = 0x31;
	s16 currentChar;
	s16 charCount;
	u8 colorData[3];
	s32 six = 6;

	gDPSetScissor(displayListCursor++, G_SC_NON_INTERLACE, 35, 0, *screenWidth - 0x21, screenHeight);
	charCount = 0;
	renderWidth = 0;
	if (*text != 0)
	{
		currentChar = text[charCount];
		do
		{
			renderWidth = renderWidth + charWidth + 2;
			if (digitOne == currentChar)
			{
				renderWidth -= halfWidth;
			}
			charIndex = 0;
			if (((charIndex + charIndex) * 5) + 0x5A) {}
			if (charIndex * 10) {}
			if (((charIndex + charIndex) * 5) + 0x5A) {}
			charCount += 1;
			currentChar = text[charCount];
		} while (currentChar != 0);
	}

	if (arg5 != 0)
	{
		D_80140CE0_14FC90 = 0;
	}
	if (arg4 == 0)
	{
		D_80140CE0_14FC90 = 0xFFFF;
	}

	{
		charScreenX = (*screenWidth - (D_80140CE0_14FC90 * (u32)six)) + 0x168;
		PulseColorToWhite(D_80140C74_14FC24, colorData, 5);
		if (D_80140CE0_14FC90 >= 0x3D)
		{
			if ((charScreenX >= 0) && (charScreenX <= *screenWidth))
			{
				if (D_80140CE0_14FC90 == 0x46)
				{
					func_800153D8_15FD8(0x185);
				}

				gDPPipeSync(displayListCursor++);
				gDPSetCycleType(displayListCursor++, G_CYC_2CYCLE);
				gSPClearGeometryMode(displayListCursor++, G_CULL_BACK);
				gSPSetGeometryMode(displayListCursor++, G_LIGHTING);
				gSPSetLights1(displayListCursor++, D_80140C30_14FBE0);
				gDPSetRenderMode(displayListCursor++, CVG_DST_CLAMP | ZMODE_OPA | FORCE_BL | G_RM_PASS, CVG_DST_CLAMP | ZMODE_OPA | FORCE_BL | G_RM_NOOP2);
				gDPSetTextureLUT(displayListCursor++, G_TT_NONE);
				gDPSetTextureImage(displayListCursor++, G_IM_FMT_RGBA, G_IM_SIZ_8b, 16, D_5041480);
				gDPSetTile(displayListCursor++, G_IM_FMT_RGBA, G_IM_SIZ_8b, 0, 0x0040, G_TX_LOADTILE, 0,
						   G_TX_NOMIRROR | G_TX_WRAP, 4, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_WRAP, 4, G_TX_NOLOD);
				gDPLoadSync(displayListCursor++);
				gDPLoadBlock(displayListCursor++, G_TX_LOADTILE, 0, 0, 511, 512);
				gDPSetTile(displayListCursor++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 4, 0x0040, 2, 0,
						   G_TX_NOMIRROR | G_TX_WRAP, 4, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_WRAP, 4, G_TX_NOLOD);
				gDPSetTileSize(displayListCursor++, 2, 0, 0, (15 << G_TEXTURE_IMAGE_FRAC), (15 << G_TEXTURE_IMAGE_FRAC));
				gDPSetTextureImage(displayListCursor++, G_IM_FMT_RGBA, G_IM_SIZ_8b, 16, D_5040A80);
				gDPSetTile(displayListCursor++, G_IM_FMT_RGBA, G_IM_SIZ_8b, 0, 0x0000, G_TX_LOADTILE, 0,
						   G_TX_NOMIRROR | G_TX_WRAP, 4, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_WRAP, 4, G_TX_NOLOD);
				gDPLoadSync(displayListCursor++);
				gDPLoadBlock(displayListCursor++, G_TX_LOADTILE, 0, 0, 511, 512);
				gDPSetTile(displayListCursor++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 4, 0x0000, 1, 0,
						   G_TX_NOMIRROR | G_TX_WRAP, 4, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_WRAP, 4, G_TX_NOLOD);
				gDPSetTileSize(displayListCursor++, 1, 0, 0, (15 << G_TEXTURE_IMAGE_FRAC), (15 << G_TEXTURE_IMAGE_FRAC));
				gDPPipeSync(displayListCursor++);

				six = (s16)((D_80140CE0_14FC90 & 0xE) >> 1);
				pos.unk0 = charScreenX;
				pos.unk4 = 0;
				pos.unk2 = yPos + 0x1E;
				result.unk0 = 0;
				result.unk2 = 0;
				result.unk4 = 0;
				func_800039D0_45D0(&pos, &result, &D_80140C68_14FC18.scale, matrixCursor);

				gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
				guRotateRPY(matrixCursor, 0.0f, 90.0f, 180.0f);
				gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_NOPUSH | G_MTX_MUL | G_MTX_MODELVIEW);
				gSPDisplayList(displayListCursor++, D_80140C48_14FBF8[six]); six = 6;
			}
		}
	}

	renderX = ((*screenWidth / 2) - (renderWidth >> 1)) + halfWidth;
	if ((D_80140CE0_14FC90 >= 0x60) && (D_80140CE0_14FC90 < 0xBE))
	{
		if (((D_80140CE0_14FC90 - 0x5F) % (s32)six) == 0)
		{
			func_800153D8_15FD8((s16)((((D_80140CE0_14FC90 - 0x5F) % 12) / (s32)six) + 0xAC));
		}
	}

	for (charIndex = 0; charIndex < charCount; charIndex++)
	{
		glyphThreshold = ((charIndex + charIndex) * 5) + 0x5A;
		charScreenX = (D_80068084_TextRead - ((D_80140CE0_14FC90 - charIndex * 10) * 6)) + 0x21C;
		if (text[charIndex] == 0x31)
		{
			renderX -= halfWidth;
		}

		if ((glyphThreshold < D_80140CE0_14FC90) && (charScreenX >= 0) && (D_80068084_TextRead >= charScreenX))
		{
			currentSway = (s32)((f32)(((f32)sins((((D_80140CE0_14FC90 + charIndex) % 8) * 8192)) / 32768.0) * 32.0) / 2);
			gDPPipeSync(displayListCursor++);
			gSPClearGeometryMode(displayListCursor++, G_CULL_BOTH | G_FOG);
			gSPSetGeometryMode(displayListCursor++, G_LIGHTING);
			gSPDisplayList(displayListCursor++, D_80031230);
			gDPSetTextureLUT(displayListCursor++, G_TT_NONE);
			gSPTexture(displayListCursor++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
			gDPSetRenderMode(displayListCursor++, G_RM_XLU_SURF, G_RM_NOOP2);

			pos.unk0 = charScreenX;
			pos.unk2 = yPos + 0x1E;
			pos.unk4 = 0;
			gSPLightColor(displayListCursor++, LIGHT_1, 0x80E580FF);
			gSPLightColor(displayListCursor++, LIGHT_2, 0x407F40FF);

			result.unk0 = D_800311A0.unk0;
			result.unk2 = D_800311A0.unk2;
			result.unk4 = D_800311A0.unk4;
			D_800311A0.unk2 += currentSway;
			D_800311A0.unk0 -= currentSway / 2;
			D_800311A0.unk4 -= currentSway / 2;
			D_800311A0.unk0 = D_800311A0.unk0 * 2.5;
			D_800311A0.unk2 = D_800311A0.unk2 * -2.5;
			D_800311A0.unk4 = D_800311A0.unk4 * 2.5;
			gDPSetTextureImage(displayListCursor++, G_IM_FMT_IA, G_IM_SIZ_16b, 16, K0_TO_PHYS(&D_503CF60[(((u32)D_80052A8C % 7) << 1) << 8]));

			func_800039D0_45D0(&pos, &result, &D_800311A0, matrixCursor);

			gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
			guRotate(matrixCursor, 90.0f, 0.0f, 1.0f, 0.0f);
			gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_NOPUSH | G_MTX_MUL | G_MTX_MODELVIEW);
			gDPPipeSync(displayListCursor++);
			gSPDisplayList(displayListCursor++, alienTypes[2].unk0);

			D_800311A0.unk0 = result.unk0;
			D_800311A0.unk2 = result.unk2;
			D_800311A0.unk4 = result.unk4;
		}

		if ((glyphThreshold < D_80140CE0_14FC90) && (displayWidth >= charScreenX))
		{
			if (func_8012EC3C_13DBEC(text[charIndex]) != 0)
			{
				glyphX = renderX;

				if (charScreenX < renderX)
				{
					lry = (((yPos - (charHeight >> 1)) + charHeight) * 4) & 0xFFF; \
					uly = ((yPos - (charHeight >> 1)) * 4) & 0xFFF;
					currentSway = 0;
				}
				else
				{
					lry = (((yPos - (charHeight >> 1) - (currentSway >> 1)) + charHeight) * 4) & 0xFFF; \
					uly = ((yPos - (charHeight >> 1) - (currentSway >> 1)) * 4) & 0xFFF;
					if (text[charIndex] == 0x31)
					{
						glyphX = charScreenX - halfWidth;
					}
					else
					{
						glyphX = charScreenX;
					}
				}

				gDPPipeSync(displayListCursor++);
				gSPClearGeometryMode(displayListCursor++, G_LIGHTING);
				gDPSetRenderMode(displayListCursor++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
				gDPSetCombineMode(displayListCursor++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);

				if (glyphX == renderX)
				{
					gDPSetPrimColor(displayListCursor++, 0, 0, colorData[0], colorData[1], colorData[2], 0xFF);
				}
				else
				{
					gDPSetPrimColor(displayListCursor++, 0, 0, D_80140C74_14FC24[0], D_80140C74_14FC24[1], D_80140C74_14FC24[2], 0xFF);
				}

				{
					Gfx *gfx = displayListCursor++;
					gfx->words.w0 = _SHIFTL(G_TEXRECT, 24, 8) | _SHIFTL((halfWidth + glyphX) * 4, 12, 12) | lry;
					gfx->words.w1 = _SHIFTL((glyphX - halfWidth) * 4, 12, 12) | uly;
					gImmp1(displayListCursor++, G_RDPHALF_1, 0);
					gImmp1(displayListCursor++, G_RDPHALF_2,
						_SHIFTL((s32)((1.0f / ((f32)charWidth / 32)) * 1024.0f), 16, 16) |
						_SHIFTL((s32)((1.0f / ((f32)charHeight / 32)) * 1024.0f), 0, 16));
				}
			}
		}

		if ((charCount == charIndex + 1) && (charScreenX <= 0))
		{
			D_80140CE0_14FC90 = 0;
			return 1;
		}
		renderX = (renderX + charWidth) + 2;

	}

	if (D_80140CE0_14FC90 < 0xFFFF)
	{
		D_80140CE0_14FC90 += 1;
	}

	gDPPipeSync(displayListCursor++);
	gDPSetScissor(displayListCursor++, G_SC_NON_INTERLACE, 0, 0, displayWidth, screenHeight);
	return 0;
}
