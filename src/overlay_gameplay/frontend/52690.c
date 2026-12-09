#include <ultra64.h>
#include "common.h"
#include "core/linker_symbols.h"
#include "linker/rom_assets.h"
#include "linker/segmented_assets.h"
#include "overlay_gameplay/frontend/data_68FA0.h"
#include "overlay_gameplay/frontend/linker_symbols.h"
#include "core/AD60.h"
#include "overlay_gameplay/frontend/52690.h"
#include "core/loader.h"
#include "core/53F0.h"
#include "core/12C80.h"
#include "core/1050.h"

// AI - Sets up colored background viewport with geometry modes for frontend screen
/* The first two entries of the English table are zero, in the
 * preceding data section's padding. Its base is a linker symbol. */
s32 D_800949E0_64E90[3] = { (s32)"JAVA 1941", (s32)"AMERICA 1966", (s32)"SIBERIA 1991" };
s32 D_800949EC_64E9C[5] = { (s32)"ALIEN COMET 2016", 0, (s32)"JAVA 1941", (s32)"USA 1966", (s32)"SIBERIE 1991" };
s32 D_80094A00_64EB0[7] = {
	(s32)"COMETE 2016", 0, (s32)"JAVA 1941", (s32)"AMERIKA 1966", (s32)"SIBIRIEN 1991", (s32)"KOMET 2016", 0,
};
Frontend52690Entry D_80094A1C_64ECC[5] = {
	{ 0x0000077C, 0x00000795, (void *)0x040073A0, (void *)0x040083A0 },
	{ 0x00000795, 0x000007AE, (void *)0x040083A0, (void *)0x040093A0 },
	{ 0x000007AE, 0x000007C7, (void *)0x040093A0, (void *)0x0400A3A0 },
	{ 0x000007C7, 0x000007E0, (void *)0x0400A3A0, (void *)0x0400B3A0 },
	{ 0, 0, NULL, NULL },
};

Unk80052B40 D_80094A6C_64F1C = { 0, 0, 0x076C };
Unk80052B40 D_80094A74_64F24 = { 0x8000, 0, 0 };
Unk80052B40 D_80094A7C_64F2C = { 0x0100, 0x0100, 0x0100 };
Unk80052B40 D_80094A84_64F34 = { 0, 0, 0x00A0 };
Unk80052B40 D_80094A8C_64F3C = { 0, 0, 0xFF6A };
Unk80052B40 D_80094A94_64F44 = { 0x8000, 0, 0 };
Unk80052B40 D_80094A9C_64F4C = { 0x8000, 0, 0 };
Unk80052B40 D_80094AA4_64F54 = { 0, 0, 0xFF9C };
Unk80052B40 D_80094AAC_64F5C = { 0xD8F0, 0xE0C0, 0xFF9C };
u32 D_80094AB4_64F64 = 0;
u32 D_80094AB8_64F68 = 0;
u32 D_80094ABC_64F6C = 0;

void func_800821E0_52690(u8 arg0, u8 arg1, u8 arg2) {
	((Frontend52690Viewport *)currentViewport)->unk2 = 0x140;

	gSPViewport(displayListCursor++, OS_PHYSICAL_TO_K0(currentViewport));
	gSPClearGeometryMode(displayListCursor++, 0xFFFFFFFF);
	gSPSetGeometryMode(displayListCursor++, G_SHADE | G_SHADING_SMOOTH);
	gSPDisplayList(displayListCursor++, K0_TO_PHYS(D_800311A8));

	func_80004F64_5B64();

	func_80004DDC_59DC(0, 0, 0, 0, ((screenHeight - 0xA0) / 2) - 1);
	func_80004DDC_59DC(0, 0, 0, (screenHeight + 0xA0) / 2, screenHeight - 1);

	func_80004DDC_59DC(arg0, arg1, arg2, (screenHeight - 0xA0) / 2, ((screenHeight + 0xA0) / 2) - 1);

	gSPDisplayList(displayListCursor++, K0_TO_PHYS(D_800311D0));
	gDPSetTexturePersp(displayListCursor++, G_TP_PERSP);
}

// AI - Empty stub function
void func_800823C0_52870(void) {
}

/* Empty stub - stores three arguments and returns */
// AI - Empty stub that stores three arguments and returns
void func_800823C8_52878(Unk80052B40 *arg0, Unk80052B40 *arg1, s32 arg2) {
}

// AI - Renders a frontend menu entry with two textures and fade-in/out animation
void func_800823D8_52888(s32 arg0, s32 arg1) {
	Unk80052B40 spA8;
	Unk80052B40 spA0;
	Unk80052B40 sp98;
	s32 entryUnk0;
	s32 entryUnk4Plus1;
	s16 fade;

	spA8 = D_80094A6C_64F1C;
	spA0 = D_80094A74_64F24;
	sp98 = D_80094A7C_64F2C;
	entryUnk0 = D_80094A1C_64ECC[arg1].unk0;
	entryUnk4Plus1 = D_80094A1C_64ECC[arg1].unk4 + 1;
	fade = 0;

	if (arg0 < 0x80) {
		fade = 0x7F - arg0;
	}

	spA8.unk4 = 0x76C - (fade * 8);
	sp98.unk0 = (fade * 3) + 0x80;
	sp98.unk2 = (fade * 3) + 0x80;
	sp98.unk4 = (fade * 3) + 0x80;

	gDPSetPrimColor(displayListCursor++, 0, 0, 255, 255, 255, fade * 2);
	/* The zero index retains the target's fade register reset before the call. */
	func_800039D0_45D0(&spA8, &spA0, &sp98, &matrixCursor[fade = 0]);
	gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_PUSH | G_MTX_MUL | G_MTX_MODELVIEW);
	gDPLoadTextureBlock(displayListCursor++, D_80094A1C_64ECC[arg1].unk8, G_IM_FMT_IA, G_IM_SIZ_8b, 64, 64, 0, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
	gSPDisplayList(displayListCursor++, D_4000040);
	gSPPopMatrix(displayListCursor++, G_MTX_MODELVIEW);

	spA0.unk0 = 0;
	if ((((entryUnk4Plus1 - entryUnk0) * 10) - 0x76) < arg0) {
		fade = (arg0 - ((entryUnk4Plus1 - entryUnk0) * 10)) + 0x76;
		if (fade >= 0x80) {
			fade = 0x7F;
		}
	}
	sp98.unk0 = (fade * 3) + 0x80;
	sp98.unk2 = (fade * 3) + 0x80;
	sp98.unk4 = (fade * 3) + 0x80;

	gDPSetPrimColor(displayListCursor++, 0, 0, 255, 255, 255, fade * 2);
	spA8.unk4 = (fade * 8) - 0x76C;
	func_800039D0_45D0(&spA8, &spA0, &sp98, matrixCursor);
	gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_PUSH | G_MTX_MUL | G_MTX_MODELVIEW);
	gDPLoadTextureBlock(displayListCursor++, D_80094A1C_64ECC[arg1].unkC, G_IM_FMT_IA, G_IM_SIZ_8b, 64, 64, 0, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
	gSPDisplayList(displayListCursor++, D_4000040);
	gSPPopMatrix(displayListCursor++, G_MTX_MODELVIEW);
	gDPPipeSync(displayListCursor++);
}

// AI - Loads a 16x16 texture tile from atlas into TMEM for digit rendering
void func_80082868_52D18(s32 arg0) {
	gDPSetPrimColor(displayListCursor++, 0, 0, 255, 255, 255, 255);
	gDPTileSync(displayListCursor++);
	gDPSetTextureImage(displayListCursor++, G_IM_FMT_IA, G_IM_SIZ_8b, 16, D_40053A0 + (arg0 << 8));
	gDPSetTile(displayListCursor++, G_IM_FMT_IA, G_IM_SIZ_8b, 0, 0x0000, G_TX_LOADTILE, 0,
			   G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOLOD,
			   G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOLOD);
	gDPLoadSync(displayListCursor++);
	gDPLoadBlock(displayListCursor++, G_TX_LOADTILE, 0, 0, 255, 1024);
	gDPTileSync(displayListCursor++);
	gDPSetTextureImage(displayListCursor++, G_IM_FMT_IA, G_IM_SIZ_8b, 16, D_40053A0 + (arg0 << 8) + 0x1000);
	gDPSetTile(displayListCursor++, G_IM_FMT_IA, G_IM_SIZ_8b, 0, 0x0020, G_TX_LOADTILE, 0,
			   G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOLOD,
			   G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOLOD);
	gDPLoadSync(displayListCursor++);
	gDPLoadBlock(displayListCursor++, G_TX_LOADTILE, 0, 0, 255, 512);
	gSPDisplayList(displayListCursor++, D_4002250);
}

// AI - Decomposes a number into digits and loads 4 digit textures from atlas into TMEM
void func_800829E4_52E94(s32 arg0) {
	s32 divisor;
	s32 divisorStep;
	s32 digits[4];
	s32 digitIndex;

	divisor = 1000;
	divisorStep = 10;
	digitIndex = 0; while (digitIndex < 4) {
		digits[digitIndex] = arg0 / divisor;
		arg0 -= digits[digitIndex] * divisor;
		/* Keep the decoding loop rolled; the texture loop below is unrolled. */
		digitIndex++;
		digitIndex--;
		digitIndex++;
		divisor /= divisorStep;
	}

	for (digitIndex = 0; digitIndex < 4; digitIndex++) {
		gDPTileSync(displayListCursor++);
		gDPSetTextureImage(displayListCursor++, G_IM_FMT_IA, G_IM_SIZ_8b, 32, D_4002BA0 + (digits[3 - digitIndex] << 10));
		gDPSetTile(displayListCursor++, G_IM_FMT_IA, G_IM_SIZ_8b, 0, digitIndex * 0x80, G_TX_LOADTILE, 0,
				   G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOLOD,
				   G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOLOD);
		gDPLoadSync(displayListCursor++);
		gDPLoadBlock(displayListCursor++, G_TX_LOADTILE, 0, 0, 1023, 512);
	}
	gSPDisplayList(displayListCursor++, D_4000170);
}

// US func_80082CBC_5316C
s32 ShowTransitionToNextLevel(s32 arg0, s32* arg1) {
	s32 padTop[3];
	u16 sp132;
	Unk80052B40 sp12C;
	Unk80052B40 sp124;
	Unk80052B40 sp11C;
	Unk80052B40 sp114;
	Unk80052B40 sp10C;
	Unk80052B40 sp104;
	s32 sp100;
	s32 spFC;
	s32 sp80;
	s32 sp74;
	s32 sp70;
	s32 varV0_3;
	s32 varS4;
	s32 padMotion;
	s32 tempS6;
	s32 varFp;
	s32 spD8;
	s32 padD4;
	s32 spD0;
	s32 varS0;
	s32 varS1;
	s32 padDistance;
	s32 varV0;
	s32 varV0_2;
	Mtx *spB8;
	Gfx *gfx;
	Gfx *normalizeGfx;
	Gfx *projectionGfx;
	Gfx *modelviewGfx;
	s32 varV0_4;
	Frontend52690Entry *tempV0;
	Gfx *digitGfx;
	s32 padMidpoint[3];

	(void)arg1;
	sp12C = D_80094A84_64F34;
	sp124 = D_80094A8C_64F3C;
	sp11C = D_80094A94_64F44;
	sp114 = D_80094A9C_64F4C;
	sp10C = D_80094AA4_64F54;
	varS4 = 0;
	varFp = 0;
	sp104 = D_80094AAC_64F5C;
	spD8 = 0; if (&spD8) {}
	tempV0 = &D_80094A1C_64ECC[arg0];
	spD0 = 0;
	sp100 = tempV0->unk0;
	spFC = tempV0->unk4 + 1;
	D_80052ACA = GAME_PHASE_BETWEEN_LEVELS;

	PlayLevelTransitionMusic();
	ClearTextBuffer();
	func_800823C0_52870();

	varV0_4 = (spFC + sp100 + 1) / 2;
	tempS6 = varV0_4 - sp100;
	tempS6 = tempS6 * 10 + 0x10; sp80 = ((spFC - sp100) * 0xA) + 0xA; do {
		sp70 = (tempS6 - varS4) * 4;

		osRecvMesg(&frameStartMesgQueue, &D_80068038, OS_MESG_BLOCK);
		func_80011E14_12A14(0);
		func_80004CC8_58C8();
		func_80004D38_5938();
		func_800821E0_52690(0xFF, 0, 0);

		{ gfx = displayListCursor++; gfx->words.w0 = _SHIFTL(G_SETOTHERMODE_L, 24, 8) | _SHIFTL(G_MDSFT_RENDERMODE, 8, 8) | (32 - G_MDSFT_RENDERMODE); gfx->words.w1 = G_RM_AA_XLU_SURF | G_RM_AA_XLU_SURF2; }

		sp104.unk4 = (u16)varFp * 0x190;
		sp104.unk2 = (u16)varFp * 0x64;
		sp104.unk0 = (u16)varFp * 0xC8;

		if (tempS6 < varS4) {
			sp12C.unk4 = -0xA0;
			sp11C.unk0 = 0;
		}

		if (tempS6 >= varS4) {
			sp124.unk4 = (varS4 * 0x10) - 0x96;
		} else {
			sp124.unk4 = ((varS4 - tempS6) * 0x10) - 0x12C;
		}

		guPerspective((Mtx *)D_8005BB3C, &sp132, 55.0f, 1.3333334f, 50.0f, 20000.0f, 1.0f);
		guLookAt((Mtx *)matrixCursor, 0.0f, 0.0f, 0.0f, (f32)sp10C.unk0, (f32)sp10C.unk2, (f32)sp10C.unk4,
				 0.0f, 1.0f, 0.0f);
		spB8 = matrixCursor;
		func_800039D0_45D0(NULL, &sp114, NULL, matrixCursor);

		{ normalizeGfx = displayListCursor++; normalizeGfx->words.w0 = _SHIFTL(G_MOVEWORD, 24, 8) | G_MW_PERSPNORM; normalizeGfx->words.w1 = sp132; }
		{ projectionGfx = displayListCursor++; projectionGfx->words.w0 = _SHIFTL(G_MTX, 24, 8) | _SHIFTL(G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_PROJECTION, 16, 8) | sizeof(Mtx); projectionGfx->words.w1 = K0_TO_PHYS(D_8005BB3C); }
		{ modelviewGfx = displayListCursor++; modelviewGfx->words.w0 = _SHIFTL(G_MTX, 24, 8) | _SHIFTL(G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW, 16, 8) | sizeof(Mtx); modelviewGfx->words.w1 = K0_TO_PHYS(matrixCursor++); }

		func_80082868_52D18(varFp & 0xF);
		func_800823D8_52888(varS4, arg0);

		sp10C.unk4 = sp70;
		if (MAX(tempS6 - varS4, -(tempS6 - varS4)) < 0x64) {
			sp10C.unk0 = -0xFA - ((coss((u16)(((tempS6 - varS4) << 0x10) / 0xC8)) * 0x1F4) / 0xFFFF);
		}

		func_800823C8_52878(&sp10C, &sp104, varFp);
		guPerspective((Mtx *)matrixCursor, &sp132, 55.0f, 1.3333334f, 1.0f, 2000.0f, 1.0f);

		{ normalizeGfx = displayListCursor++; normalizeGfx->words.w0 = _SHIFTL(G_MOVEWORD, 24, 8) | G_MW_PERSPNORM; normalizeGfx->words.w1 = sp132; }
		{ projectionGfx = displayListCursor++; projectionGfx->words.w0 = _SHIFTL(G_MTX, 24, 8) | _SHIFTL(G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_PROJECTION, 16, 8) | sizeof(Mtx); projectionGfx->words.w1 = K0_TO_PHYS(matrixCursor++); }
		{ projectionGfx = displayListCursor++; projectionGfx->words.w0 = _SHIFTL(G_MTX, 24, 8) | _SHIFTL(G_MTX_NOPUSH | G_MTX_MUL | G_MTX_PROJECTION, 16, 8) | sizeof(Mtx); projectionGfx->words.w1 = K0_TO_PHYS(spB8); }

		func_800039D0_45D0(&sp124, &sp11C, NULL, matrixCursor);

		{ modelviewGfx = displayListCursor++; modelviewGfx->words.w0 = _SHIFTL(G_MTX, 24, 8) | _SHIFTL(G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW, 16, 8) | sizeof(Mtx); modelviewGfx->words.w1 = K0_TO_PHYS(matrixCursor++); }

		func_800039D0_45D0(&sp12C, NULL, NULL, matrixCursor);

		if (varS4 < tempS6) {
			varV0_2 = sp100;
			varS1 = (spFC + sp100 + 1) / 2;
		} else {
			varV0_2 = (spFC + sp100 + 1) / 2;
			varS1 = spFC;
		}

		for (varS0 = varV0_2; varS0 < varS1; varS0++) {
			func_800829E4_52E94(varS0);
			{ digitGfx = displayListCursor++; digitGfx->words.w0 = _SHIFTL(G_MTX, 24, 8) | _SHIFTL(G_MTX_NOPUSH | G_MTX_MUL | G_MTX_MODELVIEW, 16, 8) | sizeof(Mtx); digitGfx->words.w1 = K0_TO_PHYS(matrixCursor); }
		}

		matrixCursor++;
		func_8000345C_405C(0xD000);

		varV0 = spD8 + 1;
		if (spD0 != 0) {
			spD8 = varV0;
			ClearTextBuffer();
			varV0_3 = languageIndex;

			switch (varV0_3) {
				case 0:
					drawText("%C", 0x50, 0, 0);
					drawText("%@Primary objective complete.", 0x80, 2);
					drawText("%@Co-ordinates for next", 0x80, 3);
					drawText("%@objective selected:", 0x80, 4);
					varV0_3 = languageIndex;
					break;
				case 1:
					drawText("%C", 0x50, 0, 0);
					drawText("%@Objectif principal atteint.", 0x80, 2);
					drawText("%@Co-ordonn\351e selectionn\351e pour", 0x80, 3);
					drawText("%@le prochain objectif:", 0x80, 4);
					varV0_3 = languageIndex;
					break;
				case 2:
					drawText("%C", 0x50, 0, 0);
					drawText("%@Prim\344rziel erf\374llt.", 0x80, 2);
					drawText("%@Koordinaten f\374r n\344chstes", 0x80, 3);
					drawText("%@Ziel gew\344hlt:", 0x80, 4);
					varV0_3 = languageIndex;
					break;
			}

			switch (varV0_3) {
				case 0:
					drawText("%@%s", 0x80, 6, D_800949E0_64E90[currentLevel - 2]);
					break;
				case 1:
					drawText("%@%s", 0x80, 6, D_800949EC_64E9C[currentLevel]);
					break;
				case 2:
					drawText("%@%s", 0x80, 6, D_80094A00_64EB0[currentLevel]);
					break;
			}

			if (isButtonNewlyPressed(CONTROLLER_ONE, 0xD000) != 0) {
				spD8 = 0;
				spD0 = 0;
				varS4++;
			}

			{ gfx = displayListCursor++; gfx->words.w0 = _SHIFTL(G_MOVEMEM, 24, 8) | _SHIFTL(G_MV_VIEWPORT, 16, 8) | sizeof(Vp); gfx->words.w1 = (u32)OS_PHYSICAL_TO_K0(currentViewport); }
			func_8000B044_BC44();
		} else if ((varS4 == tempS6) && !(currentControllerStates[0].button & (BUTTON_A | BUTTON_START))) {
			spD0 = 1;
		} else if (isButtonNewlyPressed(CONTROLLER_ONE, 0x9000) != 0) {
			if (varS4 < tempS6) {
				varFp = (varFp + tempS6) - varS4;
				varS4 = tempS6;
			} else {
				StartScreenFadeOut(0xFF, 0xFF, 0xFF, 0x20);
			}
		} else {
			varS4++;
		}

		if (varS4 < tempS6 - 0x10) {
			varV0_4 = 0;
		} else if ((tempS6 + 0x10) < varS4) {
			varV0_4 = 0x20;
		} else {
			varV0_4 = (varS4 - tempS6) + 0x10;
		}


		varFp++;
		sp114.unk0 = (varV0_4 << 0xA) + 0x8000;
		if ((sp80 < varS4) || (varS4 == 0)) {
			StartScreenFadeOut(0xFF, 0xFF, 0xFF, 0x20);
		}

		DrawScreenFade();
		EndAndSubmitDisplayList();
	} while (UpdateScreenFadeOut() == 0);

	D_80052ACA = GAME_PHASE_FRONTEND;
	return 1;
}

// US func_80083610_53AC0
void MultiplyMatrixWithVec3f(f32 *mat, Vec3f *vec, Vec3f *out) {
	out->x = vec->x * mat[0] + vec->y * mat[3] + vec->z * mat[6];
	out->y = vec->x * mat[1] + vec->y * mat[4] + vec->z * mat[7];
	out->z = vec->x * mat[2] + vec->y * mat[5] + vec->z * mat[8];
}

// US func_800836A4_53B54
void GetVec3fCrossProduct(f32 *arg0, f32 *arg1, f32 *out) {
	out[0] = arg0[1] * arg1[2] - arg1[1] * arg0[2];
	out[1] = arg0[2] * arg1[0] - arg1[2] * arg0[0];
	out[2] = arg0[0] * arg1[1] - arg1[0] * arg0[1];
}

// US func_80083714_53BC4
void DivideVec3fByScalar(f32 arg0, Vec3f *arg1, Vec3f *out) {
	out->x = arg1->x / arg0;
	out->y = arg1->y / arg0;
	out->z = arg1->z / arg0;
}

// US func_8008373C_53BEC
f32 GetSquaredMagnitude(Vec3f *arg0) {
	f32 x = arg0->x;
	f32 y = arg0->y;
	f32 z = arg0->z;
	return (x * x) + (y * y) + (z * z);
}

// US func_80083764_53C14
f32 GetMagnitude(Vec3f *arg0) {
	f32 sqMag = GetSquaredMagnitude(arg0);
	if (sqMag != 0.0) {
		sqMag = sqrtf(sqMag);
	}
	return sqMag;
}

// US func_800837B4_53C64
void NormalizeVec3f(Vec3f *source, Vec3f *normalized) {
	f32 mag;

	mag = GetMagnitude(source);
	if (mag == 0.0) {
		*normalized = *source;
	} else {
		DivideVec3fByScalar(mag, source, normalized);
	}
}

// US func_80083820_53CD0
f32 GetDotProductVec3f(Vec3f *arg0, Vec3f *arg1) {
	return (arg0->x * arg1->x) + (arg0->y * arg1->y) + (arg0->z * arg1->z);
}

// US func_80083850_53D00
void SubtractVec3f(Vec3f *source, Vec3f *subtracted, Vec3f *out) {
	out->x = source->x - subtracted->x;
	out->y = source->y - subtracted->y;
	out->z = source->z - subtracted->z;
}

// US func_80083884_53D34
void AddVec3f(f32 *arg0, f32 *arg1, f32 *arg2) {
	arg2[0] = arg1[0] + arg0[0];
	arg2[1] = arg1[1] + arg0[1];
	arg2[2] = arg1[2] + arg0[2];
}

// US func_800838B8_53D68
void MultiplyVec3fByScalar(f32 arg0, Vec3f *arg1, Vec3f *arg2) {
	arg2->x = arg1->x * arg0;
	arg2->y = arg1->y * arg0;
	arg2->z = arg1->z * arg0;
}

// AI - Extracts 3D basis vectors from a matrix for particle orientation
// US func_800838E0_53D90 (src: GUESS, medium)
// EU func_800840A0_54550
void ComputeBillboardAxes(Mtx *arg0) {
	f32 sp58[4][4];
	f32 sp34[3][3];
	s16 i;
	s16 j;
	Vec3f sp24;

	guMtxL2F(sp58, arg0);
	for (i = 0; i < 3; i++) {
		for (j = 0; j < 3; j++) {
			sp34[i][j] = sp58[j][i];
		}
	}

	sp24.x = -0.5f;
	sp24.y = 0.5f;
	sp24.z = 0.0f;
	MultiplyMatrixWithVec3f((f32 *)sp34, &sp24, &D_800DE0C0.up);
	sp24.x = -sp24.x;
	MultiplyMatrixWithVec3f((f32 *)sp34, &sp24, &D_800DE0C0.right);
	GetVec3fCrossProduct((f32 *)&D_800DE0C0.up, (f32 *)&D_800DE0C0.right, (f32 *)&D_800DE0D8);
	NormalizeVec3f(&D_800DE0D8, &D_800DE0D8);
}

// AI - Copies a 3D float vector to global state and truncates another to s16 shorts
void func_800839F0_53EA0(f32 *arg0, f32 *arg1) {
	D_800DE100[0] = arg0[0];
	D_800DE100[1] = arg0[1];
	D_800DE100[2] = arg0[2];
	D_800DE10C = (s16)arg1[0];
	D_800DE10E = (s16)arg1[1];
	D_800DE110 = (s16)arg1[2];
}

