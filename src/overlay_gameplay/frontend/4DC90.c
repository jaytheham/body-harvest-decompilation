#include <ultra64.h>
#include "common.h"
#include "core/linker_symbols.h"
#include "linker/segmented_assets.h"
#include "overlay_gameplay/frontend/40720.h"
#include "overlay_gameplay/frontend/data_65530.h"
#include "overlay_gameplay/frontend/data_65570.h"
#include "overlay_gameplay/frontend/data_65DC0.h"
#include "overlay_gameplay/frontend/data_66260.h"
#include "overlay_gameplay/frontend/data_66820.h"
#include "overlay_gameplay/frontend/data_66AA0.h"
#include "overlay_gameplay/frontend/data_68FA0.h"
#include "overlay_gameplay/frontend/linker_symbols.h"
#include "core/animation_channels.h"
#include "overlay_gameplay/frontend/4DC90.h"
#include "overlay_gameplay/frontend/52690.h"
#include "core/53F0.h"
#include "core/1050.h"

void func_8007D7E0_4DC90(void) {
	func_8008F574_5FA24();
	func_8007F3EC_4F89C(&D_800D7A68);

	D_80094998_64E48 = 0;
	D_800D7A84 = 0;
	D_80094934_64DE4 = 1;

	frontendCamState = D_80095080_65530;
	D_800D7A1C = D_800950C0_65570;
	D_800D7A20 = (FrontendMovieResource*)D_80095698_65B48;
	D_800D7A24 = (Unk80080530_Src*)D_80095910_65DC0;
	D_800D7A28 = D_80096540_669F0;
	D_800D7A2C = (u8*)D_80095D9C_6624C;
	D_800D7A30 = (FrontendCamEntry*)D_80095DB0_66260;
	D_800D7A34 = D_80096384_66834;
	D_800D7A38 = D_80096528_669D8;
	D_800D7A3C = (u8*)D_80096370_66820;
	D_800D7A40 = (Unk8007E12CEntry8*)D_80096548_669F8;
	D_800D7A48 = (u8*)D_800965E8_66A98;
	D_800D7A44 = D_800965D8_66A88;
	D_800D7A4C = D_800965F0_66AA0;

	D_800D7A58 = 0x22;
	D_800D7A8D = 0x0F;
}

s32 func_8007D91C_4DDCC(u8 arg0) {
	s32 fadeState;
	s32 flags;
	s32 i;
	s32 lookAtIndex;
	f32 one;

	lookAtIndex = 0;

	if (D_80094934_64DE4 != 0) {
		switch (arg0) {
		case 0:
			func_8007EA0C_4EEBC((s32*)&D_80098FF0_694A0[0]);
			break;
		case 1:
			func_8007EA0C_4EEBC((s32*)&D_80098FF0_694A0[1]);
			break;
		case 2:
			func_8007EA0C_4EEBC((s32*)&D_80098FF0_694A0[2]);
			break;
		default:
			break;
		}
	}

	fadeState = ProcessFrontendMovieEvents();
	i = 0;
	one = 1.0f;
	while (i < D_800D7A58) {
		if (D_800D7A1C[i].unk1C != 0) {
			D_80094944_64DF4 = D_800D7A1C[i].unk29;
			func_80080668_50B18(D_800D7A1C[i].unk8, (AnimChannelState*)&D_800D7B10[D_800D7A1C[i].unk18], one, D_800D7A1C[i].unk19);
			if ((D_800D7A1C[i].unk20 & 0x20) != 0) {
				func_800819C0_51E70(&D_8009499C_64E4C);
			}
		}
		i = (i + 1) & 0xFF;
	}

	if (D_80094948_64DF8) {
		func_80081F9C_5244C();
	}

	one = 1.0f;
	if (D_80094904_64DB4 == 3) {
		gDPPipeSync(displayListCursor++);
		gDPSetAlphaCompare(displayListCursor++, G_AC_THRESHOLD);
		gDPSetRenderMode(displayListCursor++, G_RM_AA_TEX_EDGE, G_RM_NOOP2);
		gDPPipeSync(displayListCursor++);
		func_80005C5C_685C(D_40856F0, 2, 1, 8, 0, 0xB0, 0x140, 0x40, one, one, D_408A6F0);
	}

	func_80081FF0_524A0();
	SetupFrontendCamera();
	func_8008FDF0_602A0();
	if (!fadeState) {
		func_8007EB98_4F048();
	}

	gDPPipeSync(displayListCursor++);
	gDPSetCycleType(displayListCursor++, G_CYC_1CYCLE);
	gDPSetCombineMode(displayListCursor++, G_CC_MODULATEIA, G_CC_MODULATEIA);
	gDPSetRenderMode(displayListCursor++, G_RM_AA_ZB_OPA_SURF, G_RM_AA_ZB_OPA_SURF2);
	gDPSetColorDither(displayListCursor++, G_CD_MAGICSQ);
	gDPSetTextureLUT(displayListCursor++, G_TT_NONE);
	gDPSetTexturePersp(displayListCursor++, G_TP_PERSP);
	gSPTexture(displayListCursor++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_OFF);
	gSPClearGeometryMode(displayListCursor++, 0xFFFFFFFF);
	gSPSetGeometryMode(displayListCursor++, G_ZBUFFER | G_SHADE | G_CULL_BACK | G_LIGHTING | G_SHADING_SMOOTH);

	if (D_80094904_64DB4 == 2) {
		func_80081CAC_5215C(0, 0, 0x6E, 0x78);
	}

	func_8007F580_4FA30(1);
	i = 0;
	while (i < D_800D7A58) {
		if (D_800D7A1C[i].unk1C != 0) {
			if (D_800D7A1C[i].unk28 != 0xFF) {
				gSPDisplayList(displayListCursor++, (Gfx*)D_800D7A40[D_800D7A1C[i].unk28].unk0);
			}

			if ((D_800D7A1C[i].unk20 & 1) != 0) {
				gDPSetRenderMode(displayListCursor++, G_RM_AA_ZB_XLU_SURF, G_RM_AA_ZB_XLU_SURF2);
				gDPSetPrimColor(displayListCursor++, 0, 0, 0xFF, 0xFF, 0xFF, D_800D7A1C[i].unk24);
				gDPSetCombineLERP(displayListCursor++, TEXEL0, 0, SHADE, 0, TEXEL0, 0, PRIMITIVE, 0,
						  TEXEL0, 0, SHADE, 0, TEXEL0, 0, PRIMITIVE, 0);
			} else {
				gDPSetRenderMode(displayListCursor++, G_RM_AA_ZB_OPA_SURF, G_RM_AA_ZB_OPA_SURF2);
				gDPSetCombineLERP(displayListCursor++, PRIMITIVE, 0, SHADE, 0, PRIMITIVE, 0, SHADE, 0,
						  PRIMITIVE, 0, SHADE, 0, PRIMITIVE, 0, SHADE, 0);
			}

			flags = D_800D7A1C[i].unk20;
			if ((flags & 2) != 0) {
				gSPClearGeometryMode(displayListCursor++, G_LIGHTING);
				gDPSetCombineMode(displayListCursor++, G_CC_SHADE, G_CC_SHADE);
				flags = D_800D7A1C[i].unk20;
			}

			if ((flags & 4) != 0) {
				guLookAtReflect((Mtx *)matrixCursor, &D_800D7978[lookAtIndex], ((FrontendCamState*)frontendCamState)->unk10.x, ((FrontendCamState*)frontendCamState)->unk10.y, ((FrontendCamState*)frontendCamState)->unk10.z,
						D_800D7A1C[i].unkC, D_800D7A1C[i].unkE, D_800D7A1C[i].unk10, 0.0f, 1.0f, 0.0f);
				gSPLookAt(displayListCursor++, &D_800D7978[lookAtIndex]);
				lookAtIndex = (lookAtIndex + 1) & 0xFF;
			}
			flags = D_800D7A1C[i].unk20;

			if ((flags & 8) != 0) {
				gSPClearGeometryMode(displayListCursor++, G_CULL_BACK);
			} else {
				gSPSetGeometryMode(displayListCursor++, G_CULL_BACK);
			}

			if (D_800D7A1C[i].unk2A != 0xFF) {
				D_800D8514 = (s32*)D_800D7A44[D_800D7A1C[i].unk2A].unk0;
			} else {
				D_800D8514 = 0;
			}

			if ((D_800D7A1C[i].unk20 & 0x20) != 0) {
				func_80081A50_51F00((FrontendTextureInfo*)&D_8009499C_64E4C);
			}

			if (D_8009494C_64DFC != 0) {
				func_80082074_52524();
			}

			D_80094944_64DF4 = D_800D7A1C[i].unk29;
			func_8007FE8C_5033C((Unk8007FE8CArg*)&D_800D7A1C[i]);

			if ((D_800D7A1C[i].unk20 & 2) != 0) {
				gSPSetGeometryMode(displayListCursor++, G_LIGHTING);
			}

			if (D_800D7A1C[i].unk28 != 0xFF) {
				func_8007F580_4FA30(0);
			}
		}

		i = (i + 1) & 0xFF;
	}

	func_8008FD9C_6024C();
	if (D_800D7970 != 0) {
		switch (D_800D7970) {
		case 1:
		case 2:
			func_8007FBF8_500A8();
			break;
		}
	}
	func_80090648_60AF8();
	return D_80094998_64E48;
}

