#include <ultra64.h>
#include "common.h"
#include "core/linker_symbols.h"
#include "linker/rom_assets.h"
#include "overlay_gameplay/outside/linker_symbols.h"
#include "core/17EE0.h"
#include "core/AD60.h"
#include "core/loader.h"
#include "core/53F0.h"
#include "core/12C80.h"
#include "core/1050.h"

/* Localized fallback dialogue buffers. */
u8 D_80033CC0_348C0[6][250] = {
	" ;No new info.",
	"No new info.;Previous message;follows....",
	" ;Rien de neuf.",
	"Rien de neuf.;Ancien message....",
	" ;Keine neuen Infos.",
	"Keine neuen Infos..;Letzte Nachricht folgt....",
};

/* Portrait bounds, followed by the per-level portrait offsets. */
Unk800190D4 D_8003429C_34E9C[] = {
	{22, 22, 26, 36},
	{17, 19, 24, 39},
	{6, 19, 21, 44},
	{15, 13, 23, 32},
	{23, 21, 32, 37},
	{14, 4, 21, 26},
	{6, 14, 13, 34},
	{10, 15, 20, 39},
	{19, 9, 29, 29},
	{15, 8, 24, 32},
	{13, 4, 21, 27},
	{12, 12, 25, 29},
	{8, 18, 16, 40},
	{11, 6, 19, 26},
	{11, 22, 20, 41},
	{13, 8, 21, 34},
	{9, 17, 18, 36},
	{11, 8, 23, 35},
	{16, 22, 24, 42},
	{6, 20, 12, 41},
	{13, 26, 19, 44},
	{4, 16, 10, 34},
	{6, 17, 10, 39},
	{15, 19, 25, 39},
	{0, 0, 0, 0},
	{16, 23, 29, 46},
	{13, 4, 21, 25},
	{12, 4, 19, 26},
	{12, 6, 20, 29},
	{12, 11, 22, 33},
	{23, 11, 33, 30},
	{7, 19, 15, 40},
	{17, 23, 28, 40},
	{10, 6, 16, 30},
	{14, 12, 25, 34},
	{11, 16, 20, 37},
	{12, 7, 21, 27},
	{16, 8, 24, 28},
	{17, 26, 20, 45},
	{15, 16, 26, 35},
	{16, 8, 25, 29},
	{14, 4, 23, 24},
	{9, 10, 25, 31},
	{14, 8, 24, 29},
	{15, 13, 23, 30},
	{14, 14, 24, 34},
	{13, 14, 21, 33},
	{0, 0, 0, 0},
	{12, 8, 19, 28},
	{15, 34, 23, 34},
	{15, 20, 19, 39},
	{11, 14, 21, 48},
	{12, 16, 0, 0},
	{15, 20, 19, 39},
	{12, 12, 25, 29},
};
u8 D_80034454_35054[] = {1, 13, 25, 37, 49};

/* ====================== .bss ====================== */

u8 commsMessages[0x1800]; // english comms strings (US D_8006AC10) (src: EXE, high)
u8 commsSentenceInfo[0x40]; // (US D_8006C410) (src: EXE, high)
u8 commsDialogueOffsets[0x100]; // english comms strings offsets (accessed as u16[] via dialogueOffsets) (US D_8006C450) (src: EXE, high)
u16 *dialogueOffsets; // (US D_8006C550) (src: EXE, high)
u16 *D_8006C554;
s16 talkyIndex; // (US D_8006C558) (src: EXE, high)
u16 D_8006C55A;
u16 talkyFrameCounter;
u16 talkyState;
u16 D_8006C560;
u16 D_8006C562;
u16 D_8006C564;
u16 D_8006C566;
u16 D_8006C568;
u16 D_8006C56A;
u8 D_8006C56C;
s8 wayPointX; // (US D_8006C56D) (src: EXE, high)
s8 wayPointZ; // (US D_8006C56E) (src: EXE, high)
s32 keyNumber; // (US D_8006C570) (src: EXE, high)

s32 D_8003445C_3505C = 0;
u8 *D_80034460_35060 = NULL;
u8 *D_80034464_35064 = NULL;
u8 *D_80034468_35068 = NULL;
u8 *D_8003446C_3506C = NULL;
s32 D_80034470_35070 = 0;
s32 D_80034474_35074 = 0;
s32 D_80034478_35078 = 0;
s32 D_8003447C_3507C = 0;
u16 queuedDialogueId = 0xFFFF;
s32 D_80034484_35084 = 0;
s32 D_80034488_35088 = 0;
s32 gzip_data_0000 = 0;
s32 D_80034490_35090 = 0;
s32 D_80034494_35094 = 0;
s32 D_80034498_35098 = 0;
s32 D_8003449C_3509C = 0;


