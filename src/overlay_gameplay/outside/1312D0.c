#include <ultra64.h>
#include <stdarg.h>
#include "common.h"
#include "core/linker_symbols.h"
#include "linker/segmented_assets.h"
#include "overlay_gameplay/outside/1312D0_rodata.h"
#include "overlay_gameplay/outside/constData.h"
#include "overlay_gameplay/outside/linker_symbols.h"
#include "overlay_gameplay/outside/weaponData.h"
#include "overlay_gameplay/outside/108BF0.h"
#include "overlay_gameplay/outside/1312D0.h"
#include "overlay_gameplay/outside/857E0.h"
#include "overlay_gameplay/outside/884C0.h"
#include "overlay_gameplay/outside/AAA70.h"
#include "overlay_gameplay/outside/AE0E0.h"
#include "overlay_gameplay/outside/BF9C0.h"
#include "overlay_gameplay/outside/buildings.h"
#include "overlay_gameplay/outside/CFE30.h"
#include "overlay_level/america/254410.h"
#include "overlay_gameplay/outside/F9230.h"
#include "overlay_gameplay/outside/B8290_tail.h"
#include "overlay_gameplay/outside/7F220.h"
#include "overlay_gameplay/outside/145D70.h"
#include "overlay_gameplay/outside/148000.h"
#include "overlay_gameplay/outside/1416E0.h"
#include "core/loader.h"
#include "core/53F0.h"
#include "core/1050.h"
#include "core/12C80.h"

/* ---- Mod: flamethrower (item MOD_FLAMETHROWER_ITEM, weaponTable entry MOD_FLAMETHROWER_WEAPON) ---- */
#define FLAME_JET_SPEED 32 // units a frame; a flame particle lives about 25 frames, so this sets the reach
#define FLAME_JET_KEEPALIVE_FRAMES 4 // stop the stream this many frames after the last shot
#define BURN_DURATION_MS 6500
#define BURN_TICK_MS 250
#define BURN_MAX_TICK_DAMAGE 4 // damage of a tick at full size; scales down to 1 as the fire shrinks
#define BURN_UPGRADED_MAX_TICK_DAMAGE 6 // the same with the weapon crystal upgrade (ModIsFlamethrowerUpgraded)
#define BURN_HELD_DAMAGE_SCALE 2 // a tick does this many times the damage if flames touched the alien since the last one
#define BURN_MIN_FIRE_SIZE 0x10

static void FireFlamethrower(s32 x, s32 y, s32 z, s32 dx, s32 dy, s32 dz, s32 range);
static u8 flameAmmoFrames; // Mod: flamethrower shots since it last used ammo
static u8 plasmaPellet; // Mod: which pellet of the plasma shotgun's shot is being fired

/* ====================== .bss ====================== */

Projectile D_8015EB90[64];
Unk8015F790 D_8015F790[16];
Unk8015F9D0 D_8015F9D0;
s32 D_8015F9E4;
s32 D_8015F9E8;
s32 D_8015F9EC;
s16 D_8015F9F0;
s16 D_8015F9F8[8][4];
s16 D_8015FA38;
Vec3s D_8015FA40[24];
Unk8015FAD0 D_8015FAD0[0x19];

AlienInstance *D_80140AB0_14FA60[5] = {
	NULL, NULL, NULL, NULL, NULL,
};

AlienInstance *D_80140AC4_14FA74 = 0;
s32 D_80140AC8_14FA78 = 0;
s32 D_80140ACC_14FA7C = 0x00080019;
s32 D_80140AD0_14FA80 = 0x00100009;
s32 D_80140AD4_14FA84 = 0;
u32 D_80140AD8_14FA88[24] = {
	0x00000000, 0x0502F6E0, 0x0502F9E0, 0x05030358, 0x05030698,
	0x050309D0, 0x0502FF70, 0x0502F098, 0x0502F2F8, 0x0502F380,
	0x0502F4A0, 0x0502F270, 0x0503C048, 0x0503C408, 0x0503B9A8,
	0x0503C6B0, 0x0503B588, 0x0503AFC8, 0x0504D420, 0x0503A480,
	0x00000000, 0x0502E960, 0x0503C7C0, 0x0503A778,
};

u8 D_80140B38_14FAE8[12] = {
	0x64, 0x96, 0xFF, 0x14, 0x28, 0xB4, 0x46, 0xFF, 0x50, 0x14, 0xBE, 0x28,
};

ProjectileTrailColors D_80140B44_14FAF4[4] = {
	{ { 0x82, 0x00, 0xBE }, { 0xFF, 0xFF, 0xFF }, { 0x32, 0x00, 0x50 }, 0x2D, 0x13 },
	{ { 0xA1, 0x00, 0xDF }, { 0xFF, 0xFF, 0xFF }, { 0xFF, 0x8B, 0x00 }, 0x2D, 0x13 },
	{ { 0xFD, 0x55, 0x00 }, { 0xFF, 0xFF, 0xFF }, { 0xE8, 0x73, 0x0C }, 0x2D, 0x13 },
	{ { 0xFD, 0x55, 0x00 }, { 0xFF, 0xFF, 0xFF }, { 0xE8, 0x73, 0x0C }, 0x2D, 0x13 },
};

u8 D_80140B70_14FB20[0x0C] = {
	0xFA, 0xE6, 0xC8, 0xE6, 0xDC, 0x32, 0xB4, 0x82, 0x46, 0xE6, 0x96, 0x00,
};

EffectRgb D_80140B7C_14FB2C[12] = {
	{ 0xFF, 0xFF, 0xFF },
	{ 0xFF, 0x3C, 0x3C },
	{ 0x3C, 0xFF, 0x3C },
	{ 0x80, 0x80, 0xFF },
	{ 0xFF, 0xFF, 0x3C },
	{ 0x3C, 0xFF, 0xFF },
	{ 0xFF, 0x3C, 0xFF },
	{ 0x00, 0x00, 0x00 },
	{ 0x00, 0x00, 0x00 },
	{ 0x00, 0x00, 0x00 },
	{ 0x00, 0x00, 0x00 },
	{ 0x00, 0x00, 0x00 },
};

s32 func_80122320_1312D0(s32 arg0)
{
	int new_var;
	s32 i;
	for(i = 5;i--;)
	{
		new_var = (s32)D_80140AB0_14FA60[i] == arg0;
		if (new_var)
		{
			return -1;
		}
	}
	return 0;
}

int func_8012235C_13130C(Unk8004D0F8 *arg0)
{
	return ((arg0->unk1A != 0) && ((arg0->unk20 & 0x100000) == 0)) && ((arg0->unk1B == 0xFF) || (currentShieldWallIndex == arg0->unk1B));
}

s32 func_801223B0_131360(EntityInstance *arg0, s16 arg1, s16 arg2, s16 arg3) {
	EntityDamageType *type;
	s16 damageDir;
	s16 ret;
	s32 dirBucket;

	type = (EntityDamageType *)func_800FAFB8_109F68((VehicleInstance *)arg0);
	damageDir = (Atan2s((f32)(arg0->posX - arg1), (f32)(arg0->posZ - arg2)) - arg0->unk6) + 0x2000;

	if ((arg0->unkC == -2) && (arg0->typeIndex == VEHICLE_GREECE_SAPWORTH_CAMEL_STATIC) && (currentLevel == LEVEL_GREECE) && (D_8015FA38 != 0)) {
		return 0;
	}

	if (((VehicleInstance *)arg0 == D_80052B34) && (D_80052B34->typeIndex == VEHICLE_ADAM)) {
		D_80157A2C = Atan2s((f32)(arg0->posX - arg1), (f32)(arg0->posZ - arg2));
		playerStateFlags |= PLAYER_STATE_FLAG_HURT;
		func_800E0764_EF714(arg3);
		D_8014ED42 = 8;
	}

	dirBucket = damageDir >> 14;
	switch (dirBucket) {
		case 0:
			ret = type->rearDamage;
			break;
		case -2:
			ret = type->frontalDamage;
			break;
		default:
			ret = type->sideDamage;
	}

	return ret;
}

void func_80122524_1314D4(EntityInstance *arg0, s16 arg1, s16 arg2, s16 arg3) {
	s32 pct = func_801223B0_131360(arg0, arg2, arg3, arg1);
	arg1 = (s16)(s32)(arg1 * (1.0 - pct / 100.0));
	if (arg1 > 0) {
		func_80124118_1330C8(arg0, arg1);
	}
}

s16 func_801225C4_131574(Projectile *arg0)
{
	s32 i;
	s32 index;
	Unk8015F790 *trail;

	if ((D_8015F9E8 >= 0x10) || (!((weaponTable[arg0->bulletType].packedFlags >> 8) & 0x10))) {
		return -1;
	}
	D_8015F9E8++;
	for (i = 16; i--;) {
		if (D_8015F790[i].trailActive != 0) {
			continue;
		}
		index = i;
		break;
	}

	trail = &D_8015F790[index];
	for (i = 5; i--;) {
		trail->historyX[i] = arg0->unk0;
		trail->historyY[i] = arg0->unk4;
		trail->historyZ[i] = arg0->unk8;
	}

	trail->trailCount = 5;
	trail->trailActive = 1;
	trail->trailEnded = 0;
	trail->unk20 = arg0;
	return index;
}

Projectile *func_801226F8_1316A8(VehicleInstance *arg0, WeaponType *arg1, s16 arg2, s16 arg3, s16 arg4, f32 arg5, f32 arg6, f32 arg7) {
    Projectile *entry;
    s16 sp7A;
    s16 sp78;
    s16 sp76;
    s16 sp74;
    s16 sp72;
    s16 sp70;
    s16 sp6E;
    s16 sp6C;
    VehicleType *launchType;
    f32 negArg7;
    f32 negArg5;
    s16 sinPitch;
    s16 sp5C;

    sp7A = arg0->positionX + arg2;
	sp78 = arg0->positionY + arg3;
	sp76 = arg0->positionZ + arg4;

	negArg5 = -arg5;
	
	negArg7 = (negArg5 < arg5) ? arg5 : negArg5;
	if ((negArg7 > 0) || ((negArg5 = (-arg7 < arg7) ? arg7 : -arg7), (negArg5 > 0))) {
		sp74 = Atan2s(arg5, arg7);
	} else {
		sp74 = 0;
	}
	if ((arg0->entityKind == -2) && ((launchType = &vehicleTypes[arg0->typeIndex])->launchAngle != 0xFF)) {
		sp72 = (s8)launchType->launchAngle << 8;
		
		negArg7 = sqrtf((arg5 * arg5) + (arg7 * arg7));
		sinPitch = sins(sp72); sp5C = sins((u16)(0x4000 - sp72));
		arg6 = (f32)((((f32)sinPitch * (1.0 / 32768.0)) * negArg7) / ((f32)sp5C * (1.0 / 32768.0)));
	} else {
		negArg7 = sqrtf((arg5 * arg5) + (arg7 * arg7));
		sp72 = Atan2s(negArg7, arg6);
	}

	if (D_8015F9E4 < 0x40) {

	entry = &D_8015EB90[D_8015F9E4++];
	entry->unk0 = (f32)sp7A;
	entry->unk4 = (f32)sp78;
	entry->unk8 = (f32)sp76;

	if (arg1->homingTurnRate != 0) {
		if ((((s32)arg1->packedFlags >> 8) & 8) != 0) {
			entry->unkC = 1.0f;
		} else {
			entry->unkC = 0.0f;
		}
		entry->unk10S16 = sp74; entry->unk12S16 = (s16)(s32)arg6; entry->unk14S16 = arg1->projectileSpeed; entry->unk18 = 0;
	} else {
		if ((((s32)arg1->packedFlags >> 8) & 0x2000) != 0) {
			entry->unkC = 1.0f;
		} else {
			entry->unkC = 0.0f;
		}

		entry->unk10 = arg5;
		entry->unk14 = arg6;
		entry->unk18F32 = arg7;
		entry->unk1C = (s8)((s32)(0x4000 - sp74) >> 8);
		entry->unk1D = (s8)((s32)(0x4000 - sp72) >> 8);

		if ((arg0 == D_80052B34) && (arg1->projectileSpeed < 0x32)) {
			sp5C = coss(D_80052B34->elevation);
			sinPitch = coss(D_80052B34->direction);
			entry->unk10 = (f32)(entry->unk10 + ((((f32)sinPitch * (1.0 / 32768.0)) * ((f32)sp5C * (1.0 / 32768.0)) * D_80052B34->forwardSpeed) + (f64)D_80052B34->incrementX));
			sinPitch = sins(D_80052B34->elevation);
			entry->unk14 = (f32)(entry->unk14 + ((((f32)sinPitch * (1.0 / 32768.0)) * D_80052B34->forwardSpeed) + D_80052B34->incrementY));
			sp5C = coss(D_80052B34->elevation);
			sinPitch = sins(D_80052B34->direction);
			entry->unk18F32 = (f32)(entry->unk18F32 + ((((f32)sinPitch * (1.0 / 32768.0)) * ((f32)sp5C * (1.0 / 32768.0)) * D_80052B34->forwardSpeed) + (f64)D_80052B34->incrementZ));
		}
	}

	entry->bulletType = ((u32)arg1 - (u32)&weaponTable[0]) / sizeof(weaponTable[0]);
	entry->unk24 = (s32)arg0;
	entry->unk28 = (s16)((u16)arg1->range / (s32)arg1->projectileSpeed);
	if ((weaponTable[entry->bulletType].packedFlags >> 8) & 0x100) {
		entry->unk2A = func_801225C4_131574(entry);
	}

	entry->unk2E = 0;
	entry->unk2C = 0;

	if (((s32)arg1->packedFlags >> 8) & 0x10000) {
		if (entry->bulletType == 0xC) {
			entry->unk2E = (u8)func_800C21F0_D11A0((s16)(s32)entry->unk0, (s16)(s32)entry->unk4, (s16)(s32)entry->unk8, 2);
			func_800DEA08_ED9B8(sp7A, sp78, sp76, 0xF, 3, 1, 0x1E, 0xFF, 0xE1, 0xDC, 0xA0);
		} else if ((entry->bulletType == 0x1D) || (entry->bulletType == 0x2A)) {
			entry->unk2E = (u8)func_800C21F0_D11A0((s16)(s32)entry->unk0, (s16)(s32)entry->unk4, (s16)(s32)entry->unk8, 2);
		} else if (entry->bulletType == 0x5B) {
			entry->unk2E = (u8)func_800C21F0_D11A0((s16)(s32)entry->unk0, (s16)(s32)entry->unk4, (s16)(s32)entry->unk8, 1);
		} else {
			entry->unk2E = (u8)func_800C21F0_D11A0((s16)(s32)entry->unk0, (s16)(s32)entry->unk4, (s16)(s32)entry->unk8, 0);
		}
	} else if (((s32)arg1->packedFlags >> 8) & 0x400000) {
		if (entry->bulletType == 0x6D) {
			entry->unk2C = func_800DA450_E9400((s16)(s32)entry->unk0, (s16)(s32)entry->unk4, (s16)(s32)entry->unk8, 5);
		} else {
			entry->unk2C = func_800DA450_E9400((s16)(s32)entry->unk0, (s16)(s32)entry->unk4, (s16)(s32)entry->unk8, 6);

			if (entry->bulletType == 0x26) {
				

				negArg7 = -arg7;
				sp70 = (s16)(s32)(entry->unk0 - (arg5 / 2));
				sp6E = (s16)(s32)(entry->unk4 - (arg6 / 2));
				sp6C = (s16)(s32)(entry->unk8 - (arg7 / 2));

				func_800DEA08_ED9B8(sp70, sp6E, sp6C, 0x32, 6, 2, 0x19, 0xFF, 0xE1, 0xDC, 0xA0);
				func_800DE9B8_ED968(sp70, sp6E, sp6C, 0x64);
				CreateDirectionalSparksEffect(sp70, sp6E, sp6C, (s8)(s32)(((-arg5) / 2)), -0x28, (s32)(negArg7 / 2), 0x1E, 0xB4, 0x1E, 6, 0xFF, 0xFF, 0x64);

				sp70 = (s16)(s32)(entry->unk0 + (arg5 / 2));
				sp6E = (s16)(s32)(entry->unk4 + (arg6 / 2));
				sp6C = (s16)(s32)(entry->unk8 + (arg7 / 2));

				func_800DEA08_ED9B8(sp70, sp6E, sp6C, 0x32, 6, 2, 0x19, 0xFF, 0xE1, 0xDC, 0xA0);
				func_800DE9B8_ED968(sp70, sp6E, sp6C, 0x64);

				entry->unk0 = (f32)sp70;
				entry->unk4 = (f32)sp6E;
				entry->unk8 = (f32)sp6C;
			} else if (entry->bulletType == 0x27) {
				
				negArg7 = -arg7;
				func_800DEA08_ED9B8((s16)(s32)entry->unk0, (s16)(s32)entry->unk4, (s16)(s32)entry->unk8, 0x32, 6, 2, 0x19, 0xFF, 0xE1, 0xDC, 0xA0);
				CreateDirectionalSparksEffect((s16)(s32)entry->unk0, (s16)(s32)entry->unk4, (s16)(s32)entry->unk8, (s8)(s32)(((-arg5) / 2)), 0, (s32)(negArg7 / 2), 0x14, 0xB4, 0x1E, 6, 0xFF, 0xFF, 0x64);
				func_800DE9B8_ED968((s16)(s32)entry->unk0, (s16)(s32)entry->unk4, (s16)(s32)entry->unk8, 0x64);
			} else if (entry->bulletType == 0x28) {
			}
		}
	} else if (((s32)arg1->packedFlags >> 8) & 0x1000) {
		entry->unk2E = CreatePhotonEffect((s16)(s32)entry->unk0, (s16)(s32)entry->unk4, (s16)(s32)entry->unk8, (u8)((arg1->projectileEffectType * 0xC) + 0x1E), arg1->projectileEffectType, 0);
	} else {
		if (entry->bulletType == MOD_PLASMA_ROCKET_WEAPON) {
			entry->unk2E = CreatePhotonEffect((s16)entry->unk0, (s16)entry->unk4, (s16)entry->unk8, 0x10, 1, 0);
		} else if (entry->bulletType == MOD_ICE_COMET_WEAPON) {
			entry->unk2E = CreatePhotonEffect((s16)entry->unk0, (s16)entry->unk4, (s16)entry->unk8, 0x14, 4, 0);
		} else if (entry->bulletType == MOD_FROST_SPINNER_WEAPON) {
			entry->unk2C = CreateTripleSpinner((s16)entry->unk0, (s16)entry->unk4, (s16)entry->unk8, 0x96, 0xE6, 0xFF);
		} else if (entry->bulletType == MOD_MAGMA_BALL_WEAPON) {
			entry->unk2C = CreateJetEngineExhaustEffect((s16)entry->unk0, (s16)entry->unk4, (s16)entry->unk8, 0x5A);
		} else if ((entry->bulletType == 0x5C) || (entry->bulletType == MOD_WEAK_DISRUPTOR_WEAPON)) {
			entry->unk2C = CreateLargeGlowingSparkEffect((s16)(s32)entry->unk0, (s16)(s32)entry->unk4, (s16)(s32)entry->unk8);
		} else if ((entry->bulletType == 0x5E) || (entry->bulletType == 0x6F)) {
			entry->unk2C = CreateTripleSpinner((s16)(s32)entry->unk0, (s16)(s32)entry->unk4, (s16)(s32)entry->unk8, 0x78, 0xFA, 0xB4);
		} else if (entry->bulletType == 0x61) {
			entry->unk2C = CreateSmallEnergyBallEffect((s16)(s32)entry->unk0, (s16)(s32)entry->unk4, (s16)(s32)entry->unk8);
		} else if (entry->bulletType == 0x60) {
			entry->unk2C = CreateJetEngineExhaustEffect((s16)(s32)entry->unk0, (s16)(s32)entry->unk4, (s16)(s32)entry->unk8, 0x46);
		} else if (entry->bulletType == 0x63) {
			entry->unk2C = CreateJetEngineExhaustEffect((s16)(s32)entry->unk0, (s16)(s32)entry->unk4, (s16)(s32)entry->unk8, 0x8C);
		} else if (entry->bulletType == 0x5F) {
			entry->unk2C = func_800DA6F0_E96A0((s16)(s32)entry->unk0, (s16)(s32)entry->unk4, (s16)(s32)entry->unk8, 1);
		} else if (entry->bulletType == 0x68) {
			entry->unk2C = func_800DA6F0_E96A0((s16)(s32)entry->unk0, (s16)(s32)entry->unk4, (s16)(s32)entry->unk8, 3);
		} else if (entry->bulletType == 0x66) {
			entry->unk2C = func_800DA6F0_E96A0((s16)(s32)entry->unk0, (s16)(s32)entry->unk4, (s16)(s32)entry->unk8, 4);
		} else if (entry->bulletType == 0x6C) {
			entry->unk2C = func_800DA260_E9210((s16)(s32)entry->unk0, (s16)(s32)entry->unk4, (s16)(s32)entry->unk8);
		}
	}

	if (entry->unk2E == 0xFB) {
		D_8015F9E4--;
		return NULL;
	}

	if (entry->unk2C == -3) {
		D_8015F9E4--;
		return NULL;
	}

	return entry;
	}
	return NULL;
}

void func_801236F0_1326A0(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5)
{
	s32 count;
	s16 sp64[3];
	u16 randX;
	u16 randZ;
	s16 halfSpan;
	s16 height;
	WeaponType *building;
	sp64[0] = arg0;
	sp64[2] = arg2;
	height = GetTerrainHeightFixed(sp64[0], sp64[2]) >> 8;
	if (arg1 < height)
	{
		sp64[1] = height;
	}
	else
	{
		sp64[1] = arg1;
	}
	if (arg4 != 0)
	{
		count = arg4 - 1;
		halfSpan = arg3 >> 1;
		building = &weaponTable[arg5];
		do
		{
			randX = func_800038E0_44E0();
			randZ = func_800038E0_44E0();
			func_801226F8_1316A8((VehicleInstance *)sp64, building, 0, 0, 0, (f32)((randX % arg3) - halfSpan), (f32)(((randZ % arg3) + arg3) >> 2), (f32)((func_800038E0_44E0() % arg3) - halfSpan));
		} while (count--);
	}
}