// AI - Allocates an entry in the D_800DE130 pool; returns index or 0xFB if full
// US func_80083A58_53F08 (src: GUESS, high)
u8 AllocateFrontendEffect(u8 arg0) {
	u8 orig;
	u8 j;

	if (D_800DE838 >= 0x96) {
		orig = 0xFB;
	} else {
		orig = D_800DE839;
		D_800DE130[orig].type = arg0;
		D_800DE130[orig].unk1 = 0;
		D_800DE130[orig].numUints = 0;
		D_800DE130[orig].unk6 = -6;
		D_800DE130[orig].unk8 = -6;
		D_800DE838++;
		D_800DE839 = 0x96;
		j = orig;
		if (orig < 0x96) {
			do {
				if (D_800DE130[j].type == 0xFA) {
					D_800DE839 = j;
					j = 0x96;
				}
				j++;
			} while (j < 0x96);
		}
	}
	return orig;
}

// AI - Marks a D_800DE130 entry as freed (0xFA), decrements count, updates min index
// US func_80083B14_53FC4 (src: GUESS, high)
void FreeFrontendEffect(u8 arg0) {
	if (D_800DE130[arg0].type != 0xFA) {
		D_800DE130[arg0].type = 0xFA;
		D_800DE838--;
		if (arg0 < D_800DE839) {
			D_800DE839 = arg0;
		}
	}
}

// AI - Allocates an entry in the D_800DE840 linked list pool; returns index or -3 if full
// US func_80083B7C_5402C (src: GUESS, high)
s16 AllocateFrontendEffectUnit(u8 arg0) {
	s16 idx;
	s16 i;

	if (D_800E1978 >= 0x1C2) {
		idx = -3;
	} else {
		idx = D_800E197A;
		linkedEffectPool[idx].unk0 = 1;
		linkedEffectPool[idx].unk2 = 1;
		linkedEffectPool[idx].unk4 = -5;

		if (D_800DE130[arg0].numUints == 0) {
			D_800DE130[arg0].unk6 = idx;
			linkedEffectPool[idx].unk6 = -4;
		} else {
			linkedEffectPool[idx].unk6 = D_800DE130[arg0].unk8;
			linkedEffectPool[D_800DE130[arg0].unk8].unk4 = idx;
		}

		D_800DE130[arg0].unk8 = idx;
		D_800DE130[arg0].numUints++;
		D_800E1978++;
		D_800E197A = 0x1C2;

		i = idx;
		if (idx < 0x1C2) {
			do {
				if (linkedEffectPool[i].unk0 == 0) {
					D_800E197A = i;
					i = 0x1C2;
				}
				i++;
			} while (i < 0x1C2);
		}
	}
	return idx;
}

// AI - Allocate 3 linked entries for arg0; free on failure, return first idx or -3
// US func_80083C98_54148 (src: GUESS, high)
s16 AllocateFrontendTripleEffectUnit(u8 arg0) {
	s16 result, idx2;

	result = AllocateFrontendEffectUnit(arg0);
	if (result != -3) {
		idx2 = AllocateFrontendEffectUnit(arg0);
		if (idx2 == -3) {
			FreeFrontendEffectUnit(result, arg0);
			result = -3;
		} else if (AllocateFrontendEffectUnit(arg0) == -3) {
			FreeFrontendEffectUnit(result, arg0);
			FreeFrontendEffectUnit(idx2, arg0);
			result = -3;
		}
	}
	return result;
}

// AI - Allocates two linked entries; rolls back both on allocation failure
// US func_80083D50_54200 (src: GUESS, high)
s16 AllocateFrontendDoubleEffectUnit(u8 arg0) {
	s16 result;

	result = AllocateFrontendEffectUnit(arg0);
	if (result != -3) {
		if (AllocateFrontendEffectUnit(arg0) == -3) {
			FreeFrontendEffectUnit(result, arg0);
			result = -3;
		}
	}
	return result;
}

// Frees a D_800DE840 linked-list entry and updates its parent chain.
// US func_80083DBC_5426C (src: GUESS, high)
void FreeFrontendEffectUnit(s16 arg0, u8 arg1) {
	EffectSlot *parent;
	s32 temp_a3;
	s16 temp_v1;
	Unk800DE840 *temp_a1;
	s16 temp_idx;
	u32 head;
	u32 tail;

	if (linkedEffectPool[arg0].unk0 == 0) {
		return;
	}

	temp_v1 = -6;
	parent = &D_800DE130[arg1];
	temp_a3 = parent->numUints;
	switch (temp_a3) {
		case 0:
			parent->unk6 = temp_v1;
			parent->unk8 = temp_v1;
			return;

		case 1:
			parent->unk6 = temp_v1;
			parent->unk8 = temp_v1;
			temp_a3 = ((volatile EffectSlot *)parent)->numUints;
			break;

		case 2:
			head = -4;
			tail = -5;
			temp_v1 = linkedEffectPool[arg0].unk6;
			if (temp_v1 == head) {
				temp_a3 = ((volatile EffectSlot *)parent)->numUints;
				parent->unk6 = linkedEffectPool[arg0].unk4;
				temp_a1 = &linkedEffectPool[parent->unk6];
				temp_a1->unk6 = head;
				temp_a1->unk4 = tail;
			} else if (linkedEffectPool[arg0].unk4 == tail) {
				parent->unk8 = temp_v1;
				temp_a3 = ((volatile EffectSlot *)parent)->numUints;
				temp_a1 = &linkedEffectPool[parent->unk6];
				temp_a1->unk6 = head;
				temp_a1->unk4 = tail;
			}
			break;

		default:
			head = -4;
			tail = -5;
			temp_v1 = linkedEffectPool[arg0].unk6;
			if (temp_v1 == head) {
				temp_idx = linkedEffectPool[arg0].unk4;
				parent->unk6 = temp_idx;
				linkedEffectPool[temp_idx].unk6 = head;
				temp_a3 = ((volatile EffectSlot *)parent)->numUints;
			} else {
				temp_idx = linkedEffectPool[arg0].unk4;
				if (temp_idx == tail) {
					parent->unk8 = temp_v1;
					linkedEffectPool[temp_v1].unk4 = tail;
					temp_a3 = ((volatile EffectSlot *)parent)->numUints;
				} else {
					linkedEffectPool[temp_idx].unk6 = temp_v1;
					linkedEffectPool[linkedEffectPool[arg0].unk6].unk4 = linkedEffectPool[arg0].unk4;
				}
			}
			break;
	}

	linkedEffectPool[arg0].unk0 = 0;
	parent->numUints = temp_a3 - 1;
	D_800E1978 = D_800E1978 - 1;
	if (arg0 < D_800E197A) {
		D_800E197A = arg0;
	}
}

// AI - Frees three linked entries from the D_800DE840 pool chain
// US func_80083F8C_5443C (src: GUESS, high)
void FreeFrontendTripleEffectUnit(s16 arg0, u8 arg1) {
	s16 sp1E;
	u8 sp27;

	if (arg0 >= 0 && arg0 < 450 && arg1 < 150) {
		sp1E = linkedEffectPool[arg0].unk4;
		sp27 = arg1;
		FreeFrontendEffectUnit(arg0 & 0xFFFFFFFFu, arg1);
		arg0 = linkedEffectPool[sp1E].unk4;
		FreeFrontendEffectUnit(sp1E, sp27);
		FreeFrontendEffectUnit(arg0, sp27);
	}
}

// AI - Frees two linked entries from the D_800DE840 pool
// US func_8008404C_544FC (src: GUESS, high)
void FreeFrontendDoubleEffectUnit(s16 arg0, u8 arg1) {
	if (arg0 >= 0 && arg0 < 0x1C2 && arg1 < 0x96) {
		s16 val = linkedEffectPool[arg0].unk4;
		FreeFrontendEffectUnit(arg0, arg1);
		FreeFrontendEffectUnit(val, arg1);
	}
}

// AI - Frees all active linked entries for a given D_800DE130 parent
// US func_800840C4_54574 (src: GUESS, high)
void FreeAllFrontendEffectUnits(u8 arg0) {
	if (D_800DE130[arg0].numUints > 0) {
		do {
			FreeFrontendEffectUnit(D_800DE130[arg0].unk6, arg0);
		} while (D_800DE130[arg0].numUints > 0);
	}
}

// Effect for Adam gunshot in the intro sequence?
// AI - Initializes a particle node with randomized parameters (type, frame, velocity, lifespan)
void func_8008412C_545DC(u8 arg0, u8 arg1) {
	s32 pad0;
	s16 index;
	u8 *temp_s0;

	if ((arg0 != 0xFB) && ((index = AllocateFrontendEffectUnit(arg0)) != -3)) {
		temp_s0 = (u8 *)&linkedEffectPool[index].unk8;
		temp_s0[1] = (func_800038E0_44E0() % 4);
		temp_s0[2] = (func_800038E0_44E0() % 10) + 1;
		temp_s0[3] = (func_800038E0_44E0() % 8) + 8;
		if ((func_800038E0_44E0() % 2) == 1) {
			temp_s0[3] = -(s8)temp_s0[3];
		}
		temp_s0[4] = (func_800038E0_44E0() % 15) + 10;
		if ((arg1 >= 0x1A) && ((func_800038E0_44E0() % 2) == 1)) {
			temp_s0[4] = -(s8)temp_s0[4];
		}
		temp_s0[0] = arg1;
		if ((D_800DE0B7 == 1) || (D_800DE0B9 == 1)) {
			*(s16 *)&temp_s0[6] = (func_800038E0_44E0() % 1000) + 0x19;
		} else {
			*(s16 *)&temp_s0[6] = (func_800038E0_44E0() % 200) + 0x19;
		}
		temp_s0[8] = (func_800038E0_44E0() % 20) - 10;
		if ((s8)temp_s0[8] < 0) {
			temp_s0[8] = (s8)temp_s0[8] - 5;
			return;
		}
		temp_s0[8] = (s8)temp_s0[8] + 5;
	}
}

// AI - Sets up an interpolated motion effect with start/end positions, duration, and child particles
u8 func_80084324_547D4(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6, s16 arg7) {
	s16 pad0;
	s16 pad1;
	s16 sp2A;
	s16 temp_v0_2;
	u8 temp_s2;
	s32 colorCount;
	u8 temp_a1;
	u8 var_s0;
	Frontend52690InterpolationParticle *temp_v1;

	temp_s2 = AllocateFrontendEffect(0);
	if (temp_s2 != 0xFB) {
		temp_v0_2 = AllocateFrontendEffectUnit(temp_s2);
		sp2A = temp_v0_2;
		if (temp_v0_2 == -3) {
			FreeFrontendEffect(temp_s2);
		} else {
			D_800DE130[temp_s2].unkA = temp_v0_2;
			temp_v1 = (Frontend52690InterpolationParticle *)&linkedEffectPool[temp_v0_2];
			temp_v1->lifetime = arg7;
			temp_v1->position[0] = arg0;

			temp_v1->velocity[0] = (arg3 - arg0) / arg6;
			temp_v1->velocity[1] = (arg4 - arg1) / arg6;
			temp_v1->velocity[2] = (arg5 - arg2) / arg6;
			colorCount = 230;
			temp_v1->duration = arg6;
			temp_v1->position[1] = arg1;
			temp_v1->position[2] = arg2;
			for (var_s0 = 0; var_s0 < 8; var_s0++) {
				temp_a1 = func_800038E0_44E0() % colorCount;
				func_8008412C_545DC(temp_s2, temp_a1);
			}
		}
	}

	return (u8)sp2A;
}

// AI - Updates particle state each frame: animates frames, handles velocity, updates alpha
void func_80084508_549B8(u8 arg0) {
	s16 cur;
	s8 *view;
	s32 v1;
	s8 delta;

	cur = D_800DE130[arg0].unkA;
	cur = linkedEffectPool[cur].unk4;
	if ((cur == -5) || (cur == -6)) {
		return;
	}

	do {
		view = (s8 *)&linkedEffectPool[cur] + 8;

		if (view[4] < 0) {
			if (((u8 *)view)[0] < 0x19) {
				s16 next = linkedEffectPool[cur].unk4;

				FreeFrontendEffectUnit(cur, arg0);
				func_8008412C_545DC(arg0, 0);
				cur = next;
				continue;
			}
		}

		delta = view[3];
		if (delta > 0) {
			v1 = ((u8 *)view)[2];
			if (v1 < 0xE5) {
				((u8 *)view)[2] = (v1 + 0) + delta;
			} else {
				((u8 *)view)[2] = 1;
				view[1]++;
				if (view[1] >= 4) {
					view[1] = 0;
				}
			}
		} else {
			v1 = ((u8 *)view)[2];
			if (v1 >= 0x11) {
				((u8 *)view)[2] = (v1 + 0) + delta;
			} else {
				((u8 *)view)[2] = 0xE5;
				view[1]--;
				if (view[1] < 0) {
					view[1] = 3;
				}
			}
		}

		delta = view[4];
		if ((delta > 0) && (((u8 *)view)[0] >= 0xE6)) {
			view[4] = -delta;
			delta = view[4];
		}

		((u8 *)view)[0] += delta;
		v1 = view[8];
		*(s16 *)(view + 6) += v1;
		if (v1 > 0) {
			if (*(s16 *)(view + 6) >= 0xF4) {
				view[8] = -v1;
			}
		} else if (*(s16 *)(view + 6) < 0xC) {
			view[8] = -v1;
		}

		cur = linkedEffectPool[cur].unk4;
	} while ((cur != -5) && (cur != -6));
}

// AI - Decrements timer on an effect; frees it if expired, otherwise updates position
void func_8008472C_54BDC(u8 arg0) {
	s16 *ptr;

	ptr = (s16 *)((u8 *)&linkedEffectPool[D_800DE130[arg0].unkA] + 8);
	ptr[6]--;
	if (ptr[6] == 0) {
		FreeAllFrontendEffectUnits(arg0);
		FreeFrontendEffect(arg0);
	} else {
		ptr[0] += ptr[3];
		ptr[1] += ptr[4];
		ptr[2] += ptr[5];
	}
}