s16 func_800172E0_17EE0(u8 *arg0)
{
	s32 count = 0;
	u8 *ptr = arg0;

	if (*arg0 != 0xa && *arg0 != 0 && *arg0 != 0x40) {
		do {
			// is 0x3B and not one of the first 4 iterations
			if (*ptr == 0x3B && arg0 != ptr && arg0 + 1 != ptr && arg0 + 2 != ptr && arg0 + 3 != ptr) {
				count++;
			}
			ptr++;
		} while (*ptr != 0xa && *ptr != 0 && *ptr != 0x40);
	}

	if (D_80034494_35094 != 0 && D_8006C566 == 0xFFFF && count == 1) {
		count = 2;
	}

	return count;
}

// US func_80017394_17F94 (src: GUESS, medium)
// EU func_800173C4_17FC4
s16 MeasureDialogueTextWidth(u8 *arg0, s16 arg1)
{
	s32 width;
	u8 *ptr;

	width = 0;
	ptr = arg0;
	while (*ptr != 0xA && *ptr != 0 && *ptr != 0x40 && *ptr != 0x3B && --arg1)
	{
		if (*ptr >= 0x20 && *ptr < 0x80)
		{
			if (*ptr == 0x5E)
			{
				ptr = &ptr[2];
				arg1 -= 2;
			}
			if (width != 0 || *ptr != 0x20 || *ptr != 0x26 || *ptr != 0x25)
			{
				width += D_80031720_32320[*ptr * 2 + 0x261];
			}
		}
		ptr++;
	}
	return width;
}

// US func_80017490_18090 (src: GUESS, high)
// EU func_800174C0_180C0
void DrawDialogueText(u8 *text) {
	u8 wordBuffer[32];
	s32 offset;
	s32 wordLength = 0;
	s16 width;
	s32 line;
	u8 character;
	s32 finished = 0;
	u8 *word;
	s16 x;

	switch (D_800313D0_31FD0) {
	case 1:
	case 2:
	default:
		finished = 0;
		break;
	case 0:
		break;
	}

	D_8006C55A = 0;

	if (D_8003447C_3507C != 0) {
		offset = (u16)D_8006C564;
	} else {
		offset = dialogueOffsets[talkyIndex] + (u16)D_8006C564;
	}

	if (D_8003447C_3507C != 0) {
		width = MeasureDialogueTextWidth(&text[offset], 0);
	} else {
		width = MeasureDialogueTextWidth(&text[offset], (s16)(dialogueOffsets[talkyIndex + 1] - offset));
	}

	character = text[offset];

	if (func_800172E0_17EE0(&text[offset]) == 1) {
		line = 7;
		drawText("%i%@%X%Y", 0, line++, 0, screenHeight * 4 - 0x3DC);
	} else {
		line = 7;
		drawText("%i%@%X%Y", 0, line++, 0, screenHeight * 4 - 0x40C);
	}

	if (D_80034488_35088 != 0 || talkyIndex[D_80034468_35068] == 0xFF || D_8003447C_3507C == 1) {
		x = (-(width / 2) << 2) + 0x1C8;
	} else {
		x = (-(width / 2) << 2) + 0x154;
	}

	drawText("%X", x);
	word = wordBuffer;

	do {
		switch (character) {
		case 0x20:
			D_8006C55A++;
			word[wordLength] = 0;
			wordLength = 0; drawText(" %r%s", word);
			break;

		case 0x3B: {
			s32 nextWidth;
			u8 *nextText;
			D_8006C55A++;
			word[wordLength] = 0;
			nextText = &text[offset + 1]; wordLength = 0; drawText(" %r%s", word);
			drawText("%@", 0, line++);
			if (D_8003447C_3507C != 0) {
				nextWidth = MeasureDialogueTextWidth(nextText, 0);
			} else {
				nextWidth = MeasureDialogueTextWidth(nextText, (s16)(dialogueOffsets[talkyIndex + 1] - offset));
			}
			if (D_80034488_35088 != 0 || talkyIndex[D_80034468_35068] == 0xFF || D_8003447C_3507C == 1) {
				x = (-(nextWidth / 2) << 2) + 0x1C8;
			} else {
				x = (-(nextWidth / 2) << 2) + 0x154;
			}
			drawText("%X", x);
			break;
		}
		case 0x25:
		case 0x26:
			break;
		case 0x24:
		case 0x5E:
			offset++; offset++;
			break;
		case 0:
		case 0x40:
			D_8006C55A++;
			word[wordLength] = 0;
			drawText(" %r%s", word); wordLength = 0; finished = 1;
			if (func_800172E0_17EE0(&text[offset]) == 1) {
				drawText("%i%@%X%Y", 0, line++, 0, screenHeight * 4 - 0x3DC);
			} else {
				drawText("%i%@%X%Y", 0, line++, 0, screenHeight * 4 - 0x40C);
			}
			offset--;
			break;
		default:
			word[wordLength] = character; wordLength++; break;
		}

		offset++;

		character = text[offset];
		if (D_8003447C_3507C == 0) {
			if (offset >= dialogueOffsets[talkyIndex + 1]) {
				D_8006C55A++;
				word[wordLength] = 0;
				drawText(" %r%s", word); wordLength = 0; finished = 1;
				if (func_800172E0_17EE0(&text[offset]) == 1) {
					drawText("%i%@%X%Y", 0, line++, 0, screenHeight * 4 - 0x3DC);
				} else {
					drawText("%i%@%X%Y", 0, line++, 0, screenHeight * 4 - 0x40C);
				}
			}
		}

	} while (finished == 0);

	if (character == 0x40) {
		D_8006C566 = offset - dialogueOffsets[talkyIndex] + 1;
	} else {
		D_8006C566 = 0xFFFF;
	}
}