// US func_8007E12C_4E5DC (src: GUESS, high)
// EU func_8007E8EC_4ED9C
s32 ProcessFrontendMovieEvents(void) {
	Unk8007E12CEntry8* entry;
	FrontendMovieResource* argEntry;
	Unk80080530_Dst* dst;
	FrontendLightTrack* lightTrack;
	u8 arg;
	Unk8007E12CEntry8* descriptor;
	u8 i;
	volatile s32 returnValue;
	Unk8007E12CEntry8* audio;
	s32 op;
	u8 one;

	returnValue = 0;
	entry = &((Unk8007E12CEntry8*)D_800D7A54)[D_800D7A5C];
	if (entry->unk0 == D_80094900_64DB0) {
		while (1) {
			op = entry->unk4;
			switch (op) {
				case 0:
					argEntry = &D_800D7A20[entry->unk5];
					dst = &D_800D7A1C[argEntry->objectIndex];
					dst->unk8 = AllocateAnimationBuffer(argEntry->stream->frameCount);
					dst->unk29 = argEntry->flags;
					LoadAnimationBuffer(dst->unk8, (AnimChannelState*)&D_800D7B10[dst->unk18], argEntry->stream, 1, dst->unk19);
					break;
				case 1:
					D_80094930_64DE0 = 1;
					func_8007EE8C_4F33C(((s32**)D_800D7A2C)[entry->unk5]);
					break;
				case 2:
					break;
				case 3:
					arg = entry->unk5;
					one = 1;
					if ((one == arg) || (arg == 2)) {
						func_8007FBC8_50078(arg);
						arg = ((Unk8007E12CEntry8*)D_800D7A54)[D_800D7A5C].unk5;
					}
					D_800D7970 = arg;
					break;
				case 4:
					D_80094904_64DB4 = entry->unk5;
					break;
				case 5:
					arg = entry->unk5;
					if ((D_800313D0_31FD0 == 2) && (arg == 0x13)) {
						break;
					}
					dst = &D_800D7A1C[arg];
					dst->unk28 = 0xFF;
					dst->unk29 = 0xFF;
					dst->unk2A = 0xFF;
					dst->unk1C = 1;
					func_80080F8C_5143C((AnimChannelState*)&D_800D7B10[D_800D7A84], dst->resource.pose, dst->unk19);
					FreeAnimationBuffer((FrontendStreamSlot*)dst->unk8);
					dst->unk18 = D_800D7A84;
					D_800D7A84 += dst->unk19;
					break;
				case 6:
					arg = entry->unk5;
					if ((D_800313D0_31FD0 == 2) && (arg == 0x13)) {
						break;
					}
					dst = &D_800D7A1C[arg];
					FreeAnimationBuffer((FrontendStreamSlot*)dst->unk8);
					dst->unk1C = 0;
					break;
				case 7:
					D_800D8510 = 1.0f;
					D_80094900_64DB0 = 0;
					D_80094930_64DE0 = 0;
					FreeAllAnimationBuffers();
					D_800DE068 = D_800D88E8;
					D_800D7A84 = 0;
					for (i = 0; i < D_800D7A58; i++) {
						D_800D7A1C[i].unk1C = 0;
					}
					D_800D7970 = 0;
					for (i = 0; i < D_800D7A8D; i++) {
						D_800D7A34[i].unk18 = 0;
					}
					D_800D7974 = 1.33333337f;
					D_800AC0E4_7C594 = 0.0f;
					break;
				case 8:
					D_80094998_64E48 = 1;
					returnValue = 1;
					break;
				case 9:
					D_80094930_64DE0 = 0;
					func_8007EE0C_4F2BC(&D_800D7A30[entry->unk5]);
					break;
				case 10:
					newAmbientLight = D_800D7A38[entry->unk5];
					D_800D8530.unk14 = D_800D7A38[entry->unk5].r;
					D_800D8530.unk15 = D_800D7A38[entry->unk5].g;
					D_800D8530.unk16 = D_800D7A38[entry->unk5].b;
					break;
				case 11:
					D_800D7A34[entry->unk5].unk18 = 1;
					break;
				case 12:
					D_800D7A34[entry->unk5].unk18 = 0;
					break;
				case 13:
					lightTrack = ((FrontendLightTrack**)D_800D7A3C)[entry->unk5];
					if (lightTrack->destination == 0xFF) {
						func_8007FB90_50040((s32*)&D_800D8530, (s32*)lightTrack);
					} else {
						func_8007FB90_50040((s32*)&D_800D7A34[lightTrack->destination], (s32*)lightTrack);
					}
					break;
				case 14:
					func_8008F574_5FA24();
					D_800D7A60++;
					D_800D7A54 = ((Unk8007E12CEntry8**)D_800D7A50)[D_800D7A60];
					D_800D7A5C = 0;
					D_80094900_64DB0 = 0;
					break;
				case 16:
					func_80080530_509E0(&D_800D7A24[entry->unk5]);
					break;
				case 17:
					for (i = 0; i < D_800D7A8D; i++) {
						D_800D7A34[i].unk18 = 0;
					}
					break;
				case 18:
					D_800D7B08.r = D_800D7A38[entry->unk5].r;
					D_800D7B08.g = D_800D7A38[entry->unk5].g;
					D_800D7B08.b = D_800D7A38[entry->unk5].b;
					D_800D7B0C = D_800D7B08;
					break;
				case 19:
					D_80094908_64DB8 = entry->unk5;
					break;
				case 20:
					arg = entry->unk5;
					descriptor = &D_800D7A40[arg];
					dst = &D_800D7A1C[descriptor->unk4];
					dst->unk28 = arg;
					break;
				case 21:
					dst = &D_800D7A1C[entry->unk5];
					dst->unk28 = 0x15;
					break;
				case 22:
					D_800D8510 = (u32)entry->unk5;
					break;
				case 23:
					arg = entry->unk5;
					descriptor = &D_800D7A44[arg];
					dst = &D_800D7A1C[descriptor->unk4];
					dst->unk2A = arg;
					break;
				case 24:
					D_800D7974 = ((f32*)D_800D7A48)[entry->unk5];
					break;
				case 25:
					func_8008FE98_60348(entry->unk5);
					break;
				case 26:
					D_800D7B0C.r = D_800D7A38[entry->unk5].r;
					D_800D7B0C.g = D_800D7A38[entry->unk5].g;
					D_800D7B0C.b = D_800D7A38[entry->unk5].b;
					break;
				case 27:
					D_8009490C_64DBC = entry->unk5;
					break;
				case 28:
					D_800AC0E4_7C594 = 0.00999999978f;
					break;
				case 29:
					D_8009499C_64E4C.unk20 = 1;
					break;
				case 30:
					audio = &((Unk8007E12CEntry8*)(void*)D_800D7A4C)[entry->unk5];
					if (audio->unk4 != 6) {
						D_800D8524 = audio->unk4;
						D_800D8520 = D_800D7A4C[entry->unk5].unk0;
					} else {
						D_800D8518 = audio->unk0;
						D_800D851C = D_800D7A4C[entry->unk5].unk4;
					}
					break;
				case 31:
					D_80094948_64DF8 = 1;
					break;
				case 32:
					D_80094948_64DF8 = 0;
					break;
				case 33:
					D_800D8528 = (u32)entry->unk5;
					break;
				case 34:
					D_8009494C_64DFC = entry->unk5;
					D_80094950_64E00 = 0.0f;
					break;
				default:
					osSyncPrintf("INVALID MOVIE EVENT!!!!!\n");
					break;
			}

			if ((returnValue == 0) && (op != 0xE)) {
				D_800D7A5C++;
			}

			if (returnValue != 0) {
				break;
			}

			entry = &((Unk8007E12CEntry8*)D_800D7A54)[D_800D7A5C];
			if (entry->unk0 != D_80094900_64DB0) {
				break;
			}
		}

	}
	return returnValue;
}

