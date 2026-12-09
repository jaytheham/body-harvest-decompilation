#include <ultra64.h>
#include "common.h"
#include "core/linker_symbols.h"
#include "linker/segmented_assets.h"
#include "overlay_gameplay/inside/1648A0.h"
#include "overlay_gameplay/inside/167C90.h"
#include "overlay_gameplay/inside/linker_symbols.h"
#include "overlay_gameplay/inside/16AF30.h"
#include "core/1050.h"

// AI - Lens flare glow texture pointers indexed by flare type (D_800FB6A2)
u32 D_800A2620_18A6E0[28] = {
	0x00000000, 0x0100F080, (u32)D_800A1A20_189AE0, 0x00000000,
	0x00000000, 0x00000000, 0x00000000, 0x00000000,
	0x00000000, 0x00000000, 0x00000000, 0x01010480,
	(u32)D_800A1E20_189EE0, (u32)D_800A2220_18A2E0, (u32)D_800A1220_1892E0, (u32)D_800A1620_1896E0,
	0x0100EC80, (u32)D_800A0A20_188AE0, (u32)D_800A0E20_188EE0, 0x00000000,
	0x00000000, 0x00000000, 0x00000000, 0x00000000,
	0x00000000, 0x00000000, 0x00000000, 0x00000000,
};

// AI - Animated sprite type table (8 bytes per type)
EffectParticleConfig D_800A2690_18A750[1] = {
	{0x01, 0x03, 0x02, 0x0A, 0x00, 0x00, {{0x20, 0x20}}},
};

// AI - Animated sprite entry data table (4 bytes per type)
EffectParticleColor D_800A2698_18A758[1] = {
	{0xC8, 0x96, 0x64, 0xFF},
};

// AI - Animated sprite texture base pointers
s32 D_800A269C_18A75C[1] = {
	0x0100E080,
};

// AI - Lens flare active flag
u8 D_800A26A0_18A760 = 0;

// AI - 3x3 matrix-by-vector multiplication
// US func_80082E70_16AF30 (src: GUESS, high)
void MultiplyInsideMatrixWithVec3f(f32 *arg0, Vec3f *arg1, Vec3f *arg2) {
	arg2->x = arg1->x * arg0[0] + arg1->y * arg0[3] + arg0[6] * arg1->z;
	arg2->y = arg1->x * arg0[1] + arg1->y * arg0[4] + arg0[7] * arg1->z;
	arg2->z = arg1->x * arg0[2] + arg1->y * arg0[5] + arg0[8] * arg1->z;
}

// AI - 3D vector cross product
// US func_80082F04_16AFC4 (src: GUESS, high)
void GetInsideVec3fCrossProduct(Vec3f *arg0, Vec3f *arg1, Vec3f *arg2) {
	arg2->x = arg0->y * arg1->z - arg0->z * arg1->y;
	arg2->y = arg0->z * arg1->x - arg0->x * arg1->z;
	arg2->z = arg0->x * arg1->y - arg0->y * arg1->x;
}

// AI - Divide vector by scalar
// US func_80082F74_16B034 (src: GUESS, medium)
// EU func_80082FA4_16BB94
void DivideInsideVec3fByScalar(f32 arg0, Vec3f *arg1, Vec3f *arg2) {
	arg2->x = arg1->x / arg0;
	arg2->y = arg1->y / arg0;
	arg2->z = arg1->z / arg0;
}

// AI - Squared magnitude of a 3D vector
// US func_80082F9C_16B05C (src: GUESS, high)
// EU func_80082FCC_16BBBC
f32 GetInsideVec3fSquaredMagnitude(Vec3f *arg0) {
	return (arg0->x * arg0->x) + (arg0->y * arg0->y) + (arg0->z * arg0->z);
}

// AI - Magnitude (length) of a 3D vector
// US func_80082FC4_16B084 (src: GUESS, medium)
// EU func_80082FF4_16BBE4
f32 GetInsideVec3fMagnitude(Vec3f *arg0) {
	f32 var_f12;

	var_f12 = GetInsideVec3fSquaredMagnitude(arg0);
	if ((f64) var_f12 != 0.0) {
		var_f12 = sqrtf(var_f12);
	}
	return var_f12;
}

// AI - Normalize a 3D vector (divide by its magnitude)
// US func_80083014_16B0D4 (src: EXE, high)
// EU func_80083044_16BC34
void ieNormVecF3(Vec3f *arg0, Vec3f *arg1) {
	f32 temp_f0;
	temp_f0 = GetInsideVec3fMagnitude(arg0);
	if ((f64) temp_f0 == 0.0) {
		osSyncPrintf("ieNormVecF3()  {0,0,0} -> {0,0,0}\n");
		*arg1 = *arg0;
	} else {
		DivideInsideVec3fByScalar(temp_f0, arg0, arg1);
	}
}

// AI - Dot product of two 3D vectors
// US func_80083090_16B150 (src: GUESS, high)
f32 GetInsideDotProductVec3f(Vec3f *arg0, Vec3f *arg1) {
	return (arg0->x * arg1->x) + (arg0->y * arg1->y) + (arg0->z * arg1->z);
}

// AI - Subtract two 3D vectors (arg0 - arg1)
// US func_800830C0_16B180 (src: GUESS, high)
void SubtractInsideVec3f(Vec3f *arg0, Vec3f *arg1, Vec3f *arg2) {
	arg2->x = arg0->x - arg1->x;
	arg2->y = arg0->y - arg1->y;
	arg2->z = arg0->z - arg1->z;
}

// AI - Multiply vector by scalar
// US func_800830F4_16B1B4 (src: GUESS, high)
void MultiplyInsideVec3fByScalar(f32 arg0, Vec3f *arg1, Vec3f *arg2) {
	arg2->x = arg1->x * arg0;
	arg2->y = arg1->y * arg0;
	arg2->z = arg1->z * arg0;
}

// AI - Initialize effect billboard orientation matrix
// US func_8008311C_16B1DC (src: GUESS, medium)
void ComputeInsideBillboardAxes(void) {
	f32 sp34[3][3];
	s16 i;
	s16 j;
	Vec3f sp24;

	for (i = 0; i < 3; i++) {
		for (j = 0; j < 3; j++) {
			sp34[i][j] = D_800E7350[j][i];
		}
	}

	sp24.x = -0.5f;
	sp24.y = 0.5f;
	sp24.z = 0.0f;
	MultiplyInsideMatrixWithVec3f(&sp34[0][0], &sp24, (Vec3f *)D_800FB6A8);
	sp24.x = -sp24.x;
	MultiplyInsideMatrixWithVec3f(&sp34[0][0], &sp24, &D_800FB6B4);
	GetInsideVec3fCrossProduct((Vec3f *)D_800FB6A8, &D_800FB6B4, &D_800FB6C0);
	ieNormVecF3(&D_800FB6C0, &D_800FB6C0);
}

// AI - Allocate an effect slot from the pool of 15
// US func_80083224_16B2E4 (src: GUESS, high)
// EU func_80083254_16BE44
u8 AllocateInsideEffect(u8 arg0)
{
	u8 slot;
	u8 count;
	EffectSlot *slotPtr;
	u8 i;
	count = D_800FB7AC;
	if (count >= 0xF)
	{
		osSyncPrintf("WARNING : Out of space to create a new special effect of type %d.\n", arg0);
		slot = 0xFB;
	}
	else
	{
		slot = D_800FB7AD;
		slotPtr = &D_800FB6F8[slot];
		slotPtr->type = arg0;
		slotPtr->numUints = 0;
		slotPtr->unk6 = -6;
		slotPtr->unk8 = -6;
		D_800FB7AC = count + 1;
		D_800FB7AD = 0xF;
		i = slot;
		if (i < 0xF)
		{
			do
			{
				if (D_800FB6F8[i].type == 0xFA)
				{
					D_800FB7AD = i;
					i = 0xF;
				}
				i++;
			} while (i < 0xF);
		}
	}
	return slot;
}

// AI - Free/return an effect slot to the pool
// US func_80083300_16B3C0 (src: GUESS, high)
void FreeInsideEffect(u8 arg0) {

	if (D_800FB6F8[arg0].type == 0xFA) {
		osSyncPrintf("EFFECTS WARNING : Call to free up an effect which does not exist\n");
	} else {
		D_800FB6F8[arg0].type = 0xFA;
		D_800FB7AC = D_800FB7AC - 1;
		if (arg0 < D_800FB7AD) {
			D_800FB7AD = arg0;
		}
	}
}

// AI - Allocate a new visual effect instance (up to 200 max)
// US func_80083390_16B450 (src: GUESS, high)
s16 AllocateInsideEffectUnit(u8 arg0) {
	s16 i;
	s16 effect;

	if (D_800FC8E0 >= 0xC8) {
		osSyncPrintf("WARNING - New special effect unit cannot be allocated - out of space.\n");
		effect = -3;
	} else {
		effect = D_800FC8E2;
		D_800FB7B0[effect].unk0 = 1;
		D_800FB7B0[effect].unk2 = 1;
		D_800FB7B0[effect].unk4 = -5;

		if (D_800FB6F8[arg0].numUints == 0) {
			D_800FB6F8[arg0].unk6 = effect;
			D_800FB7B0[effect].unk6 = -4;
		} else {
			D_800FB7B0[effect].unk6 = D_800FB6F8[arg0].unk8;
			D_800FB7B0[D_800FB6F8[arg0].unk8].unk4 = effect;
		}

		D_800FB6F8[arg0].unk8 = effect;
		D_800FB6F8[arg0].numUints++;
		D_800FC8E0++;
		D_800FC8E2 = 0xC8;

		i = effect;
		if (effect < 0xC8) {
			do {
				if (D_800FB7B0[i].unk0 == 0) {
					D_800FC8E2 = i;
					i = 0xC8;
				}
				i++;
			} while (i < 0xC8);
			}
	}

	return effect;
}

// AI - Allocate three effect units for a slot; frees any already taken and returns -3 if one fails
// US func_800834CC_16B58C (src: GUESS, high)
s16 AllocateInsideTripleEffectUnit(u8 arg0) {
	s16 var_a2;
	s16 sp24;

	var_a2 = AllocateInsideEffectUnit(arg0);
	if (var_a2 != -3) {
		sp24 = AllocateInsideEffectUnit(arg0);
		if (sp24 == -3) {
			FreeInsideEffectUnit(var_a2, arg0);
			var_a2 = -3;
		} else if (AllocateInsideEffectUnit(arg0) == -3) {
			FreeInsideEffectUnit(var_a2, arg0);
			FreeInsideEffectUnit(sp24, arg0);
			var_a2 = -3;
		}
	}
	return var_a2;
}

// AI - Allocate two effect units for a slot; frees the first and returns -3 if the second fails
// US func_80083584_16B644 (src: GUESS, high)
s16 AllocateInsideDoubleEffectUnit(u8 arg0) {
	s16 sp1E;

	sp1E = AllocateInsideEffectUnit(arg0);
	if (sp1E != -3) {
		if (AllocateInsideEffectUnit(arg0) == -3) {
			FreeInsideEffectUnit(sp1E, arg0);
			sp1E = -3;
		}
	}
	return sp1E;
}

// Remove a visual effect from its slot's linked list.
// US func_800835F0_16B6B0 (src: GUESS, high)
// EU func_80083620_16C210
void FreeInsideEffectUnit(s16 arg0, u8 arg1) {

	if (D_800FB7B0[arg0].unk0 == 0) {
		osSyncPrintf("UNIT POOL CRITICAL ERROR - Call to free unused unit %d from effect %d\n", arg0, arg1);
		return;
	}

	switch (D_800FB6F8[arg1].numUints) {
		case 0:
			osSyncPrintf("ERROR : Tried to kill unit from effect which has no units.\n");
			D_800FB6F8[arg1].unk6 = -6;
			D_800FB6F8[arg1].unk8 = -6;
			return;

		case 1:
			D_800FB6F8[arg1].unk6 = -6;
			D_800FB6F8[arg1].unk8 = -6;
			break;

		case 2:
			if ((-4) == D_800FB7B0[arg0].unk6) {
				D_800FB6F8[arg1].unk6 = D_800FB7B0[arg0].unk4;
				D_800FB7B0[D_800FB6F8[arg1].unk6].unk6 = (-4);
				D_800FB7B0[D_800FB6F8[arg1].unk6].unk4 = (-5);
			} else if ((-5) == D_800FB7B0[arg0].unk4) {
				D_800FB6F8[arg1].unk8 = D_800FB7B0[arg0].unk6;
				D_800FB7B0[D_800FB6F8[arg1].unk6].unk6 = (-4);
				D_800FB7B0[D_800FB6F8[arg1].unk6].unk4 = (-5);
			} else {
				osSyncPrintf("ERROR : Unit list inconsistency occurred with 2 units left.\n");
			}
			break;

		default:
			if ((-4) == D_800FB7B0[arg0].unk6) {
				D_800FB6F8[arg1].unk6 = D_800FB7B0[arg0].unk4;
				D_800FB7B0[D_800FB7B0[arg0].unk4].unk6 = (-4);
			} else {
				if ((-5) == D_800FB7B0[arg0].unk4) {
					D_800FB6F8[arg1].unk8 = D_800FB7B0[arg0].unk6;
					D_800FB7B0[D_800FB7B0[arg0].unk6].unk4 = (-5);
				} else {
					D_800FB7B0[D_800FB7B0[arg0].unk4].unk6 = D_800FB7B0[arg0].unk6;
					D_800FB7B0[D_800FB7B0[arg0].unk6].unk4 = D_800FB7B0[arg0].unk4;
				}
			}
			break;
	}

	D_800FB7B0[arg0].unk0 = 0;
	D_800FB6F8[arg1].numUints = D_800FB6F8[arg1].numUints - 1;
	D_800FC8E0 = D_800FC8E0 - 1;
	if (arg0 < D_800FC8E2) {
		D_800FC8E2 = arg0;
	}
}

// AI - Remove three specific effects from a slot
// US func_80083814_16B8D4 (src: GUESS, high)
// EU func_80083844_16C434
void FreeInsideTripleEffectUnit(s16 arg0, u8 arg1)
{
	s16 sp1E;
	EffectSlot *new_var2;
	u8 new_var;
	new_var2 = D_800FB6F8;
	if ((arg0 < 0) ||
		(arg0 >= 0xC8) ||
		(arg1 >= 0xF) ||
		(((*(D_800FB6F8 + arg1)).type != 0xB) && (new_var2[arg1].type != 0xC)))
	{
	}
	else
	{
		sp1E = D_800FB7B0[arg0].unk4;
		FreeInsideEffectUnit((s32)arg0, arg1);
		new_var = arg1;
		arg0 = D_800FB7B0[sp1E].unk4;
		FreeInsideEffectUnit(sp1E, arg1);
		FreeInsideEffectUnit(arg0, new_var);
		return;
	}
	osSyncPrintf("EFFECTS WARNING : Call to free up invalid triple effect unit.\n");
}