void func_801238DC_13288C(s16 arg0) {
	const WeaponType *building;
	s32 buildingIndex;

	if (D_8015F9E4 == 0) {
		return;
	}

	if (D_8015EB90[arg0].unk2A != -1) {
		D_8015F790[D_8015EB90[arg0].unk2A].trailEnded = 1;
	}

	buildingIndex = D_8015EB90[arg0].bulletType;
	if (D_801591A8 == 0) {
		building = &weaponTable[buildingIndex];

		if (((building->packedFlags >> 8) & 0x1000) || (buildingIndex == 0x5D) || (buildingIndex == MOD_PLASMA_ROCKET_WEAPON) ||
			(buildingIndex == MOD_ICE_COMET_WEAPON)) {
			KillPhotonEffect(D_8015EB90[arg0].unk2E);
		}

		if (((building->packedFlags >> 8) << 9) < 0) {
			func_800D9C60_E8C10(D_8015EB90[arg0].unk2C);
		}

		switch (buildingIndex - 0x5C) {
			case 5:
				KillMiniPhotonEffect(D_8015EB90[arg0].unk2C);
				break;
			case 4:
			case 7:
			case MOD_MAGMA_BALL_WEAPON - 0x5C:
				KillFireBallEffect(D_8015EB90[arg0].unk2C);
				break;
			case 0:
			case MOD_WEAK_DISRUPTOR_WEAPON - 0x5C:
				func_800D4A78_E3A28(D_8015EB90[arg0].unk2C);
				break;
			case 2:
			case 0x13:
			case MOD_FROST_SPINNER_WEAPON - 0x5C:
				KillTripleSpinner(D_8015EB90[arg0].unk2C);
				break;
			case 3:
			case 0xA:
			case 0xC:
				func_800D9C60_E8C10(D_8015EB90[arg0].unk2C);
				break;
		}
	}

	D_8015EB90[arg0] = D_8015EB90[--D_8015F9E4];
	D_8015F790[D_8015EB90[arg0].unk2A].unk20 = &D_8015EB90[arg0];
}

// on Vehicle death
void func_80123AC4_132A74(VehicleInstance *arg0)
{
	s16 i;
	s16 sp44;
	f64 div;
	f64 x;
	s32 *slot = &D_502D390;
	if (!(arg0->flags & 0x8000))
	{
		return;
	}
	if (arg0->typeIndex != VEHICLE_ADAM)
	{
		sp44 = func_800DF038_EDFE8(arg0->positionX, arg0->positionY, arg0->positionZ, vehicleTypes[arg0->typeIndex].length * 2, (func_800038E0_44E0() % 3) + 3, 0);
	}
	arg0->hitPoints = 0;
	if (arg0 == D_80052B34)
	{
		if (((arg0->flags & VEHICLE_FLAG_AIRBORNE) && (arg0->typeIndex != VEHICLE_ADAM)) && (gameplayMode == GAMEPLAY_MODE_NORMAL))
		{
			arg0->fuel = 0;
			D_801591AC = 6;
			D_801591B8 = 2;
			return;
		}
		if ((arg0->typeIndex == VEHICLE_ADAM) && (gameplayMode != GAMEPLAY_MODE_LEVEL_ENDING)) // if Adam isnt already dead
		{
			if (waterLevel < D_80052B34->positionY) // if above water, scream?
			{
				func_801371B8_146168(0, 0x185, D_80052B34->positionX, D_80052B34->positionY, D_80052B34->positionZ, 0.25f);
			}
			func_80133260_142210(&D_80160080);
			func_80006DAC_79AC(0x64, 0); // 5 second transition to frontend/game over
			// Do screen shake
			HideHudPanels();
			return;
		}
	}
	else if (arg0->flags & VEHICLE_FLAG_PATH_GUIDED) // if NPC vehicle...
	{
		AddToHumanKilledCount(2);
		x = 0.25;
		if (x)
		{
		}
		div = 1000.0;
		for (i = 0; i < 2; i++)
		{
			func_801371B8_146168(0, 0x185, arg0->positionX, arg0->positionY, arg0->positionZ, x + ((f32)(func_800038E0_44E0() % 100) / div)); // Play scream sound effect?
			CreateExplosionChunk(arg0->positionX, arg0->positionY, arg0->positionZ, 0x10, sp44, vehicleTypes[arg0->typeIndex].length * 2, slot, 1);
		}
	}
	// If Siberia, and target vehicle is SCUD launcher, and has not launched missile
	if (((currentLevel == LEVEL_SIBERIA) && (arg0->typeIndex == VEHICLE_SIBERIA_SCUD_LAUNCHER)) && (!(arg0->flags & VEHICLE_FLAG_SCUD_LAUNCHED)))
	{
		// Create nuke
		CreateNukeEffect(arg0->positionX, arg0->positionY, arg0->positionZ, 5);
		// If player is in a vehicle
		if (D_80052B34->typeIndex != VEHICLE_ADAM)
		{
			// Create explosion at vehicle position
			func_800DF038_EDFE8(D_80052B34->positionX, D_80052B34->positionY, D_80052B34->positionZ, vehicleTypes[D_80052B34->typeIndex].length * 2, (func_800038E0_44E0() % 3) + 3, 0);
			D_80052B34->hitPoints = 0;
			// Mark player vehicle as destroyed
			func_800FDD8C_10CD3C(D_80052B34);
			// Eject player from vehicle
			func_800FDEA8_10CE58(D_80052B2C, 1);
		}
		func_80123AC4_132A74(D_80052B34); // recursive call of this func to ensure Adam dies if he was in a vehicle
	}
	// Mark target vehicle as destroyed
	func_800FDD8C_10CD3C(arg0);
	// If player is in the destroyed vehicle
	if ((arg0 == D_80052B34) && (arg0->typeIndex != VEHICLE_ADAM))
	{
		// Eject player from vehicle
		func_800FDEA8_10CE58(D_80052B2C, 1);
		D_8015F9EC = 0xA;
	}
}

// Deal damage to vehicle. Reduces damage to Adam by 40% in easy
void func_80123E90_132E40(VehicleInstance *arg0, s16 arg1) {
	volatile struct Unk80013E44_arg0 sp24;
	s32 damage;

	sp24 = *(struct Unk80013E44_arg0 *)D_80140B70_14FB20;

	if (D_8004DCBC == 0) {
		arg1 >>= 1;
	}

	if ((arg0 == D_80052B34) && (gameInfoFlags & D_80052ACD_FLAG_EASY_MODE)) {
		arg1 = (s16) (s32) ((f32) (arg1 + 1) * D_8003141C);
	}

	if ((arg1 <= 0) || (D_8004818C == 1)) {
		return;
	}

	if ((arg0 == D_80052B34) && (D_80048188 == 1)) {
		return;
	}

	if (arg0->hitPoints <= 0) {
		return;
	}

	if (arg0 == D_80052B34) {
		damage = ((arg1 * 5) >= 0x100) ? 0xFF : (arg1 * 5);

		func_80001144_1D44(damage, 0xA, 0x14);
		if (D_80052B34->typeIndex == VEHICLE_ADAM) {
			D_8014ED42 = 8;
		} else {
			D_8014ED46 = 8;
		}
	}

	arg0->flags |= 0x2000;
	if (arg0 == D_80158FE4) {
		D_8014ED4A = 8;
	}

	if ((arg0 == D_80052B34) && (D_80052B34->typeIndex == VEHICLE_ADAM) && (playerStateFlags & PLAYER_STATE_FLAG_SWIMMING) && (drowningCounter < 0xC8)) {
		drowningCounter = (s16) (s32) ((f32) drowningCounter + (((f32) arg1 / (f32) arg0->hitPoints) * 200.0f));
		if (drowningCounter >= 0x190) {
			arg0->hitPoints = 0;
		} else if (drowningCounter >= 0xC9) {
			arg0->hitPoints = (s16) (s32) (((f32) (drowningCounter - 0xC8) / 200.0f) * (f32) arg0->hitPoints);
		}
	} else {
		arg0->hitPoints -= arg1;
	}

	if (arg0->hitPoints <= 0) {
		func_80123AC4_132A74(arg0);
	}
}

void func_80124118_1330C8(VehicleInstance *arg0, s16 arg1) {
	if ((arg0->flags & VEHICLE_FLAG_SHIELDED) == 0) {
		if ((arg0 != D_80052B34) || (D_801493E0 != 0)) {
			func_80123E90_132E40(arg0, arg1);
		}
	}
}

void func_80124170_133120(s16 arg0, s16 arg1, s16 arg2, s32 arg3, s32 arg4, void *arg5) {
	u32 dist;
	f32 pushScale;
	s32 dx, dy, dz;
	u32 distSq;
	VehicleType *vehType;
	s32 unused; /* Preserve the original private-local stack layout. */
	s32 limit = 0x10001;
	s32 damage;
	s32 result;
	s32 count;
	f32 scale;
	union {
		VehicleInstance *vehicle;
		AlienInstance *alien;
		BuildingInstance *building;
	} entity;
	s32 hitObj;
	s32 radiusSq;
	arg4 = arg4 >> 2;
	if (arg4 == 0) {
		return;
	}

	radiusSq = arg4 * arg4;
	scale = (f32)arg3 / (f32)radiusSq;

	count = D_80158FD8;
	if (count--) {
		do {
			entity.vehicle = &vehicleInstances[D_80158E80[count]];

			if (((entity.vehicle->flags & VEHICLE_FLAG_INSIDE_PLAY_BOUNDS) != 0) && (entity.vehicle != arg5)) {

				vehType = &vehicleTypes[entity.vehicle->typeIndex];
				dx = (arg0 - entity.vehicle->positionX) >> 2;
				dy = (arg1 - entity.vehicle->positionY) >> 2;
				dz = (arg2 - entity.vehicle->positionZ) >> 2;
				distSq = (dx * dx) + (dy * dy) + (dz * dz);
				if ((u32)radiusSq >= distSq) {
					dist = (u32)sqrtf((f32)distSq);
					damage = (s32)(((f32)(arg4 - dist) * scale) * (f32)(arg4 - dist));
					if (damage != 0) {
						result = func_80127C08_136BB8(arg5, arg0, arg1, arg2, entity.vehicle->positionX, entity.vehicle->positionY + vehType->height, entity.vehicle->positionZ, &hitObj);
						if (result == 3) {
							damage >>= 2;
						} else if ((VehicleInstance *)hitObj != entity.vehicle) {
							damage >>= 1;
						}

						if (result != 8) {
							if ((arg3 == 0x2711) && (entity.vehicle->typeIndex == VEHICLE_GREECE_SAPWORTH_CAMEL_STATIC) && (currentLevel == LEVEL_GREECE)) {
								D_8015FA38 = 1;
							} else {
								D_8015FA38 = 0;
							}

							if ((entity.vehicle != D_80052B34) || (D_8015F9EC == 0)) {
								if (damage >= 0x8000) {
									damage = 0x7FFF;
								}
								func_80122524_1314D4(entity.vehicle, (s16)damage, arg0, arg2);
							}
							pushScale = -(((f32)(damage << 5) / (f32)(dist + 1)) * 2) / (f32)vehicleTypes[entity.vehicle->typeIndex].mass;
							if (entity.vehicle->typeIndex == VEHICLE_ADAM) {
								func_80102D00_111CB0(entity.vehicle, (f32)(((f32)dx * pushScale) / 100.0), (f32)(-pushScale / 10.0), (f32)(((f32)dz * pushScale) / 100.0));
								D_80052B34->pitch = 0x7FFF;
								D_80052B34->roll = 0;
								D_80052B34->yawVelocity = 0;
								D_80052B34->pitchVelocity = 0;
								D_80052B34->rollVelocity = 0;
								SetVehicleForwardSpeed(D_80052B34, 0);
								D_80159320 |= 0x800;
								D_80052B34->flags |= VEHICLE_FLAG_AIRBORNE;
								MoveVehicleY(D_80052B34, 1.0f);
							} else {
								func_80102D00_111CB0(entity.vehicle, (f32)(((f32)dx * pushScale) / 10.0), (f32)((f32)dy * pushScale), (f32)(((f32)dz * pushScale) / 10.0));
							}
						}
					}
				}
			}
		} while (count--);
	}

	entity.alien = &alienInstances[0xFE];
	count = 0xFE;
	do {

		if (((u32)arg5 != (u32)entity.alien) && ((currentLevel == LEVEL_COMET) || (entity.alien->typeIndex != ALIEN_BLACK_ADAM)) && ((entity.alien->stage == 0xFF) || (currentShieldWallIndex == entity.alien->stage)) && (entity.alien->typeIndex != ALIEN_NULL)) {

			dx = (arg0 - entity.alien->positionX) >> 2;
			dy = (arg1 - entity.alien->positionY) >> 2;
			dz = (arg2 - entity.alien->positionZ) >> 2;
			distSq = (dx * dx) + (dy * dy) + (dz * dz);
			if ((u32)radiusSq >= distSq) {
				dist = (u32)sqrtf((f32)distSq);
				damage = (s32)(((f32)(arg4 - dist) * scale) * (f32)(arg4 - dist));
				if (damage != 0) {
					result = func_80127C08_136BB8(arg5, arg0, arg1, arg2, entity.alien->positionX, alienTypes[entity.alien->typeIndex].collisionHeight + entity.alien->positionY, entity.alien->positionZ, &hitObj);
					if (result == 3) {
						damage >>= 2;
					} else if ((AlienInstance *)hitObj != entity.alien) {
						damage >>= 1;
					}

					if (result != 8) {
						if (damage >= 0x8000) {
							damage = 0x7FFF;
						}
						func_80124C40_133BF0(entity.alien, damage, arg0, arg2);
					}
				}
			}
		}
		entity.alien--;
	} while (count--);

	/* Keep setup and the threshold comparison on one line for IDO scheduling. */
	entity.building = &buildingInstances[0xFE]; count = 0xFE; do { if ((s8)entity.building->hitPoints > 0) { dx = (arg0 - entity.building->xCoord) >> 2; dy = (arg1 - entity.building->yCoord) >> 2; dz = (arg2 - entity.building->zCoord) >> 2; distSq = (dx * dx) + (dy * dy) + (dz * dz); if ((u32)radiusSq >= distSq) { if (arg3 >= limit) {
					DestroyBuilding((u8)count);
				} else {
					dist = (u32)sqrtf((f32)distSq);
					damage = (s32)(((f32)(arg4 - dist) * scale) * (f32)(arg4 - dist)) >> 7;
					if ((damage != 0) && (func_8011BEA0_12AE50(count, damage) != 0) && (entity.building == D_80158FE8)) {
						D_8014ED48 = 8;
					}
				}
			}
		}
		entity.building--;
	} while (count--);
}

void func_80124B5C_133B0C(s16 arg0, s16 arg1, s16 arg2, s32 arg3, s32 arg4) {
	func_80124170_133120(arg0, arg1, arg2, arg3, arg4, 0);
}

void func_80124BA8_133B58(void) {
	Projectile *entry;
	s32 i;

	i = 64;
	while (i--) {
		entry = &D_8015EB90[i];
		entry->unk10 = 0.0f;
		entry->unk14 = 0.0f;
		entry->unk18F32 = 0.0f;
		entry->unk28 = 0;
		entry->bulletType = 0;
		entry->unk24 = 0;
	}

	for (i = 16; i--;) {
		D_8015F790[i].trailActive = 0;
		D_8015F790[i].trailEnded = 0;
	}

	D_80140AC8_14FA78 = 0;
	D_8015F9E8 = 0;
	/* Keep the reset addresses live; IDO removes these checks. */
	if (D_80140AC8_14FA78) {}
	if (D_8015F9E8) {}
	D_8015F9E4 = 0;
	D_8015FA38 = 0;
}

void func_80124C40_133BF0(EntityInstance *arg0, s32 arg1, s16 arg2, s16 arg3)
{
  s32 pct;
  pct = func_801223B0_131360(arg0, arg2, arg3, arg1);
  if (arg0->unkC == -2)
  {
	func_80122524_1314D4(arg0, arg1, arg2, arg3);
	return;
  }
  if (arg0->typeIndex != ALIEN_NULL)
  {
	arg1 *= (1.0 - (pct / 100.0));
	if (arg1 != 0)
	{
	  pct = Atan2s(arg0->posX - arg2, arg0->posZ - arg3); do { func_80088154_97104(arg0, arg1, pct); D_8014ED44 = 8; } while (0);
	}
  }
}

// Mod: the size of the small rockets, half of D_800311A0
static Unk800311A0 smallRocketScale = { 0x20, 0x20, 0x20 };

// Mod: the ice comet's trail
static const ProjectileTrailColors iceTrailColors = { { 0x78, 0xDC, 0xFF }, { 0xFF, 0xFF, 0xFF }, { 0x64, 0xBE, 0xFF }, 0x5A, 0x28 };