void func_8007EA0C_4EEBC(s32* arg0) {
	u8 v1;

	D_80094900_64DB0 = 0;
	D_800D7A60 = 0;
	D_800D7A5C = 0;
	D_800D7A84 = 0;
	D_800D7970 = 0;
	D_80094930_64DE0 = 0;

	D_800D7A50 = (Unk8007E12CEntry8**)*arg0;
	D_800D7A54 = ((Unk8007E12CEntry8**)D_800D7A50)[D_800D7A60];

	for (v1 = 0; v1 < D_800D7A58; v1++) {
		D_800D7A1C[v1].unk1C = 0;
		D_800D7A1C[v1].unk8 = NULL;
	}
	v1 = 0;

	D_800D7B08.r = 0;
	D_800D7B08.g = 0;
	D_800D7B08.b = 0;
	D_80094908_64DB8 = 7;

	func_8007EBB0_4F060();

	newAmbientLight.r = 0;
	newAmbientLight.g = 0;
	newAmbientLight.b = 0;
	D_80094934_64DE4 = 0;

	for (; v1 < 10; v1++) {
		D_800D8550[v1] = NULL;
	}

	D_800DE068 = D_800D88E8;
	D_800D8518 = 0;
	D_800D8520 = 0;
	D_80094948_64DF8 = 0;
	D_800D8528 = 0.0f;
	D_8009494C_64DFC = 0;
	D_80094950_64E00 = 0.0f;
	D_80094904_64DB4 = 0;
}

void func_8007EB98_4F048(void) {
	D_80094900_64DB0++;
}

void func_8007EBB0_4F060(void) {
}

// US func_8007EBB8_4F068 (src: GUESS, high)
// EU func_8007F378_4F828
void SetupFrontendCamera(void) {
	u16 perspNorm;
	volatile s32 pad[4];

	func_8000345C_405C(0x20);

	if (D_80094930_64DE0 != 0) {
		func_8007EEE0_4F390();
		func_8007F188_4F638((Vec3f*)&((FrontendCamState*)frontendCamState)->unk10,
							 (Vec3f*)&((FrontendCamState*)frontendCamState)->unk1C,
							 (Vec3f*)&((FrontendCamState*)frontendCamState)->unk28,
							 ((FrontendCamState*)frontendCamState)->unk38,
							 (u16)((FrontendCamState*)frontendCamState)->unk36,
							 (u16)((FrontendCamState*)frontendCamState)->unk34,
							 ((FrontendCamState*)frontendCamState)->unk3C);
	}

	if ((((FrontendCamState*)frontendCamState)->unk10.x == ((FrontendCamState*)frontendCamState)->unk1C.x)
		&& (((FrontendCamState*)frontendCamState)->unk10.z == ((FrontendCamState*)frontendCamState)->unk1C.z)) {
		osSyncPrintf("ERROR: guLookAt is going to CRASH.\n");
	}

	guPerspective(matrixCursor, &perspNorm, (f32)((FrontendCamState*)frontendCamState)->unk3A, D_800D7974, D_800D8510, 4000.0f, 1.0f);
	gSPPerspNormalize(displayListCursor++, perspNorm);
	gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_PROJECTION);

	guLookAt(matrixCursor,
		((FrontendCamState*)frontendCamState)->unk10.x,
		((FrontendCamState*)frontendCamState)->unk10.y,
		((FrontendCamState*)frontendCamState)->unk10.z,
		((FrontendCamState*)frontendCamState)->unk1C.x + D_800D8528,
		((FrontendCamState*)frontendCamState)->unk1C.y + D_800D8528,
		((FrontendCamState*)frontendCamState)->unk1C.z,
		((FrontendCamState*)frontendCamState)->unk28.x,
		((FrontendCamState*)frontendCamState)->unk28.y,
		((FrontendCamState*)frontendCamState)->unk28.z);
	gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_NOPUSH | G_MTX_MUL | G_MTX_PROJECTION);
	gSPMatrix(displayListCursor++, &D_80094958_64E08, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);

	ComputeBillboardAxes(matrixCursor - 1);
	func_800839F0_53EA0(&((FrontendCamState*)frontendCamState)->unk10.x, &((FrontendCamState*)frontendCamState)->unk1C.x);
}

// AI - Copies a frontend camera entry's position/rotation into the active playback camera state
void func_8007EE0C_4F2BC(FrontendCamEntry* arg0) {
	if (!D_80094938_64DE8) {
		((FrontendCamState*)frontendCamState)->unk10 = *(Vec3f*)&arg0->unk0;
		((FrontendCamState*)frontendCamState)->unk1C = *(Vec3f*)&arg0->unkC;
		((FrontendCamState*)frontendCamState)->unk34 = arg0->unk18;
		((FrontendCamState*)frontendCamState)->unk3A = arg0->unk1A - 10;
		((FrontendCamState*)frontendCamState)->unk3C = arg0->unk1C;
	}
}

// AI - Initializes the global frontend playback block (D_800D7A18) from a pointer-to-pointer source.
void func_8007EE8C_4F33C(s32** arg0) {
	frontendCamState[2] = 0;
	if (*arg0 != 0) {
		frontendCamState[3] = (s32)arg0;
		frontendCamState[0] = (s32)*arg0;
		frontendCamState[1] = (*arg0)[5];
		return;
	}
	frontendCamState[3] = 0;
}

s32 func_8007EEE0_4F390(void) {
	FrontendCamKeyframe* keyframe;
	void* data;
	s32 remaining;
	s32 total;
	s32 elapsed;
	s32 angleX;
	s32 angleY;
	s32 angleZ;
	s32 fov;
	f32 t;

	if (((FrontendCamState*)frontendCamState)->unkC != 0) {
		data = (void*)((FrontendCamState*)frontendCamState)->unk0;
		keyframe = data;
		remaining = ((FrontendCamState*)frontendCamState)->unk4;
		if (remaining <= 0) {
			((FrontendCamState*)frontendCamState)->unk36 = keyframe->unkA;
			((FrontendCamState*)frontendCamState)->unk38 = keyframe->unkC;
			((FrontendCamState*)frontendCamState)->unk34 = keyframe->unkE;
			((FrontendCamState*)frontendCamState)->unk1C.x = keyframe->unk4;
			((FrontendCamState*)frontendCamState)->unk1C.y = keyframe->unk6;
			((FrontendCamState*)frontendCamState)->unk1C.z = keyframe->unk8;
			((FrontendCamState*)frontendCamState)->unk3C = keyframe->unk10;
			((FrontendCamState*)frontendCamState)->unk8++;

			data = (void*)((FrontendCamState*)frontendCamState)->unkC;
			remaining = ((FrontendCamState*)frontendCamState)->unk8;
			if (remaining == ((FrontendCamTrack*)data)->unk4) {
				((FrontendCamState*)frontendCamState)->unkC = 0;
			} else {
				((FrontendCamState*)frontendCamState)->unk0 = (s32)(&((FrontendCamTrack*)data)->unk0[remaining]);
				((FrontendCamState*)frontendCamState)->unk4 = ((FrontendCamKeyframe*)((FrontendCamState*)frontendCamState)->unk0)->unk14;
			}
		} else {
			total = ((FrontendCamKeyframe*)data)->unk14;
			elapsed = total - remaining;
			t = 1.0f / (f32)(total - elapsed);
			data = &D_800D7974;
			*((f32*)data) = *((f32*)data) + (keyframe->unk0 - *((f32*)data)) * t;

			((FrontendCamState*)frontendCamState)->unk1C.x = ((f32)keyframe->unk4 - ((FrontendCamState*)frontendCamState)->unk1C.x) * t + ((FrontendCamState*)frontendCamState)->unk1C.x;
			((FrontendCamState*)frontendCamState)->unk1C.y = ((f32)keyframe->unk6 - ((FrontendCamState*)frontendCamState)->unk1C.y) * t + ((FrontendCamState*)frontendCamState)->unk1C.y;
			((FrontendCamState*)frontendCamState)->unk1C.z = ((f32)keyframe->unk8 - ((FrontendCamState*)frontendCamState)->unk1C.z) * t + ((FrontendCamState*)frontendCamState)->unk1C.z;
			angleX = ((FrontendCamState*)frontendCamState)->unk36;
			((FrontendCamState*)frontendCamState)->unk36 = (s16)((f32)(keyframe->unkA - angleX) * t + (f32)angleX);
			angleY = ((FrontendCamState*)frontendCamState)->unk38;
			((FrontendCamState*)frontendCamState)->unk38 = (s16)((f32)(keyframe->unkC - angleY) * t + (f32)angleY);
			angleZ = ((FrontendCamState*)frontendCamState)->unk34;
			((FrontendCamState*)frontendCamState)->unk34 = (s16)((f32)(keyframe->unkE - angleZ) * t + (f32)angleZ);
			fov = ((FrontendCamState*)frontendCamState)->unk3C;
			((FrontendCamState*)frontendCamState)->unk3C = (s16)((f32)fov + (f32)(keyframe->unk10 - fov) * t);

			if (elapsed) {}
		}

		((FrontendCamState*)frontendCamState)->unk4--;
		return 1;
	}
	return 0;
}