// AI - Remove two specific effects from a slot
// US func_80083924_16B9E4 (src: GUESS, high)
// EU func_80083954_16C544
void FreeInsideDoubleEffectUnit(s16 arg0, u8 arg1) {
	s16 sp1E;

	if (arg0 >= 0 && arg0 < 0xC8 && arg1 < 0xF) {
		sp1E = D_800FB7B0[arg0].unk4;
		FreeInsideEffectUnit(arg0, arg1);
		FreeInsideEffectUnit(sp1E, arg1);
		return;
	}
	osSyncPrintf("EFFECTS WARNING : Call to free up invalid double effect unit.\n");
}

// AI - Remove all effects from a slot
// US func_800839B8_16BA78 (src: GUESS, high)
void FreeAllInsideEffectUnits(u8 arg0) {
	if (D_800FB6F8[arg0].numUints > 0) {
		do {
			FreeInsideEffectUnit(D_800FB6F8[arg0].unk6, arg0);
		} while (D_800FB6F8[arg0].numUints > 0);
	}
}

// Spawn a child particle from its template.
// US func_80083A20_16BAE0 (src: GUESS, high)
void SpawnInsideSparkParticle(u8 arg0, Vec3f *arg1, u8 arg2, u8 arg3) {
	Frontend52690Unk8Motion *template;
	Frontend52690Unk8Motion *spawn;
	Vec3f random;
	s16 spawnIdx;
	s16 spreadX;
	s16 spreadY;
	s16 spreadZ;

	template = (Frontend52690Unk8Motion *)(s32)&D_800FB7B0[D_800FB6F8[arg0].unk6].unk8;
	spawnIdx = AllocateInsideEffectUnit(arg0);
	if (spawnIdx == -3) {
		return;
	}

	if (template->unkA == 1) {
		spawn = (Frontend52690Unk8Motion *)(s32)&D_800FB7B0[spawnIdx].unk8;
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

		ieNormVecF3(&random, &random);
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

	spawn = (Frontend52690Unk8Motion *)(s32)&D_800FB7B0[spawnIdx].unk8;
	spawn->unk0 = template->unk0 + spreadX;
	spawn->unk2 = template->unk2 + spreadY;
	spawn->unk4 = template->unk4 + spreadZ;
	spawn->unk6 = -(spreadX / template->unk9);
	spawn->unk7 = -(spreadY / template->unk9);
	spawn->unk8 = -(spreadZ / template->unk9);
	spawn->unk9 = 12;
	spawn->unkA = 0;
}

// AI - Create a burst effect (explosion) with randomized particle positions
// US func_80083F08_16BFC8 (src: GUESS, high)
void CreateInsideSparksSystem(s16 arg0, s16 arg1, s16 arg2, s8 arg3, s8 arg4, s8 arg5, u8 arg6, u8 arg7, u8 arg8, u8 arg9, u8 arg10, u8 arg11, u8 arg12) {
	s16 effect;
	u8 slot;
	Unk84EECEffect *entry;
	Vec3f dir;
	s32 i;
	s32 count;

	i = AllocateInsideEffect(2);
	slot = i;
	if (i != 0xFB) {
		effect = AllocateInsideEffectUnit(slot);
		if (effect == -3) {
			osSyncPrintf("EFFECTS WARNING : Failed to create sparks system - cannot allocate any units\n");
			FreeInsideEffect(slot);
			return;
		}

		entry = &D_800FB7B0[effect];
			*(s16 *)((u8 *)&D_800FB6F8[0].unkA + slot * 12) = effect;
		entry->unk2 = arg9;
		entry->unk8 = arg0 << 2;
		entry->unkA = arg1 << 2;
		entry->unkC = arg2 << 2;
		entry->unkE = arg10;
		entry->unkF = arg11;
		entry->unk10 = arg12;
		entry->unk12 = 1;
		dir.x = arg3;
		dir.y = arg4;
		dir.z = arg5;
		ieNormVecF3(&dir, &dir);
		count = arg8;
		arg8 += 0;
		if (count >= 0x33) {
			count = 0x32;
		} else if (count == 0) {
			osSyncPrintf("SPECIAL FX WARNING : Call to create particle system with no sparks : 1 created\n");
			count = 1;
		}

		i = 0;
		if (count > 0) {
			do {
				SpawnInsideSparkParticle(slot, &dir, arg6, arg7);
				i = (i + 1) & 0xFF;
			} while (i < count);
		}
	}
}

// AI - Create a particle burst with specified parameters
// US func_800840F0_16C1B0 (src: GUESS, high)
void CreateInsideRadialSparksEffect(s16 arg0, s16 arg1, s16 arg2, s16 arg3, u8 arg4, u8 arg5, u8 arg6) {
	u8 slot;
	s32 effect;
	Unk84EECEffect *entry;
	s32 i;
	s32 count;

	slot = AllocateInsideEffect(2);
	effect = slot;
	if (effect != 0xFB) {
		effect = AllocateInsideEffectUnit(slot);
		if (effect == -3) {
			osSyncPrintf("EFFECTS WARNING : Failed to create sparks system - cannot allocate any units\n");
			FreeInsideEffect(slot);
			return;
		}

		D_800FB6F8[slot].unkA = effect;
		entry = &D_800FB7B0[effect];
		count = arg5;
		arg5 += 0;

		entry->unk2 = arg6;
		entry->unk8 = arg0 * 4;
		entry->unkA = arg1 * 4;
		entry->unkC = arg2 * 4;
		entry->unkE = 0xFF;
		entry->unkF = 0xFF;
		entry->unk10 = 0xFF;
		*(s16 *)&entry->unk14 = arg3;
		entry->unk12 = 2;
		entry->unk11 = arg4;

		if (count >= 0x33) {
			count = 0x32;
		} else if (count == 0) {
			osSyncPrintf("SPECIAL FX WARNING : Call to create particle system with no sparks : 1 created\n");
			count = 1;
		}

		i = 0;
		if (count > 0) {
			do {
				SpawnInsideSparkParticle(slot, 0, 0, 0);
				i = (i + 1) & 0xFF;
			} while (i < count);
		}
	}
}

// AI - Update effect state: movement, aging, and spawning sub-effects
// US func_80084258_16C318 (src: GUESS, high)
void UpdateInsideSparksEffect(u8 arg0) {
	EffectSlot *owner;
	s16 effect;
	EffectParticlePayload *s2;
	EffectParticlePayload *dstPos;

	for (owner = &D_800FB6F8[arg0],
		 effect = owner->unk6,
		 s2 = (EffectParticlePayload *)&D_800FB7B0[effect].unk8,
		 effect = D_800FB7B0[effect].unk4,
		 dstPos = (EffectParticlePayload *)&D_800FB7B0[effect].unk8;
		 effect != -5 && effect != -6;
		 dstPos = (EffectParticlePayload *)&D_800FB7B0[effect].unk8) {

			if (s2->unkA == 2) {
				u8 life;

				life = s2->unk9;
				if (life == 0) {
					FreeAllInsideEffectUnits(arg0);
					FreeInsideEffect(arg0);
					return;
				}

				dstPos->unk6 = (s8)((s2->unk0 - dstPos->unk0) / life);
				dstPos->unk7 = (s8)((s2->unk2 - dstPos->unk2) / s2->unk9);
				dstPos->unk8 = (s8)((s2->unk4 - dstPos->unk4) / s2->unk9);
				dstPos->unk0 += dstPos->unk6;
				dstPos->unk2 += dstPos->unk7;
				dstPos->unk4 += dstPos->unk8;
				if (dstPos->unk9 < 0xEB) {
					dstPos->unk9 += 0x14;
				}
				effect = D_800FB7B0[effect].unk4;
			} else {
				if (dstPos->unk9 < 0xF) {
					s16 nextEffect;

					if (owner->numUints < 3) {
						FreeAllInsideEffectUnits(arg0);
						FreeInsideEffect(arg0);
						return;
					}
					nextEffect = D_800FB7B0[effect].unk4;
					FreeInsideEffectUnit(effect, arg0);
					effect = nextEffect;
				} else {
					dstPos->unk0 += dstPos->unk6;
					dstPos->unk4 += dstPos->unk8;
					dstPos->unk2 += dstPos->unk7;
					dstPos->unkA += 1;
					if (dstPos->unkA >= 0xB) {
						dstPos->unk9 -= 0xA;
					}
					if (dstPos->unk2 < 2) {
						dstPos->unk2 = 2;
						dstPos->unk7 = 0;
					}
					if (dstPos->unk7 >= -0x13) {
						dstPos->unk7 -= 1;
					} else {
						dstPos->unk7 = -0x14;
					}
					if (!effect) {}
					effect = D_800FB7B0[effect].unk4;
				}
			}
	}

	if (s2->unkA == 2) {
		s2->unk9 -= 1;
		s2->unk6 = (s8)((func_800038E0_44E0() % 55) + 0xC8);
		s2->unk7 = (s8)((func_800038E0_44E0() % 55) + 0xC8);
		s2->unk8 = (s8)((func_800038E0_44E0() % 55) + 0xC8);
	}
}

// AI - Create a child particle effect with randomized spread and colors (debris/sparks)
void func_80084628_16C6E8(u8 arg0) {
	Unk84EECEffectPositionView *basePos;
	s32 unused;
	s16 spread;
	s16 effect;
	s16 positionIndex;
	u16 quarter;
	EffectParticlePayload *effectPos;
	Unk84EECEffect *effectRecord;
	s32 half;
	s32 third;
	basePos = (Unk84EECEffectPositionView *)&D_800FB7B0[(s32)D_800FB6F8[arg0].unk6].unk8;
	spread = D_800FB7B0[(s32)D_800FB6F8[arg0].unk6].unk2;
	effect = AllocateInsideEffectUnit(arg0);
	if (effect == -3) {
		return;
	}

	quarter = spread / 4;
	effectRecord = &D_800FB7B0[effect];
	effectRecord->unk2 = (func_800038E0_44E0() % quarter) + quarter;
	positionIndex = effect;
	effectPos = (EffectParticlePayload *)(u32)&D_800FB7B0[(s32)positionIndex].unk8;
	effectPos->unk6 = (basePos->unk9 + basePos->unk6.bytes.high) / 2;
	effectPos->unk7 = (basePos->unkA + basePos->unk6.bytes.low) / 2;
	effectPos->unk8 = (basePos->unkB + basePos->unk8) / 2;
	effectPos->unk9 = (func_800038E0_44E0() % 0x32) + 0x5A;

	half = quarter / 2;
	third = quarter / 3;
	effectPos->unkA = (func_800038E0_44E0() % half) + third;
	effectPos->unkC = (func_800038E0_44E0() % half) + third;
	effectPos->unkB = (func_800038E0_44E0() % half) + third;
	effectPos->unkD = (func_800038E0_44E0() % half) + third;

	effectPos->unk0 = ((func_800038E0_44E0() % spread) / 2) + basePos->unk0 - quarter;
	effectPos->unk2 = basePos->unk2;
	effectPos->unk4 = ((func_800038E0_44E0() % spread) / 2) + basePos->unk4 - quarter;
}

// AI - Create a child effect based on a parent effect's position
void func_80084980_16CA40(u8 arg0, u8 arg1)
{
	u16 quarter;
	s16 effect;
	Unk84EECEffectPositionView *basePos;
	s16 spread;
	Unk84EECEffectPositionView *effectPos;

	basePos = (Unk84EECEffectPositionView *)&D_800FB7B0[D_800FB6F8[arg0].unk6].unk8;
	spread = D_800FB7B0[D_800FB6F8[arg0].unk6].unk2;
	if (arg1 == 0xFB)
	{
		return;
	}
	effect = AllocateInsideEffectUnit(arg1);
	if (effect == -3)
	{
		return;
	}

	quarter = spread / 4;
	D_800FB7B0[effect].unk2 = (func_800038E0_44E0() % 5) + quarter;
	effectPos = (Unk84EECEffectPositionView *)&D_800FB7B0[effect].unk8;

	effectPos->unk0 = (basePos->unk0 + ((func_800038E0_44E0() % spread) / 2)) - quarter;

	effectPos->unk2 = ((func_800038E0_44E0() % 10) + basePos->unk2) + quarter;

	effectPos->unk4 = (basePos->unk4 + ((func_800038E0_44E0() % spread) / 2)) - quarter;
	effectPos->unk9 = 0x3C;
	effectPos->unkA = 0;

	effectPos->unk6.bytes.high = (func_800038E0_44E0() % 30) + 0xB4;

	effectPos->unk6.bytes.low = (func_800038E0_44E0() % 30) + 0xA0;

	effectPos->unk8 = (func_800038E0_44E0() % 30) + 0xA0;
}

// AI - Allocate an effect slot and store a value
s32 func_80084C18_16CCD8(u8 arg0)
{
	u8 result = AllocateInsideEffect(1);

	if (result != 0xFB)
	{
		D_800FB6F8[result].unk2 = arg0;
	}
	return result;
}

// Create a fire effect
// US func_80084C68_16CD28 (src: GUESS, high)
u8 StartInsideFireEffect(s16 arg0, volatile s16 arg1, s16 arg2, u16 arg3, u16 arg4, u8 arg5, u8 arg6, u8 arg7) {
	Unk84EECEffect *entry;
	Unk84EECEffectTailUpdate *data;
	s16 effect;
	u16 bright;
	u8 slot;

	if ((slot = AllocateInsideEffect(0)) != 0xFB) {
		effect = AllocateInsideDoubleEffectUnit(slot);
		if (effect == -3) {
			osSyncPrintf("EFFECTS WARNING : Cannot start fire effect - there are no units left\n");
			FreeInsideEffect(slot);
			return 0xFB;
		}

		entry = &D_800FB7B0[effect];
		D_800FB6F8[slot].unkA = effect;

		data = (Unk84EECEffectTailUpdate *)&D_800FB7B0[entry->unk4].unk8;
		entry->unk8 = arg0 * 4;
		entry->unkA = arg1 * 4;
		entry->unkC = arg2 * 4;
		data->pad4 = 0;

		entry->unkE = arg5;
		entry->unkF = arg6;
		entry->unk10 = arg7;

		if (arg4 == 0xFFFF) {
			entry->unk2 = arg3;
		} else {
			entry->unk2 = arg3 / 16;
		}

		if (entry->unk2 < 0x10) {
			entry->unk2 = 0x10;
		}

		data->pad2 = arg3;
		if (data->pad2 < 0x18) {
			data->pad2 = 0x18;
		}

		data->pad0 = arg4;

		data = (Unk84EECEffectTailUpdate *)&entry->unk8;
		bright = (u8)(arg5 / 3) + arg5;
		if (bright >= 0x100) {
			bright = 0xFF;
		}
		data->unk9 = bright;

		bright = (u8)(arg6 / 3) + arg6;
		if (bright >= 0x100) {
			bright = 0xFF;
		}
		data->unkA = bright;

		bright = (u8)(arg7 / 3) + arg7;
		if (bright >= 0x100) {
			bright = 0xFF;
		}
		D_800FB7B0[effect].unk13 = bright;

		D_800FB6F8[slot].unk2 = func_80084C18_16CCD8(slot);
	}

	return slot;
}

// AI - Create a linked paired effect (two entries linked together)
s16 func_80084EEC_16CFAC(s16 arg0, s16 arg1, s16 arg2, volatile s16 arg3, u8 arg4, u8 arg5, u8 arg6, u8 arg7, u8 arg8, u8 arg9, u8 arg10, u8 arg11) {
	s16 effect;
	s16 linkedIndex;
	s16 x;
	s16 y;
	s16 z;
	s16 scale;
	Unk84EECEffect *entry;
	Unk84EECEffect *other;
	Unk84EECEffectTailUpdate *entryTail;

	effect = AllocateInsideDoubleEffectUnit(0xD);
	if (effect != -3) {
		D_800FB7B0[effect].unk2 = (f32)arg3 * 0.9;
		entry = &D_800FB7B0[effect];
		entryTail = (Unk84EECEffectTailUpdate *)&entry->unk8;
		x = arg0 * 4;
		y = arg1 * 4;
		z = arg2 * 4;
		entry->unk8 = x;
		entry->unkA = y;
		entry->unkC = z;
		entry->unk11 = arg10;
		entry->unk15 = arg11;
		entry->unkE = arg4;
		entry->unkF = arg5;
		entry->unk10 = arg6;

		scale = 0xF;
		if ((arg10 + 0xF) >= 0x100) {
			scale = (u8)(0xFF - arg10);
		}

		entryTail->unkB = scale;
		entryTail->unkA = 0;
		entryTail->unkC = 0;

		linkedIndex = D_800FB7B0[effect].unk4;
		other = &D_800FB7B0[linkedIndex];
		other->unk8 = x;
		other->unkA = y;
		other->unkC = z;
		other->unk11 = arg10;
		other->unk13 = scale;
		other->unk12 = 0;
		other->unk14 = 0;
		other->unk15 = arg11;
		other->unk2 = arg3;
		other->unkE = arg7;
		other->unkF = arg8;
		other->unk10 = arg9;
	}

	return effect;
}

// Create a candle flame effect
s16 func_8008506C_16D12C(s16 arg0, s16 arg1, s16 arg2, s16 arg3)
{
	Unk84EECEffectTailUpdate *temp_s0;
	s16 effect;
	effect = AllocateInsideEffectUnit(0xC);
	if (effect != -3)
	{
		temp_s0 = (Unk84EECEffectTailUpdate *)&D_800FB7B0[effect].unk8;
		D_800FB7B0[effect].unk2 = arg3;
		D_800FB7B0[effect].unk8 = arg0 * 4;
		D_800FB7B0[effect].unkA = arg1 * 4;
		D_800FB7B0[effect].unkC = arg2 * 4;

		temp_s0->unk9 = (func_800038E0_44E0() % (arg3 / 2)) + arg3 / 3;
		temp_s0->unkB = (func_800038E0_44E0() % (arg3 / 2)) + arg3 / 3;
		temp_s0->unkA = (func_800038E0_44E0() % (arg3 / 2)) + arg3 / 3;
		temp_s0->unkC = (func_800038E0_44E0() % (arg3 / 2)) + arg3 / 3;
		temp_s0->unk6.word = func_80084EEC_16CFAC(arg0, arg1 + (arg3 / 8), arg2, arg3 * 2, 0xF0, 0xC8, 0x64, 0xFF, 0xB4, 0x46, 0x32, 1);
	}
	return effect;
}

// AI - Spawn a child particle effect with randomized offset from parent
void func_800852B8_16D378(u8 arg0) {
	s32 headIndex;
	s16 index;
	s16 templateIndex;
	JetStreamParticleState *particle;
	Unk84EECEffectTemplateData *emitter;
	Vec3f base;
	Vec3f random;
	Unk84EECEffect *head[2];

	headIndex = D_800FB6F8[arg0].unk6;
	headIndex &= -1;
	templateIndex = D_800FB7B0[headIndex].unk4;
	head[0] = &D_800FB7B0[headIndex];
	index = AllocateInsideEffectUnit(arg0);
	if (index == -3) {
		return;
	}

	particle = (JetStreamParticleState *)&head[0]->unk8;
	D_800FB7B0[index].unk8 = particle->position[0];
	D_800FB7B0[index].unkA = particle->position[1];
	D_800FB7B0[index].unkC = particle->position[2];

	emitter = (Unk84EECEffectTemplateData *)&D_800FB7B0[(&templateIndex)[0]].unk8;
	D_800FB7B0[index].unk11 = emitter->unk10;
	D_800FB7B0[index].unk2 = head[0]->unk2 + (func_800038E0_44E0() % (head[0]->unk2 * 2));

	base.x = emitter->offsetX;
	base.y = emitter->offsetY;
	base.z = emitter->offsetZ;
	ieNormVecF3(&base, &base);

	random.x = (f32)((f64)(f32)(func_800038E0_44E0() % emitter->radius) / 255.0);
	if ((func_800038E0_44E0() % 21) < 10) {
		random.x = 0.0f - random.x;
	}
	random.x += base.x;

	random.y = (f32)((f64)(f32)(func_800038E0_44E0() % emitter->radius) / 255.0);
	if ((func_800038E0_44E0() % 21) < 10) {
		random.y = 0.0f - random.y;
	}
	random.y += base.y;

	random.z = (f32)((f64)(f32)(func_800038E0_44E0() % emitter->radius) / 255.0);
	if ((func_800038E0_44E0() % 21) < 10) {
		random.z = 0.0f - random.z;
	}
	random.z += base.z;

	particle = (JetStreamParticleState *)&D_800FB7B0[index].unk8;
	ieNormVecF3(&random, &random);
	particle->velocity[0] = (emitter->strength / 4) * random.x;
	particle->velocity[1] = (emitter->strength / 4) * random.y;
	particle->velocity[2] = (emitter->strength / 4) * random.z;
}

// AI - Create a simple effect instance with position and color data
// US func_8008568C_16D74C (src: GUESS, high)
void CreateInsideWaterSplashEffect(s16 arg0, s16 arg1, u16 arg2, u8 arg3, u8 arg4, u8 arg5, u8 arg6) {
	s16 temp_arg0;
	s16 effect;
	Unk84EECEffect *entry;

	temp_arg0 = arg0;
	effect = AllocateInsideEffectUnit(0xB);
	if (effect != -3) {
		entry = &D_800FB7B0[effect];
			entry->unk8 = temp_arg0;
		entry->unkA = 1;
		entry->unk11 = 0;
		entry->unk2 = arg2;
		entry->unkC = arg1;
		entry->unk12 = arg6;
		entry->unkE = arg3;
		entry->unkF = arg4;
		entry->unk10 = arg5;
		entry->unk13 = arg2 / 2;
		if ((entry->unk13) == 0) {
			entry->unk13 = 1;
		}
	}
}

// AI - Create a multi-part debris/shatter effect with two linked entries
// US func_8008574C_16D80C (src: GUESS, high)
u8 CreateInsideSpurtEffect(s16 arg0, s16 arg1, s16 arg2, s8 arg3, s8 arg4, s8 arg5, u8 arg6, u16 arg7, u8 arg8, u8 arg9, u8 arg10, u8 arg11, u8 arg12, u8 arg13) {
	s32 pad0;
	s32 pad1;
	s32 pad2;
	s16 effect;
	Unk84EECEffect *entry;
	Unk84EECEffectBytes *other;
	s16 clamp;
	u8 ret;
	Unk84EECEffectTailUpdate *tail;
	u8 temp;
	s32 childIndex;
	Unk84EECEffectTailUpdate *childTail;

	pad0 = 0;
	pad1 = 0;
	pad2 = 0;

	if ((ret = AllocateInsideEffect(7)) != 0xFB) {
		effect = AllocateInsideDoubleEffectUnit(ret);
		temp = arg10;
		if (effect == -3) {
			osSyncPrintf("INSIDE EFFECTS WARNING : Spurt effect not created - could not allocated any units\n");
			FreeInsideEffect(ret);
			return 0xFB;
		} else {
			entry = &D_800FB7B0[effect];
			childIndex = entry->unk4;
			other = (Unk84EECEffectBytes *)&D_800FB7B0[childIndex];
			entry->unk2 = arg7;
			entry->unk8 = arg0 << 2;
			entry->unkA = arg1 << 2;
			entry->unkC = arg2 << 2;

			other->unk8 = arg3;
			other->unk9 = arg4;
			other->unkA = arg5;
			other->unkB = arg6;
			other->unkC = arg9;
			childTail = (Unk84EECEffectTailUpdate *)&other->unk8;

			entry->unkE = temp;
			entry->unkF = arg11;
			entry->unk10 = arg12;
			tail = (Unk84EECEffectTailUpdate *)&entry->unk8;

			clamp = temp - 0x78;

			if (clamp < 0) {
				clamp = 0;
			}
			tail->unk9 = clamp;

			clamp = arg11 - 0x78;
			if (clamp < 0) {
				clamp = 0;
			}
			tail->unkA = clamp;

			clamp = arg12 - 0x78;
			if (clamp < 0) {
				clamp = 0;
			}
			tail->unkB = clamp;

			childTail->pad8 = arg13;
			if (arg8 >= 0x4C) {
				arg8 = 0x4B;
			} else if (arg8 == 0) {
				arg8 = 1;
			}
			childTail->unk5 = arg8;
			childTail->unk6.word = 0;
		}
	}

	return ret;
}

// AI - Wrapper to create a debris effect with preset parameters
void func_800858F4_16D9B4(s16 arg0, s16 arg1, s16 arg2) {
	CreateInsideSpurtEffect(arg0, arg1, arg2, 0, 0x78, 0, 0x28, 8, 0x1E, 0x96, 0xAA, 0xB4, 0xFF, 0x78);
}

// AI - Create a random scatter effect with sub-particle burst
s16 func_80085984_16DA44(s16 arg0, u8 arg1, u8 arg2, s16 arg3, s16 arg4, s16 arg5) {
	s8 dirX;
	s8 dirY;
	ScatterEffectScratch scratch;
	s16 ret;
	EffectRandomPair random;

	ret = AllocateInsideEffectUnit(0xE);
	if (ret != -3) {
		D_800FB7B0[ret].unk2 = arg0;
		scratch.data = (UnkScatterEffectTail *)&D_800FB7B0[ret].unk8;
		scratch.data->unk0 = (func_800038E0_44E0() % arg1) + arg3 * 4 - arg1 / 2;
		scratch.data->unk2 = (func_800038E0_44E0() % arg1) + arg4 * 4 - arg1 / 2;
		scratch.data->unk4 = (func_800038E0_44E0() % arg1) + arg5 * 4 - arg1 / 2;
		scratch.data->unk6 = -1;
		scratch.data->unk7 = -1;
		scratch.data->unk8 = -1;
		scratch.data->unk9 = arg1;
		scratch.data->unkA = func_800038E0_44E0() % 8;
		scratch.data->unkB = arg2;
		scratch.data->unkC = 0;

		dirX = (func_800038E0_44E0() % 70) + 0x37;
		dirY = (func_800038E0_44E0() % 70) + 0x37;
		if ((func_800038E0_44E0() % 20) < 0xA) {
			dirX = -dirX;
		}
		if ((func_800038E0_44E0() % 20) < 0xA) {
			dirY = -dirY;
		}

		random.values.first = func_800038E0_44E0();
		random.values.second = func_800038E0_44E0();
		scratch.randomValue = func_800038E0_44E0();
		CreateInsideSparksSystem(arg3, arg4, arg5, dirX, (random.values.first % 60) + 0x41, dirY, 0x1E, (random.values.second % 60) + 0x46, (scratch.randomValue % 3) + 3, 0xA, 0xC8, 0xC8, 0xFF);
	}

	return ret;
}

// AI - Create a scatter effect with a specific flag set
void func_80085CB4_16DD74(s16 arg0, s16 arg1, s16 arg2) {
	s32 temp_v0;

	temp_v0 = func_80085984_16DA44(0x28, 0x50, (func_800038E0_44E0() % 5) + 5, arg0, arg1, arg2);
	if (temp_v0 != -3) {
		D_800FB7B0[temp_v0].unk14 = 1;
	}
}

// AI - Update effect slot type 1: animation and aging
void func_80085D40_16DE00(u8 arg0) {
	EffectSlot *temp_s4;
	s16 var_s3;
	Unk84EECEffectTailUpdate *temp_s0;
	s16 temp_s0_2;
	s32 rand2;

	temp_s4 = &D_800FB6F8[(u8)arg0];
	var_s3 = temp_s4->unk6;
	if ((var_s3 == -5) || (var_s3 == -6)) {
		return;
	}

	for (;;) {
		temp_s0 = (Unk84EECEffectTailUpdate *)&D_800FB7B0[var_s3].unk8;
		if (D_800FB7B0[var_s3].unk11 < 0x1E) {
			if ((temp_s4->unk2 == 0xF1) && (temp_s4->numUints == 1)) {
				FreeAllInsideEffectUnits(arg0);
				FreeInsideEffect(arg0);
				return;
			}

			temp_s0_2 = D_800FB7B0[var_s3].unk4;
			FreeInsideEffectUnit(var_s3, arg0);
			var_s3 = temp_s0_2;
		} else {
			if (temp_s0->unkA == 0) {
				if (temp_s0->unk9 >= 0xAB) {
					temp_s0->unkA = 1;
				} else {
					temp_s0->unk9 = temp_s0->unk9 + 0x13;
				}
			} else {
				temp_s0->unk9 -= 0x19;
			}

			rand2 = func_800038E0_44E0() % 2;
			temp_s0->pad2 = (temp_s0->pad2 + rand2) + 2;
			rand2 = func_800038E0_44E0() % 2;
			D_800FB7B0[var_s3].unk2 = (D_800FB7B0[var_s3].unk2 + rand2) + 2;
			temp_s0->unk6.bytes.high -= 3;
			temp_s0->unk6.bytes.low -= 3;
			temp_s0->pad8 -= 3;
			var_s3 = D_800FB7B0[var_s3].unk4;
		}

		if ((var_s3 == -5) || (var_s3 == -6)) {
			break;
		}
	}
}

// AI - Update effect slot type 0: random jitter, color, and lifecycle
// US func_80085F28_16DFE8 (src: GUESS, high)
void UpdateInsideFireEffect(u8 arg0) {
	Unk84EECEffectTailUpdate *emitterData;
	Unk84EECEffect *root;
	s16 jitterDivisor;
	s16 randomMatch;
	EffectSlot *slot;
	s16 *effectSize;
	s16 particleIndex;
	s32 rootIndex;
	EffectSlot *savedSlot[1];
	Vec3s *rootPosition;
	Unk84EECEffectBytes *emitterHeader[1];

	{
		s32 emitterIndex;

		slot = &D_800FB6F8[arg0];
		rootIndex = slot->unk6;
		rootIndex &= -1;
		root = &D_800FB7B0[rootIndex];
		emitterIndex = root->unk4;
		emitterIndex &= -1;
		effectSize = &root->unk2;
		rootPosition = (Vec3s *)&root->unk8;
		emitterData = (Unk84EECEffectTailUpdate *)&((Unk84EECEffectBytes *)D_800FB7B0)[emitterIndex].unk8;
		emitterData->pad4++;
		if (emitterData->pad4 == 0x10) {
			emitterData->pad4 = 0;
		}
		emitterHeader[0] = &((Unk84EECEffectBytes *)D_800FB7B0)[emitterIndex];
		savedSlot[0] = slot;
	}

	jitterDivisor = 6;
	randomMatch = 1;
	if ((func_800038E0_44E0() % jitterDivisor) == randomMatch) {
		emitterData->unk5 = (func_800038E0_44E0() % (*effectSize / 4)) - (*effectSize / 8);
	}
	if ((func_800038E0_44E0() % jitterDivisor) == randomMatch) {
		emitterData->unk6.bytes.low = (func_800038E0_44E0() % (*effectSize / 4)) - (*effectSize / 8);
	}
	if ((func_800038E0_44E0() % jitterDivisor) == randomMatch) {
		emitterData->unk6.bytes.high = (func_800038E0_44E0() % (*effectSize / 4)) - (*effectSize / 8);
	}
	if ((func_800038E0_44E0() % jitterDivisor) == randomMatch) {
		emitterData->pad8 = (func_800038E0_44E0() % (*effectSize / 4)) - (*effectSize / 8);
	}

	if ((func_800038E0_44E0() % 4) == randomMatch) {
		s16 slotIndex;

		slotIndex = savedSlot[0]->unk2;
		if (D_800FB6F8[slotIndex].numUints < 0x23) {
			func_80084980_16CA40(arg0, slotIndex);
		}
	}

	if (((func_800038E0_44E0() % 2) == randomMatch) && (savedSlot[0]->numUints < 0x14)) {
		func_80084628_16C6E8(arg0);
	}

	if (emitterData->pad0 != 0xFFFF) {
		if (emitterData->pad0 > 0) {
			emitterData->pad0--;
			if ((*effectSize) < emitterData->pad2) {
				*effectSize = (*effectSize) + 2;
				rootPosition->y = rootPosition->y + 1;
			}
		} else {
			if ((*effectSize) >= 0x1F) {
				*effectSize = (*effectSize) - 2;
				rootPosition->y = rootPosition->y - 1;
			} else {
				s16 expirationIndex;

				expirationIndex = savedSlot[0]->unk2;
				if (expirationIndex != 0xFB) {
					D_800FB6F8[expirationIndex].unk2 = 0xF1;
				}
				FreeAllInsideEffectUnits(arg0);
				FreeInsideEffect(arg0);
				return;
			}
		}
	}

	particleIndex = emitterHeader[0]->unk4;
	for (; (particleIndex != -5) && (particleIndex != -6);) {
		Unk84EECEffectTailUpdate *data;

		data = (Unk84EECEffectTailUpdate *)&D_800FB7B0[particleIndex].unk8;
		if (D_800FB7B0[particleIndex].unk11 < 0x1E) {
			s16 nextEffect;

			nextEffect = D_800FB7B0[particleIndex].unk4;
			FreeInsideEffectUnit(particleIndex, arg0);
			particleIndex = nextEffect;
		} else {
			data->unkA = (func_800038E0_44E0() % 8) + 5;
			data->unkC = (func_800038E0_44E0() % 8) + 5;
			data->unkB = (func_800038E0_44E0() % 0xA) + 7;
			data->unkD = (func_800038E0_44E0() % 0xA) + 7;
			data->unk9 = (data->unk9 - (func_800038E0_44E0() % 4)) - 6;
			data->pad2 += (func_800038E0_44E0() % 4) + 5;
			data->unk6.bytes.low = data->unk6.bytes.low - 2;
			data->pad8 = data->pad8 - 3;
			particleIndex = D_800FB7B0[particleIndex].unk4;
		}
	}
}

// AI - Update effect slot type 3: movement, color cycling, and expiration
void func_80086550_16E610(void)
{
	s16 effect;
	s16 nextEffect;
	u8 alpha;

	alpha = 0xFF;
	for (effect = D_800FB6F8[14].unk6; (effect != -5) && (effect != -6);)
	{
		Unk84EECEffectPositionView *tail;
		s8 *entry8;

		tail = (Unk84EECEffectPositionView *)&D_800FB7B0[effect].unk8;
		entry8 = (s8 *)tail;
		D_800FB7B0[effect].unk13--;
		if (D_800FB7B0[effect].unk13 == 0)
		{
			nextEffect = D_800FB7B0[effect].unk4;
			FreeInsideEffectUnit(effect, 0xE);
			effect = nextEffect;
		}
		else
		{
			if (tail->unkC == 1)
			{
				tail->unk0 += D_800FB6F0.x * 4;
				tail->unk2 += D_800FB6F0.y * 4;
				tail->unk4 += D_800FB6F0.z * 4;
			}

			entry8[6] = (func_800038E0_44E0() % 0x55) + 0xAA;
			entry8[7] = (func_800038E0_44E0() % 0x55) + 0xAA;
			tail->unk8 = alpha;
			tail->unkA++;
			if (tail->unkA >= 8)
			{
				tail->unkA = 0;
			}
					effect = D_800FB7B0[effect].unk4;
		}
	}
}

// AI - Update effect slot type 4: oscillating ping-pong animation
void func_80086728_16E7E8(void) {
	s16 effect;

	for (effect = D_800FB6F8[13].unk6; (effect != -5) && (effect != -6); effect = D_800FB7B0[effect].unk4) {
			s32 value;
			Unk84EECEffect *entry;
			s8 *entry8;

			entry = &D_800FB7B0[effect];
					entry8 = (s8 *) entry + 8;
			if ((u8)entry8[0xC] == 0) {
				value = (s16)((func_800038E0_44E0() % 2) + 2);
				value += entry8[0xA];
				if (entry8[0xB] < value) {
					entry8[0xC] = 1;
				} else {
					entry8[0xA] = value;
				}
			} else {
				value = (s16)(-5 - (func_800038E0_44E0() % 5));
				value += entry8[0xA];
				if (value < -entry8[0xB]) {
					entry8[0xC] = 0;
				} else {
					entry8[0xA] = value;
				}
			}
	}
}

// AI - Update effect slot type 5: randomize spread values
void func_8008688C_16E94C(void) {
	s16 effect;
	Unk84EECEffectPositionView *tail;

	for (effect = D_800FB6F8[12].unk6; (effect != -5) && (effect != -6); effect = D_800FB7B0[effect].unk4) {
		Unk84EECEffectPositionView *tailCopy;
		s32 spread;

		tail = (Unk84EECEffectPositionView *) &D_800FB7B0[effect].unk8;
		tailCopy = tail;
		spread = D_800FB7B0[effect].unk2 / 4;
		spread = (s16) spread;

		tail->unk9 = (func_800038E0_44E0() % spread) + spread;
		tail->unkB = (func_800038E0_44E0() % spread) + spread;
		tail->unkA = (func_800038E0_44E0() % spread) + spread;
		tailCopy->unkC = (func_800038E0_44E0() % spread) + spread;
	}
}

// AI - Update effect slot type 6: manage shrinking/lifetime
// US func_80086A34_16EAF4 (src: GUESS, high)
void UpdateInsideWaterSplashEffects(void) {
	s16 effect;
	s16 nextEffect;

	effect = D_800FB6F8[11].unk6;
	if ((effect != -5) && (effect != -6)) {
		do {
			Unk84EECEffectPositionView *tail = (Unk84EECEffectPositionView *) &D_800FB7B0[effect].unk8;
			if (D_800FB7B0[effect].unk12 < 9) {
				nextEffect = D_800FB7B0[effect].unk4;
				FreeInsideEffectUnit(effect, 0xB);
					effect = nextEffect;
			} else {
				if (tail->unk9 < 4) {
					D_800FB7B0[effect].unk2 += tail->unkB;
				}
				tail->unk9++;
				tail->unkA -= 7;
						effect = D_800FB7B0[effect].unk4;
			}
		} while ((effect != -5) && (effect != -6));
	}
}

// Move particles, handle impacts, and emit new particles.
// US func_80086B34_16EBF4 (src: GUESS, high)
void UpdateInsideSpurtEffect(u8 arg0) {
	u8 slotIdx;
	EffectSlot *slot;
	Unk84EECEffect *head;
	Unk84EECEffectPositionView *entryTail;
	UnkScatterEffectTail *headTail;
	Unk84EECEffectTailUpdate *emitter;
	s32 rootIndex;
	s32 emitterIndex;
	Unk84EECEffect *emitterHeader[1];
	Unk84EECEffect *entry;
	s16 next;
	s16 effect;
	u16 timer;
	s8 clamp;
	s32 i;
	u8 count;

	slotIdx = arg0;
	slot = &D_800FB6F8[slotIdx];
	rootIndex = slot->unk6;
	head = &D_800FB7B0[rootIndex];
	emitterIndex = head->unk4;
	emitterHeader[0] = &((Unk84EECEffect *)(s32)D_800FB7B0)[emitterIndex];
	effect = emitterHeader[0]->unk4;

	if ((effect != -5) && (effect != -6)) {
		clamp = -0x14;
		do {
			headTail = (UnkScatterEffectTail *)&head->unk8;
			entry = &D_800FB7B0[effect];
			entryTail = (Unk84EECEffectPositionView *)&entry->unk8;

			entryTail->unk0 += (s8)entry->unk12;
			entryTail->unk4 += (s8)entry->unk14;
			entry->unkA += (s8)entry->unk13;

			if ((s8)entryTail->unkB >= -0x13) {
				entryTail->unkB = (s8)entryTail->unkB - 1;
			} else {
				entryTail->unkB = clamp;
			}

			if (entryTail->unk2 < 2) {
				CreateInsideWaterSplashEffect(entryTail->unk0, entryTail->unk4, entry->unk2, headTail->unk6, headTail->unk7, headTail->unk8, entryTail->unk9);

				if ((slot->numUints < 4) && (((Unk84EECEffectBytes *)emitterHeader[0])->unkD == 0)) {
					FreeAllInsideEffectUnits(slotIdx);
					FreeInsideEffect(slotIdx);
					return;
				}

				next = D_800FB7B0[effect].unk4;
				FreeInsideEffectUnit(effect, slotIdx);
				effect = next;
			} else {
				effect = D_800FB7B0[effect].unk4;
			}
		} while ((effect != -5) && (effect != -6));
	}

	emitter = (Unk84EECEffectTailUpdate *)&emitterHeader[0]->unk8;
	timer = (u16)emitter->unk6.word;
	if (timer > 0) {
		emitter->unk6.word = timer - 1;
		return;
	}

	count = (func_800038E0_44E0() % 3) + 2;
	for (i = 0; i < count; i = (i + 1) & 0xFF) {
		if (emitter->unk5 > 0) {
			func_800852B8_16D378(slotIdx);
			emitter->unk5--;
		}
	}
}

// Update each of the fifteen effect slots.
// US func_80086D88_16EE48 (src: GUESS, high)
void UpdateInsideEffects(void) {
	s32 i;

	for (i = 0; i < 0xF; i = (i + 1) & 0xFF) {
		switch (D_800FB6F8[i].type) {
			case 0:
				UpdateInsideFireEffect(i);
				break;
			case 1:
				func_80085D40_16DE00(i);
				break;
			case 2:
				UpdateInsideSparksEffect(i);
				break;
			case 3:
				func_80086550_16E610();
				break;
			case 4:
				func_80086728_16E7E8();
				break;
			case 5:
				func_8008688C_16E94C();
				break;
			case 6:
				UpdateInsideWaterSplashEffects();
				break;
			case 7:
				UpdateInsideSpurtEffect(i);
				break;
			case 8:
				func_80089834_1718F4(i);
				break;
		}
	}
}

// Remove a slot and clean up its linked effects.
void func_80086E90_16EF50(u8 arg0) {
	if (arg0 < 0xF) {
		if (D_800FB6F8[arg0].type == 0) {
			FreeAllInsideEffectUnits(arg0);
			if (D_800FB6F8[arg0].unk2 != 0xFB) {
				D_800FB6F8[D_800FB6F8[arg0].unk2].unk2 = 0xF1;
			}
			FreeInsideEffect(arg0);
		}
	}
}

// AI - Remove effects linked to slot 0xD
void func_80086F24_16EFE4(s16 arg0) {
	if (arg0 != -3) {
		FreeInsideDoubleEffectUnit(arg0, 0xD);
	}
}

// AI - Remove a specific effect and its linked sub-effect
void func_80086F58_16F018(s16 arg0) {
	if (arg0 != -3) {
		func_80086F24_16EFE4(*(s16 *)&D_800FB7B0[arg0].unkE);
		FreeInsideEffectUnit(arg0, 0xC);
	}
}

// Render the main billboard and its linked particles.
void func_80086FC4_16F084(u8 arg0) {
	Unk84EECEffect *particle;
	UnkScatterEffectTail *position;
	EffectBillboardFrame *frame;
	f32 offsetX1;
	f32 offsetZ1;
	f32 offsetX2;
	s16 effect;
	s16 rootIndex;
	s16 frameIndex;
	f32 offsetZ2;
	f32 height1;
	f32 height2;

	rootIndex = D_800FB6F8[arg0].unk6;
	frameIndex = D_800FB7B0[rootIndex].unk4;

	position = (UnkScatterEffectTail *)(s32)&D_800FB7B0[rootIndex].unk8;

	gDPPipeSync(displayListCursor++);
	gDPSetCombineLERP(displayListCursor++, 0, 0, 0, SHADE, TEXEL0, 0, SHADE, 0, 0, 0, 0, SHADE, TEXEL0, 0, SHADE, 0);
	gDPPipeSync(displayListCursor++);
	gDPLoadTextureBlock_4b(displayListCursor++, K0_TO_PHYS(D_1007A70[((Unk84EECEffectBytes *)&D_800FB7B0[frameIndex])->unkC]), G_IM_FMT_I, 32, 32, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);

	offsetX1 = D_800FB6A8[0] * D_800FB7B0[rootIndex].unk2;
	height1 = D_800FB6A8[1] * D_800FB7B0[rootIndex].unk2;
	offsetZ1 = D_800FB6A8[2] * D_800FB7B0[rootIndex].unk2;
	offsetX2 = D_800FB6A8[3] * D_800FB7B0[rootIndex].unk2;
	height2 = D_800FB6A8[4] * D_800FB7B0[rootIndex].unk2;
	offsetZ2 = D_800FB6A8[5] * D_800FB7B0[rootIndex].unk2;

	frame = (EffectBillboardFrame *)(s32)&D_800FB7B0[frameIndex].unk8;

	vertexCursor->v.ob[0] = (s16)(s32)((position->unk0 + frame->offsetX1) + offsetX1);
	vertexCursor->v.ob[1] = (s16)(s32)((position->unk2 + frame->offsetY1) + height1);
	vertexCursor->v.ob[2] = (s16)(s32)(position->unk4 + offsetZ1);
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = 0;
	vertexCursor->v.tc[1] = 0;
	vertexCursor->v.cn[0] = position->unk6;
	vertexCursor->v.cn[1] = position->unk7;
	vertexCursor->v.cn[2] = position->unk8;
	vertexCursor->v.cn[3] = 0xFF;

	vertexCursor++;
	vertexCursor->v.ob[0] = (s16)(s32)((position->unk0 + frame->offsetX2) + offsetX2);
	vertexCursor->v.ob[1] = (s16)(s32)((position->unk2 + frame->offsetY2) + height2);
	vertexCursor->v.ob[2] = (s16)(s32)(position->unk4 + offsetZ2);
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = 0x800;
	vertexCursor->v.tc[1] = 0;
	vertexCursor->v.cn[0] = position->unk6;
	vertexCursor->v.cn[1] = position->unk7;
	vertexCursor->v.cn[2] = position->unk8;
	vertexCursor->v.cn[3] = 0xFF;

	vertexCursor++;
	vertexCursor->v.ob[0] = (s16)(s32)(position->unk0 - offsetX1);
	vertexCursor->v.ob[1] = (s16)(s32)(position->unk2 - height1);
	vertexCursor->v.ob[2] = (s16)(s32)(position->unk4 - offsetZ1);
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = 0x800;
	vertexCursor->v.tc[1] = 0x800;
	vertexCursor->v.cn[0] = position->unk9;
	vertexCursor->v.cn[1] = position->unkA;
	vertexCursor->v.cn[2] = position->unkB;
	vertexCursor->v.cn[3] = 0xFF;

	vertexCursor++;
	vertexCursor->v.ob[0] = (s16)(s32)(position->unk0 - offsetX2);
	vertexCursor->v.ob[1] = (s16)(s32)(position->unk2 - height2);
	vertexCursor->v.ob[2] = (s16)(s32)(position->unk4 - offsetZ2);
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = 0;
	vertexCursor->v.tc[1] = 0x800;
	vertexCursor->v.cn[0] = position->unk9;
	vertexCursor->v.cn[1] = position->unkA;
	vertexCursor->v.cn[2] = position->unkB;
	vertexCursor->v.cn[3] = 0xFF;

	vertexCursor++;
	gSPVertex(displayListCursor++, K0_TO_PHYS(&vertexCursor[-4]), 4, 0);
	gSP2Triangles(displayListCursor++, 0, 1, 3, 0, 3, 1, 2, 0);

	effect = D_800FB7B0[frameIndex].unk4;

	gDPLoadTextureBlock_4b(displayListCursor++, K0_TO_PHYS(D_100DE00), G_IM_FMT_I, 16, 16, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
	gDPPipeSync(displayListCursor++);

	while ((effect != -5) && (effect != -6)) {
		particle = &D_800FB7B0[effect];
		offsetX1 = (f32)(u32)particle->unk12;
		offsetX1 *= D_800FB6A8[0];
		height1 = (f32)(u32)particle->unk13;
		offsetZ1 = (f32)(u32)particle->unk12;
		offsetZ1 *= D_800FB6A8[2];
		offsetX2 = (f32)(u32)particle->unk14;
		offsetX2 *= D_800FB6A8[3];
		height2 = (f32)(u32)particle->unk15;
		offsetZ2 = (f32)(u32)particle->unk14;
		offsetZ2 *= D_800FB6A8[5];

		vertexCursor->v.ob[0] = particle->unk8;
		vertexCursor->v.ob[1] = particle->unkA;
		vertexCursor->v.ob[2] = particle->unkC;
		vertexCursor->v.flag = 0;
		vertexCursor->v.tc[0] = 0x400;
		vertexCursor->v.tc[1] = 0;
		vertexCursor->v.cn[0] = particle->unkE;
		vertexCursor->v.cn[1] = particle->unkF;
		vertexCursor->v.cn[2] = particle->unk10;
		vertexCursor->v.cn[3] = particle->unk11;

		vertexCursor++;
		vertexCursor->v.ob[0] = particle->unk8;
		vertexCursor->v.ob[1] = particle->unk2 + particle->unkA;
		vertexCursor->v.ob[2] = particle->unkC;
		vertexCursor->v.flag = 0;
		vertexCursor->v.tc[0] = 0;
		vertexCursor->v.tc[1] = 0x400;
		vertexCursor->v.cn[0] = particle->unkE;
		vertexCursor->v.cn[1] = particle->unkF;
		vertexCursor->v.cn[2] = particle->unk10;
		vertexCursor->v.cn[3] = particle->unk11;

		vertexCursor++;
		vertexCursor->v.ob[0] = (s16)(s32)((f32)particle->unk8 + offsetX1);
		vertexCursor->v.ob[1] = (s16)(s32)((f32)particle->unkA + height1);
		vertexCursor->v.ob[2] = (s16)(s32)((f32)particle->unkC + offsetZ1);
		vertexCursor->v.flag = 0;
		vertexCursor->v.tc[0] = 0;
		vertexCursor->v.tc[1] = 0;
		vertexCursor->v.cn[0] = particle->unkE;
		vertexCursor->v.cn[1] = particle->unkF;
		vertexCursor->v.cn[2] = particle->unk10;
		vertexCursor->v.cn[3] = particle->unk11;

		vertexCursor++;
		vertexCursor->v.ob[0] = (s16)(s32)((f32)particle->unk8 + offsetX2);
		vertexCursor->v.ob[1] = (s16)(s32)((f32)particle->unkA + height2);
		vertexCursor->v.ob[2] = (s16)(s32)((f32)particle->unkC + offsetZ2);
		vertexCursor->v.flag = 0;
		vertexCursor->v.tc[0] = 0x400;
		vertexCursor->v.tc[1] = 0x400;
		vertexCursor->v.cn[0] = particle->unkE;
		vertexCursor->v.cn[1] = particle->unkF;
		vertexCursor->v.cn[2] = particle->unk10;
		vertexCursor->v.cn[3] = particle->unk11;

		vertexCursor++;
		gSPVertex(displayListCursor++, K0_TO_PHYS(&vertexCursor[-4]), 4, 0);
		gSP2Triangles(displayListCursor++, 0, 2, 3, 0, 3, 1, 2, 0);

		effect = particle->unk4;
	}
}

// AI - Render slot type 1 effects: textured billboard quads
void func_80087A40_16FB00(u8 arg0) {
	s16 var_s1;

	var_s1 = D_800FB6F8[arg0].unk6;

	gDPPipeSync(displayListCursor++);
	gDPSetCombineLERP(displayListCursor++, 0, 0, 0, SHADE, TEXEL0, 0, SHADE, 0, 0, 0, 0, SHADE, TEXEL0, 0, SHADE, 0);
	gDPPipeSync(displayListCursor++);
	gDPLoadTextureBlock_4b(displayListCursor++, K0_TO_PHYS(D_100E080), G_IM_FMT_I, 32, 32, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);

	D_800FB6E5 = 0x20;
	D_800FB6E6 = 0x20;

	while ((var_s1 != -5) && (var_s1 != -6)) {
		D_800FB6D0.x = (f32)D_800FB7B0[var_s1].unk8;
		D_800FB6D0.y = (f32)D_800FB7B0[var_s1].unkA;
		D_800FB6D0.z = (f32)D_800FB7B0[var_s1].unkC;
		D_800FB6DC = &D_800FB7B0[var_s1].unkE;
		D_800FB6E0 = (f32)D_800FB7B0[var_s1].unk2;
		D_800FB6E4 = D_800FB7B0[var_s1].unk11;
		func_8008A1D8_172298();
		var_s1 = D_800FB7B0[var_s1].unk4;
	}
}

void func_80087CB8_16FD78(u8 arg0) {
	EffectSlot *entry;
	Unk84EECEffectPositionView *root;
	s16 next;
	Vec3f position;

	entry = &D_800FB6F8[arg0];
	next = D_800FB7B0[entry->unk6].unk4;
	root = (Unk84EECEffectPositionView *)&D_800FB7B0[entry->unk6].unk8;

	gDPPipeSync(displayListCursor++);
	gDPSetCombineMode(displayListCursor++, G_CC_SHADE, G_CC_SHADE);
	gDPPipeSync(displayListCursor++);

	if ((next != -5) && (next != -6)) {
		do {
			position.x = D_800FB7B0[next].unk8;
			position.y = D_800FB7B0[next].unkA;
			position.z = D_800FB7B0[next].unkC;
			func_80089148_171208(&position.x, &root->unk6.bytes.high, D_800FB7B0[entry->unk6].unk2, D_800FB7B0[next].unk11);
			next = D_800FB7B0[next].unk4;
		} while ((next != -5) && (next != -6));
	}
}

void func_80087E3C_16FEFC(void) {
	Vec3f dir;
	s16 effect;
	Unk84EECEffectPositionView *pos;

	D_800FB6E5 = 0x10;
	D_800FB6E6 = 0x10;
	effect = D_800FB6F8[14].unk6;

	gDPPipeSync(displayListCursor++);
	gDPSetCombineLERP(displayListCursor++, 0, 0, 0, SHADE, TEXEL0, 0, SHADE, 0, 0, 0, 0, SHADE, TEXEL0, 0, SHADE, 0);

	if ((effect != -5) && (effect != -6)) {
		do {
			pos = (Unk84EECEffectPositionView *)&D_800FB7B0[effect].unk8;

			gDPPipeSync(displayListCursor++);
			gDPLoadTextureBlock_4b(displayListCursor++, K0_TO_PHYS(D_100E880 + (pos->unkA << 7)), G_IM_FMT_I, 16, 16, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
			gDPPipeSync(displayListCursor++);

			dir.x = (D_8008DDF4_175EB4 * 4.0f) - pos->unk0;
			dir.y = (D_8008DDF8_175EB8 * 4.0f) - pos->unk2;
			dir.z = (D_8008DDFC_175EBC * 4.0f) - pos->unk4;
			ieNormVecF3(&dir, &dir);

			D_800FB6D0.x = pos->unk0 + (dir.x * (f32)(u32)pos->unk9);
			D_800FB6D0.y = pos->unk2 + (dir.y * (f32)(u32)pos->unk9);
			D_800FB6D0.z = pos->unk4 + (dir.z * (f32)(u32)pos->unk9);
			D_800FB6E4 = 0xFF;
			D_800FB6E0 = D_800FB7B0[effect].unk2;
			D_800FB6DC = (s8 *)&pos->unk6.bytes.high;
			func_8008A1D8_172298();

			effect = D_800FB7B0[effect].unk4;
		} while ((effect != -5) && (effect != -6));
	}
}

void func_800881C0_170280(void)
{
	Unk89834Pos *previous;
	s16 textureSide;
	s16 effect;
	Vec3f towardCamera;
	Unk89834Pos *particle;
	effect = D_800FB6F8[13].unk6;
	gDPPipeSync(displayListCursor++);
	gDPSetCombineLERP(displayListCursor++, 0, 0, 0, SHADE, TEXEL0, 0, SHADE, 0, 0, 0, 0, SHADE, TEXEL0, 0, SHADE, 0);
	D_800FB6E5 = 0x20;
	D_800FB6E6 = 0x20;
	textureSide = 0;
	if ((effect != -5) && (effect != -6))
	{
		previous = previous;
		do
		{
			gDPPipeSync(displayListCursor++);
			if (textureSide == 0)
			{
				gDPLoadTextureBlock_4b(displayListCursor++, K0_TO_PHYS(D_100DA00), G_IM_FMT_I, 32, 32, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
				textureSide = 1;
				D_800FB6E4 = previous->unk9 - 0x28;
			}
			else
			{
				gDPLoadTextureBlock_4b(displayListCursor++, K0_TO_PHYS(D_100DC00), G_IM_FMT_I, 32, 32, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
				textureSide = 0;
				D_800FB6E4 = previous->unk9 + previous->unkA;
			}
			gDPPipeSync(displayListCursor++);
			particle = (Unk89834Pos *)&D_800FB7B0[effect].unk8;
			previous = particle;
			towardCamera.x = (D_800E7410.x * 4.0f) - D_800FB7B0[effect].unk8;
			towardCamera.y = (D_800E7410.y * 4.0f) - D_800FB7B0[effect].unkA;
			towardCamera.z = (D_800E7410.z * 4.0f) - D_800FB7B0[effect].unkC;
			ieNormVecF3(&towardCamera, &towardCamera);
			D_800FB6D0.x = particle->unk0 + (towardCamera.x * ((f32)(u32)particle->unkD));
			D_800FB6D0.y = particle->unk2 + (towardCamera.y * ((f32)(u32)particle->unkD));
			D_800FB6D0.z = particle->unk4 + (towardCamera.z * ((f32)(u32)particle->unkD));
			D_800FB6DC = &particle->unk6;
			D_800FB6E0 = D_800FB7B0[effect].unk2;
			D_800FB6E4 = particle->unk9 + particle->unkA;
			func_8008A1D8_172298();
			effect = D_800FB7B0[effect].unk4;
		} while ((effect != -5) && (effect != -6));
		if (effect == -6)
		{
			previous = previous;
		}
	}
}

// Render slot type 5 fire particles.
void func_80088654_170714(void) {
	s16 effect;
	Unk84EECEffect *entry;
	f32 height1;
	f32 height2;
	f32 offsetX1;
	f32 offsetZ1;
	f32 offsetX2;
	f32 offsetZ2;

	effect = D_800FB6F8[12].unk6;
	gDPPipeSync(displayListCursor++);
	gDPSetCombineLERP(displayListCursor++, 0, 0, 0, SHADE, TEXEL0, 0, SHADE, 0, 0, 0, 0, SHADE, TEXEL0, 0, SHADE, 0);
	gDPLoadTextureBlock_4b(displayListCursor++, K0_TO_PHYS(&D_100DE00), G_IM_FMT_I, 32, 32, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
	gDPPipeSync(displayListCursor++);

	if ((effect != -5) && (effect != -6)) {
		do {
			entry = &D_800FB7B0[effect];
			offsetX1 = (f32)(u32)entry->unk11;
			offsetX1 *= D_800FB6A8[0];
			height1 = (f32)(u32)entry->unk12;
			offsetZ1 = (f32)(u32)entry->unk11;
			offsetZ1 *= D_800FB6A8[2];
			offsetX2 = (f32)(u32)entry->unk13;
			offsetX2 *= D_800FB6A8[3];
			height2 = (f32)(u32)entry->unk14;
			offsetZ2 = (f32)(u32)entry->unk13;
			offsetZ2 *= D_800FB6A8[5];

			vertexCursor->v.ob[0] = entry->unk8;
			vertexCursor->v.ob[1] = entry->unkA;
			vertexCursor->v.ob[2] = entry->unkC;
			vertexCursor->v.flag = 0;
			vertexCursor->v.tc[0] = 0x800;
			vertexCursor->v.tc[1] = 0x0;
			vertexCursor->v.cn[0] = 0xFF;
			vertexCursor->v.cn[1] = 0xE6;
			vertexCursor->v.cn[2] = 0x96;
			vertexCursor->v.cn[3] = 0x64;
			vertexCursor++;

			vertexCursor->v.ob[0] = entry->unk8;
			vertexCursor->v.ob[1] = entry->unk2 + entry->unkA;
			vertexCursor->v.ob[2] = entry->unkC;
			vertexCursor->v.flag = 0;
			vertexCursor->v.tc[0] = 0x0;
			vertexCursor->v.tc[1] = 0x800;
			vertexCursor->v.cn[0] = 0xFF;
			vertexCursor->v.cn[1] = 0xDC;
			vertexCursor->v.cn[2] = 0x78;
			vertexCursor->v.cn[3] = 0xB4;
			vertexCursor++;

			vertexCursor->v.ob[0] = entry->unk8 + offsetX1;
			vertexCursor->v.ob[1] = entry->unkA + height1;
			vertexCursor->v.ob[2] = entry->unkC + offsetZ1;
			vertexCursor->v.flag = 0;
			vertexCursor->v.tc[0] = 0x0;
			vertexCursor->v.tc[1] = 0x0;
			vertexCursor->v.cn[0] = 0xFF;
			vertexCursor->v.cn[1] = 0xDC;
			vertexCursor->v.cn[2] = 0x78;
			vertexCursor->v.cn[3] = 0xB4;
			vertexCursor++;

			vertexCursor->v.ob[0] = entry->unk8 + offsetX2;
			vertexCursor->v.ob[1] = entry->unkA + height2;
			vertexCursor->v.ob[2] = entry->unkC + offsetZ2;
			vertexCursor->v.flag = 0;
			vertexCursor->v.tc[0] = 0x800;
			vertexCursor->v.tc[1] = 0x800;
			vertexCursor->v.cn[0] = 0xFF;
			vertexCursor->v.cn[1] = 0xC8;
			vertexCursor->v.cn[2] = 0x64;
			vertexCursor->v.cn[3] = 0xB4;
			vertexCursor++;

			gSPVertex(displayListCursor++, K0_TO_PHYS(vertexCursor - 4), 4, 0);
			gSP2Triangles(displayListCursor++, 0, 2, 3, 0, 3, 1, 2, 0);
			effect = entry->unk4;
		} while ((effect != -5) && (effect != -6));
	}
}

// AI - Render slot type 6 effects: shrinking sprites
// US func_80088B9C_170C5C (src: GUESS, high)
void DrawInsideWaterSplashEffects(void) {
	s16 effect;

	D_800FB6E5 = 0x20;
	D_800FB6E6 = 0x20;
	effect = D_800FB6F8[11].unk6;

	gDPPipeSync(displayListCursor++);
	gDPSetCombineLERP(displayListCursor++, 0, 0, 0, SHADE, TEXEL0, 0, SHADE, 0, 0, 0, 0, SHADE, TEXEL0, 0, SHADE, 0);
	gDPLoadTextureBlock_4b(displayListCursor++, K0_TO_PHYS(D_100E080), G_IM_FMT_I, 32, 32, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);

	if ((effect != -6) && (effect != -5)) {
		do {
			gDPPipeSync(displayListCursor++);
			D_800FB6D0.x = (f32)D_800FB7B0[effect].unk8;
			D_800FB6D0.y = (f32)D_800FB7B0[effect].unkA;
			D_800FB6D0.z = (f32)D_800FB7B0[effect].unkC;
			D_800FB6DC = &D_800FB7B0[effect].unkE;
			D_800FB6E0 = (f32)D_800FB7B0[effect].unk2;
			D_800FB6E4 = D_800FB7B0[effect].unk12;
			func_80089E54_171F14();
			effect = D_800FB7B0[effect].unk4;
		} while ((effect != -6) && (effect != -5));
	}
}

// AI - Render slot type 6 effects with prim/env colors (glow effects)
void func_80088DFC_170EBC(u8 arg0) {
	s16 effect;
	s16 rootIndex;
	s16 childIndex;
	Unk84EECEffectPositionView *base;
	Unk84EECEffect *baseStart;
	Unk84EECEffect *entry;
	Unk84EECEffect *initialEntry;

	rootIndex = D_800FB6F8[arg0].unk6;
	baseStart = &D_800FB7B0[rootIndex];
	childIndex = baseStart->unk4;
	initialEntry = &D_800FB7B0[childIndex];
	effect = initialEntry->unk4;

	D_800FB6E5 = 0x10;
	D_800FB6E6 = 0x10;

	if (((Unk84EECEffectBytes *)initialEntry)->unkE.word > 0) {
		return;
	}

	gDPPipeSync(displayListCursor++);
	gDPSetCombineLERP(displayListCursor++, PRIMITIVE, ENVIRONMENT, TEXEL0, ENVIRONMENT, PRIMITIVE, 0, TEXEL0, 0, PRIMITIVE, ENVIRONMENT, TEXEL0, ENVIRONMENT, PRIMITIVE, 0, TEXEL0, 0);
	gDPLoadTextureBlock(displayListCursor++, K0_TO_PHYS(D_100D700), G_IM_FMT_IA, G_IM_SIZ_8b, 16, 16, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
	gDPPipeSync(displayListCursor++);

	if ((effect != -6) && (effect != -5)) {
		base = (Unk84EECEffectPositionView *)&baseStart->unk8;
		do {
			entry = &D_800FB7B0[effect];
			gDPSetPrimColor(displayListCursor++, 0, 0, base->unk6.bytes.high, base->unk6.bytes.low, base->unk8, entry->unk11);
			gDPSetEnvColor(displayListCursor++, base->unk9, base->unkA, base->unkB, entry->unk11);
			gDPPipeSync(displayListCursor++);

			D_800FB6D0.x = D_800FB7B0[effect].unk8;
			D_800FB6D0.y = D_800FB7B0[effect].unkA;
			D_800FB6D0.z = D_800FB7B0[effect].unkC;
			D_800FB6DC = (s8 *)&base->unk6.bytes.high;
			D_800FB6E0 = entry->unk2;
			D_800FB6E4 = entry->unk11;
			func_8008A1D8_172298();
			effect = D_800FB7B0[effect].unk4;
		} while ((effect != -6) && (effect != -5));
	}
}

// AI - Render a single textured triangle
void func_80089148_171208(f32 *arg0, u8 *arg1, u16 arg2, u8 arg3) {
	f32 sp4;
	f32 temp_f0;
	f32 temp_f12;
	f32 temp_f14;
	f32 temp_f16;
	f32 temp_f18;

	temp_f0 = (f32)arg2;
	temp_f0 *= D_800FB6A8[0];
	temp_f12 = (f32)arg2;
	temp_f12 *= D_800FB6A8[1];
	temp_f14 = (f32)arg2;
	temp_f14 *= D_800FB6A8[2];
	temp_f16 = (f32)arg2;
	temp_f16 *= D_800FB6A8[3];
	temp_f18 = (f32)arg2;
	temp_f18 *= D_800FB6A8[4];
	sp4 = (f32)arg2;
	sp4 *= D_800FB6A8[5];

	vertexCursor->v.ob[0] = (s16)(s32)(arg0[0] + temp_f0);
	vertexCursor->v.ob[1] = (s16)(s32)(arg0[1] + temp_f12);
	vertexCursor->v.ob[2] = (s16)(s32)(arg0[2] + temp_f14);
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = 0;
	vertexCursor->v.tc[1] = 0;
	vertexCursor->v.cn[0] = arg1[0];
	vertexCursor->v.cn[1] = arg1[1];
	vertexCursor->v.cn[2] = arg1[2];
	vertexCursor->v.cn[3] = arg3;

	vertexCursor++;
	vertexCursor->v.ob[0] = (s16)(s32)(arg0[0] + temp_f16);
	vertexCursor->v.ob[1] = (s16)(s32)(arg0[1] + temp_f18);
	vertexCursor->v.ob[2] = (s16)(s32)(arg0[2] + sp4);
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = 0;
	vertexCursor->v.tc[1] = 0;
	vertexCursor->v.cn[0] = arg1[0];
	vertexCursor->v.cn[1] = arg1[1];
	vertexCursor->v.cn[2] = arg1[2];
	vertexCursor->v.cn[3] = arg3;

	vertexCursor++;
	vertexCursor->v.ob[0] = (s16)(s32)(arg0[0] - temp_f0);
	vertexCursor->v.ob[1] = (s16)(s32)(arg0[1] - temp_f12);
	vertexCursor->v.ob[2] = (s16)(s32)(arg0[2] - temp_f14);
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = 0;
	vertexCursor->v.tc[1] = 0;
	vertexCursor->v.cn[0] = arg1[0];
	vertexCursor->v.cn[1] = arg1[1];
	vertexCursor->v.cn[2] = arg1[2];
	vertexCursor->v.cn[3] = arg3;

	vertexCursor++;
	gSPVertex(displayListCursor++, K0_TO_PHYS(vertexCursor - 3), 3, 0);
	gSP1Triangle(displayListCursor++, 0, 1, 2, 0);
}

// AI - Spawn a child particle effect for rendering
void func_80089408_1714C8(u8 arg0) {
	s16 srcIndex;
	EffectParticlePayload *srcPos;
	s16 dstIndex;
	Unk84EECEffectPositionView *dstPos;
	s32 temp;

	srcIndex = D_800FB6F8[arg0].unk6;
	dstIndex = AllocateInsideEffectUnit(arg0);
	if (dstIndex != -3) {
		srcPos = (EffectParticlePayload *)(s32)&D_800FB7B0[srcIndex].unk8;
		temp = srcPos->unkA;

		if (temp == 1) {
			dstPos = (Unk84EECEffectPositionView *)(s32)&D_800FB7B0[dstIndex].unk8;
			D_800FB7B0[dstIndex].unk2 = (func_800038E0_44E0() % 0x23) + 0x23;
			dstPos->unk9 = 0x82;
			dstPos->unk6.bytes.high = 0xAA;
			dstPos->unk6.bytes.low = 0xAA;
			dstPos->unk8 = 0xAA;
		} else if (temp == 0) {
			dstPos = (Unk84EECEffectPositionView *)(s32)&D_800FB7B0[dstIndex].unk8;
			D_800FB7B0[dstIndex].unk2 = (func_800038E0_44E0() % 0xA) + 0xA;
			dstPos->unk9 = 0xFF;
			dstPos->unk6.bytes.high = 0xFF;
			dstPos->unk6.bytes.low = 0xFF;
			dstPos->unk8 = 0xFF;
		} else {
			dstPos = (Unk84EECEffectPositionView *)(s32)&D_800FB7B0[dstIndex].unk8;
			D_800FB7B0[dstIndex].unk2 = (func_800038E0_44E0() % 0xA) + 0xA;
			dstPos->unk9 = 0xFF;
			dstPos->unk6.bytes.high = 0x32;
			dstPos->unk6.bytes.low = 0xFF;
			dstPos->unk8 = 0x82;
		}

		dstPos->unk0 = srcPos->unk0;
		dstPos->unk2 = srcPos->unk2;
		dstPos->unk4 = srcPos->unk4;
		dstPos->unkA = (func_800038E0_44E0() % 6) + srcPos->unk6 - 3;
		dstPos->unkB = (func_800038E0_44E0() % 6) + srcPos->unk7 - 3;
		dstPos->unkC = (func_800038E0_44E0() % 6) + srcPos->unk8 - 3;
		dstPos->unkD = 0;
	}
}

// Create a large candle(?) flame effect
// US func_80089648_171708 (src: GUESS, high)
u8 CreateInsideJetStreamEffect(s16 arg0, s16 arg1, s16 arg2, s8 arg3, s8 arg4, s8 arg5, u8 arg6)
{
	f32 dummy1;
	f32 dummy2;
	u8 slot = AllocateInsideEffect(8);
	s32 effect;
	if (slot != 0xFB)
	{
		effect = AllocateInsideEffectUnit(slot);
		if (effect == (-3))
		{
			osSyncPrintf("EFFECTS WARNING: Failed to create a jet stream - could not allocate any units\n", (unsigned long)slot);
			FreeInsideEffect(slot);
			return 0xFB;
		}
		D_800FB7B0[effect].unk8 = arg0 * 4;
		D_800FB7B0[effect].unkA = arg1 * 4;
		D_800FB7B0[effect].unkC = arg2 * 4;
		D_800FB7B0[effect].unkE = arg3;
		D_800FB7B0[effect].unkF = arg4;
		D_800FB7B0[effect].unk10 = arg5;
		D_800FB7B0[effect].unk11 = 1;
		D_800FB7B0[effect].unk12 = arg6;
	}
	return slot;
}

// AI - Update an effect's position data
// US func_8008972C_1717EC (src: GUESS, high)
void UpdateInsideJetStreamEffect(s16 arg0, s16 arg1, s16 arg2, u8 arg3) {
	s16 temp_v0;
	s8 *temp_v1;

	temp_v0 = D_800FB6F8[arg3].unk6;
	temp_v1 = (s8 *)&D_800FB7B0[temp_v0];
	*(s16 *)(temp_v1 + 0x8) = arg0 * 4;
	*(s16 *)(temp_v1 + 0xA) = arg1 * 4;
	*(s16 *)(temp_v1 + 0xC) = arg2 * 4;
}

// AI - Handle cleanup for slot type 8 effects
// US func_80089794_171854 (src: GUESS, high)
void StopInsideJetStreamEffect(u8 arg0) {
	if ((arg0 < 0xF) && (D_800FB6F8[arg0].type == 8)) {
		if ((s32)D_800FB6F8[arg0].numUints < 2) {
			FreeAllInsideEffectUnits(arg0);
			FreeInsideEffect(arg0);
			return;
		}
		D_800FB7B0[D_800FB6F8[arg0].unk6].unk11 = 0;
	}
}

// AI - Update slot type 8 effects: gravity, bounce, and lifecycle
void func_80089834_1718F4(u8 arg0) {
	typedef struct {
		s16 unk0;
		s16 unk2;
		s16 unk4;
		u8 unk6;
		u8 unk7;
		u8 unk8;
		u8 unk9;
		s8 unkA;
		s8 unkB;
		s8 unkC;
		u8 unkD;
	} Unk89834Pos;
	s32 pad4C;
	s32 pad48;
	s32 pad44;
	EffectParticlePayload *sp40;
	s16 var_s0;
	Unk89834Pos *temp_s0;
	EffectSlot *temp_s3;

	temp_s3 = &D_800FB6F8[arg0];
	var_s0 = temp_s3->unk6;
	sp40 = (EffectParticlePayload *)&D_800FB7B0[var_s0].unk8;
	for (var_s0 = D_800FB7B0[var_s0].unk4; (var_s0 != -5) && (var_s0 != -6);) {
			temp_s0 = (Unk89834Pos *)&D_800FB7B0[var_s0].unk8;
			if (D_800FB7B0[var_s0].unk11 < 0x34) {
				s16 temp_s2;
				if ((temp_s3->numUints < 3) && (D_800FB7B0[temp_s3->unk6].unk11 == 0)) {
					FreeAllInsideEffectUnits(arg0);
					FreeInsideEffect(arg0);
					return;
				}
				temp_s2 = D_800FB7B0[var_s0].unk4;
				FreeInsideEffectUnit(var_s0, arg0);
				var_s0 = temp_s2;
			} else {
				if (temp_s0->unkD == 0) {
					temp_s0->unk9 = (temp_s0->unk9 - (func_800038E0_44E0() % 6)) - 6;
					D_800FB7B0[var_s0].unk2 = (func_800038E0_44E0() % 3) + D_800FB7B0[var_s0].unk2 + 3;
				} else {
					temp_s0->unk9 = (temp_s0->unk9 - (func_800038E0_44E0() % 7)) - 7;
					D_800FB7B0[var_s0].unk2 = (func_800038E0_44E0() % 6) + D_800FB7B0[var_s0].unk2 + 6;
				}
				temp_s0->unk0 += temp_s0->unkA;
				temp_s0->unk2 += temp_s0->unkB;
				temp_s0->unk4 += temp_s0->unkC;
				if (sp40->unkA == 2) {
					temp_s0->unk6 -= 2;
					temp_s0->unk7 -= 3;
					temp_s0->unk8 -= 2;
				} else {
					temp_s0->unk6 -= 4;
					temp_s0->unk7 -= 4;
					temp_s0->unk8 -= 4;
				}
				if (temp_s0->unk2 < 0) {
					temp_s0->unk2 = 0;
					if (temp_s0->unkD == 0) {
						temp_s0->unkD = 1;
						temp_s0->unkA += (func_800038E0_44E0() % 20) - 0xA;
						temp_s0->unkC += (func_800038E0_44E0() % 20) - 0xA;
					}
				}
				var_s0 = D_800FB7B0[var_s0].unk4;
			}
	}

	if (D_800FB7B0[temp_s3->unk6].unk11 == 1) {
		func_80089408_1714C8(arg0);
	}
}

// AI - Render slot type 7 effects: smoke/cloud sprites
void func_80089BCC_171C8C(u8 arg0) {
	s16 var_s1;

	var_s1 = D_800FB6F8[arg0].unk6;
	var_s1 = D_800FB7B0[var_s1].unk4;

	gDPPipeSync(displayListCursor++);
	gDPSetCombineLERP(displayListCursor++, 0, 0, 0, SHADE, TEXEL0, 0, SHADE, 0, 0, 0, 0, SHADE, TEXEL0, 0, SHADE, 0);
	gDPPipeSync(displayListCursor++);
	gDPLoadTextureBlock_4b(displayListCursor++, K0_TO_PHYS(D_100E080), G_IM_FMT_I, 32, 32, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);

	D_800FB6E5 = 0x20;
	D_800FB6E6 = 0x20;

	while ((var_s1 != -5) && (var_s1 != -6)) {
		D_800FB6D0.x = (f32)D_800FB7B0[var_s1].unk8;
		D_800FB6D0.y = (f32)D_800FB7B0[var_s1].unkA;
		D_800FB6D0.z = (f32)D_800FB7B0[var_s1].unkC;
		D_800FB6DC = &D_800FB7B0[var_s1].unkE;
		D_800FB6E0 = (f32)D_800FB7B0[var_s1].unk2;
		D_800FB6E4 = D_800FB7B0[var_s1].unk11;
		func_8008A1D8_172298();
		var_s1 = D_800FB7B0[var_s1].unk4;
	}
}

// AI - Render an axis-aligned textured quad/billboard
void func_80089E54_171F14(void) {
	vertexCursor->v.ob[0] = (s16)(s32)(D_800FB6D0.x + D_800FB6E0);
	vertexCursor->v.ob[1] = (s16)(s32)D_800FB6D0.y;
	vertexCursor->v.ob[2] = (s16)(s32)(D_800FB6D0.z + D_800FB6E0);
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = 0;
	vertexCursor->v.tc[1] = 0;
	vertexCursor->v.cn[0] = ((u8 *)D_800FB6DC)[0];
	vertexCursor->v.cn[1] = ((u8 *)D_800FB6DC)[1];
	vertexCursor->v.cn[2] = ((u8 *)D_800FB6DC)[2];
	vertexCursor->v.cn[3] = D_800FB6E4;

	vertexCursor++;
	vertexCursor->v.ob[0] = (s16)(s32)(D_800FB6D0.x - D_800FB6E0);
	vertexCursor->v.ob[1] = (s16)(s32)D_800FB6D0.y;
	vertexCursor->v.ob[2] = (s16)(s32)(D_800FB6D0.z + D_800FB6E0);
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = (u8)D_800FB6E5 << 6;
	vertexCursor->v.tc[1] = 0;
	vertexCursor->v.cn[0] = ((u8 *)D_800FB6DC)[0];
	vertexCursor->v.cn[1] = ((u8 *)D_800FB6DC)[1];
	vertexCursor->v.cn[2] = ((u8 *)D_800FB6DC)[2];
	vertexCursor->v.cn[3] = D_800FB6E4;

	vertexCursor++;
	vertexCursor->v.ob[0] = (s16)(s32)(D_800FB6D0.x - D_800FB6E0);
	vertexCursor->v.ob[1] = (s16)(s32)D_800FB6D0.y;
	vertexCursor->v.ob[2] = (s16)(s32)(D_800FB6D0.z - D_800FB6E0);
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = (u8)D_800FB6E5 << 6;
	vertexCursor->v.tc[1] = (u8)D_800FB6E6 << 6;
	vertexCursor->v.cn[0] = ((u8 *)D_800FB6DC)[0];
	vertexCursor->v.cn[1] = ((u8 *)D_800FB6DC)[1];
	vertexCursor->v.cn[2] = ((u8 *)D_800FB6DC)[2];
	vertexCursor->v.cn[3] = D_800FB6E4;

	vertexCursor++;
	vertexCursor->v.ob[0] = (s16)(s32)(D_800FB6D0.x + D_800FB6E0);
	vertexCursor->v.ob[1] = (s16)(s32)D_800FB6D0.y;
	vertexCursor->v.ob[2] = (s16)(s32)(D_800FB6D0.z - D_800FB6E0);
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = 0;
	vertexCursor->v.tc[1] = (u8)D_800FB6E6 << 6;
	vertexCursor->v.cn[0] = ((u8 *)D_800FB6DC)[0];
	vertexCursor->v.cn[1] = ((u8 *)D_800FB6DC)[1];
	vertexCursor->v.cn[2] = ((u8 *)D_800FB6DC)[2];
	vertexCursor->v.cn[3] = D_800FB6E4;

	vertexCursor++;
	gSPVertex(displayListCursor++, K0_TO_PHYS(vertexCursor - 4), 4, 0);
	gSP2Triangles(displayListCursor++, 0, 1, 3, 0, 3, 1, 2, 0);
}

// AI - Render an oriented textured quad (camera-facing billboard with rotation)
void func_8008A1D8_172298(void) {
	f32 sp4;
	f32 temp_f0;
	f32 temp_f12;
	f32 temp_f14;
	f32 temp_f16;
	f32 temp_f18;

	temp_f0 = D_800FB6E0;
	temp_f0 *= D_800FB6A8[0];
	temp_f12 = D_800FB6E0;
	temp_f12 *= D_800FB6A8[1];
	temp_f14 = D_800FB6E0;
	temp_f14 *= D_800FB6A8[2];
	temp_f16 = D_800FB6E0;
	temp_f16 *= D_800FB6A8[3];
	temp_f18 = D_800FB6E0;
	temp_f18 *= D_800FB6A8[4];
	sp4 = D_800FB6E0;
	sp4 *= D_800FB6A8[5];

	vertexCursor->v.ob[0] = (s16)(s32)(D_800FB6D0.x + temp_f0);
	vertexCursor->v.ob[1] = (s16)(s32)(D_800FB6D0.y + temp_f12);
	vertexCursor->v.ob[2] = (s16)(s32)(D_800FB6D0.z + temp_f14);
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = 0;
	vertexCursor->v.tc[1] = 0;
	vertexCursor->v.cn[0] = ((u8 *)D_800FB6DC)[0];
	vertexCursor->v.cn[1] = ((u8 *)D_800FB6DC)[1];
	vertexCursor->v.cn[2] = ((u8 *)D_800FB6DC)[2];
	vertexCursor->v.cn[3] = D_800FB6E4;

	vertexCursor++;
	vertexCursor->v.ob[0] = (s16)(s32)(D_800FB6D0.x + temp_f16);
	vertexCursor->v.ob[1] = (s16)(s32)(D_800FB6D0.y + temp_f18);
	vertexCursor->v.ob[2] = (s16)(s32)(D_800FB6D0.z + sp4);
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = (u8)D_800FB6E5 << 6;
	vertexCursor->v.tc[1] = 0;
	vertexCursor->v.cn[0] = ((u8 *)D_800FB6DC)[0];
	vertexCursor->v.cn[1] = ((u8 *)D_800FB6DC)[1];
	vertexCursor->v.cn[2] = ((u8 *)D_800FB6DC)[2];
	vertexCursor->v.cn[3] = D_800FB6E4;

	vertexCursor++;
	vertexCursor->v.ob[0] = (s16)(s32)(D_800FB6D0.x - temp_f0);
	vertexCursor->v.ob[1] = (s16)(s32)(D_800FB6D0.y - temp_f12);
	vertexCursor->v.ob[2] = (s16)(s32)(D_800FB6D0.z - temp_f14);
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = (u8)D_800FB6E5 << 6;
	vertexCursor->v.tc[1] = (u8)D_800FB6E6 << 6;
	vertexCursor->v.cn[0] = ((u8 *)D_800FB6DC)[0];
	vertexCursor->v.cn[1] = ((u8 *)D_800FB6DC)[1];
	vertexCursor->v.cn[2] = ((u8 *)D_800FB6DC)[2];
	vertexCursor->v.cn[3] = D_800FB6E4;

	vertexCursor++;
	vertexCursor->v.ob[0] = (s16)(s32)(D_800FB6D0.x - temp_f16);
	vertexCursor->v.ob[1] = (s16)(s32)(D_800FB6D0.y - temp_f18);
	vertexCursor->v.ob[2] = (s16)(s32)(D_800FB6D0.z - sp4);
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = 0;
	vertexCursor->v.tc[1] = (u8)D_800FB6E6 << 6;
	vertexCursor->v.cn[0] = ((u8 *)D_800FB6DC)[0];
	vertexCursor->v.cn[1] = ((u8 *)D_800FB6DC)[1];
	vertexCursor->v.cn[2] = ((u8 *)D_800FB6DC)[2];
	vertexCursor->v.cn[3] = D_800FB6E4;

	vertexCursor++;
	gSPVertex(displayListCursor++, K0_TO_PHYS(vertexCursor - 4), 4, 0);
	gSP2Triangles(displayListCursor++, 0, 1, 3, 0, 3, 1, 2, 0);
}

// AI - Initialize/clear the UnkFC8E8Entry sprite table
// US func_8008A59C_17265C (src: GUESS, high)
void ClearInsideGenericFlatEffects(void) {
	u8 i;

	for (i = 0; i < 0x14; i++) {
		D_800FC8E8[i].unkA = 0;
	}
	D_800FCA78 = 0;
	D_800FCA79 = 0;
}

// AI - Update UnkFC8E8Entry animated sprite entries (advance animation frames)
// US func_8008A5E4_1726A4 (src: GUESS, high)
void UpdateInsideGenericFlatEffects(void) {
	u8 activeCount;
	u8 i;
	UnkFC8E8Entry *entry;

	activeCount = D_800FCA78;
	i = 0;
	if ((s32)activeCount > 0) {
		do {
			entry = &D_800FC8E8[i];
			if (entry->unkA != 0) {
				if (entry->unkF == 0) {
					if (entry->unk12 < entry->unkD) {
						entry->unkD = (u8)(entry->unkD - entry->unk12);
						entry->unkE++;
						if (entry->unkE >= D_800A2690_18A750[entry->unkC].phaseCount) {
							entry->unkE = 0;
						}
						entry->unkA += entry->unk10;
						if (!entry->unk12){}
						entry->unk2 += entry->unk11;
					} else {
						FreeInsideGenericFlatEffect(i);
					}
				} else {
					entry->unkF--;
				}

				activeCount--;
			}
			i++;
		} while ((s32)activeCount > 0);
	}
}

// AI - Render animated sprite entries from UnkFC8E8Entry table
// US func_8008A704_1727C4 (src: GUESS, high)
void DrawInsideGenericFlatEffects(void) {
	u8 count;
	s32 i;

	count = D_800FCA78;
	i = 0;
	if ((s32)count > 0) {
		do {
			UnkFC8E8Entry *entry;
			u8 type;
			EffectParticleConfig *cfg;
			s32 texOffset;

			entry = &D_800FC8E8[i];
			if (entry->unkA != 0) {
				if (entry->unkF == 0) {
					type = entry->unkC;
					if ((type != 0xFF) || (entry->unkE != 0xFF)) {
						gDPPipeSync(displayListCursor++);
						cfg = &D_800A2690_18A750[type];
						if (cfg->format == 0) {
							texOffset = ((cfg->dimensions.size.height * entry->unkE) * cfg->dimensions.size.width) / 2; gDPSetCombineLERP(displayListCursor++, 0, 0, 0, SHADE, TEXEL0, 0, SHADE, 0, 0, 0, 0, SHADE, TEXEL0, 0, SHADE, 0); gDPLoadTextureBlock_4b(displayListCursor++, K0_TO_PHYS(D_800A269C_18A75C[type] + texOffset), G_IM_FMT_I, cfg->dimensions.values[0], cfg->dimensions.values[1], 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
						} else if (cfg->format == 1) {
							texOffset = (cfg->dimensions.size.height * entry->unkE) * cfg->dimensions.size.width; gDPSetCombineLERP(displayListCursor++, SHADE, 0, TEXEL0, 0, SHADE, 0, TEXEL0, 0, SHADE, 0, TEXEL0, 0, SHADE, 0, TEXEL0, 0); gDPLoadTextureBlock(displayListCursor++, K0_TO_PHYS(D_800A269C_18A75C[type] + texOffset), G_IM_FMT_IA, G_IM_SIZ_8b, cfg->dimensions.values[0], cfg->dimensions.values[1], 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
						}
						D_800FB6E5 = cfg->dimensions.values[0];
						D_800FB6E6 = cfg->dimensions.values[1];
						gDPPipeSync(displayListCursor++);
					}

					cfg = &D_800A2690_18A750[type]; D_800FB6D0.x = D_800FC8E8[i].unk0; D_800FB6D0.y = D_800FC8E8[i].unk2; D_800FB6D0.z = D_800FC8E8[i].unk4; D_800FB6DC = &entry->unk6; D_800FB6E0 = D_800FC8E8[i].unkA; D_800FB6E4 = entry->unkD; switch (cfg->drawMode) {
					case 0:
						func_8008A1D8_172298();
						break;
					case 2:
						func_80089E54_171F14();
						break;
					default:
						osSyncPrintf("Call to draw generic flat effect with unknown render type.\n");
						break;
					}
				}
				count--;
			}
			i = (i + 1) & 0xFF;
		} while ((s32)count > 0);
	}
}

// AI - Allocate a new animated sprite slot in UnkFC8E8Entry table
// US func_8008AD40_172E00 (src: GUESS, high)
s32 AllocateInsideGenericFlatEffect(s16 arg0, s16 arg1, s16 arg2, u8 arg3, u16 arg4) {
	u8 slot;
	u8 i;

	if (D_800FCA78 >= 0x14) {
		return 0xFF;
	}

	D_800FC8E8[D_800FCA79].unk0 = arg0 * 4;
	D_800FC8E8[D_800FCA79].unk2 = arg1 * 4;
	D_800FC8E8[D_800FCA79].unk4 = arg2 * 4;
	D_800FC8E8[D_800FCA79].unkC = arg3;
	D_800FC8E8[D_800FCA79].unkF = 0;
	D_800FC8E8[D_800FCA79].unkA = arg4;
	D_800FC8E8[D_800FCA79].unk10 = D_800A2690_18A750[arg3].sizeStep;
	D_800FC8E8[D_800FCA79].unk11 = D_800A2690_18A750[arg3].heightStep;
	D_800FC8E8[D_800FCA79].unk12 = D_800A2690_18A750[arg3].fadeStep;
	arg4 = func_800038E0_44E0_U16();
	D_800FC8E8[D_800FCA79].unkE = arg4 % D_800A2690_18A750[arg3].phaseCount;

	slot = D_800FCA79;
	D_800FC8E8[D_800FCA79].unkD = D_800A2698_18A758[arg3].alpha;
	D_800FC8E8[D_800FCA79].unk6 = D_800A2698_18A758[arg3].r;
	D_800FC8E8[D_800FCA79].unk7 = D_800A2698_18A758[arg3].g;
	D_800FC8E8[D_800FCA79].unk8 = D_800A2698_18A758[arg3].b;

	for (i = slot; i < 0x14; i++) {
		if (D_800FC8E8[i].unkA == 0) {
			D_800FCA79 = i;
			i = 0x14;
		}
	}
	D_800FCA78++;
	return slot;
}

// AI - Set sprite entry color values
// US func_8008AF08_172FC8 (src: GUESS, high)
void SetInsideGenericFlatEffectColor(u8 arg0, u8 arg1, u8 arg2, u8 arg3) {
	if (arg0 != 0xFF) {
		D_800FC8E8[arg0].unk6 = arg1;
		D_800FC8E8[arg0].unk7 = arg2;
		D_800FC8E8[arg0].unk8 = arg3;
	}
}

// AI - Set sprite entry unkF field
// US func_8008AF5C_17301C (src: GUESS, high)
void SetInsideGenericFlatEffectAlpha(u8 arg0, u8 arg1) {
	if (arg0 != 0xFF) {
		D_800FC8E8[arg0].unkD = arg1;
	}
}

// AI - Set sprite entry unk10 field
// US func_8008AF94_173054 (src: GUESS, high)
void SetInsideGenericFlatEffectFadeStep(u8 arg0, s8 arg1) {
	if (arg0 != 0xFF) {
		D_800FC8E8[arg0].unk12 = arg1;
	}
}

// AI - Set sprite entry velocity values
// US func_8008AFD0_173090 (src: GUESS, high)
void SetInsideGenericFlatEffectSteps(u8 arg0, s8 arg1, s8 arg2) {
	if (arg0 != 0xFF) {
		D_800FC8E8[arg0].unk10 = arg1;
		D_800FC8E8[arg0].unk11 = arg2;
	}
}

// AI - Set sprite entry unkD field
// US func_8008B020_1730E0 (src: GUESS, high)
void SetInsideGenericFlatEffectDelay(u8 arg0, u8 arg1) {
	if (arg0 != 0xFF) {
		D_800FC8E8[arg0].unkF = arg1;
	}
}

// AI - Free a sprite entry in the UnkFC8E8Entry table
// US func_8008B058_173118 (src: GUESS, high)
void FreeInsideGenericFlatEffect(u8 arg0) {
	D_800FC8E8[arg0].unkA = 0;
	if (arg0 < D_800FCA79) {
		D_800FCA79 = arg0;
	}
	D_800FCA78--;
}

// AI - Initialize the entire effect system (clear all slots and effects)
// US func_8008B0AC_17316C (src: GUESS, high)
void InitInsideSpecialEffects(void) {
	s32 i;
	s32 j;

	ClearInsideGenericFlatEffects();

	for (i = 0; i < 0xF; i = (i + 1) & 0xFF) {
		*(((u8 *) &D_800FB6F8) + (i * 0xC)) = 0xFA;
	}

	for (j = 0; j < 0xC8; j = (j + 1) & 0xFFFF) {
		D_800FB7B0[j].unk0 = 0;
	}

	D_800FC8E2 = 0;
	D_800FC8E0 = 0;

	D_800FB6F8[14].type = 3;
	D_800FB6F8[14].numUints = 0;
	D_800FB6F8[14].unk6 = -6;
	D_800FB6F8[14].unk8 = -6;

	D_800FB6F8[13].type = 4;
	D_800FB6F8[13].numUints = 0;
	D_800FB6F8[13].unk6 = -6;
	D_800FB6F8[13].unk8 = -6;

	D_800FB6F8[12].type = 5;
	D_800FB6F8[12].numUints = 0;
	D_800FB6F8[12].unk6 = -6;
	D_800FB6F8[12].unk8 = -6;

	D_800FB6F8[11].type = 6;
	D_800FB6F8[11].numUints = 0;
	D_800FB6F8[11].unk6 = -6;
	D_800FB6F8[11].unk8 = -6;

	D_800FB7AD = 0;
	D_800FB7AC = 4;
}

// AI - Main render dispatcher: set up RDP state and render all active slots
// US func_8008B1A8_173268 (src: GUESS, high)
void DrawInsideEffects(void) {
	s32 i;

	gSPMatrix(displayListCursor++, ((u32)&D_80031160 & 0x1FFFFFFF), G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
	gDPPipeSync(displayListCursor++);
	gDPSetCycleType(displayListCursor++, G_CYC_1CYCLE);
	gSPClearGeometryMode(displayListCursor++, G_CULL_BACK | G_FOG | G_LIGHTING);
	gDPPipeSync(displayListCursor++);
	gSPSetGeometryMode(displayListCursor++, G_ZBUFFER);
	gSPTexture(displayListCursor++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
	gDPSetTextureFilter(displayListCursor++, G_TF_BILERP);
	gDPSetColorDither(displayListCursor++, G_CD_MAGICSQ);
	gDPSetTexturePersp(displayListCursor++, G_TP_PERSP);
	gDPSetRenderMode(displayListCursor++, G_RM_ZB_XLU_SURF, G_RM_ZB_XLU_SURF2);
	gDPSetTextureLUT(displayListCursor++, G_TT_NONE);
	gDPPipeSync(displayListCursor++);

	DrawInsideWaterSplashEffects();
	DrawInsideGenericFlatEffects();

	for (i = 0; i < 0xF; i = (i + 1) & 0xFF) {
		if (D_800FB6F8[i].type != 0xFA) {
			switch (D_800FB6F8[i].type) {
				case 0:
					func_80086FC4_16F084(i);
					break;
				case 1:
					func_80087A40_16FB00(i);
					break;
				case 2:
					func_80087CB8_16FD78(i);
					break;
				case 3:
					func_80087E3C_16FEFC();
					break;
				case 4:
					func_800881C0_170280();
					break;
				case 5:
					func_80088654_170714();
					break;
				case 6:
					break;
				case 7:
					func_80088DFC_170EBC(i);
					break;
				case 8:
					func_80089BCC_171C8C(i);
					break;
				default:
					osSyncPrintf("INSIDE FX WARNING : Call to draw an effect of unknown type %d.\n", D_800FB6F8[i].type);
					break;
			}
		}
	}

	func_8008B594_173654();
}

// AI - Main update and render entry point: update effects, then render
void func_8008B474_173534(void) {
	ComputeInsideBillboardAxes();
	D_800FB6F0.x = (s16) D_800E6A78.realXPosition - D_800FB6E8.x;
	D_800FB6F0.y = (s16) D_800E6A78.realYPosition - D_800FB6E8.y;
	D_800FB6F0.z = (s16) D_800E6A78.realZPosition - D_800FB6E8.z;
	UpdateInsideEffects();
	UpdateInsideGenericFlatEffects();
	D_800FB6E8.x = (s16) (s32) D_800E6A78.realXPosition;
	D_800FB6E8.y = (s16) (s32) D_800E6A78.realYPosition;
	D_800FB6E8.z = (s16) (s32) D_800E6A78.realZPosition;
}

// AI - Set lens flare position and size parameters
void func_8008B53C_1735FC(s16 arg0, s16 arg1, s16 arg2, s16 arg3, u8 arg4) {
	D_800A26A0_18A760 = 1;
	D_800FCA7A = arg0 * 4;
	D_800FCA7C = arg1 * 4;
	D_800FCA7E = arg2 * 4;
	D_800FB6A0 = arg3;
	D_800FB6A2 = arg4;
}

// AI - Render (animated billboard with texture)
void func_8008B594_173654(void) {
	static u8 D_800A26A4_18A764 = 0;
	s8 spA4[3];

	if (D_800A26A0_18A760 && (D_800A26A0_18A760 = 0, 1)) {

		D_800FB6E5 = 0x20;
		D_800FB6E6 = 0x20;

		gDPPipeSync(displayListCursor++);

		gDPSetCombineLERP(displayListCursor++, 0, 0, 0, SHADE, TEXEL0, 0, SHADE, 0, 0, 0, 0, SHADE, TEXEL0, 0, SHADE, 0);

		gDPPipeSync(displayListCursor++);

		gDPLoadTextureBlock_4b(displayListCursor++, K0_TO_PHYS(&D_100BF00[D_800A26A4_18A764 * 512]), G_IM_FMT_I, 32, 32, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);

		gDPPipeSync(displayListCursor++);

		D_800A26A4_18A764++;
		if (D_800A26A4_18A764 == 4) {
			D_800A26A4_18A764 = 0;
		}

		D_800FB6D0.x = D_800FCA7A;
		D_800FB6D0.y = D_800FCA7C;
		D_800FB6D0.z = D_800FCA7E;

		spA4[0] = (func_800038E0_44E0() % 0x3C) + 0xC3;

		spA4[1] = (func_800038E0_44E0() % 0x3C) + 0xC3;

		spA4[2] = (func_800038E0_44E0() % 0x3C) + 0xC3;

		D_800FB6DC = &spA4[0];
		D_800FB6E0 = (f32)D_800FB6A0 * 1.2;
		D_800FB6E4 = 0xFF;

		func_8008A1D8_172298();

		gDPPipeSync(displayListCursor++);

		gDPSetCombineMode(displayListCursor++, G_CC_DECALRGBA, G_CC_DECALRGBA);

		gDPPipeSync(displayListCursor++);

		gDPSetTextureLUT(displayListCursor++, G_TT_RGBA16);

		gDPLoadTLUT_pal256(displayListCursor++, (u32)&D_1010880);

		gDPLoadTextureBlock(displayListCursor++, K0_TO_PHYS(D_800A2620_18A6E0[D_800FB6A2]), G_IM_FMT_CI, G_IM_SIZ_8b, 32, 32, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);

		gDPPipeSync(displayListCursor++);

		D_800FB6E0 = D_800FB6A0;

		func_8008A1D8_172298();

		gDPPipeSync(displayListCursor++);

		gDPSetTextureLUT(displayListCursor++, G_TT_NONE);
	}
}

// AI - Unnamed padding before the UI sound tables
u8 pad_18A768[8] = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