// DisplayBullets
void func_80124D60_133D10(void) {
	u8 framePadding[8];
	Projectile *bullet;
	const WeaponType *weaponEntry;
	s32 i;
	s32 sparkType;
	s32 lightFlags;
	u8 paletteIndex;
	const EffectRgb *lightColor;
	Unk80052B40 fadeVec;
	u8 red;
	u8 green;
	u8 blue;
	u8 trailRed;
	u8 trailGreen;
	u8 trailBlue;
	u8 trailAlpha;
	u8 endAlpha;
	s32 alpha;
	Vec3s *point;
	s16 pos[2];
	u8 color[4];

	gDPPipeSync(displayListCursor++);
	gDPSetCombineMode(displayListCursor++, G_CC_SHADE, G_CC_PASS2);
	gDPSetRenderMode(displayListCursor++, G_RM_FOG_SHADE_A, G_RM_AA_ZB_OPA_SURF2);
	gDPSetTextureLUT(displayListCursor++, G_TT_RGBA16);

	ComputeOutsideBillboardAxes();

	gDPSetCombineMode(D_8005BB30++, G_CC_SHADE, G_CC_SHADE);
	gSPClearGeometryMode(D_8005BB30++, G_FOG);
	gDPSetRenderMode(D_8005BB30++, G_RM_AA_ZB_XLU_LINE, G_RM_NOOP2);
	gDPSetCycleType(D_8005BB30++, G_CYC_2CYCLE);

	if (D_8015F9E4 != 0) {
		i = D_8015F9E4;
		while (i--) {
			bullet = &D_8015EB90[i];
			weaponEntry = &weaponTable[bullet->bulletType];
			sparkType = weaponEntry->projectileEffectType;

			if ((gameplayMode == GAMEPLAY_MODE_NORMAL) || (gameplayMode == GAMEPLAY_MODE_LEVEL_ENDING) || (gameplayMode == GAMEPLAY_MODE_LEVEL_START_CUTSCENE) || (gameplayMode == GAMEPLAY_MODE_UNKB)) {
				if ((weaponTable[bullet->bulletType].weaponFlags & 0x1000) || (bullet->bulletType == 0x5D) || (bullet->bulletType == MOD_PLASMA_ROCKET_WEAPON) ||
					(bullet->bulletType == MOD_ICE_COMET_WEAPON)) {
					UpdatePhotonEffect((s16)bullet->unk0, (s16)bullet->unk4, (s16)bullet->unk8, bullet->unk2E);
				} else if ((weaponTable[bullet->bulletType].weaponFlags << 9) < 0) {
					func_800D9B14_E8AC4((s16)bullet->unk0, (s16)bullet->unk4, (s16)bullet->unk8, bullet->unk2C);
				} else {
					switch (bullet->bulletType) {
						case 0x5C:
						case MOD_WEAK_DISRUPTOR_WEAPON:
							UpdateRingWeaponBullet(bullet->unk2C, (s16)bullet->unk0, (s16)bullet->unk4, (s16)bullet->unk8);
							break;
						case 0x5E:
						case 0x6F:
						case MOD_FROST_SPINNER_WEAPON:
							UpdateTripleSpinner(bullet->unk2C, (s16)bullet->unk0, (s16)bullet->unk4, (s16)bullet->unk8);
							break;
						case 0x61:
							UpdateMiniPhotonEffect((s16)bullet->unk0, (s16)bullet->unk4, (s16)bullet->unk8, bullet->unk2C);
							break;
						case 0x60:
						case 0x63:
						case MOD_MAGMA_BALL_WEAPON:
							UpdateFireBallEffect((s16)bullet->unk0, (s16)bullet->unk4, (s16)bullet->unk8, bullet->unk2C);
							break;
						case 0x5F:
						case 0x66:
						case 0x68:
						case 0x6C:
							func_800D9B14_E8AC4((s16)bullet->unk0, (s16)bullet->unk4, (s16)bullet->unk8, bullet->unk2C);
							break;
						case MOD_FIREWORK_WEAPON:
							if (((D_80052A8C + i) % 3) == 0) {
								CreateDirectionalSparksEffect((s16)bullet->unk0, (s16)bullet->unk4, (s16)bullet->unk8, 0, 0x7F, 0, 0x1E, 0xFF, 4, 8, 0xFF, 0xD2, 0x50);
							}
							break;
						default:
							break;
					}
				}
				if ((weaponEntry->weaponFlags << 15) < 0) {
					if ((bullet->bulletType == 0x1D) || (bullet->bulletType == 0x2A) || (bullet->bulletType == 0x0C)) {
						if (((u32)D_80052A8C % 3) == 0) {
							CreateSmokePuffEffect((s16)bullet->unk0, (s16)bullet->unk4, (s16)bullet->unk8, bullet->unk2E, 2);
						}
					} else if (bullet->bulletType == 0x5B) {
						CreateSmokePuffEffect((s16)bullet->unk0, (s16)bullet->unk4, (s16)bullet->unk8, bullet->unk2E, 1);
					} else {
						CreateSmokePuffEffect((s16)bullet->unk0, (s16)bullet->unk4, (s16)bullet->unk8, bullet->unk2E, 0);
					}
				}

				if (sparkType == 0x80) {
					const ProjectileTrailColors *trail = (bullet->bulletType == MOD_ICE_COMET_WEAPON) ? &iceTrailColors : &D_80140B44_14FAF4[bullet->bulletType - 0x54]; // Mod

					red = trail->bright.r;
					green = trail->bright.g;
					blue = trail->bright.b;
					trailRed = trail->trail.r;
					trailGreen = trail->trail.g;
					trailBlue = trail->trail.b;
					trailAlpha = trail->trailAlpha;
					endAlpha = trail->endAlpha;

					if ((D_80052A8C & 1) == 0) {
						red = (red + 0x96 > 0xFF) ? 0xFF : red + 0x96;
						green = (green + 0x96 > 0xFF) ? 0xFF : green + 0x96;
						blue = (blue + 0x96 > 0xFF) ? 0xFF : blue + 0x96;
						trailRed = (trailRed + 0x4B > 0xFF) ? 0xFF : trailRed + 0x4B;
						trailGreen = (trailGreen + 0x4B > 0xFF) ? 0xFF : trailGreen + 0x4B;
						trailBlue = (trailBlue + 0x4B > 0xFF) ? 0xFF : trailBlue + 0x4B;
					}

					vertexCursor->v.ob[0] = (s16)bullet->unk0;
					vertexCursor->v.ob[1] = (s16)bullet->unk4;
					vertexCursor->v.ob[2] = (s16)bullet->unk8;
					vertexCursor->v.flag = 0;
					vertexCursor->v.tc[0] = 0;
					vertexCursor->v.tc[1] = 0;
					vertexCursor->v.cn[0] = trailRed;
					vertexCursor->v.cn[1] = trailGreen;
					vertexCursor->v.cn[2] = trailBlue;
					vertexCursor->v.cn[3] = trailAlpha;
					vertexCursor++;

					vertexCursor->v.ob[0] = (s16)(bullet->unk0 + bullet->unk10);
					vertexCursor->v.ob[1] = (s16)(bullet->unk4 + bullet->unk14);
					vertexCursor->v.ob[2] = (s16)(bullet->unk8 + bullet->unk18F32);
					vertexCursor->v.flag = 0;
					vertexCursor->v.tc[0] = 0;
					vertexCursor->v.tc[1] = 0;
					vertexCursor->v.cn[0] = red;
					vertexCursor->v.cn[1] = green;
					vertexCursor->v.cn[2] = blue;
					vertexCursor->v.cn[3] = 0xFF;
					vertexCursor++;

					vertexCursor->v.ob[0] = (s16)bullet->unk0;
					vertexCursor->v.ob[1] = (s16)bullet->unk4;
					vertexCursor->v.ob[2] = (s16)bullet->unk8;
					vertexCursor->v.flag = 0;
					vertexCursor->v.tc[0] = 0;
					vertexCursor->v.tc[1] = 0;
					vertexCursor->v.cn[0] = trailRed;
					vertexCursor->v.cn[1] = trailRed;
					vertexCursor->v.cn[2] = trailRed;
					vertexCursor->v.cn[3] = endAlpha;
					vertexCursor++;

					vertexCursor->v.ob[0] = (s16)(bullet->unk0 + bullet->unk10);
					vertexCursor->v.ob[1] = (s16)(bullet->unk4 + bullet->unk14);
					vertexCursor->v.ob[2] = (s16)(bullet->unk8 + bullet->unk18F32);
					vertexCursor->v.flag = 0;
					vertexCursor->v.tc[0] = 0;
					vertexCursor->v.tc[1] = 0;
					vertexCursor->v.cn[0] = trailRed;
					vertexCursor->v.cn[1] = trailGreen;
					vertexCursor->v.cn[2] = trailBlue;
					vertexCursor->v.cn[3] = trailAlpha;
					vertexCursor++;

					gDPPipeSync(D_8005BB30++);
					gSPVertex(D_8005BB30++, &vertexCursor[-4], 4, 0);
					gSPLineW3D(D_8005BB30++, 2, 3, 0xD, 0);
					gSPLineW3D(D_8005BB30++, 0, 1, 4, 0);
				} else if (sparkType != 0) {
					if ((weaponEntry->weaponFlags & 0x1000) == 0) {
						D_80052B40.unk0 = (s16)bullet->unk0 >> 2;
						D_80052B40.unk2 = (s16)bullet->unk4 >> 2;
						D_80052B40.unk4 = (s16)bullet->unk8 >> 2;

						if (weaponTable[bullet->bulletType].homingTurnRate != 0) {
							D_80052B48.unk0 = 0x4000 - bullet->unk10S16;
							D_80052B48.unk4 = -Atan2s(bullet->unk14S16, bullet->unk12S16);
							D_80052B48.unk2 = 0;
						} else {
							D_80052B48.unk0 = bullet->unk1C_u8 << 8;
							D_80052B48.unk2 = bullet->unk1D_u8 << 8;
							D_80052B48.unk4 = 0;
						}

						func_800039D0_45D0(&D_80052B40, &D_80052B48,
							((bullet->bulletType == MOD_FIREWORK_WEAPON) || (bullet->bulletType == MOD_PLASMA_ROCKET_WEAPON)) ? &smallRocketScale : &D_800311A0,
							matrixCursor);
						gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor), G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
						matrixCursor++;
						gSPDisplayList(displayListCursor++, D_80140AD8_14FA88[sparkType]);
					}
				}

				lightFlags = weaponEntry->lightFlags;
				if (lightFlags != 0) {
					paletteIndex = lightFlags & 7;
					lightFlags &= ~7;
					lightColor = &D_80140B7C_14FB2C[paletteIndex];
					color[0] = (lightColor->r * (u8)lightFlags) >> 9;
					color[1] = (lightColor->g * (u8)lightFlags) >> 9;
					color[2] = (lightColor->b * (u8)lightFlags) >> 9;
					pos[0] = (s16)bullet->unk0;
					pos[1] = (s16)bullet->unk8;
					func_800B2354_C1304(pos, color, 0x100, 0x258);
				}
			}
		}
	}

	if (((D_80159320 & 0x40) != 0) && (gameplayMode == GAMEPLAY_MODE_NORMAL) && (currentLevel == LEVEL_JAVA) && func_800A2A88_B1A38()) {

		i = 0x17;
		do {
			vertexCursor->v.ob[0] = D_8015FA40[i].x;
			vertexCursor->v.ob[1] = D_8015FA40[i].y;
			vertexCursor->v.ob[2] = D_8015FA40[i].z;
			vertexCursor->v.flag = 0;
			vertexCursor->v.tc[0] = 0;
			vertexCursor->v.tc[1] = 0;

			alpha = 0x80 - (i << 2);
			vertexCursor->v.cn[0] = alpha;
			vertexCursor->v.cn[1] = alpha;
			vertexCursor->v.cn[2] = alpha;
			vertexCursor->v.cn[3] = 0x40;
			vertexCursor++;
		} while (i--);

		gSPVertex(D_8005BB30++, &vertexCursor[-24], 24, 0);
		point = &D_8015FA40[2];
		i = 0x16;
		do {
			if ((point[0].x != 0x7FFF) && (point[-1].x != 0x7FFF)) {
				gSPLineW3D(D_8005BB30++, i, i + 1, 4, 0);
			}
			point++;
		} while (i--);
	}

	gDPPipeSync(displayListCursor++);
	gDPSetCombineMode(displayListCursor++, G_CC_PRIMITIVE, G_CC_PRIMITIVE);

	{
		for (i = 0; i < 8; i++) {
			if (D_8015F9F8[i][3] != 0) {
				s32 fade;
				s32 invFade;
				s32 scale;

				fade = (D_8015F9F8[i][3] * 64) - 1;
				invFade = 0xFF - fade;
				scale = fade * 3;
				fadeVec.unk0 = scale;
				fadeVec.unk2 = scale;
				fadeVec.unk4 = scale;

				gDPSetPrimColor(displayListCursor++, 0, 0, 0xFF, invFade, invFade, invFade);

				func_800039D0_45D0((Unk80052B40 *)D_8015F9F8[i], NULL, &fadeVec, matrixCursor);
				gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor), G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
				matrixCursor++;
				gSPDisplayList(displayListCursor++, &D_50332A0);
				gSPPopMatrix(displayListCursor++, G_MTX_MODELVIEW);
			}
		}
	}

	gSPSetGeometryMode(displayListCursor++, G_FOG | G_LIGHTING);
	gSPTexture(displayListCursor++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_OFF);
	gDPPipeSync(displayListCursor++);
	gDPSetRenderMode(displayListCursor++, AA_EN | Z_CMP | Z_UPD | IM_RD | CVG_DST_CLAMP | ZMODE_INTER | ALPHA_CVG_SEL | GBL_c1(G_BL_CLR_FOG, G_BL_A_SHADE, G_BL_CLR_MEM, G_BL_A_MEM), AA_EN | Z_CMP | Z_UPD | IM_RD | CVG_DST_CLAMP | ZMODE_INTER | ALPHA_CVG_SEL | G_RM_NOOP2);
	gDPSetAlphaCompare(displayListCursor++, G_AC_NONE);
}

void func_80125C48_134BF8(s16 arg0, s16 arg1, s16 arg2) {
	s32 index;

	index = D_80140AC8_14FA78;
	D_8015F9F8[index][0] = arg0;
	D_8015F9F8[index][1] = arg1;
	D_8015F9F8[index][2] = arg2;
	D_8015F9F8[index][3] = 4;
	D_80140AC8_14FA78 = index + 1;
	if (D_80140AC8_14FA78 == 8) {
		D_80140AC8_14FA78 = 0;
	}
}

void func_80125CA0_134C50(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
	s32 unused0;
	s32 unused1;
	s32 sp2C;
	s32 sp28;
	s32 temp_t0;
	s32 temp_v1;
	s32 unused2;
	s16 sp3A;

	temp_v1 = arg3 - arg0;
	temp_t0 = arg5 - arg2;
	sp2C = temp_v1;
	sp28 = temp_t0;
	sp3A = Atan2s((f32) temp_t0, (f32) temp_v1);

	func_800D951C_E84CC(D_D03E780, (s16) arg0, (s16) arg1, (s16) arg2, sp3A, 0,
		Atan2s(sqrtf((f32) ((sp2C * (0,sp2C)) + (sp28 * sp28))), (f32) -(arg4 - arg1)),	1);
}

/* Slots of D_80259D90 with unk0 >= 0xE, highest first, the order func_80125D70_134D20 and
 * CheckVehicleCollision visit them in. The full scan reads one cache line per slot (150 slots of 0x50 bytes), so it now
 * runs once per sceneryScanGeneration and later calls walk this list. The table shares
 * memory with the other gameplay overlays, which only run between outdoor frames, and
 * both counters start unequal whenever this overlay is loaded. */
s32 sceneryScanGeneration = 1;
static s32 sceneryListGeneration = 0;
s32 sceneryListCount = 0;
u8 sceneryList[0x96] = { 0 };

/* Bring sceneryList up to date. */
void RefreshSceneryList(void) {
	s32 i, count;

	if (sceneryListGeneration != sceneryScanGeneration) {
		count = 0;
		for (i = 0x96; i--;) {
			if (D_80259D90[i].unk0 >= 0xE) {
				sceneryList[count++] = i;
			}
		}
		sceneryListCount = count;
		sceneryListGeneration = sceneryScanGeneration;
	}
}

Unk80259D90 *func_80125D70_134D20(s16 arg0, s16 arg1, s16 arg2, s32 *arg3, s32 *arg4, s32 *arg5, f32 *arg6) {

	s32 var_v0_2;
	s32 found;
	s32 temp_s1;
	Unk80259D90 *spD0;
	f32 spCC;
	f32 temp_f2;
	f32 spC4;
	s16 i;
	s16 temp_a0;
	s16 temp_v0;
	s16 temp_v1;
	s16 *temp_s2;
	s32 var_s4;
	s32 var_s5;
	f32 temp_f0;
	f32 temp_f20;
	f32 temp_f22;
	f32 var_f2;
	f32 var_f30;

	spD0 = NULL;
	var_s4 = *arg3;
	var_s5 = *arg5;
	found = 0;
	temp_s1 = SquareS16((s16)(arg0 - var_s4));
	var_f30 = sqrtf((f32)(SquareS16((s16)(arg2 - var_s5)) + temp_s1));

	RefreshSceneryList();
	for (i = 0; i < sceneryListCount; i++) {
		Unk80259D90 *temp_s0 = &D_80259D90[sceneryList[i]];
		{
			spD0 = temp_s0;
			temp_f20 = (f32)arg0;
			temp_f22 = (f32)arg2;

			if (func_8010EF40_11DEF0((f32)temp_s0->unk10, (f32)temp_s0->unk14, (f32)temp_s0->unk30, (f32)temp_s0->unk34,
				temp_f20, temp_f22, (f32)var_s4, (f32)var_s5, &spCC, &spC4) != 0) {
				temp_s1 = SquareS16((s16)(s32)(temp_f20 - spCC));
				temp_f0 = sqrtf((f32)(SquareS16((s16)(s32)(temp_f22 - spC4)) + temp_s1));

				if (temp_f0 < var_f30) {
					temp_f2 = temp_f0 / var_f30;
					*arg6 = temp_f2;


					temp_f22 = ((f32)temp_f2 * (f32)(((Vec3i *)arg4)->x - arg1)) + (f32)arg1;

					if (temp_s0->unk22 < temp_s0->unk42) {
						var_v0_2 = temp_s0->unk22;
					} else {
						var_v0_2 = temp_s0->unk42;
					}

					if ((f32)var_v0_2 <= temp_f22) {
						temp_v0 = temp_s0->unk32;
						temp_v1 = temp_s0->unk12;
						if (temp_v0 < temp_v1) {
							temp_s1 = temp_v1;
						} else {
							temp_s1 = temp_v0;
						}

						if (temp_f22 <= (f32)temp_s1) {
							temp_s2 = (s16 *)func_80011F90_12B90(temp_s0->unk8);

							if (temp_s0->unk30 == temp_s0->unk10) {
								var_f2 = spC4;
							} else {
								var_f2 = spCC;
							}

							temp_f2 = (f32)((f64)var_f2 * 0.00390625);

							temp_f20 = (f32)((f64)((s16 (*)[2][6])D_8013BB14_14AAC4)[currentLevel - 1][temp_s0->unk0 - 14][3]
								* (-(temp_f2 - (f32)(s32)temp_f2) * 32.0));
							temp_s1 = (s16)(temp_s0->unk22 - temp_s0->unk12);
							temp_f2 = (f32)(((f64)(temp_f22 - (f32)(GetTerrainHeightFixed((s16)(s32)spCC, (s16)(s32)spC4) >> 8))
								* (32.0 / (f64)temp_s1)) + 31.0);

							if (((temp_f2 >= 0.0f) || ((f64)temp_f2 <= 31.0))
								&& (temp_s2[(s16)((((s16)temp_f2 << 5) - ((s16)temp_f20 & 0x1F)) + 0x1F)] & 1)) {
								var_f30 = temp_f0;
								var_s4 = (s32)spCC;
								var_s5 = (s32)spC4; found = 1;
							}
						}
					}
				}
			}
		}
	}

	if (found != 0) {
		temp_s1 = SquareS16((s16)(arg0 - *arg3));
		*arg6 = var_f30 / sqrtf((f32)(SquareS16((s16)(arg2 - *arg5)) + temp_s1));
		return spD0;
	}

	return NULL;
}

// AI - Steps a fixed-point segment from (arg0,arg1,arg2) toward (*arg3,*arg4,*arg5), shortening it with func_80125D70_134D20 and checking GetTerrainHeightFixed terrain
s32 func_80126268_135218(s16 arg0, s16 arg1, s16 arg2, s32 *arg3, s32 *arg4, s32 *arg5, s32 arg6, s32 arg7) {
	s32 xFixed;
	s32 yFixed;
	s32 zFixed;
	s32 stepCount;

	/* Reuse the delta slots for hit coordinates after computing the steps. */
	union {
		s32 dx;
		s16 *hitY;
	} savedDx;
	union {
		s32 dy;
		s16 *hitZ;
	} savedDy;
	s32 stepX;
	s32 stepY;
	s32 stepZ;
	s32 dz;

	s32 mapY;
	s16 groundY;
	s32 tileX;
	s32 buildingIdx;
	s32 tileZ;
	Unk80259D90 *surface;

	BuildingInstance *building;
	s16 prevTileX;
	s16 prevTileZ;
	s8 pad; /* Preserve the IDO stack layout. */
	s16 maxBuildingY;
	f32 hitScale;

	xFixed = arg0 << 8;
	yFixed = arg1 << 8;
	zFixed = arg2 << 8;
	prevTileX = -0x8000;
	prevTileZ = -0x8000;
	D_8015F9D0.unkC = 0;
	building = NULL;

	savedDx.dx = *arg3 - arg0;
	savedDy.dy = *arg4 - arg1;
	dz = *arg5 - arg2;

	if ((arg6 & 2) == 0) {
		surface = func_80125D70_134D20(arg0, arg1, arg2, arg3, arg4, arg5, &hitScale);
		if (surface != NULL) {
			D_8015F9D0.unkC = (s32)surface;
			savedDx.dx = savedDx.dx * hitScale;
			savedDy.dy = savedDy.dy * hitScale;
			dz = dz * hitScale;
			*arg3 = arg0 + savedDx.dx;
			*arg4 = arg1 + savedDy.dy;
			*arg5 = arg2 + dz;
		}
	}

	if ((savedDx.dx == 0) && (dz == 0)) {
		stepCount = BH_ABS(savedDy.dy) >> arg7;
		stepX = 0;
		stepZ = 0;
		stepY = (-savedDy.dy > 0 ? -0x100 : 0x100) << arg7;
	} else if (BH_ABS(savedDx.dx) > BH_ABS(dz)) {
		if ((stepCount = BH_ABS(savedDx.dx) >> arg7) != 0) {
			stepX = (-savedDx.dx > 0 ? -0x100 : 0x100) << arg7;
			stepY = (savedDy.dy << 8) / stepCount;
			stepZ = (dz << 8) / stepCount;
		}
	} else {
		if ((stepCount = BH_ABS(dz) >> arg7) != 0) {
			stepX = (savedDx.dx << 8) / stepCount;
			stepY = (savedDy.dy << 8) / stepCount;
			stepZ = (-dz > 0 ? -0x100 : 0x100) << arg7;
		}
	}

	if (D_801591A8 != 0) {
		D_80158FE8 = NULL;
	}

	for (; stepCount--;) {
		xFixed += stepX;
		yFixed += stepY;
		zFixed += stepZ;

		tileX = xFixed >> 8;
		tileZ = zFixed >> 8;
		mapY = GetTerrainHeightFixed((s16)tileX, (s16)tileZ) >> 8;
		groundY = mapY;
		savedDy.hitZ = &D_8015F9D0.unk4;
		savedDx.hitY = &D_8015F9D0.unk2;

		if ((yFixed >> 8) < (s16)mapY) {
			*arg3 = tileX;
			*arg4 = groundY;
			*arg5 = zFixed >> 8;
			D_8015F9D0.unk8 = 1;
			return 1;
		}

		if ((arg6 & 4) == 0) {
			s32 collisionIdx = func_8012E114_13D0C4((s16)tileX, (s16)(yFixed >> 8), (s16)(zFixed >> 8));
			if (collisionIdx != -1) {
				D_8015F9D0.unk0 = tileX;
				*arg3 = D_8015F9D0.position[0];
				*savedDx.hitY = yFixed >> 8;
				*arg4 = D_8015F9D0.position[1];
				*savedDy.hitZ = zFixed >> 8;
				*arg5 = D_8015F9D0.position[2];
				if (D_8015FAD0[collisionIdx].unk24 == (void (*)(s32, s16))func_8012E1F8_13D1A8) {
					D_8015F9D0.unk8 = 6;
				} else {
					D_8015F9D0.unk8 = 0xE;
				}
				D_8015F9D0.unkC = collisionIdx;
				return 4;
			}
		}

		func_8011DE60_12CE10(1);
		if ((prevTileZ == ((zFixed >> 8) >> 8)) && (prevTileX == (tileX >> 8))) {
			if (building != NULL) {
				func_8011DE6C_12CE1C((s16)tileX, (s16)(zFixed >> 8), &maxBuildingY, (s16)buildingIdx);
			}
		} else {
			buildingIdx = func_8011E6FC_12D6AC((s16)tileX, (s16)tileZ, &maxBuildingY);
			if (buildingIdx != -1) {
				building = &buildingInstances[buildingIdx];
			} else {
				building = NULL;
			}
			prevTileX = tileX >> 8;
			prevTileZ = tileZ >> 8;
		}
		func_8011DE60_12CE10(0);

		if ((building != NULL) && (building->yCoord < (yFixed >> 8)) && ((yFixed >> 8) < maxBuildingY)) {
			if (D_801591A8 != 0) {
				D_80158FE8 = building;
			}
			D_8015F9D0.unk0 = tileX;
			*arg3 = D_8015F9D0.position[0];
			*savedDx.hitY = yFixed >> 8;
			*arg4 = D_8015F9D0.position[1];
			*savedDy.hitZ = zFixed >> 8;
			*arg5 = D_8015F9D0.position[2];
			D_8015F9D0.unk8 = 3;
			D_8015F9D0.unkC = buildingIdx;
			return 3;
		}

		if (((arg6 & 1) != 0) && ((yFixed >> 8) < waterLevel)) {
			*arg3 = tileX;
			*arg4 = waterLevel;
			*arg5 = tileZ;
			D_8015F9D0.unk8 = 2;
			return 2;
		}
	}

	if (D_8015F9D0.unkC != 0) {
		D_8015F9D0.position[0] = *arg3;
		D_8015F9D0.position[1] = *arg4;
		D_8015F9D0.position[2] = *arg5;
		D_8015F9D0.unk8 = 0xD;

		return 5;
	}

	return 0;
}

// US func_80126990_135940 (src: GUESS, high)
// EU func_801269C0_1364A0
u64 SquareU64(u64 value) {
	return __ll_mul(value, value);
}

// US func_801269BC_13596C (src: GUESS, medium)
// EU func_801269EC_1364CC
s32 GetSquaredDistanceToLine(s64 arg0, s64 arg1, s64 arg2, s64 arg3, s64 arg4, s64 arg5) {
	s64 denom;

	denom = SquareU64(arg2 - arg0) + SquareU64(arg3 - arg1);

	if (denom == 0) {
		return (s32)(__ll_mul(arg4 - arg0, arg4 - arg0) + __ll_mul(arg5 - arg1, arg5 - arg1));
	}

	return (s32)__ll_div((s64)SquareU64((arg5 - arg1) * (arg2 - arg0) - (arg4 - arg0) * (arg3 - arg1)), denom);
}