void func_8007F188_4F638(Vec3f* arg0, Vec3f* arg1, Vec3f* arg2, s16 arg3, u16 arg4, u16 arg5, s16 arg6) {
	Vec3f sp44;
	f32 sp40;
	f32 sp3C;
	f32 sp38;
	f32 sp34;
	f32 temp_f2;
	u32 sp28;

	sp28 = (u16)arg3;
	sp38 = (f32)((f64)sins(sp28) / 32768.0);
	sp34 = (f32)((f64)coss(sp28) / 32768.0);
	sp28 = arg4;
	sp40 = (f32)((f64)sins(sp28) / 32768.0);
	sp3C = (f32)((f64)coss(sp28) / 32768.0);
	sp28 = arg5;
	temp_f2 = (f32)((f64)sins(sp28) / 32768.0);
	arg3 = coss(sp28);

	((f32*)&sp44)[0] = 0.0f;
	((f32*)&sp44)[1] = 0.0f;
	((f32*)&sp44)[2] = 1.0f;
	*arg0 = sp44;
	sp44.x = arg0->x;
	sp44.y = (arg0->y * sp3C) - (arg0->z * sp40);
	sp44.z = (arg0->y * sp40) + (arg0->z * sp3C);
	arg0->x = (sp44.z * sp38) + (sp44.x * sp34);
	arg0->y = sp44.y;
	arg0->z = (sp44.z * sp34) - (sp44.x * sp38);

	sp44.x = 0.0f;
	sp44.z = 0.0f;
	((f32*)&sp44)[1] = 1.0f;
	if (sp28) {
		sp38 = 1.0f;
	} else {
		sp38 = 1.0f;
	}
	arg2->x = 0.0f - (sp38 * temp_f2);
	arg2->y = (sp44.x * temp_f2) + (sp44.y * (f32)((f64)arg3 / 32768.0));
	arg2->z = sp44.z;

	if (arg6 == 0) {
		arg6 = 0;
	}
	temp_f2 = -arg6;
	arg0->x = arg0->x * temp_f2;
	arg0->y = arg0->y * temp_f2;
	arg0->z = arg0->z * temp_f2;
	arg0->x = arg0->x + arg1->x;
	arg0->y = arg0->y + arg1->y;
	arg0->z = arg0->z + arg1->z;
}

void func_8007F3EC_4F89C(FrontendStruct* arg0) {
	arg0->unk12 = 0;
	arg0->unk10 = 0;
}

void func_8007F3F8_4F8A8(FrontendStruct* arg0, Light* arg1) {
	s32 pad0[7];
	f32 cosY;
	f32 sinY;
	s32 pad1;
	f32 sinX;
	f32 cosX;
	s32 pad2;
	f32 scale;
	s32 pad3;
	f32 z;
	f64 radians;
	f64 degrees;

	radians = 6.283185307;
	degrees = 360.0;
	sinY = sinf((f32)((f32)arg0->unk12 * radians / degrees));
	cosY = cosf((f32)((f32)arg0->unk12 * radians / degrees));
	sinX = sinf((f32)((f32)arg0->unk10 * radians / degrees));
	cosX = cosf((f32)((f32)arg0->unk10 * radians / degrees));

	scale = 100.0f;

	z = 0 * sinX + 1 * cosX;
	arg1->l.dir[0] = (-(z * sinY + 0 * cosY) * scale);
	arg1->l.dir[1] = (-(0 * cosX - 1 * sinX) * scale);
	arg1->l.dir[2] = (-(z * cosY - 0 * sinY) * scale);
}

void func_8007F580_4FA30(s32 arg0) {
	u8 lightCount;
	u8 iter;
	u8 nextCount;
	Unk80080588Entry1C* source;
	Unk80080588Entry1C* sourceList;
	Lights1* light;
	Light* buffer;

	lightCount = 0;
	iter = 0;
	if (D_800D7A8D > 0) {
		buffer = D_800D7A90.slots;
		for (sourceList = ((FrontendResourcePointers*)&frontendCamState)->lightSources;;) {
			if (sourceList[iter].unk18 != 0) {
				if (arg0 != 0) {
					func_8007F830_4FCE0(&sourceList[iter]);
					sourceList = D_800D7A34;
				}

				light = (Lights1*)&D_800D7A90.slots[lightCount];
				if (lightCount && sourceList) {}
				if (buffer) {}
				if (&sourceList[lightCount]) {}
				func_8007F3F8_4F8A8((FrontendStruct*)&sourceList[iter], &light->l[0]);
				sourceList = D_800D7A34;
				nextCount = lightCount;
				nextCount++;
				light->l[0].l.col[0] = sourceList[iter].unk14;
				light->l[0].l.colc[0] = sourceList[iter].unk14;
				light->l[0].l.col[1] = sourceList[iter].unk15;
				light->l[0].l.colc[1] = sourceList[iter].unk15;
				light->l[0].l.col[2] = sourceList[iter].unk16;
				light->l[0].l.colc[2] = sourceList[iter].unk16;
				lightCount = nextCount;
			}
			iter++;
			if (iter >= D_800D7A8D) {
				break;
			}
		}
		iter = 0;
	}

	if (arg0 != 0) {
		func_8007F830_4FCE0(&D_800D8530);
		source = &D_800D8530;
		newAmbientLight.r = source->unk14;
		newAmbientLight.g = source->unk15;
		newAmbientLight.b = source->unk16;
	}

	D_800D7A90.lights.a.l.col[0] = newAmbientLight.r;
	D_800D7A90.lights.a.l.colc[0] = newAmbientLight.r;
	D_800D7A90.lights.a.l.col[1] = newAmbientLight.g;
	D_800D7A90.lights.a.l.colc[1] = newAmbientLight.g;
	D_800D7A90.lights.a.l.col[2] = newAmbientLight.b;
	D_800D7A90.lights.a.l.colc[2] = newAmbientLight.b;

	if (lightCount == 0) {
		light = (Lights1*)&D_800D7A90.slots[lightCount];
		if (lightCount) {}
		nextCount = lightCount;
		nextCount++;
		light->l[0].l.col[0] = 0;
		light->l[0].l.colc[0] = 0;
		light->l[0].l.col[1] = 0;
		light->l[0].l.colc[1] = 0;
		light->l[0].l.col[2] = 0;
		light->l[0].l.colc[2] = 0;
		light->l[0].l.dir[0] = 0;
		light->l[0].l.dir[1] = 0;
		light->l[0].l.dir[2] = 0;
		lightCount = nextCount;
	}

	for (iter = 0; iter < lightCount; iter++) {
		gSPLight(displayListCursor++, &((Lights1*)&D_800D7A90.slots[iter])->l[0], iter + 1);
	}
	gSPLight(displayListCursor++, &D_800D7A90.slots[0], lightCount + 1);
	gSPNumLights(displayListCursor++, D_80094910_64DC0[lightCount]);
}

void func_8007F830_4FCE0(Unk80080588Entry1C* arg0) {
	FrontendLightTrack* track;
	void* data;
	FrontendLightKeyframe* keyframe;
	s32 remaining;
	s32 index;
	s32 total;
	s32 elapsed;
	s32 angleX;
	s32 angleY;
	u32 red;
	u32 green;
	u32 blue;
	f32 factor;
	track = ((FrontendLightAnimState*)arg0)->unkC;
	if (track != NULL) {
		keyframe = (FrontendLightKeyframe*)track;
		if (keyframe) {}
		data = ((FrontendLightAnimState*)arg0)->unk0;
		keyframe = data;
		remaining = ((FrontendLightAnimState*)arg0)->unk4;
		if (remaining <= 0) {
			((FrontendLightAnimState*)arg0)->unk12 = keyframe->unk2;
			((FrontendLightAnimState*)arg0)->unk10 = keyframe->unk0;
			((FrontendLightAnimState*)arg0)->unk8++;
			index = ((FrontendLightAnimState*)arg0)->unk8;
			data = track;
			if (index == ((FrontendLightTrack*)data)->unk4) {
				((FrontendLightAnimState*)arg0)->unkC = NULL;
			} else {
				((FrontendLightAnimState*)arg0)->unk0 = &((FrontendLightTrack*)data)->unk0[index];
				((FrontendLightAnimState*)arg0)->unk4 = ((FrontendLightAnimState*)arg0)->unk0->unk8;
			}
		} else {
			total = ((FrontendLightKeyframe*)data)->unk8;
			elapsed = total - remaining;
			factor = 1.0f / (f32)(total - elapsed);
			angleX = ((FrontendLightAnimState*)arg0)->unk12;
			((FrontendLightAnimState*)arg0)->unk12 = (f32)angleX + (keyframe->unk2 - angleX) * factor;
			angleY = ((FrontendLightAnimState*)arg0)->unk10;
			((FrontendLightAnimState*)arg0)->unk10 = (f32)angleY + (keyframe->unk0 - angleY) * factor;
			data = &((FrontendLightAnimState*)arg0)->unk14;
			red = *(u8*)data;
			((FrontendLightAnimState*)arg0)->unk14 = (f32)red + (keyframe->unk4 - (s32)red) * factor;
			green = ((FrontendLightAnimState*)arg0)->unk15;
			((FrontendLightAnimState*)arg0)->unk15 = (f32)green + (keyframe->unk5 - (s32)green) * (1.0f / (f32)(total - elapsed));
			blue = ((FrontendLightAnimState*)arg0)->unk16;
			((FrontendLightAnimState*)arg0)->unk16 = (f32)blue + (keyframe->unk6 - (s32)blue) * factor;

			if (elapsed) {}
		}
		((FrontendLightAnimState*)arg0)->unk4--;
	}
}