// Renders a 3D particle ring/aura effect using alpha-blended triangles
void func_800847E4_54C94(u8 arg0) {
	u8 color[3];
	EffectSlot *entry130;
	Unk800DE840 *entry840;
	FrontendAuraPayload *payload;
	Vec3f vecA;
	Vec3f vecB;
	Vec3f outA;
	Vec3f outB;
	Vec3f origin;
	s32 headIndex;
	f32 camDx;
	f32 camDy;
	f32 camDz;
	Vec3f point0;
	Vec3f point1;
	f32 t0;
	f32 t1;
	f32 distBias;
	u8 count;
	u8 remaining;
	s8 quadrant;

	entry130 = &D_800DE130[arg0];
	headIndex = entry130->unkA;
	count = entry130->numUints - 1; if (&count) {}

	if ((D_800DE0B8 == 1) || (D_800DE0B9 != 0)) {
		color[0] = 0x82;
		color[1] = 0xC8;
		color[2] = 0xFF;
	} else {
		color[0] = 0xFF;
		color[1] = 0x9E;
		color[2] = 0x16;
	}

	entry840 = &linkedEffectPool[headIndex]; headIndex = 0;
	payload = (FrontendAuraPayload *)&entry840->unk8;
	payload = (FrontendAuraPayload *)((u32)payload & -1);
	origin.x = payload->position[0];
	origin.y = payload->position[1];
	origin.z = payload->position[2];

	camDx = origin.x - (D_800DE100[0] * 4);
	camDy = origin.y - (D_800DE100[1] * 4);
	camDz = origin.z - (D_800DE100[2] * 4);
	camDz = sqrtf((camDx * camDx) + (camDy * camDy) + (camDz * camDz));

	distBias = (camDz / 4) + 800.0;

	gDPPipeSync(displayListCursor++);
	gSPClearGeometryMode(displayListCursor++, 1);
	gDPSetRenderMode(displayListCursor++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
	gDPSetCombineLERP(displayListCursor++, 0, 0, 0, PRIMITIVE, 0, 0, 0, SHADE, 0, 0, 0, PRIMITIVE, 0, 0, 0, SHADE);
	gDPSetColor(displayListCursor++, G_SETPRIMCOLOR, _SHIFTL(color[2], 8, 8) | (_SHIFTL(color[1], 16, 8) | _SHIFTL(color[0], 24, 8)));
	gDPPipeSync(displayListCursor++);

	if ((s32)count > 0) {
		do {

			headIndex = entry840->unk4;
			entry840 = &linkedEffectPool[headIndex]; headIndex = 0;
			point0.z = (f32)(distBias * ((f64)(f32)((FrontendAuraPayload *)&entry840->unk8)->segment.radius * 0.00390625));

			MultiplyVec3fByScalar(point0.z, &D_800DE0C0.up, &vecA);
			MultiplyVec3fByScalar(point0.z, &D_800DE0C0.right, &vecB);

			payload = (FrontendAuraPayload *)&entry840->unk8;
			payload = (FrontendAuraPayload *)((u32)payload & -1);
			t0 = (f32)(u32)payload->segment.phase / 256;
			t1 = (f32)(payload->segment.phase + 0xA) / 256;

			quadrant = payload->segment.quadrant;
			if (quadrant == 0) {
				AddVec3f(&origin.x, &vecA.x, &outA.x);
				AddVec3f(&origin.x, &vecB.x, &outB.x);
			} else if (quadrant == 1) {
				AddVec3f(&origin.x, &vecB.x, &outA.x);
				SubtractVec3f(&origin, &vecA, &outB);
			} else if (quadrant == 2) {
				SubtractVec3f(&origin, &vecA, &outA);
				SubtractVec3f(&origin, &vecB, &outB);
			} else {
				SubtractVec3f(&origin, &vecB, &outA);
				AddVec3f(&origin.x, &vecA.x, &outB.x);
			}

			point0.x = ((outB.x - outA.x) * t0) + outA.x;
			point0.y = ((outB.y - outA.y) * t0) + outA.y;
			point0.z = ((outB.z - outA.z) * t0) + outA.z;
			point1.x = ((outB.x - outA.x) * t1) + outA.x;
			point1.y = ((outB.y - outA.y) * t1) + outA.y;
			point1.z = ((outB.z - outA.z) * t1) + outA.z;

			if (D_800DE0B7 != 0) {
				vertexCursor->v.ob[0] = (s16)origin.x;
				vertexCursor->v.ob[1] = (s16)origin.y;
				vertexCursor->v.ob[2] = (s16)origin.z;
				vertexCursor->v.flag = 0;
				vertexCursor->v.tc[0] = 0;
				vertexCursor->v.tc[1] = 0;
				vertexCursor->v.cn[0] = 0;
				vertexCursor->v.cn[1] = 0;
				vertexCursor->v.cn[2] = 0;
				vertexCursor->v.cn[3] = ((f32)(payload->segment.alpha * D_800DE0BB)) / 255.0f;
				vertexCursor++;

				vertexCursor->v.ob[0] = (s16)point1.x;
				vertexCursor->v.ob[1] = (s16)point1.y;
				vertexCursor->v.ob[2] = (s16)point1.z;
				vertexCursor->v.flag = 0;
				vertexCursor->v.tc[0] = 0;
				vertexCursor->v.tc[1] = 0;
				vertexCursor->v.cn[0] = 0;
				vertexCursor->v.cn[1] = 0;
				vertexCursor->v.cn[2] = 0;
				vertexCursor->v.cn[3] = ((f32)(D_800DE0BB * 20)) / 255.0f;
				vertexCursor++;

				vertexCursor->v.ob[0] = (s16)point0.x;
				vertexCursor->v.ob[1] = (s16)point0.y;
				vertexCursor->v.ob[2] = (s16)point0.z;
				vertexCursor->v.flag = 0;
				vertexCursor->v.tc[0] = 0;
				vertexCursor->v.tc[1] = 0;
				vertexCursor->v.cn[0] = 0;
				vertexCursor->v.cn[1] = 0;
				vertexCursor->v.cn[2] = 0;
				vertexCursor->v.cn[3] = ((f32)(D_800DE0BB * 20)) / 255.0f;
				vertexCursor++;

			} else {
				vertexCursor->v.ob[0] = (s16)origin.x;
				vertexCursor->v.ob[1] = (s16)origin.y;
				vertexCursor->v.ob[2] = (s16)origin.z;
				vertexCursor->v.flag = 0;
				vertexCursor->v.tc[0] = 0;
				vertexCursor->v.tc[1] = 0;
				vertexCursor->v.cn[0] = 0;
				vertexCursor->v.cn[1] = 0;
				vertexCursor->v.cn[2] = 0;
				vertexCursor->v.cn[3] = payload->segment.alpha;
				vertexCursor++;

				vertexCursor->v.ob[0] = (s16)point1.x;
				vertexCursor->v.ob[1] = (s16)point1.y;
				vertexCursor->v.ob[2] = (s16)point1.z;
				vertexCursor->v.flag = 0;
				vertexCursor->v.tc[0] = 0;
				vertexCursor->v.tc[1] = 0;
				vertexCursor->v.cn[0] = 0;
				vertexCursor->v.cn[1] = 0;
				vertexCursor->v.cn[2] = 0;
				vertexCursor->v.cn[3] = 20;
				vertexCursor++;

				vertexCursor->v.ob[0] = (s16)point0.x;
				vertexCursor->v.ob[1] = (s16)point0.y;
				vertexCursor->v.ob[2] = (s16)point0.z;
				vertexCursor->v.flag = 0;
				vertexCursor->v.tc[0] = 0;
				vertexCursor->v.tc[1] = 0;
				vertexCursor->v.cn[0] = 0;
				vertexCursor->v.cn[1] = 0;
				vertexCursor->v.cn[2] = 0;
				vertexCursor->v.cn[3] = 20;
				vertexCursor++;
			}

			remaining = count;
			gDPPipeSync(displayListCursor++);
			gSPVertex(displayListCursor++, K0_TO_PHYS(vertexCursor - 3), 3, 0);
			gSP1Triangle(displayListCursor++, 0, 1, 2, 0);

			remaining--; if (D_800DE0BB * 20 + entry840->unk0) {}
			count = remaining;
		} while (remaining > 0);
	}

	gDPPipeSync(displayListCursor++);
	gDPSetCombineLERP(displayListCursor++, 1, 0, SHADE, 0, TEXEL0, 0, SHADE, 0, 1, 0, SHADE, 0, TEXEL0, 0, SHADE, 0);
	gDPSetTextureImage(displayListCursor++, G_IM_FMT_I, G_IM_SIZ_16b, 1, K0_TO_PHYS(D_100DE80));
	gDPSetTile(displayListCursor++, G_IM_FMT_I, G_IM_SIZ_16b, 0, 0x0000, G_TX_LOADTILE, 0,
			   G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD,
			   G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);
	gDPLoadSync(displayListCursor++);
	gDPLoadBlock(displayListCursor++, G_TX_LOADTILE, 0, 0, 255, 1024);
	gDPPipeSync(displayListCursor++);
	gDPSetTile(displayListCursor++, G_IM_FMT_I, G_IM_SIZ_4b, 2, 0x0000, G_TX_RENDERTILE, 0,
			   G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD,
			   G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);
	gDPSetTileSize(displayListCursor++, G_TX_RENDERTILE, 0, 0, 31 << G_TEXTURE_IMAGE_FRAC, 31 << G_TEXTURE_IMAGE_FRAC);

	func_800853A8_55858(&origin, color, D_800DE0E4, (u16)linkedEffectPool[entry130->unkA].unk2, D_800DE0BB);

	gDPPipeSync(displayListCursor++);
	gSPSetGeometryMode(displayListCursor++, G_ZBUFFER);
	gDPSetRenderMode(displayListCursor++, G_RM_ZB_XLU_SURF, G_RM_ZB_XLU_SURF2);
	gDPPipeSync(displayListCursor++);
}

void func_800853A8_55858(Vec3f *arg0, u8 *arg1, u8 *arg2, u16 arg3, u8 arg4) {
	FrontendRingOffsets offsets;

	offsets.x0 = D_800DE0C0.up.x * ((void)0, (f32)arg3);
	offsets.y0 = D_800DE0C0.up.y * ((void)0, (f32)arg3);
	offsets.z0 = D_800DE0C0.up.z * ((void)0, (f32)arg3);
	offsets.x1 = D_800DE0C0.right.x * ((void)0, (f32)arg3);
	offsets.y1 = D_800DE0C0.right.y * ((void)0, (f32)arg3);
	offsets.z1 = D_800DE0C0.right.z * ((void)0, (f32)arg3);

	vertexCursor->v.ob[0] = (s16)(s32)(arg0->x + offsets.x0);
	vertexCursor->v.ob[1] = (s16)(s32)(arg0->y + offsets.y0);
	vertexCursor->v.ob[2] = (s16)(s32)(arg0->z + offsets.z0);
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = 0;
	vertexCursor->v.tc[1] = 0;
	vertexCursor->v.cn[0] = arg1[0];
	vertexCursor->v.cn[1] = arg1[1];
	vertexCursor->v.cn[2] = arg1[2];
	vertexCursor->v.cn[3] = arg4;

	vertexCursor++;
	vertexCursor->v.ob[0] = (s16)(s32)(arg0->x + offsets.x1);
	vertexCursor->v.ob[1] = (s16)(s32)(arg0->y + offsets.y1);
	vertexCursor->v.ob[2] = (s16)(s32)(arg0->z + offsets.z1);
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = 0x800;
	vertexCursor->v.tc[1] = 0;
	vertexCursor->v.cn[0] = arg1[0];
	vertexCursor->v.cn[1] = arg1[1];
	vertexCursor->v.cn[2] = arg1[2];
	vertexCursor->v.cn[3] = arg4;

	vertexCursor++;
	vertexCursor->v.ob[0] = (s16)(s32)(arg0->x - offsets.x0);
	vertexCursor->v.ob[1] = (s16)(s32)(arg0->y - offsets.y0);
	vertexCursor->v.ob[2] = (s16)(s32)(arg0->z - offsets.z0);
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = 0x800;
	vertexCursor->v.tc[1] = 0x800;
	vertexCursor->v.cn[0] = arg1[0];
	vertexCursor->v.cn[1] = arg1[1];
	vertexCursor->v.cn[2] = arg1[2];
	vertexCursor->v.cn[3] = arg4;

	vertexCursor++;
	vertexCursor->v.ob[0] = (s16)(s32)(arg0->x - offsets.x1);
	vertexCursor->v.ob[1] = (s16)(s32)(arg0->y - offsets.y1);
	vertexCursor->v.ob[2] = (s16)(s32)(arg0->z - offsets.z1);
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = 0;
	vertexCursor->v.tc[1] = 0x800;
	vertexCursor->v.cn[0] = arg1[0];
	vertexCursor->v.cn[1] = arg1[1];
	vertexCursor->v.cn[2] = arg1[2];
	vertexCursor->v.cn[3] = arg4;

	vertexCursor++;
	vertexCursor->v.ob[0] = (s32)arg0->x;
	vertexCursor->v.ob[1] = (s32)arg0->y;
	vertexCursor->v.ob[2] = (s32)arg0->z;
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = 0x400;
	vertexCursor->v.tc[1] = 0x400;
	vertexCursor->v.cn[0] = arg2[0];
	vertexCursor->v.cn[1] = arg2[1];
	vertexCursor->v.cn[2] = arg2[2];
	vertexCursor->v.cn[3] = arg4;

	vertexCursor++;
	gSPVertex(displayListCursor++, K0_TO_PHYS(&vertexCursor[-5]), 5, 0);
	gSP2Triangles(displayListCursor++, 0, 1, 4, 0, 4, 1, 2, 0);
	gSP2Triangles(displayListCursor++, 4, 2, 3, 0, 0, 3, 4, 0);
}

// Spawns a child particle with randomized direction or a radial position offset.
// US func_800857D4_55C84 (src: GUESS, high)
void SpawnFrontendSparkParticle(u8 arg0, Vec3f *arg1, u8 arg2, u8 arg3) {
	Frontend52690Unk8Motion *template;
	Frontend52690Unk8Motion *spawn;
	Vec3f random;
	s16 spawnIdx;
	s16 spreadX;
	s16 spreadY;
	s16 spreadZ;

	template = (Frontend52690Unk8Motion *)(s32)&linkedEffectPool[D_800DE130[arg0].unk6].unk8;
	spawnIdx = AllocateFrontendEffectUnit(arg0);
	if (spawnIdx == -3) {
		return;
	}

	if ((template->unkA == 1) || (template->unkA == 3) || (template->unkA == 4)) {
		spawn = (Frontend52690Unk8Motion *)(s32)&linkedEffectPool[spawnIdx].unk8;
		spawn->unk0 = template->unk0;
		spawn->unk2 = template->unk2;
		spawn->unk4 = template->unk4;

		random.x = (f32)((f64)(f32)(func_800038E0_44E0() % arg3) / 255.0);
		if ((func_800038E0_44E0() % 21) < 10) {
			random.x = 0.0f - random.x;
		}
		random.x += arg1->x;

		random.y = (f32)((f64)(f32)(func_800038E0_44E0() % arg3) / 255.0);
		if ((func_800038E0_44E0() % 21) < 10) {
			random.y = 0.0f - random.y;
		}
		random.y += arg1->y;

		random.z = (f32)((f64)(f32)(func_800038E0_44E0() % arg3) / 255.0);
		if ((func_800038E0_44E0() % 21) < 10) {
			random.z = 0.0f - random.z;
		}
		random.z += arg1->z;

		NormalizeVec3f(&random, &random);
		spawn->unk6 = (arg2 / 4) * random.x;
		spawn->unk7 = (arg2 / 4) * random.y;
		spawn->unk8 = (arg2 / 4) * random.z;
		spawn->unk9 = 0xFF;
		spawn->unkA = 0;
		return;
	}

	spreadX = (func_800038E0_44E0() % (template->unkC * 2)) - template->unkC;
	spreadY = (func_800038E0_44E0() % (template->unkC * 2)) - template->unkC;
	spreadZ = (func_800038E0_44E0() % (template->unkC * 2)) - template->unkC;

	spawn = (Frontend52690Unk8Motion *)(s32)&linkedEffectPool[spawnIdx].unk8;
	spawn->unk0 = template->unk0 + spreadX;
	spawn->unk2 = template->unk2 + spreadY;
	spawn->unk4 = template->unk4 + spreadZ;
	spawn->unk6 = -(spreadX / template->unk9);
	spawn->unk7 = -(spreadY / template->unk9);
	spawn->unk8 = -(spreadZ / template->unk9);
	spawn->unk9 = 12;
	spawn->unkA = 0;
}

// US func_80085CB8_56168
s32 ClampBetween1And80(s16 arg0) {
	if (arg0 >= 0x51) {
		arg0 = 0x50;
	} else if (arg0 == 0) {
		arg0 = 1;
	}
	return arg0;
}

// Creates a particle system: allocates a parent entry and spawns multiple child particles
// US func_80085CEC_5619C (src: GUESS, high)
void CreateFrontendDirectionalSparksEffect(s16 arg0, s16 arg1, s16 arg2, s8 arg3, s8 arg4, s8 arg5, u8 arg6, u8 arg7, s16 arg8,
					 u8 arg9, u8 arg10, u8 arg11, u8 arg12, u8 arg13) {
	u8 temp_s5;
	u8 i;
	s16 temp_v0;
	/* Reuse one word for disjoint values to retain IDO's 0x48-byte frame. */
	union {
		s32 value;
		Unk800DE840 *node;
	} state;
	Vec3f direction;

	temp_s5 = AllocateFrontendEffect(1);
	if (temp_s5 == 0xFB) {
		return;
	}

	state.value = AllocateFrontendEffectUnit(temp_s5);
	temp_v0 = state.value;
	if (state.value == -3) {
		FreeFrontendEffect(temp_s5);
		return;
	}

	D_800DE130[temp_s5].unkA = temp_v0;
	state.node = &linkedEffectPool[temp_v0];
	state.node->unk8 = arg0;
	state.node->unkA = arg1;
	state.node->unkC = arg2;
	state.node->unk2 = arg9;
	state.node->unkE = arg10;
	state.node->unkF = arg11;
	state.node->unk10 = arg12;
	((Frontend52690Unk8Motion *)&state.node->unk8)->unkA = arg13;

	direction.x = arg3;
	direction.y = arg4;
	direction.z = arg5;
	NormalizeVec3f(&direction, &direction);

	state.value = arg8;
	state.value = ClampBetween1And80((s16)state.value);
	arg8 = state.value;
	i = 0;
	if (state.value > 0) {
		do {
			SpawnFrontendSparkParticle(temp_s5, &direction, arg6, arg7);
			i++;
		} while (i < arg8);
	}
}

// AI - Creates a simpler particle effect: allocates parent entry and spawns child particles
// US func_80085EA8_56358 (src: GUESS, high)
void CreateFrontendRadialSparksEffect(s16 arg0, s16 arg1, s16 arg2, s16 arg3, u8 arg4, u8 arg5, u8 arg6) {
	u8 temp_s2;
	s16 temp_v0;
	s32 temp_v0_2;
	u8 temp_a0;
	u8 var_s0;

	temp_s2 = AllocateFrontendEffect(1);
	if (temp_s2 == 0xFB) {
		return;
	}

	temp_v0 = AllocateFrontendEffectUnit(temp_s2);
	if (temp_v0 == -3) {
		FreeFrontendEffect(temp_s2);
		return;
	}

	D_800DE130[temp_s2].unkA = temp_v0;
	linkedEffectPool[temp_v0].unk8 = arg0;
	linkedEffectPool[temp_v0].unkA = arg1;
	linkedEffectPool[temp_v0].unkE = 0xFF;
	linkedEffectPool[temp_v0].unkF = 0xFF;
	linkedEffectPool[temp_v0].unk10 = 0xFF;
	linkedEffectPool[temp_v0].unk2 = arg6;
	linkedEffectPool[temp_v0].unkC = arg2;
	linkedEffectPool[temp_v0].unk14 = arg3;
	*((u8*) &linkedEffectPool[temp_v0].unk12) = 2;
	linkedEffectPool[temp_v0].unk11 = arg4;

	temp_v0_2 = ClampBetween1And80(arg5);
	temp_a0 = temp_v0_2 & 0xFF;
	var_s0 = 0;
	if (temp_a0 > 0) {
		do {
			SpawnFrontendSparkParticle(temp_s2, 0, 0, 0);
			var_s0++;
		} while (var_s0 < temp_a0);
	}
}

// Updates particle interpolation, motion, fading, and rotation.
// US func_80085FF0_564A0 (src: GUESS, high)
void UpdateFrontendSparksEffect(u8 arg0) {
	Frontend52690Unk8Motion *startUnk8;
	Frontend52690Unk8Motion *particle;
	s16 currentIdx;
	s16 value;
	s16 next;

	currentIdx = D_800DE130[arg0].unk6;
	startUnk8 = (Frontend52690Unk8Motion *)(s32)&linkedEffectPool[currentIdx].unk8;
	currentIdx = linkedEffectPool[currentIdx].unk4;

	while ((currentIdx != -5) && (currentIdx != -6)) {
		if (startUnk8->unkA == 2) {
			if (startUnk8->unk9 == 0) {
				FreeAllFrontendEffectUnits(arg0);
				FreeFrontendEffect(arg0);
				return;
			}
			particle = (Frontend52690Unk8Motion *)(s32)&linkedEffectPool[currentIdx].unk8;

			particle->unk6 = (s8)((startUnk8->unk0 - particle->unk0) / startUnk8->unk9);
			particle->unk7 = (s8)((startUnk8->unk2 - particle->unk2) / startUnk8->unk9);
			particle->unk8 = (s8)((startUnk8->unk4 - particle->unk4) / startUnk8->unk9);

			particle->unk0 += particle->unk6; if (particle->unk0 + particle->unk2 + (particle->unk4 * particle->unk4)) {}
			particle->unk2 += particle->unk7;
			particle->unk4 += particle->unk8;

			if (particle->unk9 < 0xEB) {
				particle->unk9 = (u8)(particle->unk9 + 0x14);
			}
			currentIdx = linkedEffectPool[currentIdx].unk4;
			continue;
		} else {
			particle = (Frontend52690Unk8Motion *)(s32)&linkedEffectPool[currentIdx].unk8;

			if (particle->unk9 < 0xF) {

				if (D_800DE130[arg0].numUints < 3) {
					FreeAllFrontendEffectUnits(arg0);
					FreeFrontendEffect(arg0);
					return;
				}

				next = linkedEffectPool[currentIdx].unk4;
				FreeFrontendEffectUnit(currentIdx, arg0);
				currentIdx = next;
				continue;
			}

			if (startUnk8->unkA == 4) {
				s16 newX;
				f32 angle;
				f32 cosAngle;

				newX = 1;
				angle = ((f32)newX * 6.2831853070000001) / 360.0;

				cosAngle = cosf(angle);
				newX = (s16)((sinf(angle) * particle->unk2) + (particle->unk0 * cosAngle));

				cosAngle = cosf(angle);
				value = (s16)((particle->unk2 * cosAngle) - (sinf(angle) * particle->unk0));
				particle->unk4 += particle->unk8;
				particle->unk2 = value + particle->unk7;
				particle->unk0 = newX + particle->unk6;
			} else {
				particle->unk0 += particle->unk6;
				particle->unk4 += particle->unk8;
				particle->unk2 += particle->unk7;
			}

			particle->unkA++;
			if (particle->unkA >= 0xB) {
				particle->unk9 = (u8)(particle->unk9 - 0xA);
			}

			if ((particle->unk2 < -0xC7) && (D_800DE0BD != 1)) {
				particle->unk2 = -0xC7;
				particle->unk7 = 0;
			}

			if ((startUnk8->unkA != 3) && (startUnk8->unkA != 4) && (D_800DE0BD != 1)) {
				if (particle->unk7 >= -9) {
					particle->unk7--;
				} else {
					particle->unk7 = -0xA;
				}
			}
		}

		currentIdx = linkedEffectPool[currentIdx].unk4;
	}

	if (startUnk8->unkA == 2) {
		value = 0x37;
		startUnk8->unk9--;
		startUnk8->unk6 = (s8)((func_800038E0_44E0() % value) + 0xC8);
		startUnk8->unk7 = (s8)((func_800038E0_44E0() % value) + 0xC8);
		startUnk8->unk8 = (s8)((func_800038E0_44E0() % value) + 0xC8);
	}
}

// US func_80086528_569D8
void DrawCometTrailParticles(u8 arg0) {
	/* Keep the payload base separate from the cached full-node address. */
	union {
		u32 address;
		Frontend52690Unk8Motion *particle;
	} work;
	FrontendInterpolatedParticleState *colors;
	s16 idx;
	u8 count;
	u8 alpha;
	u32 tailAlpha;

	idx = linkedEffectPool[D_800DE130[arg0].unk6].unk4;
	colors = (FrontendInterpolatedParticleState *)&linkedEffectPool[D_800DE130[arg0].unk6].unk8;
	count = 0;
	alpha = 0xFF - D_800D7971;
	if (D_800D7970 == 0) {
		alpha = 0xFF;
	}

	while ((idx != -5) && (idx != -6)) {
		tailAlpha = (((f32)(alpha * 0x14)) / 255.0f);
		if (D_800DE0B7 == 1) {
			work.address = (u32)&linkedEffectPool[idx].unk8;

			vertexCursor->v.ob[0] = (f32)(D_800AA7B4_7AC64[D_800E1D6A] + work.particle->unk0);
			vertexCursor->v.ob[1] = (f32)(D_800AA7B8_7AC68[D_800E1D6A] + work.particle->unk2);
			vertexCursor->v.ob[2] = (f32)(D_800AA7BC_7AC6C[D_800E1D6A] + work.particle->unk4);
			vertexCursor->v.flag = 0;
			vertexCursor->v.tc[0] = 0;
			vertexCursor->v.tc[1] = 0;
			vertexCursor->v.cn[0] = colors->primitiveR;
			vertexCursor->v.cn[1] = colors->primitiveG;
			vertexCursor->v.cn[2] = colors->primitiveB;
			vertexCursor->v.cn[3] = ((work.particle->unk9 * alpha) / 255.0f);

			vertexCursor++;
			vertexCursor->v.ob[0] = (f32)((D_800AA7B4_7AC64[D_800E1D6A] + work.particle->unk0) - work.particle->unk6);
			vertexCursor->v.ob[1] = (f32)((D_800AA7B8_7AC68[D_800E1D6A] + work.particle->unk2) - work.particle->unk7);
			vertexCursor->v.ob[2] = (f32)((D_800AA7BC_7AC6C[D_800E1D6A] + work.particle->unk4) - work.particle->unk8);
			vertexCursor->v.flag = 0;
			vertexCursor->v.tc[0] = 0;
			vertexCursor->v.tc[1] = 0;
			vertexCursor->v.cn[0] = colors->primitiveR;
			vertexCursor->v.cn[1] = colors->primitiveG;
			vertexCursor->v.cn[2] = colors->primitiveB;
			vertexCursor->v.cn[3] = tailAlpha;
			vertexCursor++;
		} else {
			work.address = (u32)&linkedEffectPool[idx].unk8;

			vertexCursor->v.ob[0] = (f32)work.particle->unk0;
			vertexCursor->v.ob[1] = (f32)work.particle->unk2;
			vertexCursor->v.ob[2] = (f32)work.particle->unk4;
			vertexCursor->v.flag = 0;
			vertexCursor->v.tc[0] = 0;
			vertexCursor->v.tc[1] = 0;
			vertexCursor->v.cn[0] = colors->primitiveR;
			vertexCursor->v.cn[1] = colors->primitiveG;
			vertexCursor->v.cn[2] = colors->primitiveB;
			vertexCursor->v.cn[3] = ((work.particle->unk9 * alpha) / 255.0f);

			vertexCursor++;
			vertexCursor->v.ob[0] = (f32)(work.particle->unk0 - work.particle->unk6);
			vertexCursor->v.ob[1] = (f32)(work.particle->unk2 - work.particle->unk7);
			vertexCursor->v.ob[2] = (f32)(work.particle->unk4 - work.particle->unk8);
			vertexCursor->v.flag = 0;
			vertexCursor->v.tc[0] = 0;
			vertexCursor->v.tc[1] = 0;
			vertexCursor->v.cn[0] = colors->primitiveR;
			vertexCursor->v.cn[1] = colors->primitiveG;
			vertexCursor->v.cn[2] = colors->primitiveB;
			vertexCursor->v.cn[3] = tailAlpha;
			vertexCursor++;
		}

		gSPVertex(displayListCursor++, K0_TO_PHYS(vertexCursor - 2), 2, 0);
		gSPLineW3D(displayListCursor++, 0, 1, 1, 0);
		gDPPipeSync(displayListCursor++);

		count++;
		idx = linkedEffectPool[idx].unk4;
	}
}

// Creates an interpolated particle with linked motion and shape entries.
s16 func_80086C58_57108(s16 arg0, s16 arg1, s16 arg2, u16 arg3, u8 *arg4, u8 arg5) {
	/* Reuse the entry address for the shape payload after its last node access. */
	union { u32 address; Unk800DE840 *node; FrontendInterpolatedParticleShape *shape; } parent;
	FrontendInterpolatedParticleState *particle;
	/* The initial strength capture shares storage with the later motion pointer. */
	union { u32 value; FrontendInterpolatedParticleMotion *motion; } work;
	s16 parentIndex;
	s16 linkIdx;
	s16 ret;
	u8 localColors[4][3];
	s32 strength;

	ret = AllocateFrontendTripleEffectUnit(0x95);
	if (ret != -3) {
		parentIndex = linkedEffectPool[ret].unk4;
		parent.address = (u32)&linkedEffectPool[parentIndex];
		linkIdx = parent.node->unk4;
		particle = (FrontendInterpolatedParticleState *)&linkedEffectPool[ret].unk8;
		strength = arg3;
		work.value = strength;
		linkedEffectPool[ret].unk2 = work.value;

		if (arg4 == NULL) {
			func_8008EDB4_5F264(localColors);
			work.value = (u32)&parent.node->unk8;
			parent.address = work.value;
			particle->primitiveR = localColors[0][0];
			particle->primitiveG = localColors[0][1];
			particle->primitiveB = localColors[0][2];
			particle->environmentR = localColors[1][0];
			particle->environmentG = localColors[1][1];
			particle->environmentB = localColors[1][2];
			work.motion->colors[0] = localColors[2][0];
			work.motion->colors[1] = localColors[2][1];
			work.motion->colors[2] = localColors[2][2];
			work.motion->colors[3] = localColors[3][0];
			work.motion->colors[4] = localColors[3][1];
			work.motion->colors[5] = localColors[3][2];
		} else {
			work.value = (u32)&parent.node->unk8;
			parent.address = work.value;
			particle->primitiveR = arg4[0];
			particle->primitiveG = arg4[1];
			particle->primitiveB = arg4[2];
			particle->environmentR = arg4[3];
			particle->environmentG = arg4[4];
			particle->environmentB = arg4[5];
			work.motion->colors[0] = arg4[6];
			work.motion->colors[1] = arg4[7];
			work.motion->colors[2] = arg4[8];
			work.motion->colors[3] = arg4[9];
			work.motion->colors[4] = arg4[10];
			work.motion->colors[5] = arg4[11];
		}

		particle->position[0] = arg0;
		particle->position[1] = arg1;
		particle->position[2] = arg2;
		particle->age = 0;
		work.motion->textureFrame = func_800038E0_44E0() % 16;
		work.motion->pad7 = 0;
		work.motion->rotation = func_800038E0_44E0() % 256;
		work.motion->alpha = 0xFF;
		work.motion->environmentAlpha = 0xFF;
		if (strength < 0x4B) {
			work.motion->rate = 3;
		} else if (strength < 0x96) {
			work.motion->rate = 2;
		} else {
			work.motion->rate = 1;
		}

		parent.address = (u32)&linkedEffectPool[linkIdx].unk8;
		parent.shape->size = 0;
		if ((func_800038E0_44E0() % 3) == 1) {
			parent.shape->scale[0] = func_800038E0_44E0() % 40;
		} else {
			parent.shape->scale[0] = 0;
		}
		if ((func_800038E0_44E0() % 3) == 1) {
			parent.shape->scale[1] = func_800038E0_44E0() % 40;
		} else {
			parent.shape->scale[1] = 0;
		}
		if ((func_800038E0_44E0() % 3) == 1) {
			parent.shape->scale[2] = func_800038E0_44E0() % 40;
		} else {
			parent.shape->scale[2] = 0;
		}
		if ((func_800038E0_44E0() % 2) == 1) {
			parent.shape->velocity[0] = func_800038E0_44E0() % 7;
		} else {
			parent.shape->velocity[0] = 0;
		}
		if ((func_800038E0_44E0() % 2) == 1) {
			parent.shape->velocity[1] = func_800038E0_44E0() % 7;
		} else {
			parent.shape->velocity[1] = 0;
		}
		if ((func_800038E0_44E0() % 2) == 1) {
			parent.shape->velocity[2] = func_800038E0_44E0() % 7;
		} else {
			parent.shape->velocity[2] = 0;
		}
		parent.shape->mode = arg5;
		if (arg5 == 1) {
			parent.shape->scale[0] = 0;
			parent.shape->scale[1] = 0;
			parent.shape->scale[2] = 0;
			parent.shape->velocity[0] = 0x14;
			parent.shape->velocity[1] = 0;
			parent.shape->velocity[2] = 0;
			work.motion->rotation = 0;
		}
	}

	return ret;
}

// Something to do with explosion effects in intro movie?
// AI - Updates type-2 particles: animates growth, interpolates colors toward target, cycles animation frames, frees expired entries
void func_800870AC_5755C(void) {
	s16 idx;
	EffectInterpolationState *entryBytes;
	EffectInterpolationState *linkedBytes;
	EffectInterpolationState *nextBytes;
	s16 entryUnk4;
	s16 linkedIdx;
	s16 nextIdx;
	s32 age;
	u8 steps;

	idx = D_800DE832;
	while ((idx != -5) && (idx != -6)) {
		entryBytes = (EffectInterpolationState *)&linkedEffectPool[idx].unk8;
		entryUnk4 = linkedEffectPool[idx].unk4;
		linkedBytes = (EffectInterpolationState *)&linkedEffectPool[entryUnk4].unk8;
		linkedIdx = linkedEffectPool[entryUnk4].unk4;

		if (entryBytes->bytes[0xC] >= (0x23 / linkedBytes->bytes[0xB])) {
			nextIdx = linkedEffectPool[linkedIdx].unk4;
			FreeFrontendTripleEffectUnit(idx, 0x95);
			idx = nextIdx;
			continue;
		}

		age = entryBytes->bytes[0xC];
		nextBytes = (EffectInterpolationState *)&linkedEffectPool[linkedIdx].unk8;

		if (age == 0) {
			nextBytes->size = (func_800038E0_44E0() % 11) + 0x3C;
		} else if (age == 1) {
			nextBytes->size += (func_800038E0_44E0() % 11) + 0xF;
		} else if (age < (7 / linkedBytes->bytes[0xB])) {
			nextBytes->size += ((func_800038E0_44E0() % 5) + 5) * linkedBytes->bytes[0xB];
		} else if (age < (0xF / linkedBytes->bytes[0xB])) {
			nextBytes->size += ((func_800038E0_44E0() % 4) + 4) * linkedBytes->bytes[0xB];
			linkedBytes->bytes[0xA] -= ((func_800038E0_44E0() % 7) + 7) * linkedBytes->bytes[0xB];
		} else if (age < (0x18 / linkedBytes->bytes[0xB])) {
			nextBytes->size += ((func_800038E0_44E0() % 4) + 3) * linkedBytes->bytes[0xB];
			linkedBytes->bytes[9] -= ((func_800038E0_44E0() % 5) + 3) * linkedBytes->bytes[0xB];
			if ((linkedBytes->bytes[0xB] * 0xF) < linkedBytes->bytes[0xA]) {
				linkedBytes->bytes[0xA] -= ((func_800038E0_44E0() % 7) + 7) * linkedBytes->bytes[0xB];
			}
		} else if (age < (0x1C / linkedBytes->bytes[0xB])) {
			nextBytes->size += ((func_800038E0_44E0() % 3) + 2) * linkedBytes->bytes[0xB];
			linkedBytes->bytes[9] -= ((func_800038E0_44E0() % 5) + 3) * linkedBytes->bytes[0xB];
			if ((linkedBytes->bytes[0xB] * 0x19) < linkedBytes->bytes[0xA]) {
				linkedBytes->bytes[0xA] -= ((func_800038E0_44E0() % 14) + 0xC) * linkedBytes->bytes[0xB];
			}
		} else {
			nextBytes->size += ((func_800038E0_44E0() % 2) + 2) * linkedBytes->bytes[0xB];
			if ((linkedBytes->bytes[0xB] * 0x19) < linkedBytes->bytes[0xA]) {
				linkedBytes->bytes[0xA] -= ((func_800038E0_44E0() % 14) + 0xC) * linkedBytes->bytes[0xB];
			}
			if ((linkedBytes->bytes[0xB] * 0x25) < linkedBytes->bytes[9]) {
				linkedBytes->bytes[9] -= ((func_800038E0_44E0() % 15) + 0x16) * linkedBytes->bytes[0xB];
			}
		}

		age = entryBytes->bytes[0xC];
		if (age < 3) {
			;
		} else {
			steps = (0x23 / linkedBytes->bytes[0xB]) - age;
			entryBytes->bytes[6] = entryBytes->bytes[6] - ((entryBytes->bytes[6] - linkedBytes->bytes[0]) / steps);
			entryBytes->bytes[7] = entryBytes->bytes[7] - ((entryBytes->bytes[7] - linkedBytes->bytes[1]) / steps);
			entryBytes->bytes[8] = entryBytes->bytes[8] - ((entryBytes->bytes[8] - linkedBytes->bytes[2]) / steps);
			entryBytes->bytes[9] = entryBytes->bytes[9] - ((entryBytes->bytes[9] - linkedBytes->bytes[3]) / steps);
			entryBytes->bytes[0xA] = entryBytes->bytes[0xA] - ((entryBytes->bytes[0xA] - linkedBytes->bytes[4]) / steps);
			entryBytes->bytes[0xB] = entryBytes->bytes[0xB] - ((entryBytes->bytes[0xB] - linkedBytes->bytes[5]) / steps);
		}

		nextBytes->bytes[2] += nextBytes->bytes[5];
		nextBytes->bytes[3] += nextBytes->bytes[6];
		nextBytes->bytes[4] += nextBytes->bytes[7];
		linkedBytes->bytes[6]++;
		if (linkedBytes->bytes[6] == 0x10) {
			linkedBytes->bytes[6] = 0;
		}

		entryBytes->bytes[0xC]++;
		idx = linkedEffectPool[linkedIdx].unk4;
	}
}

// Renders interpolated particles with camera-facing matrices and animated textures.
void func_800878A4_57D54(void) {
	s32 padScale[3];
	s32 parentIndex;
	union {
		s16 array[3];
		Unk80052B40 value;
	} scale;
	Unk80052B40 zeroVec;
	Unk80052B40 rot;
	Unk80052B40 pos;
	s32 childIndex;
	FrontendInterpolatedParticleState *particle;
	FrontendInterpolatedParticleMotion *motion;
	FrontendInterpolatedParticleShape *shape;
	s16 linkIdx;
	f32 len;

	linkIdx = D_800DE832;
	gDPPipeSync(displayListCursor++);
	gDPSetCycleType(displayListCursor++, G_CYC_2CYCLE);
	gSPClearGeometryMode(displayListCursor++, G_FOG);
	gDPPipeSync(displayListCursor++);
	gSPSetGeometryMode(displayListCursor++, G_ZBUFFER);
	gSPTexture(displayListCursor++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
	gDPSetTextureFilter(displayListCursor++, G_TF_BILERP);
	gDPSetColorDither(displayListCursor++, G_CD_MAGICSQ);
	gDPSetTexturePersp(displayListCursor++, G_TP_PERSP);
	gDPSetRenderMode(displayListCursor++, G_RM_PASS, G_RM_AA_ZB_XLU_SURF2);
	gDPSetTextureLUT(displayListCursor++, G_TT_NONE);
	gDPSetTextureLOD(displayListCursor++, G_TL_TILE);
	gDPSetCombineLERP(displayListCursor++, TEXEL0, 0, PRIMITIVE, 0, TEXEL0, 0, PRIMITIVE, 0, TEXEL0, 0, ENVIRONMENT, COMBINED, TEXEL0, 0, ENVIRONMENT, COMBINED);
	gDPPipeSync(displayListCursor++);

	while ((linkIdx != -6) && (linkIdx != -5)) {
		parentIndex = linkedEffectPool[linkIdx].unk4;
		childIndex = linkedEffectPool[parentIndex].unk4;
		particle = (FrontendInterpolatedParticleState *)&linkedEffectPool[linkIdx].unk8;
		motion = (FrontendInterpolatedParticleMotion *)&linkedEffectPool[parentIndex].unk8;
		shape = (FrontendInterpolatedParticleShape *)&linkedEffectPool[childIndex].unk8;

		scale.array[0] = scale.array[1] = scale.array[2] = (f32)linkedEffectPool[linkIdx].unk2 * (((f32)(u32)shape->size) * 0.03125) * 6.0;
		scale.value.unk0 = (f32)((((f32)(u32)shape->scale[0]) / 255.0) + 1.0) * scale.value.unk0;
		scale.value.unk2 = (f32)((((f32)(u32)shape->scale[1]) / 255.0) + 1.0) * scale.value.unk2;
		scale.value.unk4 = (f32)((((f32)(u32)shape->scale[2]) / 255.0) + 1.0) * scale.value.unk4;

		pos.unk0 = linkedEffectPool[linkIdx].unk8;
		pos.unk2 = linkedEffectPool[linkIdx].unkA;
		pos.unk4 = linkedEffectPool[linkIdx].unkC;

		len = ((D_800DE100[0] * 4.0f) - particle->position[0]) * ((D_800DE100[0] * 4.0f) - particle->position[0]);
		len += ((D_800DE100[2] * 4.0f) - particle->position[2]) * ((D_800DE100[2] * 4.0f) - particle->position[2]);
		len = sqrtf(len);

		zeroVec.unk0 = 0;
		zeroVec.unk2 = motion->rotation << 8;
		zeroVec.unk4 = 0;

		rot.unk0 = func_80003824_4424(D_800DE0F0[2], D_800DE0F0[0]) + 0x8000;
		rot.unk2Unsigned = 0x8000;
		rot.unk4 = 0x4000 - func_80003824_4424((D_800DE100[1] * 4.0f) - particle->position[1], len);

		if (shape->mode == 1) {
			scale.array[1] = scale.array[2] = scale.array[0] = (f32)linkedEffectPool[linkIdx].unk2 * (((f32)(u32)shape->size) * 0.03125) * 6.0;
			scale.array[0] = (s16)(f32)scale.array[0] + (particle->age * 0x1F4);
			scale.array[1] = (f32)scale.array[1];
			scale.array[2] = (f32)scale.array[2];

			gDPSetPrimColor(displayListCursor++, 0, 0, 255, 255, 255, motion->alpha);
			gDPPipeSync(displayListCursor++);
			gDPSetCycleType(displayListCursor++, G_CYC_1CYCLE);
			gSPClearGeometryMode(displayListCursor++, G_CULL_BACK | G_FOG | G_LIGHTING);
			gDPPipeSync(displayListCursor++);
			gSPSetGeometryMode(displayListCursor++, G_ZBUFFER);
			gSPTexture(displayListCursor++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
			gDPSetTextureFilter(displayListCursor++, G_TF_BILERP);
			gDPSetColorDither(displayListCursor++, G_CD_MAGICSQ);
			gDPSetTexturePersp(displayListCursor++, G_TP_PERSP);
			gDPSetRenderMode(displayListCursor++, G_RM_AA_ZB_XLU_SURF, G_RM_AA_ZB_XLU_SURF2);
			gDPSetTextureLUT(displayListCursor++, G_TT_NONE);
			gDPPipeSync(displayListCursor++);
			gDPLoadTextureBlock(displayListCursor++, K0_TO_PHYS(D_800A9240_796F0), G_IM_FMT_RGBA, G_IM_SIZ_16b, 32, 32, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
			gDPSetCombineLERP(displayListCursor++, 0, 0, 0, TEXEL0, PRIMITIVE, 0, TEXEL0, 0, 0, 0, 0, TEXEL0, PRIMITIVE, 0, TEXEL0, 0);
			gDPPipeSync(displayListCursor++);
			matrixCursor++;
			func_800039D0_45D0(&pos, &rot, &scale.value, matrixCursor);
			gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor), G_MTX_PUSH | G_MTX_MUL | G_MTX_MODELVIEW);
			matrixCursor++;

			matrixCursor++;
			func_800039D0_45D0(NULL, &zeroVec, NULL, matrixCursor);
			gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor), G_MTX_PUSH | G_MTX_MUL | G_MTX_MODELVIEW);
			matrixCursor++;

			gSPDisplayList(displayListCursor++, D_406BC60);
			gSPPopMatrix(displayListCursor++, G_MTX_MODELVIEW);
			gSPPopMatrix(displayListCursor++, G_MTX_MODELVIEW);

		} else {
			if (shape->mode == 2) {
				gDPSetCombineMode(displayListCursor++, G_CC_PRIMITIVE, G_CC_PRIMITIVE);
				gDPPipeSync(displayListCursor++);
			}

			if (particle->age < 3) {
				gDPSetPrimColor(displayListCursor++, 0, 0, 255, 255, 255, 255);
				gDPSetEnvColor(displayListCursor++, 255, 255, 255, 255);
			} else {
				gDPSetPrimColor(displayListCursor++, 0, 0, particle->primitiveR, particle->primitiveG, particle->primitiveB, motion->alpha);
				gDPSetEnvColor(displayListCursor++, particle->environmentR, particle->environmentG, particle->environmentB, motion->environmentAlpha);
			}

			gDPSetTextureImage(displayListCursor++, G_IM_FMT_I, G_IM_SIZ_16b, 1, K0_TO_PHYS(&D_4067B10[motion->textureFrame << 9]));
			gDPSetTile(displayListCursor++, G_IM_FMT_I, G_IM_SIZ_16b, 0, 0x0000, 4, 0,
					   G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD,
					   G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);
			gDPLoadSync(displayListCursor++);
			gDPLoadBlock(displayListCursor++, 4, 0, 0, 255, 1024);
			gDPPipeSync(displayListCursor++);
			gDPSetTile(displayListCursor++, G_IM_FMT_I, G_IM_SIZ_4b, 2, 0x0000, G_TX_RENDERTILE, 0,
					   G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD,
					   G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);
			gDPSetTileSize(displayListCursor++, G_TX_RENDERTILE, 0, 0, 31 << 2, 31 << 2);

			gDPSetTextureImage(displayListCursor++, G_IM_FMT_I, G_IM_SIZ_16b, 1, K0_TO_PHYS(&D_4069B10[motion->textureFrame << 9]));
			gDPSetTile(displayListCursor++, G_IM_FMT_I, G_IM_SIZ_16b, 0, 0x0040, 5, 0,
					   G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD,
					   G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);
			gDPLoadSync(displayListCursor++);
			gDPLoadBlock(displayListCursor++, 5, 0, 0, 255, 1024);
			gDPPipeSync(displayListCursor++);
			gDPSetTile(displayListCursor++, G_IM_FMT_I, G_IM_SIZ_4b, 2, 0x0040, 1, 0,
					   G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD,
					   G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);
			gDPSetTileSize(displayListCursor++, 1, 0, 0, 31 << 2, 31 << 2);
			matrixCursor++;
			func_800039D0_45D0(&pos, &rot, &scale.value, matrixCursor);
			gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor), G_MTX_PUSH | G_MTX_MUL | G_MTX_MODELVIEW);
			matrixCursor++;

			matrixCursor++;
			func_800039D0_45D0(NULL, &zeroVec, NULL, matrixCursor);
			gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor), G_MTX_PUSH | G_MTX_MUL | G_MTX_MODELVIEW);
			matrixCursor++;

			gSPDisplayList(displayListCursor++, D_406BC60);
			gSPPopMatrix(displayListCursor++, G_MTX_MODELVIEW);
			gSPPopMatrix(displayListCursor++, G_MTX_MODELVIEW);

		}

		linkIdx = linkedEffectPool[childIndex].unk4;
	}
}