void func_80126B80_135B30(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 *arg4, s32 *arg5, s32 *arg6) {
	s32 vehicleCount;
	s32 x = arg1;
	s32 z = arg3;
	s32 distSqBest;
	s32 lineDist;
	s32 lineDistBest;
	s32 scratch;
	f32 interp;
	f32 objDist;
	s16 minX;
	s16 maxX;
	s16 minZ;
	s16 maxZ;
	f32 bestDistF;
	s32 exactHit;
	s32 ax;
	s32 y = arg2;
	s32 absX;
	f32 pathDistSq;
	s32 dx;
	s32 shadowX;
	s32 shadowY;
	s32 shadowZ;
	union { VehicleInstance *vehicle; AlienInstance *alien; } entity;
	union { VehicleType *vehicle; AlienType *alien; s32 radius; } data;
	s32 objThreshold;
	s32 dy;
	s32 dz;
	union { Unk8015F9D0 *pointer; s32 bits; } hit;
	s16 hitX;
	s16 hitZ;
	s32 hitCoordinate;
	s32 absZ;

	arg2 = y; distSqBest = 0x7FFFFFFF;

	if (x < *arg4) {
		minX = (s16)(x - 0xC8);
		maxX = (s16)(*arg4 + 0xC8);
	} else {
		minX = (s16)(*arg4 - 0xC8);
		maxX = (s16)(x + 0xC8);
	}

	if (z < *arg6) {
		minZ = (s16)(z - 0xC8);
		maxZ = (s16)(*arg6 + 0xC8);
	} else {
		minZ = (s16)(*arg6 - 0xC8);
		maxZ = (s16)(z + 0xC8);
	}

	if (D_801591A8 != 0) {
		D_80158FE4 = NULL;
		D_80158FEC = NULL;
		D_80158FF0 = 0;
	}

	dx = (x - *arg4) >> 2;
	y = (arg2 - *arg5) >> 2;
	dz = (z - *arg6) >> 2;
	pathDistSq = (f32)((dx * dx) + (y * y) + (dz * dz));

	if (pathDistSq == 0.0f) {
		return;
	}

	if (pathDistSq) {} /* Preserve the alien cursor spill slot. */
	exactHit = 0;

	if ((currentLevel != LEVEL_COMET) || (arg0 != D_80052B34)) {
		scratch = D_80158FD8;
		vehicleCount = scratch;
		if (vehicleCount) {} /* Preserve the counter register allocation. */
		if (scratch--) {
			vehicleCount = scratch;
			do {
				entity.vehicle = &vehicleInstances[D_80158E80[vehicleCount]];
				hit.pointer = &CollisionHitRecord;
				data.vehicle = &vehicleTypes[entity.vehicle->typeIndex];
				if ((entity.vehicle == arg0) || (entity.vehicle->positionX < minX) || (entity.vehicle->positionX > maxX) || (entity.vehicle->positionZ < minZ) || (entity.vehicle->positionZ > maxZ)) { continue; }
					if (dx == 0 && dz == 0) {
						if ((entity.vehicle->positionY + data.vehicle->height) >= *arg5) {
							UpdateVehicleCornerOffsets(entity.vehicle);
							if (func_8010CF7C_11BF2C((s16)x, (s16)z) != 0) {
								hit.bits += x * 0;
								hit.pointer->unk0 = (s16)x;
								hitCoordinate = (u16)(entity.vehicle->positionY + data.vehicle->height);
								/* Keep the stores on one line for IDO scheduling. */
								if (1) {} CollisionHitRecord.unk2 = hitCoordinate; hit.pointer->unk4 = (s16)z; exactHit = 1; bestDistF = (f32)distSqBest;
							} else { continue; }
						} else { continue; }
					} else {
					lineDist = GetSquaredDistanceToLine(arg1, arg3, *arg4, *arg6, entity.vehicle->positionX, entity.vehicle->positionZ);
					if (lineDist < data.vehicle->collisionRadiusSquared) {
						switch (data.vehicle->collisionType & 0xF) {
						case 0: {
							ax = x - *arg4;
							absZ = -ax;
							absX = (absZ < ax) ? ax : absZ;
							absX += absZ * 0; /* Keep the negated value live during register allocation. */
							scratch = z - *arg6;
							dy = (-scratch < scratch) ? scratch : -scratch;
							if (dy < absX) {
								scratch = GetSquaredDistanceToLine(arg1, arg2, *arg4, *arg5, entity.vehicle->positionX, entity.vehicle->positionY);
								if (data.vehicle->collisionRadiusSquared < scratch) continue;
							} else {
								scratch = GetSquaredDistanceToLine(arg3, arg2, *arg6, *arg5, entity.vehicle->positionZ, entity.vehicle->positionY);
								if (data.vehicle->collisionRadiusSquared < scratch) continue;
							}
							if (1) {}
							CollisionHitRecord.unk8 = 0;
							bestDistF = (f32)distSqBest;
							break;
						}
						case 1:
							dx = (x - entity.vehicle->positionX) >> 2;
							y = (arg2 - entity.vehicle->positionY) >> 2;
							dz = (z - entity.vehicle->positionZ) >> 2;
							scratch = (s32)(((f32)(*arg5 - arg2) * sqrtf((f32)((dx * dx) + (y * y) + (dz * dz)) / pathDistSq)) + (f32)arg2);
							y = entity.vehicle->positionY;
							if ((scratch < y) || (scratch > (s32)y + data.vehicle->height)) continue;
							CollisionHitRecord.unk8 = 0;
							bestDistF = (f32)distSqBest;
							break;
						case 2:
							hitX = (s16)*arg4;
							hitZ = (s16)*arg6;
							if (func_8010D4EC_11C49C((s16)x, (s16)z, &hitX, &hitZ, entity.vehicle) == 0) continue;
							dx = (x - hitX) >> 2;
							dz = (z - hitZ) >> 2;
							scratch = (s32)(((f32)(*arg5 - arg2) * sqrtf((f32)((dx * dx) + (dz * dz)) / pathDistSq)) + (f32)arg2);
							y = entity.vehicle->positionY;
							if ((scratch < y) || (scratch > (s32)y + data.vehicle->height)) continue;
							CollisionHitRecord.unk0 = hitX;
							hit.bits += x * 0;
							dy = hitZ;
							CollisionHitRecord.unk2 = (s16)scratch;
							bestDistF = (f32)(distSqBest | (dy & 0));
							hit.pointer->unk4 = dy;
							exactHit = 1 + (x * 0);
							break;
						default:
							bestDistF = (f32)distSqBest;
						}

					} else { continue; }
				}

				dx = (x - entity.vehicle->positionX) >> 2;
				y = (arg2 - entity.vehicle->positionY) >> 2;
				dz = (z - entity.vehicle->positionZ) >> 2;
				objDist = (dx * dx) + (y * y) + (dz * dz);
				if (objDist < bestDistF) {
					lineDistBest = lineDist;
					if (D_801591A8 != 0) D_80158FE4 = entity.vehicle;
					objThreshold = data.vehicle->collisionRadiusSquared;
					distSqBest = objDist;

					if (CollisionHitRecord.unk8 == 0) {
						CollisionHitRecord.unk0 = entity.vehicle->positionX;
						CollisionHitRecord.unk2 = entity.vehicle->positionY;
						hitCoordinate = entity.vehicle->positionZ;
						exactHit = 0;
						CollisionHitRecord.unk4 = (u32)hitCoordinate & 0x7FFFFFFFU; /* Keep the signed load in the temporary register. */
					}
					CollisionHitRecord.vehicle = entity.vehicle;
					CollisionHitRecord.unk8 = 5;
				}
			} while (vehicleCount--);
		}
	}

	vehicleCount = 0xFE + (x * 0); if (vehicleCount) {} /* Preserve the countdown register. */ entity.alien = &alienInstances[0xFE];
	do {
		if (ALIEN_SLOT_USED(vehicleCount) && (arg0 != entity.alien) && (func_8012235C_13130C((Unk8004D0F8 *)entity.alien) != 0)
			&& ((func_80122320_1312D0((s32)entity.alien) == 0) || (func_80122320_1312D0((s32)arg0) == 0))
			&& (entity.alien->positionX >= minX) && (entity.alien->positionX <= maxX) && (entity.alien->positionZ >= minZ) && (entity.alien->positionZ <= maxZ)) {
			data.alien = &alienTypes[entity.alien->typeIndex];
			lineDist = GetSquaredDistanceToLine(arg1, arg3, *arg4, *arg6, entity.alien->positionX, entity.alien->positionZ);
			if (lineDist < data.alien->collisionRadiusSquared) {
				if ((data.alien->collisionFlags & 0xF) == 0) {
					ax = x - *arg4;
					dy = (-ax < ax) ? ax : -ax;
					scratch = z - *arg6;
					absZ = (-scratch < scratch) ? scratch : -scratch;
					if (absZ < dy) {
						scratch = GetSquaredDistanceToLine(arg1, arg2, *arg4, *arg5, entity.alien->positionX, entity.alien->positionY);
					} else {
						scratch = GetSquaredDistanceToLine(arg3, arg2, *arg6, *arg5, entity.alien->positionZ, entity.alien->positionY);
					}
					if (data.alien->collisionRadiusSquared < scratch) {
						continue;
					}
				}
				dx = (x - entity.alien->positionX) >> 2;
					y = (arg2 - entity.alien->positionY) >> 2;
				dz = (z - entity.alien->positionZ) >> 2;
				if ((data.alien->collisionFlags & 0xF) == 1) {
					ax = (s32)(((f32)(*arg5 - arg2)
						* sqrtf((f32)((dx * dx) + (y * y) + (dz * dz)) / pathDistSq)) + (f32)arg2);
					hitCoordinate = entity.alien->positionY;
					if ((data.alien->collisionFlags & 0x10) != 0) {
						hitCoordinate -= data.alien->collisionHeight;
					}
					if ((ax < (hitCoordinate - 0x14)) || (ax > (entity.alien->positionY + data.alien->collisionHeight + 0x14))) {
						continue;
					}
				}
				objDist = (dx * dx) + (y * y) + (dz * dz);
				if (objDist < (f32)distSqBest) {
					if (D_801591A8 != 0) {
						D_80158FEC = entity.alien;
						D_80158FE4 = NULL;
					}
					objThreshold = data.alien->collisionRadiusSquared;
					lineDistBest = lineDist;
					distSqBest = objDist;
					D_8015F9D0.unk0 = entity.alien->positionX; if (1) {}
					D_8015F9D0.unk2 = entity.alien->positionY; if (1) {}
					D_8015F9D0.unk4 = entity.alien->positionZ;
					D_8015F9D0.unkC = (s32)entity.alien;
					CollisionHitRecord.unk8 = 7;
					if ((scratch = data.alien->armourIndex) != -1) {
						Unk80147090Entry_8012B26C *entry;
						entry = &armourTable[scratch];
						func_80128428_1373D8(entity.alien, entry->x, entry->y, entry->z, &shadowX, &shadowY, &shadowZ);
						data.radius = entry->radius * entry->radius;
						objDist = GetSquaredDistanceToLine(arg1, arg3, *arg4, *arg6, shadowX, shadowZ);
						if (objDist < (f32)data.radius) {
							ax = x - *arg4;
							dy = (-ax < ax) ? ax : -ax;
							scratch = z - *arg6;
							absZ = (-scratch < scratch) ? scratch : -scratch;
							if (absZ < dy) {
								scratch = GetSquaredDistanceToLine(arg1, arg2, *arg4, *arg5, shadowX, shadowY);
							} else {
								scratch = GetSquaredDistanceToLine(arg3, arg2, *arg6, *arg5, shadowZ, shadowY);
							}
							if (scratch < data.radius) {
								dx = (arg1 - shadowX) >> 2;
								dy = (arg2 - shadowY) >> 2;
								dz = (z - shadowZ) >> 2;
								if (((dx * dx) + (dy * dy) + (dz * dz)) < distSqBest) {
									if (D_801591A8 != 0) {
										D_80158FF0 = (s32)entity.alien;
									}
									CollisionHitRecord.unk8 = 8;
								}
							}
						}
					}
				}
			}
		}

	} while (entity.alien--, vehicleCount--);

	if ((distSqBest != 0x7FFFFFFF) && (exactHit == 0)) {
		dx = (x - CollisionHitRecord.unk0) >> 2;
		y = (arg2 - CollisionHitRecord.unk2) >> 2;
		dz = (z - CollisionHitRecord.unk4) >> 2;
		interp = (f32)((dx * dx) + (y * y) + (dz * dz) - (lineDistBest >> 4));

		dx = (x - *arg4) >> 2;
		y = (arg2 - *arg5) >> 2;
		dz = (z - *arg6) >> 2;

		if (interp < 10.0f) {
			bestDistF = 1.0f;
		} else {
			bestDistF = sqrtf(interp / (f32)((dx * dx) + (y * y) + (dz * dz)));
		}

		((Unk8015F9D0 *)(u32)&CollisionHitRecord)->unk0 = (s16)((f32)x - ((f32)(dx * 4) * bestDistF));
		((Unk8015F9D0 *)(u32)&CollisionHitRecord)->unk2 = (s16)((f32)arg2 - ((f32)(y * 4) * bestDistF));
		((Unk8015F9D0 *)(u32)&CollisionHitRecord)->unk4 = (s16)((f32)z - ((f32)(dz * 4) * bestDistF));

		if (interp > 10.0f) {
			interp = sqrtf((f32)((objThreshold - lineDistBest) >> 4) / interp);
			hit.bits = (s32)&CollisionHitRecord; if (hit.bits) {}
			ax = CollisionHitRecord.unk0; y = CollisionHitRecord.unk4;
			hit.pointer->unk0 = (s16)((f32)ax + ((f32)(x - ax) * interp));
			hit.pointer->unk4 = (s16)((f32)y + ((f32)(z - y) * interp));
		}
	}

	if (distSqBest != 0x7FFFFFFF) {
		*arg4 = CollisionHitRecord.unk0;
		*arg5 = CollisionHitRecord.unk2;
		*arg6 = CollisionHitRecord.unk4;
	}
}

s32 func_80127C08_136BB8(void *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6, s32 *arg7) {
	s32 sp3C;
	s32 sp38;
	s32 sp34;
	s32 result;
	u8 sp2F;

	sp3C = arg4;
	sp38 = arg5;
	sp34 = arg6;
	*arg7 = 0;
	result = func_80126268_135218(arg1, arg2, arg3, &sp3C, &sp38, &sp34, 0, 5);
	if (result != 0) {
		return result;
	}

	sp3C = arg4;
	sp38 = arg5;
	sp34 = arg6;
	if (ClipLineToShieldWalls(arg1, arg2, arg3, &sp3C, &sp38, &sp34, &sp2F) != 0) {
		return 8;
	}

	D_8015F9D0.unk8 = 0;
	sp3C = arg4;
	sp38 = arg5;
	sp34 = arg6;
	func_80126B80_135B30(arg0, arg1, arg2, arg3, &sp3C, &sp38, &sp34);
	switch (D_8015F9D0.unk8) {
		case 5:
			*arg7 = D_8015F9D0.unkC;
			return 6;

		case 7:
		case 8:
			*arg7 = D_8015F9D0.unkC;
			return 7;
	}

	return 0;
}

void func_80127D88_136D38(BuildingInstance *arg0, VehicleInstance *arg1, s16 arg2, s16 arg3, s16 arg4, s32 arg5, s32 arg6, s32 arg7) {
	u8 sp3B[5];
	u8 pad[8];
	s32 varT0;

	D_8015F9D0.unkC = 0;
	D_8015F9D0.unk0 = arg5;
	D_8015F9D0.unk2 = arg6;
	D_8015F9D0.unk4 = arg7;
	D_8015F9D0.unk8 = 0xA;

	if (ClipLineToShieldWalls(arg2, arg3, arg4, &arg5, &arg6, &arg7, &sp3B[-5]) != 0) {
		D_8015F9D0.unk10 = sp3B[-5];
		D_8015F9D0.unk0 = arg5;
		D_8015F9D0.unk2 = arg6;
		D_8015F9D0.unk4 = arg7;
		D_8015F9D0.unk8 = 9;
	}

	D_8015F9D0.unk0 = arg5;
	D_8015F9D0.unk2 = arg6;
	D_8015F9D0.unk4 = arg7;
	if (((arg5 - arg2) | (arg6 - arg3) | (arg7 - arg4)) == 0) {
		D_8015F9D0.unk8 = 0xB;
		return;
	}

	if ((((s32) arg0->packedFlags >> 8) & 1) == 0) {
		varT0 = 1;
	} else {
		varT0 = 0;
	}

	func_80126268_135218(arg2, arg3, arg4, &arg5, &arg6, &arg7, varT0, arg1->entityKind == -2 ? 5 : 7);

	D_8015F9D0.unk0 = arg5;
	D_8015F9D0.unk2 = arg6;
	D_8015F9D0.unk4 = arg7;
	if (((arg5 - arg2) | (arg6 - arg3) | (arg7 - arg4)) == 0) {
		D_8015F9D0.unk8 = 0xB;
		return;
	}

	func_80126B80_135B30(arg1, arg2, arg3, arg4, &arg5, &arg6, &arg7);
}

void func_80128288_137238(VehicleInstance *arg0, s16 arg1, s16 arg2, s16 arg3)
{
	s16 value;
	value = arg3 / ((vehicleTypes[arg0->typeIndex].mass >> 6) + 1);
	if (arg0->typeIndex == VEHICLE_ADAM)
	{
		value = value >> 2;
	}
	if (value >= 0x41)
	{
		value = 0x40;
	}
	func_80102DDC_111D8C(arg0, arg1, arg2, value);

	arg0->pitchVelocity = -(((f32)coss((s16)((arg0->facing - arg1) + 0x7FFF))) * (1.0 / 32768.0)) * (value << 8);
	arg0->rollVelocity = -(((f32)sins((s16)((arg0->facing - arg1) + 0x7FFF))) * (1.0 / 32768.0)) * (value << 8);
	arg0->flags |= 1;
}

void func_80128428_1373D8(AlienInstance *arg0, s16 arg1, s16 arg2, s16 arg3, s32 *arg4, s32 *arg5, s32 *arg6) {
	s16 sp38[3];
	s16 sp30[3];
	s32 sp24[3];

	sp38[0] = arg1;
	sp38[1] = arg2;
	sp38[2] = arg3;

	sp30[0] = 0x4000 - arg0->facing;
	sp30[1] = -arg0->roll;
	sp30[2] = arg0->pitch;

	if (((s8*)&arg0->rootJointIndex)[1] != -2) {
		sp30[1] += arg0->rollOffset;
		sp30[2] += arg0->pitchOffset;
	}

	func_800044D4_50D4(sp38, sp24, sp30);

	*arg4 = sp24[0] + arg0->positionX;
	*arg5 = sp24[1] + arg0->positionY;
	*arg6 = sp24[2] + arg0->positionZ;
}

void func_80128504_1374B4(AlienInstance *arg0, s32 arg1, s32 *arg2, s32 *arg3, s32 *arg4) {
	AlienType *type;
	f32 x;
	f32 y;
	f32 z;

	type = func_800FAFB8_109F68((VehicleInstance *)arg0);
	if (arg1 == 0) {
		if (D_801591A8 == 0 && currentLevel == LEVEL_SIBERIA && arg0->typeIndex == VEHICLE_SIBERIA_SKORPION_RAV) {
			x = (f32)((func_800038E0_44E0() % 8) * 5 - 0x14);
		} else {
			x = (f32)type->gun1X;
		}
		y = (f32)type->gun1Y;
		z = (f32)type->gun1Z;
	} else {
		x = (f32)type->gun2X;
		y = (f32)type->gun2Y;
		z = (f32)type->gun2Z;
	}
	func_80128428_1373D8(arg0, (s16)(s32)x, (s16)(s32)y, (s16)(s32)z, arg2, arg3, arg4);
}