void func_8007FB90_50040(s32* arg0, s32* arg1) {
	arg0[2] = 0;
	if (arg1[0] != 0) {
		arg0[3] = (s32)arg1;
		arg0[0] = arg1[0];
		arg0[1] = ((s32*)arg1[0])[2];
		return;
	}
	arg0[3] = 0;
}

void func_8007FBC8_50078(u8 arg0) {
	if (arg0 == 1) {
		D_800D7971 = -1;
	} else {
		D_800D7971 = 0;
	}
}

void func_8007FBF8_500A8(void)
{
	if (D_800D7970 == 1)
	{
		if ((D_800D7971 - D_80094908_64DB8) < 0)
		{
			D_800D7971 = 0;
			D_800D7970 = 0;
		}
		else
		{
			D_800D7971 = D_800D7971 - D_80094908_64DB8;
		}
	}
	else if ((D_800D7971 + D_80094908_64DB8) >= 0x100)
	{
		D_800D7971 = 0xFF;
	}
	else
	{
		D_800D7971 = D_800D7971 + D_80094908_64DB8;
	}

	if (D_800D7B08.r != D_800D7B0C.r)
	{
		if (D_800D7B0C.r < D_800D7B08.r)
		{
			D_800D7B08.r = MAX(D_800D7B0C.r, (((s16)D_800D7B08.r) - D_8009490C_64DBC));
		}
		else
		{
			D_800D7B08.r = MIN(D_800D7B0C.r, (((s16)D_800D7B08.r) + D_8009490C_64DBC));
		}
	}

	if (D_800D7B08.g != D_800D7B0C.g)
	{
		if (D_800D7B0C.g < D_800D7B08.g)
		{
			D_800D7B08.g = MAX(D_800D7B0C.g, (((s16)D_800D7B08.g) - D_8009490C_64DBC));
		}
		else
		{
			D_800D7B08.g = MIN(D_800D7B0C.g, (((s16)D_800D7B08.g) + D_8009490C_64DBC));
		}
	}

	if (D_800D7B08.b != D_800D7B0C.b)
	{
		if (D_800D7B0C.b < D_800D7B08.b)
		{
			D_800D7B08.b = MAX(D_800D7B0C.b, (((s16)D_800D7B08.b) - D_8009490C_64DBC));
		}
		else
		{
			D_800D7B08.b = MIN(D_800D7B0C.b, (((s16)D_800D7B08.b) + D_8009490C_64DBC));
		}
	}
	gDPPipeSync(displayListCursor++);
	gDPSetRenderMode(displayListCursor++, G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2);
	gDPSetCombineMode(displayListCursor++, G_CC_PRIMITIVE, G_CC_PRIMITIVE);
	gDPSetPrimColor(displayListCursor++, 0, 0, D_800D7B08.r, D_800D7B08.g, D_800D7B08.b, D_800D7971);
	gDPFillRectangle(displayListCursor++, 0, 0, 320, 240);
}

void func_8007FE8C_5033C(Unk8007FE8CArg* arg0) {
	s32 sp64[3];
	Unk80052B40 sp5C;
	Unk80052B40 sp54;
	Unk80052B40 sp4C;
	Unk800801BCEntry* entry;

	sp4C = D_800949C0_64E70;
	entry = &D_800D7B10[arg0->unk18];
	sp5C.unk0 = arg0->unkC;
	sp5C.unk2 = arg0->unkE;
	sp5C.unk4 = arg0->unk10;
	sp54.unk0 = arg0->unk14;
	sp54.unk2 = arg0->unk16;
	sp54.unk4 = arg0->unk12;

	func_800039D0_45D0(&sp5C, &sp54, &sp4C, matrixCursor);

	gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_PUSH | G_MTX_MUL | G_MTX_MODELVIEW);

	sp54.unk0 = entry->unk2 << 3;
	sp54.unk2 = entry->unk4 << 3;
	sp54.unk4 = entry->unk0 << 3;
	sp64[0] = (s32)(entry->unk8 * 65536.0f);
	sp64[1] = (s32)(entry->unkC * 65536.0f);
	sp64[2] = (s32)(entry->unk10 * 65536.0f);

	if (D_80094944_64DF4 == 1) {
		func_8000C81C_D41C(sp64, &sp54.unk0, 0, matrixCursor);
	} else {
		func_80080B80_51030(sp64, &sp54.unk0, 0, matrixCursor);
	}

	gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_NOPUSH | G_MTX_MUL | G_MTX_MODELVIEW);

	gSPSegment(displayListCursor++, 0x07, K0_TO_PHYS(matrixCursor));

	if (D_800D8518 != 0) {
		gSPSegment(displayListCursor++, D_800D851C, (D_800D8518 & 0xFFFFFF) + D_8006AA70);
	}

	if (D_800D8520 != 0) {
		gSPSegment(displayListCursor++, D_800D8524, (D_800D8520 & 0xFFFFFF) + D_8006AA70);
	}

	func_800801BC_5066C(entry, arg0->unk19);

	if ((arg0->unk20 & 0x10) != 0) {
		func_80081290_51740();
	} else {
		gSPDisplayList(displayListCursor++, (u32)arg0->unk0);
	}

	gSPPopMatrix(displayListCursor++, G_MTX_MODELVIEW);
}

void func_800801BC_5066C(Unk800801BCEntry* arg0, u8 arg1) {
	u8 var_s1;
	Vec3s sp60;
	Vec3i sp54;
	void* record;

	for (var_s1 = 1; var_s1 != arg1; var_s1++) {
		record = &arg0[var_s1];

			sp60.x = ((Unk800801BCEntry*)record)->unk2 << 3;
			sp60.y = ((Unk800801BCEntry*)record)->unk4 << 3;
			sp60.z = ((Unk800801BCEntry*)record)->unk0 << 3;
			sp54.x = (s32)(((Unk800801BCEntry*)record)->unk8 * 65536.0f);
			sp54.y = (s32)(((Unk800801BCEntry*)record)->unkC * 65536.0f);
			sp54.z = (s32)(((Unk800801BCEntry*)record)->unk10 * 65536.0f);

			if ((D_800D8514 != NULL) && (D_800D8514[var_s1] == 0)) {
				sp54.x = 0x13880000;
				sp54.y = 0x13880000;
				sp54.z = 0x13880000;
			}

			if (D_80094944_64DF4 == 1) {
				record = matrixCursor;
				matrixCursor++;
				func_8000C81C_D41C(&sp54.x, &sp60.x, 0, record);
			} else {
				record = matrixCursor;
				matrixCursor++;
				func_80080B80_51030(&sp54.x, &sp60.x, 0, record);
			}

	}
}

// Called during start movie, mostly before scene changes
// US func_8008035C_5080C (src: GUESS, medium)
// EU func_80080B1C_50FCC
void* LoadAnimationBuffer(FrontendStreamSlot* arg0, AnimChannelState* arg1, FrontendStreamHeader* arg2, s32 arg3, u8 arg4) {
	u8 i;
	s32 copiedCount;
	s32 byteOffset;

	arg0->unk54 = arg2;

	arg0->header = *arg2;

	copiedCount = 0;
	byteOffset = 0;
	if (arg2->frameCount != 0) {
		do {
			*(AnimFrameData14*)&((u8*)arg0->unk50)[byteOffset] = ((AnimFrameData14*)&arg2[1])[copiedCount];
			byteOffset += sizeof(AnimFrameData14);
			copiedCount++;
		} while ((u32)copiedCount < arg2->frameCount);
	}

	for (i = 0; i != arg4; i++) {
			AnimChannelState* state;

			state = &arg1[i];
			state->keyframeIndex = 0;
			state->keyframeCount = arg0->header.channels[i].count;
			if (state->keyframeCount >= 0x65) {
				osSyncPrintf("ERROR: Too many keyframes for buffers! 100 KF Maximum!\n");
			}

			func_80080AD4_50F84(arg0, state, i);
			if (arg3 != 0) {
				state->unk0 = state->unk2A;
				state->unk2 = state->unk2C;
				state->unk4 = state->unk2E;
				state->posX = (f32)state->unk24;
				state->posY = (f32)state->unk26;
				state->posZ = (f32)state->unk28;
				state->keyframeIndex += 1;

				func_80080AD4_50F84(arg0, state, i);
			}

	}

	return arg2;
}