// Spawns a solid particle with randomized motion and an optional child effect.
// US func_800885A0_58A50 (src: GUESS, high)
s16 CreateFrontendExplosionChunk(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, u16 arg5, s32 arg6, u8 arg7) {
	s32 parentIndex;
	FrontendSolidParticleState *particle;
	FrontendSolidParticleMotion *motion;
	Vec3f direction;
	s16 padRet;
	s16 ret;
	s16 padLink;
	s16 linkIdx;

	if (D_800DE824 >= 0x23) {
		return -3;
	}

	if (arg4 == -3) {
		return -3;
	}

	ret = AllocateFrontendTripleEffectUnit(0x94);
	if (ret != -3) {
		parentIndex = linkedEffectPool[ret].unk4;
		parentIndex &= -1;
		linkIdx = linkedEffectPool[parentIndex].unk4;
		linkedEffectPool[ret].unk2 = arg3 * 4;
		linkedEffectPool[ret].unk8 = arg0;
		linkedEffectPool[ret].unkA = arg1;
		linkedEffectPool[ret].unkC = arg2;

		particle = (FrontendSolidParticleState *)&linkedEffectPool[ret].unk8;
		particle->color[0] = (u8)((func_800038E0_44E0() % 80) + 20);
		particle->color[1] = (u8)((func_800038E0_44E0() % 80) + 20);
		particle->color[2] = (u8)((func_800038E0_44E0() % 80) + 20);
		((FrontendSolidParticleModel *)&linkedEffectPool[parentIndex].unk8)->displayList = arg6;

		arg5 = ((func_800038E0_44E0() % 6) + (arg5 / 7)) - 3;
		direction.x = (f32)((func_800038E0_44E0() % 20) - 10);

		parentIndex = (func_800038E0_44E0() % 6) + 6;
		if (parentIndex >= 0) {
			direction.y = (f32)((func_800038E0_44E0() % 6) + 6);
		} else {
			direction.y = (f32)(-6 - (func_800038E0_44E0() % 6));
		}

		direction.z = (f32)((func_800038E0_44E0() % 20) - 10);
		NormalizeVec3f(&direction, &direction);

		motion = (FrontendSolidParticleMotion *)(s32)&linkedEffectPool[linkIdx].unk8;
		motion->velocity[0] = (u8)((s8)((f32)(u32)arg5 * direction.x));

		motion->velocity[1] = (s16)((f32)(u32)arg5 * direction.y) >= 0 ? (s16)((f32)(u32)arg5 * direction.y) : -(s16)((f32)(u32)arg5 * direction.y);

		motion->velocity[2] = (u8)((s8)((f32)(u32)arg5 * direction.z));
		motion->rotation[0] = (u8)(func_800038E0_44E0() % 255);
		motion->rotation[1] = (u8)(func_800038E0_44E0() % 255);
		motion->rotation[2] = (u8)(func_800038E0_44E0() % 255);
		motion->angularVelocity[0] = (u8)((func_800038E0_44E0() % 20) - 10);
		motion->angularVelocity[1] = (u8)((func_800038E0_44E0() % 20) - 10);
		motion->angularVelocity[2] = (u8)((func_800038E0_44E0() % 20) - 10);

		if (arg7 == 0) {
			particle->flags = 0;
		} else {
			particle->flags = 8;
		}

		if (((u8)(func_800038E0_44E0() % 100) < 40) || (arg7 != 0)) {
			particle->flags |= 1;
		}

		if (arg7 != 0) {
			if (arg4 != -9) {
				particle->childEffect = CreateFrontendChunkTrailEffect(arg0, arg1, arg2, ret, arg4);
				if (particle->childEffect != 0xFB) {
					particle->flags |= 4;
				}
				particle->frame = 0;
			}
		} else if ((func_800038E0_44E0() % 100) >= 41) {
			particle->childEffect = CreateFrontendChunkTrailEffect(arg0, arg1, arg2, ret, arg4);
			if (particle->childEffect != 0xFC) {
				particle->flags |= 4;
			}
			particle->frame = 0;
		}

		if (arg7 == 2) {
			particle->flags |= 0x80;
		}
	}

	return ret;
}

// AI - Sets color values (from u16 args) into a particle's third linked entry
void func_80088A38_58EE8(u16 arg0, u16 arg1, u16 arg2, s16 arg3) {
	u8 *ptr;

	if (arg3 != -3) {
		ptr = (u8 *)&linkedEffectPool[linkedEffectPool[linkedEffectPool[arg3].unk4].unk4] + 8;
		ptr[3] = arg0 >> 8;
		ptr[4] = arg1 >> 8;
		ptr[5] = arg2 >> 8;
	}
}

// AI - Sets velocity offsets (s8 x,y,z) into a particle's third linked entry
void func_80088ACC_58F7C(s8 arg0, s8 arg1, s8 arg2, s16 arg3) {
	s8 *dst;

	if (arg3 != -3) {
		dst = (s8*)&linkedEffectPool[linkedEffectPool[linkedEffectPool[arg3].unk4].unk4] + 8;
		dst[0] = arg0;
		dst[1] = arg1;
		dst[2] = arg2;
	}
}

// AI - Sets alternate velocity values (s8) into a particle's third linked entry
void func_80088B54_59004(s8 arg0, s8 arg1, s8 arg2, s16 arg3) {
	s8 *dst;

	if (arg3 != -3) {
		dst = (s8*)&linkedEffectPool[linkedEffectPool[linkedEffectPool[arg3].unk4].unk4] + 8;
		dst[6] = arg0;
		dst[7] = arg1;
		dst[8] = arg2;
	}
}

// Updates solid particle motion, gravity, linked effects, and expiry.
void func_80088BDC_5908C(void) {
	s16 height;
	s16 nextIndex;
	s32 value;
	s32 motionIndex;
	s16 index;
	Unk800DE840 *entry;
	Unk800DE840 *motionNode;
	FrontendSolidParticleState *particle;
	FrontendSolidParticleMotion *motion;

	index = D_800DE826;
	if (index == -6) {
	}
	if ((index != -5) && (index != -6)) {
		s16 childFramePeriod;
		s16 impactScaleDivisor;
		s8 minVelocityY;

		minVelocityY = -0x14;
		impactScaleDivisor = 6;
		childFramePeriod = 3;
		while (1) {
			entry = &linkedEffectPool[index];
			particle = (FrontendSolidParticleState *)&entry->unk8;
			value = entry->unk4;
			motionIndex = linkedEffectPool[value].unk4;
			motionNode = &linkedEffectPool[motionIndex];
			motion = (FrontendSolidParticleMotion *)&motionNode->unk8;

			entry->unk8 += motion->velocity[0];
			entry->unkC += motion->velocity[2];
			entry->unkA += motion->velocity[1];

			if (motion->velocity[1] >= -0x13) {
				motion->velocity[1] = motion->velocity[1] - 1;
			} else {
				motion->velocity[1] = minVelocityY;
			}

			motion->rotation[0] += motion->angularVelocity[0];
			motion->rotation[1] += motion->angularVelocity[1];
			motion->rotation[2] += motion->angularVelocity[2];

			if ((particle->flags & 4) && (particle->frame == 0)) {
				SpawnFrontendChunkTrailParticle(particle->position[0], particle->position[1], particle->position[2], particle->childEffect);
			}

			particle->frame++;
			if (particle->frame == childFramePeriod) {
				particle->frame = 0;
			}

			height = particle->position[1];
			if (height <= 0) {
				value = particle->flags;
				if (value & 1) {
					func_8008EB20_5EFD0(particle->position[0], height, particle->position[2], entry->unk2 / impactScaleDivisor, 0, 0, 0);
				}

				nextIndex = motionNode->unk4;
				FreeFrontendTripleEffectUnit(index, 0x94);
				index = nextIndex;
			} else {
				index = motionNode->unk4;
			}

			if (index == -5) {
				break;
			}
			if (index == -6) {
				break;
			}
		}
	}
}

// Renders linked solid particles using their model and motion nodes.
void func_80088E18_592C8(void) {
	s16 cur;
	Unk800DE840 *entry;
	Unk800DE840 *parent;
	Unk80052B40 spC4;
	Unk80052B40 spBC;
	Unk80052B40 spB4;
	Unk800DE840 *nextLink;
	s32 parentIndex;
	s32 motionIndex;
	s32 pad4;

	cur = D_800DE826;
	while ((cur != -6) && (cur != -5)) {
		entry = &linkedEffectPool[cur];
		parentIndex = entry->unk4;
		parent = &linkedEffectPool[parentIndex];
		motionIndex = parent->unk4;
		nextLink = &linkedEffectPool[motionIndex];

		spC4.unk4 = entry->unk2; spC4.unk2 = entry->unk2; spC4.unk0 = entry->unk2;

		gDPSetPrimColor(displayListCursor++, 0, 0, entry->unkE, entry->unkF, entry->unk10, 0xFF);

		spB4.unk0 = entry->unk8;
		spB4.unk2 = entry->unkA;
		spB4.unk4 = entry->unkC;
		spBC.unk0 = ((FrontendSolidParticleMotion *)&nextLink->unk8)->rotation[0] << 8;
		spBC.unk2 = ((FrontendSolidParticleMotion *)&nextLink->unk8)->rotation[1] << 8;
		spBC.unk4 = ((FrontendSolidParticleMotion *)&nextLink->unk8)->rotation[2] << 8;

		if (!(((FrontendSolidParticleState *)&entry->unk8)->flags & 8)) {
			gDPPipeSync(displayListCursor++);
			gDPSetCycleType(displayListCursor++, G_CYC_1CYCLE);
			gDPSetTextureLUT(displayListCursor++, G_TT_NONE);
			gSPDisplayList(displayListCursor++, D_800311D0);
			gDPSetCombineMode(displayListCursor++, G_CC_PRIMITIVE, G_CC_PRIMITIVE);
			gDPSetRenderMode(displayListCursor++, G_RM_AA_ZB_OPA_SURF, G_RM_AA_ZB_OPA_SURF2);
			gSPSetGeometryMode(displayListCursor++, G_LIGHTING);
			gDPPipeSync(displayListCursor++);
		} else {
			gDPPipeSync(displayListCursor++);
			gDPSetCycleType(displayListCursor++, G_CYC_2CYCLE);
			gDPSetTextureLUT(displayListCursor++, G_TT_RGBA16);
			gDPSetRenderMode(displayListCursor++, G_RM_FOG_SHADE_A, G_RM_AA_ZB_OPA_SURF2);
			gSPSetGeometryMode(displayListCursor++, G_ZBUFFER | G_FOG | G_LIGHTING);
			gDPSetCombineMode(displayListCursor++, G_CC_SHADE, G_CC_PASS2);
			if (!(((FrontendSolidParticleState *)&entry->unk8)->flags & 0x80)) {
				gSPClearGeometryMode(displayListCursor++, G_LIGHTING);
			} else {
				gSPSetGeometryMode(displayListCursor++, G_LIGHTING);
			}
			gDPPipeSync(displayListCursor++);
		}

		func_800039D0_45D0(&spB4, &spBC, &spC4, matrixCursor);

		gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor), G_MTX_PUSH | G_MTX_MUL | G_MTX_MODELVIEW);
		matrixCursor++;

		gSPDisplayList(displayListCursor++, ((FrontendSolidParticleModel *)&parent->unk8)->displayList);

		gSPPopMatrix(displayListCursor++, G_MTX_MODELVIEW);

		cur = nextLink->unk4;
	}
}

// AI - Allocates a child particle (type 4) linked to a parent; copies template data and returns allocation ID
// US func_800891F8_596A8 (src: GUESS, high)
u8 CreateFrontendChunkTrailEffect(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4)
{
	s16 idx;
	Unk800DE840 *dst;
	Unk800DE840 *src;
	u8 *dstBytes;
	u8 *srcBytes;
	u8 allocId;
	if (arg4 == (-3))
	{
		return 0xFB;
	}
	allocId = AllocateFrontendEffect(4);
	if (allocId != 0xFB)
	{
		idx = AllocateFrontendEffectUnit(allocId);
		if (idx == 0xFB)
		{
			FreeFrontendEffect(allocId);
			allocId = 0xFB;
		}
		else
		{
			if (arg4 == (-8))
			{
				((u8 *)(&linkedEffectPool[idx]))[0xE] = 0xC8;
				((u8 *)(&linkedEffectPool[idx]))[0xF] = 0xC8;
				((u8 *)(&linkedEffectPool[idx]))[0x10] = 0xC8;
				((u8 *)(&linkedEffectPool[idx]))[0x11] = 0x64;
				((u8 *)(&linkedEffectPool[idx]))[0x12] = 0x64;
				((u8 *)(&linkedEffectPool[idx]))[0x13] = 0x64;
			}
			else
			{
				src = &linkedEffectPool[arg4];
				srcBytes = (u8 *)src;
				((u8 *)(&linkedEffectPool[idx]))[0xE] = srcBytes[0xE] ^ 0;
				((u8 *)(&linkedEffectPool[idx]))[0xF] = srcBytes[0xF];
				((u8 *)(&linkedEffectPool[idx]))[0x10] = srcBytes[0x10];
				((u8 *)(&linkedEffectPool[idx]))[0x11] = ((u8 *)(&linkedEffectPool[src->unk4]))[8];
				((u8 *)(&linkedEffectPool[idx]))[0x12] = ((u8 *)(&linkedEffectPool[src->unk4]))[9];
				((u8 *)(&linkedEffectPool[idx]))[0x13] = ((u8 *)(&linkedEffectPool[src->unk4]))[0xA];
			}
			(&linkedEffectPool[idx])->unk8 = arg0;
			(&linkedEffectPool[idx])->unkA = arg1;
			(&linkedEffectPool[idx])->unkC = arg2;
			((s16 *)(&D_800DE130[allocId]))[1] = arg3;
		}
	}
	return allocId;
}