void func_80017AAC_186AC(void) {
	talkyFrameCounter = 0;
	talkyIndex = -1;
	talkyState = 0xFFFF;
	D_8006C568 = 0;
	D_8006C56A = 0;
}

void func_80017AE0_186E0(void) {
	D_80034478_35078 = 0;
	queuedDialogueId = 0xFFFF;
	D_8003447C_3507C = 0;
	D_80034484_35084 = 0;
}

// US func_80017B08_18708 (src: GUESS, high)
// EU func_80017B38_18738
void SetTalkyIndex(s32 arg0) {
	talkyFrameCounter = 0;
	talkyIndex = arg0;
	osSyncPrintf("--------talkyIndex=%d\n", talkyIndex);
	talkyState = 1;
	D_8006C564 = 0;
	D_8006C566 = 0;
	D_8006C568 = 0;
	D_8006C56A = 0;
	SetTextFadeSkipped(0);
}

u16 func_80017B78_18778(void) {
	if (D_80052AD0 != 0) {
		if ((talkyState != 0xFFFF) && ((gameplayMode == GAMEPLAY_MODE_NORMAL) || (gameplayMode == GAMEPLAY_MODE_DIALOGUE) || (gameplayMode == GAMEPLAY_MODE_LEVEL_MAP) || (gameplayMode == GAMEPLAY_MODE_DIALOGUE) || (gameplayMode == GAMEPLAY_MODE_INSIDE) || (gameplayMode == GAMEPLAY_MODE_LEVEL_ENDING))) {
			return talkyState;
		}
		return 0xFFFF;
	}
	return 0xFFFF;
}

// US func_80017BF8_187F8 (src: GUESS, high)
// EU func_80017C28_18828
void LoadDialoguePortrait(short arg0)
{
	s32 offset = (arg0 * 0x1600) & 0xFFFF;
	func_800101F0_10DF0(&D_80265A80, (((s32)dialoguePortraitsSegAddr & 0xFFFFFF) + offset) + _animation_dataSegmentRomStart, 0x1400);
	func_800101F0_10DF0(&D_80266E80, (((s32)&dialoguePortraitsSegAddr[0x1400] & 0xFFFFFF) + offset) + _animation_dataSegmentRomStart, 0x200);
}