void func_80080530_509E0(Unk80080530_Src* arg0) {
	Unk80080530_Dst* dst;

	dst = &D_800D7A1C[arg0->unkC];
	dst->unkC = arg0->unk0;
	dst->unkE = arg0->unk2;
	dst->unk10 = arg0->unk4;
	dst->unk14 = arg0->unk8;
	dst->unk12 = arg0->unk6;
	dst->unk16 = arg0->unkA;
}

// ambient light ?
// US func_80080588_50A38 (src: GUESS, high)
// EU func_80080D48_511F8
void SetFrontendLighting(u8 arg0) {
	Unk80080588Entry5 *selection;
	u8 color;
	u8 i;

	selection = &D_800D7A28[arg0];
	color = selection->unk0;
	if (color != 0xFF) {
		newAmbientLight = D_800D7A38[color];
		osSyncPrintf("newAmbientLight r: %d g: %d b: %d\n", newAmbientLight.r, newAmbientLight.g, newAmbientLight.b);
	}
	for (i = 0; i < 3; i++) {
		color = selection->lights[i];
		if (color != 0xFF) {
			D_800D7A34[color].unk18 = 1;
		}
	}
}

// AI - Iterates over arg3 AnimChannelState entries in arg1, interpolating rotation/position fields toward target fields by fraction arg2/(unk20-unk1C)
void func_80080668_50B18(FrontendStreamSlot *arg0, AnimChannelState *arg1, f32 arg2, u8 arg3) {
	f32 z;
	f32 x;
	f32 y;
	f32 elapsed;
	f32 duration;
	f32 targetRotation[3];
	f32 rotation[3];
	f32 fraction;
	f32 scale;
	f64 units;
	f64 degrees;
	u8 i;
	AnimChannelState *channel;

	i = 0;
	if (arg3 != 0) {
		scale = 4096.0f;
		units = 4096.0;
		if (scale) {}
		if (units) {}
		degrees = 180.0;
		do {
			channel = &arg1[i];
			if (channel->keyframeCount != 0) {
				elapsed = channel->elapsedTime;
				duration = channel->duration;
				fraction = arg2 / (duration - elapsed);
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
				channel->elapsedTime += arg2;
				if (channel->duration <= channel->elapsedTime) {
					channel->posX = channel->unk24;
					channel->posY = ((volatile AnimChannelState*)channel)->unk26;
					channel->posZ = x;
					channel->unk0 = channel->unk2A;
					channel->unk2 = channel->unk2C;
					channel->unk4 = channel->unk2E;
					channel->keyframeIndex++;
					if (channel->keyframeCount == channel->keyframeIndex) {
						channel->keyframeCount = 0;
						channel->keyframeIndex = 0;
						if (i == 0) {
							arg0->unk54 = 0;
						}
					} else {
						func_80080AD4_50F84(arg0, channel, i);
					}
				}
			}
			i++;
		} while (i != arg3);
	}
}

// US func_8008098C_50E3C (src: GUESS, high)
// EU func_8008114C_515FC
void FreeAllAnimationBuffers(void) {
	u8 i;

	for (i = 0; i < 10; i++) {
		D_800D8550[i] = NULL;
		D_800D8578[i].unk50 = 0;
	}
}

// US func_800809DC_50E8C (src: GUESS, high)
// EU func_8008119C_5164C
FrontendStreamSlot* AllocateAnimationBuffer(s32 arg0) {
	FrontendStreamSlot *slot;
	u8 i;

	for (i = 0; i != 10; i++) {
		if (D_800D8550[i] == NULL) {
			slot = &D_800D8578[i];
			D_800D8550[i] = slot;
			slot->unk50 = (s32)D_800DE068;
			D_800DE068 = &((AnimFrameData14*)(void*)D_800DE068)[arg0];
			return slot;
		}
	}
	osSyncPrintf("ERROR: No free animation buffers! See Frank. \n");
}

// US func_80080A84_50F34 (src: GUESS, high)
// EU func_80081244_516F4
void FreeAnimationBuffer(FrontendStreamSlot* arg0) {
	s32 index;

	if (arg0 != NULL) {
		index = (arg0 - D_800D8578);
		D_800D8550[index] = NULL;
		D_800D8578[index].unk50 = 0;
	}
}

void func_80080AD4_50F84(FrontendStreamSlot *arg0, AnimChannelState *arg1, u8 arg2) {
	s32 temp_v0;

	if (arg1->keyframeCount > (temp_v0 = arg1->keyframeIndex)) {
		u16 start_frame;

		start_frame = arg0->header.channels[arg2].start;
		start_frame += temp_v0;
		*(AnimFrameData14 *)&arg1->unk24 = ((AnimFrameData14 *)arg0->unk50)[start_frame];
		arg1->elapsedTime = 0.0f;
		arg1->duration = (f32)(u32)arg1->unk30;
	}
}

void func_80080B80_51030(s32 *arg0, s16 *arg1, s16 *arg2, s32 *arg3) {
	s32 cosX;
	s32 sinX;
	s32 cosZ;
	s32 sinZ;
	s32 cosY;
	s32 sinY;
	s32 sinZSinX;
	s32 cosXCosZ;
	s32 sinXCosZ;
	s32 cosXSinZ;
	u32 mask;
	s32 *src;

	D_800DE070[0].unkC = 0;
	D_800DE070[0].unk1C = 0;
	D_800DE070[1].unkC = 0;
	D_800DE070[1].unk1C = 0x10000;

	if (arg0 != NULL) {
		D_800DE070[1].unk10 = arg0[0];
		D_800DE070[1].unk14 = arg0[1];
		D_800DE070[1].unk18 = arg0[2];
	} else {
		D_800DE070[1].unk10 = 0;
		D_800DE070[1].unk14 = 0;
		D_800DE070[1].unk18 = 0;
	}

	if (arg1 != NULL) {
		cosX = coss(arg1[0]);
		sinX = sins(arg1[0]);
		cosZ = coss(arg1[2]);
		sinZ = sins(arg1[2]);
		cosY = coss(arg1[1]);
		sinY = sins(arg1[1]);

		D_800DE070[0].unk0 = ((cosX * cosY) >> 0xF) * 2;

		sinZSinX = (sinZ * sinX) >> 15;
		cosXCosZ = (cosX * cosZ) >> 15;
		D_800DE070[0].unk10 = (sinZSinX - ((cosXCosZ * sinY) >> 15)) * 2;
		sinXCosZ = (sinX * cosZ) >> 15;
		cosXSinZ = (cosX * sinZ) >> 15;
		D_800DE070[1].unk0 = ((sinXCosZ + 0) + ((cosXSinZ * sinY) >> 15)) * 2;
		D_800DE070[0].unk4 = sinY * 2;
		D_800DE070[0].unk14 = ((cosZ * cosY) >> 15) * 2;
		D_800DE070[1].unk4 = ((-sinZ * cosY) >> 15) * 2;
		D_800DE070[0].unk8 = ((-sinX * cosY) >> 15) * 2;
		D_800DE070[0].unk18 = ((cosXSinZ + 0) + ((sinXCosZ * sinY) >> 15)) * 2;
		if (sinXCosZ * cosXSinZ * 0) {}
		D_800DE070[1].unk8 = (cosXCosZ - (((sinZSinX + 0) * sinY) >> 15)) * 2;
	} else {
		D_800DE070[0].unk0 = 0x10000;
		D_800DE070[0].unk10 = 0;
		D_800DE070[1].unk0 = 0;
		D_800DE070[0].unk4 = 0;
		D_800DE070[0].unk14 = 0x10000;
		D_800DE070[1].unk4 = 0;
		D_800DE070[0].unk8 = 0;
		D_800DE070[0].unk18 = 0;
		D_800DE070[1].unk8 = 0x10000;
	}

	if (arg2 != NULL) {
		D_800DE070[0].unk0 *= arg2[0];
		D_800DE070[0].unk4 *= arg2[0];
		D_800DE070[0].unk8 *= arg2[0];
		D_800DE070[0].unk0 >>= 8;
		D_800DE070[0].unk4 >>= 8;
		D_800DE070[0].unk8 >>= 8;
		D_800DE070[0].unk10 *= arg2[1];
		D_800DE070[0].unk14 *= arg2[1];
		D_800DE070[0].unk18 *= arg2[1];
		D_800DE070[0].unk10 >>= 8;
		D_800DE070[0].unk14 >>= 8;
		D_800DE070[0].unk18 >>= 8;
		D_800DE070[1].unk0 *= arg2[2];
		D_800DE070[1].unk4 *= arg2[2];
		D_800DE070[1].unk8 *= arg2[2];
		D_800DE070[1].unk0 >>= 8;
		D_800DE070[1].unk4 >>= 8;
		D_800DE070[1].unk8 >>= 8;
	}

	mask = 0xFFFF0000; arg0 = arg3; src = D_800DE070_words; do { arg0[0] = (src[0] & mask) + ((src[1] & mask) >> 0x10);
		arg0 = &arg0[4];
		arg0[4] = (src[0] << 8 << 8) + (src[1] & 0xFFFFU);
		arg0[-3] = (src[2] & mask) + ((src[3] & mask) >> 0x10);
		arg0[5] = (src[2] << 8 << 8) + (src[3] & 0xFFFFU);
		arg0[-2] = (src[4] & mask) + ((src[5] & mask) >> 0x10);
		arg0[6] = (src[4] << 8 << 8) + (src[5] & 0xFFFFU);
		arg0[-1] = (src[6] & mask) + ((src[7] & mask) >> 0x10);
		arg0[7] = (src[6] << 8 << 8) + (src[7] & 0xFFFFU);
		src = &src[8];
	} while (src != (s32 *)&D_800DE0B0);
}