// AI - Spawns a single child particle from a type-4 parent with randomized size and inherited colors
// US func_80089388_59838 (src: GUESS, high)
void SpawnFrontendChunkTrailParticle(s16 arg0, s16 arg1, s16 arg2, u8 arg3) {
	s16 idx;

	if (arg3 >= 0x96) {
		return;
	}
	if (arg3 == 0xFB) {
		return;
	}
	if (D_800DE130[arg3].type != 4) {
		return;
	}
	idx = AllocateFrontendEffectUnit(arg3);
	if (idx == -3) {
		return;
	}

	linkedEffectPool[idx].unk8 = arg0;
	linkedEffectPool[idx].unkA = arg1;
	linkedEffectPool[idx].unkC = arg2;
	linkedEffectPool[idx].unk2 = (func_800038E0_44E0() % 0xF) + 0x1E;
	linkedEffectPool[idx].unk11 = 0xFA;
	linkedEffectPool[idx].unkE = linkedEffectPool[D_800DE130[arg3].unk6].unkE;
	linkedEffectPool[idx].unkF = linkedEffectPool[D_800DE130[arg3].unk6].unkF;
	linkedEffectPool[idx].unk10 = linkedEffectPool[D_800DE130[arg3].unk6].unk10;
}

// Updates child colors, growth, and lifetime; removes expired particles.
// US func_800894A0_59950 (src: GUESS, high)
void UpdateFrontendChunkTrailEffect(u8 arg0) {
	EffectSlot *entry130;
	u8 *headBytes;
	FrontendChildParticleState *pos;
	s16 idx;
	u8 slot;

	slot = arg0;
	entry130 = &D_800DE130[slot];
	{
		Vec3s *srcPos;

		srcPos = (Vec3s *)&linkedEffectPool[entry130->unk2].unk8;
		idx = entry130->unk6;

		linkedEffectPool[idx].unk8 = srcPos->x;
		linkedEffectPool[idx].unkA = srcPos->y;
		linkedEffectPool[idx].unkC = srcPos->z;

		headBytes = &linkedEffectPool[idx].unk11;
		idx = linkedEffectPool[idx].unk4;
	}
	if ((idx == -5) || (idx == -6)) {
		return;
	}

	do {
		s8 steps;

		pos = (FrontendChildParticleState *)&linkedEffectPool[idx].unk8;

		if (pos->alpha < 10) {
			s16 next;

			next = linkedEffectPool[idx].unk4;
			FreeFrontendEffectUnit(idx, slot);
			if (entry130->numUints == 1) {
				FreeFrontendEffectUnit(entry130->unk6, slot);
				FreeFrontendEffect(slot);
				return;
			}
			idx = next;
		} else {
			steps = (s8)(0x23 - pos->age);
			if (steps > 0) {
				pos->color[0] = pos->color[0] - ((pos->color[0] - headBytes[0]) / steps);
				pos->color[1] = pos->color[1] - ((pos->color[1] - headBytes[1]) / steps);
				pos->color[2] = pos->color[2] - ((pos->color[2] - headBytes[2]) / steps);
			}

			pos->position[1] += (func_800038E0_44E0() % 2) + 1;
			linkedEffectPool[idx].unk2 += (func_800038E0_44E0() % 3) + 2;
			pos->age++;
			pos->alpha -= 9;

			idx = linkedEffectPool[idx].unk4;
		}
	} while ((idx != -5) && (idx != -6));
}

// AI - Renders type-1 particles: loads particle texture and renders each entry as a billboarded sprite
void func_80089764_59C14(u8 arg0) {
	s16 index;

	index = D_800DE130[arg0].unk6;

	gDPPipeSync(displayListCursor++);
	gDPSetCombineLERP(displayListCursor++, 1, 0, SHADE, 0, TEXEL0, 0, SHADE, 0, 1, 0, SHADE, 0, TEXEL0, 0, SHADE, 0);
	gDPPipeSync(displayListCursor++);
	gDPLoadTextureBlock_4b(displayListCursor++, K0_TO_PHYS(D_100E080), G_IM_FMT_I, 32, 32, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);

	D_800DE12D = 0x20;
	D_800DE12E = 0x20;
	index = linkedEffectPool[index].unk4;

	while ((index != -5) && (index != -6)) {
		D_800DE118.x = (f32)linkedEffectPool[index].unk8;
		D_800DE118.y = (f32)linkedEffectPool[index].unkA;
		D_800DE118.z = (f32)linkedEffectPool[index].unkC;
		D_800DE124 = &linkedEffectPool[index].unkE;
		D_800DE128 = (f32)linkedEffectPool[index].unk2;
		D_800DE12C = linkedEffectPool[index].unk11;
		func_8008D14C_5D5FC();
		index = linkedEffectPool[index].unk4;
	}
}

// AI - Creates a type-5 particle entry with position, color, size, and alpha
// US func_800899F0_59EA0 (src: GUESS, high)
void CreateFrontendWaterSplashEffect(s16 arg0, s16 arg1, u16 arg2, u8 arg3, u8 arg4, u8 arg5, u8 arg6) {
	s16 idx;
	u8* ptr;

	if (D_800DE818 < 0x41) {
		idx = AllocateFrontendEffectUnit(0x93);
		if (idx != -3) {
			linkedEffectPool[idx].unkA = 0;
			linkedEffectPool[idx].unk11 = 0;
			linkedEffectPool[idx].unk2 = arg2;
			linkedEffectPool[idx].unk8 = arg0;
			linkedEffectPool[idx].unkC = arg1;

			ptr = (u8*)&linkedEffectPool[idx];
			ptr[0x12] = arg6;
			ptr[0x0E] = arg3;
			ptr[0x0F] = arg4;
			ptr[0x10] = arg5;

			ptr[0x13] = arg2 / 2;
			if (!ptr[0x13]) {
				ptr[0x13] = 1;
			}
		}
	}
}

// AI - Updates type-5 particles: grows size over time and increments frame counter
// US func_80089AB4_59F64 (src: GUESS, high)
void UpdateFrontendWaterSplashEffects(void) {
	s16 idx;
	u8 *ptr;

	idx = D_800DE81A;
	while (idx != -5 && idx != -6) {
		ptr = (u8 *)&linkedEffectPool[idx] + 8;
		if (linkedEffectPool[idx].unk11 < 4) {
			linkedEffectPool[idx].unk2 += (u8)ptr[0xB];
		}
		ptr[9]++;
		idx = linkedEffectPool[idx].unk4;
	}
}

