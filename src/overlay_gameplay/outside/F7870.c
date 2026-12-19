#include <ultra64.h>
#include "common.h"
#include "core/1B100.h"
#include "core/linker_symbols.h"
#include "linker/segmented_assets.h"
#include "overlay_gameplay/outside/101840.h"
#include "overlay_gameplay/outside/linker_symbols.h"
#include "overlay_gameplay/outside/108BF0.h"
#include "overlay_gameplay/outside/BF9C0.h"
#include "overlay_gameplay/outside/F9230.h"
#include "overlay_gameplay/outside/F7870.h"
#include "overlay_gameplay/outside/7F220.h"
#include "core/loader.h"
#include "core/1050.h"

s32 D_801575A0;
void *D_801575A4;

// StripModelToBones
// US func_800E88C0_F7870 (src: EXE, high)
Gfx* StripModelToBones(s32 arg0, s32 arg1) {
	ShadowModelCommand temp;
	Gfx* src;
	s8 opcode;
	Gfx* result;
	static Gfx* dst;
	static Gfx* start;
	static s32 count;

	src = (Gfx*)func_80012000_12C00(arg0);
	switch (arg1) {
	case 0:
		break;
	case 1:
		dst = D_802C9480;
		start = dst;
		count = 0;
		break;
	case 2:
		dst = D_802C9EA8;
		start = dst;
		count = 0;
		break;
	default:
		break;
	}
	result = dst;
	do {
		temp.words = src->words;
		src++;
		opcode = temp.bytes[0];
		if (opcode == (s8)G_TRI1 || opcode == (s8)G_TRI2 || opcode == (s8)G_ENDDL || opcode == G_VTX) {
			dst->words = temp.words;
			dst++;
			count++;
		}
	} while (opcode != (s8)G_ENDDL);
	if (count >= 0x145) {
		
	}
	return result;
}