void func_80128650_137600(Projectile *arg0, s32 arg1) {
	const WeaponType *building;
	VehicleInstance *vehicle;
	AlienInstance *alien;
	BuildingInstance *instance;
	AlienType *alienType;
	s32 i;
	s32 absX;
	s16 floorY;
	s32 absY;
	s32 iteration;
	f32 *motion;
	s32 instId;
	s32 y;
	u8 *activeList;

building = &weaponTable[arg0->bulletType]; iteration = 0;

	i = 0x17; do {
		absX = i; D_8015FA40[i].x = 0x7FFF; i -= 1;
	} while (absX != 0);

	D_80159320 |= 0x40;
	D_80158FEC = NULL;
	D_80158FE8 = NULL;
	D_80158FE4 = NULL;
	motion = arg0->motion;
	for (;; iteration++) {
		if (arg0->unkC < 1.0) {
			motion[0] += 0.05;
		}

		if ((iteration >> 1) < 0x18) {
			D_8015FA40[iteration >> 1].x = (s16)(s32)arg0->unk0;
			D_8015FA40[iteration >> 1].y = (s16)(s32)arg0->unk4;
			D_8015FA40[iteration >> 1].z = (s16)(s32)arg0->unk8;
		}

		arg0->unk0 += motion[1] * motion[0];
		arg0->unk4 += motion[2] * motion[0];
		arg0->unk8 += motion[3] * motion[0];
		arg0->unk14 -= 3.0f;
		if (arg0->unk14 > 100.0f) {
			arg0->unk14 = 100.0f;
		}

		floorY = (s16)(GetTerrainHeightFixed((s16)(s32)arg0->unk0, (s16)(s32)arg0->unk8) >> 8);
		if (arg0->unk4 < floorY) {
			arg0->unk4 = floorY;
			D_8015F9D0.unk8 = 1;
			break;
		}

		if (!(((building->packedFlags) >> 8) & 1) && (arg0->unk4 < waterLevel)) {
			arg0->unk4 = waterLevel;
			D_8015F9D0.unk8 = 2;
			break;
		}

		if ((((building->packedFlags) >> 8) & 0x200) && ((f32)waterLevel < arg0->unk4)) {
			arg0->unk4 = waterLevel;
			D_8015F9D0.unk8 = 0xC;
			break;
		}

		if (IsPositionOutsideCurrentStageShieldWall((s32)arg0->unk0, (s32)arg0->unk8, 0) != 0) {
			D_8015F9D0.unk8 = 6;
			break;
		}

		instId = func_8012E114_13D0C4((s16)(s32)arg0->unk0, (s16)(s32)arg0->unk4, (s16)(s32)arg0->unk8);
		if (instId != -1) {
			if (D_8015FAD0[instId].unk24 == (void (*)(s32, s16))func_8012E1F8_13D1A8) {
				D_8015F9D0.unk8 = 6;
			} else {
				D_8015F9D0.unk8 = 0xE;
			}
			D_8015F9D0.unkC = instId;
			break;
		}

		 i = D_80158FD8; absX = i; i -= 1;
		if (absX != 0) {
			activeList = &D_80158E80[i];
			do {
				vehicle = &vehicleInstances[*activeList];
				absY = SquareS16((s16)(s32)((f32)vehicle->positionY - arg0->unk4));
				absX = SquareS16((s16)(s32)((f32)vehicle->positionX - arg0->unk0));
				if ((SquareS16((s16)(s32)((f32)vehicle->positionZ - arg0->unk8)) + absX + absY) < vehicleTypes[vehicle->typeIndex].collisionRadiusSquared) {
					if ((s32)vehicle != arg0->unk24) {
						D_8015F9D0.unk8 = 5;
						D_80158FE4 = vehicle;
						goto end_simulation;
					}
				}
				activeList--; absX = i; i -= 1;
			} while (absX != 0);
		}

		instId = func_8011E6FC_12D6AC((s16)(s32)arg0->unk0, (s16)(s32)arg0->unk8, &floorY);
		if (instId != -1) {
			instance = &buildingInstances[instId]; y = (s32)arg0->unk4;
			if ((instance->yCoord < y) && (y < floorY)) {
				if (D_801591A8 != 0) {
					D_80158FE8 = instance;
				}
				D_8015F9D0.unk8 = 3;
				break;
			}
		}
		 alien = &alienInstances[0xFE]; i = 0xFE; do {
			if (func_8012235C_13130C((Unk8004D0F8 *)alien) != 0) {
				alienType = &alienTypes[alien->typeIndex];
				absY = SquareS16((s16)(s32)((f32)alien->positionY - arg0->unk4));
				absX = SquareS16((s16)(s32)((f32)alien->positionX - arg0->unk0));
				if ((SquareS16((s16)(s32)((f32)alien->positionZ - arg0->unk8)) + absX + absY) < alienType->collisionRadiusSquared) {
					if (((s32)alien != arg0->unk24) && ((f32)alien->positionY < arg0->unk4) && (arg0->unk4 < (f32)(alien->positionY + alienType->collisionHeight))) {
						D_8015F9D0.unk8 = 7;
						D_80158FEC = alien;
						goto end_simulation;
					}
				}
			}
			absX = i; alien--; i -= 1;
		} while (absX != 0);

	}

end_simulation:
	D_8015F9D0.unk0 = (s16)(s32)arg0->unk0;
	D_8015F9D0.unk2 = (s16)(s32)arg0->unk4;
	D_8015F9D0.unk4 = (s16)(s32)arg0->unk8;

	if (arg1 != 0) {
		D_80159220[0] = (s16)(s32)arg0->unk0;
		D_80159220[1] = (s16)(s32)arg0->unk4;
		D_80159220[2] = (s16)(s32)arg0->unk8;
		D_80159226 = (s16)iteration;
	}

	func_801238DC_13288C((s16)(arg0 - D_8015EB90));
}

/* sqrtf has no memory side effects. */
#pragma sgi_no_side_effects(sqrtf)
void func_80128E48_137DF8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
	s32 endStep;
	s32 midpoint;
	u8 upperStackPadding[8]; /* Keep the length and direction spill slots. */
	f64 fade;
	f32 length;
	f32 dirX;
	f32 dirY;
	f32 dirZ;
	s32 startStep;
	u8 lowerStackPadding[8]; /* Keep the half-delta spills at sp+0x30 through sp+0x28. */

	length = sqrtf((((arg3 - arg0) >> 1) * ((arg3 - arg0) >> 1))
	             + (((arg4 - arg1) >> 1) * ((arg4 - arg1) >> 1))
	             + (((arg5 - arg2) >> 1) * ((arg5 - arg2) >> 1))) * 2;
	if (length == 0.0f) {
		return;
	}

	dirX = ((arg3 - arg0) >> 1) / length;
	dirY = ((arg4 - arg1) >> 1) / length;
	dirZ = ((arg5 - arg2) >> 1) / length;

	startStep = ((func_800038E0_44E0() % 30) * length) / 100.0f;

	arg0 += dirX * startStep;
	arg1 += dirY * startStep;
	arg2 += dirZ * startStep;

	endStep = func_800038E0_44E0() % 30;
	endStep = (endStep * length) / 100.0f;

	/* Store the adjusted endpoint coordinates in their argument slots. */
	(&arg3)[0] = arg3 - dirX * endStep;
	(&arg4)[0] = arg4 - dirY * endStep;
	(&arg5)[0] = arg5 - dirZ * endStep;

	/* These comparisons reserve temporary registers without generating branches. */
	if (arg0 ^ arg1) {}
	if (arg1 ^ arg2) {}
	gDPSetRenderMode(D_8005BB30++, G_RM_AA_ZB_XLU_LINE, G_RM_NOOP2);
	gDPSetCycleType(D_8005BB30++, G_CYC_1CYCLE);
	gDPSetCombineMode(D_8005BB30++, G_CC_SHADE, G_CC_SHADE);
	gSPClearGeometryMode(D_8005BB30++, G_FOG);

	/* Start the third live range after mode setup to put the white color in t3. */
	if (arg2 ^ arg0) {}
	vertexCursor->v.ob[0] = arg0;
	vertexCursor->v.ob[1] = arg1;
	vertexCursor->v.ob[2] = arg2;
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = 0;
	vertexCursor->v.tc[1] = 0;
	vertexCursor->v.cn[0] = 0x6E;
	vertexCursor->v.cn[1] = 0xD2;
	vertexCursor->v.cn[2] = 0;
	vertexCursor->v.cn[3] = 0;
	vertexCursor++;

	fade = (length - startStep) - endStep;
	midpoint = (s32)(fade * 0.7);
	/* Reload the vertex cursor after advancing from the first vertex. */
	(*(Vtx * volatile *)&vertexCursor)->v.ob[0] = arg0 + dirX * midpoint;
	if (255) {}
	vertexCursor->v.ob[1] = arg1 + dirY * midpoint;
	vertexCursor->v.ob[2] = arg2 + dirZ * midpoint;
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = 0;
	vertexCursor->v.tc[1] = 0;
	vertexCursor->v.cn[0] = 255;
	vertexCursor->v.cn[1] = 255;
	vertexCursor->v.cn[2] = 0;
	vertexCursor->v.cn[3] = 0x96;
	vertexCursor++;

	vertexCursor->v.ob[0] = arg3;
	vertexCursor->v.ob[1] = arg4;
	vertexCursor->v.ob[2] = arg5;
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = 0;
	vertexCursor->v.tc[1] = 0;
	vertexCursor->v.cn[0] = 0x50;
	vertexCursor->v.cn[1] = 0x28;
	vertexCursor->v.cn[2] = 0;
	vertexCursor->v.cn[3] = 0;
	vertexCursor++;

	gDPPipeSync(D_8005BB30++);
	gSPVertex(D_8005BB30++, &vertexCursor[-3], 3, 0);
	gSPLine3D(D_8005BB30++, 0, 1, 0);
	if (arg0 ^ arg1) {}
	if (arg1 ^ arg2) {}
	if (arg2 ^ arg0) {}
	gSPLine3D(D_8005BB30++, 1, 2, 0);
}

Projectile *func_80129354_138304(EntityInstance *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
	union { EntityType *entity; const WeaponType *weapon; } data;
	s16 weaponType;
	s32 x;
	s32 y;
	s32 z;
	s32 dx;
	s32 dy;
	union { s32 spreadZ; Projectile *projectile; } value;
	s32 distance;
	s32 halfDistance;
	s32 i;
	s32 power;

	data.entity = func_800FAFB8_109F68((VehicleInstance *)arg0);
	if ((arg0->unk1E > 0) && (D_801591A8 == 0)) {
		return NULL;
	}

	if (arg1 == 0) {
		weaponType = data.entity->weapon1B;
	} else {
		weaponType = data.entity->weapon2B;
	}

	if ((arg0 == (EntityInstance *)D_80052B34) && (D_801591A8 == 0)) {
		if (aAmmunition[weaponSlots[inventorySelect]] > 0) {
			// Mod: the flamethrower fires every frame, so it uses one ammo every MOD_FLAMETHROWER_FRAMES_PER_AMMO shots
			if ((weaponSlots[inventorySelect] != MOD_FLAMETHROWER_ITEM) || (++flameAmmoFrames >= MOD_FLAMETHROWER_FRAMES_PER_AMMO)) {
				flameAmmoFrames = 0;
				aAmmunition[weaponSlots[inventorySelect]] -= 1;
			}
		} else if (aAmmunition[weaponSlots[inventorySelect]] != -0x8000) {
			return NULL;
		}
	}

	data.weapon = &weaponTable[weaponType];
	if (((weaponType == 2) || (weaponType == 0x6A) || (weaponType == MOD_PLASMA_SHOTGUN_WEAPON)) && (D_801591A8 == 0)) {
		power = data.weapon->baseDamage * 4;

		func_80128504_1374B4((AlienInstance *)arg0, arg1, &x, &y, &z);
		x = arg2 - x;
		y = arg3 - y;
		z = arg4 - z;
		distance = (s16)sqrtf((f32)((x * x) + (y * y) + (z * z)));
		distance /= 5;
		// Mod: aliens can fire this at point blank, where the spread below would divide by zero
		if (distance < 2) {
			distance = 2;
		}

		if (data.weapon == &D_80145C10_154BC0) {
			i = 5;
		} else if (weaponType == MOD_PLASMA_SHOTGUN_WEAPON) {
			i = MOD_PLASMA_SHOTGUN_PELLETS - 1; // and the one straight ahead below
			plasmaPellet = 0;
		} else {
			i = 9;
		}

		((WeaponType *)weaponTable)[2].weaponFlags &= ~0x20000;

		while (i--) {
			halfDistance = distance / 2;

			dx = (func_800038E0_44E0() % distance) - halfDistance;
			dy = (func_800038E0_44E0() % halfDistance) - (distance / 4);
			value.spreadZ = (func_800038E0_44E0() % distance) - halfDistance;

			arg0->unk1E = 0;
			func_80129864_138814(arg0, arg1, arg2 + dx, arg3 + dy, arg4 + value.spreadZ);

		}

		arg0->unk1E = 0;
		((WeaponType *)weaponTable)[2].weaponFlags |= 0x20000;
		value.projectile = func_80129864_138814(arg0, arg1, arg2, arg3, arg4);
	} else {
		power = data.weapon->baseDamage;
		value.projectile = func_80129864_138814(arg0, arg1, arg2, arg3, arg4);
	}

	if ((D_801591A8 == 0) && (arg0 == (EntityInstance *)D_80052B34)) {
		if (D_80052B34->typeIndex != VEHICLE_ADAM) {
			power /= 2;
		}

		if (data.weapon == &D_801465B8_155568) {
			func_80001144_1D44((u8)((power * 3) / 4 < 0xC8 ? (power * 3) / 4 : 0xC8), 5, (u8)(0x64 - (power / 16 > 0x50 ? 0x50 : power / 16)));
		} else {
			func_80001144_1D44((u8)(power * 3 < 0xC8 ? power * 3 : 0xC8), 5, (u8)(0x64 - (power / 4 > 0x50 ? 0x50 : power / 4)));
		}
	}

	return value.projectile;
}