// US func_80017CA4_188A4 (src: GUESS, high)
// EU func_80017CD4_188D4
s16 UpdateDialogue(void) {
	static s32 arrowPhase = 0;
	static u16 mouthShape;
	static u16 animationTick;
	static u32 randomSeed;
	s32 portraitForArrow;
	s16 arrowX;
	s16 arrowY;
	u32 value;
	s32 pad;
	u8 portrait;
	s16 phase;

	phase = talkyFrameCounter / 40;
	if (phase) {}
	phase = talkyFrameCounter / 65;
	if (phase) {}
	phase = talkyFrameCounter / 100;
	if (phase) {}

	if (talkyIndex == -1) {
		return -1;
	}

	gDPSetRenderMode(displayListCursor++, G_RM_OPA_SURF, G_RM_OPA_SURF2);
	gDPSetCombineMode(displayListCursor++, G_CC_DECALRGBA, G_CC_DECALRGBA);
	gDPSetTextureLUT(displayListCursor++, G_TT_RGBA16);
	gDPSetTexturePersp(displayListCursor++, G_TP_NONE);

	if (D_8003447C_3507C != 0) {
		portrait = 0xFF;
	} else if (D_80034488_35088 != 0) {
		portrait = 0xFF;
	} else {
		portrait = D_80034468_35068[talkyIndex];
	}
	portraitForArrow = portrait;

	if (portrait != 0xFF) {
		DrawDialoguePortrait(displayWidth - 0x5B, screenHeight - 0x60, portrait, D_8006C568, D_8006C56A);
	}

	if (talkyFrameCounter == 0) {
		D_80053C8C = D_80052AD8;
		animationTick = 0;
	}

	if (D_8006C564 == 0xFFFF) {
		talkyIndex = -1;
		talkyState = 0xFFFF;
		if (D_80034488_35088 != 0) {
			D_80034488_35088 = 0;
			func_8001A024_1AC24();
		}
		if (D_8003447C_3507C != 0) {
			D_8003447C_3507C = 0;
			if (D_8004771C == -1) {
				osSyncPrintf("Playing dialogue for testing\n");
				PlayDialogue(D_8004771A);
				queuedDialogueId = 0xFFFF;
			} else if (queuedDialogueId != 0xFFFF) {
				PlayDialogue(queuedDialogueId);
			} else {
				func_8001A024_1AC24();
				D_80034484_35084 = 0;
			}
		} else if (D_80034484_35084 != 0) {
			func_8001A024_1AC24();
			D_80034484_35084 = 0;
		}
	} else if (D_8003447C_3507C != 0) {
		if (queuedDialogueId == 0xFFFF) {
			switch (D_800313D0_31FD0) {
			default:
			case 0:
				DrawDialogueText(D_80033CC0_348C0[0]);
				break;
			case 2:
				DrawDialogueText(D_80033CC0_348C0[4]);
				break;
			case 1:
				DrawDialogueText(D_80033CC0_348C0[2]);
				break;
			}
		} else {
			switch (D_800313D0_31FD0) {
			default:
			case 0:
				DrawDialogueText(D_80033CC0_348C0[1]);
				break;
			case 2:
				DrawDialogueText(D_80033CC0_348C0[5]);
				break;
			case 1:
				DrawDialogueText(D_80033CC0_348C0[3]);
				break;
			}
		}
	} else {
		DrawDialogueText(D_80034460_35060);
	}

	if (talkyState == 1) {
		if ((D_80034494_35094 != 0) && ((func_8000C670_D270(D_8006C55A) != 0) || (IsTextFadeSkipped() != 0)) && (D_8006C566 == 0xFFFF)) {
			if (D_80034498_35098 != 0) {
				if (D_80034490_35090 != 0) {
					if ((currentLevel == LEVEL_AMERICA) && (keyNumber == 2)) {
						func_800072CC_7ECC(0x3F);
					} else {
						func_800072CC_7ECC(keyNumber);
					}
				} else if ((currentLevel == LEVEL_AMERICA) && (keyNumber == 2)) {
					func_800073B8_7FB8(0x3F);
				} else {
					func_800073B8_7FB8(keyNumber);
				}
				D_80034494_35094 = 0;
				SetTextFadeSkipped(0);
				D_8006C564 = D_8006C566;
				D_80053C8C = D_80052AD8;
				animationTick = 0;
			} else {
				DrawYesNoPrompt();
			}
		} else if ((isButtonNewlyPressed(0, 0xC000) != 0) && (D_8003449C_3509C == 0x18)) {
			if ((func_8000C670_D270(D_8006C55A) != 0) || (IsTextFadeSkipped() != 0)) {
				SetTextFadeSkipped(0);
				D_8006C564 = D_8006C566;
				D_80053C8C = D_80052AD8;
				animationTick = 0;
			} else {
				SetTextFadeSkipped(1);
			}
		}
		if ((D_80034484_35084 != 0) && (isButtonNewlyPressed(0, 0x20) != 0) && (D_8003449C_3509C == 0x18)) {
			D_80034484_35084 = 0;
			D_8003447C_3507C = 0;
			talkyIndex = -1;
			talkyState = 0xFFFF;
			func_8001A024_1AC24();
		}
	} else if ((talkyFrameCounter % 150) == 0x81) {
		D_8006C564 = D_8006C566;
		D_80053C8C = D_80052AD8;
		animationTick = 0;
	}

	value = (D_8006C55A * 3) + 0xF;
	D_8006C568 = 0;
	D_8006C56A = 0;
	if ((value % 10U) != 0) {
		value = ((value / 10U) * 0xA) + 0xA;
	}
	if (IsTextFadeSkipped() != 0) {
		animationTick = value;
	}
	if (animationTick < value) {
		if (animationTick % 10 < 5) {
			if (animationTick % 10 == 0) {
				value = randomSeed * 0x41C64E6D + 0x3039;
				mouthShape = ((value >> 16) & 0xFFFF) % 10U; randomSeed = value;
			}
			if (mouthShape < 5) {
				D_8006C56A = 1;
			} else {
				D_8006C56A = 2;
			}
		}
		animationTick++;
	} else if ((talkyFrameCounter % 90 >= 0x15) && (talkyFrameCounter % 90 < 0x19)) {
		D_8006C568 = 1;
	}

	func_8000B044_BC44();

	if ((D_8006C566 != 0xFFFF) && ((func_8000C670_D270(D_8006C55A) != 0) || (IsTextFadeSkipped() != 0))) {
		gSPClearGeometryMode(displayListCursor++, G_ZBUFFER | G_CULL_BOTH | G_LIGHTING);
		gDPPipeSync(displayListCursor++);
		gDPSetRenderMode(displayListCursor++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
		gDPSetTextureFilter(displayListCursor++, G_TF_BILERP);
		gDPSetTexturePersp(displayListCursor++, G_TP_NONE);
		gDPSetPrimColor(displayListCursor++, 0, 0, D_80053BF8, D_80053BFA, D_80053BFC, (u32)(128.0 - (((f32)coss(arrowPhase) / 32768.0) * 128.0)));
		gSPTexture(displayListCursor++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
		gDPSetCombineMode(displayListCursor++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
		gDPSetTextureLUT(displayListCursor++, G_TT_IA16);
		gDPLoadTLUT_pal16(displayListCursor++, 0, D_801FEA10);
		gDPTileSync(displayListCursor++);
		gDPPipeSync(displayListCursor++);
		gDPLoadTextureBlock_4b(displayListCursor++, D_801FE810, G_IM_FMT_CI, 16, 16, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
		if (portraitForArrow == 0xFF) {
			arrowX = (displayWidth - 0x2D) << 2;
		} else {
			arrowX = (displayWidth - 0x6F) << 2;
		}
		arrowY = (screenHeight - 0x2A) << 2;
		gSPTextureRectangle(displayListCursor++, arrowX, arrowY, arrowX + 0x40, arrowY + 0x40, G_TX_RENDERTILE, 0x0200, 0, -1024, 1024);
		gDPPipeSync(displayListCursor++);
		gDPSetTextureLUT(displayListCursor++, G_TT_NONE);
		gSPTexture(displayListCursor++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_OFF);
		gDPSetRenderMode(displayListCursor++, G_RM_AA_OPA_SURF, G_RM_AA_OPA_SURF2);
		gDPSetCombineMode(displayListCursor++, G_CC_SHADE, G_CC_SHADE);
		gDPPipeSync(displayListCursor++);
	} else {
		arrowPhase = 0;
	}

	talkyFrameCounter += 1;
	arrowPhase += 0xFA0;
	return talkyState;
}

s32 D_800344A4_350A4 = 0;

s32 func_80018A58_19658(void) {
	if ((D_8003449C_3509C == 0) && (func_80017B78_18778() != 1)) {
		return 0;
	}
	return 1;
}

s32 func_80018AA0_196A0(void) {
	if (D_8003449C_3509C == 0x18) {
		return 1;
	}
	return 0;
}

// US func_80018AC8_196C8 (src: GUESS, medium)
// EU func_80018AF8_196F8
s32 IsDialogueBoxVisible(void) {
	if (D_8003449C_3509C != 0) {
		return 1;
	}
	return 0;
}

s32 func_80018AEC_196EC(s32 arg0, s32 arg1, s32 arg2) {
	s32 result;
	s32 value;
	s32 clampedValue;
	s32 *counter;

	result = 0;
	if (func_80017B78_18778() == 1) {
		counter = &D_800344A4_350A4;
		value = *counter;
		clampedValue = (value + 1 >= 0xB) ? 0xA : value + 1;
		if ((D_8006C6C6 > 0) && (D_8004802C == 0)) {
			clampedValue = 0;
		}
		*counter = clampedValue;
		if (clampedValue >= 0xA) {
			value = D_8003449C_3509C;
			if ((value == 0) && (gameplayMode != GAMEPLAY_MODE_LEVEL_MAP)) {
				D_8006C560 = gameplayMode;
				gameplayMode = GAMEPLAY_MODE_DIALOGUE;
				if ((D_80034484_35084 != 0) && (D_8003447C_3507C == 0) && (D_80034488_35088 == 0)) {
					func_800153D8_15FD8(0x156);
				}
			}
			result = 1;
			D_8003449C_3509C = (D_8003449C_3509C + 4 >= 0x19) ? 0x18 : D_8003449C_3509C + 4;
		} else {
			D_8003449C_3509C = 0;
		}
	} else {
		clampedValue = D_8003449C_3509C - 4;
		if (D_8003449C_3509C == 0x18) {
			gameplayMode = D_8006C560;
		}
		D_8003449C_3509C = (clampedValue < 0) ? 0 : clampedValue;
		D_800344A4_350A4 = 0;
	}
	if (D_8003449C_3509C > 0) {
		gDPSetPrimColor(displayListCursor++, 0, 0, arg0, arg1, arg2, 0xFF);
		func_800092B8_9EB8(0x3C, ((screenHeight - (D_8003449C_3509C * 2)) - 0x40) << 2, (displayWidth - 0xF) << 2, (((s32)screenHeight + (D_8003449C_3509C * 2)) - 0x40) << 2, 0);
	}
	return result;
}

void func_80018D14_19914(void) {
	D_80034484_35084 = 0;
	D_8003447C_3507C = 0;
	talkyIndex = -1;
	talkyState = 0xFFFF;
	func_8001A024_1AC24();
}

void func_80018D58_19958(void) {
	func_80018D14_19914();
	D_8003449C_3509C = 0;
}

// Play dialogue with index arg0
// US func_80018D7C_1997C (src: EXE, high)
// EU func_80018DAC_199AC
void PlayDialogue(u16 arg0) {
	u8 dialogueIndex;
	s32 character;

	D_80034494_35094 = 0;
	osSyncPrintf("PlayDialogue: %d\n", arg0);
	if (!(D_800313C8 & 8) && !(gameInfoFlags & 0x10)) {
		if (arg0 >= 0xCD) {
			InitCommsMessages();
			dialogueIndex = arg0 - 0xCD;
			character = D_80034460_35060[dialogueOffsets[dialogueIndex]];
			switch (character) {
			case 0x26:
				D_80034484_35084 = 1;
				D_8003447C_3507C = 0;
				SetTalkyIndex(dialogueIndex);
				func_80015380_15F80(dialogueIndex);
				if (dialogueIndex < 0x26) {
					queuedDialogueId = dialogueIndex;
				}
				D_80034478_35078 = 0;
				break;
			case 0x25:
				SetMailMessageIndex(dialogueIndex);
				func_8001A024_1AC24();
				return;
			}

			if (D_80034460_35060[dialogueOffsets[dialogueIndex]] == 0x5E) {
				osSyncPrintf("----\n%c,%c,%c\n",
					D_80034460_35060[dialogueOffsets[dialogueIndex]],
					D_80034460_35060[dialogueOffsets[dialogueIndex] + 1],
					D_80034460_35060[dialogueOffsets[dialogueIndex] + 2]);
				keyNumber = ParseKeyNumber(&D_80034460_35060[dialogueOffsets[dialogueIndex]]);
				D_80034494_35094 = 1;
				D_80034490_35090 = 1;
				D_80034498_35098 = 0;
				SetTalkyIndex(dialogueIndex);
				return;
			}
			if (D_80034460_35060[dialogueOffsets[dialogueIndex] + 1] == 0x24) {
				gzip_data_0000 = 1;
				wayPointX = D_80034460_35060[dialogueOffsets[dialogueIndex] + 2];
				wayPointZ = D_80034460_35060[dialogueOffsets[dialogueIndex] + 3];
				osSyncPrintf("\n");
				osSyncPrintf("wayPoint x: %d z: %d\n", wayPointX, wayPointZ);
			}
		} else {
			osSyncPrintf("Index:%d\n", arg0);
			osSyncPrintf("Offset:%d\n", dialogueOffsets[arg0]);
			if (D_80034460_35060[dialogueOffsets[arg0]] == 0x5E) {
				keyNumber = ParseKeyNumber(&D_80034460_35060[dialogueOffsets[arg0]]);
				osSyncPrintf("keyNumber =%d\n", keyNumber, &keyNumber);
				D_80034498_35098 = 0;
				D_80034494_35094 = 1;
				D_80034490_35090 = 1;
			} else if (D_80034460_35060[dialogueOffsets[arg0]] == 0x24) {
				gzip_data_0000 = 1;
				wayPointX = D_80034460_35060[dialogueOffsets[arg0] + 1];
				wayPointZ = D_80034460_35060[dialogueOffsets[arg0] + 2];
				osSyncPrintf("\n");
				osSyncPrintf("wayPoint x: %d z: %d\n", wayPointX, wayPointZ);
			}
			SetTalkyIndex(arg0);
		}
	}
}

// US func_800190D4_19CD4
void DrawDialoguePortrait(s32 xCoord, s32 yCoord, u16 portraitId, u16 isBlinking, u16 mouthState) {
	Unk800190D4 *entry;
	u8 *texture;
	s32 eyeX;
	s32 eyeY;
	s32 mouthX;
	s32 mouthY;
	u16 pad2;
	u16 pad3;
	u16 portraitIndex;

	portraitIndex = portraitId;
	switch (portraitIndex) {
	case 0:
		LoadDialoguePortrait(0);
		entry = &D_8003429C_34E9C[portraitIndex];
		texture = D_80265A80;
		break;
	case 0x33:
		LoadDialoguePortrait(1);
		entry = &D_8003429C_34E9C[portraitIndex];
		texture = D_80265A80;
		break;
	case 0x34:
		LoadDialoguePortrait(2);
		entry = &D_8003429C_34E9C[portraitIndex];
		texture = D_80265A80;
		break;
	case 0x35:
		LoadDialoguePortrait(3);
		entry = &D_8003429C_34E9C[portraitIndex];
		texture = D_80265A80;
		break;
	case 0x36:
		LoadDialoguePortrait(4);
		entry = &D_8003429C_34E9C[portraitIndex];
		texture = D_80265A80;
		break;
	default:
		entry = &D_8003429C_34E9C[D_80034454_35054[currentLevel - 1] + portraitIndex - 1];
		texture = &((u8 *)(portraitIndex * 0x1600 + D_80034470_35070))[-0x1600];
		break;
	}

	gDPPipeSync(displayListCursor++);
	gDPLoadTLUT_pal256(displayListCursor++, &texture[0x1400]);
	gDPLoadTextureBlock(displayListCursor++, texture, G_IM_FMT_CI, G_IM_SIZ_8b, 64, 32, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
	gSPTextureRectangle(displayListCursor++, xCoord << 2, yCoord << 2, (xCoord + 0x40) << 2, (yCoord + 0x20) << 2, G_TX_RENDERTILE, 0, 0, 1 << 10, 1 << 10);
	gDPLoadTextureBlock(displayListCursor++, &texture[0x800], G_IM_FMT_CI, G_IM_SIZ_8b, 64, 32, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
	gSPTextureRectangle(displayListCursor++, xCoord << 2, (yCoord + 0x20) << 2, (xCoord + 0x40) << 2, (yCoord + 0x40) << 2, G_TX_RENDERTILE, 0, 0, 1 << 10, 1 << 10);

	if ((entry->unk0 != 0) && (entry->unk2 != 0) && (isBlinking != 0)) {
		eyeX = entry->unk0 + xCoord;
		eyeY = entry->unk2 + yCoord;
		gDPSetTextureImage(displayListCursor++, G_IM_FMT_CI, G_IM_SIZ_8b, 64, texture);
		gDPSetTile(displayListCursor++, G_IM_FMT_CI, G_IM_SIZ_8b, 5, 0, G_TX_LOADTILE, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);
		gDPLoadSync(displayListCursor++);
		gDPLoadTile(displayListCursor++, G_TX_LOADTILE, 0, 64 << 2, 32 << 2, 80 << 2);
		gDPPipeSync(displayListCursor++);
		gDPSetTile(displayListCursor++, G_IM_FMT_CI, G_IM_SIZ_8b, 5, 0, G_TX_RENDERTILE, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);
		gDPSetTileSize(displayListCursor++, G_TX_RENDERTILE, 0, 64 << 2, 32 << 2, 80 << 2);
		gSPTextureRectangle(displayListCursor++, eyeX << 2, eyeY << 2, (eyeX + 0x20) << 2, (eyeY + 0x10) << 2, G_TX_RENDERTILE, 0, 64 << 5, 1 << 10, 1 << 10);
	}

	if ((entry->unk4 != 0) && (entry->unk6 != 0)) {
		if (mouthState == 1) {
			mouthX = entry->unk4 + xCoord;
			mouthY = entry->unk6 + yCoord;
			gDPLoadTextureTile(displayListCursor++, texture, G_IM_FMT_CI, G_IM_SIZ_8b, 64, 80, 32, 64, 48, 80, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
			gSPTextureRectangle(displayListCursor++, mouthX << 2, mouthY << 2, (mouthX + 0x10) << 2, (mouthY + 0x10) << 2, G_TX_RENDERTILE, 32 << 5, 64 << 5, 1 << 10, 1 << 10);
			return;
		}
		if (mouthState == 2) {
			mouthX = entry->unk4 + xCoord;
			mouthY = entry->unk6 + yCoord;
			gDPLoadTextureTile(displayListCursor++, texture, G_IM_FMT_CI, G_IM_SIZ_8b, 64, 80, 48, 64, 64, 80, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
			gSPTextureRectangle(displayListCursor++, mouthX << 2, mouthY << 2, (mouthX + 0x10) << 2, (mouthY + 0x10) << 2, G_TX_RENDERTILE, 48 << 5, 64 << 5, 1 << 10, 1 << 10);
		}
	}
}

void func_80019ABC_1A6BC(arg0, arg1)
s32 arg0;
s32 arg1;
{
	static u8 D_800344A8_350A8 = 0;
	s32 framePhase;
	u8 pad;

	gDPPipeSync(displayListCursor++);
	gDPSetRenderMode(displayListCursor++, G_RM_OPA_SURF, G_RM_OPA_SURF2);
	gDPSetCombineMode(displayListCursor++, G_CC_DECALRGBA, G_CC_DECALRGBA);
	gDPSetTexturePersp(displayListCursor++, G_TP_NONE);
	gDPSetTextureLUT(displayListCursor++, G_TT_RGBA16);
	gSPTexture(displayListCursor++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
	gDPLoadTLUT_pal256(displayListCursor++, K0_TO_PHYS(D_80265880));

	if (D_8003445C_3505C != 0) {
		func_800153D8_15FD8(0x156);
		D_8003445C_3505C = 0;
		D_800344A8_350A8 = 0;
	}
	framePhase = D_800344A8_350A8 % 3;
	switch (framePhase) {
	case 2:
		D_8006C56C = (D_8006C56C + 1) % 6;
		break;
	}
	D_800344A8_350A8++; gDPLoadTextureBlock(displayListCursor++, K0_TO_PHYS(D_80264B00[D_8006C56C]), G_IM_FMT_CI, G_IM_SIZ_8b, 24, 24, 0, G_TX_MIRROR | G_TX_CLAMP, G_TX_MIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
	gSPTextureRectangle(displayListCursor++, arg0 * 4, arg1 * 4, (arg0 + 0x12) << 2, (arg1 + 0x12) << 2, G_TX_RENDERTILE, 0, 0, 0x0555, 0x0555);
	gDPPipeSync(displayListCursor++);
	gDPSetTexturePersp(displayListCursor++, G_TP_PERSP);
}

// US func_80019EA8_1AAA8 (src: GUESS, high)
// EU func_80019ED8_1AAD8
void SetMailMessageIndex(u8 arg0) {
	D_80034478_35078 = 1;
	queuedDialogueId = arg0;
	osSyncPrintf("3)Changing mailMessageIndex=%d\n", queuedDialogueId, arg0);
	D_8003447C_3507C = 0;
	D_8006C56C = 0;
	D_8003445C_3505C = 1;
}

void func_80019F08_1AB08(void) {
	InitCommsMessages();
	D_80034484_35084 = 1;
	D_8003447C_3507C = 1;
	talkyFrameCounter = 0;
	talkyIndex = 0;
	talkyState = 1;
	D_8006C564 = 0;
	D_8006C566 = 0;
	D_8006C568 = 0;
	D_8006C56A = 0;
	SetTextFadeSkipped(0);
}

// US func_80019F80_1AB80 (src: EXE, high)
// EU func_80019FB0_1ABB0
void InitCommsMessages(void) {
	D_80034464_35064 = D_80034460_35060;
	D_8003446C_3506C = D_80034468_35068;
	D_80034474_35074 = D_80034470_35070;
	D_8006C554 = dialogueOffsets;
	D_80034460_35060 = commsMessages;
	D_80034468_35068 = commsSentenceInfo;
	D_80034470_35070 = (s32)dialoguePortraitsSegAddr;
	dialogueOffsets = (u16 *)commsDialogueOffsets;
	osSyncPrintf("INSIDE InitCommsMessages,  dialogue_offsets=%d\n", dialogueOffsets, &D_80034468_35068, &D_80034470_35070);
}

void func_8001A024_1AC24(void) {
	D_80034460_35060 = D_80034464_35064;
	D_80034468_35068 = D_8003446C_3506C;
	D_80034470_35070 = D_80034474_35074;
	dialogueOffsets = D_8006C554;
}

void func_8001A068_1AC68(void) {
	if ((func_80017B78_18778() == 0xFFFF) && ((gameplayMode == GAMEPLAY_MODE_NORMAL) || (gameplayMode == GAMEPLAY_MODE_INSIDE)) && (func_80017B78_18778() != 1)) {
		if (D_80034478_35078 != 0) {
			InitCommsMessages();
			D_80034484_35084 = 1;
			PlayDialogue(queuedDialogueId);
			D_80034478_35078 = 0;
			return;
		}
		if (talkyState == 0xFFFF) {
			func_80019F08_1AB08();
		}
	}
}

u8 func_8001A114_1AD14(void) {
	return D_80034468_35068[talkyIndex];
}

void func_8001A130_1AD30() {
	if (D_80034478_35078 != 0) {
		func_80019ABC_1A6BC();
	}
}

// US func_8001A160_1AD60 (src: GUESS, high)
// EU func_8001A190_1AD90
void DrawYesNoPrompt(void) {
	drawText("\n");
	D_80034498_35098 = 0;
	if (currentControllerStates[CONTROLLER_ONE].stick_x >= 0x1F) {
		D_80034490_35090 = 0;
	}
	if (currentControllerStates[CONTROLLER_ONE].stick_x < -0x1E) {
		D_80034490_35090 = 1;
	}
	drawText("%X%Y", 0, 0);
	drawText("%@", 0, 8);
	if (D_80034490_35090 != 0) {
		switch (D_800313D0_31FD0) {
		default:
		case 0:
			SetRainbowTextColor();
			drawText("       Yes      ");
			drawText("%CNo\n", 0x32, 0x5A, 0x32);
			break;
		case 2:
			SetRainbowTextColor();
			drawText("       Ja      ");
			drawText("%CNein\n", 0x32, 0x5A, 0x32);
			break;
		case 1:
			SetRainbowTextColor();
			drawText("       Oui      ");
			drawText("%CNon\n", 0x32, 0x5A, 0x32);
			break;
		}
	} else {
		switch (D_800313D0_31FD0) {
		default:
		case 0:
			drawText("       %CYes      ", 0x32, 0x5A, 0x32);
			SetRainbowTextColor();
			drawText("No\n");
			break;
		case 2:
			drawText("       %CJa      ", 0x32, 0x5A, 0x32);
			SetRainbowTextColor();
			drawText("Nein\n");
			break;
		case 1:
			drawText("       %COui      ", 0x32, 0x5A, 0x32);
			SetRainbowTextColor();
			drawText("Non\n");
			break;
		}
	}
	if (isButtonNewlyPressed(CONTROLLER_ONE, BUTTON_A) != 0) {
		D_80034498_35098 = 1;
	}
}

// US func_8001A37C_1AF7C (src: GUESS, high)
// EU func_8001A3AC_1AFAC
s32 ParseKeyNumber(char *arg0) {
	s32 var_s0;
	s32 sp20;

	sp20 = (u8) arg0[1];
	var_s0 = 0;
	osSyncPrintf("%c\n", sp20);
	if (sp20 >= 0x30 && sp20 < 0x3A) {
		var_s0 = (sp20 * 0xA - 0x1E0) & 0xFF;
	} else {
		osSyncPrintf("Character read as key number was not a digit\n", sp20);
	}
	sp20 = (u8) arg0[2];
	osSyncPrintf("%c\n", sp20); // %c
	if (sp20 >= 0x30 && sp20 < 0x3A) {
		var_s0 = (var_s0 + sp20 - 0x30) & 0xFF;
	} else {
		osSyncPrintf("Character read as key number was not a digit\n", sp20);
	}
	return var_s0;
}

void myfree(void) {
	gzip_data_0000 = 0;
}