// Render cached vehicle shadow textures.
// US func_800E8A00_F79B0 (src: GUESS, high)
// EU func_800E8A30_F8510
void GenerateVehicleShadow(void) {
	VehicleType *vehicleType;
	s32 value;
	s32 remainingParts;
	s32 savedVehicleType;
	u16 perspectiveNorm;
	s32 matrixDepth;
	void *model;
	s32 partIndex;
	s32 shadowVehicleType;

	savedVehicleType = D_80052B34->typeIndex;
	shadowVehicleType = D_80052AD8 - 5;
	matrixDepth = 0;

	if ((shadowVehicleType < 0x14) && (shadowVehicleType > 0) &&
		(vehicleTypes[shadowVehicleType].modelDL != 0) && (shadowVehicleType != 0x13)) {
		vehicleType = &vehicleTypes[shadowVehicleType];
		D_801575A4 = &D_802C4080[shadowVehicleType << 10];
		D_80052B34->unk8 = 0;
		D_80052B34->unkA = 0;
		D_80052B34->facing = 0;
		D_80052B34->typeIndex = shadowVehicleType;
		
	} else {
		D_801575A4 = D_802C4080;
		if ((D_80052B34->typeIndex == VEHICLE_ADAM) || (D_80052B34->typeIndex == VEHICLE_ALPHA_I)) {
			return;
		}
	}
	vehicleType = &vehicleTypes[D_80052B34->typeIndex];

	gSPViewport(displayListCursor++, outsideViewportPhysical);
	gSPClearGeometryMode(displayListCursor++, 0xFFFFFFFF);
	gSPSetGeometryMode(displayListCursor++, G_SHADE | G_SHADING_SMOOTH);
	gSPDisplayList(displayListCursor++, K0_TO_PHYS(D_80031260));
	gDPSetScissor(displayListCursor++, G_SC_NON_INTERLACE, 0, 0, 32, 32);
	gSPClipRatio(displayListCursor++, FRUSTRATIO_1);
	gSPDisplayList(displayListCursor++, K0_TO_PHYS(D_800311A8));
	gDPPipeSync(displayListCursor++);
	gDPSetCycleType(displayListCursor++, G_CYC_FILL);
	gDPSetColorImage(displayListCursor++, G_IM_FMT_IA, G_IM_SIZ_8b, 32, K0_TO_PHYS(D_801575A4));
	gDPSetFillColor(displayListCursor++, 0);
	gDPPipeSync(displayListCursor++);
	gDPFillRectangle(displayListCursor++, 0, 0, 31, 31);
	gDPPipeSync(displayListCursor++);
	gDPSetCycleType(displayListCursor++, G_CYC_1CYCLE);
	gDPSetRenderMode(displayListCursor++, G_RM_AA_OPA_SURF, G_RM_AA_OPA_SURF2);
	gDPSetCombineMode(displayListCursor++, G_CC_PRIMITIVE, G_CC_PRIMITIVE);
	gSPClearGeometryMode(displayListCursor++, G_ZBUFFER | G_FOG | G_LIGHTING);
	gDPSetPrimColor(displayListCursor++, 0, 0, 9, 9, 9, 0xFF);
	gSPTexture(displayListCursor++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_OFF);

	D_80052B40.unk0 = 0;
	D_80052B40.unk2 = 0;
	D_80052B40.unk4 = -0x2BC;

	D_80052B48.unk0 = -D_80052B34->unk8;
	D_80052B48.unk2 = 0;
	D_80052B48.unk4 = D_80052B34->unkA + 0x4000;

	D_80052B50.unk0 = (32768.0 / ((f32) (vehicleType->shadowWidth * 2) + (f32)(u32)vehicleType->pad65));
	D_80052B50.unk4 = (32768.0 / ((f32) (vehicleType->shadowDepth * 2) + (f32)(u32)vehicleType->pad65));
	D_80052B50.unk2 = -((D_80052B50.unk4 + D_80052B50.unk0) >> 1);

	func_800039D0_45D0(&D_80052B40, (Unk80052B40 *)&D_80052B48, &D_80052B50, matrixCursor);

	gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_PUSH | G_MTX_LOAD | G_MTX_MODELVIEW);

	guPerspective(matrixCursor, &perspectiveNorm, 20.0f, 1.0f, 50.0f, 10000.0f, 1.0f);

	gSPPerspNormalize(displayListCursor++, perspectiveNorm);

	gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_PROJECTION);

	if ((shadowVehicleType < 0x15) && (shadowVehicleType > 0) && (vehicleTypes[shadowVehicleType].modelDL != 0)) {
		
	}

	if (D_80052B34->typeIndex != VEHICLE_ADAM) {
		gSPDisplayList(displayListCursor++, StripModelToBones(vehicleType->modelDL, 1));
	} else {
		gSPSetGeometryMode(displayListCursor++, G_LIGHTING);

		func_800EF14C_FE0FC(D_80052B34);

		gSPClearGeometryMode(displayListCursor++, G_LIGHTING);
	}

	if ((shadowVehicleType < 0x15) && (shadowVehicleType > 0) && (vehicleTypes[shadowVehicleType].modelDL != 0)) {
		
	}

	remainingParts = vehicleType->unk54;
	partIndex = vehicleType->detailProp;
	value = remainingParts--;
	if (value) {

		do {
			model = (void *)D_8013FDA8_14ED58[partIndex].displayList;
			D_8013FDA8_14ED58[partIndex].updateMtx(partIndex);

			if (D_8013FDA8_14ED58[partIndex].flags & 1) {
				gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_PUSH | G_MTX_MUL | G_MTX_MODELVIEW);
				matrixDepth++;
			} else {
				gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_NOPUSH | G_MTX_MUL | G_MTX_MODELVIEW);
			}

			if ((partIndex != vehicleType->unk63) && (partIndex != vehicleType->unk64)) {
				if (D_8013FDA8_14ED58[partIndex].flags & 0x20) {
					gSPClearGeometryMode(displayListCursor++, G_CULL_BOTH);

					D_80052B50.unk0 = -0x100;
					D_80052B50.unk2 = 0x100;
					D_80052B50.unk4 = 0x100;
					func_800039D0_45D0(NULL, NULL, &D_80052B50, matrixCursor);

					gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_NOPUSH | G_MTX_MUL | G_MTX_MODELVIEW);
				} else {
					gSPClearGeometryMode(displayListCursor++, G_CULL_FRONT);

					gSPSetGeometryMode(displayListCursor++, G_CULL_BACK);
				}

				if ((model != D_5031BC0) && (model != D_5031F30) && (model != D_5031DB0) &&
					(model != D_5032038) && (model != D_5030BA0) && (model != D_5030CE8) &&
					(model != D_5030E30) && (model != D_5030F18) && (model != D_5030FF8) &&
					(model != D_50310D8) && (model != D_9043D50) && (model != D_50445A0)) {
					gSPDisplayList(displayListCursor++, StripModelToBones((s32)model, 0));
				}
			}

			value = D_8013FDA8_14ED58[partIndex].flags;
			partIndex++;

			if ((value & 2) && (matrixDepth > 0)) {
				gSPPopMatrix(displayListCursor++, G_MTX_MODELVIEW);
				matrixDepth--;
			}

			value = remainingParts--;
		} while (value);
	}

	value = matrixDepth--;
	if (value) {
		do {
			gSPPopMatrix(displayListCursor++, G_MTX_MODELVIEW);
			value = matrixDepth--;
		} while (value);
	}

	gSPClipRatio(displayListCursor++, FRUSTRATIO_4);
	gSPSetGeometryMode(displayListCursor++, G_FOG);

	D_80052B34->typeIndex = savedVehicleType;

	if ((shadowVehicleType < 0x15) && (shadowVehicleType > 0) && (vehicleTypes[shadowVehicleType].modelDL != 0)) {
		
	}
}