void func_80080F8C_5143C(AnimChannelState *arg0, s16 *arg1, s32 arg2)
{
	f32 zero;
	s32 temp_t0;
	s32 var_v0;
	AnimChannelState *temp_v1;
	zero = 0.0f;
	arg0->unk0 = 0;
	arg0->unk2 = 0;
	arg0->unk4 = 0;
	arg0->keyframeCount = 0;
	arg0->keyframeIndex = 0;
	arg0->unk2A = 0;
	arg0->unk2C = 0;
	arg0->unk2E = 0;
	arg0->unk24 = 0;
	arg0->unk26 = 0;
	arg0->unk28 = 0;
	arg0->unk30 = 0;
	var_v0 = 1;
	arg0->posX = zero;
	arg0->posY = zero;
	arg0->posZ = zero;
	arg0->elapsedTime = zero;
	arg0->duration = zero;
	if (arg2 != 1)
	{
		do
		{
			temp_v1 = &arg0[var_v0];
			if (1)
			{
				temp_v1->posX = (f32)arg1[0];
				var_v0 += 1;
			}
			temp_t0 = var_v0 & 0xFF;
			var_v0 = temp_t0;
			arg1 += 8;
			temp_v1->posY = (f32)arg1[-7];
			temp_v1->posZ = (f32)arg1[-6];
			temp_v1->unk0 = 0;
			temp_v1->unk2 = 0;
			temp_v1->unk4 = 0;
			temp_v1->unk30 = 0;
			temp_v1->keyframeCount = 0;
			temp_v1->keyframeIndex = 0;
			temp_v1->elapsedTime = zero;
			temp_v1->duration = zero;

		} while (arg2 != temp_t0);
	}
}

void func_80081058_51508(void) {
	Vtx *vtx;

	vtx = vertexCursor;
	vtx[0].v.ob[0] = 0;
	vtx[0].v.ob[1] = 0;
	vtx[0].v.ob[2] = 0;
	vtx[0].v.flag = 0;
	vtx[0].v.tc[0] = 0;
	vtx[0].v.tc[1] = 0;
	vtx[0].v.cn[0] = 0;
	vtx[0].v.cn[1] = 0;
	vtx[0].v.cn[2] = 0xFF;
	vtx[0].v.cn[3] = 0xFF;
	vtx[1].v.ob[0] = 0x12C;
	vtx[1].v.ob[1] = 0;
	vtx[1].v.ob[2] = 0;
	vtx[1].v.flag = 0;
	vtx[1].v.tc[0] = 0;
	vtx[1].v.tc[1] = 0;
	vtx[1].v.cn[0] = 0;
	vtx[1].v.cn[1] = 0;
	vtx[1].v.cn[2] = 0xFF;
	vtx[1].v.cn[3] = 0xFF;
	vtx[2].v.ob[0] = 0;
	vtx[2].v.ob[1] = 0;
	vtx[2].v.ob[2] = 0;
	vtx[2].v.flag = 0;
	vtx[2].v.tc[0] = 0;
	vtx[2].v.tc[1] = 0;
	vtx[2].v.cn[0] = 0xFF;
	vtx[2].v.cn[1] = 0;
	vtx[2].v.cn[2] = 0;
	vtx[2].v.cn[3] = 0xFF;
	vtx[3].v.ob[1] = 0x12C;
	vtx[3].v.ob[0] = 0;
	vtx[3].v.ob[2] = 0;
	vtx[3].v.flag = 0;
	vtx[3].v.tc[0] = 0;
	vtx[3].v.tc[1] = 0;
	vtx[3].v.cn[0] = 0xFF;
	vtx[3].v.cn[1] = 0;
	vtx[3].v.cn[2] = 0;
	vtx[3].v.cn[3] = 0xFF;
	vtx[4].v.ob[0] = 0;
	vtx[4].v.ob[1] = 0;
	vtx[4].v.ob[2] = 0;
	vtx[4].v.flag = 0;
	vtx[4].v.tc[0] = 0;
	vtx[4].v.tc[1] = 0;
	vtx[4].v.cn[0] = 0;
	vtx[4].v.cn[1] = 0xFF;
	vtx[4].v.cn[2] = 0;
	vtx[4].v.cn[3] = 0xFF;
	vtx[5].v.ob[2] = 0x12C;
	vtx[5].v.ob[0] = 0;
	vtx[5].v.ob[1] = 0;
	vtx[5].v.flag = 0;
	vtx[5].v.tc[0] = 0;
	vtx[5].v.tc[1] = 0;
	vtx[5].v.cn[0] = 0;
	vtx[5].v.cn[1] = 0xFF;
	vtx[5].v.cn[2] = 0;
	vtx[5].v.cn[3] = 0xFF;
	gDPPipeSync(displayListCursor++);
	gSPClearGeometryMode(displayListCursor++, -1);
	gSPSetGeometryMode(displayListCursor++, G_SHADE);
	gDPSetRenderMode(displayListCursor++, G_RM_AA_ZB_XLU_LINE, G_RM_AA_ZB_XLU_LINE2);
	gDPSetCombineMode(displayListCursor++, G_CC_SHADE, G_CC_SHADE);
	gSPVertex(displayListCursor++, OS_PHYSICAL_TO_K0(vertexCursor), 10, 0);
	vertexCursor += 6;
	gSPLineW3D(displayListCursor++, 0, 1, 10, 0);
	gSPLineW3D(displayListCursor++, 2, 3, 10, 0);
	gSPLineW3D(displayListCursor++, 4, 5, 10, 0);
}