Projectile *func_80129864_138814(EntityInstance *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
	EntityType *weaponData;
	WeaponType *entry;
	s16 spE6;
	f32 finalX;
	f32 finalY;
	f32 finalZ;
	f32 dx;
	f32 dy;
	f32 dz;
	s32 x;
	s32 y;
	s32 z;
	s16 hitX;
	s16 hitY;
	s16 hitZ;
	f32 scale;
	f32 len;
	s32 spAC;
	Projectile *spawned;
	s16 spawnPos[3];
	s32 sp9C;
	union { AlienType *alien; Projectile *result; } value;
	s32 angleX;
	s32 angleZ;
	s16 yaw;
	s16 pitch;
	s32 impactDamage;
	s16 effectPos[3];
	u8 rgb[3];
	s32 tx;
	s32 tz;
	s32 dist2;
	s32 dist;
	f32 normX;
	f32 normZ;

	weaponData = func_800FAFB8_109F68((VehicleInstance *)arg0);
	sp9C = D_80052AD0;

	if (D_801591A8 != 0) {
		D_80159320 &= ~0x40;
	}

	if (arg1 == 0) {
		spE6 = weaponData->weapon1;
	} else {
		spE6 = weaponData->weapon2;
	}

	if ((D_801591A8 == 0) && (arg0->unk1E > 0)) {
		return NULL;
	}

	if ((arg0 == (EntityInstance *)D_80052B34) && (D_8014F7F0 != 0)) {
		entry = &weaponTable[16];
	} else {
		entry = &weaponTable[spE6];
	}

	if (entry == weaponTable) {
		return NULL;
	}

	func_80128504_1374B4(((AlienInstance *)arg0), arg1, &x, &y, &z);
	hitX = x - arg0->posX;
	hitY = y - arg0->posY;
	hitZ = z - arg0->posZ;

	if (arg0 == (EntityInstance *)D_80052B34) {
		if ((y < waterLevel) && ((((s32)entry->packedFlags >> 8) & 1) == 0)) {
			D_80159320 |= 0x10000;
			return NULL;
		}
		D_80159320 &= ~0x10000;
	}

	if (D_801591A8 == 0) {
		if (spE6 == 0x39) {
			spawnPos[0] = (s16)arg2;
			spawnPos[1] = (s16)(arg3 + 0x700);
			spawnPos[2] = (s16)arg4;
			spawned = func_801226F8_1316A8((VehicleInstance *)spawnPos, entry, 0, 0, 0, 0.0f, 0.0f, 0.0f);
			if (spawned != NULL) {
				spawned->unk28 = 0x64;
			}
			return NULL;
		}

		arg0->unk1E = entry->fireCooldown;
		if (arg0 == (EntityInstance *)D_80052B34) {
			if (entry->fireCooldown < 0x1E) {
				D_801591C0 = entry->fireCooldown;
			} else {
				D_801591C0 = 0x1E;
			}
		}

		if (func_800703B0_7F360((s16)x, (s16)z) != 0) {
			// Mod: one firing sound for all of the plasma shotgun's pellets
			if ((entry->fireSoundId != 0) && (entry->fireSoundId < 0x7E) && ((spE6 != MOD_PLASMA_SHOTGUN_WEAPON) || (plasmaPellet == 0))) {
				func_80137130_1460E0(0, entry->fireSoundId, (s16)x, (s16)y, (s16)z);
			}
		}

		if (entry->fireSoundId >= 0x7E) {
			func_80137130_1460E0((s32)entry, entry->fireSoundId, (s16)x, (s16)y, (s16)z);
		}
	}

	if ((entry->packedFlags >> 8) & 0x4000) {
		arg2 = x;
		arg3 = 0;
		arg4 = z;
	} else {
		dx = arg2 - x;
		dy = arg3 - y;
		dz = arg4 - z;
		len = (dx * dx) + (dy * dy) + (dz * dz);
		if (len < 100.0f) {
			return NULL;
		}

		len = sqrtf(len);
		if ((u16)entry->range >= 0xBB9) {
			scale = 3000.0f / len;
		} else {
			scale = (f32)(u16)entry->range / len;
		}

		dx *= scale;
		dy *= scale;
		dz *= scale;
		arg2 = (f32)x + dx;
		arg3 = (f32)y + dy;
		arg4 = (f32)z + dz;

	}

	if (((entry->packedFlags >> 8) & 6) && (entry->spread != 0) && (D_801591A8 == 0)) {
		arg2 += (func_800038E0_44E0() % entry->spread) - (entry->spread >> 1);
		arg3 += (func_800038E0_44E0() % entry->spread) - (entry->spread >> 1);
		arg4 += (func_800038E0_44E0() % entry->spread) - (entry->spread >> 1);
	}

	// Mod: the player's flamethrower aims the flame stream along the shot instead of firing a bullet.
	if ((spE6 == MOD_FLAMETHROWER_WEAPON) && (D_801591A8 == 0) && (arg0 == (EntityInstance *)D_80052B34)) {
		FireFlamethrower(x, y, z, arg2 - x, arg3 - y, arg4 - z, (u16)entry->range);
		return NULL;
	}

	if ((arg0 == (EntityInstance *)D_80052B34) && (entry == &weaponTable[20])) {
		func_800EABE0_F9B90(((AlienInstance *)arg0));
	}

	if (D_801591A8 == 0) {
		if (spE6 == 0x4B) {
			CreateTntBurningWickAndExplosionEffect((s16)x, (s16)y, (s16)z, 0x96);
			return NULL;
		}

		if ((spE6 == 0x6B) || (spE6 == 0x6E)) {
			func_80124170_133120(arg0->posX, arg0->posY, arg0->posZ, entry->baseDamage, entry->blastRadius, ((AlienInstance *)arg0));
			if (spE6 == 0x6B) {
				CreateResonatorEffect(arg0->posX, arg0->posY, arg0->posZ);
				return NULL;
			}
			func_800D9F60_E8F10((VehicleInstance *)arg0 - vehicleInstances);
			return NULL;
		}

		if ((entry->packedFlags >> 8) & 0x100000) {
			CreateColoredLightningWithContactSparkEffect((s16)x, (s16)y, (s16)z, D_8015F9D0.unk0, D_8015F9D0.unk2, D_8015F9D0.unk4);
			func_801372B4_146264((s16)x, (s16)y, (s16)z, 7);

		} else if ((entry == &weaponTable[56]) || (entry == &weaponTable[112]) || (spE6 == MOD_MONOPEDE_MACHINE_GUN_WEAPON)) {
			func_800DE9B8_ED968((s16)x, (s16)y, (s16)z, 0x64);

		} else if ((entry == &weaponTable[93]) || (entry == &weaponTable[32]) ||
				   (entry == &weaponTable[33]) || (entry == &weaponTable[34]) ||
				   (entry == &weaponTable[35]) || (spE6 == MOD_FROST_SPINNER_WEAPON)) {
			func_800DE9B8_ED968((s16)x, (s16)y, (s16)z, 0xC8);

		} else if ((entry == &weaponTable[104]) || (entry == &weaponTable[102])) {
			func_800DE9B8_ED968((s16)x, (s16)y, (s16)z, 0xFF);
			func_800DEA08_ED9B8((s16)x, (s16)y, (s16)z, 0x46, 0xA, 8, 0x1E, 0x64, 0xFF, 0xFF, 0xFF);

		} else if (spE6 == 0x67) {
			func_80125CA0_134C50(x, y, z, arg2, arg3, arg4);

		} else if ((spE6 == 0x2F) || (spE6 == 0x30) || (spE6 == 0x33) || (spE6 == MOD_PLASMA_ROCKET_WEAPON)) {
			func_800DF9C8_EE978((s16)x, (s16)y, (s16)z, (spE6 == MOD_PLASMA_ROCKET_WEAPON) ? 0x13 : 0x3C, 0, 0);

		} else if (spE6 == 0x24) {
			func_800DF9C8_EE978((s16)x, (s16)y, (s16)z, 4, 0, 0);

		}

		if ((entry->packedFlags >> 8) & 0x8000) {
			func_80125C48_134BF8((s16)x, (s16)y, (s16)z);

		}

		if (((entry->packedFlags >> 8) & 0x20000) && (D_80052B34->typeIndex == VEHICLE_ADAM)) {
			func_800DE9B8_ED968((s16)x, (s16)y, (s16)z, 0x32);
		}
	}

	if (((entry->packedFlags >> 8) & 6) || ((D_801591A8 != 0) && !((entry->packedFlags >> 8) & 8))) {

		func_80127D88_136D38((BuildingInstance *)entry, (VehicleInstance *)arg0, (s16)x, (s16)y, (s16)z, arg2, arg3, arg4);
		if (D_801591A8 != 0) {
			D_801591F8 = D_8015F9D0;
			return NULL;
		}

		if (spE6 == MOD_PLASMA_SHOTGUN_WEAPON) { // Mod
			ModCreatePlasmaBolt(x, y, z, D_8015F9D0.unk0, D_8015F9D0.unk2, D_8015F9D0.unk4, plasmaPellet, D_8015F9D0.unk8 != 0xA);
			plasmaPellet++;
		} else if ((entry->packedFlags >> 8) & 0x80) {
			if ((spE6 != 0x2B) && (spE6 != 0x2C) && (spE6 != 0x4F)) {
				tx = D_8015F9D0.unk0 - x;
				tz = D_8015F9D0.unk4 - z;
				dist2 = (tx * tx) + (tz * tz);
				if (dist2 == 0) {
					normZ = 0.0f;
					normX = 0.0f;
				} else {
					dist = (s32)sqrtf((f32)dist2);
					if (dist == 0) {
						normZ = 0.0f;
						normX = 0.0f;
					} else {
						normX = (f32)tx / (f32)dist;
						normZ = (f32)tz / (f32)dist;
					}
				}

				if ((spE6 == 0xD) || (spE6 == 0xE) || (spE6 == MOD_PISTOL_LASER_WEAPON)) {
					CreateDirectionalSparksEffect((s16)x, (s16)y, (s16)z, (s8)(s32)(normX * 127.0f), 0x7F,
										(s8)(s32)(normZ * 127.0f), 0x28, 0xA0, 0xA, 6, 0xFF, 0x73, 0x96);
					func_800DEA08_ED9B8((s16)x, (s16)y, (s16)z, 0x28, 0xA, 8, 0x1E, 0x64, 0xC8, 0x50, 0x64);
				}

				if ((spE6 == 0xF) || (spE6 == 0x10) || (spE6 == MOD_RIFLE_LASER_WEAPON)) {
					CreateDirectionalSparksEffect((s16)x, (s16)y, (s16)z, (s8)(s32)(normX * 127.0f), 0x7F,
										(s8)(s32)(normZ * 127.0f), 0x28, 0xA0, 0xA, 6, 0xFF, 0xFF, 0x96);
					func_800DEA08_ED9B8((s16)x, (s16)y, (s16)z, 0x28, 0xA, 8, 0x1E, 0x64, 0xFF, 0xFF, 0x96);
				}
			}

			switch (spE6) {
				case 0x62:
					func_800E52E8_F4298((s16)x, (s16)y, (s16)z, D_8015F9D0.unk0, D_8015F9D0.unk2, D_8015F9D0.unk4, 0);
					break;
				case 0xD:
				case 0xE:
				case MOD_PISTOL_LASER_WEAPON:
					func_800E52E8_F4298((s16)x, (s16)y, (s16)z, D_8015F9D0.unk0, D_8015F9D0.unk2, D_8015F9D0.unk4, 1);
					break;
				case 0xF:
				case 0x10:
				case MOD_RIFLE_LASER_WEAPON:
					func_800E52E8_F4298((s16)x, (s16)y, (s16)z, D_8015F9D0.unk0, D_8015F9D0.unk2, D_8015F9D0.unk4, 2);
					break;
				case 0x2B:
				case 0x2C: // Mod: the big alien bomb looks like the wee one
					func_800E5450_F4400((AlienInstance *)arg0, (s16)(entry->soundCooldownThreshold + 1));
					break;
				case 0x4F:
					func_800DEA08_ED9B8((s16)x, (s16)y, (s16)z, 0x1E, 0xA, 0, 0xF, 0x3C, 0xFF, 0xFF, 0);
					func_800E52E8_F4298((s16)x, (s16)y, (s16)z, D_8015F9D0.unk0, D_8015F9D0.unk2, D_8015F9D0.unk4, 4);
					break;

			}
		} else if ((entry->packedFlags >> 8) & 0x40000) {
			CreateLightningEffect((s16)x, (s16)y, (s16)z, D_8015F9D0.unk0, D_8015F9D0.unk2, D_8015F9D0.unk4, 3);
		} else if (((entry->packedFlags >> 8) & 6) && (spE6 != 0x67) && (func_800038E0_44E0() % 4)) {
			func_80128E48_137DF8(x, y, z, D_8015F9D0.unk0, D_8015F9D0.unk2, D_8015F9D0.unk4);
		}

		if (D_8015F9D0.unk8 == 0xA) {
			return NULL;
		}
		spAC = 0;
		if (((entry->packedFlags >> 8) & 4) != 0) {
			spAC = 7;
		}
		if (((entry->packedFlags >> 8) & 0x80) != 0) {
			spAC = 0xE;
		}
		angleX = x - D_8015F9D0.unk0;
		angleZ = z - D_8015F9D0.unk4;
		yaw = Atan2s((f32)angleX, (f32)angleZ) + 0x8000;
		pitch = Atan2s((f32)(y - D_8015F9D0.unk2), sqrtf((f32)(angleX * angleX + angleZ * angleZ))) - 0x4000;
		impactDamage = entry->baseDamage;
		switch (D_8015F9D0.unk8 - 2) {
			case 0:
				spAC++;
				if (((entry->packedFlags >> 8) & 0x40) != 0) {
					func_80137130_1460E0(0, 0xD4, D_8015F9D0.unk0, D_8015F9D0.unk2, D_8015F9D0.unk4);
				}
				break;
			case 1:
				spAC += 2;
				angleX = D_8015F9D0.objectIndex;
				if (func_8011BEA0_12AE50(angleX, impactDamage >> 7) != 0) {
					if (D_80158FE8 == &buildingInstances[angleX]) {
						D_8014ED48 = 8;
					}
				}
				break;
			case 4:
			case 12:
				spAC += 2;
				func_8012E204_13D1B4(D_8015F9D0.objectIndex, (s32)entry);
				break;
			case 11:
				spAC += 2;
				if (((entry->packedFlags >> 8) & 0x40) != 0) {
					func_80137130_1460E0(0, 0xD3, D_8015F9D0.unk0, D_8015F9D0.unk2, D_8015F9D0.unk4);
				}
				func_800794F8_884A8(D_8015F9D0.unkC, (s16)(s32)entry->baseDamage);
				break;
			case 3:
				spAC += 3;
				if ((entry != &weaponTable[70]) || (D_80052B34 != ((volatile Unk8015F9D0 *)&D_8015F9D0)->vehicle)) {
					func_80128288_137238(D_8015F9D0.vehicle, yaw, pitch, entry->impulseStrength);
					func_80124C40_133BF0(D_8015F9D0.entity, impactDamage, D_8015F9D0.unk0, D_8015F9D0.unk4);
				}
				if (((entry->packedFlags >> 8) & 0x40) != 0) {
					func_80137130_1460E0(0, 0xD3, D_8015F9D0.unk0, D_8015F9D0.unk2, D_8015F9D0.unk4);
				}
				break;
			case 6:
				impactDamage *= armourTable[alienTypes[D_8015F9D0.alien->typeIndex].armourIndex].damageScale;
				impactDamage >>= 8;
				D_8015F9D0.alien->flags |= ALIEN_FLAG_W;
				/* fall through */
			case 5:
				tx = D_8015F9D0.alien->typeIndex;
				value.alien = &alienTypes[tx];
				if ((value.alien->flags & 0x40000000) != 0) {
					func_80137130_1460E0(0, 0xD3, D_8015F9D0.unk0, D_8015F9D0.unk2, D_8015F9D0.unk4);
					spAC += 3;
				} else if (!((currentLevel != LEVEL_COMET) && ((value.alien == &D_80256750) || (value.alien == &D_802566E8))) && !(((D_8015F9D0.alien->flags & ALIEN_FLAG_INVINCIBLE) != 0) || (value.alien == &D_80256DD0))) {
					spAC += 6;
				} else {
					spAC = 0;
				}
				func_80124C40_133BF0(D_8015F9D0.entity, impactDamage, D_8015F9D0.unk0, D_8015F9D0.unk4);
				break;
			case 7:
				spAC += 4;
				if (D_8015F9D0.unk10 == 0xFF) {
					spAC = 0x1F;
				} else {
					spAC += D_8015F9D0.unk10;
				}
				break;
		}

		if (spE6 == 0x4F) {
			StartFireEffect(D_8015F9D0.unk0, D_8015F9D0.unk2, D_8015F9D0.unk4, 0x28, 5, 0xFF, 0xEE, 0);
			return NULL;
		}

		if (spE6 == 0x67) {
			StartFireEffect(D_8015F9D0.unk0, D_8015F9D0.unk2, D_8015F9D0.unk4, 0x78, 5, 0xFF, 0xEE, 0);
			effectPos[0] = D_8015F9D0.unk0;
			((volatile s16 *)effectPos)[2] = D_8015F9D0.unk4;
			rgb[0] = 0xFF;
			rgb[1] = 0xFF;
			rgb[2] = 0xFF;
			func_800B2354_C1304(effectPos, rgb, 0x100, 0x258);
			return NULL;
		}

		if ((entry == &weaponTable[16]) || (spE6 == MOD_RIFLE_LASER_WEAPON)) {
			StartFireEffect(D_8015F9D0.unk0, D_8015F9D0.unk2, D_8015F9D0.unk4, 0x64, 0x28, 0xFF, 0xEE, 0);
			spAC = 0x17;
		}

		if (entry == &weaponTable[15]) {
			spAC = 0x1F;
			func_800DF9C8_EE978(D_8015F9D0.unk0, D_8015F9D0.unk2, D_8015F9D0.unk4, 0x64, 0, 0);
		}

		if (entry == &weaponTable[90]) {
			spAC = 0x1D;
		}

		if ((entry == &weaponTable[43]) || (entry == &weaponTable[44])) {
			spAC = 0xE;
		}

		if ((entry == &weaponTable[56]) || (entry == &weaponTable[112]) || (spE6 == MOD_MONOPEDE_MACHINE_GUN_WEAPON)) {
			spAC = 0x1E;
		}

		func_80124170_133120(D_8015F9D0.unk0, D_8015F9D0.unk2, D_8015F9D0.unk4, entry->baseDamage, entry->blastRadius, NULL);
		if ((entry->packedFlags >> 8) & 0x40000) {
			CreateLightningWithImpactBubbleEffect(D_8015F9D0.unk0, D_8015F9D0.unk2, D_8015F9D0.unk4, 0xC8, 0x8C, 0x8C, 0xC8);
		} else if ((spE6 != MOD_PLASMA_SHOTGUN_WEAPON) || !(plasmaPellet & 3)) { // Mod: for 5 of the 20 pellets
			CreateExplosion(D_8015F9D0.unk0, D_8015F9D0.unk2, D_8015F9D0.unk4, spAC);
		}
		if ((sp9C != 0) && (D_80052AD0 == 0)) {
			D_80158F90 = &D_80158F84;
			D_80158F90[0] = arg0->posX;
			D_80158F90[1] = arg0->posY;
			D_80158F90[2] = arg0->posZ;
		}
		return NULL;
	}

	if ((((entry->packedFlags >> 8) & 6) == 0) || ((D_801591A8 != 0) && (((entry->packedFlags >> 8) & 8) != 0))) {

		finalX = arg2 - x;
		finalY = arg3 - y;
		finalZ = arg4 - z;
		len = sqrtf((finalX * finalX) + (finalZ * finalZ) + (finalY * finalY));
		// Mod: a melee weapon (range 1) fired as a projectile can aim a zero-length shot; 0 / 0 raises the FPU's
		// invalid operation exception and crashes, so skip the shot
		if (len == 0.0f) {
			return NULL;
		}
		scale = (f32)entry->projectileSpeed / len;
		len = finalX * scale;
		normX = finalY * scale;
		normZ = finalZ * scale;

		if (D_801591A8 != 0) {
			spawned = func_801226F8_1316A8(((VehicleInstance *)arg0), (WeaponType *)&weaponTable[20], hitX, hitY, hitZ, len, normX, normZ);
		} else {
			spawned = func_801226F8_1316A8(((VehicleInstance *)arg0), entry, hitX, hitY, hitZ, len, normX, normZ);
		}

		if (spawned == NULL) {
			return NULL;
		}

		if ((((s32)entry->packedFlags >> 8) & 0x800) != 0) {
			if (arg0 == (EntityInstance *)D_80052B34) {
				s16 c;

				c = coss((u16)(D_80052B34->facing - D_80052B2C->heading));
				spawned->unk10 = (f32)((((f64)(f32)coss((u16)(D_80159318 + 0xFA0)) * (1.0 / 32768.0)) * ((f64)(f32)c * (1.0 / 32768.0))) * (f64)entry->projectileSpeed);
				spawned->unk14 = (f32)((f64)(f32)sins((u16)(D_80159318 + 0x1770)) * (1.0 / 32768.0) * (f64)entry->projectileSpeed);
				c = sins((u16)(D_80052B34->facing - D_80052B2C->heading));
				spawned->unk18F32 = (f32)((((f64)(f32)coss((u16)(D_80159318 + 0xFA0)) * (1.0 / 32768.0)) * ((f64)(f32)c * (1.0 / 32768.0))) * (f64)entry->projectileSpeed);
			} else {
				spawned->unk10 = len;
				spawned->unk18F32 = normZ;
				dx = scale * 2000.0f;
				spawned->unk14 = normX + dx;
			}
		}

		if (D_801591A8 != 0) {
			func_80128650_137600(spawned, 0);
			D_801591F8 = D_8015F9D0;
			return NULL;
		}

		if (D_801591A8 != 0) {
			func_80128650_137600(spawned, 1);
			D_801591F8 = D_8015F9D0;
		}

		if (entry->homingTurnRate != 0) {
			value.result = spawned;
		} else {
			value.result = NULL;
		}
		return value.result;
	}
}


void func_8012B150_13A100(s32 arg0, s32 arg1, Vec3s *arg2, s32 arg3) {
	Projectile *result;

	result = func_80129354_138304(arg0, arg1, arg2->x, arg2->y, arg2->z);
	if (result != NULL) {
		result->unk18 = arg3;
	}
}

void func_8012B21C_13A1CC(void) {
	s32 i;

	i = D_8015F9E4;
	while (i--) {
		func_801238DC_13288C((s16)i);
	}
}

/* Mod: where the shots of Siberia's new aliens land. Explosions have 4 colours each. */
static void ModSiberiaWeaponImpact(s32 weapon, s16 x, s16 y, s16 z, s16 groundY)
{
	static u8 fireworkColors[3][4][3] = {
		{ { 0xFF, 0xFF, 0xC8 }, { 0xFF, 0x50, 0x50 }, { 0xC8, 0x1E, 0x32 }, { 0x64, 0x00, 0x14 } },
		{ { 0xFF, 0xFF, 0xC8 }, { 0x50, 0xFF, 0x78 }, { 0x1E, 0xC8, 0x50 }, { 0x00, 0x64, 0x28 } },
		{ { 0xFF, 0xFF, 0xC8 }, { 0xFF, 0xC8, 0x3C }, { 0xF0, 0x8C, 0x14 }, { 0x78, 0x3C, 0x00 } },
	};
	static u8 iceColors[4][3] = { { 0xFF, 0xFF, 0xFF }, { 0xC8, 0xF0, 0xFF }, { 0x82, 0xC8, 0xFF }, { 0x3C, 0x78, 0xC8 } };
	static u8 magmaColors[4][3] = { { 0xFF, 0xF0, 0x78 }, { 0xFF, 0x8C, 0x14 }, { 0xD2, 0x32, 0x00 }, { 0x50, 0x0A, 0x00 } };
	u8 *color;
	s32 row;

	switch (weapon) {
	case MOD_FIREWORK_WEAPON:
		row = func_800038E0_44E0() % 3;
		color = fireworkColors[row][1];
		func_800DF038_EDFE8(x, y + 5, z, 0x28, 0, (s8 *)fireworkColors[row]);
		CreateDirectionalSparksEffect(x, y + 10, z, 0, 0x7F, 0, 0x64, 0xFF, 0x18, 0x14, color[0], color[1], color[2]);
		break;
	case MOD_PLASMA_ROCKET_WEAPON:
		CreateLightningWithImpactBubbleEffect(x, y + 10, z, 0x50, 0x64, 0xFF, 0x64);
		CreateDirectionalSparksEffect(x, y + 10, z, 0, 0x7F, 0, 0x50, 0xFF, 0xC, 0xC, 0x8C, 0xFF, 0x8C);
		break;
	case MOD_FROST_SPINNER_WEAPON:
		CreateLightningWithImpactBubbleEffect(x, y + 10, z, 0xC8, 0xB4, 0xEB, 0xFF);
		CreateDirectionalSparksEffect(x, y + 10, z, 0, 0x7F, 0, 0x78, 0xFF, 0x20, 0x16, 0xDC, 0xF5, 0xFF);
		break;
	case MOD_ICE_COMET_WEAPON:
		func_800DF038_EDFE8(x, y + 5, z, 0x32, 0, (s8 *)iceColors);
		CreateDirectionalSparksEffect(x, y + 10, z, 0, 0x7F, 0, 0x5A, 0xFF, 0x14, 0x12, 0xDC, 0xF5, 0xFF);
		break;
	case MOD_MAGMA_BALL_WEAPON:
		func_800DF9C8_EE978(x, y + 5, z, 0xC8, 0, magmaColors);
		CreateDirectionalSparksEffect(x, y + 10, z, 0, 0x7F, 0, 0x78, 0xFF, 0x18, 0x18, 0xFF, 0x96, 0x1E);
		StartFireEffect(x, groundY, z, 0x78, 0x3C, 0xFF, 0x78, 0);
		break;
	}
}