/* The entity passes share a material until the next texture change. */
static void *entityShadowTexture;
static s32 entityShadowMaterialSet;

// US func_800E94B8_F8468
void SetupForShadows(void) {
	entityShadowMaterialSet = 0;
	gDPPipeSync(displayListCursor++);
	gDPSetRenderMode(displayListCursor++, G_RM_FOG_PRIM_A, G_RM_AA_XLU_SURF2);
	gDPSetBlendColor(displayListCursor++, 0, 0, 0, 0x96);
	gSPClearGeometryMode(displayListCursor++, G_ZBUFFER | G_LIGHTING);
	gSPSetGeometryMode(displayListCursor++, G_CULL_BACK);
	gDPSetTextureFilter(displayListCursor++, G_TF_BILERP);
	gDPSetPrimColor(displayListCursor++, 0, 0, 0, 0, 0, 0x40);
	gSPTexture(displayListCursor++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
	D_801575A0 = 0;
}

// AI - Line-of-sight ground raycast: steps from the camera toward a target point checking terrain height
s32 func_800E95BC_F856C(s32 arg0, s32 arg1, s32 arg2) {
	s32 pad[4]; /* Preserves the original unused stack space. */
	s32 stepX;
	s32 stepY;
	s32 stepZ;
	Vec3i base;
	s32 deltaX;
	s32 negativeX;
	s32 deltaZ;
	s32 negativeZ;
	s32 absDeltaX;
	s32 absDeltaZ;
	s32 scratch;
	s32 nSteps;

	base.x = (s32)D_80052B2C->unk0 << 8;
	base.y = (s32)D_80052B2C->unk4 << 8;
	base.z = (s32)D_80052B2C->unk8 << 8;

	deltaX = (arg0 << 8) - base.x;
	negativeX = -deltaX;
	absDeltaX = (negativeX < deltaX) ? deltaX : negativeX;

	deltaZ = (arg2 << 8) - base.z;
	negativeZ = -deltaZ;
	if (negativeZ < deltaZ) {
		absDeltaZ = deltaZ;
	} else {
		absDeltaZ = negativeZ;
	}

	if (absDeltaZ < absDeltaX) {
		if (negativeX < deltaX) {
			scratch = deltaX;
		} else {
			scratch = negativeX;
		}
		nSteps = scratch >> 8;
		if (nSteps != 0) {
			scratch = (deltaX < 0) ? -0x100 : 0x100;

			stepX = scratch << 8;
			stepY = (((arg1 << 8) - base.y) << 8) / nSteps;
			stepZ = (deltaZ << 8) / nSteps;
		}
	} else {
		nSteps = ((negativeZ < deltaZ) ? deltaZ : negativeZ) >> 8;
		if (nSteps != 0) {
			stepX = (deltaX << 8) / nSteps;
			stepY = (((arg1 << 8) - base.y) << 8) / nSteps;
			scratch = (deltaZ < 0) ? -0x100 : 0x100;
			stepZ = scratch << 8;
		}
	}

	nSteps = nSteps >> 8;
	while (nSteps--) {
		base.z += stepZ;
		base.x += stepX;
		base.y += stepY;

		if (base.y < GetTerrainHeightFixed(base.x >> 8, base.z >> 8)) {
			return 1;
		}
	}

	return 0;
}

s16 func_800E9868_F8818(s16 arg0, s16 arg1) {
	return (s16) ((D_801493D8 * 4) + 0x310);
}

// Draw an entity shadow using the selected terrain-height sampler.
void func_800E988C_F883C(AlienInstance *arg0, AlienType *arg1) {
	f32 sine;
	f32 cosine;
	s16 width;
	s16 depth;
	union {
		s16 (*height)(s16, s16);
		void *texture;
	} data;
	s32 typeIndex;
	s16 depthCosine;
	s16 widthNegativeSine;
	s16 (*sampleHeight)(s16, s16);
	s16 depthSine;
	s16 widthCosine;
	u8 color;

	sine = (f32)sins(arg0->unk6) * (1.0 / 32768.0);
	cosine = (f32)coss(arg0->unk6) * (1.0 / 32768.0);
	if (((void*)arg0 == D_80052B34) && (D_801493E0 == 0)) {
		return;
	}

	if ((arg0->unkC == -2) && (arg0->flagsHigh & 0x800)) {
		return;
	}

	if ((arg0->unkC != -2) && (arg0->typeIndex == ALIEN_HCU)) {
		return;
	}

	if (arg0->unkC == -2) {
		width = vehicleTypes[arg0->typeIndex].shadowWidth << 1;
		depth = vehicleTypes[arg0->typeIndex].shadowDepth << 1;
	} else {
		width = arg1->shadowWidth >> 1;
		depth = arg1->shadowDepth >> 1;
	}

	if (func_800E95BC_F856C(arg0->positionX, (GetTerrainHeightFixed(arg0->positionX, arg0->positionZ) >> 8) + 5, arg0->positionZ) != 0) {
		return;
	}

	if (D_801575A0 & 1) {
		data.height = func_800F9EC4_108E74;
		sampleHeight = func_800E9868_F8818;
	} else {
		sampleHeight = func_800F9F00_108EB0;
		if (waterLevel >= arg0->positionY) {
			data.height = func_800F9EC4_108E74;
			sampleHeight = data.height;
		} else {
			data.height = func_800F9EC4_108E74;
		}
	}

	if ((sampleHeight == data.height) && ((void*)arg0 == D_80052B34) && (vehicleTypes[arg0->typeIndex].typeFlags & 0x20000000)) {
		sampleHeight = func_800F9F00_108EB0;
	}

	data.texture = arg1->shadowTexture;
	if ((void*)arg0 == D_80052B34) {
		typeIndex = D_80052B34->typeIndex;

		if ((typeIndex == VEHICLE_ADAM) || (typeIndex == VEHICLE_ALPHA_I)) {
			data.texture = D_5000000;
			if (typeIndex == VEHICLE_ADAM) {
				width = arg1->shadowWidth * 0.55;
				depth = arg1->shadowDepth * 0.55;
			}
		} else {
			data.texture = D_802C4080;
		}
	} else if (arg0->unkC == -2) {
		typeIndex = arg0->typeIndex;

		if (typeIndex == VEHICLE_ALPHA_I) {
			data.texture = D_5000000;
		} else {
			data.texture = &D_802C4080[typeIndex << 10];
		}
	}

	if (!entityShadowMaterialSet || data.texture != entityShadowTexture) {
		if (entityShadowMaterialSet) {
			gDPPipeSync(displayListCursor++);
		}
		entityShadowMaterialSet = 1;
		entityShadowTexture = data.texture;
		if (data.texture != NULL) {
			gDPSetCombineLERP(displayListCursor++, TEXEL0, 0, SHADE, 0, 0, TEXEL0, SHADE, TEXEL0, 0, 0, 0, COMBINED, 0, 0, 0, COMBINED);
			gDPLoadTextureBlock(displayListCursor++, data.texture, G_IM_FMT_IA, G_IM_SIZ_8b, 32, 32, 0, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
		} else {
			gDPSetCombineMode(displayListCursor++, G_CC_PRIMITIVE, G_CC_PASS2);
		}
	}

	depthCosine = (f32)depth * cosine;
	widthNegativeSine = (f32)width * -sine;
	depthSine = (f32)depth * sine;
	widthCosine = (f32)width * cosine;

	vertexCursor->v.ob[0] = (arg0->positionX + depthCosine + widthNegativeSine);
	vertexCursor->v.ob[2] = (arg0->positionZ + depthSine + widthCosine);
	vertexCursor->v.ob[1] = sampleHeight(vertexCursor->v.ob[0], vertexCursor->v.ob[2]);
	vertexCursor->v.tc[1] = 0x7DA;
	vertexCursor->v.tc[0] = 0;
	vertexCursor->v.cn[2] = 0;
	color = vertexCursor->v.cn[2];
	vertexCursor->v.cn[1] = color;
	vertexCursor->v.cn[0] = color;
	vertexCursor->v.cn[3] = 0xFF;
	vertexCursor++;

	vertexCursor->v.ob[0] = ((arg0->positionX - depthCosine) + widthNegativeSine);
	vertexCursor->v.ob[2] = ((arg0->positionZ - depthSine) + widthCosine);
	vertexCursor->v.ob[1] = sampleHeight(vertexCursor->v.ob[0], vertexCursor->v.ob[2]);
	vertexCursor->v.tc[0] = 0;
	vertexCursor->v.tc[1] = 0;
	vertexCursor->v.cn[2] = 0;
	color = vertexCursor->v.cn[2];
	vertexCursor->v.cn[1] = color;
	vertexCursor->v.cn[0] = color;
	vertexCursor->v.cn[3] = 0xFF;
	vertexCursor++;

	vertexCursor->v.ob[0] = ((arg0->positionX + depthCosine) - widthNegativeSine);
	vertexCursor->v.ob[2] = ((arg0->positionZ + depthSine) - widthCosine);
	vertexCursor->v.ob[1] = sampleHeight(vertexCursor->v.ob[0], vertexCursor->v.ob[2]);
	vertexCursor->v.tc[0] = 0x7DA;
	vertexCursor->v.tc[1] = 0x7DA;
	vertexCursor->v.cn[2] = 0;
	color = vertexCursor->v.cn[2];
	vertexCursor->v.cn[1] = color;
	vertexCursor->v.cn[0] = color;
	vertexCursor->v.cn[3] = 0xFF;
	vertexCursor++;

	vertexCursor->v.ob[0] = ((arg0->positionX - depthCosine) - widthNegativeSine);
	vertexCursor->v.ob[2] = ((arg0->positionZ - depthSine) - widthCosine);
	vertexCursor->v.ob[1] = sampleHeight(vertexCursor->v.ob[0], vertexCursor->v.ob[2]);
	vertexCursor->v.tc[0] = 0x7DA;
	vertexCursor->v.tc[1] = 0;
	vertexCursor->v.cn[2] = 0;
	color = vertexCursor->v.cn[2];
	vertexCursor->v.cn[1] = color;
	vertexCursor->v.cn[0] = color;
	vertexCursor->v.cn[3] = 0xFF;
	vertexCursor++;

	vertexCursor->v.ob[0] = arg0->positionX;
	vertexCursor->v.ob[2] = arg0->positionZ;
	vertexCursor->v.ob[1] = sampleHeight(arg0->positionX, arg0->positionZ);
	vertexCursor->v.tc[1] = 0x3ED;
	vertexCursor->v.tc[0] = vertexCursor->v.tc[1];
	vertexCursor->v.cn[2] = 0;
	color = vertexCursor->v.cn[2];
	vertexCursor->v.cn[1] = color;
	vertexCursor->v.cn[0] = color;
	vertexCursor->v.cn[3] = 0xFF;
	vertexCursor++;

	gSPVertex(displayListCursor++, K0_TO_PHYS(&vertexCursor[-5]), 5, 0);
	gSP2Triangles(displayListCursor++, 1, 0, 4, 0, 3, 1, 4, 0);
	gSP2Triangles(displayListCursor++, 2, 3, 4, 0, 0, 2, 4, 0);
}


// US func_800EA088_F9038
void StopDrawingShadows(void) {
	gDPPipeSync(displayListCursor++);
	gDPTileSync(displayListCursor++);
	gSPTexture(displayListCursor++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
	gDPSetRenderMode(displayListCursor++, G_RM_FOG_SHADE_A, G_RM_AA_ZB_OPA_SURF2);
	gSPSetGeometryMode(displayListCursor++, G_ZBUFFER | G_LIGHTING);
}

// US func_800EA12C_F90DC
void DisplayVehicleShadows(void) {
	s32 i;

	i = D_80158FD8;
	if (i--) {
		do {
			VehicleInstance *v = &vehicleInstances[D_80158E80[i]];
			if ((v->flags & 0x8000) && func_800703B0_7F360(v->positionX, v->positionZ) != 0 &&
				func_800B93AC_C835C(v->positionX, v->positionZ, 0xA0, (s32)D_80052B2C->unk0, (s32)D_80052B2C->unk8, 0x4000 - cameraViewYaw) != 0) {
				do { } while (0);
				func_800E988C_F883C((AlienInstance *)v, (AlienType *)&vehicleTypes[v->typeIndex]);
			}
		} while (i--);
	}
	/* Walker leg shadows may change the RDP material next. */
	if (entityShadowMaterialSet) {
		gDPPipeSync(displayListCursor++);
	}
}