// Renders expanding ground particles as colored quads.
// US func_80089B38_59FE8 (src: GUESS, high)
void DrawFrontendWaterSplashEffects(void) {
	s16 idx;
	s16 one;
	Unk800DE840 *entry;
	s16 x0;
	s16 z0;
	s16 x1;
	s16 z1;
	s16 x2;
	s16 z2;
	s16 x3;
	s16 z3;
	s32 nextIdx;
	s16 uv;

	idx = D_800DE81A;
	gDPSetCombineLERP(displayListCursor++, 1, 0, SHADE, 0, TEXEL0, 0, SHADE, 0, 1, 0, SHADE, 0, TEXEL0, 0, SHADE, 0);
	gDPLoadTextureBlock_4b(displayListCursor++, K0_TO_PHYS(D_100E080), G_IM_FMT_I, 32, 32, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
	gDPPipeSync(displayListCursor++);

	if ((idx != -6) && (idx != -5)) {
		one = 1;
		uv = 0x800;
		do {
			gDPPipeSync(displayListCursor++);

			entry = &linkedEffectPool[idx];
			x0 = entry->unk2 + entry->unk8;
			z0 = entry->unk2 + entry->unkC;
			x1 = entry->unk8 - entry->unk2;
			z1 = entry->unk2 + entry->unkC;
			x2 = entry->unk8 - entry->unk2;
			z2 = entry->unkC - entry->unk2;
			x3 = entry->unk2 + entry->unk8;
			z3 = entry->unkC - entry->unk2;

			vertexCursor->v.ob[0] = (f32)x0;
			vertexCursor->v.ob[1] = (f32)one;
			vertexCursor->v.ob[2] = (f32)z0;
			vertexCursor->v.flag = 0;
			vertexCursor->v.tc[0] = 0;
			vertexCursor->v.tc[1] = 0;
			vertexCursor->v.cn[0] = entry->unkE;
			vertexCursor->v.cn[1] = entry->unkF;
			vertexCursor->v.cn[2] = entry->unk10;
			vertexCursor->v.cn[3] = ((FrontendGroundParticle *)entry)->opacity;
			vertexCursor++;

			vertexCursor->v.ob[0] = (f32)x1;
			vertexCursor->v.ob[1] = (f32)one;
			vertexCursor->v.ob[2] = (f32)z1;
			vertexCursor->v.flag = 0;
			vertexCursor->v.tc[0] = uv;
			vertexCursor->v.tc[1] = 0;
			vertexCursor->v.cn[0] = entry->unkE;
			vertexCursor->v.cn[1] = entry->unkF;
			vertexCursor->v.cn[2] = entry->unk10;
			vertexCursor->v.cn[3] = ((FrontendGroundParticle *)entry)->opacity;
			vertexCursor++;

			vertexCursor->v.ob[0] = (f32)x2;
			vertexCursor->v.ob[1] = (f32)one;
			vertexCursor->v.ob[2] = (f32)z2;
			vertexCursor->v.flag = 0;
			vertexCursor->v.tc[0] = uv;
			vertexCursor->v.tc[1] = uv;
			vertexCursor->v.cn[0] = entry->unkE;
			vertexCursor->v.cn[1] = entry->unkF;
			vertexCursor->v.cn[2] = entry->unk10;
			vertexCursor->v.cn[3] = ((FrontendGroundParticle *)entry)->opacity;
			vertexCursor++;

			vertexCursor->v.ob[0] = (f32)x3;
			vertexCursor->v.ob[1] = (f32)one;
			vertexCursor->v.ob[2] = (f32)z3;
			vertexCursor->v.flag = 0;
			vertexCursor->v.tc[0] = 0;
			vertexCursor->v.tc[1] = uv;
			vertexCursor->v.cn[0] = entry->unkE;
			vertexCursor->v.cn[1] = entry->unkF;
			vertexCursor->v.cn[2] = entry->unk10;
			vertexCursor->v.cn[3] = ((FrontendGroundParticle *)entry)->opacity;
			vertexCursor++;

			gSPVertex(displayListCursor++, K0_TO_PHYS(vertexCursor - 4), 4, 0);
			gSP1Quadrangle(displayListCursor++, 0, 1, 2, 3, 0);

			nextIdx = entry->unk4;
			nextIdx &= -1;
		} while ((nextIdx != -6) && (idx = nextIdx, nextIdx != -5));
	}

	gDPPipeSync(displayListCursor++);
	gDPSetCycleType(displayListCursor++, G_CYC_2CYCLE);
	gSPSetGeometryMode(displayListCursor++, G_FOG);
	gDPPipeSync(displayListCursor++);
}

// Spawns a child particle with transformed and randomized velocity.
void func_8008A094_5A544(u8 arg0) {
	s32 headIndex;
	s16 index;
	s16 templateIndex;
	JetStreamParticleState *particle;
	FrontendSpurtEmitterState *emitter;
	Vec3f base;
	Vec3f random;
	Unk800DE840 *head[2];

	headIndex = D_800DE130[arg0].unk6;
	headIndex &= -1;
	templateIndex = linkedEffectPool[headIndex].unk4;
	head[0] = &linkedEffectPool[headIndex];
	index = AllocateFrontendEffectUnit(arg0);
	if (index == -3) {
		return;
	}

	particle = (JetStreamParticleState *)&head[0]->unk8;
	linkedEffectPool[index].unk8 = particle->position[0];
	linkedEffectPool[index].unkA = particle->position[1];
	linkedEffectPool[index].unkC = particle->position[2];

	emitter = (FrontendSpurtEmitterState *)&linkedEffectPool[(&templateIndex)[0]].unk8;
	linkedEffectPool[index].unk11 = emitter->alpha;
	linkedEffectPool[index].unk2 = head[0]->unk2 + (func_800038E0_44E0() % (head[0]->unk2 * 2));

	base.x = emitter->velocity[0];
	base.y = emitter->velocity[1];
	base.z = emitter->velocity[2];
	NormalizeVec3f(&base, &base);

	random.x = (f32)((f64)(f32)(func_800038E0_44E0() % emitter->spread) / 255.0);
	if ((func_800038E0_44E0() % 21) < 10) {
		random.x = 0.0f - random.x;
	}
	random.x += base.x;

	random.y = (f32)((f64)(f32)(func_800038E0_44E0() % emitter->spread) / 255.0);
	if ((func_800038E0_44E0() % 21) < 10) {
		random.y = 0.0f - random.y;
	}
	random.y += base.y;

	random.z = (f32)((f64)(f32)(func_800038E0_44E0() % emitter->spread) / 255.0);
	if ((func_800038E0_44E0() % 21) < 10) {
		random.z = 0.0f - random.z;
	}
	random.z += base.z;

	particle = (JetStreamParticleState *)&linkedEffectPool[index].unk8;
	NormalizeVec3f(&random, &random);
	particle->velocity[0] = (emitter->size / 4) * random.x;
	particle->velocity[1] = (emitter->size / 4) * random.y;
	particle->velocity[2] = (emitter->size / 4) * random.z;
}

// Creates an emitter and initializes its visual and control nodes.
// US func_8008A460_5A910 (src: GUESS, high)
u8 CreateFrontendSpurtEffect(s16 arg0, s16 arg1, s16 arg2, s8 arg3, s8 arg4, s8 arg5, u8 arg6, u16 arg7, u8 arg8, u8 arg9, u8 arg10, u8 arg11, u8 arg12, u8 arg13, u8 arg14) {
	s16 idx;
	s32 nextIdx;
	Unk800DE840 *entry;
	Unk800DE840 *next;
	FrontendSpurtVisualState *visual;
	FrontendSpurtEmitterState *emitter;
	s16 temp;
	u8 slot;

	slot = AllocateFrontendEffect(6);
	if (slot != 0xFB) {
		idx = AllocateFrontendDoubleEffectUnit(slot);
		if (idx == -3) {
			FreeFrontendEffect(slot);
			return 0xFB;
		}

		entry = &linkedEffectPool[idx];
		entry->unk2 = arg7;
		entry->unk8 = arg0;
		entry->unkA = arg1;
		entry->unkC = arg2;

		nextIdx = entry->unk4;
		next = &linkedEffectPool[nextIdx];
		emitter = (FrontendSpurtEmitterState *)&next->unk8;
		emitter->velocity[0] = arg3;
		emitter->velocity[1] = arg4;
		emitter->velocity[2] = arg5;
		emitter->size = arg6;
		emitter->spread = arg9;

		entry->unkE = arg10;
		entry->unkF = arg11;
		entry->unk10 = arg12;
		((FrontendSpurtVisualState *)&entry->unk8)->mode = arg14;

		visual = (FrontendSpurtVisualState *)&entry->unk8;
		temp = arg10 - 0x78;
		if (temp < 0) {
			temp = 0;
		}
		visual->visual.shadowColor[0] = temp;

		temp = arg11 - 0x78;
		if (temp < 0) {
			temp = 0;
		}
		visual->visual.shadowColor[1] = temp;

		temp = arg12 - 0x78;
		if (temp < 0) {
			temp = 0;
		}
		visual->visual.shadowColor[2] = temp;

		emitter->alpha = arg13;

		if (arg8 >= 0x97) {
			arg8 = 0x96;
		} else if (arg8 == 0) {
			arg8 = 1;
		}
		emitter->remaining = arg8;
		emitter->delay = 0;
	}

	return slot;
}

// Updates the emitter's children, applies gravity, and spawns new particles.
// US func_8008A5F8_5AAA8 (src: GUESS, high)
void UpdateFrontendSpurtEffect(u8 arg0) {
	s16 headIdx;
	s16 templateIdx;
	s16 idx;
	s16 nextIdx;
	JetStreamParticleState *particle;
	FrontendSpurtVisualState *visual;
	FrontendSpurtEmitterState *emitter;
	u8 count;
	u8 i;
	u8 effectId;

	effectId = arg0;
	headIdx = D_800DE130[effectId].unk6;
	templateIdx = linkedEffectPool[headIdx].unk4;
	idx = linkedEffectPool[templateIdx].unk4;

	if ((idx != -5) && (idx != -6)) {
		do {
			((FrontendJetStreamNode *)&linkedEffectPool[idx])->particle.position[0] += ((FrontendJetStreamNode *)&linkedEffectPool[idx])->particle.velocity[0];
			((FrontendJetStreamNode *)&linkedEffectPool[idx])->particle.position[2] += ((FrontendJetStreamNode *)&linkedEffectPool[idx])->particle.velocity[2];
			((FrontendJetStreamNode *)&linkedEffectPool[idx])->particle.position[1] += ((FrontendJetStreamNode *)&linkedEffectPool[idx])->particle.velocity[1];
			particle = &((FrontendJetStreamNode *)&linkedEffectPool[idx])->particle;

			if (D_800DE0B6 == 0) {
				visual = (FrontendSpurtVisualState *)&linkedEffectPool[headIdx].unk8;
				if (particle->velocity[1] >= -0x31) {
					particle->velocity[1]--;
				} else {
					particle->velocity[1] = -0x32;
				}

				if ((visual->mode == 0) && (particle->position[1] <= 0)) {
					CreateFrontendWaterSplashEffect(particle->position[0], particle->position[2], ((FrontendJetStreamNode *)&linkedEffectPool[idx])->size, visual->visual.color[0], visual->visual.color[1], visual->visual.color[2], particle->opacity);
					if ((D_800DE130[effectId].numUints < 4) && (((FrontendSpurtEmitterState *)&linkedEffectPool[templateIdx].unk8)->remaining == 0)) {
						FreeAllFrontendEffectUnits(effectId);
						FreeFrontendEffect(effectId);
						return;
					}
					nextIdx = linkedEffectPool[idx].unk4;
					FreeFrontendEffectUnit(idx, effectId);
					idx = nextIdx;
				} else if ((visual->mode == 1) && (particle->position[1] < -0x1F3)) {
					if ((D_800DE130[effectId].numUints < 4) && (((FrontendSpurtEmitterState *)&linkedEffectPool[templateIdx].unk8)->remaining == 0)) {
						FreeAllFrontendEffectUnits(effectId);
						FreeFrontendEffect(effectId);
						return;
					}
					nextIdx = linkedEffectPool[idx].unk4;
					FreeFrontendEffectUnit(idx, effectId);
					idx = nextIdx;
				} else {
					idx = linkedEffectPool[idx].unk4;
				}
			} else {
				idx = linkedEffectPool[idx].unk4;
			}
		} while ((idx != -5) && (idx != -6));
	}

	emitter = (FrontendSpurtEmitterState *)&linkedEffectPool[templateIdx].unk8;
	if (D_800DE0B6 == 1) {
		if ((func_800038E0_44E0() % 8) == 1) {
			func_8008A094_5A544(effectId);
		}
	} else {
		if (emitter->delay > 0) {
			emitter->delay--;
			return;
		}

		count = (func_800038E0_44E0() % 3) + 2;
		for (i = 0; i < count; i++) {
			if (emitter->remaining > 0) {
				func_8008A094_5A544(effectId);
				emitter->remaining--;
			}
		}
	}
}

// Renders billboard particles with primitive and environment colors.
void func_8008A928_5ADD8(u8 arg0) {
	Gfx *gfx;
	Unk800DE840 *entry;
	FrontendBillboardParticle *first;
	EffectEmitterColorState *colors;
	s16 idx;
	s16 headerIdx;
	s16 firstIdx;
	f32 x;
	f32 y;
	f32 z;
	f32 dx0;
	f32 dy0;
	f32 dz0;
	f32 dx1;
	f32 dy1;
	f32 dz1;

	headerIdx = D_800DE130[arg0].unk6;
	firstIdx = linkedEffectPool[headerIdx].unk4;
	entry = &linkedEffectPool[headerIdx];
	first = (FrontendBillboardParticle *)&linkedEffectPool[firstIdx];
	idx = first->next;

	if (first->delay <= 0) {

		gDPPipeSync(displayListCursor++);
		gDPSetCombineLERP(displayListCursor++, PRIMITIVE, ENVIRONMENT, TEXEL0, ENVIRONMENT, PRIMITIVE, 0, TEXEL0, 0,
							 PRIMITIVE, ENVIRONMENT, TEXEL0, ENVIRONMENT, PRIMITIVE, 0, TEXEL0, 0);
		gDPLoadTextureBlock(displayListCursor++, K0_TO_PHYS(D_100D700), G_IM_FMT_IA, G_IM_SIZ_8b, 16, 16, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
		gDPPipeSync(displayListCursor++);

		colors = (EffectEmitterColorState *)&entry->unk8;

		while ((idx != -6) && (idx != -5)) {
			FrontendBillboardParticle *cur = (FrontendBillboardParticle *)&linkedEffectPool[idx];

			{
				gfx = displayListCursor++;
				gfx->words.w0 = _SHIFTL(G_SETPRIMCOLOR, 24, 8);
				gfx->words.w1 = _SHIFTL(colors->primitiveChannels[1], 16, 8) |
					_SHIFTL(colors->primitiveChannels[2], 8, 8) |
					_SHIFTL(colors->primitiveChannels[0], 24, 8) |
					_SHIFTL(cur->alpha, 0, 8);
			}
			{
				gfx = displayListCursor++;
				gfx->words.w0 = _SHIFTL(G_SETENVCOLOR, 24, 8);
				gfx->words.w1 = _SHIFTL(colors->environmentChannels[1], 16, 8) |
					_SHIFTL(colors->environmentChannels[2], 8, 8) |
					_SHIFTL(colors->environmentChannels[0], 24, 8) |
					_SHIFTL(cur->alpha, 0, 8);
			}
			gDPPipeSync(displayListCursor++);

			x = linkedEffectPool[idx].unk8;
			y = linkedEffectPool[idx].unkA;
			z = linkedEffectPool[idx].unkC;
			dx0 = cur->scale * D_800DE0C0.up.x;
			dy0 = cur->scale * D_800DE0C0.up.y;
			dz0 = cur->scale * D_800DE0C0.up.z;
			dx1 = cur->scale * D_800DE0C0.right.x;
			dy1 = cur->scale * D_800DE0C0.right.y;
			dz1 = cur->scale * D_800DE0C0.right.z;

			vertexCursor->v.ob[0] = x + dx0; vertexCursor->v.ob[1] = y + dy0; vertexCursor->v.ob[2] = z + dz0; vertexCursor->v.flag = 0;
			vertexCursor->v.tc[0] = 0;
			vertexCursor->v.tc[1] = 0;
			vertexCursor->v.cn[0] = 0;
			vertexCursor->v.cn[1] = 0;
			vertexCursor->v.cn[2] = 0;
			vertexCursor->v.cn[3] = 0;

			vertexCursor++;
			vertexCursor->v.ob[0] = x + dx1; vertexCursor->v.ob[1] = y + dy1; vertexCursor->v.ob[2] = z + dz1; vertexCursor->v.flag = 0;
			vertexCursor->v.tc[0] = 0x400;
			vertexCursor->v.tc[1] = 0;
			vertexCursor->v.cn[0] = 0;
			vertexCursor->v.cn[1] = 0;
			vertexCursor->v.cn[2] = 0;
			vertexCursor->v.cn[3] = 0;

			vertexCursor++;
			vertexCursor->v.ob[0] = x - dx0; vertexCursor->v.ob[1] = y - dy0; vertexCursor->v.ob[2] = z - dz0; vertexCursor->v.flag = 0;
			vertexCursor->v.tc[0] = 0x400;
			vertexCursor->v.tc[1] = 0x400;
			vertexCursor->v.cn[0] = 0;
			vertexCursor->v.cn[1] = 0;
			vertexCursor->v.cn[2] = 0;
			vertexCursor->v.cn[3] = 0;

			vertexCursor++;
			vertexCursor->v.ob[0] = x - dx1; vertexCursor->v.ob[1] = y - dy1; vertexCursor->v.ob[2] = z - dz1; vertexCursor->v.flag = 0;
			vertexCursor->v.tc[0] = 0;
			vertexCursor->v.tc[1] = 0x400;
			vertexCursor->v.cn[0] = 0;
			vertexCursor->v.cn[1] = 0;
			vertexCursor->v.cn[2] = 0;
			vertexCursor->v.cn[3] = 0;

			vertexCursor++;
			gSPVertex(displayListCursor++, K0_TO_PHYS(vertexCursor - 4), 4, 0);
			gSP2Triangles(displayListCursor++, 0, 1, 3, 0, 3, 1, 2, 0);
			gDPPipeSync(displayListCursor++);

			idx = linkedEffectPool[idx].unk4;
		}
	}
}

void func_8008AEC8_5B378(u8 arg0) {
	s16 srcIdx;
	s32 pad;
	s16 dstIdx;
	Unk8008B264NodeSub *destination;
	Frontend52690Unk8Motion *source;

	srcIdx = D_800DE130[arg0].unk6;
	dstIdx = AllocateFrontendEffectUnit(arg0);
	if (dstIdx != -3) {
		destination = (Unk8008B264NodeSub *)(s32)&linkedEffectPool[dstIdx].unk8;
		linkedEffectPool[dstIdx].unk2 = (func_800038E0_44E0() % 0x1C) + 0x1C;
		source = (Frontend52690Unk8Motion *)(s32)&linkedEffectPool[srcIdx].unk8;
		destination->unk6 = D_800AA640_7AAF0[source->unkA][0];
		destination->unk7 = D_800AA640_7AAF0[source->unkA][1];
		destination->unk8 = D_800AA640_7AAF0[source->unkA][2];
		destination->unk9 = 0x8C;
		destination->unk0 = source->unk0;
		destination->unk2 = source->unk2;
		destination->unk4 = source->unk4;
		destination->unkA = (func_800038E0_44E0() % 4) + source->unk6 - 2;
		destination->unkB = (func_800038E0_44E0() % 4) + source->unk7 - 2;
		destination->unkC = (func_800038E0_44E0() % 4) + source->unk8 - 2;
		destination->unkD = 0;
	}
}

// AI - Allocates a type-7 particle entry with position, color, and size
// US func_8008B08C_5B53C (src: GUESS, high)
u8 CreateFrontendJetStreamEffect(s16 arg0, s16 arg1, s16 arg2, s8 arg3, s8 arg4, s8 arg5,u8 arg6) {
	s16 idx;
	s32 new_var;
	u8 allocId;
	allocId = AllocateFrontendEffect(7);
	if (allocId != 0xFB) {
		idx = AllocateFrontendEffectUnit(allocId);
		if (idx == (-3)) {
			FreeFrontendEffect(allocId);
			return 0xFB;
		}
		linkedEffectPool[idx].unk8 = arg0;
		linkedEffectPool[idx].unkA = arg1;
		linkedEffectPool[idx].unkC = arg2;
		linkedEffectPool[idx].unkE = arg3;
		linkedEffectPool[idx].unkF = arg4;
		linkedEffectPool[idx].unk10 = arg5;
		linkedEffectPool[idx].unk11 = 1;
		*((u8 *)(&linkedEffectPool[idx].unk12)) = arg6;
	}
	return allocId;
}

// AI - Sets the 3D position of a type-7 particle
// US func_8008B148_5B5F8 (src: GUESS, high)
void UpdateFrontendJetStreamEffect(s16 arg0, s16 arg1, s16 arg2, u8 arg3) {
	s16 idx = D_800DE130[arg3].unk6;
	linkedEffectPool[idx].unk8 = arg0;
	linkedEffectPool[idx].unkA = arg1;
	linkedEffectPool[idx].unkC = arg2;
}

// AI - Controls type-7 particle lifecycle: stop updates or free entirely
// US func_8008B19C_5B64C (src: GUESS, high)
void StopFrontendJetStreamEffect(u8 arg0, u8 arg1) {
	EffectSlot *entry;

	if (arg0 < 0x96) {
		entry = &D_800DE130[arg0];
		if (entry->type == 7) {
			if (arg1 == 0) {
				if (entry->numUints < 2) {
					FreeAllFrontendEffectUnits(arg0);
					FreeFrontendEffect(arg0);
					return;
				}
				linkedEffectPool[entry->unk6].unk11 = 0;
			} else if (arg1 == 1) {
				FreeAllFrontendEffectUnits(arg0);
				FreeFrontendEffect(arg0);
			}
		}
	}
}

void func_8008B264_5B714(u8 arg0) {
	u8 id;
	s16 idx;
	s16 nextIdx;
	EffectSlot *entry;
	Unk800DE840 *node;
	Unk8008B264NodeSub *nodeSub;

	id = arg0;
	entry = &D_800DE130[id];
	idx = entry->unk6;
	idx = linkedEffectPool[idx].unk4;

	while ((idx != -5) && (idx != -6)) {
		node = &linkedEffectPool[idx];
		nodeSub = (Unk8008B264NodeSub *)&node->unk8;

		if (node->unk11 < 0xB) {
			if ((entry->numUints < 3) && (linkedEffectPool[entry->unk6].unk11 == 0)) {
				FreeAllFrontendEffectUnits(id);
				FreeFrontendEffect(id);
				return;
			}

			nextIdx = node->unk4;
			FreeFrontendEffectUnit(idx, id);
			idx = nextIdx;
		} else {
			if (nodeSub->unkD == 0) {
				nodeSub->unk9 = (nodeSub->unk9 - (func_800038E0_44E0() % 5)) - 5;
				node->unk2 += (func_800038E0_44E0() % 3) + 3;
			} else {
				nodeSub->unk9 = (nodeSub->unk9 - (func_800038E0_44E0() % 5)) - 5;
				node->unk2 += (func_800038E0_44E0() % 5) + 5;
			}

			nodeSub->unk0 += nodeSub->unkA;
			nodeSub->unk2 += nodeSub->unkB;
			nodeSub->unk4 += nodeSub->unkC;
			nodeSub->unk6--;
			nodeSub->unk7--;
			nodeSub->unk8--;
			idx = linkedEffectPool[idx].unk4;
		}
	}

	if (linkedEffectPool[entry->unk6].unk11 == 1) {
		func_8008AEC8_5B378(id);
	}
}

// AI - Renders type-4 particles as billboarded sprites with loaded texture
void func_8008B534_5B9E4(u8 arg0) {
	s16 index;

	index = D_800DE130[arg0].unk6;
	index = linkedEffectPool[index].unk4;

	gDPPipeSync(displayListCursor++);
	gDPSetCombineLERP(displayListCursor++, 1, 0, SHADE, 0, TEXEL0, 0, SHADE, 0, 1, 0, SHADE, 0, TEXEL0, 0, SHADE, 0);
	gDPPipeSync(displayListCursor++);
	gDPLoadTextureBlock_4b(displayListCursor++, K0_TO_PHYS(D_100E080), G_IM_FMT_I, 32, 32, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);

	D_800DE12D = 0x20;
	D_800DE12E = 0x20;

	while ((index != -5) && (index != -6)) {
		D_800DE118.x = (f32)linkedEffectPool[index].unk8;
		D_800DE118.y = (f32)linkedEffectPool[index].unkA;
		D_800DE118.z = (f32)linkedEffectPool[index].unkC;
		D_800DE124 = &linkedEffectPool[index].unkE;
		D_800DE128 = (f32)linkedEffectPool[index].unk2;
		D_800DE12C = linkedEffectPool[index].unk11;
		func_8008D14C_5D5FC();
		index = linkedEffectPool[index].unk4;
	}
}

// US func_8008B7BC_5BC6C (src: GUESS, high)
u8 CreateFrontendLightningEffect(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6) {
	s32 pad0;
	s32 pad1;
	Vec3s delta;
	Vec3s step;
	u8 effectId;
	u8 initialCount;
	s16 idx;
	u8 stepCount;
	u8 i;
	Frontend52690LineParticle *entry;

	effectId = AllocateFrontendEffect(9);
	if (effectId != 0xFB) {
		delta.x = arg3 - arg0;
		delta.y = arg4 - arg1;
		delta.z = arg5 - arg2;

		initialCount = sqrtf((delta.x * delta.x) + (delta.y * delta.y) + (delta.z * delta.z)) / 100.0f;
		stepCount = initialCount;

		if (stepCount < 2) {
			stepCount = 2;
		}
		if (stepCount >= 0x10) {
			stepCount = 0xF;
		}
		if (D_800DE0B6 == 1) {
			stepCount = 1;
		}

		step.x = delta.x / stepCount;
		step.y = delta.y / stepCount;
		step.z = delta.z / stepCount;

		for (i = 0; i <= stepCount; i++) {
			idx = AllocateFrontendEffectUnit(effectId);
			if (idx == -3) {
				FreeAllFrontendEffectUnits(effectId);
				FreeFrontendEffect(effectId);
				return 0xFB;
			}

			entry = (Frontend52690LineParticle *)&linkedEffectPool[idx];
			if (linkedEffectPool[idx].unk0) {}
			entry->duration = arg6;
			entry->position[0] = arg0 + (step.x * i);
			entry->position[1] = arg1 + (step.y * i);
			entry->position[2] = arg2 + (step.z * i);
		}
	}

	return effectId;
}

// AI - Frees a type-9 particle effect
// US func_8008BAD8_5BF88 (src: GUESS, high)
void KillFrontendLightningEffect(u8 arg0) {
	if (arg0 != 0xFB && D_800DE130[arg0].type == 9) {
		FreeAllFrontendEffectUnits(arg0);
		FreeFrontendEffect(arg0);
	}
}

// AI - Updates type-8 particles: decrements lifespan timer, frees when expired
// US func_8008BB38_5BFE8 (src: GUESS, high)
void UpdateFrontendLightningEffect(u8 arg0) {
	s16 idx;
	s16 *ptrA1;
	s16 *ptrA0;

	idx = D_800DE130[arg0].unk6;
	if (idx == -5) return;
	if (idx == -6) return;

	do {
		ptrA0 = (s16 *)((u8 *)&linkedEffectPool[idx] + 8);
		ptrA1 = ptrA0;

		if (*(s16 *)&linkedEffectPool[idx].unkE == -1) {
			idx = linkedEffectPool[idx].unk4;
		} else {
			if (ptrA1[3] == 0) {
				FreeAllFrontendEffectUnits(arg0);
				FreeFrontendEffect(arg0);
				return;
			}
			ptrA0[3]--;
			idx = linkedEffectPool[idx].unk4;
		}
		if (idx == -5) return;
	} while (idx != -6);
}

// Renders ribbon segments between sequential particles with fading alpha.
// US func_8008BC00_5C0B0 (src: GUESS, high)
void DrawFrontendLightningEffect(u8 arg0) {
	f32 spread;
	f32 curZ;
	f32 curY;
	f32 curX;
	f32 curZ2;
	f32 curY2;
	f32 curX2;
	s16 idx;
	s32 nextIdx;
	u8 texFrame;
	u8 colR;
	u8 colG;
	u8 colB;
	f32 nextX;
	f32 nextY;
	f32 nextZ;
	f32 nextX2;
	f32 nextY2;
	f32 nextZ2;
	Unk8008C7E4Sub *entry;
	idx = D_800DE130[arg0].unk6;

	gDPPipeSync(displayListCursor++);
	gDPSetCombineLERP(displayListCursor++, 1, 0, SHADE, 0, TEXEL0, 0, SHADE, 0, 1, 0, SHADE, 0, TEXEL0, 0, SHADE, 0);
	gDPPipeSync(displayListCursor++);

	texFrame = func_800038E0_44E0() % 6;
	if (texFrame == 1) {
		colR = 0xC8;
		colG = 0xFF;
		colB = 0xC8;
	} else if (texFrame == 2) {
		colR = 0xC8;
		colG = 0xC8;
		colB = 0xFF;
	} else {
		colR = 0xFF;
		colG = 0xFF;
		colB = 0xFF;
	}

	if ((idx != -5) && (idx != -6)) {
		entry = (Unk8008C7E4Sub *)&linkedEffectPool[idx].unk8;
		if (D_800DE0B6 == 1) {
			spread = (((func_800038E0_44E0() % 4) * 2) + 0x14);
			curX = entry->unk0 + spread; curX2 = entry->unk0 - spread;

			spread = (((func_800038E0_44E0() % 4) * 2) + 0x14);
			curY = entry->unk2 + spread;
			curY2 = entry->unk2 - spread;

			spread = (((func_800038E0_44E0() % 4) * 2) + 0x14);
			curZ = entry->unk4 + spread;
			curZ2 = entry->unk4 - spread;
		} else {
			spread = (((func_800038E0_44E0() % 5) * 4) + 0x14);
			if ((func_800038E0_44E0() % 0xB) < 6) {
				spread = 0.0f - spread;
			}
			curX = entry->unk0 + spread; curX2 = entry->unk0 - spread;

			spread = (((func_800038E0_44E0() % 5) * 4) + 0x14);
			if ((func_800038E0_44E0() % 0xB) < 6) {
				spread = 0.0f - spread;
			}
			curY = entry->unk2 + spread;
			curY2 = entry->unk2 - spread;

			spread = (((func_800038E0_44E0() % 5) * 4) + 0x14);
			if ((func_800038E0_44E0() % 0xB) < 6) {
				spread = 0.0f - spread;
			}
			curZ = entry->unk4 + spread;
			curZ2 = entry->unk4 - spread;
		}
	}

	if ((idx != -5) && (idx != -6)) {
		do {
			nextIdx = linkedEffectPool[idx].unk4;
			if (nextIdx != -5) {
				gDPPipeSync(displayListCursor++);

				if (D_800DE0B6 == 1) {
					texFrame = 0;
				} else {
					texFrame = func_800038E0_44E0() % 4;
				}

				gDPLoadTextureBlock_4b(displayListCursor++, K0_TO_PHYS(&D_100B4F0[texFrame << 9]), G_IM_FMT_I, 32, 32, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);

				gDPPipeSync(displayListCursor++);

				vertexCursor->v.ob[0] = curX;
				vertexCursor->v.ob[1] = curY;
				vertexCursor->v.ob[2] = curZ;
				vertexCursor->v.flag = 0;
				vertexCursor->v.tc[0] = 0;
				vertexCursor->v.tc[1] = 0;
				vertexCursor->v.cn[0] = colR;
				vertexCursor->v.cn[1] = colG;
				vertexCursor->v.cn[2] = colB;
				vertexCursor->v.cn[3] = 0xFF;

				vertexCursor++;
				vertexCursor->v.ob[0] = curX2;
				vertexCursor->v.ob[1] = curY2;
				vertexCursor->v.ob[2] = curZ2;
				vertexCursor->v.flag = 0;
				vertexCursor->v.tc[0] = 0;
				vertexCursor->v.tc[1] = 0x800;
				vertexCursor->v.cn[0] = colR;
				vertexCursor->v.cn[1] = colG;
				vertexCursor->v.cn[2] = colB;
				vertexCursor->v.cn[3] = 0xFF;

				vertexCursor++;

				entry = (Unk8008C7E4Sub *)&linkedEffectPool[nextIdx].unk8;
				if (D_800DE0B6 == 1) {
					spread = (((func_800038E0_44E0() % 4) * 2) + 0x14);
					nextX = entry->unk0 + spread;
					nextX2 = entry->unk0 - spread;

					spread = (((func_800038E0_44E0() % 4) * 2) + 0x14);
					nextY = entry->unk2 + spread;
					nextY2 = entry->unk2 - spread;

					spread = (((func_800038E0_44E0() % 4) * 2) + 0x14);
					nextZ = entry->unk4 + spread;
					nextZ2 = entry->unk4 - spread;
				} else {

					spread = (((func_800038E0_44E0() % 5) * 4) + 0x14);
					if ((func_800038E0_44E0() % 0xB) < 6) {
						spread = 0.0f - spread;
					}
					nextX = entry->unk0 + spread;
					nextX2 = entry->unk0 - spread;

					spread = (((func_800038E0_44E0() % 5) * 4) + 0x14);
					if ((func_800038E0_44E0() % 0xB) < 6) {
						spread = 0.0f - spread;
					}
					nextY = entry->unk2 + spread;
					nextY2 = entry->unk2 - spread;

					spread = (((func_800038E0_44E0() % 5) * 4) + 0x14);
					if ((func_800038E0_44E0() % 0xB) < 6) {
						spread = 0.0f - spread;
					}
					nextZ = entry->unk4 + spread;
					nextZ2 = entry->unk4 - spread;
				}

				if (D_800DE0B6 == 1) {
					vertexCursor->v.ob[0] = nextX;
					vertexCursor->v.ob[1] = nextY;
					vertexCursor->v.ob[2] = nextZ;
					vertexCursor->v.flag = 0;
					vertexCursor->v.tc[0] = 0x800;
					vertexCursor->v.tc[1] = 0x800;
					vertexCursor->v.cn[0] = colR;
					vertexCursor->v.cn[1] = colG;
					vertexCursor->v.cn[2] = colB;
					vertexCursor->v.cn[3] = 0x32;

					vertexCursor++;
					vertexCursor->v.ob[0] = nextX2;
					vertexCursor->v.ob[1] = nextY2;
					vertexCursor->v.ob[2] = nextZ2;
					vertexCursor->v.flag = 0;
					vertexCursor->v.tc[0] = 0x800;
					vertexCursor->v.tc[1] = 0;
					vertexCursor->v.cn[0] = colR;
					vertexCursor->v.cn[1] = colG;
					vertexCursor->v.cn[2] = colB;
					vertexCursor->v.cn[3] = 0x32;

					vertexCursor++;

				} else {
					vertexCursor->v.ob[0] = nextX;
					vertexCursor->v.ob[1] = nextY;
					vertexCursor->v.ob[2] = nextZ;
					vertexCursor->v.flag = 0;
					vertexCursor->v.tc[0] = 0x800;
					vertexCursor->v.tc[1] = 0x800;
					vertexCursor->v.cn[0] = colR;
					vertexCursor->v.cn[1] = colG;
					vertexCursor->v.cn[2] = colB;
					vertexCursor->v.cn[3] = 0x32;

					vertexCursor++;
					vertexCursor->v.ob[0] = nextX2;
					vertexCursor->v.ob[1] = nextY2;
					vertexCursor->v.ob[2] = nextZ2;
					vertexCursor->v.flag = 0;
					vertexCursor->v.tc[0] = 0x800;
					vertexCursor->v.tc[1] = 0;
					vertexCursor->v.cn[0] = colR;
					vertexCursor->v.cn[1] = colG;
					vertexCursor->v.cn[2] = colB;
					vertexCursor->v.cn[3] = 0x32;

					vertexCursor++;

				}
				curX2 = nextX;
				gSPVertex(displayListCursor++, K0_TO_PHYS(vertexCursor - 4), 4, 0);
				gSP2Triangles(displayListCursor++, 0, 1, 3, 0, 2, 3, 1, 0);

				curY2 = nextY;
				curZ2 = nextZ;
				curX = nextX2;
				curY = nextY2;
				curZ = nextZ2;
				(void)0;
			}

			idx = nextIdx;
		} while ((nextIdx != -5) && (idx != -6));
	}
}

// AI - Creates a type-9 trail entry with position, color, and velocity
void func_8008C73C_5CBEC(s16 arg0, s16 arg1, s16 arg2, u8 arg3, u8 arg4, u8 arg5, s16 arg6, s16 arg7, s16 arg8, u8 arg9) {
	s32 idx;

	idx = AllocateFrontendEffectUnit(0x92);
	if (idx != -3) {
		linkedEffectPool[idx].unk8 = arg0;
		linkedEffectPool[idx].unkA = arg1;
		linkedEffectPool[idx].unkC = arg2;
		linkedEffectPool[idx].unk12 = arg6;
		linkedEffectPool[idx].unk14 = arg7;
		linkedEffectPool[idx].unk16 = arg8;
		linkedEffectPool[idx].unk2 = 0xF;
		linkedEffectPool[idx].unkE = arg3;
		linkedEffectPool[idx].unkF = arg4;
		linkedEffectPool[idx].unk10 = arg5;
		linkedEffectPool[idx].unk18 = arg9;
	}
}

// AI - Updates type-9 particles: applies velocity, frees when timer expires
void func_8008C7E4_5CC94(void) {
	s16 var_s0;
	s16 var_s1;
	Unk8008C7E4Sub *temp_v0;

	var_s0 = D_800DE80E;
	if ((var_s0 != -5) && (var_s0 != -6)) {
		do {
			temp_v0 = (Unk8008C7E4Sub *)((u8 *)&linkedEffectPool[var_s0] + 8);

			if ((s32) linkedEffectPool[var_s0].unk18 > 0) {
				temp_v0->unk10--;
				temp_v0->unk0 = temp_v0->unk0 + temp_v0->unkA;
				temp_v0->unk2 = temp_v0->unk2 + temp_v0->unkC;
				temp_v0->unk4 = temp_v0->unk4 + temp_v0->unkE;
				var_s0 = linkedEffectPool[var_s0].unk4;
			} else {
				var_s1 = linkedEffectPool[var_s0].unk4;
				FreeFrontendEffectUnit(var_s0, 0x92);
				var_s0 = var_s1;
			}
		} while ((var_s0 != -5) && (var_s0 != -6));
	}
}

// Renders type-9 particles as line segments with fading tails.
void func_8008C8E0_5CD90(void) {
	s16 index;
	s16 x;
	s16 y;
	s16 z;
	s32 startX;
	s32 startY;
	s32 startZ;
	FrontendLineParticle *particle;

	index = D_800DE80E;
	gDPPipeSync(displayListCursor++);
	if ((index != -6) && (index != -5)) {
		do {
			gDPPipeSync(displayListCursor++);

			startX = linkedEffectPool[index].unk8;
			startY = linkedEffectPool[index].unkA;
			startZ = linkedEffectPool[index].unkC;
			particle = (FrontendLineParticle *)&linkedEffectPool[index].unk8;
			if (D_800DE0B6 == 1) {
				x = (s16)particle->x - (particle->velocityX * 3);
				y = (s16)particle->y - (particle->velocityY * 3);
				z = (s16)particle->z - (particle->velocityZ * 3);
			} else {
				x = (s16)particle->x - (particle->velocityX * 2);
				y = (s16)particle->y - (particle->velocityY * 2);
				z = (s16)particle->z - (particle->velocityZ * 2);
			}

			vertexCursor->v.ob[0] = (f32)startX;
			vertexCursor->v.ob[1] = (f32)startY;
			vertexCursor->v.ob[2] = (f32)startZ;
			vertexCursor->v.flag = 0;
			vertexCursor->v.tc[0] = 0;
			vertexCursor->v.tc[1] = 0;
			vertexCursor->v.cn[0] = particle->color[0];
			vertexCursor->v.cn[1] = particle->color[1];
			vertexCursor->v.cn[2] = particle->color[2];
			vertexCursor->v.cn[3] = 0xFF;

			vertexCursor++;
			vertexCursor->v.ob[0] = (f32)x;
			vertexCursor->v.ob[1] = (f32)y;
			vertexCursor->v.ob[2] = (f32)z;
			vertexCursor->v.flag = 0;
			vertexCursor->v.tc[0] = 0x800;
			vertexCursor->v.tc[1] = 0x800;
			vertexCursor->v.cn[0] = particle->color[0];
			vertexCursor->v.cn[1] = particle->color[1];
			vertexCursor->v.cn[2] = particle->color[2];
			vertexCursor->v.cn[3] = 0x19;

			vertexCursor++;
			gSPVertex(displayListCursor++, K0_TO_PHYS(vertexCursor - 2), 2, 0);
			if (D_800DE0B6 == 1) {
				gSPLineW3D(displayListCursor++, 0, 1, 1, 0);
			} else {
				gSPLineW3D(displayListCursor++, 0, 1, 5, 0);
			}

			index = linkedEffectPool[index].unk4;
		} while ((index != -6) && (index != -5));
	}
}

// Dispatches particle updates and advances the global fade.
void func_8008CC3C_5D0EC(void) {
	u8 i;

	for (i = 0; i < 0x96; i++) {
		switch (D_800DE130[i].type) {
			case 0:
				func_80084508_549B8(i);
				func_8008472C_54BDC(i);
				break;

			case 1:
				UpdateFrontendSparksEffect(i);
				break;

			case 2:
				func_800870AC_5755C();
				break;

			case 3:
				func_80088BDC_5908C();
				break;

			case 4:
				UpdateFrontendChunkTrailEffect(i);
				break;

			case 5:
				UpdateFrontendWaterSplashEffects();
				break;

			case 6:
				UpdateFrontendSpurtEffect(i);
				break;

			case 7:
				func_8008B264_5B714(i);
				break;

			case 9:
				UpdateFrontendLightningEffect(i);
				break;

			case 10:
				func_8008C7E4_5CC94();
				break;

			case 8:
				break;

			default:
				break;
		}
	}

	if (D_800DE0B9 == 1) {
		if (D_800DE0BA == 0) {
			D_800DE0BB += 5;
			if (D_800DE0BB == 0xFF) {
				D_800DE0BA = 1;
			}
		} else if (D_800DE0BB >= 6) {
			D_800DE0BB -= 5;
		}
	}
}

// AI - Renders a camera-aligned billboard quad for a single particle
void func_8008CDC8_5D278(void) {
	vertexCursor->v.ob[0] = (s16)(s32)(D_800DE118.x + D_800DE128);
	vertexCursor->v.ob[1] = (s16)(s32)D_800DE118.y;
	vertexCursor->v.ob[2] = (s16)(s32)(D_800DE118.z + D_800DE128);
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = 0;
	vertexCursor->v.tc[1] = 0;
	vertexCursor->v.cn[0] = D_800DE124[0];
	vertexCursor->v.cn[1] = D_800DE124[1];
	vertexCursor->v.cn[2] = D_800DE124[2];
	vertexCursor->v.cn[3] = D_800DE12C;

	vertexCursor++;
	vertexCursor->v.ob[0] = (s16)(s32)(D_800DE118.x - D_800DE128);
	vertexCursor->v.ob[1] = (s16)(s32)D_800DE118.y;
	vertexCursor->v.ob[2] = (s16)(s32)(D_800DE118.z + D_800DE128);
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = D_800DE12D << 6;
	vertexCursor->v.tc[1] = 0;
	vertexCursor->v.cn[0] = D_800DE124[0];
	vertexCursor->v.cn[1] = D_800DE124[1];
	vertexCursor->v.cn[2] = D_800DE124[2];
	vertexCursor->v.cn[3] = D_800DE12C;

	vertexCursor++;
	vertexCursor->v.ob[0] = (s16)(s32)(D_800DE118.x - D_800DE128);
	vertexCursor->v.ob[1] = (s16)(s32)D_800DE118.y;
	vertexCursor->v.ob[2] = (s16)(s32)(D_800DE118.z - D_800DE128);
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = D_800DE12D << 6;
	vertexCursor->v.tc[1] = D_800DE12E << 6;
	vertexCursor->v.cn[0] = D_800DE124[0];
	vertexCursor->v.cn[1] = D_800DE124[1];
	vertexCursor->v.cn[2] = D_800DE124[2];
	vertexCursor->v.cn[3] = D_800DE12C;

	vertexCursor++;
	vertexCursor->v.ob[0] = (s16)(s32)(D_800DE118.x + D_800DE128);
	vertexCursor->v.ob[1] = (s16)(s32)D_800DE118.y;
	vertexCursor->v.ob[2] = (s16)(s32)(D_800DE118.z - D_800DE128);
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = 0;
	vertexCursor->v.tc[1] = D_800DE12E << 6;
	vertexCursor->v.cn[0] = D_800DE124[0];
	vertexCursor->v.cn[1] = D_800DE124[1];
	vertexCursor->v.cn[2] = D_800DE124[2];
	vertexCursor->v.cn[3] = D_800DE12C;

	vertexCursor++;
	gSPVertex(displayListCursor++, K0_TO_PHYS(vertexCursor - 4), 4, 0);
	gSP2Triangles(displayListCursor++, 0, 1, 3, 0, 3, 1, 2, 0);
}

// AI - Renders a camera-facing billboard quad using orientation basis vectors
void func_8008D14C_5D5FC(void) {
	f32 temp_f8;
	f32 temp_f0;
	f32 temp_f12;
	f32 temp_f14;
	f32 temp_f16;
	f32 temp_f18;

	temp_f0 = D_800DE128;
	temp_f0 *= D_800DE0C0.up.x;
	temp_f12 = D_800DE128;
	temp_f12 *= D_800DE0C0.up.y;
	temp_f14 = D_800DE128;
	temp_f14 *= D_800DE0C0.up.z;
	temp_f16 = D_800DE128;
	temp_f16 *= D_800DE0C0.right.x;
	temp_f18 = D_800DE128;
	temp_f18 *= D_800DE0C0.right.y;
	temp_f8 = D_800DE128;
	temp_f8 *= D_800DE0C0.right.z;

	vertexCursor->v.ob[0] = (s16)(s32)(D_800DE118.x + temp_f0);
	vertexCursor->v.ob[1] = (s16)(s32)(D_800DE118.y + temp_f12);
	vertexCursor->v.ob[2] = (s16)(s32)(D_800DE118.z + temp_f14);
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = 0;
	vertexCursor->v.tc[1] = 0;
	vertexCursor->v.cn[0] = D_800DE124[0];
	vertexCursor->v.cn[1] = D_800DE124[1];
	vertexCursor->v.cn[2] = D_800DE124[2];
	vertexCursor->v.cn[3] = D_800DE12C;

	vertexCursor++;
	vertexCursor->v.ob[0] = (s16)(s32)(D_800DE118.x + temp_f16);
	vertexCursor->v.ob[1] = (s16)(s32)(D_800DE118.y + temp_f18);
	vertexCursor->v.ob[2] = (s16)(s32)(D_800DE118.z + temp_f8);
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = D_800DE12D << 6;
	vertexCursor->v.tc[1] = 0;
	vertexCursor->v.cn[0] = D_800DE124[0];
	vertexCursor->v.cn[1] = D_800DE124[1];
	vertexCursor->v.cn[2] = D_800DE124[2];
	vertexCursor->v.cn[3] = D_800DE12C;

	vertexCursor++;
	vertexCursor->v.ob[0] = (s16)(s32)(D_800DE118.x - temp_f0);
	vertexCursor->v.ob[1] = (s16)(s32)(D_800DE118.y - temp_f12);
	vertexCursor->v.ob[2] = (s16)(s32)(D_800DE118.z - temp_f14);
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = D_800DE12D << 6;
	vertexCursor->v.tc[1] = D_800DE12E << 6;
	vertexCursor->v.cn[0] = D_800DE124[0];
	vertexCursor->v.cn[1] = D_800DE124[1];
	vertexCursor->v.cn[2] = D_800DE124[2];
	vertexCursor->v.cn[3] = D_800DE12C;

	vertexCursor++;
	vertexCursor->v.ob[0] = (s16)(s32)(D_800DE118.x - temp_f16);
	vertexCursor->v.ob[1] = (s16)(s32)(D_800DE118.y - temp_f18);
	vertexCursor->v.ob[2] = (s16)(s32)(D_800DE118.z - temp_f8);
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = 0;
	vertexCursor->v.tc[1] = D_800DE12E << 6;
	vertexCursor->v.cn[0] = D_800DE124[0];
	vertexCursor->v.cn[1] = D_800DE124[1];
	vertexCursor->v.cn[2] = D_800DE124[2];
	vertexCursor->v.cn[3] = D_800DE12C;

	vertexCursor++;
	gSPVertex(displayListCursor++, K0_TO_PHYS(vertexCursor - 4), 4, 0);
	gSP2Triangles(displayListCursor++, 0, 1, 3, 0, 3, 1, 2, 0);
}

void func_8008D510_5D9C0(void) {
	FrontendRingOffsets offsets;
	f32 width;
	f32 height;

	width = (f32)D_800AA7C0_7AC70[D_800E1D6B] + D_800DE128;
	height = D_800DE128 - (f32)D_800AA7C0_7AC70[D_800E1D6B];
	offsets.x0 = width * D_800DE0C0.up.x;
	offsets.y0 = width * D_800DE0C0.up.y;
	offsets.z0 = width * D_800DE0C0.up.z;
	offsets.x1 = height * D_800DE0C0.right.x;
	offsets.y1 = height * D_800DE0C0.right.y;
	offsets.z1 = height * D_800DE0C0.right.z;

	vertexCursor->v.ob[0] = (s16)(s32)(D_800DE118.x + offsets.x0);
	vertexCursor->v.ob[1] = (s16)(s32)(D_800DE118.y + offsets.y0);
	vertexCursor->v.ob[2] = (s16)(s32)(D_800DE118.z + offsets.z0);
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = 0;
	vertexCursor->v.tc[1] = 0;
	vertexCursor->v.cn[0] = D_800DE124[0];
	vertexCursor->v.cn[1] = D_800DE124[1];
	vertexCursor->v.cn[2] = D_800DE124[2];
	vertexCursor->v.cn[3] = D_800DE12C;

	vertexCursor++;
	vertexCursor->v.ob[0] = (s16)(s32)(D_800DE118.x + offsets.x1);
	vertexCursor->v.ob[1] = (s16)(s32)(D_800DE118.y + offsets.y1);
	vertexCursor->v.ob[2] = (s16)(s32)(D_800DE118.z + offsets.z1);
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = D_800DE12D << 6;
	vertexCursor->v.tc[1] = 0;
	vertexCursor->v.cn[0] = D_800DE124[0];
	vertexCursor->v.cn[1] = D_800DE124[1];
	vertexCursor->v.cn[2] = D_800DE124[2];
	vertexCursor->v.cn[3] = D_800DE12C;

	vertexCursor++;
	vertexCursor->v.ob[0] = (s16)(s32)(D_800DE118.x - offsets.x0);
	vertexCursor->v.ob[1] = (s16)(s32)(D_800DE118.y - offsets.y0);
	vertexCursor->v.ob[2] = (s16)(s32)(D_800DE118.z - offsets.z0);
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = D_800DE12D << 6;
	vertexCursor->v.tc[1] = D_800DE12E << 6;
	vertexCursor->v.cn[0] = D_800DE124[0];
	vertexCursor->v.cn[1] = D_800DE124[1];
	vertexCursor->v.cn[2] = D_800DE124[2];
	vertexCursor->v.cn[3] = D_800DE12C;

	vertexCursor++;
	vertexCursor->v.ob[0] = (s16)(s32)(D_800DE118.x - offsets.x1);
	vertexCursor->v.ob[1] = (s16)(s32)(D_800DE118.y - offsets.y1);
	vertexCursor->v.ob[2] = (s16)(s32)(D_800DE118.z - offsets.z1);
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = 0;
	vertexCursor->v.tc[1] = D_800DE12E << 6;
	vertexCursor->v.cn[0] = D_800DE124[0];
	vertexCursor->v.cn[1] = D_800DE124[1];
	vertexCursor->v.cn[2] = D_800DE124[2];
	vertexCursor->v.cn[3] = D_800DE12C;

	vertexCursor++;
	gSPVertex(displayListCursor++, K0_TO_PHYS(vertexCursor - 4), 4, 0);
	gSP2Triangles(displayListCursor++, 0, 1, 3, 0, 3, 1, 2, 0);

	if (D_800E1D6C == 0) {
		D_800E1D6B++;
		if (D_800E1D6B == 0xA) {
			D_800E1D6C = 1;
		}
	} else if (D_800E1D6C == 1) {
		D_800E1D6B--;
		if (D_800E1D6B == 0) {
			D_800E1D6C = 0;
		}
	}
}

// Sets particle render state and dispatches each active effect type.
void func_8008D98C_5DE3C(void) {
	u8 i;

	func_80088E18_592C8();

	gDPPipeSync(displayListCursor++);
	gDPSetCycleType(displayListCursor++, G_CYC_1CYCLE);
	gSPClearGeometryMode(displayListCursor++, G_CULL_BACK | G_FOG | G_LIGHTING);
	gDPPipeSync(displayListCursor++);
	gSPSetGeometryMode(displayListCursor++, G_ZBUFFER);
	gSPTexture(displayListCursor++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
	gDPSetTextureFilter(displayListCursor++, G_TF_BILERP);
	gDPSetColorDither(displayListCursor++, G_CD_MAGICSQ);
	gDPSetTexturePersp(displayListCursor++, G_TP_PERSP);
	gDPSetRenderMode(displayListCursor++, G_RM_AA_ZB_XLU_SURF, G_RM_AA_ZB_XLU_SURF2);
	gDPSetTextureLUT(displayListCursor++, G_TT_NONE);
	gDPPipeSync(displayListCursor++);

	DrawFrontendGenericFlatEffects();
	func_8008FA60_5FF10();

	for (i = 0; i < 0x96; i++) {
		if (0xFA != D_800DE130[i].type) {
			switch (D_800DE130[i].type) {
			case 0:
				func_800847E4_54C94(i);
				break;

			case 4:
				func_80089764_59C14(i);
				break;

			case 5:
				DrawFrontendWaterSplashEffects();
				break;

			case 6:
				func_8008A928_5ADD8(i);
				break;

			case 7:
				func_8008B534_5B9E4(i);
				break;

			case 9:
				DrawFrontendLightningEffect(i);
				break;

			case 1:
			case 2:
			case 3:
			case 8:
			case 10:
				break;

			default:
				break;
			}
		}
	}

	func_800878A4_57D54();
}

// AI - Clears sprite slot tracking state and resets globals
// US func_8008DBEC_5E09C (src: GUESS, high)
void ClearFrontendGenericFlatEffects(void) {
	u8 i;

	for (i = 0; i < 50; i++) {
		D_800E1980[i].unkA = 0;
	}
	D_800E1D68 = 0;
	D_800E1D69 = 0;
}

// Allocates a 2D sprite slot and advances the free-slot cursor.
// US func_8008DC34_5E0E4 (src: GUESS, high)
u8 AllocateFrontendGenericFlatEffect(s16 arg0, s16 arg1, s16 arg2, u8 arg3, u16 arg4) {
	u8 index;
	u8 slot;

	if (D_800E1D68 >= 0x32) {
		return 0xFF;
	}

	D_800E1980[D_800E1D69].unk0 = arg0;
	D_800E1980[D_800E1D69].unkC = arg3;
	D_800E1980[D_800E1D69].unkA = arg4;
	D_800E1980[D_800E1D69].unk2 = arg1;
	D_800E1980[D_800E1D69].unk4 = arg2;
	D_800E1980[D_800E1D69].unkF = 0;
	D_800E1980[D_800E1D69].unk10 = ((EffectParticleConfig *)&D_800AA694[arg3])->sizeStep;
	D_800E1980[D_800E1D69].unk11 = ((EffectParticleConfig *)&D_800AA694[arg3])->heightStep;
	D_800E1980[D_800E1D69].unk12 = ((EffectParticleConfig *)&D_800AA694[arg3])->fadeStep;

	D_800E1980[D_800E1D69].unkE = func_800038E0_44E0() % ((EffectParticleConfig *)&D_800AA694[arg3])->phaseCount;
	slot = D_800E1D69;
	index = D_800E1D69;
	D_800E1980[D_800E1D69].unkD = D_800AA724[arg3][3];
	D_800E1980[D_800E1D69].unk6 = D_800AA724[arg3][0];
	D_800E1980[D_800E1D69].unk7 = D_800AA724[arg3][1];
	D_800E1980[D_800E1D69].unk8 = D_800AA724[arg3][2];

	while (index < 0x32) {
		if (D_800E1980[index].unkA == 0) {
			D_800E1D69 = index;
			index = 0x32;
		}
		index++;
	}

	D_800E1D68++;
	return slot;
}

// AI - Sets color values for a sprite slot
// US func_8008DDF0_5E2A0 (src: GUESS, high)
void SetFrontendGenericFlatEffectColor(u8 arg0, u8 arg1, u8 arg2, u8 arg3) {
	if (arg0 != 0xFF) {
		D_800E1980[arg0].unk6 = arg1;
		D_800E1980[arg0].unk7 = arg2;
		D_800E1980[arg0].unk8 = arg3;
	}
}

// AI - Sets a field value in a sprite slot
// US func_8008DE44_5E2F4 (src: GUESS, high)
void SetFrontendGenericFlatEffectAlpha(u8 arg0, u8 arg1) {
	if (arg0 != 0xFF) {
		(&D_800E1980[0].unkD)[(s32)arg0 * 20] = arg1;
	}
}

// AI - Sets a signed byte value in a sprite slot
// US func_8008DE7C_5E32C (src: GUESS, high)
void SetFrontendGenericFlatEffectFadeStep(u8 arg0, s8 arg1) {
	if (arg0 != 0xFF) {
		(&D_800E1980[0].unk12)[(s32)arg0 * 20] = arg1;
	}
}

// AI - Sets velocity values for a sprite slot
// US func_8008DEB8_5E368 (src: GUESS, high)
void SetFrontendGenericFlatEffectSteps(u8 arg0, s8 arg1, s8 arg2) {
	if (arg0 != 0xFF) {
		D_800E1980[arg0].unk10 = arg1;
		D_800E1980[arg0].unk11 = arg2;
	}
}

// AI - Sets a flag in a sprite slot
// US func_8008DF08_5E3B8 (src: GUESS, high)
void SetFrontendGenericFlatEffectDelay(u8 arg0, u8 arg1) {
	if (arg0 != 0xFF) {
		(&D_800E1980[0].unkF)[(s32)arg0 * 20] = arg1;
	}
}

// AI - Frees a sprite slot and updates the free index
// US func_8008DF40_5E3F0 (src: GUESS, high)
void FreeFrontendGenericFlatEffect(u8 arg0) {
	if (arg0 != 0xFF) {
		D_800E1980[arg0].unkA = 0;
		if (arg0 < D_800E1D69) {
			D_800E1D69 = arg0;
		}
		D_800E1D68--;
	}
}

// Updates sprite animation and releases finished slots.
// US func_8008DFA0_5E450 (src: GUESS, high)
void UpdateFrontendGenericFlatEffects(void)
{
	u8 remaining;
	u8 i;
	UnkFC8E8Entry *entry;
	s16 life;
	s32 kind;
	s32 ten = 0xA;
	s32 thirteen = 0xD;

	remaining = D_800E1D68;
	i = 0;
	if ((s32)remaining > 0)
	{
		do
		{
			entry = &D_800E1980[i];
			life = entry->unkA;
			if (life != 0)
			{
				if (entry->unkF == 0)
				{
					kind = entry->unkC;
					if ((0xD == entry->unkC && entry->unkE < 7) ||
						(ten == kind && entry->unkD < entry->unk12 * -4) ||
						(ten != kind && thirteen != kind && entry->unk12 < entry->unkD))
					{
						entry->unkD -= entry->unk12;
						entry->unkE++;
						if (entry->unkE >= ((s8 *)D_800AA694)[entry->unkC * 8])
						{
							entry->unkE = 0;
						}
						entry->unkA += entry->unk10;
						entry->unk2 += entry->unk11;
					}
					else
					{
						if (ten == kind)
						{
							AllocateFrontendGenericFlatEffect(entry->unk0, entry->unk2, entry->unk4, 0xB, life);
						}
						FreeFrontendGenericFlatEffect(i);
					}
				}
				else
				{
					entry->unkF--;
				}
				remaining--;
			}
			i++;
		} while ((s32)remaining > 0);
	}
}

// Renders active 2D sprites using their texture format and quad renderer.
// US func_8008E158_5E608 (src: GUESS, high)
void DrawFrontendGenericFlatEffects(void) {
	s32 pad0;
	s32 pad1;
	u8 i;
	u8 remaining;
	s32 value;

	remaining = D_800E1D68;
	i = 0;
	value = remaining;
	if (value > 0) {
		do {
			u8 type;

			if (D_800E1980[i].unkA != 0) {
				if (D_800E1980[i].unkF == 0) {
					u8 pad2;
					u8 savedIndex;
					EffectParticleConfig *typeCfg;
					s32 offset;
					UnkFC8E8Entry *sprite;

					sprite = &D_800E1980[i];
					type = D_800E1980[i].unkC;
					value = (D_800E1980[i].unkA * 0) + 0xFF;
					savedIndex = i;
					if ((value != type) || (value != D_800E1980[i].unkE)) {
						gDPPipeSync(displayListCursor++);
						typeCfg = &D_800AA694[type];
						if (typeCfg->format == 0) {
							offset = ((typeCfg->dimensions.size.height * sprite->unkE) * typeCfg->dimensions.size.width) / 2; gDPSetCombineLERP(displayListCursor++, 1, 0, SHADE, 0, TEXEL0, 0, SHADE, 0, 1, 0, SHADE, 0, TEXEL0, 0, SHADE, 0); gDPLoadTextureBlock_4b(displayListCursor++, K0_TO_PHYS(&D_800AA76C[type][offset]), G_IM_FMT_I, typeCfg->dimensions.values[0], typeCfg->dimensions.values[1], 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
						} else if (typeCfg->format == 1) {
							offset = (typeCfg->dimensions.size.height * sprite->unkE) * typeCfg->dimensions.size.width; gDPSetCombineLERP(displayListCursor++, SHADE, 0, TEXEL0, 0, SHADE, 0, TEXEL0, 0, SHADE, 0, TEXEL0, 0, SHADE, 0, TEXEL0, 0); gDPLoadTextureBlock(displayListCursor++, K0_TO_PHYS(&D_800AA76C[type][offset]), G_IM_FMT_IA, G_IM_SIZ_8b, typeCfg->dimensions.values[0], typeCfg->dimensions.values[1], 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
						} else if (typeCfg->format == 2) {
							gDPSetCombineMode(displayListCursor++, G_CC_DECALRGBA, G_CC_DECALRGBA); gDPLoadTextureBlock(displayListCursor++, K0_TO_PHYS(D_800AA76C[type]), G_IM_FMT_RGBA, G_IM_SIZ_16b, typeCfg->dimensions.values[0], typeCfg->dimensions.values[1], 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);

						}

						D_800DE12D = typeCfg->dimensions.values[0];
						D_800DE12E = typeCfg->dimensions.values[1];

						gDPPipeSync(displayListCursor++);
					}

					typeCfg = &D_800AA694[type]; D_800DE118.x = D_800E1980[i].unk0; D_800DE118.y = D_800E1980[i].unk2; D_800DE118.z = D_800E1980[i].unk4; D_800DE124 = &D_800E1980[i].unk6; value = D_800E1980[i].unkC; if (value == 0xA) {
						value = D_800E1980[i].unkD;
						D_800DE128 = (f32)(D_800E1980[i].unkD * sprite->unkA);
					} else if (value == 0xB) {
						value = D_800E1980[i].unkD;
						D_800DE128 = (f32)(D_800E1980[i].unkD * sprite->unkA);
					} else {
						D_800DE128 = (f32)D_800E1980[i].unkA;
						value = D_800E1980[i].unkD;
					}

					D_800DE12C = value;
					switch (typeCfg->drawMode) {
					case 0:
						func_8008D14C_5D5FC();
						break;
					case 2:
						func_8008CDC8_5D278();
						break;
					case 3:
						func_8008D510_5D9C0();
						break;
					default:
						break;
					}

					i = savedIndex;
				}

				remaining--;
			}

			i++;
			value = remaining;
		} while (value > 0);
	}
}

// AI - Creates a 2D sprite with color, velocity, and animation parameters
void func_8008E9DC_5EE8C(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s8 arg4, s8 arg5, u8 arg6, u8 arg7, u8 arg8, u8 arg9, u8 arg10) {
	u8 slot;

	slot = AllocateFrontendGenericFlatEffect(arg0, arg1, arg2, 2, arg3);
	if (slot != 0xFF) {
		D_800E1980[slot].unkD = arg7;
		D_800E1980[slot].unk12 = arg7 / arg6;
		D_800E1980[slot].unk6 = arg8;
		D_800E1980[slot].unk7 = arg9;
		D_800E1980[slot].unk8 = arg10;
		D_800E1980[slot].unk10 = arg4;
		D_800E1980[slot].unk11 = arg5;
	}
}

// AI - Creates a type-5 sprite with velocity
void func_8008EAB0_5EF60(s16 arg0, s16 arg1, s16 arg2, s32 arg3, s8 arg4) {
	u8 slot;

	slot = AllocateFrontendGenericFlatEffect(arg0, arg1, arg2, 5, 10);
	SetFrontendGenericFlatEffectFadeStep(slot, arg4);
	SetFrontendGenericFlatEffectSteps(slot, arg3, 0);
}

// AI - Creates a full explosion effect: particle + sprites + child effects based on strength
s16 func_8008EB20_5EFD0(s16 arg0, s16 arg1, s16 arg2, u16 arg3, u8 arg4, u8 *arg5, u8 arg6)
{
	s16 pad1;
	u8 i;
	u8 slot;
	s32 pad0;
	s16 ret;

	func_800038E0_44E0();
	if (arg3 < 0x1E)
	{
		arg3 = 0x1E;
	}
	if (arg3 >= 0x3E9)
	{
		arg3 = 0x3E8;
	}
	ret = func_80086C58_57108(arg0, arg1, arg2, arg3, arg5, (u8)arg6);
	if (ret != (-3))
	{
		if (arg3 >= 0x51)
		{
			func_8008EAB0_5EF60(arg0, arg1, arg2, (u8)((arg3 / 10) + 0x14), 6);
		}
		SetFrontendGenericFlatEffectAlpha(AllocateFrontendGenericFlatEffect(arg0, arg1, arg2, 6, arg3 * 8), 0xB4);
		slot = AllocateFrontendGenericFlatEffect(arg0, arg1, arg2, 6, arg3 * 6);
		SetFrontendGenericFlatEffectAlpha(slot, 0x6E);
		SetFrontendGenericFlatEffectDelay(slot, 1);
		i = 0;
		if (arg4 > 0)
		{
			while (1)
			{
				i++;
				if (i >= arg4)
				{
					break;
				}
			}
		}
		if (arg3 < 0x96)
		{
			func_8008E9DC_5EE8C(arg0, arg1, arg2, arg3, arg3 / 16, 1, 0x1E, 0x96, 0x32, 0x32, 0x32);
		}
		else
		{
			func_8008E9DC_5EE8C(arg0, arg1, arg2, arg3, arg3 / 16, 1, 0x3C, 0x96, 0x32, 0x32, 0x32);
		}
	}
	return ret;
}

// AI - Wrapper for explosion effect that temporarily sets a global flag
void func_8008ED44_5F1F4(s16 arg0, s16 arg1, s16 arg2, u16 arg3, u8 arg4, u8 *arg5) {
	D_800DE0EB = 1;
	func_8008EB20_5EFD0(arg0, arg1, arg2, arg3, arg4, arg5, 0);
	D_800DE0EB = 0;
}

// AI - Generates randomized color sets from a base color lookup table
void func_8008EDB4_5F264(u8 arg0[][3]) {
	s32 i;
	s32 j;
	s16 temp;

	for (i = 0; i < 4; i = (i + 1) & 0xFF) {
		for (j = 0; j < 3; j = (j + 1) & 0xFF) {
			temp = D_800AA688_7AB38[(i * 3) + j] + (func_800038E0_44E0() % 120) - 0x3C;
			if (temp < 0) {
				temp = 0;
			} else if (temp >= 0x100) {
				temp = 0xFF;
			}
			arg0[i][j] = temp;
		}
	}
}

// AI - Spawns initial ambient particle effects with random positions
void func_8008EEC4_5F374(void) {
	s32 var_s1;
	Vec3f sp60;

	if (D_800DE0B6 == 1) {
		var_s1 = 0;
		do {
			sp60.x = (f32) ((func_800038E0_44E0() % 1000) - 1000);
			sp60.y = (f32) ((func_800038E0_44E0() % 1000) - 500);
			sp60.z = (f32) ((func_800038E0_44E0() % 1000) - 1000);
			NormalizeVec3f(&sp60, &sp60);
			MultiplyVec3fByScalar(80.0f, &sp60, &sp60);
			CreateFrontendDirectionalSparksEffect((s16) (s32) sp60.x, (s16) (s32) sp60.y, (s16) (s32) sp60.z, -1, 0, 0, 0x46, 0x19, 3,
							0x6E, 0xFF, 0xFF, 0xFF, 3);
			var_s1 = (var_s1 + 1) & 0xFF;
		} while (var_s1 < 3);

		sp60.x = (f32) ((func_800038E0_44E0() % 1000) - 500);
		sp60.y = (f32) ((func_800038E0_44E0() % 1000) - 500);
		sp60.z = (f32) ((func_800038E0_44E0() % 1000) - 500);
		NormalizeVec3f(&sp60, &sp60);
		MultiplyVec3fByScalar(340.0f, &sp60, &sp60);
		AllocateFrontendGenericFlatEffect((s16) (s32) sp60.x, (s16) (s32) sp60.y, (s16) (s32) sp60.z, 0xD,
						  (func_800038E0_44E0() % 0xF) + 0xF);
	}
}

// AI - Creates orbiting particle effects for cinematic lighting mode
void func_8008F1E0_5F690(void)
{
	s16 temp_a0;
	u8 var_s1;
	Vec3f sp90;
	f32 trigAngle;
	if (D_800DE0B7 == 1)
	{
		var_s1 = 0;
		if (D_800DE0BB > 0)
		{
			D_800DE0BB -= 2;
		}

		do
		{
			sp90.z = 0.0f;
			temp_a0 = func_800038E0_44E0() % 0x168;
			if (temp_a0 == 0)
			{
				sp90.y = 500.0f;
				sp90.x = 0.0f;
			}
			else if (temp_a0 < 0x5A)
			{
				trigAngle = (((f32)temp_a0 * 6.2831853070000001) / 360.0);
				sp90.y = cosf(trigAngle) * 500.0f;
				sp90.x = sinf(trigAngle) * 500.0f;
			}
			else if (temp_a0 == 0x5A)
			{
				sp90.y = 0.0f;
				sp90.x = 500.0f;
			}
			else if (temp_a0 < 0xB4)
			{
				trigAngle = (((f32)(0xB4 - temp_a0) * 6.2831853070000001) / 360.0);
				sp90.y = cosf(trigAngle) * (-500.0f);
				sp90.x = sinf(trigAngle) * 500.0f;
			}
			else if (temp_a0 == 0xB4)
			{
				sp90.y = -500.0f;
				sp90.x = 0.0f;
			}
			else if (temp_a0 < 0x10E)
			{
				trigAngle = (((f32)(temp_a0 - 0xB4) * 6.2831853070000001) / 360.0);
				sp90.y = cosf(trigAngle) * (-500.0f);
				sp90.x = sinf(trigAngle) * (-500.0f);
			}
			else if (temp_a0 == 0x10E)
			{
				sp90.y = 0.0f;
				sp90.x = -500.0f;
			}
			else if (temp_a0 < 0x168)
			{
				trigAngle = (((f32)(0x168 - temp_a0) * 6.2831853070000001) / 360.0);
				sp90.y = cosf(trigAngle) * 500.0f;
				sp90.x = sinf(trigAngle) * (-500.0f);
			}
			NormalizeVec3f(&sp90, &sp90);
			MultiplyVec3fByScalar(250.0f, &sp90, &sp90);
			CreateFrontendDirectionalSparksEffect((s32)sp90.x, (s32)sp90.y, (s32)sp90.z, 0, 0, -1, 0x46, 0x1E, 3, 0x6E, 0xFF, 0xFF, 0xFF, 4);
			var_s1++;
		} while (var_s1 < 3);
	}
}

// AI - Initializes a particle slot entry to default values
void func_8008F534_5F9E4(u8 arg0, u8 arg1) {
	D_800DE130[arg1].type = arg0;
	D_800DE130[arg1].unk1 = 0;
	D_800DE130[arg1].numUints = 0;
	D_800DE130[arg1].unk6 = -6;
	D_800DE130[arg1].unk8 = -6;
}

// AI - Resets the entire particle system: clears all slots, sets default global state
void func_8008F574_5FA24(void) {
	int emptySlot;
	u8 i;
	u16 j;
	u8 *color;
	Unk800311A0 *position;

	D_800DE0EB = 0;
	/* Keep this folded guard and the pointer setup on one line for IDO scheduling. */
	emptySlot = 0xFF; if (D_800DE0BB * 0) { emptySlot = 0; } color = D_800DE0E8; position = &D_800DE0B0;
	position->unk0 = 0x78;
	position->unk2 = -0x26C;
	position->unk4 = -0xDFC;
	D_800DE0E4[0] = emptySlot;
	D_800DE0E4[1] = emptySlot;
	D_800DE0E4[2] = emptySlot;
	color[0] = 0x28;
	color[1] = 0x28;
	color[2] = 0x28;
	ClearFrontendGenericFlatEffects();

	for (i = 0; i < 0x96; i++) {
		D_800DE130[i].type = 0xFA;
	}

	for (j = 0; j < 0x1C2; j++) {
		linkedEffectPool[j].unk0 = 0;
	}

	D_800E197A = 0;
	D_800E1978 = 0;
	func_8008F534_5F9E4(2, 0x95);
	func_8008F534_5F9E4(3, 0x94);
	func_8008F534_5F9E4(5, 0x93);
	func_8008F534_5F9E4(0xA, 0x92);

	D_800DE0BE = emptySlot;
	D_800DE0BF = emptySlot;
	D_800DE0B6 = 0;
	D_800DE0B7 = 0;
	D_800DE0B8 = 0;
	D_800DE0B9 = 0;
	D_800DE0BD = 0;
	D_800DE0BA = 0;
	D_800DE0BB = emptySlot;
	D_800DE839 = 0;
	D_800DE838 = 4;
	D_800E1D6B = 0;
	D_800E1D6C = 0;
}

// AI - Renders a colored 3D quad from pre-computed vertex/color lookup tables
void func_8008F704_5FBB4(u8 arg0) {
	gDPPipeSync(displayListCursor++);
	gDPSetCombineMode(displayListCursor++, G_CC_SHADE, G_CC_SHADE);
	gDPPipeSync(displayListCursor++);

	vertexCursor->v.ob[0] = (s16) (s32) D_800AA848[arg0][0];
	vertexCursor->v.ob[1] = (s16) (s32) D_800AA848[arg0][1];
	vertexCursor->v.ob[2] = (s16) (s32) D_800AA848[arg0][2];
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = 0;
	vertexCursor->v.tc[1] = 0;
	vertexCursor->v.cn[0] = D_800AA7D8[arg0][0];
	vertexCursor->v.cn[1] = D_800AA7D8[arg0][1];
	vertexCursor->v.cn[2] = D_800AA7D8[arg0][2];
	vertexCursor->v.cn[3] = D_800AA7D8[arg0][3];

	vertexCursor++;
	vertexCursor->v.ob[0] = (s16) (s32) D_800AA848[arg0][3];
	vertexCursor->v.ob[1] = (s16) (s32) D_800AA848[arg0][4];
	vertexCursor->v.ob[2] = (s16) (s32) D_800AA848[arg0][5];
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = 0;
	vertexCursor->v.tc[1] = 0;
	vertexCursor->v.cn[0] = D_800AA7D8[arg0][4];
	vertexCursor->v.cn[1] = D_800AA7D8[arg0][5];
	vertexCursor->v.cn[2] = D_800AA7D8[arg0][6];
	vertexCursor->v.cn[3] = D_800AA7D8[arg0][7];

	vertexCursor++;
	vertexCursor->v.ob[0] = (s16) (s32) D_800AA848[arg0][6];
	vertexCursor->v.ob[1] = (s16) (s32) D_800AA848[arg0][7];
	vertexCursor->v.ob[2] = (s16) (s32) D_800AA848[arg0][8];
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = 0;
	vertexCursor->v.tc[1] = 0;
	vertexCursor->v.cn[0] = D_800AA7D8[arg0][8];
	vertexCursor->v.cn[1] = D_800AA7D8[arg0][9];
	vertexCursor->v.cn[2] = D_800AA7D8[arg0][10];
	vertexCursor->v.cn[3] = D_800AA7D8[arg0][11];

	vertexCursor++;
	vertexCursor->v.ob[0] = (s16) (s32) D_800AA848[arg0][9];
	vertexCursor->v.ob[1] = (s16) (s32) D_800AA848[arg0][10];
	vertexCursor->v.ob[2] = (s16) (s32) D_800AA848[arg0][11];
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = 0;
	vertexCursor->v.tc[1] = 0;
	vertexCursor->v.cn[0] = D_800AA7D8[arg0][12];
	vertexCursor->v.cn[1] = D_800AA7D8[arg0][13];
	vertexCursor->v.cn[2] = D_800AA7D8[arg0][14];
	vertexCursor->v.cn[3] = D_800AA7D8[arg0][15];

	vertexCursor++;
	gSPVertex(displayListCursor++, K0_TO_PHYS(vertexCursor - 4), 4, 0);
	gSP1Quadrangle(displayListCursor++, 0, 1, 2, 3, 0);
	gDPPipeSync(displayListCursor++);
}

// AI - Renders two background quads from D_800DE0BE/D_800DE0BF
void func_8008FA60_5FF10(void) {
	if (D_800DE0BE != 0xFF) {
		func_8008F704_5FBB4(D_800DE0BE);
	}
	if (D_800DE0BF != 0xFF) {
		func_8008F704_5FBB4(D_800DE0BF);
	}
}

// US func_8008FAAC_5FF5C
void MoveIntroCutsceneDebugBillboard(void) {
	ClearHeldButtons(0x800, 0);
	if (currentControllerStates[CONTROLLER_ONE].button & BUTTON_D_UP) {
		D_800DE0B0.unk2 += 0x28;
	}

	ClearHeldButtons(0x400, 0);
	if (currentControllerStates[CONTROLLER_ONE].button & BUTTON_D_DOWN) {
		D_800DE0B0.unk2 -= 0x28;
	}

	ClearHeldButtons(0x200, 0);
	if (currentControllerStates[CONTROLLER_ONE].button & BUTTON_D_LEFT) {
		D_800DE0B0.unk0 -= 0x28;
	}

	ClearHeldButtons(0x100, 0);
	if (currentControllerStates[CONTROLLER_ONE].button & BUTTON_D_RIGHT) {
		D_800DE0B0.unk0 += 0x28;
	}

	ClearHeldButtons(8, 0);
	if (currentControllerStates[CONTROLLER_ONE].button & BUTTON_C_UP) {
		D_800DE0B0.unk4 += 0x28;
	}

	ClearHeldButtons(4, 0);
	if (currentControllerStates[CONTROLLER_ONE].button & BUTTON_C_DOWN) {
		D_800DE0B0.unk4 -= 0x28;
	}
}

// US func_8008FBD4_60084
void DrawIntroCutsceneDebugBillboard(void) {
	u8 pad;
	struct { u8 unk0; u8 unk1; u8 unk2; } sp44;

	gDPPipeSync(displayListCursor++);
	gDPLoadTextureBlock_4b(displayListCursor++, K0_TO_PHYS(&D_100DC00), G_IM_FMT_I, 32, 32, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
	gDPPipeSync(displayListCursor++);

	D_800DE12D = 0x20;
	D_800DE12E = 0x20;
	D_800DE118.x = D_800DE0B0.unk0;
	D_800DE118.y = D_800DE0B0.unk2;
	D_800DE118.z = D_800DE0B0.unk4;
	sp44.unk0 = 0x19;
	sp44.unk1 = 0xFF;
	sp44.unk2 = 0x28;
	pad = 0;
	D_800DE124 = &sp44.unk0;
	D_800DE12C = 0xF0;
	D_800DE128 = 450.0f;
	func_8008D14C_5D5FC();
}

// AI - Main particle render entry point: loads identity matrix and calls render dispatcher
void func_8008FD9C_6024C(void) {
	gSPMatrix(displayListCursor++, K0_TO_PHYS(&D_80031160), G_MTX_LOAD | G_MTX_MODELVIEW);
	func_8008D98C_5DE3C();
}

// AI - Main per-frame particle update: computes camera delta, dispatches updates, ambient spawns, debug input
void func_8008FDF0_602A0(void) {
	D_800DE0F0[0] = (f32)D_800DE10C - D_800DE100[0];
	D_800DE0F0[1] = (f32)D_800DE10E - D_800DE100[1];
	D_800DE0F0[2] = (f32)D_800DE110 - D_800DE100[2];
	func_8008CC3C_5D0EC();
	UpdateFrontendGenericFlatEffects();
	func_8008EEC4_5F374();
	func_8008F1E0_5F690();
	MoveIntroCutsceneDebugBillboard();
}

// AI - Effect command dispatcher: creates particle effects from a structured command table (30 effect types)
void func_8008FE98_60348(u8 arg0) {
	s16 slot;

	switch (D_800AA998[arg0].type) {
		case 0:
			D_800AA998[arg0].unk1 = CreateFrontendJetStreamEffect(D_800AA998[arg0].unk2, D_800AA998[arg0].unk4, D_800AA998[arg0].unk6, D_800AA998[arg0].unk8, D_800AA998[arg0].unkA, D_800AA998[arg0].unkC, D_800AA998[arg0].unkE);
			break;

		case 1:
			StopFrontendJetStreamEffect(D_800AA998[D_800AA998[arg0].unk8].unk1, D_800AA998[arg0].unkA);
			break;

		case 2:
			CreateFrontendDirectionalSparksEffect(D_800AA998[arg0].unk2, D_800AA998[arg0].unk4, D_800AA998[arg0].unk6, D_800AA998[arg0].unk8, D_800AA998[arg0].unkA, D_800AA998[arg0].unkC, D_800AA998[arg0].unkE, 0xA0, 0xF, 0x32, 0xFF, 0xFF, 0xFF, 1);
			break;

		case 3:
			D_800DE0BE = D_800AA998[arg0].unk8;
			D_800DE0BF = D_800AA998[arg0].unkA;
			break;

		case 4:
			if (languageIndex != 2) {
				CreateFrontendSpurtEffect(D_800AA998[arg0].unk2, D_800AA998[arg0].unk4, D_800AA998[arg0].unk6, D_800AA998[arg0].unk8, D_800AA998[arg0].unkA, D_800AA998[arg0].unkC, 0x1E, 9, D_800AA998[arg0].unkE, 0xFA, 0x55, 1, 0, 0xDC, 1);
			}
			break;

		case 5:
			if (languageIndex != 2) {
				CreateFrontendSpurtEffect(D_800AA998[arg0].unk2, D_800AA998[arg0].unk4, D_800AA998[arg0].unk6, D_800AA998[arg0].unk8, D_800AA998[arg0].unkA, D_800AA998[arg0].unkC, 0x1E, 7, D_800AA998[arg0].unkE, 0x8C, 0x73, 0, 0xA, 0xDC, 0);
			}
			break;

		case 6:
			FreeAllFrontendEffectUnits(0x93);
			break;

		case 7:
			if (D_800DE0B6 == 1) {
				func_8008C73C_5CBEC(D_800AA998[arg0].unk2, D_800AA998[arg0].unk4, D_800AA998[arg0].unk6, 0xFF, 0x78, 0x5A, D_800AA998[arg0].unk8, D_800AA998[arg0].unkA, D_800AA998[arg0].unkC, D_800AA998[arg0].unkE);
			} else {
				func_8008C73C_5CBEC(D_800AA998[arg0].unk2, D_800AA998[arg0].unk4, D_800AA998[arg0].unk6, 0xFF, 0xE6, 0x32, D_800AA998[arg0].unk8, D_800AA998[arg0].unkA, D_800AA998[arg0].unkC, D_800AA998[arg0].unkE);
			}
			break;

		case 8:
			if (D_800AA998[arg0].unkA == 0) {
				func_8008EB20_5EFD0(D_800AA998[arg0].unk2, D_800AA998[arg0].unk4, D_800AA998[arg0].unk6, D_800AA998[arg0].unk8, 0, 0, 0);
			} else if (D_800AA998[arg0].unkA == 1) {
				func_8008EB20_5EFD0(D_800AA998[arg0].unk2, D_800AA998[arg0].unk4, D_800AA998[arg0].unk6, D_800AA998[arg0].unk8, 0, D_800AB448, 0);
			} else if (D_800AA998[arg0].unkA == 2) {
				func_8008EB20_5EFD0(D_800AA998[arg0].unk2, D_800AA998[arg0].unk4, D_800AA998[arg0].unk6, D_800AA998[arg0].unk8, 0, 0, 1);
			} else if (D_800AA998[arg0].unkA == 3) {
				func_8008EB20_5EFD0(D_800AA998[arg0].unk2, D_800AA998[arg0].unk4, D_800AA998[arg0].unk6, D_800AA998[arg0].unk8, 0, D_800AB454, 0);
			}
			break;

		case 9:
			slot = AllocateFrontendGenericFlatEffect(D_800AA998[arg0].unk2, D_800AA998[arg0].unk4, D_800AA998[arg0].unk6, 0, D_800AA998[arg0].unk8);
			SetFrontendGenericFlatEffectColor(slot, D_800AA998[arg0].unkA, D_800AA998[arg0].unkC, D_800AA998[arg0].unkE);
			break;

		case 10:
			func_80084324_547D4(D_800AA998[arg0].unk2, D_800AA998[arg0].unk4, D_800AA998[arg0].unk6, D_800AA998[arg0].unk8, D_800AA998[arg0].unkA, D_800AA998[arg0].unkC, D_800AA998[arg0].unkE, 0xB4);
			break;

		case 11:
			D_800DE0BE = 0xFF;
			D_800DE0BF = 0xFF;
			break;

		case 12:
			AllocateFrontendGenericFlatEffect(D_800AA998[arg0].unk2, D_800AA998[arg0].unk4, D_800AA998[arg0].unk6, 0xA, D_800AA998[arg0].unk8);
			break;

		case 13:
			AllocateFrontendGenericFlatEffect(D_800AA998[arg0].unk2, D_800AA998[arg0].unk4, D_800AA998[arg0].unk6, 0xC, D_800AA998[arg0].unk8);
			break;

		case 14:
			CreateFrontendDirectionalSparksEffect(D_800AA998[arg0].unk2, D_800AA998[arg0].unk4, D_800AA998[arg0].unk6, D_800AA998[arg0].unk8, D_800AA998[arg0].unkA, D_800AA998[arg0].unkC, D_800AA998[arg0].unkE, 0xF0, 0xF, 0x32, 0xC8, 0xA0, 0xA, 1);
			break;

		case 15:
			D_800DE0B6 = 1;
			break;

		case 16:
			D_800DE0B6 = 0;
			break;

		case 17:
			AllocateFrontendGenericFlatEffect(D_800AA998[arg0].unk2, D_800AA998[arg0].unk4, D_800AA998[arg0].unk6, 0xE, 0x46);
			break;

		case 18:
			CreateFrontendLightningEffect(D_800AA998[arg0].unk2, D_800AA998[arg0].unk4, D_800AA998[arg0].unk6, D_800AA998[arg0].unk8, D_800AA998[arg0].unkA, D_800AA998[arg0].unkC, D_800AA998[arg0].unkE);
			break;

		case 19:
			CreateFrontendSpurtEffect(D_800AA998[arg0].unk2, D_800AA998[arg0].unk4, D_800AA998[arg0].unk6, D_800AA998[arg0].unk8, D_800AA998[arg0].unkA, D_800AA998[arg0].unkC, 0xFA, 0x1D, D_800AA998[arg0].unkE, 0x1E, 0xFF, 0xFF, 0xFF, 0xFF, 0);
			break;

		case 20:
			AllocateFrontendGenericFlatEffect(D_800AA998[arg0].unk2, D_800AA998[arg0].unk4, D_800AA998[arg0].unk6, 0xF, D_800AA998[arg0].unk8);
			break;

		case 21:
			AllocateFrontendGenericFlatEffect(D_800AA998[arg0].unk2, D_800AA998[arg0].unk4, D_800AA998[arg0].unk6, 0x10, D_800AA998[arg0].unk8);
			break;

		case 22:
			D_800E1D6A = 0;
			D_800DE0B7 = 1;
			break;

		case 23:
			D_800DE0B7 = 0;
			break;

		case 24:
			AllocateFrontendGenericFlatEffect(D_800AA998[arg0].unk2, D_800AA998[arg0].unk4, D_800AA998[arg0].unk6, 0x11, D_800AA998[arg0].unk8);
			break;

		case 25:
			ClearFrontendGenericFlatEffects();
			break;

		case 26:
			D_800DE0B8 = 1;
			func_80084324_547D4(D_800AA998[arg0].unk2, D_800AA998[arg0].unk4, D_800AA998[arg0].unk6, D_800AA998[arg0].unk8, D_800AA998[arg0].unkA, D_800AA998[arg0].unkC, D_800AA998[arg0].unkE, 0xD48);
			break;

		case 27:
			D_800E1D6A = 1;
			D_800DE0B7 = 1;
			break;

		case 28:
			D_800DE0B9 = 1;
			D_800DE0BB = 0;
			D_800DE0BC = func_80084324_547D4(D_800AA998[arg0].unk2, D_800AA998[arg0].unk4, D_800AA998[arg0].unk6, D_800AA998[arg0].unk8, D_800AA998[arg0].unkA, D_800AA998[arg0].unkC, D_800AA998[arg0].unkE, 0x190);
			break;

		case 29:
			D_800DE0BD = 1;
			CreateFrontendDirectionalSparksEffect(D_800AA998[arg0].unk2, D_800AA998[arg0].unk4, D_800AA998[arg0].unk6, D_800AA998[arg0].unk8, D_800AA998[arg0].unkA, D_800AA998[arg0].unkC, D_800AA998[arg0].unkE, 0x8C, 0x28, 0x64, 0xFF, 0xFF, 0xFF, 1);
			break;
	}
}

// AI - Sets up the 3D rendering pipeline: projection, camera look-at, and viewport
void func_80090648_60AF8(void) {
	s16 i;
	u16 perspNorm;

	gDPPipeSync(displayListCursor++);
	gSPLoadUcode(displayListCursor++, &graphicsUcodeTextPhysical, &graphicsUcodeDataPhysical);

	func_80011E14_12A14(0);
	func_80004CC8_58C8();
	func_80004D38_5938();

	guPerspective((Mtx*)matrixCursor, &perspNorm, (f32)((FrontendCamState*)frontendCamState)->unk3A, D_800D7974, D_800D8510,
				  2500.0f, 1.0f);
	gSPPerspNormalize(displayListCursor++, perspNorm);
	gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_PROJECTION);

	guLookAt((Mtx*)matrixCursor,
			 ((FrontendCamState*)frontendCamState)->unk10.x,
			 ((FrontendCamState*)frontendCamState)->unk10.y,
			 ((FrontendCamState*)frontendCamState)->unk10.z,
			 ((FrontendCamState*)frontendCamState)->unk1C.x,
			 ((FrontendCamState*)frontendCamState)->unk1C.y,
			 ((FrontendCamState*)frontendCamState)->unk1C.z,
			 ((FrontendCamState*)frontendCamState)->unk28.x,
			 ((FrontendCamState*)frontendCamState)->unk28.y,
			 ((FrontendCamState*)frontendCamState)->unk28.z);

	gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_NOPUSH | G_MTX_MUL | G_MTX_PROJECTION);
	gSPMatrix(displayListCursor++, (u32)&D_800AA648_7AAF8, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);

	gDPPipeSync(displayListCursor++);
	gSPClearGeometryMode(displayListCursor++, -1);
	gDPSetCycleType(displayListCursor++, G_CYC_1CYCLE);
	gSPSetGeometryMode(displayListCursor++, G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH);
	gDPSetRenderMode(displayListCursor++, G_RM_AA_ZB_XLU_LINE, G_RM_AA_ZB_XLU_LINE2);
	gDPSetCombineMode(displayListCursor++, G_CC_SHADE, G_CC_SHADE);
	gDPPipeSync(displayListCursor++);

	for (i = 0; i < 0x96; i++) {
		if (D_800DE130[i].type == 1) {
			DrawCometTrailParticles((u8)i);
		} else if (D_800DE130[i].type == 0xA) {
			func_8008C8E0_5CD90();
		}
	}

	gDPPipeSync(displayListCursor++);
}