void func_8012B26C_13A21C(void)
{
  s16 spawnPos[3];
  Projectile *projectile;
  Unk8015F790 *queueEntry;
  const WeaponType *entry;
  union
  {
    UnkProjectileCtrl_8012B26C *ctrl;
    VehicleType *vehicle;
    AlienType *alien;
    s32 random;
  } data;
  union
  {
    Vec3s *target;
    VehicleInstance *vehicle;
    AlienInstance *alien;
  } entity;
  s32 i;
  s32 index;
  s32 height;
  s16 turnSpeed;
  s16 turnDelta;
  s16 hitSlot;
  s16 deferredAlien;
  s16 spawnAngle;
  s16 cosValue;
  u16 count;
  s16 groundY;
  f32 travel;
  f32 step;
  f32 current;
  f32 desired;
  s32 alive;
  s32 distance;
  s32 deltaX;
  u32 nextIndex;
  s32 deltaZ;
  s16 hitAngleOrTop;
  u8 type;
  s32 pad; /* Preserve the original local block layout. */
  union { s32 s; u32 u; } randD;
  s32 randG;
  s32 burstCount;
  s32 buildingIdx;
  BuildingInstance *hitBuilding;
  s32 impactDamage;
  Unk80147090Entry_8012B26C *hitEntry;
  s32 weakX;
  s32 weakY;
  s32 weakZ;
  s32 randB;
  s32 previousX;
  s32 previousY;
  s32 previousZ;
  s32 currentX;
  s32 currentY;
  s32 currentZ;
  s32 threshold2;
  s32 lineDist;
  s32 ax;
  f32 hitRatio;
  s32 rayX;
  s32 rayY;
  s32 rayZ;
  s32 diff;
  s32 testY;
  s32 buildingY;
  Projectile *spawned;
  s32 historyIndex;
  if (D_8015F9EC != 0)
  {
    D_8015F9EC--;
  }
  func_8011DE60_12CE10(1);
  if (currentLevel == LEVEL_AMERICA)
  {
    ModUpdateBloodPools();
  }
  i = D_8015F9E4;
  if (i--)
  {
    nextIndex = i;
    do
    {
      if (nextIndex) {} /* Retain the next loop index as a register value. */
      projectile = &D_8015EB90[i];
      entry = &weaponTable[projectile->bulletType];
      data.ctrl = (UnkProjectileCtrl_8012B26C *) (&projectile->unkC);
      if (projectile->unk28 == 0)
      {
        continue;
      }
      alive = 1;
      deferredAlien = -1;
      previousX = projectile->unk0;
      previousY = projectile->unk4;
      previousZ = projectile->unk8;
      if (projectile->unk4 < ((f32) waterLevel))
      {
        if ((D_80052A8C & 1) == 0)
        {
          func_800D8FA0_E7F50(projectile->unk0, projectile->unk4, projectile->unk8);
        }
      }
      if ((turnSpeed = entry->homingTurnRate) != 0)
      {
        if ((f64) projectile->unkC < 1.0f)
        {
          data.ctrl->unk0 = (f32) (((f64) data.ctrl->unk0) + 0.1);
        }
        entity.target = data.ctrl->unkC.asPos;
        turnDelta = func_800F9C50_108C00(data.ctrl->unk4, Atan2s(projectile->unk0 - ((f32) entity.target->x), projectile->unk8 - ((f32) entity.target->z)));
        if (turnDelta > turnSpeed)
        {
          turnDelta = turnSpeed;
        }
        if (turnDelta < (-turnSpeed))
        {
          turnDelta = -turnSpeed;
        }
        data.ctrl->unk4 = (s16) (data.ctrl->unk4 + turnDelta);
        if (data.ctrl->unk0 >= 1.0)
        {
          distance = SquareS16((s16) (projectile->unk0 - entity.target->x)) + SquareS16((s16) (projectile->unk8 - entity.target->z));
          height = (GetTerrainHeightFixed((s16) projectile->unk0, (s16) projectile->unk8) >> 8) + 0x32;
          groundY = entity.target->y;
          if (groundY < height)
          {
            groundY = height;
          }
          travel = ((f32) ((s32) sqrtf((f32) distance))) / ((f32) data.ctrl->unk8);
          if (travel > 0.0f)
          {
            desired = (((f32) groundY) - projectile->unk4) / travel;
            current = (f32) projectile->unk12S16;
            step = (f32) ((u32) entry->verticalHomingStep);
            if ((current + step) <= desired)
            {
              projectile->unk12S16 = ((f32) projectile->unk12S16) + step;
            }
            else
              if (desired <= (current - step))
            {
              projectile->unk12S16 = ((f32) projectile->unk12S16) - step;
            }
            else
            {
              projectile->unk12S16 = desired;
            }
          }
        }
        if (D_8015EB90[i].unk0) {} if (D_8015EB90[i].unk8) {} /* Preserve X/Z/Y reload order. */
        deltaX = (s32) (((((f32) coss((u16) data.ctrl->unk4)) * (1.0 / 32768.0)) * data.ctrl->unk8) * data.ctrl->unk0);
        height = (s32) (((f32) data.ctrl->unk6) * data.ctrl->unk0);
        deltaZ = (s32) (((((f32) sins((u16) data.ctrl->unk4)) * (1.0 / 32768.0)) * data.ctrl->unk8) * data.ctrl->unk0);
      }
      else
      {
        if (projectile->unkC < 1.0)
        {
          data.ctrl->unk0 = (f32) (data.ctrl->unk0 + 0.05);
        }
        deltaX = (s32) (data.ctrl->motion[1] * data.ctrl->unk0);
        height = (s32) (data.ctrl->motion[2] * data.ctrl->unk0);
        deltaZ = (s32) (data.ctrl->motion[3] * data.ctrl->unk0);
      }
      current = (f32) deltaX;
      travel = (f32) height;
      desired = (f32) deltaZ;
      projectile->unk0 += current;
      projectile->unk4 += travel;
      projectile->unk8 += desired;
      if (projectile->bulletType == MOD_BLOOD_WEAPON)
      {
        ModUpdateBloodGob(projectile, previousX, previousY, previousZ);
      }
      projectile->unk28--;
      if (projectile->unk28 == 0)
      {
        alive = 0;
      }
      if (((weaponTable[projectile->bulletType].packedFlags >> 8) & 8) != 0)
      {
        projectile->unk14 -= 3.0f;
      }
      if (projectile->unk14 > 100.0f)
      {
        projectile->unk14 = 100.0f;
      }
      if ((f32) deltaX) {}
      groundY = (s16) (GetTerrainHeightFixed((s16) projectile->unk0, (s16) projectile->unk8) >> 8);
      if (projectile->unk4 < ((f32) groundY))
      {
        projectile->unk4 = (f32) groundY;
        alive = 0;
        if (((projectile->bulletType == 0x1D) || (projectile->bulletType == 0x1A)) && (D_801591A8 == 0))
        {
          CreateCrater((s16) (((s16) projectile->unk0) >> 8), (s16) (((s16) projectile->unk8) >> 8), 1);
          func_800DFBA8_EEB58((s16) projectile->unk0, (s16) projectile->unk4, (s16) projectile->unk8, 0xB4, 6);
        }
      }
      if (((alive != 0) && (((((s32) entry->packedFlags) >> 8) & 1) == 0)) && (projectile->unk4 < ((f32) waterLevel)))
      {
        alive = 0;
      }
      if (((alive != 0) && (((((s32) entry->packedFlags) >> 8) & 0x200) != 0)) && (((f32) waterLevel) < projectile->unk4))
      {
        projectile->unk4 = (f32) waterLevel;
      }
      impactDamage = entry->baseDamage;
      if (IsPositionOutsideCurrentStageShieldWall((s32) projectile->unk0, (s32) projectile->unk8, 0) != 0)
      {
        alive = 0;
      }
      {
        index = D_80158FD8;
        while (alive && (index--))
        {
          entity.vehicle = &vehicleInstances[D_80158E80[index]];
          if ((entity.vehicle->flags & VEHICLE_FLAG_INSIDE_PLAY_BOUNDS) != 0)
          {
            data.vehicle = &vehicleTypes[entity.vehicle->typeIndex];
            distance = SquareS16((s16) (entity.vehicle->positionX - projectile->unk0)) + SquareS16((s16) (entity.vehicle->positionZ - projectile->unk8));
            if ((data.vehicle->collisionType & 0xF) == 0)
            {
              distance += SquareS16((s16) (entity.vehicle->positionY - projectile->unk4));
            }
            if (((distance < data.vehicle->collisionRadiusSquared) && (entity.vehicle != ((VehicleInstance *) projectile->unk24))) && (((data.vehicle->collisionType & 0xF) != 2) || ((((!(projectile->unk4 < ((f32) entity.vehicle->positionY))) && (!(((f32) (entity.vehicle->positionY + data.vehicle->height)) < projectile->unk4))) && (((UpdateVehicleCornerOffsets(entity.vehicle), 1)) != 0)) && (func_8010CF7C_11BF2C((s16) projectile->unk0, (s16) projectile->unk8) != 0))))
            {
              hitAngleOrTop = (s16) (Atan2s(current, (f32) deltaZ) + 0x8000);
              alive = 0;
              func_80128288_137238(entity.vehicle, hitAngleOrTop, (s16) (Atan2s(travel, sqrtf((f32) ((deltaX * deltaX) + (deltaZ * deltaZ)))) + 0x4000), entry->impulseStrength);
              func_80124C40_133BF0((EntityInstance *) entity.vehicle, impactDamage, (s16) projectile->unk0, (s16) projectile->unk8);
              break;
            }
          }
        }

      }
      do
      {
        if (alive != 0)
        {
          if ((hitSlot = func_8012E114_13D0C4((s16) projectile->unk0, (s16) projectile->unk4, (s16) projectile->unk8)) != (-1))
          {
            if (D_8015FAD0[hitSlot].unk2C != 0xA)
            {
              func_8012E204_13D1B4(hitSlot, (s32) entry);
            }
            if (D_8015FAD0[hitSlot].unk2C == 0xD)
            {
              break;
            }
            alive = 0;
          }
        }
        if (alive != 0)
        {
          buildingIdx = func_8011E6FC_12D6AC((s16) projectile->unk0, (s16) projectile->unk8, &hitAngleOrTop);
          if (buildingIdx != (-1))
          {
            height = projectile->unk4;
            hitBuilding = &buildingInstances[buildingIdx];
            if (((buildingIdx != (-1)) && (hitBuilding->yCoord < height)) && (height < hitAngleOrTop))
            {
              alive = 0;
              if ((hitBuilding == D_80158FE8) && (func_8011BEA0_12AE50(buildingIdx, impactDamage >> 7) != 0))
              {
                D_8014ED48 = 8;
              }
            }
          }
        }
        if (alive != 0)
        {
          rayX = projectile->unk0;
          rayY = projectile->unk4;
          rayZ = projectile->unk8;
          lineDist = rayX - previousX;
          currentX = rayY - previousY;
          currentZ = rayZ - previousZ;
          if (func_80125D70_134D20(previousX, previousY, previousZ, &rayX, &rayY, &rayZ, &hitRatio) != 0)
          {
            alive = 0;
            lineDist = ((f32) lineDist) * hitRatio;
            currentX = ((f32) currentX) * hitRatio;
            currentZ = ((f32) currentZ) * hitRatio;
            projectile->unk0 = previousX + lineDist;
            projectile->unk4 = previousY + currentX;
            projectile->unk8 = previousZ + currentZ;
          }
        }
      }
      while (0);
      {
        index = 0xFF;
        while (alive && (index--))
        {
          if (!ALIEN_SLOT_USED(index))
          {
            continue;
          }
          entity.alien = &alienInstances[index];
          if ((((void *) projectile->unk24) == ((void *) entity.alien)) || (func_8012235C_13130C((Unk8004D0F8 *) entity.alien) == 0))
          {
            continue;
          }
          if ((func_80122320_1312D0(projectile->unk24) != 0) && (func_80122320_1312D0((s32) entity.alien) != 0))
          {
            continue;
          }
          data.alien = &alienTypes[entity.alien->typeIndex];
          distance = SquareS16((s16) (entity.alien->positionX - projectile->unk0)) + SquareS16((s16) (entity.alien->positionZ - projectile->unk8));
          if ((data.alien->collisionFlags & 0xF) == 0)
          {
            distance += SquareS16((s16) (entity.alien->positionY - projectile->unk4));
          }
          testY = entity.alien->positionY;
          if ((data.alien->collisionFlags & 0x10) != 0)
          {
            testY -= data.alien->collisionHeight;
          }
          if (((distance < data.alien->collisionRadiusSquared) && (((f32) testY) < projectile->unk4)) && (projectile->unk4 < ((f32) (entity.alien->positionY + data.alien->collisionHeight))))
          {
            type = entity.alien->typeIndex;
            if (((type >= ALIEN_BOSS) && (type < ALIEN_MENTAL_HCU)) && (((entity.alien->flags & ALIEN_FLAG_INVINCIBLE) != 0) || (D_80140AC4_14FA74 == &alienInstances[index])))
            {
              deferredAlien = index;
              continue;
            }
            alive = 0;
            deferredAlien = -1;
            if (data.alien->armourIndex != (-1))
            {
              height = data.alien->armourIndex;
              hitEntry = &armourTable[height];
              func_80128428_1373D8(entity.alien, armourTable[height].x, armourTable[height].y, armourTable[height].z, &weakX, &weakY, &weakZ);
              currentX = projectile->unk0;
              threshold2 = hitEntry->radius * hitEntry->radius;
              currentY = projectile->unk4;
              currentZ = projectile->unk8;
              if (GetSquaredDistanceToLine(previousX, previousZ, currentX, currentZ, weakX, weakZ) < threshold2)
              {
                diff = previousX - currentX;
                if ((-diff) < diff)
                {
                  ax = diff;
                }
                else
                {
                  ax = -diff;
                }
                diff = previousZ - currentZ;
                if ((-diff) < diff)
                {
                  lineDist = diff;
                }
                else
                {
                  lineDist = -diff;
                }
                if (lineDist < ax)
                {
                  lineDist = GetSquaredDistanceToLine(previousX, previousY, currentX, currentY, weakX, weakY);
                }
                else
                {
                  lineDist = GetSquaredDistanceToLine(previousZ, previousY, currentZ, currentY, weakZ, weakY);
                }
                if (lineDist < threshold2)
                {
                  impactDamage *= armourTable[alienTypes[entity.alien->typeIndex].armourIndex].damageScale;
                  impactDamage >>= 8;
                  entity.alien->flags |= ALIEN_FLAG_W;
                }
              }
            }
            func_80124C40_133BF0((EntityInstance *) entity.alien, impactDamage, (s16) projectile->unk0, (s16) projectile->unk8);
            break;
          }
        }

      }
      if (deferredAlien != (-1))
      {
        func_80124C40_133BF0((EntityInstance *) &alienInstances[deferredAlien], 0, (s16) projectile->unk0, (s16) projectile->unk8);
        alive = 0;
      }
      if (alive == 0)
      {
        func_80124170_133120((s16) projectile->unk0, groundY, (s16) projectile->unk8, entry->baseDamage, entry->blastRadius, NULL);
        if (((((s32) entry->packedFlags) >> 8) & 0x400) == 0)
        {
          switch (projectile->bulletType)
          {
            case 0x39:
              CreateCrater((s16) (((s16) projectile->unk0) >> 8), (s16) (((s16) projectile->unk8) >> 8), 1);
              break;

            case 0x0C:

            case 0x14:
              CreateExplosion((s16) projectile->unk0, (s16) projectile->unk4, (s16) projectile->unk8, 0x17);
              break;

            case 0x2A:
              CreateExplosion((s16) projectile->unk0, (s16) projectile->unk4, (s16) projectile->unk8, 0x16);
              break;

            case 0x19:
              func_800DF9C8_EE978((s16) projectile->unk0, (s16) projectile->unk4, (s16) projectile->unk8, 0xC8, 0, NULL);
              break;

            case 0x12:
              CreateExplosion((s16) projectile->unk0, (s16) projectile->unk4, (s16) projectile->unk8, 0);
              break;

            case 0x54:

            case 0x55:

            case 0x56:

            case 0x57:
              CreateExplosion((s16) projectile->unk0, (s16) projectile->unk4, (s16) projectile->unk8, 0xE);
              break;

            case 0x59:
            {
              threshold2 = func_800038E0_44E0() & 0xFFFF;
              randB = func_800038E0_44E0() & 0xFFFF;
              currentY = func_800038E0_44E0() & 0xFFFF;
              randD.s = func_800038E0_44E0() & 0xFFFF;
              height = func_800038E0_44E0() & 0xFFFF;
              data.random = func_800038E0_44E0() & 0xFFFF;
              randG = func_800038E0_44E0();
              CreateSpurtEffect((s16) projectile->unk0, (s16) projectile->unk4, (s16) projectile->unk8, (s8) ((threshold2 % 0x32) - 0x19), 0x3C, (s8) ((randB % 0x32) - 0x19), 0x32, 8, (u8) ((currentY % 8) + 0x14), (u8) ((randD.s % 0x23) + 0x9B), 0, (u8) ((height % 0x10) + 0xB6), (u8) ((data.random % 0x10) + 0x16), (u8) ((randG % 0x10) + 0xC0));
            }
              func_800DEA08_ED9B8((s16) projectile->unk0, (s16) projectile->unk4, (s16) projectile->unk8, 0x12C, -8, 1, 0x10, 0xC0, 0, 0xBE, 0x1E);
              func_80137130_1460E0(0, 0xF4, (s16) projectile->unk0, (s16) projectile->unk4, (s16) projectile->unk8);
              func_80137130_1460E0(0, 0xAD, (s16) projectile->unk0, (s16) projectile->unk4, (s16) projectile->unk8);
              break;

            case 0x15:

            case 0x16:

            case 0x17:

            case 0x18:

            case 0x24:

            case 0x2E:

            case 0x31:

            case 0x34:
              func_800DF038_EDFE8((s16) projectile->unk0, (s16) (projectile->unk4 + 5.0f), (s16) projectile->unk8, 0x64, 0, NULL);
              break;

            case 0x25:

            case 0x26:

            case 0x27:

            case 0x28:

            case 0x29:

            case 0x2F:

            case 0x30:

            case 0x32:

            case 0x33:

            case 0x35:
              func_800DF9C8_EE978((s16) projectile->unk0, (s16) (projectile->unk4 + 5.0f), (s16) projectile->unk8, 0xC8, 0, NULL);
              break;

            case 0x23:

            case 0x4A:

            case 0x1000:
              CreateLightningWithImpactBubbleEffect((s16) projectile->unk0, (s16) (projectile->unk4 + 10.0f), (s16) projectile->unk8, 0x2BC, 0xFF, 0xFF, 0xFF);
              break;

            case 0x20:
              CreateLightningWithImpactBubbleEffect((s16) projectile->unk0, (s16) (projectile->unk4 + 10.0f), (s16) projectile->unk8, 0x1F4, 0xFF, 0x96, 0x96);
              break;

            case 0x21:
              CreateLightningWithImpactBubbleEffect((s16) projectile->unk0, (s16) (projectile->unk4 + 10.0f), (s16) projectile->unk8, 0xC8, 0x96, 0xFF, 0x96);
              break;

            case 0x22:
              CreateLightningWithImpactBubbleEffect((s16) projectile->unk0, (s16) (projectile->unk4 + 10.0f), (s16) projectile->unk8, 0x15E, 0x96, 0x96, 0xFF);
              break;

            case 0x5D:
              CreateLightningWithImpactBubbleEffect((s16) projectile->unk0, (s16) (projectile->unk4 + 10.0f), (s16) projectile->unk8, 0x96, 0xFF, 0x96, 0xFF);
              break;

            case MOD_FIREWORK_WEAPON:

            case MOD_PLASMA_ROCKET_WEAPON:

            case MOD_FROST_SPINNER_WEAPON:

            case MOD_ICE_COMET_WEAPON:

            case MOD_MAGMA_BALL_WEAPON:
              ModSiberiaWeaponImpact(projectile->bulletType, (s16) projectile->unk0, (s16) projectile->unk4, (s16) projectile->unk8, groundY);
              break;

            case MOD_BLOOD_WEAPON:
              ModSplatBloodGob(projectile, groundY);
              break;

            case 0x0B:
              func_800DF038_EDFE8((s16) projectile->unk0, (s16) (projectile->unk4 + 10.0f), (s16) projectile->unk8, 0x97, 0, NULL);
              break;

            case 0x61:

            case 0x6D:
              func_800DF038_EDFE8((s16) projectile->unk0, (s16) (projectile->unk4 + 5.0f), (s16) projectile->unk8, 0x96, 0, NULL);
              func_80137234_1461E4(0xE8, (s16) D_8015EB90[i].unk0, (s16) (D_8015EB90[i].unk4 + 10.0f), (s16) D_8015EB90[i].unk8, 0x32);
              break;

            case 0x60:
              func_800DF038_EDFE8((s16) D_8015EB90[i].unk0, (s16) (D_8015EB90[i].unk4 + 5.0f), (s16) D_8015EB90[i].unk8, 0x97, 0, NULL);
              break;

            case 0x63:
              func_800DF038_EDFE8((s16) D_8015EB90[i].unk0, (s16) (D_8015EB90[i].unk4 + 5.0f), (s16) D_8015EB90[i].unk8, 0xBF, 0, NULL);
              break;

            case 0x5F:
              CreateLightningWithImpactBubbleEffect((s16) D_8015EB90[i].unk0, (s16) (D_8015EB90[i].unk4 + 10.0f), (s16) D_8015EB90[i].unk8, 0xAA, 0x32, 0xC8, 0xF5);
              break;

            case 0x68:
              CreateLightningWithImpactBubbleEffect((s16) D_8015EB90[i].unk0, (s16) (D_8015EB90[i].unk4 + 10.0f), (s16) D_8015EB90[i].unk8, 0x320, 0xFF, 0x64, 0x78);
              break;

            case 0x1D:

            case 0x1F:
              func_801236F0_1326A0((s16) D_8015EB90[i].unk0, (s16) D_8015EB90[i].unk4, (s16) D_8015EB90[i].unk8, 0x50, 0x10, (D_8015EB90[i].bulletType == 0x1D) ? (0x14) : (0x1E));
              break;

            case 0x66:
            {
              CreateLightningWithImpactBubbleEffect((s16) D_8015EB90[i].unk0, (s16) (D_8015EB90[i].unk4 + 10.0f), (s16) D_8015EB90[i].unk8, 0x258, 0x32, 0xC8, 0xF5);
              height = GetTerrainHeightFixed((s16) projectile->unk0, (s16) projectile->unk8) >> 8;
              if (height < D_8015EB90[i].unk4)
              {
                height = projectile->unk4;
              }
              spawnPos[0] = (s16) D_8015EB90[i].unk0;
              spawnPos[1] = (s16) (height + 0xA);
              spawnPos[2] = (s16) D_8015EB90[i].unk8;
              for (burstCount = 0; burstCount < 8; burstCount++)
              {
                spawnAngle = (s16) (func_800038E0_44E0() & 0xFFFF);
                cosValue = coss((u16) spawnAngle);
                height = sins((u16) spawnAngle);
                spawned = func_801226F8_1316A8((VehicleInstance *) spawnPos, &weaponTable[95], 0, 0, 0, (f32) ((((f64) ((f32) cosValue)) * (1.0 / 32768.0)) * 100.0), 0.0f, (f32) ((((f64) ((f32) height)) * (1.0 / 32768.0)) * 100.0));
                if (spawned != NULL)
                {
                  spawned->unk24 = D_8015EB90[i].unk24;
                }
              }

              break;
            }

            case 0x5B:

            case 0x5C:

            case MOD_WEAK_DISRUPTOR_WEAPON:

            case 0x5E:

            case 0x6F:
              func_800DF038_EDFE8((s16) D_8015EB90[i].unk0, (s16) (D_8015EB90[i].unk4 + 10.0f), (s16) D_8015EB90[i].unk8, 0x96, 0, NULL);
              break;

            case 0x64:

            case 0x6A:
              func_800DF038_EDFE8((s16) D_8015EB90[i].unk0, (s16) (D_8015EB90[i].unk4 + 10.0f), (s16) D_8015EB90[i].unk8, 0x32, 0, NULL);
              func_80137234_1461E4(0xE8, (s16) D_8015EB90[i].unk0, (s16) (D_8015EB90[i].unk4 + 10.0f), (s16) D_8015EB90[i].unk8, 0x32);
              break;

            case 0x65:
            {
              threshold2 = func_800038E0_44E0() & 0xFFFF;
              randB = func_800038E0_44E0() & 0xFFFF;
              currentY = func_800038E0_44E0() & 0xFFFF;
              randD.s = func_800038E0_44E0() & 0xFFFF;
              height = func_800038E0_44E0() & 0xFFFF;
              data.random = func_800038E0_44E0() & 0xFFFF;
              randG = func_800038E0_44E0();
              CreateSpurtEffect((s16) D_8015EB90[i].unk0, (s16) D_8015EB90[i].unk4, (s16) D_8015EB90[i].unk8, (s8) ((threshold2 % 0x32) - 0x19), 0x3C, (s8) ((randB % 0x32) - 0x19), 0x32, 8, (u8) ((currentY % 8) + 0x14), (u8) ((randD.s % 0x23) + 0x9B), 0xA0, (u8) ((height % 0x10) + 0xA0), (u8) ((data.random % 0x10) + 0x16), (u8) ((randG % 0x10) + 0xC0));
              func_800DEA08_ED9B8((s16) D_8015EB90[i].unk0, (s16) D_8015EB90[i].unk4, (s16) D_8015EB90[i].unk8, 0x12C, -8, 1, 0x10, 0xC0, 0xA0, 0xA0, 0x1E);
              func_80137130_1460E0(0, 0xF4, (s16) D_8015EB90[i].unk0, (s16) D_8015EB90[i].unk4, (s16) D_8015EB90[i].unk8);
              func_80137130_1460E0(0, 0xAD, (s16) D_8015EB90[i].unk0, (s16) D_8015EB90[i].unk4, (s16) D_8015EB90[i].unk8);
              break;
            }

          }

          func_801238DC_13288C((s16) i);
        }
      }
    } while ((randD.u = (u32) i, nextIndex = randD.u - 1, i = nextIndex, randD.u));
  }

  buildingY = 0x10;
  while (buildingY--)
  {
    queueEntry = &D_8015F790[buildingY];
    if (queueEntry->trailActive)
    {
      historyIndex = 4;
      do
      {
        queueEntry->historyX[historyIndex] = queueEntry->historyX[historyIndex - 1];
        queueEntry->historyY[historyIndex] = queueEntry->historyY[historyIndex - 1];
        queueEntry->historyZ[historyIndex] = queueEntry->historyZ[historyIndex - 1];
      }
      while ((historyIndex--) >= 2);
      if (queueEntry->trailEnded)
      {
        if (queueEntry->trailCount-- == 0)
        {
          queueEntry->trailActive = 0;
          queueEntry->trailEnded = 0;
          D_8015F9E8--;
        }
      }
      else
      {
        projectile = (Projectile *) queueEntry->unk20;
        queueEntry->curX = (s16) projectile->unk0;
        queueEntry->curY = (s16) projectile->unk4;
        queueEntry->curZ = (s16) projectile->unk8;
      }
    }
  }
  for (i = 0; i < 8; i++)
  {
    if (D_8015F9F8[i][3] != 0)
    {
      D_8015F9F8[i][3]--;
    }
  }

  func_8011DE60_12CE10(0);
}


s32 func_8012D600_13C5B0(void)
{
	u32 minTime;
	s32 minIdx;
	s32 i;
	minIdx = -1;
	minTime = -1;
	for (i = 0x19; i--;)
	{
		if (D_8015FAD0[i].unk28 < minTime)
		{
			minTime = D_8015FAD0[i].unk28;
			minIdx = i;
		}
		if (D_8015FAD0[i].unk2C == 0)
		{
			D_8015FAD0[i].unk28 = D_80052A8C;
			return i;
		}
	}

	D_8015FAD0[minIdx].unk28 = D_80052A8C;
	return minIdx;
}

void func_8012D684_13C634(s32 arg0) { D_8015FAD0[arg0].unk28 = -1; }

s32 func_8012D6A4_13C654(u8 arg0, u16 arg1)
{
  s16 *new_var2;
  unsigned long new_var;
  s32 i;
  i = 0x19;
  while (i--)
  {
	new_var2 = &D_8015FAD0[i].unk1E;
	if (D_8015FAD0[i].unk2C == arg0)
	{
	  new_var = arg1;
	  if ((*new_var2) == new_var)
	  {
		return i;
	  }
	}
  }

  return -1;
}