void func_80081290_51740(void) {
	s32 j;
	Vtx *baseVtx;
	u32 i;
	Vec3f *pos0;
	Vec3f *pos1;
	FrontendInterpVtxData *vtxData;
	f32 oneMinusT;
	f32 x;
	f32 y;
	f32 z;
	FrontendTriBatch *batch;
	Unk80052B40 sp84;
	FrontendTriData *tri;

	sp84 = D_800949C8_64E78;

	if (D_800313D0_31FD0 == 2) {
		return;
	}

	baseVtx = vertexCursor;
	pos0 = D_800AC0CC.unk0;
	pos1 = D_800AC0CC.unk4;
	vtxData = D_800AC0CC.unk8;
	j = 0;
	if (D_800AC0CC.unk10 != 0) {
		do {
			oneMinusT = 1.0f - D_800AC0CC.unk18;

			x = (pos1[j].x * D_800AC0CC.unk18) + (pos0[j].x * oneMinusT);
			y = (pos1[j].y * D_800AC0CC.unk18) + (pos0[j].y * oneMinusT);
			z = (pos1[j].z * D_800AC0CC.unk18) + (pos0[j].z * oneMinusT);
			vertexCursor->v.ob[0] = x;
			vertexCursor->v.ob[1] = y;
			vertexCursor->v.ob[2] = z;
			vertexCursor->v.flag = 0;
			vertexCursor->v.tc[0] = vtxData[j].unk0;
			vertexCursor->v.tc[1] = vtxData[j].unk2;
			vertexCursor->v.cn[0] = vtxData[j].unk4;
			vertexCursor->v.cn[1] = vtxData[j].unk5;
			vertexCursor->v.cn[2] = vtxData[j].unk6;
			vertexCursor->v.cn[3] = 0xFF;
			vertexCursor++;
		} while ((u32)++j < D_800AC0CC.unk10);
	}

	if (D_800AC0CC.unk18 != 0.0f) {
		D_800AC0CC.unk18 = D_800AC0CC.unk18 + 0.01 > 1.0 ?
			1.0 : D_800AC0CC.unk18 + 0.01;
	}

	gDPPipeSync(displayListCursor++);
	gDPSetCombineMode(displayListCursor++, G_CC_MODULATEIA, G_CC_MODULATEIA);
	gDPTileSync(displayListCursor++);
	gDPSetTextureImage(displayListCursor++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 32, D_800AC0E8_7C598);
	gDPSetTile(displayListCursor++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 0, 0, G_TX_LOADTILE, 0,
			   G_TX_NOMIRROR | G_TX_WRAP, 5, G_TX_NOLOD,
			   G_TX_NOMIRROR | G_TX_WRAP, 5, G_TX_NOLOD);
	gDPLoadSync(displayListCursor++);
	gDPLoadBlock(displayListCursor++, G_TX_LOADTILE, 0, 0, 1023, 256);
	gDPSetTile(displayListCursor++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 8, 0, G_TX_RENDERTILE, 0,
			   G_TX_NOMIRROR | G_TX_WRAP, 5, G_TX_NOLOD,
			   G_TX_NOMIRROR | G_TX_WRAP, 5, G_TX_NOLOD);
	gDPSetTileSize(displayListCursor++, G_TX_RENDERTILE, 0, 0, 31 << G_TEXTURE_IMAGE_FRAC, 31 << G_TEXTURE_IMAGE_FRAC);
	gSPTexture(displayListCursor++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);

	sp84.unk0 = (s16) ((f64) sp84.unk0 * 0.128);
	sp84.unk2 = (s16) ((f64) sp84.unk2 * 0.128);
	sp84.unk4 = (s16) ((f64) sp84.unk4 * 0.128);

	func_800039D0_45D0(NULL, NULL, &sp84, matrixCursor);
	gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_PUSH | G_MTX_MUL | G_MTX_MODELVIEW);

	i = 0;
	if (D_800AC0CC.unk14 != 0) {
		do {
			batch = &D_800AC0CC.unkC[i];

			gSPVertex(displayListCursor++, &baseVtx[batch->unk5], batch->unk4, 0);
			tri = batch->unk0;
			for (j = 0; j < (batch->unk6 >> 1); j++) {
				gSP2Triangles(displayListCursor++, tri[j * 2].unk0, tri[j * 2].unk1, tri[j * 2].unk2, tri[j * 2].unk3,
					tri[j * 2 + 1].unk0, tri[j * 2 + 1].unk1, tri[j * 2 + 1].unk2, tri[j * 2 + 1].unk3);
			}
			if (batch->unk6 % 2) {
				gSP1Triangle(displayListCursor++, tri[batch->unk6 - 1].unk0, tri[batch->unk6 - 1].unk1,
					tri[batch->unk6 - 1].unk2, tri[batch->unk6 - 1].unk3);
			}
		} while (++i < D_800AC0CC.unk14);
	}

	gSPPopMatrix(displayListCursor++, G_MTX_MODELVIEW);
}

void func_800819C0_51E70(FrontendAnimState *arg0) {
	f32 temp_f0;

	if (arg0->unk20 != 0) {
		temp_f0 = arg0->unk8;
		if ((f64) temp_f0 >= 1.0) {
			arg0->unk10 = (u16) ((s32) (arg0->unk10 + 1) % (s32) arg0->unk12);
			arg0->unk8 = 0.0f;
			return;
		}
		arg0->unk8 = (f32)temp_f0 + arg0->unkC;
	}
}

void func_80081A50_51F00(FrontendTextureInfo *arg0) {
	u8 *img;
	s32 size;
	gDPPipeSync(displayListCursor++);
	size = arg0->unk14 * arg0->unk15;
	size /= 2;
	img = &arg0->img[arg0->unk10 * size];
	gDPLoadTextureBlock_4b(displayListCursor++, img,
		G_IM_FMT_I, arg0->unk14, arg0->unk15, 0,
		G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP,
		G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
	gDPSetPrimColor(displayListCursor++, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF);
	gDPSetCombineLERP(displayListCursor++, PRIMITIVE, 0, TEXEL0, 0, 0, 0, 0, TEXEL0,
		PRIMITIVE, 0, TEXEL0, 0, 0, 0, 0, TEXEL0);
}

f32 D_80094950_64E00 = 0.0f;
f32 D_80094954_64E04 = 0.0f;

Mtx D_80094958_64E08 = { {
	{ 0x00010000, 0x00000000, 0x00000001, 0x00000000 },
	{ 0x00000000, 0x00010000, 0x00000000, 0x00000001 },
	{ 0x00000000, 0x00000000, 0x00000000, 0x00000000 },
	{ 0x00000000, 0x00000000, 0x00000000, 0x00000000 },
} };

s32 D_80094998_64E48 = 0;

FrontendAnimState D_8009499C_64E4C = {
	{ 0x04, 0x07, 0x39, 0x90, 0x00, 0x00, 0x00, 0x00 },
	0.0f,
	0.25f,
	0x0000,
	0x0008,
	{ 0x20, 0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02 },
	0x00000000
};

Unk80052B40 D_800949C0_64E70 = { 0x0100, 0x0100, 0x0100 };
Unk80052B40 D_800949C8_64E78 = { 0x0100, 0x0100, 0x0100 };

void func_80081CAC_5215C(s32 arg0, s32 arg1, u32 arg2, u32 arg3) {
	s32 pad;
	Gfx *dl;
	static s32 D_800949D0_64E80 = 0;


	(void)arg0;
	(void)arg1;

	gDPPipeSync(displayListCursor++);
	gDPSetRenderMode(displayListCursor++, G_RM_AA_OPA_SURF, G_RM_AA_OPA_SURF2);
	gDPSetTexturePersp(displayListCursor++, G_TP_NONE);
	gDPSetCombineMode(displayListCursor++, G_CC_DECALRGBA, G_CC_DECALRGBA);

	gDPSetTextureImage(displayListCursor++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, D_800AC8F0_7CDA0);
	gDPSetTile(displayListCursor++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 0, 0, G_TX_LOADTILE, 0,
			   G_TX_NOMIRROR | G_TX_WRAP, 5, G_TX_NOLOD,
			   G_TX_NOMIRROR | G_TX_WRAP, 5, G_TX_NOLOD);
	gDPLoadSync(displayListCursor++);
	gDPLoadBlock(displayListCursor++, G_TX_LOADTILE, 0, 0, 1023, 256);
	gDPPipeSync(displayListCursor++);



	if (D_800949D0_64E80) {}
	gDPSetTile(displayListCursor++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 8, 0, G_TX_RENDERTILE, 0, G_TX_WRAP, 5, G_TX_NOLOD, G_TX_WRAP, 5, G_TX_NOLOD);
	gDPSetTileSize(displayListCursor++, G_TX_RENDERTILE, 0, 0, (31 << 2), (31 << 2));

	gSPTextureRectangle(displayListCursor++, 0, 0, 0x500, 0x3C0, G_TX_RENDERTILE, D_800949D0_64E80, 0,
		(s32)(((f32)(32.0 / (f64)(f32)arg2)) * 1024.0f),
		(s32)(((f32)(32.0 / (f64)(f32)arg3)) * 1024.0f));

	gDPPipeSync(displayListCursor++);
	gDPSetRenderMode(displayListCursor++, G_RM_AA_ZB_OPA_SURF, G_RM_AA_ZB_OPA_SURF2);
	gDPSetTexturePersp(displayListCursor++, G_TP_PERSP);
	D_800949D0_64E80 -= 6;
	gDPSetCombineMode(displayListCursor++, G_CC_MODULATEIA, G_CC_MODULATEIA);
}
u8 D_800949D4_64E84 = 0;

void func_80081F9C_5244C(void) {
	s32 index;

	index = D_800949D4;
	D_800D8524 = 0xF;
	D_800D8520 = D_800D7A4C[index + 4].unk0;
	D_800949D4_64E84 = (index + 1) % 4;
}

// AI - Dampens D_800D8528 by 87.5% and reverses direction, zeroing if below threshold.
void func_80081FF0_524A0(void) {
	f32 absVal;

	if (D_800D8528 >= 0.0f) {
		absVal = D_800D8528;
	} else {
		absVal = -D_800D8528;
	}
	if ((f64)absVal < 0.4) {
		D_800D8528 = 0.0f;
		return;
	}
	D_800D8528 = (f32)((f64)D_800D8528 - (f64)D_800D8528 * 0.125);
	D_800D8528 = -D_800D8528;
}

void func_80082074_52524(void) {
	f32 step;
	u32 start;
	u32 end;

	f32 t;
	f64 limit;
	f64 next;
	u32 alpha;
	f32 *ptr;
	if (D_8009494C_64DFC == 1) {
		start = 0;
		end = 255;
		step = 0.0025f;
	} else {
		start = 255;
		end = 0;
		step = 0.005f;
	}
	limit = 1.0;
	t = D_80094950[0];
	if (limit < t) {}
	alpha = (u8)(u32)((f32)start * (1.0f - t) + t * (f32)end);
	ptr = D_80094950;
	ptr = &ptr[alpha & 0];
	if (alpha) {}
	next = t + step;
	if (limit < next) {
		*ptr = limit;
	} else {
		*ptr = next;
	}
	D_800D7A1C[26].unk24 = alpha;
}