s32 func_8012D700_13C6B0(u8 arg0, u16 arg1, s16 arg2, s16 arg3, s16 arg4, s32 arg5, s32 arg6, s32 arg7, s16 arg8, s16 arg9, s16 arg10, void *arg11, void *arg12)
{
	Unk8015FAD0 *v1;
	s32 i;
	i = func_8012D6A4_13C654(arg0, arg1);
	if (i == -1)
	{
		i = func_8012D600_13C5B0();
	}
	arg8 = (arg8 < 0) ? -arg8 : arg8;

	arg9 = (arg9 < 0) ? -arg9 : arg9;

	arg10 = (arg10 < 0) ? -arg10 : arg10;

	v1 = &D_8015FAD0[i];
	v1->unk0 = arg2 << 16;
	v1->unk4 = arg3 << 16;
	v1->unk8 = arg4 << 16;
	v1->unk18 = arg8;
	v1->unk1A = arg9;
	v1->unk1C = arg10;
	v1->unkC = arg5;
	v1->unk10 = arg6;
	v1->unk14 = arg7;
	v1->unk20 = (s32 (*)())arg11;
	v1->unk24 = (void (*)(s32, s16))arg12;
	v1->unk2C = arg0;
	v1->unk1E = arg1;
	return i;
}

void func_8012D808_13C7B8(s32 arg0) { D_8015FAD0[arg0].unk2C = 0; }

void func_8012D824_13C7D4(void) {
	s32 i;
	i = 0x19;
	while (i--) {
		D_8015FAD0[i].unk2C = 0;
	}
}

void func_8012D84C_13C7FC()
{
	s32 i;
	for (i = 0x19; i--;)
	{
		if (D_8015FAD0[i].unk28 != -1)
		{
			D_8015FAD0[i].unk2C = 0;
		}
	}
}

s32 func_8012DDA8_13CD58(s16 arg0, s16 arg1, s16 arg2, s16 arg3, void *arg4, s32 arg5, s32 *arg6)
{
	Unk8015FAD0 *entry;
	s32 i;
	s16 x;
	s16 y;
	s16 z;
	s16 yWithOffset;
	s32 flags;
	x = arg0;
	y = arg1;
	z = arg2;
	flags = 0;
	entry = &D_8015FAD0[0x18];
	i = 0x18;
	do
	{
		if (entry->unk2C != 0)
		{
			if ((x >= ((entry->unk0 >> 0x10) - entry->unk18)) && (((entry->unk0 >> 0x10) + entry->unk18) >= x))
			{
				yWithOffset = y + arg3;
				if ((yWithOffset >= ((entry->unk4 >> 0x10) - entry->unk1C)) && (((entry->unk4 >> 0x10) + entry->unk1C) >= y))
				{
					if ((z >= ((entry->unk8 >> 0x10) - entry->unk1A)) && (((entry->unk8 >> 0x10) + entry->unk1A) >= z))
					{
						if ((arg5 == 0) && (entry->unk20 != NULL))
						{
							entry->unk20(arg4, (s16)i);
						}
						if (((entry->unk2C == 5) || (entry->unk2C == 7)) || (entry->unk2C == 0xB))
						{
							flags |= 1;
						}
						if (entry->unk2C == 6)
						{
							s32 topY;
							topY = (entry->unk4 >> 0x10) + entry->unk1C;
							if (yWithOffset >= topY)
							{
								if ((*arg6) < topY)
								{
									*arg6 = topY;
								}
								flags |= 2;
							}
						}
						if (entry->unk2C == 7)
						{
							flags |= 0xC;
						}
					}
				}
			}
		}
		entry--;
	} while (i--);
	return flags;
}

s32 func_8012DF90_13CF40(Unk8015FAD0 *arg0, void *arg1, s32 arg2) {

	s32 var_v1 = 0;

	if (arg2 == 0) {
		if (arg0->unk20 != NULL) {
			((s32 (*)()) arg0->unk20)(arg1, (s16) (arg0 - D_8015FAD0));
		}
	}

	if ((arg0->unk2C == 5) || (arg0->unk2C == 7) || (arg0->unk2C == 0xB)) {
		var_v1 = 1;
	}
	if (arg0->unk2C == 6) {
		var_v1 |= 2;
	}
	if (arg0->unk2C == 7) {
		var_v1 |= 4;
	}

	return var_v1;
}

s32 func_8012E114_13D0C4(s16 arg0, s16 arg1, s16 arg2) {
	s32 i;
	s32 a1;
	s32 a2;

	a1 = arg1;
	a2 = arg2;
	i = 0x19;
	while (i--) {
		if (D_8015FAD0[i].unk2C == 0) continue;
		if (arg0 < (D_8015FAD0[i].unk0 >> 16) - D_8015FAD0[i].unk18) continue;
		if (D_8015FAD0[i].unk18 + (D_8015FAD0[i].unk0 >> 16) < arg0) continue;
		if (a1 < (D_8015FAD0[i].unk4 >> 16) - D_8015FAD0[i].unk1C) continue;
		if (D_8015FAD0[i].unk1C + (D_8015FAD0[i].unk4 >> 16) < a1) continue;
		if (a2 < (D_8015FAD0[i].unk8 >> 16) - D_8015FAD0[i].unk1A) continue;
		if (D_8015FAD0[i].unk1A + (D_8015FAD0[i].unk8 >> 16) < a2) continue;
		if (D_8015FAD0[i].unk24 == 0) continue;
		return i;
	}
	return -1;
}

void func_8012E1F8_13D1A8(s32 arg0, s32 arg1) { }

void func_8012E204_13D1B4(s16 arg0, s32 arg1) {
	void (*callback)(s32, s16);
	callback = D_8015FAD0[arg0].unk24;
	if (callback == NULL) {
		return;
	}

	callback(arg1, arg0);
}

void func_8012E258_13D208(void) {
	s32 activeCount;
	s32 i;
	VehicleInstance *vehicle;
	Unk8015FAD0 *entry;
	s32 minY;
	s16 x;
	s16 y;
	s16 z;
	s16 halfX;
	s16 halfZ;
	s16 halfY;
	s32 top;
	s16 minX;
	s16 maxX;
	s16 minForward;
	s16 minStrafe;
	s16 pushX;
	s16 collisionIdx;
	s16 pushZ;
	s16 side;
	s16 behavior;
	s16 minZ;
	s16 maxZ;
	s32 j;
	s32 cornersReady;
	activeCount = D_80158FD8;
	D_80159320 &= 0xFEFFFFFF;
	D_80159320 &= 0xFF7FFFFF;
	/* With no vehicle collision volumes, there can be no callbacks or
	 * position changes. Once any is live, callbacks may edit later slots. */
	for (i = 0; i < 0x19; i++) {
		if (D_8015FAD0[i].unk2C != 0 && D_8015FAD0[i].unk2C < 4) break;
	}
	if (i == 0x19) return;
	if (activeCount--) {
		do {
			vehicle = &vehicleInstances[D_80158E80[activeCount]];
			if ((currentLevel != LEVEL_JAVA) || (vehicle->typeIndex != VEHICLE_JAVA_CABLE_CAR)) {
				cornersReady = 0;
				for (i = 0x19; i--;) {
					entry = &D_8015FAD0[i];
					if ((entry->unk2C != 0) && (entry->unk2C < 4)) {
						x = entry->unk0 >> 0x10;
						y = entry->unk4 >> 0x10;
						z = entry->unk8 >> 0x10;
						halfX = entry->unk18;
						halfZ = entry->unk1A;
						halfY = entry->unk1C;
						if (halfZ) {
						}
						minY = vehicleTypes[vehicle->typeIndex].collisionRadius + ((halfZ < halfX) ? halfX : halfZ) + 0x64;
						if (((vehicle->positionX - x >= 0) ? vehicle->positionX - x : -(vehicle->positionX - x)) < minY) {
							top = (vehicle->positionZ - z >= 0) ? vehicle->positionZ - z : -(vehicle->positionZ - z);
							if (top < minY) {
								if ((vehicleTypes[vehicle->typeIndex].height + vehicle->positionY >= y - halfY) && ((top = y + halfY) >= vehicle->positionY)) {
									side = 0;
									if (!cornersReady) {
										cornersReady = 1;
										UpdateVehicleCornerOffsets(vehicle);
									}
									minZ = 0x7FFF;
									maxZ = -0x8000;
									minX = -0x8000;
									maxX = 0x7FFF;
									{
										for (j = 4; j--;) {
											f32 fx;
											f32 fz;
											fx = vehicleCornerOffsetX[j] + vehicle->realXPosition;
											fz = vehicleCornerOffsetZ[j] + vehicle->realZPosition;
											if ((f32)minX < fx) {
												minX = (s16)fx;
											}
											if (fx < (f32)maxX) {
												maxX = (s16)fx;
											}
											if (fz < (f32)minZ) {
												minZ = (s16)fz;
											}
											if ((f32)maxZ < fz) {
												maxZ = (s16)fz;
											}
										}
									}
									minZ = -((minZ - z) - halfZ);
									maxZ = (maxZ - z) + halfZ;
									minX = (minX - x) + halfX;
									maxX = -((maxX - x) - halfX);
									minY = 0x7FFF;
									if ((minZ <= 0) || (minX <= 0) || (maxZ <= 0) || (maxX <= 0)) {
										behavior = 0;
										collisionIdx = vehicleTypes[vehicle->typeIndex].height >> 1;
									} else {
										if ((minZ > 0) && (minZ < minY)) {
											minY = minZ;
											side = 1;
										}
										if ((maxZ > 0) && (maxZ < minY)) {
											minY = maxZ;
											side = 2;
										}
										if ((minX > 0) && (minX < minY)) {
											minY = minX;
											side = 3;
										}
										if ((maxX > 0) && (maxX < minY)) {
											side = 4;
										}
										if ((side > 0) && (entry->unk2C == 2)) {
											SetVehiclePositionY(vehicle, (f32)top);
											vehicle->incrementY = 0.0f;
											if (entry->unk20 != NULL) {
												entry->unk20(vehicle, (s16)i);
											}
											return;
										}
										behavior = 0;
										collisionIdx = vehicleTypes[vehicle->typeIndex].height >> 1;
										switch (side) {
											case 1:
											pushX = 0;
											pushZ = minZ;
											break;
											case 2:
											pushX = 0;
											pushZ = -maxZ;
											break;
											case 3:
											pushX = -minX;
											pushZ = 0;
											break;
											case 4:
											pushX = maxX;
											pushZ = 0;
											break;
										}
									}
									if (side > 0) {
										if ((top - vehicle->positionY) < collisionIdx) {
											behavior = 1;
										} else {
											minForward = pushX;
											minStrafe = pushZ;
											behavior = 2;
										}
									} else {
										s16 xMax;
										s16 xMin;
										s16 zMax;
										s16 zMin;
										xMax = x + halfX;
										xMin = x - halfX;
										zMax = z + halfZ;
										zMin = z - halfZ;
										if (func_8010CF7C_11BF2C(xMax, zMax) != 0) {
											if ((top - vehicle->positionY) < collisionIdx) {
												behavior = 1;
											} else {
												minForward = 10;
												minStrafe = 10;
												behavior = 2;
											}
										}
										if (func_8010CF7C_11BF2C(xMax, zMin) != 0) {
											if ((top - vehicle->positionY) < collisionIdx) {
												behavior = 1;
											} else {
												minForward = 10;
												minStrafe = -10;
												behavior = 2;
											}
										}
										if (func_8010CF7C_11BF2C(xMin, zMax) != 0) {
											if ((top - vehicle->positionY) < collisionIdx) {
												behavior = 1;
											} else {
												minForward = -10;
												minStrafe = 10;
												behavior = 2;
											}
										}
										if (func_8010CF7C_11BF2C(xMin, zMin) != 0) {
											if ((top - vehicle->positionY) < collisionIdx) {
												behavior = 1;
											} else {
												minForward = -10;
												minStrafe = -10;
												behavior = 2;
											}
										}
									}
									if (behavior != 0) {
										switch (behavior) {
											case 1:
											SetVehiclePositionY(vehicle, (f32)top);
											vehicle->incrementY = 0.0f;
											MoveVehicleX(vehicle, (f32)((f64)entry->unkC * (1.0 / 65536.0)));
											MoveVehicleZ(vehicle, (f32)((f64)entry->unk14 * (1.0 / 65536.0)));
											if (entry->unk20 != NULL) {
												entry->unk20(vehicle, (s16)i);
											}
											break;
											case 2:
											SetVehicleForwardSpeed(vehicle, 0.0f);
											MoveVehicleX(vehicle, minForward);
											MoveVehicleZ(vehicle, minStrafe);
											if (entry->unk20 != NULL) {
												entry->unk20(vehicle, (s16)i);
											}
											break;
											case 3:
											if (entry->unk20 != NULL) {
												entry->unk20(vehicle, (s16)i);
											}
											break;
										}
									}
								}
							}
						}
					} else {
						top = i;
					}
				}
			}
		} while (activeCount--);
	}
}

/* ---- Flamethrower and burning aliens ---- */

static s32 flameJetActive; // flameJetEffect holds a flame stream
static u8 flameJetEffect;
static u8 flameJetKeepAlive;
static u32 flameLastPlayTime;
static s32 burningAlienCount;
static u16 alienBurnMs[0xFF]; // time left on fire; 0 = not burning
static u16 alienBurnTickMs[0xFF]; // time since the last damage tick
static s16 alienBurnFx[0xFF]; // fire effect unit, or -3

// Clear all flamethrower state; effects are reset with the level.
void ResetFlamethrower(void) {
	s32 i;

	flameJetActive = FALSE;
	flameJetKeepAlive = 0;
	flameLastPlayTime = D_80052A90;
	burningAlienCount = 0;
	for (i = 0; i < 0xFF; i++) {
		alienBurnMs[i] = 0;
		alienBurnTickMs[i] = 0;
		alienBurnFx[i] = -3;
	}
}

// The firing sound stops by itself half a second or so after the last shot; cut it off with the flames instead.
static void StopFlamethrowerSound(void) {
	const WeaponType *weapon = &weaponTable[MOD_FLAMETHROWER_WEAPON];
	SoundNode *sound = func_800127CC_133CC((s32)weapon, weapon->fireSoundId);

	if (sound != NULL) {
		func_80015860_16460(sound->unk10);
	}
}

static s8 FlameVelocityComponent(s32 delta, s32 range) {
	s32 v;

	v = (delta * FLAME_JET_SPEED) / range;
	if (v > 0x7F) {
		v = 0x7F;
	} else if (v < -0x80) {
		v = -0x80;
	}
	return v;
}

// Called on each shot of the flamethrower from the muzzle (x, y, z) along (dx, dy, dz), which is range units long.
static void FireFlamethrower(s32 x, s32 y, s32 z, s32 dx, s32 dy, s32 dz, s32 range) {
	s8 vx;
	s8 vy;
	s8 vz;

	if (range <= 0) {
		return;
	}
	vx = FlameVelocityComponent(dx, range);
	vy = FlameVelocityComponent(dy, range);
	vz = FlameVelocityComponent(dz, range);

	if (flameJetActive && IsFlameJetEffect(flameJetEffect)) {
		UpdateFlameJetEffect(flameJetEffect, x, y, z, vx, vy, vz);
	} else {
		flameJetEffect = CreateFlameJetEffect(x, y, z, vx, vy, vz);
		flameJetActive = (flameJetEffect != 0xFB);
	}
	flameJetKeepAlive = FLAME_JET_KEEPALIVE_FRAMES;
}

static s32 IsOurFireEffect(s16 fx) {
	return (fx >= 0) && (effectUnits[fx].unk0 & 1) && (effectUnits[fx].unk1 == 0xC);
}

static void ExtinguishAlien(s32 i) {
	if (alienBurnMs[i] == 0) {
		return;
	}
	if (IsOurFireEffect(alienBurnFx[i])) {
		FreeDoubleEffectUnit(alienBurnFx[i], 0xC, 1);
	}
	alienBurnFx[i] = -3;
	alienBurnMs[i] = 0;
	alienBurnTickMs[i] = 0;
	burningAlienCount--;
}

static s32 AlienFireMaxSize(AlienInstance *alien) {
	s32 size;

	size = (alienTypes[alien->typeIndex].collisionRadius * 3) / 2;
	if (size < BURN_MIN_FIRE_SIZE * 2) {
		size = BURN_MIN_FIRE_SIZE * 2;
	} else if (size > 0x200) {
		size = 0x200;
	}
	return size;
}

static s16 AlienFireY(AlienInstance *alien) {
	return alien->positionY + (alienTypes[alien->typeIndex].collisionHeight / 2);
}

// Set an alien on fire, or bring its fire back to full size.
static void IgniteAlien(s32 i) {
	AlienInstance *alien;

	alien = &alienInstances[i];
	if (alienBurnMs[i] == 0) {
		burningAlienCount++;
		alienBurnTickMs[i] = BURN_TICK_MS; // damage on the next update
		alienBurnFx[i] = -3;
	}
	alienBurnMs[i] = BURN_DURATION_MS;
	if (!IsOurFireEffect(alienBurnFx[i])) {
		// Permanent fire (life 0xFFFF); UpdateBurningAlien sizes, moves and frees it.
		alienBurnFx[i] = StartFireEffect(alien->positionX, AlienFireY(alien), alien->positionZ,
			AlienFireMaxSize(alien), 0xFFFF, 0xF0, 0x78, 0);
	}
}

static s32 CanAlienBurn(AlienInstance *alien) {
	if (alien->typeIndex == ALIEN_NULL) {
		return FALSE;
	}
	if (!(alien->flags & (ALIEN_FLAG_ACTIVATION_PENDING | ALIEN_FLAG_IN_ACTIVE_LIST))) {
		return FALSE;
	}
	if (alien->flags & (ALIEN_FLAG_DEAD | ALIEN_FLAG_INVINCIBLE)) {
		return FALSE;
	}
	if ((currentLevel != LEVEL_COMET) && (alien->typeIndex == ALIEN_BLACK_ADAM)) {
		return FALSE;
	}
	if ((alien->stage != 0xFF) && (alien->stage != currentShieldWallIndex)) {
		return FALSE;
	}
	if (alien->positionY < waterLevel) {
		return FALSE;
	}
	return TRUE;
}

static void UpdateBurningAlien(s32 i, u32 elapsedMs) {
	AlienInstance *alien;
	s32 remaining;
	s32 maxSize;
	s32 damage;

	alien = &alienInstances[i];
	if (!CanAlienBurn(alien)) {
		ExtinguishAlien(i);
		return;
	}

	remaining = alienBurnMs[i] - (s32)elapsedMs;
	if (remaining <= 0) {
		ExtinguishAlien(i);
		return;
	}
	alienBurnMs[i] = remaining;

	// Shrink the fire with the time left.
	if (!IsOurFireEffect(alienBurnFx[i])) {
		alienBurnFx[i] = StartFireEffect(alien->positionX, AlienFireY(alien), alien->positionZ,
			AlienFireMaxSize(alien), 0xFFFF, 0xF0, 0x78, 0);
	}
	if (IsOurFireEffect(alienBurnFx[i])) {
		maxSize = AlienFireMaxSize(alien);
		effectUnits[alienBurnFx[i]].unk2 = BURN_MIN_FIRE_SIZE + ((maxSize - BURN_MIN_FIRE_SIZE) * remaining) / BURN_DURATION_MS;
		MoveFireEffect(alien->positionX, AlienFireY(alien), alien->positionZ, alienBurnFx[i]);
	}

	// Damage falls with the fire.
	alienBurnTickMs[i] += elapsedMs;
	if (alienBurnTickMs[i] >= BURN_TICK_MS) {
		alienBurnTickMs[i] -= BURN_TICK_MS;
		damage = ModIsFlamethrowerUpgraded() ? BURN_UPGRADED_MAX_TICK_DAMAGE : BURN_MAX_TICK_DAMAGE;
		damage = ((damage * remaining) + BURN_DURATION_MS - 1) / BURN_DURATION_MS;
		// IgniteAlien sets the time left back to the full duration on every touch.
		if (remaining > BURN_DURATION_MS - BURN_TICK_MS) {
			damage *= BURN_HELD_DAMAGE_SCALE;
		}
		func_80124C40_133BF0((EntityInstance *)alien, damage, D_80052B34->positionX, D_80052B34->positionZ);
		if (!CanAlienBurn(alien)) {
			ExtinguishAlien(i);
		}
	}
}

// Once a frame in normal gameplay: run the flame stream, set touched aliens alight and burn them.
void UpdateFlamethrower(void) {
	u32 now;
	u32 elapsedMs;
	u32 activeIndex;
	s32 i;
	AlienInstance *alien;
	s32 radius;

	// Burns run on play time, not frames, so they last BURN_DURATION_MS at any frame rate (and pause with the game).
	now = D_80052A90;
	if (now < flameLastPlayTime) {
		elapsedMs = 0;
	} else {
		elapsedMs = now - flameLastPlayTime;
		if (elapsedMs > 200) {
			elapsedMs = 200;
		}
	}
	flameLastPlayTime = now;

	if (flameJetActive) {
		if (!IsFlameJetEffect(flameJetEffect)) {
			flameJetActive = FALSE;
		} else {
			if (flameJetKeepAlive != 0) {
				flameJetKeepAlive--;
			} else if (IsFlameJetEmitting(flameJetEffect)) {
				// Trigger released: the flames already in the air burn out by themselves.
				StopJetStreamEffect(flameJetEffect);
				StopFlamethrowerSound();
			}

			if (IsFlameJetEffect(flameJetEffect)) {
				for (activeIndex = 0; activeIndex < D_8014ECCC; activeIndex++) {
					i = D_8014D510[activeIndex];
					alien = &alienInstances[i];
					if (CanAlienBurn(alien)) {
						radius = alienTypes[alien->typeIndex].collisionRadius;
						if (radius > 0x200) {
							radius = 0x200;
						} else if (radius < 0x20) {
							radius = 0x20;
						}
						if (FlameJetTouchesSphere(flameJetEffect, alien->positionX, AlienFireY(alien), alien->positionZ, radius)) {
							IgniteAlien(i);
						}
					}
				}
			} else {
				flameJetActive = FALSE;
			}
		}
	}

	if (burningAlienCount > 0) {
		for (i = 0; i < 0xFF; i++) {
			if (alienBurnMs[i] != 0) {
				UpdateBurningAlien(i, elapsedMs);
			}
		}
	}
}
