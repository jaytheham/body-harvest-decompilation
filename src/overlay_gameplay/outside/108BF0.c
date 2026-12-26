#include <ultra64.h>
#include "common.h"
#include "core/loader.h"
#include "core/animation_channels.h"
#include "core/linker_symbols.h"
#include "core/terrain_lookup.h"
#include "core/surface_properties.h"
#include "linker/segmented_assets.h"
#include "overlay_gameplay/outside/101840.h"
#include "overlay_gameplay/outside/linker_symbols.h"
#include "overlay_gameplay/outside/weaponData.h"
#include "overlay_gameplay/outside/108BF0.h"
#include "overlay_gameplay/outside/1312D0.h"
#include "overlay_gameplay/outside/857E0.h"
#include "overlay_gameplay/outside/884C0.h"
#include "overlay_gameplay/outside/BF9C0.h"
#include "overlay_gameplay/outside/buildings.h"
#include "overlay_gameplay/outside/CFE30.h"
#include "overlay_gameplay/outside/F9230.h"
#include "overlay_gameplay/outside/missions.h"
#include "overlay_gameplay/outside/F7870.h"
#include "overlay_gameplay/outside/F6A50.h"
#include "overlay_gameplay/outside/B8290_tail.h"
#include "overlay_gameplay/outside/B49C0.h"
#include "overlay_gameplay/outside/7F220.h"
#include "overlay_gameplay/outside/148000.h"
#include "overlay_gameplay/outside/145D70.h"
#include "overlay_gameplay/outside/1416E0.h"
#include "core/53F0.h"
#include "core/1B100.h"
#include "core/12C80.h"
#include "core/1050.h"
#include "overlay_level/greece/18D7E0.h"

s16 D_801409F0_14F9A0 = 0;
u8 D_801409F4_14F9A4[4] = {0};

s32 func_800F9C40_108BF0(s32 arg0) { return arg0 * arg0; }

s16 func_800F9C50_108C00(s16 arg0, s16 arg1) {
	s16 temp_v1;

	temp_v1 = arg0 - arg1;

	if (temp_v1 >= 0x8000) {
		return (s16)(0x10000 - temp_v1);
	}
	if (temp_v1 < -0x8000) {
		return (s16)(temp_v1 + 0x10000);
	}
	return temp_v1;
}

void func_800F9CB0_108C60(s16 arg0, s16 *arg1, s16 arg2) {
	s32 sp1C;

	sp1C = func_800F9C40_108BF0(arg0 - D_80159218.x);
	if ((u32)(func_800F9C40_108BF0(arg2 - D_80159218.z) + sp1C) < 0x9C4U) {
		*arg1 += 0x14;
	}
}

s16 func_800F9D24_108CD4(s16 arg0, s16 arg1) {
	return (s16)(GetTerrainHeightFixed(arg0, arg1) >> 8);
}

// US func_800F9D60_108D10
s16 GetSurfaceHeightsAt(s16 arg0, s16 arg1, s16 *arg2, s16 *arg3, s16 *arg4) {
	s32 pad1;
	s16 sp22;
	s16 temp_v0;
	s32 var_v1;

	*arg2 = (s16)(func_800B85CC_C757C(arg0, arg1) >> 8);
	var_v1 = func_8011E6FC_12D6AC(arg0, arg1, &sp22);
	if (var_v1 != -1) {
		*arg3 = buildingInstances[var_v1].yCoord;
		*arg4 = sp22;
	} else {
		temp_v0 = *arg2;
		*arg3 = temp_v0;
		*arg4 = temp_v0;
	}
	return (s16)var_v1;
}

s16 func_800F9EC4_108E74(s16 arg0, s16 arg1) {
	return (s16)(func_800B85CC_C757C(arg0, arg1) >> 8);
}

s16 func_800F9F00_108EB0(s16 arg0, s16 arg1) {
	s32 var_a1;
	s16 temp_v1;
	s32 var_v1;

	temp_v1 = (s16)(func_800B85CC_C757C(arg0, arg1) >> 8);
	var_v1 = waterLevel;
	if (var_v1 < temp_v1) {
		var_a1 = temp_v1;
	} else {
		var_a1 = var_v1;
	}
	return (s16)var_a1;
}

s16 func_800F9F64_108F14(s16 arg0, s16 arg1) {
	s16 sp26;
	s16 sp24;
	s16 sp22;
	GetSurfaceHeightsAt(arg0, arg1, &sp22, &sp26, &sp24);
	return sp24;
}

// US func_800F9FAC_108F5C
s16 GetSurfaceHeightAboveWater(s16 arg0, s16 arg1) {
	s16 sp2E;
	s16 sp2C;
	s16 sp2A;
	s32 var_v1;

	GetSurfaceHeightsAt(arg0, arg1, &sp2A, &sp2E, &sp2C);
	if (waterLevel < sp2C) {
		var_v1 = sp2C;
	} else {
		var_v1 = waterLevel;
	}
	return (s16) var_v1;
}

// US func_800FA018_108FC8
s16 GetSurfaceSlopeAngle(VehicleInstance *arg0, s16 arg1, s32 arg2) {
	VehicleType *type;
	s16 h0, h1, temp, h4, h5;
	volatile s16 h2, h3;
	s16 h6, h7;
	f32 xOff, zOff;

	if (&arg0 == NULL) {
	}
	type = &vehicleTypes[arg0->typeIndex];
	xOff = (f32)(((f32)coss((u16)arg1) * (1.0 / 32768.0)) * (f64)(arg2 >> 1));
	zOff = (f32)(((f32)sins((u16)arg1) * (1.0 / 32768.0)) * (f64)(arg2 >> 1));
	GetSurfaceHeightsAt((s16)(s32)((f32)arg0[arg0->typeIndex * 0].positionX - xOff), (s16)(s32)((f32)arg0[arg0->typeIndex * 0].positionZ - zOff), &h0, &temp, &h4);
	GetSurfaceHeightsAt((s16)(s32)((f32)arg0[arg0->typeIndex * 0].positionX + xOff), (s16)(s32)((f32)arg0[arg0->typeIndex * 0].positionZ + zOff), &h1, &temp, &h5);

	xOff = (f32)(((f32)coss((u16)arg1) * (1.0 / 32768.0)) * (f64)(arg2 >> 2));
	zOff = (f32)(((f32)sins((u16)arg1) * (1.0 / 32768.0)) * (f64)(arg2 >> 2));
	GetSurfaceHeightsAt((s16)(s32)((f32)arg0[arg0->typeIndex * 0].positionX - xOff), (s16)(s32)((f32)arg0[arg0->typeIndex * 0].positionZ - zOff), (s16 *)&h2, &temp, &h6);
	GetSurfaceHeightsAt((s16)(s32)((f32)arg0->positionX + xOff), (s16)(s32)((f32)arg0->positionZ + zOff), (s16 *)&h3, &temp, &h7);

	if (!(type->typeFlags & 0x100)) {
		if (waterLevel >= h0) {
			h0 = waterLevel;
		}
		if (waterLevel >= h1) {
			h1 = waterLevel;
		}
		if (waterLevel >= h2) {
			h2 = waterLevel;
		}
		if (waterLevel >= h3) {
			h3 = waterLevel;
		}
	}

	if ((arg0->flags & VEHICLE_FLAG_ON_BUILDING) || (arg0->flags & VEHICLE_FLAG_HALF_ON_BUILDING)) {
		if (h4 >= h0) {
			h0 = h4;
		}
		if (h5 >= h1) {
			h1 = h5;
		}
		if (h6 >= h2) {
			h2 = h6;
		}
		if (h7 >= h3) {
			h3 = h7;
		}
	}

	if (h2 >= h0) {
		h0 = *(s16 *)&h2;
	}
	if (h3 >= h1) {
		h1 = *(s16 *)&h3;
	}

	return Atan2s((f32)arg2, (f32)(h0 - h1));
}

// US func_800FA40C_1093BC
s32 GetTerrainSlopeAngle(VehicleInstance *vehicle, s16 angle, s32 distance) {
	VehicleType *type;
	s16 height0;
	s16 height1;
	f32 xOffset;
	f32 zOffset;

	type = &vehicleTypes[vehicle->typeIndex];
	xOffset = (f32)(((f64)(f32)coss((u16)angle) * (1.0 / 32768.0)) * (f64)(distance >> 1));
	zOffset = (f32)(((f64)(f32)sins((u16)angle) * (1.0 / 32768.0)) * (f64)(distance >> 1));
	height0 = (s16)(func_800B85CC_C757C((s16)(s32)((f32)vehicle->positionX - xOffset), (s16)(s32)((f32)vehicle->positionZ - zOffset)) >> 8);
	height1 = (s16)(func_800B85CC_C757C((s16)(s32)((f32)vehicle->positionX + xOffset), (s16)(s32)((f32)vehicle->positionZ + zOffset)) >> 8);
	if ((vehicle == D_80052B34) && (D_80159320 & 0x400)) {
		func_800F9CB0_108C60((s16)(s32)((f32)vehicle->positionX - xOffset), &height0, (s16)(s32)((f32)vehicle->positionZ - zOffset));
		func_800F9CB0_108C60((s16)(s32)((f32)vehicle->positionX + xOffset), &height1, (s16)(s32)((f32)vehicle->positionZ + zOffset));
	}
	if (!(type->typeFlags & 0x100)) {
		if (waterLevel >= height0) {
			height0 = (s16)waterLevel;
		}
		if (waterLevel >= height1) {
			height1 = (s16)waterLevel;
		}
	}
	return Atan2s((f32)distance, (f32)(height0 - height1));
}

s16 func_800FA690_109640(s16 arg0, s16 arg1, s16 arg2)
{
	s16 h1;
	s16 new_var;
	f32 cos_val;
	f32 sin_val;
	cos_val = (f32)((((f32)coss((u16)arg2)) * (1.0 / 32768.0)) * 50.0);
	sin_val = (f32)((((f32)sins((u16)arg2)) * (1.0 / 32768.0)) * 50.0);
	h1 = (s16)(func_800B85CC_C757C((s16)(((f32)arg0) - cos_val), (s16)(((f32)arg1) - sin_val)) >> 8);
	new_var = (s16)(func_800B85CC_C757C((s16)(((f32)arg0) + cos_val), (s16)(((f32)arg1) + sin_val)) >> 8);
	return Atan2s(100.0f, (f32)(h1 - new_var));
}

// US func_800FA7F0_1097A0
s16 GetTerrainSlopeAngleAhead(VehicleInstance *arg0, s16 arg1, s32 arg2) {
	VehicleType *type;
	s16 h1;
	s16 h2;
	f32 xOff;
	f32 zOff;

	type = &vehicleTypes[arg0->typeIndex];
	xOff = (f32)(((f64)(f32)coss((u16)arg1) * (1.0 / 32768.0)) * (f64)(arg2 >> 1));
	zOff = (f32)(((f64)(f32)sins((u16)arg1) * (1.0 / 32768.0)) * (f64)(arg2 >> 1));
	h1 = (s16)(func_800B85CC_C757C((s16)(s32)((f32)arg0->positionX - (xOff * (f32)2.0)), (s16)(s32)((f32)arg0->positionZ - (zOff * (f32)2.0))) >> 8);
	h2 = (s16)(func_800B85CC_C757C((s16)(s32)((f32)arg0->positionX + xOff), (s16)(s32)((f32)arg0->positionZ + zOff)) >> 8);

	if (!(type->typeFlags & 0x100)) {
		if (waterLevel >= h1) {
			h1 = (s16)waterLevel;
		}
		if (waterLevel >= h2) {
			h2 = (s16)waterLevel;
		}
	}

	return Atan2s((f32)((f64)arg2 * 1.5), (f32)(h1 - h2));
}

// US func_800FAA08_1099B8
s16 GetTerrainCellSteepness(s16 arg0, s16 arg1) {
	s16 temp_v1;
	s16 var_a0;
	s16 var_v0;
	s16 diff;
	s32 ret;
	s32 temp_v0;

	temp_v1 = arg0 & 0xFF;
	temp_v0 = 0xFF - (s16)(arg1 & 0xFF);
	if (temp_v0 < temp_v1) {
		diff = terrainHeightmap[(s16)(arg1 >> 8)].cells[(s16)(arg0 >> 8) + 0x100].height
			- terrainHeightmap[(s16)(arg1 >> 8)].cells[(s16)(arg0 >> 8) + 0x101].height;
	} else {
		diff = terrainHeightmap[(s16)(arg1 >> 8)].cells[(s16)(arg0 >> 8)].height
			- terrainHeightmap[(s16)(arg1 >> 8)].cells[(s16)(arg0 >> 8) + 1].height;
	}
	if (diff >= 0) {
		var_a0 = diff;
	} else {
		var_a0 = -diff;
	}
	if (temp_v0 < temp_v1) {
		diff = terrainHeightmap[(s16)(arg1 >> 8)].cells[(s16)(arg0 >> 8) + 1].height
			- terrainHeightmap[(s16)(arg1 >> 8)].cells[(s16)(arg0 >> 8) + 0x101].height;
	} else {
		diff = terrainHeightmap[(s16)(arg1 >> 8)].cells[(s16)(arg0 >> 8)].height
			- terrainHeightmap[(s16)(arg1 >> 8)].cells[(s16)(arg0 >> 8) + 0x100].height;
	}
	if (diff >= 0) {
		var_v0 = diff;
	} else {
		var_v0 = -diff;
	}
	if (var_v0 < var_a0) {
		ret = var_a0;
	} else {
		ret = var_v0;
	}
	return ret;
}

void func_800FAC90_109C40(void) {
	VehicleInstance *var_s0;
	VehicleInstance *end;

	var_s0 = vehicleInstances, end = (VehicleInstance *)&D_80050AD0;
	do {
		if (IsPositionOutsideCurrentStageShieldWall(var_s0->positionX, var_s0->positionZ, 0) != 0) {
			var_s0->flags = var_s0->flags & ~VEHICLE_FLAG_INSIDE_PLAY_BOUNDS;
		} else {
			var_s0->flags = var_s0->flags | VEHICLE_FLAG_INSIDE_PLAY_BOUNDS;
		}
		var_s0++;
	} while (var_s0 != end);
}

void func_800FAD10_109CC0(void) {
	s32 i;
	D_80158FD8 = 0;
	for (i = 0; i < 128; i++) {
		if (vehicleInstances[i].flags & 0x8000) {
			D_80158E80[D_80158FD8++] = i;
		}
	}
	D_80159320 &= ~0x2000;
}

s16 func_800FADF8_109DA8(s16 arg0) {
	s32 var_v1;

	var_v1 = D_80158FD8;
	if (var_v1--) {
		do {
			if (arg0 == D_80158E80[var_v1]) {
				return var_v1;
			}
		} while (var_v1--);
	}
	return -1;
}

s16 func_800FAE60_109E10(VehicleInstance *arg0) {
	return (s16)(arg0 - vehicleInstances);
}

void func_800FAE84_109E34(VehicleInstance *arg0) {
	VehicleType *type = &vehicleTypes[arg0->typeIndex];
	arg0->positionX = 0;
	arg0->positionY = 0;
	arg0->positionZ = 0;
	arg0->direction = 0;
	arg0->elevation = 0;
	arg0->speed = 0;
	arg0->facing = 0;
	arg0->roll = 0;
	arg0->pitch = 0;
	arg0->entityKind = -2;
	arg0->yawVelocity = 0;
	arg0->rollVelocity = 0;
	arg0->pitchVelocity = 0;
	arg0->flags = type->typeFlags;
	arg0->hitPoints = type->hitPoints;
	arg0->unk14 = 0;
	arg0->bankYawVelocity = 0;
	arg0->unk18 = 0;
	arg0->targetRoll = 0;
	arg0->targetPitch = 0;
	arg0->targetSurfaceClearance = 0xFA;
	arg0->weaponCooldownOrWreckAge = 0;
	arg0->incrementX = 0.0f;
	arg0->incrementY = 0.0f;
	arg0->incrementZ = 0.0f;
	arg0->fuel = (s16)(type->maxFuel << 8);
	arg0->roadTargetX = 0;
	arg0->roadTargetZ = 0;
	arg0->spawnIndexAndPathState = arg0->spawnIndexAndPathState & 0xFFC0;
	arg0->realXPosition = 0.0f;
	arg0->realYPosition = 0.0f;
	arg0->realZPosition = 0.0f;
	arg0->forwardSpeed = 0.0f;
	D_80158C58[func_800FAE60_109E10(arg0)] = 0.0f;
}

void *func_800FAFB8_109F68(VehicleInstance *arg0) {
	if (arg0->entityKind == -2) {
		return &vehicleTypes[arg0->typeIndex];
	}
	return &alienTypes[arg0->typeIndex];
}

// US func_800FB014_109FC4
f32 GetVehicleVelocityX(VehicleInstance *arg0) {
	s16 sp1E;

	sp1E = coss(arg0->direction);
	return (f32)(((f64)(f32)coss(arg0->elevation) * (1.0 / 32768.0)) * ((f64)(f32)sp1E * (1.0 / 32768.0)) * (f64)arg0->forwardSpeed + (f64)arg0->incrementX);
}

// US func_800FB098_10A048
f32 GetVehicleVelocityZ(VehicleInstance *arg0) {
	s16 sp1E;

	sp1E = sins(arg0->direction);
	return (f32)(((f64)(f32)coss(arg0->elevation) * (1.0 / 32768.0)) * ((f64)(f32)sp1E * (1.0 / 32768.0)) * (f64)arg0->forwardSpeed + (f64)arg0->incrementZ);
}

// US func_800FB11C_10A0CC
f32 GetVehicleGroundSpeed(VehicleInstance *arg0) {
	f32 sp1C = GetVehicleVelocityX(arg0);
	f32 temp_f0 = GetVehicleVelocityZ(arg0);
	return sqrtf((sp1C * sp1C) + (temp_f0 * temp_f0));
}

s32 func_800FB160_10A110(VehicleInstance *arg0) {
	f32 sp1C;
	f32 sp18;
	f32 var_f16;
	f32 var_f2;


	sp1C = GetVehicleVelocityX(arg0);
	sp18 = GetVehicleVelocityZ(arg0);
	var_f16 = (-sp1C < sp1C) ? sp1C : -sp1C;
	var_f2 = (-sp18 < sp18) ? sp18 : -sp18;
	
	if ((f64)(var_f2 + var_f16) < 1.0) {
		return (arg0->forwardSpeed < 0.0f) ? arg0->facing : -arg0->facing;
	}
	return Atan2s(sp1C, sp18);
}

void func_800FB238_10A1E8(VehicleInstance *arg0, s32 arg1, s32 arg2, s32 arg3) {
	u32 now;
	u32 last;

	(void)arg1;
	(void)arg2;
	(void)arg3;

	now = D_80052A8C;
	last = D_80159258;
	if (now < last) {
		D_80159258 = 0;
		last = 0;
	}

	if (now < D_8015925C) {
		D_8015925C = 0;
	}

	if (((now - last) >= 0xD) && ((f64)arg0->forwardSpeed > 20.0)) {
		func_801371B8_146168(0, 0xD6, arg0->positionX, arg0->positionY, arg0->positionZ, -1.0f);
		now = D_80052A8C;
		D_80159258 = now;
	}

	if (((now - D_8015925C) >= 7) && ((f64)arg0->forwardSpeed > 20.0)) {
		func_800E0E9C_EFE4C(arg0->positionX, arg0->positionZ, (u16)(vehicleTypes[arg0->typeIndex].collisionRadius + arg0->speed));
		D_8015925C = D_80052A8C;
	}
}

// US func_800FB3A0_10A350
void AddVehicleForwardSpeed(VehicleInstance *arg0, f32 arg1) {
	arg0->forwardSpeed = arg0->forwardSpeed + arg1;
	arg0->speed = (s16)(s32)arg0->forwardSpeed;
}

void MoveVehicleX(VehicleInstance *arg0, f32 arg1) {
	arg0->realXPosition = arg0->realXPosition + arg1;
	arg0->positionX = (s16)(s32)arg0->realXPosition;
}

void MoveVehicleY(VehicleInstance *arg0, f32 arg1) {
	arg0->realYPosition = arg0->realYPosition + arg1;
	arg0->positionY = (s16)(s32)arg0->realYPosition;
}

void MoveVehicleZ(VehicleInstance *arg0, f32 arg1) {
	arg0->realZPosition = arg0->realZPosition + arg1;
	arg0->positionZ = (s16)(s32)arg0->realZPosition;
}

// US func_800FB430_10A3E0
void SetVehicleForwardSpeed(VehicleInstance *arg0, f32 arg1) { arg0->forwardSpeed = arg1; arg0->speed = (s16)(s32)arg1; }

// US func_800FB44C_10A3FC
void SetVehiclePositionX(VehicleInstance *arg0, f32 arg1) { arg0->realXPosition = arg1; arg0->positionX = (s16)(s32)arg1; }

// US func_800FB468_10A418
void SetVehiclePositionY(VehicleInstance *arg0, f32 arg1) { arg0->realYPosition = arg1; arg0->positionY = (s16)(s32)arg1; }

// US func_800FB484_10A434
void SetVehiclePositionZ(VehicleInstance *arg0, f32 arg1) { arg0->realZPosition = arg1; arg0->positionZ = (s16)(s32)arg1; }

void func_800FB504_10A4B4(void)
{
	s32 scanIndex;
	s32 bestScore;
	s16 bestIndex;
	VehicleType *type;
	AlienInstance *scanAlien;
	s16 pitchClamp;
	s32 nextX;
	union { s32 value; VehicleInstance *player; } work;
	s32 nextZ;
	s32 targetDist;
	AlienInstance *targetAlien;
	s16 steerClamp;
	s16 yaw;
	s32 diff;
	s16 cosVal;
	f32 scale;
	s32 selectedInput;
	WeaponType *animBase;
	s32 animFrame;
	s32 worldX;
	s32 worldY;
	s32 worldZ;
	s32 restoreSpeed;
	s32 aimMask;
	s16 trigValue;
	s32 controllerCurve;
	s32 word;
	u32 used;

	bestIndex = -1;
	yaw = D_80159318;

	work.player = D_80052B34;
	if (!work.player)
	{
		D_80158FF4 = NULL;
		return;
	}

	type = &vehicleTypes[work.player->typeIndex];
	steerClamp = type->arcOfFire >= 0 ? type->arcOfFire : -type->arcOfFire;

	pitchClamp = D_80052B2C->heading;

	if (D_80050AD4 == 1)
	{
		if (type->typeFlags & 0x08000000)
		{
			restoreSpeed = type->gun2X;
			if (type->gun2X < 0)
			{
				type->gun2X = -type->gun2X;
			}
		}
		work.player = D_80052B34;
		func_80128504_1374B4((AlienInstance *)work.player, 1, &worldX, &worldY, &worldZ);
	}
	else
	{
		if (type->typeFlags & 0x08000000)
		{
			restoreSpeed = type->gun1X;
			if (type->gun1X < 0)
			{
				type->gun1X = -type->gun1X;
			}
		}
		work.player = D_80052B34;
		func_80128504_1374B4((AlienInstance *)work.player, 0, &worldX, &worldY, &worldZ);
	}

	if (!(type->typeFlags & 0x00800000))
	{
		aimMask = type->typeFlags & 0x00010000;
		if ((aimMask || (type->typeFlags & 0x00080000)) && ((currentControllerStates[0].button & BUTTON_R) || ((currentLevel == LEVEL_JAVA) && (D_80052B34->typeIndex == VEHICLE_JAVA_ACK_ACK))))
		{
			if (aimMask)
			{
				controllerCurve = currentControllerStates[0].stick_x;
				controllerCurve = (controllerCurve * controllerCurve * controllerCurve) >> 8;
				pitchClamp -= controllerCurve;
			}
			else
			{
				pitchClamp = 0;
			}

			targetDist = currentControllerStates[0].stick_y;
			targetDist = (targetDist * targetDist * targetDist) >> 9;
			if (gameState & 4)
			{
				yaw += targetDist;
			}
			else
			{
				yaw -= targetDist;
			}

			D_80159320 |= 0x40000;
		}
		else
		{
			yaw = 0;
			pitchClamp = 0;
			D_80159320 &= 0xFFFBFFFF;
		}
	}
	else
	{
		D_80159320 &= 0xFFFBFFFF;
		pitchClamp = 0;
		yaw = 0;
		if ((currentControllerStates[0].button & BUTTON_R) && (D_80052B34->flags & VEHICLE_FLAG_AIRBORNE))
		{
			D_801591BC = 1;
		}
		else
		{
			D_801591BC = 0;
		}
	}

	D_80158FF0 = 0;

	if (!D_80159048)
	{
		bestScore = 0x17E8;
		/* Only allocated slots hold a target. Visit them from the highest. */
		for (word = ARRAY_COUNT(alienSlotUsed) - 1; word >= 0; word--)
		{
			used = alienSlotUsed[word];
			for (scanIndex = word * 32 + 31; used != 0; used <<= 1, scanIndex--)
			{
				if ((s32)used >= 0)
				{
					continue;
				}
				scanAlien = &alienInstances[scanIndex];

				if (scanAlien->typeIndex >= ALIEN_HCU)
				{

					if (!(scanAlien->flags & 0x00100000) && !(scanAlien->flags & 0x00400000) &&
						(scanAlien->typeIndex != ALIEN_NULL) && (scanAlien->typeIndex != ALIEN_HUMAN))
					{
						nextX = (worldX - scanAlien->positionX) >> 1;
						nextZ = (worldZ - scanAlien->positionZ) >> 1;
						if ((u32)((nextX * nextX) + (nextZ * nextZ)) < 0x3C8000)
						{
							cosVal = Atan2s((f32)nextX, (f32)nextZ);
							diff = func_800F9C50_108C00(D_80052B34->facing - D_80052B2C->heading, cosVal) - 0x8000;
							if (diff < -0x8000)
							{
								diff += 0x10000;
							}
							if (diff < 0)
							{
								diff = -diff;
							}
							if (diff < bestScore)
							{
								bestScore = diff;
								bestIndex = scanIndex;
							}
						}
					}
				}
			}
		}

		if (bestIndex == -1)
		{
			D_80158FEC = NULL;
		}
		else
		{
			D_80158FEC = &alienInstances[bestIndex];
		}
	}

	targetAlien = D_80158FEC;
	if (targetAlien != NULL)
	{
		nextX = (worldX - targetAlien->positionX) >> 1;
		nextZ = (worldZ - targetAlien->positionZ) >> 1;
		targetDist = (s32)sqrtf((f32)((nextX * nextX) + (nextZ * nextZ)));
	}

	if (currentControllerStates[0].button & BUTTON_R)
	{
		work.player = D_80052B34;
	}
	else
	{
		targetAlien = D_80158FEC;
		if (targetAlien != NULL)
		{
			diff = Atan2s((f32)targetDist, (f32)((targetAlien->positionY - worldY) >> 1));
			work.player = D_80052B34;
			yaw = diff;
		}
		else
		{
			yaw = 0;
			work.player = D_80052B34;
		}
		D_80159048 = 0;
	}

	if (yaw >= 0x1F41)
	{
		yaw = 0x1F40;
	}

	if ((work.player->typeIndex == VEHICLE_ADAM) || (work.player->flags & VEHICLE_FLAG_AIRBORNE))
	{
		if (yaw < -0x1F40)
		{
			yaw = -0x1F40;
		}
	}
	else if (yaw < -0x7D0)
	{
		yaw = -0x7D0;
	}

	if (steerClamp < pitchClamp)
	{
		pitchClamp = steerClamp;
	}

	if (pitchClamp < -steerClamp)
	{
		pitchClamp = -steerClamp;
	}

	diff = func_800F9C50_108C00(D_80052B2C->heading, pitchClamp);
	work.value = -diff < diff ? diff : -diff;

	if (work.value < D_8015929C)
	{
		D_80052B2C->heading = pitchClamp;
	}
	else
	{
		work.value = diff < 0 ? D_8015929C : -D_8015929C;
		D_80052B2C->heading += work.value;
	}

	if ((currentLevel == LEVEL_SIBERIA) && (D_80052B34->typeIndex == VEHICLE_SIBERIA_SKORPION_RAV))
	{
		steerClamp = D_80052B2C->heading;
		if (steerClamp >= 0)
		{
			work.value = steerClamp;
		}
		else
		{
			work.value = -steerClamp;
		}

		if (work.value < 0x4000)
		{
			cosVal = (s16)(((f64)(f32)coss(steerClamp) * (1.0 / 32768.0)) * 2608.0);
			if (yaw < cosVal)
			{
				yaw = cosVal;
			}
		}
	}

	diff = func_800F9C50_108C00(D_80159318, yaw);
	work.value = -diff < diff ? diff : -diff;

	if (work.value < 0x190)
	{
		D_80159318 = yaw;
	}
	else
	{
		work.value = diff < 0 ? 0x190 : -0x190;
		D_80159318 += work.value;
	}

	if (type->arcOfFire < 0)
	{
		D_80052B2C->heading += 0x8000;
	}

	work.player = D_80052B34;
	if ((work.player->flags & VEHICLE_FLAG_AIRBORNE) && (vehicleTypes[work.player->typeIndex].typeFlags & 0x20000000))
	{
		D_80159318 = -work.player->pitch;
	}

	D_8015F9F0 = 0x2C;
	diff = work.player->facing - D_80052B2C->heading;
	trigValue = coss(diff & 0xFFFF); nextX = (s32)((((f64)(f32)(coss((u16)D_80159318)) * (1.0 / 32768.0)) * ((f64)(f32)trigValue * (1.0 / 32768.0)) * 2000.0) + (f64)worldX);
	work.value = (s32)((((f64)(f32)sins((u16)D_80159318) * (1.0 / 32768.0)) * 2000.0) + (f64)worldY);
	diff = D_80052B34->facing - D_80052B2C->heading;
	trigValue = sins(diff & 0xFFFF); nextZ = scanIndex = (s32)((((f64)(f32)(coss((u16)D_80159318)) * (1.0 / 32768.0)) * ((f64)(f32)trigValue * (1.0 / 32768.0)) * 2000.0) + (f64)worldZ);

	work.value = nextX ? work.value : work.value;
	bestScore = D_801493A0 << 8;
	if (nextX < bestScore)
	{
		scale = (f32)(bestScore - worldX) / (f32)(nextX - worldX);
		nextX = bestScore;
		work.value = (s32)((f32)worldY + ((f32)(work.value - worldY) * scale));
		nextZ = (s32)((f32)worldZ + ((f32)(nextZ - worldZ) * scale));
	}

	bestScore = D_801493A4 << 8;
	if (nextZ < bestScore)
	{
		scale = (f32)(bestScore - worldZ) / (f32)(nextZ - worldZ);
		nextZ = bestScore;
		nextX = (s32)((f32)worldX + ((f32)(nextX - worldX) * scale));
		work.value = (s32)((f32)worldY + ((f32)(work.value - worldY) * scale));
	}

	bestScore = D_80149398 << 8;
	if (bestScore < nextX)
	{
		scale = (f32)(bestScore - worldX) / (f32)(nextX - worldX);
		nextX = bestScore;
		work.value = (s32)((f32)worldY + ((f32)(work.value - worldY) * scale));
		nextZ = (s32)((f32)worldZ + ((f32)(nextZ - worldZ) * scale));
	}

	bestScore = D_8014939C << 8;
	if (bestScore < nextZ)
	{
		scale = (f32)(bestScore - worldZ) / (f32)(nextZ - worldZ);
		nextZ = bestScore;
		nextX = (s32)((f32)worldX + ((f32)(nextX - worldX) * scale));
		work.value = (s32)((f32)worldY + ((f32)(work.value - worldY) * scale));
	}

	D_80159000.x = nextX;
	D_80159000.y = work.value;
	D_80159000.z = nextZ;

	if (D_80050AD4 == 1)
	{
		selectedInput = type->weapon2;
	}
	else
	{
		selectedInput = type->weapon1;
	}

	animBase = (WeaponType *)&weaponTable[selectedInput];
	animFrame = (u16)animBase->range;
	if (animFrame >= 0x1195)
	{
		((WeaponType *)weaponTable)[selectedInput].range = 0x1194;
	}

	D_801591A8 = 1;
	if (D_80050AD4 == 1) 	{ 		nextX = 1; 	} 	else 	{ 		nextX = 0; 	}  	work.value = D_80158FEC != NULL ? (s32)D_80158FEC : (s32)D_80158FF4;
	func_8012B150_13A100((s32)D_80052B34, nextX, (Vec3s *)D_80158FF4, work.value);

	D_801591B4 = D_801591F8.unk8;
	((WeaponType *)weaponTable)[selectedInput].range = animFrame;
	D_80159028.x = D_801591F8.unk0;
	D_80159028.y = D_801591F8.unk2;
	D_80159028.z = D_801591F8.unk4;
	D_801591A8 = 0;

	if (type->typeFlags & 0x08000000)
	{
		if (D_80050AD4 == 1)
		{
			type->gun2X = restoreSpeed;
		}
		else
		{
			type->gun1X = restoreSpeed;
		}
	}
}

s32 func_800FC1CC_10B17C(void) {
	s32 bestDist;
	s16 i;
	VehicleInstance *playerVehicle;
	VehicleInstance **selected;

	bestDist = 0x7FFFFFFF;
	playerVehicle = D_80052AE8.vehicle;
	i = D_80158FD8;

	if (D_80159320 & 2) {
		return 0;
	}

	if (i--) {
		do {
			VehicleInstance *vehicle = &vehicleInstances[D_80158E80[i]];

			if (vehicle->typeIndex != VEHICLE_SIBERIA_FREIGHT) {
				if (vehicle != D_80052B34) {
					s32 x = (D_80052B34->positionX - vehicle->positionX) >> 4;
					s32 y = (D_80052B34->positionY - vehicle->positionY) >> 4;
					s32 z = (D_80052B34->positionZ - vehicle->positionZ) >> 4;
					s32 dist = (x * x) + (y * y) + (z * z);

					if (dist < bestDist) {
						bestDist = dist;
						D_80158F8C = vehicle;
					}
				}
			}
		} while (i--);
	}

	if (bestDist >= 0x384) {
		if ((u32)(D_80052A8C - D_801409E8_14F998) >= 0x3D) {
			QueueMessage(0xD);
			D_801409E8_14F998 = D_80052A8C;
		}
		D_80158F8C = 0;
		return 0;
	}

	i = 12;
	while (i--) {
		UnkF9230Func80102FA4Point *point = &D_801593F0[i];

		point->pos.x = playerVehicle->positionX;
		point->pos.y = playerVehicle->positionY;
		point->pos.z = playerVehicle->positionZ;
		point->vel.x = 0.0f;
		point->vel.y = 0.0f;
		point->vel.z = 0.0f;
	}

	QueueMessage(9);
	D_80159188.x = 0.0f;
	D_80159188.y = 0.0f;
	D_80159188.z = 0.0f;
	D_80158E60 = 400.0f;
	D_80159320 |= 2;
	D_80159320 &= 0x7FFFFFFF;

	return 1;
}

void func_800FC568_10B518(void) {
	s16 counter;
	UnkF9230Func80102FA4Point *point;
	Vtx *startVtx;

	counter = 12;

	startVtx = vertexCursor;
	while (counter--) {
		point = &D_801593F0[counter];

		vertexCursor->v.ob[0] = (s16)point->pos.x;
		vertexCursor->v.ob[1] = (s16)point->pos.y;
		vertexCursor->v.ob[2] = (s16)point->pos.z;
		vertexCursor->v.flag = 0;
		vertexCursor->v.tc[0] = 0;
		vertexCursor->v.tc[1] = 0;
		vertexCursor->v.cn[0] = 0x8E;
		vertexCursor->v.cn[1] = 0x63;
		vertexCursor->v.cn[2] = 0x3C;
		vertexCursor->v.cn[3] = 0xFF;
		vertexCursor++;
	}

	gDPPipeSync(D_8005BB30++);
	gSPVertex(D_8005BB30++, startVtx, 12, 0);
	gSPLine3D(D_8005BB30++, 0, 1, 0);
	gSPLine3D(D_8005BB30++, 1, 2, 0);
	gSPLine3D(D_8005BB30++, 2, 3, 0);
	gSPLine3D(D_8005BB30++, 3, 4, 0);
	gSPLine3D(D_8005BB30++, 4, 5, 0);
	gSPLine3D(D_8005BB30++, 5, 6, 0);
	gSPLine3D(D_8005BB30++, 6, 7, 0);
	gSPLine3D(D_8005BB30++, 7, 8, 0);
	gSPLine3D(D_8005BB30++, 8, 9, 0);
	gSPLine3D(D_8005BB30++, 9, 10, 0);
	gSPLine3D(D_8005BB30++, 10, 11, 0);
	gDPPipeSync(D_8005BB30++);
}

void func_800FC7E0_10B790(s8 arg0, s8 arg1, s16 *arg2, s16 *arg3) {
	RoadTileInfo *entry;
	u16 result;
	TerrainObjectCell *tile;
	u8 idx;

	tile = &terrainHeightmap[arg1].objects[arg0];
	
	entry = D_801407F4_14F7A4;
	idx = tile->terrainType;
	if (tile->flag10) {
		idx += 16;
	}
	*arg2 = entry[idx].mapX;
	*arg3 = entry[idx].mapZ;
	result = func_800B325C_C220C_U16(arg0, arg1, 0xFFFF);
	if ((s16)(((result & 0x4000) == 0) ^ ((arg0 & 1) == 0)) != 0) {
		*arg2 = 0x100 - *arg2;
	}
	if ((s16)(((result & 0x2000) == 0) ^ ((arg1 & 1) == 0)) != 0) {
		*arg3 = 0x100 - *arg3;
	}
}

// initialize NPC vehicle path following during level/vehicle initialization
void func_800FC90C_10B8BC(VehicleInstance *arg0, s16 *arg1) {
	s16 sp36;
	s16 sp34;
	s16 v0 = arg1[0];
	s16 v1 = arg1[1];

	func_800FC7E0_10B790((s8)v0, (s8)v1, &sp36, &sp34);
	SetVehiclePositionX(arg0, (f32)((v0 << 8) + sp36));
	SetVehiclePositionZ(arg0, (f32)((v1 << 8) + sp34));
	arg0->roadTargetX = (v0 << 8) + sp36;
	arg0->roadTargetZ = (v1 << 8) + sp34;
	arg0->roadTileX = v0;
	arg0->roadTileZ = v1;
	arg0->roadSpeedPercent = 10;
	arg0->flags |= VEHICLE_FLAG_PATH_GUIDED;
	switch (arg1[4]) {
	case 0:
		arg0->roadDirectionMask = 8;
		break;
	case 0x4000:
		arg0->roadDirectionMask = 1;
		break;
	case 0x8000:
		arg0->roadDirectionMask = 4;
		break;
	default:
		arg0->roadDirectionMask = 2;
	}
}

// vehicleinstances initialization when file loads; only one call through func_80070440_7F3F0
void func_800FCA5C_10BA0C(void) {
	VehicleInstance *vehicle;
	VehicleType *type;
	Unk80259490 *spawn;
	f32 squaredRadius;
	s32 i;
	s32 buildingIndex;
	f64 scale;
	s16 groundY;
	s16 spawnValue;


	D_80159300 = 0;
	D_8013FD88_14ED38 = 0;
	if (vehicleTypes[0].penalty != 0x3039) {
		func_80006DAC_79AC(0, 1);
		return;
	}

	{
		VehicleType *typeWalker;
		for (typeWalker = &vehicleTypes[0x14]; typeWalker-- >= &vehicleTypes[1];){
			if ((currentLevel != LEVEL_AMERICA) || (typeWalker != &vehicleTypes[0xD])) {
				squaredRadius = (f32)(SQ(typeWalker->width >> 1) + SQ(typeWalker->length >> 1));
				if (typeWalker->collisionType != 1) {
					squaredRadius += (f32)SQ(typeWalker->height >> 1);
				}
				typeWalker->collisionRadiusSquared = (s32)squaredRadius;
				typeWalker->collisionRadius = sqrtf(squaredRadius);
			}
		}
	}

	D_80158FD8 = 0;
	D_80159268 = 0;
	D_80159318 = 0;
	D_801591EA = 0;
	D_80159226 = 0;
	D_801591BC = 0;
	D_801591F4 = 0;
	D_80159246 = 0;
	D_80159248 = 0;
	D_8015926C = 0x7D0;
	pauseMenuQuitConfirm = 0;
	D_8015930E = 0;
	D_80158E64 = 0;
	D_80050AD4 = D_80050AD0 = 0;
	D_801591AC = 0;
	D_80159320 = 0;
	drowningCounter = 0;
	D_8015920C = 0;
	D_80159260 = 0;
	D_80158E78 = 0;
	D_80159262 = 0;
	D_80159304 = 0x6E;
	D_801591C4 = 0;
	D_80159274 = 0;
	D_8015F9EC = 0;
	D_801591A8 = 0;
	D_80159236 = 0;
	D_8015925C = 0;
	D_80159258 = 0;
	D_80159048 = 0;
	D_80159250 = 0;
	D_8015904C = 0;
	D_801593EA = 0;
	D_80052B34 = 0;
	D_80052B2C = &D_80052AE8;
	D_80159264 = 0;
	D_80159238 = 0.0f;
	D_8015923C = 0.0f;
	D_80159272 = 0;
	cameraBumpOffset = 0;
	cameraBumpVelocity = 0;
	D_801591C0 = 0;
	pauseMenuAlpha = 0;
	D_80158F80 = 0;
	D_801493D8 = 1;
	D_80159240 = 0x125C;
	D_80159242 = 0x38;
	D_8015929E = 0;
	D_8015929C = 0x4B0;
	D_8014ED04 = 0x186A0;
	D_801591C2 = 0;
	D_80159020 = (VehicleInstance *)&D_80159028;
	D_80158F90 = 0;
	D_80158FEC = 0;
	D_80158FF4 = &D_80159000.x;
	D_80149438 = 0;
	D_8015930C = D_80159234 = 0;
	D_80047724 = 6;
	D_80047726 = 0x258;
	D_80047728 = 0x4B0;

	i = 50;
	while (i--) {
		D_80159050[i].x = D_80159050[i].y = D_80159050[i].z = 0;
	}

	scale = 0.01;
	for (i = 128; i--;) {
		vehicle = &vehicleInstances[i];
		spawn = &vehicleStartInfos[i];
		spawnValue = spawn->unk6;
		type = &vehicleTypes[(u8)spawnValue & 0xFF];
		vehicle->typeIndex = (u8)(spawnValue + type->penalty * 0);
		func_800FAE84_109E34(vehicle);
		SetVehiclePositionX(vehicle, (spawn->unk0 << 8) + 0x80);
		SetVehiclePositionZ(vehicle, (spawn->unk2 << 8) + 0x80);
		buildingIndex = func_8011E6FC_12D6AC(vehicle->positionX, vehicle->positionZ, &groundY);
		SetVehiclePositionY(vehicle, groundY);
		if (buildingIndex != -1) {
			vehicle->flags |= VEHICLE_FLAG_ON_BUILDING;
		}
		vehicle->direction = 0x4000U - spawn->unk8;
		vehicle->facing = 0x4000 - spawn->unk8;
		vehicle->spawnIndexAndPathState = ((u8)i & 0x3F) | (vehicle->spawnIndexAndPathState & 0xFFC0);
		vehicleLockCategory[i] = spawn->unkE;
		if ((spawn->unk6 != 0) || (i == 0)) {
			vehicle->flags |= 0x8000 | VEHICLE_FLAG_NEEDS_COLLISION;
		}
		// type 0x12 = the boulder blocking Red Mountain; meaning if stage 1 has been beaten, do not spawn the boulder 
		if ((currentLevel == LEVEL_GREECE) && (vehicle->typeIndex == VEHICLE_GREECE_SAPWORTH_CAMEL_STATIC) && (beaconsDeployed > 0)) {
			vehicle->flags &= 0x7FFF;
		}
		// america type 0xD is the unused Alien Tank- meaning the NPC pathing func runs for every vehicle EXCEPT that, probably just to avoid bugs
		if ((spawn->unkC & 0x400) && ((currentLevel != LEVEL_AMERICA) || (vehicle->typeIndex != VEHICLE_AMERICA_ALIEN_TANK))) {
			func_800FC90C_10B8BC(vehicle, &spawn->unk0); // initialize NPC pathing; func immediately above this one
		}
		spawnValue = spawn->unkA;
		if ((s32)(u32)spawnValue == 1) {
			vehicle->fuel = 1;
		} else {
			vehicle->fuel = (f32)(type->maxFuel << 8) * ((f32)spawnValue * scale);
		}
		vehicle->hitPoints = (f32)(u32)type->hitPoints * ((f32)spawn->unk10 * scale);
	}

	if (D_80158FD8 == 1) {}
	func_800FAD10_109CC0();
	func_800FD510_10C4C0(0, 0);
	func_800FB504_10A4B4();
	if (currentLevel == LEVEL_COMET) {
		D_80159320 |= 0x20000;
	}
}


void func_800FD0EC_10C09C(void) {
	D_80159310 += 2;
	D_8015930C += D_80159310;
	if (D_8015930C >= 0x261A) {
		D_8015930E = 0;
		D_8015930C = 0x2619;
		D_8015920C = 0;
	}
	if (D_80052B34->fuel == 0) {
		D_8015930E = 0;
		D_8015920C = 0;
	}
}

void func_800FD168_10C118(void) {
	D_80159310 += 1;
	D_8015930C += D_80159310;
	if (D_8015930C >= 0x1195) {
		D_8015930E = 0;
		D_8015930C = 0x1194;
		D_8015920C = 0;
	}
	if (D_80052B34->fuel == 0) {
		D_8015930E = 0;
		D_8015920C = 0;
	}
}

void func_800FD218_10C1C8(void) {
	if (D_80159310++ >= 0x15) {
		D_8015930E = 0;
		D_8015920C = 0;
	}
	D_80052B34->flags |= VEHICLE_FLAG_AIRBORNE;
	D_80159304 = func_800065A4_71A4(0, 0x6E, D_80159310 * 2978);
}

// case 1 from func_800FD410_10C3C0
void func_800FD2AC_10C25C(void) {
	if (D_80052B34->fuel != 0 && D_8015920C == 0) {
		D_8015930E = 1;
		D_8015920C = (s32)func_800FD0EC_10C09C;
		D_80159310 = 0;
	}
}

// case 3 from func_800FD410_10C3C0
void func_800FD2F8_10C2A8(void) {
	if (D_80052B34->fuel != 0 && D_8015920C == 0) {
		D_8015930E = 1;
		D_8015920C = (s32)func_800FD0EC_10C09C;
		D_80159310 = 0;
	}
}

// case 7 from func_800FD410_10C3C0
void func_800FD344_10C2F4(void) {
	if (D_80052B34->fuel != 0 && D_8015920C == 0) {
		D_8015930E = 1;
		D_8015920C = (s32)func_800FD168_10C118;
		D_80159310 = 0;
	}
}

extern void func_800FD218_10C1C8(void);

// case 5 from func_800FD410_10C3C0 ; notably, doesnt check for fuel like other cases, and immediately flags vehicle airborne
void func_800FD390_10C340(void) {
	if (D_8015920C == 0) {
		D_8015930E = 1;
		D_8015920C = (s32)func_800FD218_10C1C8;
		D_80159310 = 0;
		D_80052B34->flags |= VEHICLE_FLAG_AIRBORNE;
		MoveVehicleY(D_80052B34, 1.0f);
		D_80052B34->targetSurfaceClearance++;
	}
}

// called as part of vehicle activation when player enters a new vehicle
// check vehicle's 0x58 value in vehicletypes table; seem to all be flying vehicles; many vehicles have 0 so no case happens
void func_800FD410_10C3C0(VehicleType *type) {
	switch (type->engineMode) {
	case 1: // greece green plane, training plane, red plane; java b25 eagle, p48 gryphon, zero plane
		func_800FD2AC_10C25C();
		break;
	case 3: // java gyrocopter; america hughes, huey; siberia hangman b, vtol, mk3 halo
		func_800FD2F8_10C2A8();
		break;
	case 5: // america alien tank
		func_800FD390_10C340();
		break;
	case 7: // america ufo
		func_800FD344_10C2F4();
		break;
	}
	// java type 7 is the Howitzer (only one instance in the Shield Generator area); set its default aiming pitch slightly elevated above normal
	if ((currentLevel == LEVEL_JAVA) && (((s32) (type - vehicleTypes)) == 7)) {   
		D_80159318 = -0xFB4;
	}
}

void func_800FD4D4_10C484(void *arg0) {
	u8 temp_v0;
	temp_v0 = *(u8 *)((u8 *)arg0 + 0x58);
	if ((temp_v0 == 2) || (temp_v0 == 4) || (temp_v0 == 8)) {
		D_8015930C = 0;
		D_80159310 = 0;
		D_8015920C = 0;
	}
}

// Set new player vehicle
void func_800FD510_10C4C0(s32 arg0, s16 arg1) {
	Unk80052B2C *playerData;
	VehicleType *type;
	s32 wasAudioActive;

	wasAudioActive = 0;
	if (IsShieldActive(2, D_80052B2C->unk35) != 0) {
		DeleteShieldEntry(2, D_80052B2C->unk35);
		wasAudioActive = 1;
	}

	playerData = &(&D_80052AE8)[(s16)arg0];
	playerData->vehicleIndex = arg1;
	D_80159318 = 0;

	playerData->vehicle = &vehicleInstances[playerData->vehicleIndex];
	D_80052B34 = playerData->vehicle;
	type = &vehicleTypes[D_80052B34->typeIndex];

	if (type->arcOfFire < 0) {
		playerData->heading = -0x7FFF;
	} else {
		playerData->heading = 0;
	}

	D_801591EA = 0;
	D_80052B34->targetSurfaceClearance = 0xFA;
	D_801493DC = 0;
	D_80159230 = 0;
	D_8015F9EC = 0;
	D_80052B34->flags |= VEHICLE_FLAG_NEEDS_COLLISION;

	func_800FD410_10C3C0(type);

	if (D_80052B34->typeIndex != VEHICLE_ADAM) {
		D_8015930A = D_80159232;
		D_8015930C = D_80159234;
		D_8013FD88_14ED38 = 1;
		func_80001144_1D44(0x10, 0, 0);
		QueueMessage(vehicleTypes[D_80052B34->typeIndex].entryMessageId);
		GiveVehicleWeapon();
	}

	if (type->weapon1 != 0) {
		D_80050AD4 = 0;
	} else {
		D_80050AD4 = 4;
	}

	if (wasAudioActive != 0) {
		AddShield(2, (u8)arg1);
	}

	D_80052B34->direction = D_80052B34->facing;
	D_80052B34->elevation = 0;
	D_80052B34->incrementX = 0.0f;
	D_80052B34->incrementY = 0.0f;
	D_80052B34->incrementZ = 0.0f;

	if (D_8014940E != 0) {
		D_8013B910_14A8C0[1] = 0x12C;
		D_8013B910_14A8C0[2] = 0x12C;
	}

	if ((D_80052B34->typeIndex != VEHICLE_ADAM) && (D_80052B34->fuel == 0) && ((currentLevel != LEVEL_JAVA) || (D_80052B34->typeIndex != VEHICLE_JAVA_ACK_ACK))) {
		func_801371B8_146168(0, 0x37, D_80052B34->positionX, D_80052B34->positionY, D_80052B34->positionZ, -1.0f);
	} else {
		func_801371B8_146168(0, type->enterSoundId, D_80052B34->positionX, D_80052B34->positionY, D_80052B34->positionZ, -1.0f);
	}

	D_801591D8 = 0;
	D_801591D6 = 0;
	D_8004DCAC = (f32)D_80052B34->positionX;
	D_8004DCB0 = (f32)D_80052B34->positionZ;
	D_8004DCB4 = (f32)D_80052B34->positionX;
	D_8004DCB8 = (f32)D_80052B34->positionZ;
}

void func_800FD858_10C808(s16 arg0) {
	VehicleInstance *vehicle;
	Unk80259490 *spawnData;
	s32 i;
	s16 yRotation;
	s32 buildingIndex;

	i = D_80158FD8;
	while (i--) {
			if (arg0 == D_80158E80[i]) {
				vehicle = &vehicleInstances[arg0];
				if (vehicle->fuel == 0) {
					vehicle->fuel = vehicleTypes[vehicle->typeIndex].maxFuel << 8;
				} else if (IsShieldActive(2, arg0) != 0) {
					DeleteShieldEntry(2, arg0);
					vehicle->fuel = vehicleTypes[vehicle->typeIndex].maxFuel << 8;
				} else {
					return;
				}
				return;
			}
	}

	vehicle = &vehicleInstances[arg0];
	vehicle->flags |= (0x8000 | VEHICLE_FLAG_NEEDS_COLLISION);
	func_800FAD10_109CC0();
	spawnData = &vehicleStartInfos[arg0];
	vehicle->hitPoints = vehicleTypes[vehicle->typeIndex].hitPoints;
	SetVehiclePositionX(vehicle, (spawnData->unk0 << 8) + 0x80);
	SetVehiclePositionZ(vehicle, (spawnData->unk2 << 8) + 0x80);
	buildingIndex = func_8011E6FC_12D6AC(vehicle->positionX, vehicle->positionZ, &yRotation);
	SetVehiclePositionY(vehicle, yRotation);
	if (buildingIndex != -1) {
		vehicle->flags |= VEHICLE_FLAG_ON_BUILDING;
	}
	vehicle->direction = 0x4000U - spawnData->unk8;
	vehicle->facing = 0x4000 - spawnData->unk8;
	vehicle->fuel = (s16)((f32)spawnData->unkA * 0.01 * (f32)(vehicleTypes[spawnData->unk6].maxFuel << 8));
	vehicle->hitPoints = vehicleTypes[vehicle->typeIndex].hitPoints;
}

void func_800FDB00_10CAB0(void) {
	func_800156C8_162C8(0x10);
	D_801591AC = 4;
	func_800E7B20_F6AD0((s32)D_80052B34, 3);
	D_80159314 = 0x5A;
	D_80052B2C->unk1C = 0x5DC;
}

void func_800FDB58_10CB08(VehicleInstance *arg0) {
	func_80124170_133120(arg0->positionX, arg0->positionY, arg0->positionZ, 0x1D4C0, 0xDAC, arg0);
	func_800FDD8C_10CD3C(arg0);
	CreateNukeEffect(arg0->positionX, arg0->positionY, arg0->positionZ, 5);
	CreateCrater((s16)(arg0->positionX >> 8), (s16)(arg0->positionZ >> 8), 0);
	func_800072CC_7ECC(0x1C);
	if (!(vehicleInstances[D_80159316].flags & 0x8000)) {
		func_80006DAC_79AC(0x50, 0);
	}
}

void func_800FDC30_10CBE0(s16 arg0) {
	VehicleInstance *v;
	VehicleInstance *v2;
	s32 i;

	v = &vehicleInstances[D_80158E80[arg0]];
	v->flags &= 0x7FFF;
	D_80159320 |= 0x2000;
	switch (currentLevel) {
	case LEVEL_GREECE:
		switch (v->typeIndex) {
		case VEHICLE_GREECE_TRAINING_TARGET: // plane training target balloons
			i = 127;
			v2 = &vehicleInstances[127];
			do {
				if ((v2->typeIndex == VEHICLE_GREECE_TRAINING_TARGET) && (v2->flags & 0x8000)) {
					return;
				}
				v2--;
			} while (i--);
			D_8004DC58 = 5; // sets case 5 in Greece's ExecuteAirportTraining- targets destroyed and waiting for player to land plane
			break;
		case VEHICLE_GREECE_TRANSPORT_TRUCK: // Ambulance
			AddToHumanKilledCount(0xA); // failing ambulance mission adds 10 to human counter; 2 more are added by a different func since ambulance is an NPC vehicle
			return;
		}
		break;
	case LEVEL_SIBERIA:
		if (v->typeIndex == VEHICLE_SIBERIA_SCUD_MISSILE) { // scud missile!
			func_800FDB00_10CAB0();
		}
		break;
	}
}

void func_800FDD48_10CCF8(s16 arg0) {
	s16 temp_v0 = func_800FADF8_109DA8(arg0);
	if (temp_v0 != -1) {
		func_800FDC30_10CBE0(temp_v0);
	}
}

// AI - Mark a vehicle as destroyed, clearing its active flag and updating the tracked-vehicle list
void func_800FDD8C_10CD3C(VehicleInstance *arg0)
{
	s16 i = 0x80;
	while (i-- && arg0 != &vehicleInstances[i]);

	if (i >= 0)
	{
		func_800FDD48_10CCF8(i);
	}
}

void func_800FDE00_10CDB0(void) {
	extern VehicleInstance *D_80158F8C;

	if ((D_80159320 & 2) && (D_80158F8C->entityKind == -2)) {
		D_80158F8C->incrementX = D_80159188.x;
		D_80158F8C->incrementY = D_80159188.y;
		D_80158F8C->incrementZ = D_80159188.z;
		D_80158F8C->speed = 0;
		D_80158F8C->forwardSpeed = 0.0f;
		D_80158F8C->flags |= (VEHICLE_FLAG_NEEDS_COLLISION | VEHICLE_FLAG_AIRBORNE);
		D_80158F8C = 0;
		D_80159320 &= ~2;
		D_80159320 |= 0x80000000;
	}
}

// AI - Eject the player from a destroyed vehicle and find a safe landing spot on the ground (disembark)
void func_800FDEA8_10CE58(Unk80052B2C *arg0, s32 arg1)
{
	VehicleInstance *vehicle;
	VehicleInstance *player;
	s16 halfTypeUnk36;
	s16 halfTypeUnk34;
	VehicleType *type;
	s32 changedAudio;
	u16 yaw;
	volatile s16 scanIndex;
	s16 temp;
	union
	{
		s16 signedValue;
		u16 unsignedValue;
	} scanAngle;
	f32 tmpA;
	f32 tmpB;
	s16 offset;
	f64 scale;
	s32 foundSpot;
	s16 s0;
	s16 s1;
	s16 lockX;
	s16 lockZ;
	s16 lockY;
	s16 priorIndex;
	s16 s3;
	s16 i;
	s32 hitAdjusted;
	s32 stepCount;
	s32 maxStepCount;
	union
	{
		s32 signedValue;
		u32 unsignedValue;
	} iterationCount;
	if (arg0) {} vehicle = arg0->vehicle;
	player = vehicleInstances;
	hitAdjusted = vehicle->typeIndex;
	type = (VehicleType *)(s32)&vehicleTypes[hitAdjusted];
	changedAudio = 0;
	halfTypeUnk36 = vehicleTypes[hitAdjusted].length >> 1;
	halfTypeUnk34 = vehicleTypes[hitAdjusted].width >> 1;
	hitAdjusted = 0; foundSpot = 0;
	stepCount = 0;
	if (vehicle->typeIndex != VEHICLE_ADAM)
	{
		if ((type->unk59 == 4) || (type->unk59 == 8))
		{
			D_80158E74 = D_80052B34;
			D_80159234 = D_8015930C;
			D_80159232 = D_8015930A;
			D_8015930C = 0;
			D_8015930A = 0;
		}
		else
		{
			D_80158E74 = 0;
		}
		if (IsShieldActive(2, (u8)arg0->vehicleIndex) != 0)
		{
			DeleteShieldEntry(2, (u8)arg0->vehicleIndex);
			changedAudio = 1;
		}
		if (D_8015920C != 0)
		{
			D_8015930E = 0;
			D_8015930C = 0;
			D_80159310 = 0;
			D_8015920C = 0;
		}
		func_800FDE00_10CDB0();
		vehicleInstances[0].typeIndex = 0;
		vehicleInstances[0].flags = (s16)vehicleTypes[0].typeFlags;
		vehicleInstances[0].direction = vehicle->direction;
		vehicleInstances[0].elevation = vehicle->elevation;
		vehicleInstances[0].facing = vehicle->facing;
		vehicleInstances[0].fuel = 0x2710;
		SetVehicleForwardSpeed(vehicleInstances, (f32)vehicle->speed);
		player->flags |= 0x8000 | VEHICLE_FLAG_INSIDE_PLAY_BOUNDS;
		if (player->hitPoints <= 0)
		{
			player->hitPoints = 1;
		}
		else
		{
			player->hitPoints = player->hitPoints;
		}
		D_80159320 |= 0x2000;
		if (vehicle->flags & VEHICLE_FLAG_UNDER_BUILDING)
		{
			player->flags |= VEHICLE_FLAG_UNDER_BUILDING;
		}
		SetVehiclePositionY(player, (f32)vehicle->positionY);
		yaw = vehicle->facing + 0x4000;
		halfTypeUnk36 += 0x24;
		halfTypeUnk34 += 0x24;
		if (currentControllerStates[0].stick_x < 0)
		{
			halfTypeUnk34 = -halfTypeUnk34;
		}
		if ((currentControllerStates[0].stick_x >= 0) && (halfTypeUnk34 < 0))
		{
			if (halfTypeUnk34)
			{
			}
			halfTypeUnk34 = -halfTypeUnk34;
		}
		drowningCounter = 0;
		D_8013FD84_14ED34 = 0;
		scanAngle.unsignedValue = 0;
		hitAdjusted = 0;
		if (arg1 != 0)
		{
			maxStepCount = 9;
		}
		else
		{
			maxStepCount = 8;
		}
		scale = 1.414213562;
		i = maxStepCount;
		do
		{
			iterationCount.signedValue = i;
			if (stepCount < maxStepCount)
			{
				stepCount = 0;
				iterationCount.unsignedValue = iterationCount.unsignedValue & -1;
			}
			else
			{
				iterationCount.unsignedValue = iterationCount.unsignedValue | 0;
			}
			scanIndex = i - 1;
			if (iterationCount.signedValue != 0)
			{
				do
				{
					offset = (s16)((s32)(((((f64)((f32)coss((u32)scanAngle.unsignedValue))) * (1.0 / 32768.0)) * ((f64)halfTypeUnk34)) * scale));
					s3 = (s16)((s32)(((((f64)((f32)sins((u32)scanAngle.unsignedValue))) * (1.0 / 32768.0)) * ((f64)halfTypeUnk36)) * scale));
					if (scanIndex == 8)
					{
						SetVehiclePositionX(player, (f32)vehicle->positionX);
						SetVehiclePositionZ(player, (f32)vehicle->positionZ);
					}
					else
					{
						s1 = coss((u32)yaw);
						SetVehiclePositionX(player, (f32)((((f64)vehicle->positionX) + ((((f64)((f32)s1)) * (1.0 / 32768.0)) * ((f64)offset))) - ((((f64)((f32)sins((u32)yaw))) * (1.0 / 32768.0)) * ((f64)s3))));
						s1 = sins((u32)yaw);
						SetVehiclePositionZ(player, (f32)(((((f64)((f32)coss((u32)yaw))) * (1.0 / 32768.0)) * ((f64)s3)) + (((f64)vehicle->positionZ) + ((((f64)((f32)s1)) * (1.0 / 32768.0)) * ((f64)offset)))));
					}
					SaveVehicleCornerGroundHeights(player);
					temp = GetSurfaceHeightsAt(player->positionX, player->positionZ, &lockY, &lockZ, &lockX);
					if (((waterLevel - 0x24) >= lockX) && ((waterLevel - 0x24) < player->positionY))
					{
						hitAdjusted = 1;
						MoveVehicleY(player, -36.0f);
					}
					if ((CheckVehicleCollision(player, 1) == 0) && (player->positionY >= lockY))
					{
						s16 allowed = 1;
						if ((((arg1 == 0) && ((lockX + 0x64) < player->positionY)) && ((waterLevel + 0x64) < player->positionY)) && (stepCount < maxStepCount))
						{
							stepCount++;
							allowed = 0;
						}
						else if (((arg1 == 0) && (player->positionY < (lockX - 0x32))) && (lockZ < (vehicleTypes[0].height + player->positionY)))
						{
							allowed = 0;
						}
						else
						{
							s0 = 0x95;
							do
							{
								if ((D_80259D90[s0].unk0 >= 0xE) && (func_8010EF40_11DEF0((f32)D_80259D90[s0].unk10, (f32)D_80259D90[s0].unk14, (f32)D_80259D90[s0].unk30, (f32)D_80259D90[s0].unk34, (f32)vehicle->positionX, (f32)vehicle->positionZ, (f32)player->positionX, (f32)player->positionZ, &tmpA, &tmpB) != 0))
								{
									allowed = 0;
									break;
								}
							} while (s0--);
						}
						if (allowed != 0)
						{
							foundSpot = 1;
							if ((vehicleTypes[0].height + player->positionY) < lockZ)
							{
								player->flags |= VEHICLE_FLAG_UNDER_BUILDING;
								if (player->positionY < lockY)
								{
									player->positionY = lockY;
								}
							}
							else
							{
								if (temp != (-1))
								{
									player->flags |= VEHICLE_FLAG_ON_BUILDING;
								}
								if (player->positionY < lockX)
								{

									player->positionY = lockX;
								}
							}
							if (arg1 == 0)
							{
								s0 = player->positionX;
								s1 = player->positionY;
								temp = player->positionZ;
								SetVehiclePositionX(player, (f32)vehicle->positionX);
								SetVehiclePositionY(player, (f32)vehicle->positionY);
								SetVehiclePositionZ(player, (f32)vehicle->positionZ);
								D_80159300 = 0x18;
								func_800EA434_F93E4();
								func_800EBD9C_FAD4C(s0, s1, temp);
							}
							else
							{
								playerStateFlags &= ~PLAYER_STATE_FLAG_SWIMMING;
							}
							break;
						}
					}
					{
						if (hitAdjusted != 0)
						{
							hitAdjusted = 0;
							MoveVehicleY(player, 36.0f);
						}
						priorIndex = scanIndex;
						scanAngle.signedValue += (priorIndex & 1) ? (0xA000) : (0x8000);
						scanIndex = (priorIndex - 1) & 0xFFFF;
					}
				} while (priorIndex);
			}
			if (foundSpot == 0)
			{
				SetVehiclePositionY(player, (f32)(player->positionY + 0x14));
			}
		} while (foundSpot == 0);
		if (arg1 != 0)
		{
			player->incrementX = vehicle->incrementX;
			player->incrementY = vehicle->incrementY;
			player->incrementZ = vehicle->incrementZ;
		}
		D_80050AD4 = 0;
		func_800FD510_10C4C0(0, 0);
		player->flags |= VEHICLE_FLAG_AIRBORNE;
		func_801396A8_148658(vehicle->typeIndex);
		if (changedAudio != 0)
		{
			AddShield(2, 0);
		}
		if (arg0 == (&D_80052AE8))
		{
			D_80052B2C->vehicle = vehicleInstances;
		}
		func_800FD4D4_10C484(type);
		func_801371B8_146168(D_80052B34, type->exitSoundId, D_80052B34->positionX, D_80052B34->positionY, D_80052B34->positionZ, -1.0f);
		if (D_8004816A >= ((u8)D_800314C4))
		{
			func_80123AC4_132A74(D_80052B34);
		}
	}
}

void func_800FE910_10D8C0(s32 arg0) {
	func_800039D0_45D0(&D_8013FDA8_14ED58[arg0].unk8, 0, 0, matrixCursor);
}

void func_800FE954_10D904(s32 arg0) {
	D_80052B48.unk0 = 0x7FFF;
	D_80052B48.unk2 = 0;
	D_80052B48.unk4 = 0;
	func_800039D0_45D0(&D_8013FDA8_14ED58[arg0].unk8, &D_80052B48, 0, matrixCursor);
}

void func_800FE9AC_10D95C(s32 arg0) {
	D_80052B48.unk0 = (s16)(D_80052A8C * 8754);
	D_80052B48.unk2 = 0;
	D_80052B48.unk4 = 0;
	func_800039D0_45D0(&D_8013FDA8_14ED58[arg0].unk8, &D_80052B48, 0, matrixCursor);
}

void func_800FEA2C_10D9DC(s32 arg0) {
	Unk80052B40 *entry = &D_8013FDA8_14ED58[arg0].unk8;
	D_80052B40.unk0 = entry->unk0;
	D_80052B40.unk2 = entry->unk2;
	D_80052B40.unk4 = entry->unk4 - D_801591C0 * 2;
	func_800039D0_45D0(&D_80052B40, 0, 0, matrixCursor);
}

void func_800FEAA0_10DA50(s32 arg0) {
	D_80052B48.unk0 = 0;
	D_80052B48.unk2 = (s16)func_800038E0_44E0();
	D_80052B48.unk4 = 0;
	func_800039D0_45D0(&D_8013FDA8_14ED58[arg0].unk8, &D_80052B48, 0, matrixCursor);
}

void func_800FEB04_10DAB4(s32 arg0) {
	D_80052B50.unk0 = 0x37;
	D_80052B50.unk2 = 0x37;
	D_80052B50.unk4 = 0x37;
	func_800039D0_45D0(&D_8013FDA8_14ED58[arg0].unk8, 0, &D_80052B50, matrixCursor);
}

void func_800FEB5C_10DB0C(s32 arg0) {
	if (D_80052B34->flags & VEHICLE_FLAG_AIRBORNE) {
		func_800039D0_45D0(&D_8013FDA8_14ED58[arg0].unk8, 0, 0, matrixCursor);
		return;
	}
	D_80052B48.unk0 = 0;
	D_80052B48.unk2 = GetTerrainSlopeAngle(D_80052B34, (s16)(D_80052B34->facing + 0x4000), vehicleTypes[D_80052B34->typeIndex].width) + D_80052B34->roll;
	D_80052B48.unk4 = GetTerrainSlopeAngle(D_80052B34, D_80052B34->facing, vehicleTypes[D_80052B34->typeIndex].length) - D_80052B34->pitch;
	func_800039D0_45D0(&D_8013FDA8_14ED58[arg0].unk8, &D_80052B48, 0, matrixCursor);
}

void func_800FEC78_10DC28(s32 arg0) {
	D_80052B48.unk0 = 0;
	D_80052B48.unk2 = 0;
	D_80052B48.unk4 = D_801591C2;
	func_800039D0_45D0(&D_8013FDA8_14ED58[arg0].unk8, &D_80052B48, 0, matrixCursor);
}

void func_800FECD4_10DC84(s32 arg0) {
	D_80052B48.unk0 = (s16)((D_80052B34->speed > 0 ? -0xD : 0xD) * D_80052B34->yawVelocity);
	D_80052B48.unk2 = 0;
	D_80052B48.unk4 = (s16)D_801591C2;
	func_800039D0_45D0(&D_8013FDA8_14ED58[arg0].unk8, &D_80052B48, 0, matrixCursor);
}

void func_800FED60_10DD10(s32 arg0) {
	D_80052B48.unk0 = 0;
	D_80052B48.unk2 = 0;
	D_80052B48.unk4 = D_80159246;
	func_800039D0_45D0(&D_8013FDA8_14ED58[arg0].unk8, &D_80052B48, 0, matrixCursor);
}

void func_800FEDBC_10DD6C(s32 arg0) {
	f32 posX;
	f32 posY;
	f32 posZ;
	u8 red;
	u8 green;
	u8 blue;
	s32 dirX;
	f32 tempSin;
	f32 tempCos;

	guMtxXFML(&D_801592C0, 160.0f, 134.0f, -10.0f, &posX, &posY, &posZ);

	if (D_80159320 & 0x400) {
		red = 0x1E;
		if (D_80159320 & 0x40000000) {
			red = 0xC8;
			green = 0x46;
			blue = 0x1E;
		} else {
			green = 0xC8;
			blue = 0x46;
		}

		if (gameplayMode == GAMEPLAY_MODE_NORMAL) {
			CreateSpurtEffect((s16)(s32)posX, (s16)(s32)posY, (s16)(s32)posZ, 0, -0xA, 0, 0x1E, 5, 2, 5, red, green, blue, 0xFF);

			tempSin = (f32)((f32)sins((u16)(D_80052B34->direction + 0x4000)) * (1.0 / 32768.0));
			tempCos = (f32)-((f32)coss((u16)(D_80052B34->direction + 0x4000)) * (1.0 / 32768.0));
			dirX = (s32)(tempSin * 127.0f);

			CreateSpurtEffect(D_80052B34->positionX, D_80052B34->positionY, D_80052B34->positionZ, dirX, 0x50,
				(s32)(tempCos * 127.0f), 0x78, 6, 4, 0x64, 0, 0xFF, 0, 0xFF);

			if (D_80159320 & 0x02000000) {
				D_80159320 &= ~0x02000000;
				CreateSpurtEffect(D_80052B34->positionX, D_80052B34->positionY, D_80052B34->positionZ, dirX, 0x50,
					(s32)(tempCos * 127.0f), 0x78, 6, 0x14, 0x64, 0, 0xFF, 0, 0xFF);
			}

			func_80137130_1460E0(0, 0xAB, (s16)(s32)posX, (s16)(s32)posY, (s32)posZ);
			func_80137130_1460E0(0, 0xD4, (s16)(s32)posX, (s16)(s32)posY, (s32)posZ);
		}
	}

	D_80052B48.unk0 = 0;
	D_80052B48.unk2 = 0;
	D_80052B48.unk4 = (s16)((D_80052A8C * 0x3E8) & 0x1FFF);
	func_800039D0_45D0(&D_8013FDA8_14ED58[arg0].unk8, &D_80052B48, 0, matrixCursor);
}

void func_800FF164_10E114(s32 arg0) {
	D_80052B48.unk0 = 0;
	D_80052B48.unk2 = 0;
	D_80052B48.unk4 = -cameraBumpOffset;
	func_800039D0_45D0(&D_8013FDA8_14ED58[arg0].unk8, &D_80052B48, 0, matrixCursor);
}

void func_800FF258_10E208(s32 arg0) {
	D_80052B48.unk0 = 0;
	D_80052B48.unk2 = (s16)func_800038E0_44E0();
	D_80052B48.unk4 = 0;
	func_800039D0_45D0(&D_8013FDA8_14ED58[arg0].unk8, &D_80052B48, 0, matrixCursor);
}

void func_800FF2BC_10E26C(s32 arg0) {
	D_80052B48.unk0 = 0;
	D_80052B48.unk2 = (s16)func_800038E0_44E0();
	D_80052B48.unk4 = 0;
	D_80052B50.unk0 = 0x3A1;
	D_80052B50.unk2 = 0x3A1;
	D_80052B50.unk4 = 0x3A1;
	func_800039D0_45D0(&D_8013FDA8_14ED58[arg0].unk8, &D_80052B48, &D_80052B50, matrixCursor);
}

void func_800FF334_10E2E4(s32 arg0) {
	D_80052B48.unk0 = 0;
	D_80052B48.unk2 = D_8015930A;
	D_80052B48.unk4 = 0;
	func_800039D0_45D0(&D_8013FDA8_14ED58[arg0].unk8, &D_80052B48, 0, matrixCursor);
}

void func_800FF390_10E340(s32 arg0) {
	f32 sp54;
	f32 sp50;
	f32 sp4C;
	f32 sp48;
	f32 sp44;
	f32 sp40;

	D_80052B40.unk0 = D_8013FDA8_14ED58[arg0].unk8.unk0;
	D_80052B40.unk2 = D_8013FDA8_14ED58[arg0].unk8.unk2;
	D_80052B40.unk4 = D_8013FDA8_14ED58[arg0].unk8.unk4 + D_80159312;
	func_800039D0_45D0(&D_80052B40, 0, 0, matrixCursor);
	guMtxCatL(matrixCursor, &D_801592C0, &D_801592C0);

	guMtxXFML(&D_801592C0, 0.0f, 0.0f, 0.0f, &sp54, &sp50, &sp4C);
	guMtxXFML(&D_801592C0, 0.0f, 0.0f, 4096.0f, &sp48, &sp44, &sp40);

	sp48 = sp48 - sp54;
	sp44 = sp44 - sp50;
	sp40 = sp40 - sp4C;
	D_8015927E = Atan2s(sp48, sp40);
	D_80159280 = -Atan2s(sqrtf((sp48 * sp48) + (sp40 * sp40)), sp44);

	guMtxXFML(&D_801592C0, 4096.0f, 0.0f, 0.0f, &sp48, &sp44, &sp40);

	sp48 -= sp54;
	sp44 -= sp50;
	sp40 -= sp4C;
	D_80159282 = -Atan2s(sqrtf((sp48 * sp48) + (sp40 * sp40)), sp44);
	guMtxXFML(&D_801592C0, 0.0f, -34.0f, 0.0f, &D_80159284, &D_80159288, &D_8015928C);
}

void func_800FF5A8_10E558(s32 arg0) {
	D_80052B48.unk0 = D_8015930A;
	D_80052B48.unk2 = 0;
	D_80052B48.unk4 = 0;
	func_800039D0_45D0(&D_8013FDA8_14ED58[arg0].unk8, &D_80052B48, 0, matrixCursor);
}

void func_800FF604_10E5B4(s32 arg0) {
	D_80052B48.unk0 = -D_8015930A;
	D_80052B48.unk2 = 0;
	D_80052B48.unk4 = 0;
	func_800039D0_45D0(&D_8013FDA8_14ED58[arg0].unk8, &D_80052B48, 0, matrixCursor);
}

void func_800FF664_10E614(s32 arg0) {
	D_80052B48.unk0 = D_80159232;
	D_80052B48.unk2 = 0;
	D_80052B48.unk4 = 0;
	func_800039D0_45D0(&D_8013FDA8_14ED58[arg0].unk8, &D_80052B48, 0, matrixCursor);
}

void func_800FF6C0_10E670(s32 arg0) {
	D_80052B48.unk0 = -D_80159232;
	D_80052B48.unk2 = 0;
	D_80052B48.unk4 = 0;
	func_800039D0_45D0(&D_8013FDA8_14ED58[arg0].unk8, &D_80052B48, 0, matrixCursor);
}

void func_800FF720_10E6D0(s32 arg0) {
	D_80052B48.unk0 = 0;
	D_80052B48.unk2 = 0;
	D_80052B48.unk4 = D_80159308;
	func_800039D0_45D0(&D_8013FDA8_14ED58[arg0].unk8, &D_80052B48, 0, matrixCursor);
	guMtxCatL(matrixCursor, &D_801592C0, &D_801592C0);
}

void func_800FF794_10E744(s32 arg0) {
	D_80052B48.unk0 = D_80052B2C->heading;
	D_80052B48.unk2 = 0;
	D_80052B48.unk4 = 0;
	func_800039D0_45D0(&D_8013FDA8_14ED58[arg0].unk8, &D_80052B48, 0, matrixCursor);
	guMtxCatL(matrixCursor, &D_801592C0, &D_801592C0);
}

void func_800FF80C_10E7BC(s32 arg0) {
	s16 temp = D_80052B2C->heading;

	if (temp < 0) {
		temp = 0;
	}

	if (temp >= 0x2711) {
		D_80052B2C->heading = 0x2710;
		temp = 0x2710;
	}

	D_80052B48.unk0 = temp;
	D_80052B48.unk2 = 0;
	D_80052B48.unk4 = 0;
	func_800039D0_45D0(&D_8013FDA8_14ED58[arg0].unk8, &D_80052B48, 0, matrixCursor);
}

void func_800FF88C_10E83C(s32 arg0) {
	s16 temp = D_80052B2C->heading;

	if (temp < -0x2710) {
		D_80052B2C->heading = -0x2710;
		temp = -0x2710;
	}

	if (temp > 0) {
		temp = 0;
	}

	D_80052B48.unk0 = temp;
	D_80052B48.unk2 = 0;
	D_80052B48.unk4 = 0;
	func_800039D0_45D0(&D_8013FDA8_14ED58[arg0].unk8, &D_80052B48, 0, matrixCursor);
}

void func_800FF90C_10E8BC(s32 arg0) {
	D_80052B48.unk0 = 0;
	D_80052B48.unk2 = 0;
	D_80052B48.unk4 = -D_80159318;
	func_800039D0_45D0(&D_8013FDA8_14ED58[arg0].unk8, &D_80052B48, 0, matrixCursor);
	guMtxCatL(&D_801592C0, matrixCursor, &D_801592C0);
}

void func_800FF984_10E934(s32 arg0) {
	D_80052B48.unk0 = 0;
	D_80052B48.unk2 = 0;
	D_80052B48.unk4 = (s16)((-0xFB4) - D_80159318);
	func_800039D0_45D0(&D_8013FDA8_14ED58[arg0].unk8, &D_80052B48, 0, matrixCursor);
	guMtxCatL(&D_801592C0, matrixCursor, &D_801592C0);
}

void func_800FFA00_10E9B0(s32 arg0) {
	f32 sp4C;
	f32 sp48;
	f32 sp44;
	f32 sp40;
	f32 sp3C;
	f32 sp38;

	D_80052B48.unk0 = 0;
	D_80052B48.unk2 = 0;
	if (D_80052B34->typeIndex == VEHICLE_ALPHA_I) {
		D_80052B48.unk4 = (s16)-D_80159318;
	} else {
		D_80052B48.unk4 = 0;
	}

	func_800039D0_45D0(&D_8013FDA8_14ED58[arg0].unk8, &D_80052B48, 0, matrixCursor);
	guMtxCatL(matrixCursor, &D_801592C0, &D_801592C0);

	guMtxXFML(&D_801592C0, 0.0f, 0.0f, 0.0f, &sp4C, &sp48, &sp44);
	guMtxXFML(&D_801592C0, 0.0f, 0.0f, 1000.0f, &sp40, &sp3C, &sp38);

	sp40 -= sp4C;
	sp3C -= sp48;
	sp38 -= sp44;
	D_8015927E = (s16)(0x4000 - Atan2s(sp40, sp38));

	sp40 = sqrtf((sp40 * sp40) + (sp38 * sp38));
	D_80159280 = (s16)-Atan2s(sp40, sp3C);

	guMtxXFML(&D_801592C0, (f32)D_8013FDA8_14ED58[arg0 + 1].unk8.unk0, (f32)D_8013FDA8_14ED58[arg0 + 1].unk8.unk2,
			 (f32)D_8013FDA8_14ED58[arg0 + 1].unk8.unk4, &D_80159284, &D_80159288, &D_8015928C);
	guMtxXFML(&D_801592C0, (f32)D_8013FDA8_14ED58[arg0 + 4].unk8.unk0, (f32)D_8013FDA8_14ED58[arg0 + 4].unk8.unk2,
			 (f32)D_8013FDA8_14ED58[arg0 + 4].unk8.unk4, &D_80159290, &D_80159294, &D_80159298);
}

void func_800FFC3C_10EBEC(s32 arg0) {
	D_80052B48.unk0 = 0;
	if (arg0 & 1) {
		D_80052B48.unk2 = (s16)D_801591CA;
	} else {
		D_80052B48.unk2 = (s16)-D_801591CA;
	}
	D_80052B48.unk4 = 0;
	func_800039D0_45D0(&D_8013FDA8_14ED58[arg0].unk8, &D_80052B48, 0, matrixCursor);
}

void func_800FFCB8_10EC68(s32 arg0) {
	Unk80052B40 *sp = &D_8013FDA8_14ED58[arg0].unk8;

	D_80052B40.unk0 = sp->unk0;
	D_80052B40.unk2 = sp->unk2;
	D_80052B40.unk4 = sp->unk4 - D_801591C0;
	func_800039D0_45D0(&D_80052B40, 0, 0, matrixCursor);
}

// AI - Builds the vehicle's model-view matrix from its position/rotation and draws it
void func_800FFD28_10ECD8(VehicleInstance *arg0) {
	VehicleType *typePtr;
	s16 yOffset;

	typePtr = &vehicleTypes[arg0->typeIndex];

	func_800039D0_45D0(NULL, NULL, &D_800311A0, matrixCursor);

	gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);

	D_80052B40.unk0 = arg0->positionX;
	D_80052B40.unk2 = arg0->positionY;
	D_80052B40.unk4 = arg0->positionZ;

	D_80052B48.unk0 = (s16)(0x4000 - arg0->facing);
	D_80052B48.unk2 = (s16)-arg0->roll;
	D_80052B48.unk4 = arg0->pitch;

	if ((waterLevel == arg0->positionY) && !(typePtr->typeFlags & 0x100)) {
		D_80052B48.unk2 = (s16)(s32)(((f32)sins(((s16)D_80052A8C & 0x1F) << 11) * (1.0 / 32768.0)) * 512.0) + D_80052B48.unk2;
		D_80052B48.unk4 = (s16)(s32)(((f32)coss(((s16)D_80052A8C & 0x1F) << 11) * (1.0 / 32768.0)) * 512.0) + D_80052B48.unk4;
	}

	if (typePtr->flightSpecIndex != 0) {
		D_80052B40.unk2 += D_80140768_14F718[typePtr->flightSpecIndex].modelYOffset;
	}

	if ((arg0->typeIndex == VEHICLE_AMERICA_MONSTER_BUG) && (currentLevel == LEVEL_AMERICA)) {
		yOffset = arg0->positionY - waterLevel;
		if (yOffset >= 0x19) {
			yOffset = 0x18;
		}
		if (yOffset < 0) {
			yOffset = 0;
		}
		D_80052B40.unk2 += yOffset;
	}

	if ((currentLevel == LEVEL_JAVA) && (arg0->typeIndex == VEHICLE_JAVA_CABLE_CAR)) {
		D_80052B40.unk2 += 0x1F4;
	}

	if (arg0 == D_80052B34) {
		D_80052B40.unk2 += D_801591C6;
		D_801591C6 = 0;
	}

	func_800039D0_45D0(&D_80052B40, &D_80052B48, NULL, matrixCursor);

	gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_NOPUSH | G_MTX_MUL | G_MTX_MODELVIEW);

	if (((arg0 == D_80052B34) || (arg0 == D_80158E74)) && (currentLevel == LEVEL_AMERICA) && (arg0->typeIndex == VEHICLE_AMERICA_UFO)) {
		if (arg0 == D_80052B34) {
			D_80052B48.unk0 = D_8015930A;
		} else {
			D_80052B48.unk0 = D_80159232;
		}

		D_80052B48.unk2 = 0;
		D_80052B48.unk4 = 0;

		func_800039D0_45D0(NULL, &D_80052B48, NULL, matrixCursor);

		gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_NOPUSH | G_MTX_MUL | G_MTX_MODELVIEW);
	}
}

void func_80100114_10F0C4(VehicleInstance *arg0) {
	D_80052B40.unk0 = (s16)(s32)arg0->realXPosition;
	D_80052B40.unk2 = (s16)(s32)arg0->realYPosition;
	D_80052B40.unk4 = (s16)(s32)arg0->realZPosition;
	D_80052B48.unk0 = (s16)(0x4000 - arg0->facing);
	D_80052B48.unk2 = (s16)-arg0->roll;
	D_80052B48.unk4 = (s16)arg0->pitch;
	func_800039D0_45D0(&D_80052B40, &D_80052B48, 0, (s32)&D_801592C0);
}

void func_801001B4_10F164(void) {
	s32 x;
	s32 y;
	s32 z;
	int i;

	gDPSetCycleType(displayListCursor++, G_CYC_1CYCLE);
	gDPSetCombineMode(displayListCursor++, G_CC_SHADE, G_CC_SHADE);
	gDPSetRenderMode(displayListCursor++, G_RM_AA_ZB_OPA_SURF, G_RM_AA_ZB_OPA_SURF2);
	gSPClearGeometryMode(displayListCursor++, G_CULL_BOTH);
	gSPSetGeometryMode(displayListCursor++, G_ZBUFFER);
	gSPTexture(displayListCursor++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_OFF);
	gSPMatrix(displayListCursor++, K0_TO_PHYS(&D_80031160), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);

	i = 32;
	while (i--) {
		x = D_80159328[i];
		y = D_80159368[i];
		z = D_801593A8[i];

		if ((x != 0) || (y != 0) || (z != 0)) {
			vertexCursor->v.ob[0] = x;
			vertexCursor->v.ob[1] = y;
			vertexCursor->v.ob[2] = z;
			vertexCursor->v.cn[0] = 0xFF;
			vertexCursor->v.cn[1] = 0xFF;
			vertexCursor->v.cn[2] = 0xFF;
			vertexCursor->v.cn[3] = 0xFF;
			vertexCursor++;

			vertexCursor->v.ob[0] = x + 0x10;
			vertexCursor->v.ob[1] = y + 0x40;
			vertexCursor->v.ob[2] = z;
			vertexCursor->v.cn[0] = 0xFF;
			vertexCursor->v.cn[1] = 0xFF;
			vertexCursor->v.cn[2] = 0xFF;
			vertexCursor->v.cn[3] = 0xFF;
			vertexCursor++;

			vertexCursor->v.ob[0] = x - 0x10;
			vertexCursor->v.ob[1] = y + 0x40;
			vertexCursor->v.ob[2] = z;
			vertexCursor->v.cn[0] = 0xFF;
			vertexCursor->v.cn[1] = 0xFF;
			vertexCursor->v.cn[2] = 0xFF;
			vertexCursor->v.cn[3] = 0xFF;
			vertexCursor++;

			vertexCursor->v.ob[0] = x;
			vertexCursor->v.ob[1] = y + 0x40;
			vertexCursor->v.ob[2] = z + 0x10;
			vertexCursor->v.cn[0] = 0xFF;
			vertexCursor->v.cn[1] = 0xFF;
			vertexCursor->v.cn[2] = 0xFF;
			vertexCursor->v.cn[3] = 0xFF;
			vertexCursor++;

			vertexCursor->v.ob[0] = x;
			vertexCursor->v.ob[1] = y + 0x40;
			vertexCursor->v.ob[2] = z - 0x10;
			vertexCursor->v.cn[0] = 0xFF;
			vertexCursor->v.cn[1] = 0xFF;
			vertexCursor->v.cn[2] = 0xFF;
			vertexCursor->v.cn[3] = 0xFF;
			vertexCursor++;

			gSPVertex(displayListCursor++, K0_TO_PHYS(vertexCursor - 5), 5, 0);
			gDPPipeSync(displayListCursor++);
			gSP2Triangles(displayListCursor++, 0, 1, 2, 0, 0, 3, 4, 0);
			gSPPopMatrix(displayListCursor++, G_MTX_MODELVIEW);
		}

	}

	gDPSetCycleType(displayListCursor++, G_CYC_2CYCLE);
	gDPSetRenderMode(displayListCursor++, G_RM_FOG_SHADE_A, G_RM_AA_ZB_OPA_SURF2);
	gDPPipeSync(displayListCursor++);

	i = 32;
	while (i--) {
		D_80159328[i] = 0;
		D_80159368[i] = 0;
		D_801593A8[i] = 0;
	}

}

void func_801005CC_10F57C(s32 arg0, s32 arg1) {
	VehicleInstance *sp1C;

	if (!(D_80159320 & 0x800000)) {
		sp1C = func_80109960_118910();
		D_8015EA38 = D_8015EA34;
		SetVehiclePositionZ(sp1C, D_8015EA34);
		D_80159248 = 0;
		SetVehicleForwardSpeed(sp1C, 0);
	}
}

void func_80100638_10F5E8(u8 arg0, u8 arg1) {
	D_80159320 |= 0x800000;
}

/* The directions from which a vehicle's body hides its driver (tools/driver_visibility.py). Bit n of hiddenFrom is for
 * cameras that are n to n + 1 sectors of 11.25 degrees from the model's x axis towards its z axis. */
typedef struct {
	u32 model;
	u32 hiddenFrom;
} DriverVisibility;

static const DriverVisibility driverVisibility[] = {
#include "overlay_gameplay/outside/driver_visibility.inc.h"
};

#define DRIVER_NEAREST_CAMERA 200 /* the distances that the table was made for */

/* body is the vehicle's matrix. */
static s32 IsDriverHidden(const VehicleInstance *vehicle, u32 model, const Mtx *body) {
	f32 x, y, z, sideways, ahead;
	s32 i;

	for (i = 0; driverVisibility[i].model != model; i++) {
		if (i == ARRAY_COUNT(driverVisibility) - 1) {
			return FALSE;
		}
	}
	if (cullDisabled != 0) {
		return FALSE; /* the camera's place is not kept up in cutscenes */
	}
	x = viewEyeQuarterUnits * 4.0f - vehicle->positionX;
	y = D_80160198 * 4.0f - vehicle->positionY;
	z = D_8016019C * 4.0f - vehicle->positionZ;
	if (x * x + y * y + z * z < (f32)(DRIVER_NEAREST_CAMERA * DRIVER_NEAREST_CAMERA)) {
		return FALSE;
	}
	/* The matrix's first and third rows, from its whole parts and fractions. */
	sideways = (s32)((body->m[0][0] & 0xFFFF0000) | ((u32)body->m[2][0] >> 16)) * x +
		(s32)((body->m[0][0] << 16) | (body->m[2][0] & 0xFFFF)) * y +
		(s32)((body->m[0][1] & 0xFFFF0000) | ((u32)body->m[2][1] >> 16)) * z;
	ahead = (s32)((body->m[1][0] & 0xFFFF0000) | ((u32)body->m[3][0] >> 16)) * x +
		(s32)((body->m[1][0] << 16) | (body->m[3][0] & 0xFFFF)) * y +
		(s32)((body->m[1][1] & 0xFFFF0000) | ((u32)body->m[3][1] >> 16)) * z;
	return driverVisibility[i].hiddenFrom >> ((u16)(0x4000 - Atan2s(ahead, sideways)) >> 11) & 1;
}

// US func_8010065C_10F60C
void DisplayVehicles(s32 arg0) {
	s32 index;
	s32 i;
	VehicleType *type;
	s32 count;
	s32 matrixCount;
	s32 listIndex;
	void (*updateMtx)(s32);
	VehicleInstance *vehicle;
	Unk8013FDA8Entry *shadowPart;
	Mtx *bodyMatrix;
	u8 *model;

	D_801592C0 = D_80031120_31D20;

	gDPPipeSync(D_8005BB30++);
	gDPSetCombineMode(D_8005BB30++, G_CC_SHADE, G_CC_PASS2);
	gDPSetRenderMode(D_8005BB30++,
		AA_EN | Z_CMP | IM_RD | CVG_DST_CLAMP | ZMODE_OPA | ALPHA_CVG_SEL | G_RM_FOG_SHADE_A,
		AA_EN | Z_CMP | IM_RD | CVG_DST_CLAMP | ZMODE_OPA | ALPHA_CVG_SEL |
		GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_A_MEM));
	gDPSetCycleType(D_8005BB30++, G_CYC_2CYCLE);
	gSPSetGeometryMode(D_8005BB30++, G_FOG);

	if (arg0 == 0) {
		func_801001B4_10F164();
	}

	if (arg0 != 0) {
		func_800FC568_10B518();
	}

	gDPSetTextureLUT(displayListCursor++, G_TT_RGBA16);
	gSPClearGeometryMode(displayListCursor++, G_LIGHTING);

	if (D_80052B34->typeIndex != VEHICLE_ADAM) {
		if (D_80159264 != 0) {
			func_800EA5B8_F9568();
		}
	}
	if (D_80052B34->typeIndex == VEHICLE_ADAM) {
		D_80159264 = 1;
	} else {
		D_80159264 = 0;
	}

	if (arg0 == 0) {
		i = 8;
		while (i--) {
			D_80158B90[i].unk6 = -0x8000;
		}
		D_801593EA = 0;
		guLookAtReflect(matrixCursor, &D_801592A0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 50.0f, 0.0f, 1.0f,
			0.0f);
	}

	if ((currentLevel == LEVEL_JAVA) && (arg0 == 0)) {
		vehicle = func_80109960_118910();

		func_8012D700_13C6B0(2, 0x7FFF, vehicle->positionX + 0xB, vehicle->positionY + 0x39, vehicle->positionZ, 0, 0, 0, 0x5D,
			D_8013FD74_14ED24, 0x19, &func_80100638_10F5E8, &func_8012E1F8_13D1A8);
		func_8012D700_13C6B0(7, 0x7FFE, vehicle->positionX + 0x67, vehicle->positionY + 0x69, vehicle->positionZ, 0, 0, 0, 0x15,
			0x89, 0x3F, &func_801005CC_10F57C, NULL);
		func_8012D700_13C6B0(7, 0x7FFD, vehicle->positionX - 0x4F, vehicle->positionY + 0x69, vehicle->positionZ, 0, 0, 0, 0x15,
			0x89, 0x3F, &func_801005CC_10F57C, NULL);
		func_8012D700_13C6B0(7, 0x7FFC, vehicle->positionX + 0x47, vehicle->positionY + 0x69, vehicle->positionZ + 0x95, 0, 0, 0,
			D_8013FD70_14ED20, 0x14, 0x40, &func_801005CC_10F57C, NULL);
		func_8012D700_13C6B0(7, 0x7FFB, vehicle->positionX - 0x32, vehicle->positionY + 0x69, vehicle->positionZ + 0x95, 0, 0, 0,
			D_8013FD70_14ED20, 0x14, 0x40, &func_801005CC_10F57C, NULL);
		func_8012D700_13C6B0(7, 0x7FFA, vehicle->positionX + 0x47, vehicle->positionY + 0x69, vehicle->positionZ - 0x98, 0, 0, 0,
			D_8013FD70_14ED20, 0x14, 0x40, &func_801005CC_10F57C, NULL);
		func_8012D700_13C6B0(7, 0x7FF9, vehicle->positionX - 0x32, vehicle->positionY + 0x69, vehicle->positionZ - 0x98, 0, 0, 0,
			D_8013FD70_14ED20, 0x14, 0x40, &func_801005CC_10F57C, NULL);
	}

	if (arg0 == 0) {
		D_80158FE0 = 0;
	}

	index = D_80158FD8;
	if (index--) {
		do {
			vehicle = &vehicleInstances[D_80158E80[index]];
			type = &vehicleTypes[vehicle->typeIndex];

			if (arg0 != 0) {
				if (vehicle != D_80052B34) {
					continue;
				}
			} else if (vehicle == D_80052B34) {
				continue;
			}

			if ((currentLevel == LEVEL_GREECE) && (vehicle->typeIndex == VEHICLE_GREECE_TRAINING_TARGET)) {
				D_80158B90[D_801593EA].unk0 = vehicle->positionX;
				D_80158B90[D_801593EA].unk4 = vehicle->positionZ;
				D_80158B90[D_801593EA].unk2 = func_800F9D24_108CD4(vehicle->positionX, vehicle->positionZ);
				D_80158B90[D_801593EA].unk6 = vehicle->positionY;

				vertexCursor->v.ob[0] = vehicle->positionX;
				vertexCursor->v.ob[1] = D_80158B90[D_801593EA].unk2;
				vertexCursor->v.ob[2] = vehicle->positionZ;
				vertexCursor->v.flag = 0;
				vertexCursor->v.tc[0] = 0;
				vertexCursor->v.tc[1] = 0;
				vertexCursor->v.cn[0] = 0x8E;
				vertexCursor->v.cn[1] = 0x63;
				vertexCursor->v.cn[2] = 0x3C;
				vertexCursor->v.cn[3] = 0xFF;

				vertexCursor[1].v.ob[0] = vehicle->positionX;
				vertexCursor[1].v.ob[1] = vehicle->positionY;
				vertexCursor[1].v.ob[2] = vehicle->positionZ;
				vertexCursor[1].v.flag = 0;
				vertexCursor[1].v.tc[0] = 0;
				vertexCursor[1].v.tc[1] = 0;
				vertexCursor[1].v.cn[0] = 0x8E;
				vertexCursor[1].v.cn[1] = 0x63;
				vertexCursor[1].v.cn[2] = 0x3C;
				vertexCursor[1].v.cn[3] = 0xFF;

				gDPPipeSync(D_8005BB30++);
				gSPVertex(D_8005BB30++, vertexCursor, 2, 0);
				gSPLine3D(D_8005BB30++, 0, 1, 0);
				gDPPipeSync(D_8005BB30++);

				vertexCursor += 2;
				D_801593EA++;
			}

			if ((vehicle->positionX < (D_801493B0 - 0x200)) || ((D_801493AC + 0x200) < vehicle->positionX)) {
				continue;
			}
			if ((vehicle->positionZ < (D_801493B8 - 0x200)) || ((D_801493B4 + 0x200) < vehicle->positionZ)) {
				continue;
			}

			D_80158F00[D_80158FE0] = D_80158E80[index];
			D_80158FE0++;

			if (arg0) {}

			if ((func_800B93AC_C835C(vehicle->positionX, vehicle->positionZ, (u16)vehicleTypes[vehicle->typeIndex].collisionRadius, (s16)D_80052B2C->unk0,
				D_80052B2C->unk8, 0x4000 - cameraViewYaw) == 0)) {
				continue;
			}
			if (!(vehicle->flags & 0x8000)) {
				continue;
			}
			if ((D_801493E0 == 0) && (vehicle == D_80052B34)) {
				continue;
			}

			gSPLookAt(displayListCursor++, &D_801592A0);
			gSPLightColor(displayListCursor++, LIGHT_1, 0xFFFFFFFF);
			gSPLightColor(displayListCursor++, LIGHT_2, 0x808080FF);

			if ((vehicle->flags & 0x2000) && !((index + D_80052A8C) & 3)) {
				SetObjectFlashFog(0xFF, 0xFF, 0xFF);
			}

			if ((currentLevel == LEVEL_JAVA) && (vehicle->typeIndex == VEHICLE_JAVA_ACK_ACK) && (vehicle == D_80052B34)) {
				gSPClearGeometryMode(displayListCursor++, G_FOG);
				gDPSetRenderMode(displayListCursor++, G_RM_AA_ZB_XLU_SURF, G_RM_AA_ZB_XLU_SURF2);
			}

			if (vehicle->typeIndex == VEHICLE_ADAM) {
				gSPSetGeometryMode(displayListCursor++, G_LIGHTING);
				MoveVehicleY(D_80052B34, D_80159238);
				MoveVehicleZ(D_80052B34, D_8015923C);
				func_800EF14C_FE0FC(D_80052B34);
				MoveVehicleY(D_80052B34, -D_80159238);
				MoveVehicleZ(D_80052B34, -D_8015923C);
				gSPClearGeometryMode(displayListCursor++, G_LIGHTING);
			} else {
				func_800FFD28_10ECD8(vehicle);
				bodyMatrix = matrixCursor - 1;

				if (((currentLevel == LEVEL_SIBERIA) && ((vehicle->typeIndex == VEHICLE_SIBERIA_COMBINE) || (vehicle->typeIndex == VEHICLE_SIBERIA_SCUD_LAUNCHER))) ||
					(vehicle->typeIndex == VEHICLE_ALPHA_I)) {
					func_80100114_10F0C4(vehicle);
				}

				gSPSetGeometryMode(displayListCursor++, G_CULL_BACK);
				if (type->modelDL != 0) {
					gSPDisplayList(displayListCursor++, type->modelDL);
				}

				if ((type->typeFlags & 0x01000000) && (vehicle == D_80052B34) &&
					!IsDriverHidden(vehicle, type->modelDL, bodyMatrix)) {
					D_80052B40.unk0 = type->driverOffsetX * 2;
					D_80052B40.unk2 = type->driverOffsetY * 2;
					D_80052B40.unk4 = type->driverOffsetZ * 2;
					D_80052B50.unk0 = 0x37;
					D_80052B50.unk2 = 0x37;
					D_80052B50.unk4 = 0x37;
					func_800039D0_45D0(&D_80052B40, 0, &D_80052B50, matrixCursor);

					gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor), G_MTX_PUSH | G_MTX_MUL | G_MTX_MODELVIEW);
					matrixCursor++;
					gSPSetGeometryMode(displayListCursor++, G_LIGHTING);
					DrawPlayerDriver(D_50445A0);
					gSPClearGeometryMode(displayListCursor++, G_LIGHTING);
					gSPPopMatrix(displayListCursor++, G_MTX_MODELVIEW);
				}

				matrixCount = 0;
				count = type->detailPropCount;
				listIndex = type->detailProp;
				if (count--) {
					shadowPart = &D_8013FDA8_14ED58[listIndex];
					do {
						model = (u8 *)shadowPart->displayList;

						if (shadowPart->flags & 0x40) {
							i = 3;
							while (i--) {
								matrixCount--;
								gSPPopMatrix(displayListCursor++, G_MTX_MODELVIEW);
							}
						}
						if (shadowPart->flags & 0x80) {
							i = 4;
							while (i--) {
								matrixCount--;
								gSPPopMatrix(displayListCursor++, G_MTX_MODELVIEW);
							}
						}
						if (shadowPart->flags & 0x100) {
							i = 5;
							while (i--) {
								matrixCount--;
								gSPPopMatrix(displayListCursor++, G_MTX_MODELVIEW);
							}
						}

						if ((currentLevel == LEVEL_SIBERIA) && (vehicle->typeIndex == VEHICLE_SIBERIA_SCUD_LAUNCHER) && (vehicle->flags & VEHICLE_FLAG_SCUD_LAUNCHED)) {
							count--;
						}

						if ((vehicle == D_80052B34) || (vehicle == D_80158E74) ||
							((currentLevel == LEVEL_JAVA) && (vehicle->typeIndex == VEHICLE_JAVA_CABLE_CAR))) {
							updateMtx = (void (*)(s32))shadowPart->transform;
							if ((vehicle == D_80052B34) && (updateMtx == func_800FF5A8_10E558)) {
								if (D_8015930C >= 0x2619) {
									if (model == D_5032130) {
										model = D_5031990;
									}
									if (model == D_5032038) {
										model = D_50318A0;
									}
									if (model == D_5031F30) {
										model = D_50317A0;
									}
									if (model == D_5031DB0) {
										model = D_5031650;
									}
									if (model == D_5031BC0) {
										model = D_50314B0;
									}
								}

								if ((currentLevel == LEVEL_SIBERIA) &&
									(((vehicle->typeIndex == VEHICLE_SIBERIA_HANGMAN_B) && (listIndex == 0x85)) ||
									((vehicle->typeIndex == VEHICLE_SIBERIA_MK3_HALO) && (listIndex == 0x8D)))) {
									func_800FF604_10E5B4(listIndex);
								} else {
									func_800FF5A8_10E558(listIndex);
								}
							} else if ((vehicle == D_80158E74) &&
								(updateMtx == func_800FF5A8_10E558)) {
								if (D_80159234 >= 0x2619) {
									if (model == D_5032130) {
										model = D_5031990;
									}
									if (model == D_5032038) {
										model = D_50318A0;
									}
									if (model == D_5031F30) {
										model = D_50317A0;
									}
									if (model == D_5031DB0) {
										model = D_5031650;
									}
									if (model == D_5031BC0) {
										model = D_50314B0;
									}
								}

								if ((currentLevel == LEVEL_SIBERIA) &&
									(((vehicle->typeIndex == VEHICLE_SIBERIA_HANGMAN_B) && (listIndex == 0x85)) ||
									((vehicle->typeIndex == VEHICLE_SIBERIA_MK3_HALO) && (listIndex == 0x8D)))) {
									func_800FF6C0_10E670(listIndex);
								} else {
									func_800FF664_10E614(listIndex);
								}
							} else {
								updateMtx(listIndex);
							}
						} else if (updateMtx == func_800FEB04_10DAB4) {
							updateMtx(listIndex);
						} else {
							func_800FE910_10D8C0(listIndex);
						}

						if (shadowPart->flags & 1) {
							gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor), G_MTX_PUSH | G_MTX_MUL | G_MTX_MODELVIEW);
							matrixCursor++;
							matrixCount++;
						} else {
							gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor), G_MTX_NOPUSH | G_MTX_MUL | G_MTX_MODELVIEW);
							matrixCursor++;
						}

						if ((((u8 *)shadowPart->displayList != D_50312E8) || (vehicle == D_80158E78) ||
							(((u8 *)shadowPart->displayList == D_50312E8) &&
							(((listIndex == type->gun1PropIndex) &&
							((D_80050AD4 == 0) || (vehicle == D_8013FD78_14ED28))) ||
							((listIndex == type->gun2PropIndex) &&
							((D_80050AD4 == 1) || (vehicle == D_8013FD78_14ED28)))) &&
							!(D_80159320 & 0x10000) && (D_80031414 == 0) && (vehicle == D_80052B34) &&
							(D_8015930E == 0) && (gameplayMode == GAMEPLAY_MODE_NORMAL) &&
							(vehicle->weaponCooldownOrWreckAge == 0) && (currentControllerStates[0].button & BUTTON_Z))) &&
							((vehicle == D_80052B34) || ((model != D_50445A0) && (model != D_9043D50)))) {
							switch (listIndex) {
								case 14:
									RunLevelMissionFunction(0x18, 0);
									break;
								case 15:
									RunLevelMissionFunction(0x19, 0);
									break;
								default:
									if (shadowPart->flags & 0x20) {
										gSPClearGeometryMode(displayListCursor++, G_CULL_BOTH);
										D_80052B50.unk0 = -0x100;
										D_80052B50.unk2 = 0x100;
										D_80052B50.unk4 = 0x100;
										func_800039D0_45D0(NULL, 0, &D_80052B50, matrixCursor);
										gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor), G_MTX_NOPUSH | G_MTX_MUL | G_MTX_MODELVIEW);
										matrixCursor++;
									} else {
										gSPClearGeometryMode(displayListCursor++, G_CULL_FRONT);
										gSPSetGeometryMode(displayListCursor++, G_CULL_BACK);
									}

									if ((model == D_50445A0) || (model == D_9043D50)) {
										gSPSetGeometryMode(displayListCursor++, G_LIGHTING);
										DrawPlayerDriver(model);
										gSPClearGeometryMode(displayListCursor++, G_LIGHTING);
									} else {
										gSPDisplayList(displayListCursor++, model);
									}
									break;
							}

							if (shadowPart->flags & 0x10) {
								gSPPopMatrix(displayListCursor++, G_MTX_MODELVIEW);
								shadowPart->unk8.unk0 = -shadowPart->unk8.unk0;
								func_800FF258_10E208(listIndex);
								gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor), G_MTX_PUSH | G_MTX_MUL | G_MTX_MODELVIEW);
								matrixCursor++;
								gSPDisplayList(displayListCursor++, model);
								shadowPart->unk8.unk0 = -shadowPart->unk8.unk0;
							}
						}

						listIndex++;
						if (((shadowPart++)->flags & 2) && (matrixCount > 0)) {
							gSPPopMatrix(displayListCursor++, G_MTX_MODELVIEW);
							matrixCount--;
						}
					} while (count--);
				}

				while (matrixCount--) {
					gSPPopMatrix(displayListCursor++, G_MTX_MODELVIEW);
				}
			}

			if ((currentLevel == LEVEL_JAVA) && (vehicle->typeIndex == VEHICLE_JAVA_ACK_ACK) && (vehicle == D_80052B34)) {
				gSPSetGeometryMode(displayListCursor++, G_FOG);
				gDPSetRenderMode(displayListCursor++,
					AA_EN | Z_CMP | Z_UPD | IM_RD | CVG_DST_CLAMP | ZMODE_OPA | ALPHA_CVG_SEL | G_RM_FOG_SHADE_A,
					AA_EN | Z_CMP | IM_RD | CVG_DST_CLAMP | ZMODE_OPA | ALPHA_CVG_SEL |
					GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_A_MEM));
			}

			if (D_80159320 & 0x100000) {
				SetWorldFog();
			}
			if (vehicle->flags & 0x2000) {
				SetWorldFog();
				vehicle->flags &= ~0x2000;
			}
		} while (index--);
	}

	gDPPipeSync(displayListCursor++);
	gSPSetGeometryMode(displayListCursor++, G_LIGHTING);
}

// US func_80101C14_110BC4
void DisplayDeadVehicles(void) {
	s32 i;

	gDPSetTextureLUT(displayListCursor++, G_TT_RGBA16);
	gSPClearGeometryMode(displayListCursor++, G_LIGHTING);

	i = 0x80;
	while (i--) {
		VehicleInstance *vehicle = &vehicleInstances[D_80158E80[i]];
		VehicleType *type;

		if (currentLevel != LEVEL_GREECE) {
			continue;
		}

		if (vehicle->typeIndex != VEHICLE_GREECE_TRAINING_TARGET) {
			continue;
		}
		if (vehicle->flags & 0x8000) {
			continue;
		}

		type = &vehicleTypes[vehicle->typeIndex];
		if (vehicle->positionX < (D_801493B0 - 0x200)) {
			continue;
		}
		if ((D_801493AC + 0x200) < vehicle->positionX) {
			continue;
		}
		if (vehicle->positionZ < (D_801493B8 - 0x200)) {
			continue;
		}
		if ((D_801493B4 + 0x200) < vehicle->positionZ) {
			continue;
		}
		if (func_800B93AC_C835C(vehicle->positionX, vehicle->positionZ, (u16)vehicleTypes[vehicle->typeIndex].collisionRadius, (s16)D_80052B2C->unk0, (s32)D_80052B2C->unk8, 0x4000 - cameraViewYaw) == 0) {
			continue;
		}
		if (vehicle->weaponCooldownOrWreckAge >= 0x81) {
			continue;
		}

		if (type->collisionRadius == D_80052B50.unk0 + (matrixCursor != 0)) {}
		func_800FFD28_10ECD8(vehicle);

		D_80052B50.unk0 = 0x100 - (vehicle->weaponCooldownOrWreckAge << 1);
		D_80052B50.unk2 = 0x100 - (vehicle->weaponCooldownOrWreckAge << 1);
		D_80052B50.unk4 = 0x100;

		if (vehicle->weaponCooldownOrWreckAge == 0x100) {}
		func_800039D0_45D0(0, 0, &D_80052B50, matrixCursor);

		gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor), G_MTX_PUSH | G_MTX_MUL | G_MTX_MODELVIEW);

		matrixCursor++;
		gSPDisplayList(displayListCursor++, type->modelDL);

		gSPPopMatrix(displayListCursor++, G_MTX_MODELVIEW);

		gDPPipeSync(displayListCursor++);
	}

	gSPSetGeometryMode(displayListCursor++, G_LIGHTING);
}

void func_80101EF4_110EA4(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6) {
	Unk8013FDA8Entry *entry;
	s16 scale;
	s32 flags;
	Mtx *sp40;
	s32 count;
	s32 i;
	s32 loops;
	VehicleType *type;

	type = &vehicleTypes[arg0];
	i = type->detailProp;
	sp40 = matrixCursor;
	matrixCursor = sp40 + 1;

	scale = 256.0 / ((f32)type->collisionRadius * 0.125);
	loops = type->detailPropCount;
	count = 0;

	D_80052B40.unk0 = arg1 >> 2;
	D_80052B40.unk2 = arg2 >> 2;
	D_80052B40.unk4 = arg3 >> 2;

	D_80052B48.unk0 = arg4;
	D_80052B48.unk2 = arg6;
	D_80052B48.unk4 = arg5;

	D_80052B50.unk0 = scale;
	D_80052B50.unk2 = scale;
	D_80052B50.unk4 = scale;
	func_800039D0_45D0(&D_80052B40, &D_80052B48, &D_80052B50, sp40);

	{
		gSPMatrix(displayListCursor++, K0_TO_PHYS(sp40), G_MTX_PUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
		gSPDisplayList(displayListCursor++, type->modelDL);
	}

	flags = loops--;
	if (flags) {
		entry = &D_8013FDA8_14ED58[i];
		do {
			if (0x1FFFFFFFU == count) {}

			func_800FE910_10D8C0(i);

			if (entry->flags & 1) {
				gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_PUSH | G_MTX_MUL | G_MTX_MODELVIEW);
				count++;
			} else {
				gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_NOPUSH | G_MTX_MUL | G_MTX_MODELVIEW);
			}

			if ((u8 *)entry->displayList != D_50312E8) {
				switch (i) {
				case 0xF:
					RunLevelMissionFunction(0x18, 0);
					break;
				case 0xE:
					RunLevelMissionFunction(0x19, 0);
					break;
				default:
					if (entry->flags & 0x20) {
						gSPClearGeometryMode(displayListCursor++, G_CULL_BOTH);

						D_80052B50.unk0 = -0x100;
						D_80052B50.unk2 = 0x100;
						D_80052B50.unk4 = 0x100;
						func_800039D0_45D0(0, 0, &D_80052B50, matrixCursor);

						gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_NOPUSH | G_MTX_MUL | G_MTX_MODELVIEW);
					} else {
						gSPClearGeometryMode(displayListCursor++, G_CULL_FRONT);
						gSPSetGeometryMode(displayListCursor++, G_CULL_BACK);
					}

					if (((u8 *)entry->displayList != D_50445A0) && ((u8 *)entry->displayList != D_9043D50)) {
						gSPDisplayList(displayListCursor++, entry->displayList);
					}
				}
			}

			flags = entry->flags;
			i++;
			entry++;

			if (flags & 2) {
				count--;
				gSPPopMatrix(displayListCursor++, G_MTX_MODELVIEW);
			}

			flags = loops--;
		} while (flags);
	}

	flags = count--;
	if (flags) {
		do {
			gSPPopMatrix(displayListCursor++, G_MTX_MODELVIEW);
			flags = count--;
		} while (flags);
	}
}

void func_801022F4_1112A4(VehicleInstance *arg0, s16 arg1, s16 arg2) {
	s16 temp_s0;
	f32 temp_f14;
	f32 temp_f20;
	s32 diff;
	s32 pad1;
	
	if (arg0->entityKind == -2) {
		temp_s0 = coss((u16)arg0->direction);
		temp_f20 = (f32)((((f32)coss(arg1) * (1.0 / 32768.0)) * arg2) + (((f32)temp_s0 * (1.0 / 32768.0)) * arg0->forwardSpeed));
		
		temp_s0 = sins((u16)arg0->direction);
		temp_f14 = (f32)((((f32)sins(arg1) * (1.0 / 32768.0)) * arg2) + (((f32)temp_s0 * (1.0 / 32768.0)) * arg0->forwardSpeed));
		
		SetVehicleForwardSpeed(arg0, sqrtf((temp_f20 * temp_f20) + (temp_f14 * temp_f14)));
		arg0->direction = Atan2s(temp_f20, temp_f14);
		
		diff = func_800F9C50_108C00(arg0->direction, arg0->facing);
		if ((diff >= 0x4001) || (diff < -0x4000)) {
			arg0->direction += 0x8000;
			SetVehicleForwardSpeed(arg0, -arg0->forwardSpeed);
		}
		
		if (arg0 == D_80052B34) {
			D_80157A2C = arg1;
		}
		
		arg0->flags |= VEHICLE_FLAG_NEEDS_COLLISION;
	} else {
		temp_s0 = coss((u16)arg0->direction);
		temp_f20 = (f32)((((f32)coss(arg1) * (1.0 / 32768.0)) * arg2) + (((f32)temp_s0 * (1.0 / 32768.0)) * arg0->speed));
		
		temp_s0 = sins((u16)arg0->direction);
		temp_f14 = (f32)((((f32)sins(arg1) * (1.0 / 32768.0)) * arg2) + (((f32)temp_s0 * (1.0 / 32768.0)) * arg0->speed));
		
		arg0->speed = (s32)sqrtf((temp_f20 * temp_f20) + (temp_f14 * temp_f14));
		arg0->direction = Atan2s(temp_f20, temp_f14);
		
		diff = func_800F9C50_108C00(arg0->direction, arg0->facing);
		if ((diff >= 0x4001) || (diff < -0x4000)) {
			arg0->direction += 0x8000;
			arg0->speed = -arg0->speed;
		}
	}
}

void func_801027E8_111798(VehicleInstance *arg0, f32 arg1, f32 arg2, f32 arg3)
{
	s32 temp_v0;
	f32 sp38;
	f32 sp34;
	f32 sp30;
	f32 sp2C;
	f32 sp28;

	sp38 = (((((f32)coss(arg0->direction) * (1.0 / 32768.0)) * ((f32)coss(arg0->elevation) * (1.0 / 32768.0))) * arg0->forwardSpeed) + arg1);
	sp34 = (((((f32)sins(arg0->direction) * (1.0 / 32768.0)) * ((f32)coss(arg0->elevation) * (1.0 / 32768.0))) * arg0->forwardSpeed) + arg3);
	sp30 = ((((f32)sins(arg0->elevation) * (1.0 / 32768.0)) * (arg0->forwardSpeed)) + (arg2));

	sp28 = sqrtf((sp30 * sp30) + ((sp38 * sp38) + (sp34 * sp34)));
	sp2C = sqrtf((sp38 * sp38) + (sp34 * sp34));
	arg0->direction = Atan2s(sp38, sp34);
	arg0->elevation = Atan2s(sp2C, sp30);
	SetVehicleForwardSpeed(arg0, sp28);
	temp_v0 = func_800F9C50_108C00(arg0->direction, arg0->facing);
	if ((temp_v0 >= 0x4001) || (temp_v0 < (-0x4000)))
	{
		arg0->direction += 0x8000;
		SetVehicleForwardSpeed(arg0, -arg0->speed);
	}
	if (arg0 == D_80052B34)
	{
		D_80157A2C = Atan2s(arg1, arg3);
	}
	arg0->flags |= VEHICLE_FLAG_NEEDS_COLLISION;
}

void func_80102A0C_1119BC(VehicleInstance *arg0, s16 arg1, s16 arg2, f32 arg3)
{
	s32 temp_v0;
	f32 sp50;
  f32 sp4C;
  f32 sp48;
  f32 horizontalLength;
  f32 temp_f22;
  s16 inputYawCos;
  s16 vehicleYawCos;
  s16 vehiclePitchCos;
  if ((arg0->hitPoints <= 0) || ((gameplayMode != GAMEPLAY_MODE_NORMAL) && (arg0 == D_80052B34)))
  {
	return;
  }
  
  vehiclePitchCos = coss(arg0->elevation);
  vehicleYawCos = coss(arg0->direction);
  inputYawCos = coss(arg1);
  sp50 = (((((f32)coss(arg2) * (1.0 / 32768.0)) * ((f32)inputYawCos * (1.0 / 32768.0))) * arg3) + ((((f32)vehicleYawCos * (1.0 / 32768.0)) * ((f32)vehiclePitchCos * (1.0 / 32768.0))) * arg0->forwardSpeed));
  vehiclePitchCos = coss(arg0->elevation);
  vehicleYawCos = sins(arg0->direction);
  inputYawCos = sins(arg1);
  sp4C = (((((f32)coss(arg2) * (1.0 / 32768.0)) * ((f32)inputYawCos * (1.0 / 32768.0))) * arg3) + ((((f32)vehicleYawCos * (1.0 / 32768.0)) * ((f32)vehiclePitchCos * (1.0 / 32768.0))) * arg0->forwardSpeed));
  inputYawCos = sins(arg0->elevation);
  sp48 = ((((f32)sins(arg2) * (1.0 / 32768.0)) * arg3) + (((f32)inputYawCos * (1.0 / 32768.0)) * arg0->forwardSpeed));

  horizontalLength = (sp50 * sp50) + (sp4C * sp4C);
  temp_f22 = sqrtf((sp48 * sp48) + horizontalLength);
  horizontalLength = sqrtf(horizontalLength);
  arg0->direction = Atan2s(sp50, sp4C);
  arg0->elevation = Atan2s(horizontalLength, sp48);
  SetVehicleForwardSpeed(arg0, temp_f22);
  temp_v0 = func_800F9C50_108C00(arg0->direction, arg0->facing);
  if ((temp_v0 >= 0x4001) || (temp_v0 < (-0x4000)))
  {
	arg0->direction += 0x8000;
	SetVehicleForwardSpeed(arg0, -arg0->speed);
  }
  if (arg0 == D_80052B34)
  {
	D_80157A2C = arg1;
  }
  arg0->flags |= VEHICLE_FLAG_NEEDS_COLLISION;
}

void func_80102D00_111CB0(VehicleInstance *arg0, f32 arg1, f32 arg2, f32 arg3) {
	if (arg0->hitPoints <= 0) {
		return;
	}
	if (gameplayMode != GAMEPLAY_MODE_NORMAL && arg0 == D_80052B34) {
		return;
	}
	arg0->incrementX += arg1;
	arg0->incrementY += arg2;
	arg0->incrementZ += arg3;
	if (arg2 > 0.0f) {
		if (!(arg0->flags & VEHICLE_FLAG_AIRBORNE)) {
			arg0->flags |= VEHICLE_FLAG_AIRBORNE;
			arg0->elevation = 0;
			MoveVehicleY(arg0, 1.0f);
		}
	}
	arg0->flags |= VEHICLE_FLAG_NEEDS_COLLISION;
	if (arg0 == D_80052B34) {
		D_80157A2C = Atan2s(arg1, arg3);
	}
}

void func_80102DDC_111D8C(VehicleInstance *arg0, s16 arg1, s16 arg2, f32 arg3)
{
	if ((arg0->hitPoints > 0) && ((gameplayMode == GAMEPLAY_MODE_NORMAL) || (arg0 != D_80052B34)))
	{
		arg0->incrementX += ((((f32)coss(arg1)) * (1.0 / 32768.0)) * (((f32)coss(arg2)) * (1.0 / 32768.0))) * arg3;
		arg0->incrementY += (((f32)sins(arg2)) * (1.0 / 32768.0)) * arg3;
		arg0->incrementZ += (((((f32)sins(arg1)) * (1.0 / 32768.0)) * (((f32)coss(arg2)) * (1.0 / 32768.0))) * arg3);
		if (arg0->incrementY > 0.0f)
		{
			if (!(arg0->flags & VEHICLE_FLAG_AIRBORNE))
			{
				arg0->flags |= VEHICLE_FLAG_AIRBORNE;
				arg0->elevation = 0;
				MoveVehicleY(arg0, 1.0f);
			}
		}
		arg0->flags |= VEHICLE_FLAG_NEEDS_COLLISION;
		if (arg0 == D_80052B34)
		{
			D_80157A2C = arg1;
		}
	}
}

void func_80102FA4_111F54(void) {
	s32 paddingBeforeCursor;
	UnkF9230Func80102FA4Point *cur;
	UnkF9230Func80102FA4Point *prev;
	f64 damping;
	f64 spring;
	s32 padding;
	f32 chain[3];
	s32 i;
	f32 groundY;
	f32 midX;
	f32 midY;
	f32 midZ;
	f32 newX;
	f32 newY;
	f32 newZ;
	f32 posX;
	f32 posY;
	f32 posZ;

	damping = 0.9;

	D_801593F0[11].vel.x = (f32)(D_801593F0[11].vel.x * damping);
	D_801593F0[11].vel.y = (f32)((D_801593F0[11].vel.y * damping) - 4);
	D_801593F0[11].vel.z = (f32)(D_801593F0[11].vel.z * damping);
	D_801593F0[11].pos.x += D_801593F0[11].vel.x;
	D_801593F0[11].pos.y += D_801593F0[11].vel.y;
	D_801593F0[11].pos.z += D_801593F0[11].vel.z;

	spring = 0.1666666667;
	cur = (UnkF9230Func80102FA4Point *)(u64)D_801594E0;
	chain[2] = cur[1].pos.x;
	chain[1] = cur[1].pos.y;
	chain[0] = cur[1].pos.z;
	/* Preserve IDO's integer temporary order after AS1 removes these conversions. */
	cur = (UnkF9230Func80102FA4Point *)(u64)cur;
	cur = (UnkF9230Func80102FA4Point *)(u64)cur;
	cur = (UnkF9230Func80102FA4Point *)(u64)cur;

	do {
		posX = cur->pos.x;
		posY = cur->pos.y;
		posZ = cur->pos.z;
		prev = cur - 1;

		midX = (f32)(chain[2] - (((chain[2] - prev->pos.x)) * 0.5));
		midY = (f32)(chain[1] - (((chain[1] - prev->pos.y)) * 0.5));
		midZ = (f32)(chain[0] - (((chain[0] - prev->pos.z)) * 0.5));

		cur->vel.x = (f32)((cur->vel.x * damping) + (midX - posX));
		cur->vel.y = (f32)(((cur->vel.y * damping) + (midY - posY)) - 4);
		cur->vel.z = (f32)((cur->vel.z * damping) + (midZ - posZ));

		newX = (f32)(posX + (cur->vel.x * spring));
		cur->pos.x = newX;
		newY = (f32)(posY + (cur->vel.y * spring));
		chain[2] = newX;
		newZ = (f32)(posZ + (cur->vel.z * spring));

		if ((midX + midY + midZ + newX + newY + newZ + posX + posY + posZ) * 0.5  * damping < (posZ + newZ + midZ + posY + newY + midY + posX + newX + midX) * 0.5 * spring * damping) {}
		cur->pos.y = newY;
		chain[1] = newY;
		cur->pos.z = newZ;
		chain[0] = newZ;

	} while (cur-- >= D_80159420);

	cur = (UnkF9230Func80102FA4Point *)(u32)D_801593F0;
	cur[0].vel.x = (f32)(cur[0].vel.x * damping);
	cur[0].vel.y = (f32)((cur[0].vel.y * damping) - 4);
	cur[0].vel.z = (f32)(cur[0].vel.z * damping);
	cur[0].pos.x += cur[0].vel.x;
	cur[0].pos.y += cur[0].vel.y;
	cur[0].pos.z += cur[0].vel.z;

	cur = &D_801593F0[10];
	i = 10;
	do {
		groundY = func_800F9F64_108F14((s16)(s32)cur->pos.x, (s16)(s32)cur->pos.z);
		if (groundY < cur->pos.y) {
			return;
		}
		cur--;
	} while (i--);
	D_80159320 &= 0x7FFFFFFF;
}

/* The empty tests preserve IDO's register allocation and load order. */
void func_80103308_1122B8(VehicleInstance *arg0, VehicleInstance *arg1)
{
	UnkF9230Func80102FA4Point *point;
	f32 midX;
	f32 midY;
	f32 midZ;
	f32 loopX;
	f32 loopY;
	f32 loopZ;
	s32 unused;
	u32 index;
	s32 keepGoing;
	s32 saved;
	s32 endpointZ;
	s32 fence;
	f32 chainX;
	f32 chainY;
	f32 chainZ;
	f32 posX;
	f32 posY;
	f32 posZ;
	f64 damping;
	f64 spring;
	f64 half;
	f32 lastX;
	f32 lastY;
	f32 lastZ;
	f32 oldX;
	f32 oldY;
	f32 oldZ;
	half = 0.5;
	damping = 0.9;
	keepGoing = arg0->positionX;
	midX = (f32)(keepGoing - ((((f32)keepGoing) - D_801593F0[10].pos.x) * 0.5));
	fence = arg0->positionY;
	midY = (f32)(fence - ((((f32)fence) - D_801593F0[10].pos.y) * 0.5));
	endpointZ = arg0->positionZ;
	midZ = (f32)(endpointZ - ((((f32)endpointZ) - D_801593F0[10].pos.z) * 0.5));
	unused = arg1->facing;
	fence = (s32)D_80159420;
	D_801593F0[11].vel.x = (f32)((midX - D_801593F0[11].pos.x) + (D_801593F0[11].vel.x * damping));
	D_801593F0[11].vel.y = (f32)(((midY - D_801593F0[11].pos.y) + (D_801593F0[11].vel.y * damping)) - 4);
	D_801593F0[11].vel.z = (f32)((midZ - D_801593F0[11].pos.z) + (D_801593F0[11].vel.z * damping));
	endpointZ = (s32)&D_801593F0[10];
	D_801593F0[11].pos.x = (f32)arg0->positionX;
	D_801593F0[11].pos.y = (f32)(arg0->positionY + 0x26);
	D_801593F0[11].pos.z = (f32)arg0->positionZ;

	/* Load the spring coefficient before the carried coordinates. */
	if (1) {}
	spring = 0.1666666667; if (spring < damping) {}
	chainZ = *(volatile f32 *)&((UnkF9230Func80102FA4Point *)endpointZ)[1].pos.z;
	chainY = ((UnkF9230Func80102FA4Point *)endpointZ)[1].pos.y;
	chainX = ((UnkF9230Func80102FA4Point *)endpointZ)[1].pos.x;
	index = 10;
	do
	{
		point = &D_801593F0[index];
		keepGoing = ((u32)point < (u32)fence) + (saved = keepGoing) * 0;
		posX = point->pos.x;
		posY = point->pos.y;
		posZ = point->pos.z;
		if ((posX - posY) + 2.0 + 3.0 + 5.0 + 2.0 + 3.0 + 5.0 < (posZ - posX) + 5.0 + 3.0 + 2.0 + 5.0 + 3.0
			+ 2.0) {}

		loopX = (f32)(chainX - ((chainX - point[-1].pos.x) * 0.5));
		loopY = (f32)(chainY - ((chainY - point[-1].pos.y) * 0.5));
		loopZ = (f32)(chainZ - ((chainZ - point[-1].pos.z) * 0.5));
		point->vel.x = (f32)((point->vel.x * damping) + (loopX - posX));
		point->vel.y = (f32)(((point->vel.y * damping) + (loopY - posY)) - 4L);
		point->vel.z = (f32)((point->vel.z * damping) + (loopZ - posZ));
		chainX = (f32)(posX + (point->vel.x * spring));
		chainY = (f32)(posY + (point->vel.y * spring));
		chainZ = (f32)(posZ + (point->vel.z * spring));
		point->pos.x = chainX;
		point->pos.y = chainY;
		point->pos.z = chainZ;
		if (unused) {}
		if (saved) {}
		if (endpointZ) {}
		if (arg1) {}
		if ((posX + posY + posZ + posX + posY + posZ + posX + posY + posZ + posX + posY + posZ + posX + posY
			+ posZ + posX + posY + posZ + posX + posY + posZ + chainX + chainY + chainZ + chainX + chainY +
			chainZ + chainX + chainY + chainZ + chainX + chainY + chainX) * spring * half * damping * spring
			* half * damping * spring * half * damping * spring * half * damping * spring * half * damping *
			spring * half * damping * spring * half * damping * spring * half * damping * spring * half *
			damping * spring * half * damping + 2.0 + 3.0 + 5.0 + 2.0 + 3.0 + 5.0 < (posZ + posY + posX +
			posZ + posY + posX + posZ + posY + posX + posZ + posY + posX + posZ + posY + posX + posZ + posY
			+ posX + posZ + posY + posX + chainX + chainY + chainX + chainZ + chainY + chainX + chainZ +
			chainY + chainX + chainZ + chainY + chainX) * spring * half * damping * spring * half * damping
			* spring * half * damping * spring * half * damping * spring * half * damping * spring * half *
			damping * spring * half * damping * spring * half * damping * spring * half * damping * spring *
			half + 5.0 + 3.0 + 2.0 + 5.0 + 3.0 + 2.0) {}

		index--;
	} while (!keepGoing);

	point = (UnkF9230Func80102FA4Point *)(s32)D_801593F0;
	oldX = D_801593F0[1].pos.x;
	oldY = D_801593F0[1].pos.y;
	oldZ = D_801593F0[1].pos.z;
	lastZ = oldZ;
	lastY = oldY;
	lastX = oldX;
	if (lastX < lastZ) {}

	lastX = (f32)(oldX - ((oldX - ((f32)arg1->positionX)) * half));
	lastY = (f32)(oldY - ((oldY - ((f32)arg1->positionY)) * half));
	lastZ = (f32)(oldZ - ((oldZ - ((f32)arg1->positionZ)) * half));
	point->vel.x = (f32)((lastX - point->pos.x) + (D_801593F0[0].vel.x * damping));
	point->vel.y = (f32)(((lastY - point->pos.y) + (D_801593F0[0].vel.y * damping)) - 4);
	point->vel.z = (f32)((lastZ - point->pos.z) + (D_801593F0[0].vel.z * damping));
	D_801593F0[0].pos.x = (f32)arg1->positionX;
	D_801593F0[0].pos.y = (f32)(vehicleTypes[arg1->typeIndex].height + arg1->positionY);
	D_801593F0[0].pos.z = (f32)arg1->positionZ;
}

void func_80103760_112710(VehicleInstance *arg0, VehicleInstance *arg1) {
	VehicleType *type0;
	VehicleType *type1;
	UnkF9230Func80102FA4Point *point;
	s32 pad0;
	s32 pad1;
	s32 pad2;
	s16 dz;
	s16 x0;
	s16 y0;
	s16 z0;
	f32 dist;
	f32 oneMinus;
	f32 ratio;
	f32 temp;
	s32 pad3;
	s32 pad4;
	s32 pad5;
	s32 pad6;
	s32 pad7;
	s16 dx;
	s16 dy;
	f32 invDist;
	s32 i;
	u32 mass0;

	type0 = &vehicleTypes[arg0->typeIndex];
	type1 = func_800FAFB8_109F68(arg1);

	if (arg1->entityKind == -2) {
		if (arg1->typeIndex == VEHICLE_SIBERIA_LOCOMOV) {
			if ((arg1->facing + 0x2000) & 0x4000) {
				D_80159188.z = arg1->incrementZ;
			} else {
				D_80159188.x = arg1->incrementX;
			}
		} else {
			D_80159188.x = arg1->incrementX;
			D_80159188.z = arg1->incrementZ;
		}
		D_80159188.y = arg1->incrementY;
		arg1->flags |= VEHICLE_FLAG_NEEDS_COLLISION;
	} else {
		MoveVehicleX(arg1, D_80159188.x);
		MoveVehicleY(arg1, D_80159188.y);
		MoveVehicleZ(arg1, D_80159188.z);
	}

	dx = arg0->positionX - arg1->positionX;
	dy = arg0->positionY - arg1->positionY;
	dz = arg0->positionZ - arg1->positionZ;
	if (dy) { }

	dist = (f32)(s32)sqrtf((f32)((dx * dx) + (dy * dy) + (dz * dz)));
	if (D_80158E60) { }
	invDist = D_80158E60 / dist;
	mass0 = type0->mass;
	oneMinus = type0->mass + type1->mass;
	ratio = (f32)mass0 / oneMinus;
	oneMinus = 1.0f - ratio;

	x0 = (s16)(s32)((f32)arg0->positionX - ((f32)dx * oneMinus));
	y0 = (s16)(s32)((f32)arg0->positionY - ((f32)dy * oneMinus));
	z0 = (s16)(s32)((f32)arg0->positionZ - ((f32)dz * oneMinus));

	if (D_80158E60 <= dist) {
		f64 damping;
		f64 impulseScale;
		if ((D_80158E60 * 2) <= dist) {
			func_800FDE00_10CDB0();
			return;
		}

		dx = arg0->positionX - x0;
		dy = arg0->positionY - y0;
		dz = arg0->positionZ - z0;

		dx = (s16)(s32)((f32)dx * invDist);
		dy = (s16)(s32)((f32)dy * invDist);
		dz = (s16)(s32)((f32)dz * invDist);

		impulseScale = 0.1;
		func_80102D00_111CB0(
			arg0,
			(f32)(((x0 + dx) - arg0->positionX) * impulseScale),
			(f32)(((y0 + dy) - arg0->positionY) * impulseScale),
			(f32)(((z0 + dz) - arg0->positionZ) * impulseScale));

		dx = arg1->positionX - x0;
		dy = arg1->positionY - y0;
		dz = arg1->positionZ - z0;

		dx = (s16)(s32)((f32)dx * invDist);
		dy = (s16)(s32)((f32)dy * invDist);
		dz = (s16)(s32)((f32)dz * invDist);

		dx = (x0 + dx) - arg1->positionX;
		dy = (y0 + dy) - arg1->positionY;
		dz = (z0 + dz) - arg1->positionZ;

		if (arg1->typeIndex == VEHICLE_SIBERIA_LOCOMOV) {
			dy = 0;
			if ((arg1->facing + 0x2000) & 0x4000) {
				dx = 0;
			} else {
				dz = 0;
			}
		}

		func_80102D00_111CB0(arg1, (f32)dx, (f32)dy, (f32)dz);

		if (ratio) { }
		damping = 0.9;
		arg1->incrementX = (f32)((f64)arg1->incrementX * damping);
		arg1->incrementY = (f32)((f64)arg1->incrementY * damping);
		arg1->incrementZ = (f32)((f64)arg1->incrementZ * damping);
	}

	i = 2;
	do {
		func_80103308_1122B8(arg0, arg1);
	} while (i--);

	point = &D_801593F0[11];
	i = 0xB;
	if (1) {
		do {
			if (point != (void *)&D_8013FD88_14ED38) { }
			temp = func_800F9F64_108F14((s16)(s32)point->pos.x, (s16)(s32)point->pos.z);
			temp += 15;
			if (point->pos.y < temp) {
				point->pos.y = temp;
			}
			point--;
		} while (i--);

	}
	if (arg1->positionY >= arg0->positionY + 0x78) {
		func_800FDE00_10CDB0();
	}
}

void func_80103D18_112CC8(VehicleInstance *arg0, VehicleInstance *arg1)
{
  func_80103760_112710(arg0, D_80158F8C);
  arg1->speed = 0;
  arg0->flags |= VEHICLE_FLAG_NEEDS_COLLISION;
  if ((arg1->entityKind == -2) && (arg1->flags & VEHICLE_FLAG_AIRBORNE))
  {
	arg1->targetPitch = 0;
	arg1->targetRoll = 0;
	arg1->pitchVelocity = (-arg1->pitch) >> 1;
	arg1->rollVelocity = (-arg1->roll) >> 1;
	arg1->yawVelocity *= 0.9;
  }
}

void func_80103DD0_112D80(void) {
	s16 temp_v1;

	if (D_80052B34->typeIndex != VEHICLE_ALPHA_I) {
		temp_v1 = D_80052B34->fuel;
		if (temp_v1 > 0) {
			if (temp_v1 == 0x5DC) {
				QueueMessage(3);
				temp_v1 = D_80052B34->fuel;
			}
			if (temp_v1 == 2) {
				QueueMessage(0xE);
				temp_v1 = D_80052B34->fuel;
			}
			D_80052B34->fuel = temp_v1 - 2;
		}
	}
}

// Do vehicle acceleration?
void func_80103E54_112E04(VehicleInstance *arg0, OSContPad *arg1) {
	VehicleType *type;
	f32 typeSteer;
	s32 controlState;
	s16 volume;
	s32 direction;
	s32 absStick;
	s32 stickX;
	s32 buttons;
	f64 controlValue;
	f64 speed;
	s32 *directionState;
	s32 *directionTimer;
	f32 *acceleration;
	OSContPad *controller;

	acceleration = &D_80158E58;
	directionTimer = &D_80159254;
	directionState = &D_8015924C;
	typeSteer = vehicleTypes[arg0->typeIndex].maxSteer;
	type = &vehicleTypes[arg0->typeIndex];
	controller = arg1;

	if (!(arg0->flags & VEHICLE_FLAG_AIRBORNE) || (type->typeFlags & 0x20000000)) {
		if ((D_80159320 & 0x40000) && (arg0->typeIndex != VEHICLE_ALPHA_I)) {
			D_80158E5C = 0.0f;
		} else {
			stickX = controller->stick_x;
			if (-stickX < stickX) {
				absStick = stickX;
			} else {
				absStick = -stickX;
			}
			D_80158E5C = (f32)(((f64)(f32)(absStick * stickX) / 300.0) * (f64)typeSteer);
		}

		if (!(arg0->flags & VEHICLE_FLAG_AIRBORNE)) {
			D_80158E5C /= sqrtf((f32)(((f64)(arg0->forwardSpeed >= 0.0f ? arg0->forwardSpeed : -arg0->forwardSpeed) * 0.008333333) + 1.0));
		}

		(*acceleration) = 0.0f;
		func_80103DD0_112D80();
		controlState = controller->button & 0xC000;
		if ((controlState == 0xC000) && (!(vehicleTypes[arg0->typeIndex].typeFlags & 0x10000000) || (vehicleTypes[arg0->typeIndex].typeFlags & 0x400100))) {
			if (!(D_80159320 & 0x04000000)) {
				controlValue = (f64)arg0->forwardSpeed * 2.0;

				if (controlValue >= 0.0) {
					volume = (s16)(u32)controlValue;
				} else {
					volume = (s16)(u32)-controlValue;
				}

				arg0->incrementX += ((f64)(f32)coss(arg0->direction) * (1.0 / 32768.0)) * (f64)arg0->forwardSpeed;
				arg0->incrementZ += ((f64)(f32)sins(arg0->direction) * (1.0 / 32768.0)) * (f64)arg0->forwardSpeed;
				SetVehicleForwardSpeed(arg0, 0.0f);
				arg0->direction = arg0->facing;
			}

			D_80159320 |= 0x04000000;
			D_80158C58[arg0 - vehicleInstances] = arg0->forwardSpeed;
			if ((arg0 == D_80052B34) && !(arg0->flags & VEHICLE_FLAG_AIRBORNE) && (waterLevel != arg0->positionY) && (type->steerPoint != 0) && (GetVehicleGroundSpeed(arg0) > 5.0f)) {
				if (D_80159272 == 0) {
					D_80159272 = 1;
					func_80001144_1D44(((u8 *)&volume)[1], 0x14, 5);
				}
			} else {
				D_80159272 = 0;
			}

			controlValue = 0.05;
		} else {
			direction = *directionState;
			if ((direction == 0) && ((f64)arg0->forwardSpeed < -0.05)) {
				direction = -1;
			}
			if ((direction == 0) && (0.05 < (f64)arg0->forwardSpeed)) {
				direction = 1;
			}

			controlValue = 0.05;
			if (controlState == 0) {
				(*directionTimer) = 0;
				direction = 0;
				D_8013FD88_14ED38 = 1;
			}

			D_80159320 &= ~0x04000000;
			buttons = controller->button;
			if (buttons & 0x8000) {
				if (D_8013FD88_14ED38 == 1) {

					if (arg0 != (void *)&D_8013FD88_14ED38) { }
					if (arg0 != (void *)&D_8013FD88_14ED38) { }
					if (arg0 != (void *)&D_8013FD88_14ED38) { }
					if (arg0 != (void *)&D_8013FD88_14ED38) { }
					if (arg0 != (void *)&D_8013FD88_14ED38) { }
					if (arg0 != (void *)&D_8013FD88_14ED38) { }
					if (arg0 != (void *)&D_8013FD88_14ED38) { }
					if (arg0 != (void *)&D_8013FD88_14ED38) { }
					if (arg0 != (void *)&D_8013FD88_14ED38) { }
					if (arg0 != (void *)&D_8013FD88_14ED38) { }
					*directionState = direction;

					if (arg0 != (void *)&D_8013FD88_14ED38) { }
					func_80001144_1D44(0x28U, 5, 3);
					controlValue = 0.05;
					D_8013FD88_14ED38 = 0;
					direction = *directionState;
				}

				speed = arg0->forwardSpeed;
				if ((speed < -0.05) || (direction >= 0) || (++(*directionTimer) > D_80047724) || (waterLevel == arg0->positionY)) {
					(*acceleration) = (f32)((f64)(*acceleration) + 1.0);
					buttons = controller->button;
				} else {
					arg0->forwardSpeed = (f32)(speed * 0.5);
					buttons = controller->button;
				}
			}

			*directionState = direction;
			if (buttons & 0x4000) {
				speed = arg0->forwardSpeed;
				D_8015924C = direction;
				if ((controlValue < speed) || ((*directionState = direction) <= 0) || (--(*directionTimer) < -D_80047724) || (waterLevel == arg0->positionY)) {
					if (D_8013FD88_14ED38 == 1) {
						func_80001144_1D44(0x14U, 5, 3);
						controlValue = 0.05;
						D_8013FD88_14ED38 = 0;
					}

					(*acceleration) = (f32)((f64)(*acceleration) - 1.0);
					if ((arg0 == D_80052B34) && !(arg0->flags & VEHICLE_FLAG_AIRBORNE) && (waterLevel != arg0->positionY) && (type->steerPoint != 0) && ((f64)arg0->forwardSpeed > 10.0)) {
						if (D_80159272 == 0) {
							D_80159272 = 1;
						}
					} else {
						D_80159272 = 0;
					}

					if (arg0->flags & VEHICLE_FLAG_AIRBORNE) {
						if (arg0->pitch < 0xBB8) {
							if (controlValue < (f64)arg0->forwardSpeed) {
								arg0->forwardSpeed = (f32)((f64)arg0->forwardSpeed * 0.94);
							}
						}
						(*acceleration) = 0.0f;
					} else {
						if (controlValue < (f64)arg0->forwardSpeed) {
							arg0->forwardSpeed = (f32)((f64)arg0->forwardSpeed * 0.94);
						}
					}
				} else {
					arg0->forwardSpeed = (f32)(speed * 0.5);
					D_80159272 = 0;
				}
			}
		}

		if (D_80159272 != 0) {
			func_801371B8_146168(arg0, 0x18B, arg0->positionX, arg0->positionY, arg0->positionZ, -1.0f);
			controlValue = 0.05;
		}

		if ((arg0 == D_80052B34) && (D_80159272 != 0) && (!(currentControllerStates[0].button & BUTTON_B) || ((f64)arg0->forwardSpeed <= controlValue)) && !(D_80159320 & 0x04000000)) {
			D_80159272 = 0;
		}

		if (arg0->fuel <= 0) {
			controlState = !type->steerPoint;
			(*acceleration) = 0.0f;
			if (controlState) {
				D_80158E5C = 0.0f;
			}
			arg0->fuel = 0;
		}

		D_80158E58 /= 16;
	}
}

// Helicopter (and plane?) controls.
void func_801047C8_113778(VehicleInstance *arg0, OSContPad *arg1) {
	VehicleType *type;
	VehicleFlightSpec *tableEntry;
	f32 maxSteer;
	s32 pad0;
	f32 sp2C;
	s16 sp2A;
	s32 pad1;
	s16 pad2;
	s16 trig;
	s32 typeFlags;
	s32 stickX;
	s32 absStickX;

	type = &vehicleTypes[arg0->typeIndex];
	tableEntry = &D_80140768_14F718[type->flightSpecIndex];
	maxSteer = vehicleTypes[arg0->typeIndex].maxSteer;

	D_80158E5C = 0.0f;
	D_80158E58 = 0.0f;
	arg0->targetRoll = 0;
	arg0->targetPitch = 0;

	func_80103DD0_112D80();

	if (D_801591AC == 0 && arg0->fuel != 0) {
		typeFlags = type->typeFlags;
		if (!(typeFlags & 0x10000) || !(D_80159320 & 0x40000)) {
			if (arg0->typeIndex == VEHICLE_ADAM || (typeFlags & 0x20000000)) {
				func_8011DE60_12CE10(1);
			}

			sp2A = arg0->positionY - GetSurfaceHeightAboveWater(arg0->positionX, arg0->positionZ);

			if (arg0->typeIndex == VEHICLE_ADAM || (type->typeFlags & 0x20000000)) {
				func_8011DE60_12CE10(0);
			}

			if (D_80159304 == 0 || currentLevel != LEVEL_AMERICA || arg0->typeIndex != VEHICLE_AMERICA_ALIEN_TANK) {
				u32 buttons = currentControllerStates[0].button;
				if (buttons & BUTTON_A) {
					func_80001144_1D44(0x1E, 5, 3);
					arg0->incrementY += (f32)tableEntry->verticalThrust;
					arg0->flags |= VEHICLE_FLAG_AIRBORNE;
					buttons = currentControllerStates[0].button;
				}

				if (buttons & BUTTON_B) {
					func_80001144_1D44(0x14, 5, 3);
					arg0->incrementY -= (f32)tableEntry->verticalThrust;
				}
			}

			arg0->incrementY = (f32)((f64)arg0->incrementY * 0.9);

			if (sp2A >= 0x97 || (currentLevel == LEVEL_AMERICA && arg0->typeIndex == VEHICLE_AMERICA_ALIEN_TANK)) {
				arg0->targetPitch = (s16)(arg1->stick_y * 80);
				arg0->targetRoll = (s16)(-arg1->stick_x * 40);
			}

			stickX = arg1->stick_x;
			if (-stickX < stickX) {
				absStickX = stickX;
			} else {
				absStickX = -stickX;
			}


			D_80158E5C = (f32)(((f64)(f32)(absStickX * stickX) / 300.0) * (f64)maxSteer);

			if (currentControllerStates[1].stick_x >= 0) {
				absStickX = currentControllerStates[1].stick_x;
			} else {
				absStickX = -currentControllerStates[1].stick_x;
			}

			if (absStickX >= 0xB) {
				arg0->targetRoll += -currentControllerStates[1].stick_x * 59;
			}

			typeFlags = arg0->flags & VEHICLE_FLAG_AIRBORNE;
			if (typeFlags == 0 && arg0->incrementY < 0.0f) {
				typeFlags = ((volatile VehicleInstance *)arg0)->flags & VEHICLE_FLAG_AIRBORNE;
				arg0->incrementY = 0.0f;
			}

			if (typeFlags != 0 && !(currentControllerStates[0].button & BUTTON_R)) {
				trig = sins((u16)arg0->pitch);
				sp2C = (f32)((((f64)(f32)trig * (1.0 / 32768.0)) * (f64)((f32)(u32)type->acceleration * D_801591F0)) * 0.0833333333);

				trig = coss((u16)arg0->facing);
				func_801027E8_111798(arg0,
					(f32)(((f64)(f32)trig * (1.0 / 32768.0)) * (f64)sp2C),
					0.0f,
					(f32)(((f64)(f32)sins((u16)arg0->facing) * (1.0 / 32768.0)) * (f64)sp2C));

				trig = sins((u16)arg0->roll);
				sp2C = (f32)((((f64)(f32)trig * (1.0 / 32768.0)) * (f64)((f32)(u32)type->acceleration * D_801591F0)) * 0.0833333333);

				trig = sins((u16)arg0->facing);
				func_801027E8_111798(arg0,
					(f32)(((f64)(f32)trig * (1.0 / 32768.0)) * (f64)sp2C),
					0.0f,
					(f32)((-((f64)(f32)coss((u16)arg0->facing) * (1.0 / 32768.0))) * (f64)sp2C));
			}

			if (currentControllerStates[0].button & BUTTON_B) {
				f64 damping;
				damping = 0.97;
				SetVehicleForwardSpeed(D_80052B34, (f32)((f64)D_80052B34->forwardSpeed * damping));
				damping = 0.97;
				D_80052B34->incrementX = (f32)((f64)D_80052B34->incrementX * damping);
				D_80052B34->incrementY = (f32)((f64)D_80052B34->incrementY * damping);
				D_80052B34->incrementZ = (f32)((f64)D_80052B34->incrementZ * damping);
			}

			if (arg0->fuel <= 0) {
				if (vehicleTypes[D_80052B34->typeIndex].steerPoint == 0) {
					D_80158E5C = 0.0f;
				}

				D_80158E58 = 0.0f;
				arg0->fuel = 0;
			}
		}
	}
}

void func_80104E00_113DB0(VehicleInstance *arg0, OSContPad *arg1) {
	VehicleType *type;
	s32 pad0;
	f32 maxSteer;
	s32 pad1;
	f32 sp2C;
	s32 pad2;
	s32 stickX;
	s16 pad3;
	s16 trig;
	s32 absStickX;

	maxSteer = (f32)vehicleTypes[arg0->typeIndex].maxSteer;
	type = &vehicleTypes[arg0->typeIndex];

	func_800F9F00_108EB0(arg0->positionX, arg0->positionZ);

	D_80158E5C = 0.0f;
	D_80158E58 = 0.0f;
	arg0->targetRoll = 0;
	arg0->targetPitch = 0;

	func_80103DD0_112D80();

	if (D_801591AC == 0 && arg0->fuel != 0 && (!(type->typeFlags & 0x10000) || !(D_80159320 & 0x40000))) {
		if (currentControllerStates[0].button & BUTTON_A) {
			arg0->incrementY += 20.0f;
		}

		if (currentControllerStates[0].button & BUTTON_B) {
			arg0->incrementY -= 20.0f;
		}

		if (arg1->button & 0x10) {
			arg0->targetRoll = (s16)(-arg1->stick_x * 80);
		} else {
			arg0->incrementY = (f32)((f64)arg0->incrementY - ((f64)arg0->incrementY * 0.1));
			arg0->targetPitch = (s16)(arg1->stick_y * 80);
			arg0->targetRoll = (s16)(-arg1->stick_x * 40);

			stickX = arg1->stick_x;
			if (-stickX < stickX) {
				absStickX = stickX;
			} else {
				absStickX = -stickX;
			}

			D_80158E5C = (f32)(((f64)(f32)(absStickX * stickX) / 300.0) * (f64)maxSteer);
		}

		if (!(arg0->flags & VEHICLE_FLAG_AIRBORNE) && arg0->incrementY < 0.0f) {
			arg0->incrementY = 0.0f;
		}

		trig = sins((u16)arg0->pitch);
		sp2C = (f32)((((f64)(f32)trig * (1.0 / 32768.0)) * (f64)((f32)(u32)type->acceleration * D_801591F0)) / 12.0);

		trig = coss((u16)arg0->facing);
		func_80102D00_111CB0(arg0, (f32)(((f64)(f32)trig * (1.0 / 32768.0)) * (f64)sp2C), 0.0f,
							(f32)(((f64)(f32)sins((u16)arg0->facing) * (1.0 / 32768.0)) * (f64)sp2C));

		trig = sins((u16)arg0->roll);
		sp2C = (f32)((((f64)(f32)trig * (1.0 / 32768.0)) * (f64)((f32)(u32)type->acceleration * D_801591F0)) / 12.0);

		trig = sins((u16)arg0->facing);
		func_80102D00_111CB0(arg0, (f32)(((f64)(f32)trig * (1.0 / 32768.0)) * (f64)sp2C), 0.0f,
							(f32)((-((f64)(f32)coss((u16)arg0->facing) * (1.0 / 32768.0))) * (f64)sp2C));

		if (currentControllerStates[0].button & BUTTON_B) {
			f64 damping;
			damping = 0.97;
			SetVehicleForwardSpeed(D_80052B34, (f32)((f64)D_80052B34->forwardSpeed * damping));
			damping = 0.97;
			D_80052B34->incrementX = (f32)((f64)D_80052B34->incrementX * damping);
			D_80052B34->incrementY = (f32)((f64)D_80052B34->incrementY * damping);
			D_80052B34->incrementZ = (f32)((f64)D_80052B34->incrementZ * damping);
		}

		if (arg0->fuel <= 0) {
			if (vehicleTypes[D_80052B34->typeIndex].steerPoint == 0) {
				D_80158E5C = 0.0f;
			}

			D_80158E58 = 0.0f;
			arg0->fuel = 0;
		}
	}
}

/* Handle player vehicle controls, weapons, steering, and gear changes. */
void func_801052E8_114298(Unk80052B2C *arg0, OSContPad *arg1) {
	f32 threshold;
	VehicleType *type;
	VehicleInstance *vehicle;
	s32 align;
	s16 angle;
	s32 weaponIndex;
	s16 recoil;
	s16 maxSpeed;
	s16 gear;
	s16 delay;
	f32 speed;
	f32 *gears;
	f32 steering;
	s32 worldX;
	s32 worldY;
	s32 worldZ;

	vehicle = arg0->vehicle;
	type = &vehicleTypes[vehicle->typeIndex];
	if (D_801591AC != 0 || D_8015930E != 0 || D_801493E2 == 0) {
		return;
	}
	D_80158E58 = 0.0f;
	D_80158E5C = 0.0f;
	if ((type->typeFlags & 0x100000) && !(vehicle->flags & VEHICLE_FLAG_AIRBORNE) &&
		((&arg1)[0]->button & 0x8000) && !(D_80159320 & 0x40000)) {
		vehicle->flags |= VEHICLE_FLAG_AIRBORNE;
		vehicle->targetSurfaceClearance++;
		MoveVehicleY(vehicle, 1.0f);
	}
	if (type->weapon1 != 0x41 &&
		(((vehicle->flags & VEHICLE_FLAG_AIRBORNE) && (type->typeFlags & 0x20000000)) ||
		 (waterLevel >= vehicle->positionY && (type->typeFlags & 0x10000000)) ||
		 (waterLevel < vehicle->positionY && !(vehicle->flags & VEHICLE_FLAG_AIRBORNE) && (type->typeFlags & 0x20)) ||
		 (waterLevel - vehicle->positionY < (type->height >> 1) && (type->typeFlags & 0x20)))) {
		if (vehicle->typeIndex != VEHICLE_ADAM) {
			if (type->typeFlags & 0x100000) {
				if (vehicle->positionY < waterLevel) {
					func_80104E00_113DB0(arg0->vehicle, arg1);
				} else {
					func_801047C8_113778(arg0->vehicle, arg1);
				}
			} else {
				func_80103E54_112E04(arg0->vehicle, arg1);
			}
		} else if (!(D_80159320 & 0x200000)) {
			UpdatePlayerOnFoot(arg0->vehicle, arg1);
		}
		if (vehicle->typeIndex == VEHICLE_ADAM && waterLevel >= vehicle->positionY && !(playerStateFlags & 8)) {
			vehicle->flags |= VEHICLE_FLAG_AIRBORNE;
			if (currentControllerStates[0].button & BUTTON_B) vehicle->targetSurfaceClearance += 10;
			if (currentControllerStates[0].button & BUTTON_A) vehicle->targetSurfaceClearance -= 10;
		}
		if ((type->typeFlags & 0x20000000) && D_8015926C < vehicle->targetSurfaceClearance) {
			vehicle->targetSurfaceClearance = D_8015926C;
		}
	}
	if ((type->typeFlags & 0x08000000) && vehicle->weaponCooldownOrWreckAge == 0) {
		if (D_80050AD4 == 0) {
			type->gun1X = -type->gun1X;
			weaponIndex = type->gun1PropIndex;
			if (weaponIndex != 0) {
				D_8013FDA8_14ED58[weaponIndex].unk8.unk0 = -D_8013FDA8_14ED58[weaponIndex].unk8.unk0;
			}
		} else {
			type->gun2X = -type->gun2X;
			weaponIndex = type->gun2PropIndex;
			if (weaponIndex != 0) {
				D_8013FDA8_14ED58[weaponIndex].unk8.unk0 = -D_8013FDA8_14ED58[weaponIndex].unk8.unk0;
			}
		}
	}
	if (currentLevel == LEVEL_GREECE && vehicle->typeIndex == VEHICLE_GREECE_MK_I_CROCODILE && (D_80050AD4 == 0 || D_80050AD4 == 1)) {
		if (D_80052B2C->heading < 0) D_80050AD4 = 0;
		else D_80050AD4 = 1;
	}
	if (D_80050AD4 == 0 && type->weapon1 == 0x41) D_80050AD4 = 1;
	if (D_80050AD4 == 1 && type->weapon2 == 0) D_80050AD4 = 0;
	do {
		switch (currentLevel) {
		case LEVEL_GREECE:
			if (vehicle->typeIndex == VEHICLE_GREECE_FIRE_ENGINE && (currentControllerStates[0].button & BUTTON_Z)) {
				angle = vehicle->facing - D_80052B2C->heading;
				func_80128504_1374B4((AlienInstance *)vehicle, 0, &worldX, &worldY, &worldZ);
				if (D_801409F4_14F9A4[0] == 0) {
					D_8015927C = CreateWaterJetEffect(worldX, worldY, worldZ,
						((f32)coss(angle) * (1.0 / 32768.0)) * 60.0, 30, ((f32)sins(angle) * (1.0 / 32768.0)) * 60.0);
					D_801409F4_14F9A4[0] = 1;
				} else {
					if (AddWaterJetParticle(D_8015927C, worldX, worldY, worldZ,
						((f32)coss(angle) * (1.0 / 32768.0)) * 60.0, 30, ((f32)sins(angle) * (1.0 / 32768.0)) * 60.0) == -13) D_801409F4_14F9A4[0] = 0;
				}
				continue;
			} else D_801409F4_14F9A4[0] = 0;
			break;
		case LEVEL_JAVA: break;
		case LEVEL_AMERICA:
			if (vehicle->typeIndex == VEHICLE_AMERICA_MR_LOLLY) continue;
			break;
		case LEVEL_SIBERIA:
			if (vehicle->typeIndex == VEHICLE_SIBERIA_SCUD_LAUNCHER && D_80050AD4 == 0 && func_8000726C_7E6C(5)) {
				func_8000345C_405C(0x2000);
				if (arg1->button & 0x2000) {
					if (!(vehicle->flags & 0x10)) {
						D_801591AC = 2;
						D_80159316 = D_80149440;
					} else QueueMessage(10);
				}
				continue;
			} else if (vehicle->typeIndex == VEHICLE_SIBERIA_SCUD_MISSILE && (currentControllerStates[0].button & BUTTON_Z) && vehicle->fuel != 0) {
				vehicle->fuel = 0;
				D_80258062 = 0;
				continue;
			} else if (vehicle->typeIndex == VEHICLE_SIBERIA_HANGMAN_B && isButtonNewlyPressed(0, 0x2000) && vehicle->weaponCooldownOrWreckAge == 0) {
				if (D_80158F8C != 0) { func_800FDE00_10CDB0(); continue; }
				if (func_800FC1CC_10B17C()) vehicle->weaponCooldownOrWreckAge = 20;
				continue;
			}
			break;
		}
		{
			if (!(D_80159320 & 0x10000)) {
				if ((type->typeFlags & 0x800000) && (currentControllerStates[0].button & BUTTON_R)) {
					D_80159320 |= 0x80000;
					if (vehicle->weaponCooldownOrWreckAge == 0 && (currentControllerStates[0].button & BUTTON_Z)) {
						D_80159236 = type->weapon2;
						recoil = weaponTable[D_80159236].impulseStrength / ((type->mass >> 7) + 1);
						func_80102DDC_111D8C(vehicle, (s16)(vehicle->facing - D_80052B2C->heading - 0x8000), 0, recoil);
						vehicle->pitchVelocity += -((f32)coss(D_80052B2C->heading) * (1.0 / 32768.0)) * (recoil << 4);
						vehicle->rollVelocity += ((f32)sins(-D_80052B2C->heading) * (1.0 / 32768.0)) * (recoil << 4);
						func_8012B150_13A100((s32)vehicle, 1, (Vec3s *)D_80158FF4, D_80158FEC != NULL ? (s32)D_80158FEC : (s32)D_80158FF4);
					}
				} else D_80159320 &= ~0x80000;
			} else D_80159320 &= ~0x80000;
			if (!(D_80159320 & 0x10000) && (arg1->button & 0x2000) && D_80050AD4 < 2 && D_80031414 == 0 && vehicle->weaponCooldownOrWreckAge == 0 && vehicle->typeIndex != VEHICLE_ADAM) {
				if (D_80050AD4 == 0) D_80159236 = type->weapon1;
				else D_80159236 = type->weapon2;
				recoil = weaponTable[D_80159236].impulseStrength / ((type->mass >> 7) + 1);
				func_80102DDC_111D8C(vehicle, (s16)(vehicle->facing - D_80052B2C->heading - 0x8000), 0, recoil);
				vehicle->pitchVelocity += -((f32)coss(D_80052B2C->heading) * (1.0 / 32768.0)) * (recoil << 4);
				vehicle->rollVelocity += ((f32)sins(-D_80052B2C->heading) * (1.0 / 32768.0)) * (recoil << 4);
				func_8012B150_13A100((s32)vehicle, (D_80050AD4 == 0 ? 0 : 1), (Vec3s *)D_80158FF4, D_80158FEC != NULL ? (s32)D_80158FEC : (s32)D_80158FF4);
			}
		}
		break;
	} while (0);
	if (vehicle->flags & 0x400) return;
	if (vehicle == D_80052B34 && (D_80159320 & 0x4000000)) {
		vehicle->yawVelocity = D_80158E5C * 1.5;
		speed = GetVehicleGroundSpeed(vehicle);
		if (speed < 16.0f) vehicle->yawVelocity *= speed * 0.0625;
	} else if (type->steerPoint != 0) {
		speed = D_80158E5C * 0.1666666667;
		vehicle->yawVelocity = Atan2s(type->steerPoint + ((f64)vehicle->forwardSpeed + (f64)vehicle->forwardSpeed), speed);
		if (vehicle->forwardSpeed >= 0.0f) speed = vehicle->forwardSpeed;
		else speed = -vehicle->forwardSpeed;
		if (speed < 16.0f) vehicle->yawVelocity *= speed * 0.0625;
		if (vehicle->forwardSpeed < 0.0f) vehicle->yawVelocity = -vehicle->yawVelocity;
	} else if (vehicle->typeIndex != VEHICLE_ADAM) vehicle->yawVelocity = D_80158E5C;
	if (vehicle->typeIndex != VEHICLE_ADAM && D_8004DCBC == 0 && currentControllerStates[0].stick_x < 30 && currentControllerStates[0].stick_x >= -29 && !(vehicle->flags & 2) && !(type->typeFlags & 0x400000) && (vehicle != D_80052B34 || !(D_80159320 & 0x4000000))) {
		if (terrainHeightmap[vehicle->positionZ >> 8].objects[vehicle->positionX >> 8].terrainObject && !terrainHeightmap[vehicle->positionZ >> 8].objects[vehicle->positionX >> 8].flag10) {
			switch (terrainHeightmap[vehicle->positionZ >> 8].objects[vehicle->positionX >> 8].terrainType) {
			case 14:
				if (vehicle->speed >= 17) {
					align = (s16)((vehicle->facing & 0x3FFF) - 0x2000);
					if (align & 7) align = (s16)(align | 8);
					vehicle->yawVelocity -= align >> 4;
					vehicle->direction += func_800F9C50_108C00(vehicle->facing, vehicle->direction) >> 4;
				}
				break;
			case 10: case 11: case 15:
				if (vehicle->speed >= 17) {
					align = (s16)(((vehicle->facing + 0x2000) & 0x3FFF) - 0x2000);
					if (align & 7) align = (s16)(align | 8);
					vehicle->yawVelocity -= align >> 4;
					vehicle->direction += func_800F9C50_108C00(vehicle->facing, vehicle->direction) >> 4;
				}
				break;
			}
		}
	}
	steering = ((D_801591EC * D_80158E58 * ((f32)(u32)type->acceleration * D_801591F0)) * (f32)((u32)type->acceleration + 40.0)) / ((vehicle->speed >= 0 ? vehicle->speed : -vehicle->speed) + 30.0);
	if (!(type->typeFlags & 0x400000)) {
		if (D_80159320 & 0x4000000) func_80102DDC_111D8C(vehicle, vehicle->facing, 0, steering);
		else AddVehicleForwardSpeed(vehicle, steering);
	} else func_80102DDC_111D8C(vehicle, vehicle->facing, 0, steering);
	maxSpeed = type->maxSpeed;
	if (vehicle->speed < type->minSpeed) SetVehicleForwardSpeed(vehicle, type->minSpeed);
	if (maxSpeed < vehicle->speed) SetVehicleForwardSpeed(vehicle, maxSpeed);
	delay = D_801409F0_Read;
	vehicle->flags |= 1;
	if (delay != 0) delay--;
	gears = D_801408B4_14F864[type->engineAudioProfile];
	D_8004DCC4 = vehicle->forwardSpeed * 16.0f;
	D_8004DCC8 = maxSpeed;
	D_801409F0_Begin = delay;
	switch (type->engineAudioProfile) {
	case 0: case 1: case 2:
		gear = D_801409EC_Read;
		D_8004DCC0 = D_8004DCC4 / gears[gear];

		if (gears != &D_8004DCC4) { }
		if (gears != &D_8004DCC4) { }
		if (gears != &D_8004DCC4) { }
		if (gears != &D_8004DCC4) { }
		if (gears != &D_8004DCC0) { }
		if (gears != &D_8004DCC0) { }
		if (gears != &D_8004DCC0) { }
		if (gears != &D_8004DCC0) { }
		if (gears != &D_8004DCC0) { }
		if (gears != &D_8004DCC0) { }
		if (gears != &D_8004DCC0) { }
		if (gears != &D_8004DCC0) { }
		if (gears != &D_8004DCC0) { }
		if (gears != &D_8004DCC0) { }
		if (gears != &D_8004DCC0) { }
		if (gears != &D_8004DCC0) { }
		if (gears != &D_8004DCC0) { }
		if (gears != &D_8004DCC0) { }
		if (D_8004DCC0 < gears[9] && gear > 0 && delay == 0) {
			gear--;
			delay = 10;
		}
		threshold = gears[8];
		D_801409EC_14F99C = gear;
		D_801409F0_14F9A0 = delay;
		if (threshold < D_8004DCC0) {
			D_801409EC_Update = gear;
			D_801409F0_Update = delay;
			if (gear < 7) {
				D_801409EC_Shift = gear;
				D_801409F0_Shift = delay;
				if (delay == 0) {
					gear++;
					D_801409EC_Next = gear;
					D_801409F0_Next = delay = (delay % 1) + 10;
				}
			}
		}
		if (threshold < D_8004DCC0) D_8004DCC0 = threshold;
		break;
	case 3: gear = D_801409EC_Read;
		D_8004DCC0 = D_8004DCC4 / gears[gear]; break;
	case 4: case 5: gear = D_801409EC_Read;
		D_8004DCC0 = D_8015930C / gears[gear]; break;
	case 6: D_8004DCC0 = 0.0f; break;
	}
	D_8004DCC0 = D_8004DCC0 > gears[10] ? D_8004DCC0 : gears[10];
}

void func_80106628_1155D8(VehicleInstance *arg0) {
	VehicleType *type;
	s16 gridAngleX;
	s16 gridAngleY;
	s8 gridX;
	s8 gridY;
	u8 tileType;
	u8 nextMoveMask;
	u8 moveMask;
	s16 mapX;
	s16 mapY;
	u16 tileWord;
	s16 pad62;
	s16 tempS16;
	s32 absSteerDelta;
	u8 pad5B;
	s8 pad5A;
	s8 stepY;
	s8 stepX;
	s16 steerDelta;
	s16 tileFlipX;
	s16 tileFlipY;
	s32 pad48;
	s32 steerStep;

	type = &vehicleTypes[arg0->typeIndex];
	arg0->flags |= VEHICLE_FLAG_NEEDS_COLLISION;
	func_80014508_15108(arg0, 1, 1);

	if (-(arg0->positionX - arg0->roadTargetX) < (arg0->positionX - arg0->roadTargetX)) {
		gridAngleX = (arg0->positionX - arg0->roadTargetX);
	} else {
		gridAngleX = -(arg0->positionX - arg0->roadTargetX);
	}

	if (-(arg0->positionZ - arg0->roadTargetZ) < (arg0->positionZ - arg0->roadTargetZ)) {
		gridAngleY = (arg0->positionZ - arg0->roadTargetZ);
	} else {
		gridAngleY = -(arg0->positionZ - arg0->roadTargetZ);
	}

	if ((gridAngleX < 0x61) && (gridAngleY < 0x61)) {
		gridX = arg0->roadTileX;
		gridY = arg0->roadTileZ;

		tileWord = func_800B325C_C220C(gridX, gridY, 0xFFFF);
		tileType = (tileWord & 0x7C0) >> 6;
		nextMoveMask = D_801407F4_14F7A4[tileType].directions;
		tileFlipX = ((tileWord & 0x4000) == 0) ^ ((gridX & 1) == 0);
		tileFlipY = ((tileWord & 0x2000) == 0) ^ ((gridY & 1) == 0);
		moveMask = 0;

		if (tileFlipX != 0) {
			if (nextMoveMask & 8) {
				moveMask = 4;
			}
			if (nextMoveMask & 4) {
				moveMask |= 8;
			}
		} else {
			moveMask = nextMoveMask;
			moveMask &= 0xC;
		}

		if (tileFlipY != 0) {
			if (nextMoveMask & 1) {
				moveMask |= 2;
			}
			if (nextMoveMask & 2) {
				moveMask |= 1;
			}
		} else {
			moveMask |= nextMoveMask & 3;
		}

		nextMoveMask = moveMask;
		if (nextMoveMask & arg0->roadDirectionMask) {
			if ((func_800038E0_44E0() >= 0xC351) &&
				((tileType == 0xF) || (tileType == 0x12) || (tileType == 0x13))) {
				if (arg0->roadDirectionMask & 3) {
					nextMoveMask = moveMask & 0xC;
				}
				if (arg0->roadDirectionMask & 0xC) {
					nextMoveMask &= 3;
				}
			} else {
				if (moveMask) {}
				nextMoveMask = arg0->roadDirectionMask;
			}
		} else {
			if (arg0->roadDirectionMask & 3) {
				nextMoveMask = moveMask & 0xC;
			} else {
				nextMoveMask = moveMask & 3;
			}
		}

		if (nextMoveMask == 0) {
			if (arg0->roadDirectionMask & 3) {
				nextMoveMask = (~arg0->roadDirectionMask) & 3;
			} else {
				nextMoveMask = (~arg0->roadDirectionMask) & 0xC;
			}
		}

		if ((nextMoveMask & 3) == 3) {
			if (func_800038E0_44E0() >= 0x8000) {
				nextMoveMask = 1;
			} else {
				nextMoveMask = 2;
			}
		} else if ((nextMoveMask & 0xC) == 0xC) {
			if (func_800038E0_44E0() >= 0x8000) {
				nextMoveMask = 8;
			} else {
				nextMoveMask = 4;
			}
		}

		if (tileType == 0xB) {
			if (nextMoveMask & 4) {
				if ((func_800B325C_C220C(gridX, gridY, 0x3C0) >> 6) == 0xB) {
					do {
						gridX--;
					} while ((func_800B325C_C220C(gridX, gridY, 0x3C0) >> 6) == 0xB);
				}
				arg0->spawnIndexAndPathState = (arg0->spawnIndexAndPathState & 0xFF3F) | 0x40;
				if ((gridX + 2) < (s8)arg0->roadTileX) {
					gridX++;
				}
			} else {
				if ((func_800B325C_C220C(gridX, gridY, 0x3C0) >> 6) == 0xB) {
					do {
						gridX++;
					} while ((func_800B325C_C220C(gridX, gridY, 0x3C0) >> 6) == 0xB);
				}
				arg0->spawnIndexAndPathState = (arg0->spawnIndexAndPathState & 0xFF3F) | 0x40;
				if ((s8)arg0->roadTileX < (gridX - 2)) {
					gridX--;
				}
			}
		} else if (tileType == 0xA) {
			if (nextMoveMask & 1) {
				if ((func_800B325C_C220C(gridX, gridY, 0x3C0) >> 6) == 0xA) {
					do {
						gridY--;
					} while ((func_800B325C_C220C(gridX, gridY, 0x3C0) >> 6) == 0xA);
				}
				arg0->spawnIndexAndPathState = (arg0->spawnIndexAndPathState & 0xFF3F) | 0x40;
				if ((gridY + 2) < (s8)arg0->roadTileZ) {
					gridY++;
				}
			} else {
				if ((func_800B325C_C220C(gridX, gridY, 0x3C0) >> 6) == 0xA) {
					do {
						gridY++;
					} while ((func_800B325C_C220C(gridX, gridY, 0x3C0) >> 6) == 0xA);
				}
				arg0->spawnIndexAndPathState = (arg0->spawnIndexAndPathState & 0xFF3F) | 0x40;
				if ((s8)arg0->roadTileZ < (gridY - 2)) {
					gridY--;
				}
			}
		} else if (tileType == 0xE) {
			switch (arg0->roadDirectionMask) {
			case 1:
				stepX = -1;
				stepY = (tileFlipX != 0) ? -1 : 1;
				break;
			case 2:
				stepX = 1;
				stepY = (tileFlipX != 0) ? -1 : 1;
				break;
			case 8:
				stepY = 1;
				stepX = (tileFlipY != 0) ? -1 : 1;
				break;
			case 4:
				stepY = -1;
				stepX = (tileFlipY != 0) ? -1 : 1;
				break;
			}

			if ((func_800B325C_C220C(gridX, gridY, 0x3C0) >> 6) == 0xE) {
				do {
					gridX += stepY;
					gridY += stepX;
				} while ((func_800B325C_C220C(gridX, gridY, 0x3C0) >> 6) == 0xE);
			}

			arg0->spawnIndexAndPathState = (arg0->spawnIndexAndPathState & 0xFF3F) | 0x40;
		} else {
			if (nextMoveMask == 1) {
				gridY--;
			}
			if (nextMoveMask == 8) {
				gridX++;
			}
			if (nextMoveMask == 2) {
				gridY++;
			}
			if (nextMoveMask == 4) {
				gridX--;
			}

			arg0->spawnIndexAndPathState = (arg0->spawnIndexAndPathState & 0xFF3F) | 0x80;
		}

		func_800FC7E0_10B790(gridX, gridY, &mapX, &mapY);

		if (nextMoveMask == 1) {
			mapX += 0x10;
		}
		if (nextMoveMask == 2) {
			mapX -= 0x10;
		}
		if (nextMoveMask == 8) {
			mapY += 0x10;
		}
		if (nextMoveMask == 4) {
			mapY -= 0x10;
		}

		if (arg0->roadDirectionMask == 1U) {
			mapX += 0x10;
		}
		if (arg0->roadDirectionMask == 2) {
			mapX -= 0x10;
		}
		if (arg0->roadDirectionMask == 8) {
			mapY += 0x10;
		}
		if (arg0->roadDirectionMask == 4) {
			mapY -= 0x10;
		}

		arg0->roadDirectionMask = nextMoveMask;
		arg0->roadTileX = gridX;
		arg0->roadTileZ = gridY;
		arg0->roadTargetX = (gridX << 8) + mapX;
		arg0->roadTargetZ = (gridY << 8) + mapY;
	}

	gridAngleX = arg0->roadTargetX - arg0->positionX;
	gridAngleY = arg0->roadTargetZ - arg0->positionZ;
	tempS16 = Atan2s((f32)gridAngleX, (f32)gridAngleY);
	if ((steerDelta = func_800F9C50_108C00(tempS16, arg0->facing), -func_800F9C50_108C00(tempS16, arg0->facing) < steerDelta)) {
		absSteerDelta = func_800F9C50_108C00(tempS16, arg0->facing);
	} else {
		absSteerDelta = -func_800F9C50_108C00(tempS16, arg0->facing);
	}

	if (((u32)arg0->pathFlags >> 14) == 1) {
		arg0->roadSpeedPercent = 0x28;
	} else {
		arg0->roadSpeedPercent = 0x1E;
	}

	if (absSteerDelta >= 0x3556) {
		steerStep = 0x5B0;
		arg0->roadSpeedPercent = 5;
	} else if (absSteerDelta < 0x11C8) {
		steerStep = 0x16C;
	} else if (absSteerDelta < 0x238F) {
		steerStep = 0x2D8;
		arg0->roadSpeedPercent = 0x14;
	} else {
		steerStep = 0x444;
		arg0->roadSpeedPercent = 0xA;
	}

	if (absSteerDelta < 0x222) {
		arg0->facing = tempS16;
	}

	if (func_800F9C50_108C00(tempS16, arg0->facing) > 0) {
		arg0->facing += steerStep;
	}

	if (func_800F9C50_108C00(tempS16, arg0->facing) < 0) {
		arg0->facing -= steerStep;
	}

	steerDelta = (type->maxSpeed * arg0->roadSpeedPercent) / 100;
	if (arg0->flags & VEHICLE_FLAG_ON_BUILDING) {
		steerDelta = (f64)steerDelta * 0.5;
	}

	if (steerDelta < arg0->speed) {
		AddVehicleForwardSpeed(arg0, -1.0f);
	}

	if (arg0->speed < steerDelta) {
		AddVehicleForwardSpeed(arg0, 2.0f);
		if (arg0->roadSpeedPercent >= 0x3D) {
			AddVehicleForwardSpeed(arg0, 1.0f);
		}
	}
}

void func_80107184_116134(VehicleInstance *arg0, s32 arg1, s32 arg2, f32 arg3)
{
	s32 headingDelta;
	f32 slope;
	f32 aspectRatio;
	f32 velocityX;
	f32 impulse;
	u32 wrappedAngle;
	s16 relativeAngle;
	s16 trigValue;
	s32 pad;
	relativeAngle = Atan2s((f32) arg1, (f32) arg2) - arg0->facing;
	wrappedAngle = (u16)relativeAngle;
	trigValue = sins(wrappedAngle);
	slope = (((f32) trigValue * (1.0 / 32768.0)) / ((f32) coss(wrappedAngle) * (1.0 / 32768.0)));
	aspectRatio = ((f32) vehicleTypes[arg0->typeIndex].length) / ((f32) vehicleTypes[arg0->typeIndex].width);
	trigValue = coss(arg0->direction);
	velocityX = (((((f32) coss(arg0->elevation) * (1.0 / 32768.0)) * ((f32) trigValue * (1.0 / 32768.0))) * arg0->speed) + arg0->incrementX);
	trigValue = sins(arg0->direction);
	headingDelta = func_800F9C50_108C00(
	  Atan2s(
		  velocityX,
		  (((((f32) coss(arg0->elevation) * (1.0 / 32768.0)) * ((((f32) trigValue)) * (1.0 / 32768.0))) * arg0->speed) + arg0->incrementZ)), arg0->facing);
	if (slope < 0.0f)
	{
	aspectRatio = -aspectRatio;
	}
	impulse = aspectRatio < slope ? (f32)(headingDelta * (arg3 * 0.5)) : -(f32)(headingDelta * (arg3 * 0.5));
	arg0->yawVelocity = ((f32) arg0->yawVelocity) + impulse;
}

s32 func_801073FC_1163AC(VehicleInstance *arg0, VehicleInstance *arg1, s32 arg2, s32 arg3) {
	VehicleType *sp6C;
	VehicleType *sp68;
	u16 sp66;
	u16 sp64;
	f32 sp60;
	f32 sp5C;
	s32 pad;
	f32 sp54;
	f32 sp50;
	f32 sp4C;
	s16 sp4A;
	f32 sp44;
	f32 sp40;

	sp6C = &vehicleTypes[arg0->typeIndex];
	sp68 = &vehicleTypes[arg1->typeIndex];

	switch (currentLevel) {
	case LEVEL_GREECE:
		if (arg0->typeIndex == VEHICLE_GREECE_TRAINING_TARGET) {
			func_800FDD8C_10CD3C(arg0);
			return 0;
		}
		if (arg1->typeIndex == VEHICLE_GREECE_TRAINING_TARGET) {
			func_800FDD8C_10CD3C(arg1);
			return 0;
		}
		break;
	case LEVEL_SIBERIA:
		if ((arg0->typeIndex == VEHICLE_SIBERIA_LOCOMOV) && (arg1->typeIndex != VEHICLE_SIBERIA_FREIGHT) && (D_80159300 == 0)) {
			func_80122524_1314D4(arg1, (s16)(arg0->speed * 5), arg0->positionX, arg0->positionZ);
		}
		break;
	}

	sp66 = func_800FB160_10A110(arg0);
	sp64 = func_800FB160_10A110(arg1);
	sp60 = GetVehicleGroundSpeed(arg0);
	sp5C = GetVehicleGroundSpeed(arg1);
	sp54 = (f32)((((f32)coss((u32)sp66) * (1.0 / 32768.0)) * sp60) - (((f32)coss((u32)sp64) * (1.0 / 32768.0)) * sp5C));
	sp50 = (f32)((((f32)sins((u32)sp66) * (1.0 / 32768.0)) * sp60) - (((f32)sins((u32)sp64) * (1.0 / 32768.0)) * sp5C));
	sp4C = sqrtf((sp54 * sp54) + (sp50 * sp50));
	if (sp50) {}
	sp40 = (f32)sp6C->mass / (f32)(sp6C->mass + sp68->mass);
	if ((sp6C->collisionType == 1) || (sp68->collisionType == 1)) {
		sp4A = Atan2s((f32)(arg1->positionX - arg0->positionX), (f32)(arg1->positionZ - arg0->positionZ));
		func_80102DDC_111D8C(arg0, sp4A, 0, -((f64)((1.0f - sp40) * sp4C) * 1.5));
		func_80102DDC_111D8C(arg1, sp4A, 0, ((f64)(sp4C * sp40) * 1.5));
	} else {
		sp4A = Atan2s(sp54, sp50);
		sp44 = (f32)((f64)sp4C * 0.001);
		func_80102DDC_111D8C(arg0, sp4A, 0, -((f64)((1.0f - sp40) * sp4C) * 1.5));
		func_80102DDC_111D8C(arg1, sp4A, 0, ((f64)(sp4C * sp40) * 1.5));
		func_80107184_116134(arg0, arg2, arg3, (1.0f - sp40) * sp44 * 2);
		func_80107184_116134(arg1, (arg0->positionX + arg2) - arg1->positionX, (arg0->positionZ + arg3) - arg1->positionZ, (f32)((f64)sp4C * 0.001) * sp40 * 2);
	}
	return 1;
}

void func_80107890_116840(VehicleInstance *arg0) {
	VehicleType *typePtr;
	VehicleFlightSpec *tableEntry;
	s16 retVal;

	typePtr = &vehicleTypes[arg0->typeIndex];
	tableEntry = &D_80140768_14F718[typePtr->flightSpecIndex];

	if (typePtr->typeFlags & 0x20000000) {
		retVal = GetSurfaceSlopeAngle(arg0, arg0->facing, typePtr->length);
		if (tableEntry->maxLandingPitch < arg0->pitch - retVal) {
			func_80123E90_132E40(arg0, (s16)((arg0->pitch - retVal - tableEntry->maxLandingPitch) >> 2));
		}
		// If SCUD missile?
		if (currentLevel == LEVEL_SIBERIA && arg0->typeIndex == VEHICLE_SIBERIA_SCUD_MISSILE) {
			func_800FDB58_10CB08(arg0);
		}
	}
}

void func_80107970_116920(VehicleInstance *arg0, s32 arg1) {
	s16 sp66;
	s16 sp64;
	s16 sp62;
	s16 sp60;
	s16 sp5E;
	s32 pad0;
	s32 pad1;
	f32 sp50;
	f32 sp4C;
	u16 sp4A;
	u16 sp48;

	sp5E = vehicleTypes[arg0->typeIndex].collisionRadius;

	if (waterLevel < arg1) {
		if (((s32)(vehicleTypes[arg0->typeIndex].typeFlags << 2) < 0) && (arg0->speed >= 0x15)) {
			func_801371B8_146168(arg0, 0xD2, arg0->positionX, arg0->positionY, arg0->positionZ, -1.0f);
			SetVehicleForwardSpeed(arg0, (f32)((f64)arg0->forwardSpeed * 0.7));
		}
	}

	if ((arg0->positionY < waterLevel) && (arg0->positionY >= arg1)) {
		func_800FB238_10A1E8(arg0, arg0->positionX, arg0->positionZ, 0x64);
		arg0->targetSurfaceClearance = arg0->positionY - arg1;
		arg0->incrementY = arg0->incrementY / 2;

		if (vehicleTypes[arg0->typeIndex].typeFlags & 0x100) {
			arg0->flags |= VEHICLE_FLAG_AIRBORNE;
		}
		return;
	}

	if (arg1 >= arg0->positionY) {
		arg0->positionY = arg1;
		arg0->targetSurfaceClearance = 0;
		arg0->flags &= ~VEHICLE_FLAG_AIRBORNE;
		arg0->incrementY = 0.0f;
		if (arg0->typeIndex == VEHICLE_ADAM) {
			playerStateFlags |= PLAYER_STATE_FLAG_JUST_LANDED;
		}
	}

	arg0->elevation = 0;
	arg0->incrementY = 0.0f;
	if ((arg0->typeIndex == VEHICLE_ADAM) || ((s32)(vehicleTypes[arg0->typeIndex].typeFlags << 2) < 0)) {
		func_8011DE60_12CE10(1);
	}

	sp66 = GetSurfaceSlopeAngle(arg0, arg0->facing, vehicleTypes[arg0->typeIndex].length);
	sp64 = GetSurfaceSlopeAngle(arg0, arg0->facing + 0x4000, vehicleTypes[arg0->typeIndex].width);

	if ((arg0->typeIndex == VEHICLE_ADAM) || ((s32)(vehicleTypes[arg0->typeIndex].typeFlags << 2) < 0)) {
		func_8011DE60_12CE10(0);
	}

	{
		s32 temp;
		s32 maxAbs;
		sp62 = func_800F9C50_108C00(sp66, arg0->pitch);
		temp = func_800F9C50_108C00(sp64, arg0->roll);

		if (-sp62 < sp62) {
			maxAbs = sp62;
		} else {
			maxAbs = -sp62;
		}
		sp62 = maxAbs - 0x1555;

		if (-temp < temp) {
			maxAbs = temp;
		} else {
			maxAbs = -temp;
		}
		sp60 = maxAbs - 0x1555;

		if (sp62 < 0) {
			sp62 = 0;
		}
		if (sp60 < 0) {
			sp60 = 0;
		}

	}
	if (arg0 == D_80052B34) {
		if (D_80052B34->typeIndex != VEHICLE_ADAM) {
			func_80123E90_132E40(arg0, (s16)(sp62 / 240));
			func_80123E90_132E40(arg0, (s16)(sp60 / 240));

			sp48 = func_800038E0_44E0();
			sp4A = func_800038E0_44E0();
			sp4C = GetVehicleVelocityX(arg0);
			sp50 = GetVehicleVelocityZ(arg0);

			CreateDirectionalSparksEffect((s16)(((sp48 % sp5E) + arg0->positionX) - (sp5E >> 1)), arg1, (s16)(((sp4A % sp5E) + arg0->positionZ) - (sp5E >> 1)), sp4C,
				0x4B, sp50, 0x5A, 0x64, sqrtf((f32)(sp62 + sp60)) / 3, 3, 0xB4, 0xA0, 0x3C);
		}

		D_80159320 &= ~0x800;
	}
}

void func_80107EBC_116E6C(VehicleInstance *arg0) {
	f32 varX;
	f32 varY;
	VehicleType *type;
	s32 offset;
	s16 trig;

	type = &vehicleTypes[arg0->typeIndex];
	offset = (s8)type->pivotPoint * 4;
	trig = coss((u16)arg0->direction);
	varX = (f32)((((f64)(f32)coss((u16)arg0->elevation) * (1.0 / 32768.0)) * ((f64)(f32)trig * (1.0 / 32768.0)) * (f64)arg0->forwardSpeed) + (f64)arg0->realXPosition + (f64)arg0->incrementX);

	trig = sins((u16)arg0->direction);
	varY = (f32)((((f64)(f32)coss((u16)arg0->elevation) * (1.0 / 32768.0)) * ((f64)(f32)trig * (1.0 / 32768.0)) * (f64)arg0->forwardSpeed) + (f64)arg0->realZPosition + (f64)arg0->incrementZ);

	if (arg0->flags & VEHICLE_FLAG_AIRBORNE) {
		MoveVehicleY(arg0, (f32)((((f64)(f32)sins((u16)arg0->elevation) * (1.0 / 32768.0)) * (f64)arg0->forwardSpeed) + (f64)arg0->incrementY));
	}

	if (offset != 0) {
		varX = (f32)((f64)varX - (((f64)(f32)coss((u16)(arg0->facing + arg0->yawVelocity)) * (1.0 / 32768.0)) * (f64)offset));
		varY = (f32)((f64)varY - (((f64)(f32)sins((u16)(arg0->facing + arg0->yawVelocity)) * (1.0 / 32768.0)) * (f64)offset));

		varX += ((f32)coss((u16)arg0->facing) * (1.0 / 32768.0)) * (f64)offset;
		varY += ((f32)sins((u16)arg0->facing) * (1.0 / 32768.0)) * (f64)offset;
	}

	SetVehiclePositionX(arg0, varX);
	SetVehiclePositionZ(arg0, varY);
}

s16 func_80108138_1170E8(s16 arg0, s16 arg1, s16 arg2) {
	s16 sp1E;
	s16 temp_v0;
	s32 var_a0;

	temp_v0 = func_8011E6FC_12D6AC(arg0, arg2, &sp1E);
	var_a0 = sp1E >= (arg1 - 0xA);
	if (var_a0) {
		var_a0 = (temp_v0 + 1) != 0;
	}
	return var_a0;
}

s16 func_801081AC_11715C(s16 arg0, s16 arg1) {
	s16 sp1E;
	return (s16) ((func_8011E6FC_12D6AC(arg0, arg1, &sp1E) + 1) != 0);
}

void func_801081F0_1171A0(VehicleInstance *arg0, VehicleType *arg1) {
	f32 damping;
	VehicleFlightSpec *tableEntry;
	u8 pad0[8];
	s16 counter;
	s16 sp44;
	u8 pad1[12];
	s16 temp;
	u8 pad2[8];
	s16 speedDelta;
	s32 tableIndex;
	s32 pad3;
	VehicleInstance *player;
	s32 turn;
	s32 temp_v0;
	f64 velocityDamping;

	damping = (f32) ((f64) arg1->damping * (1.0 * (1.0 / 256.0)));
	tableEntry = &D_80140768_14F718[arg1->flightSpecIndex];
	tableIndex = func_800FAE60_109E10(arg0);

	if (IsShieldActive(2, (u8) (sp44 = func_800FAE60_109E10(arg0))) != 0) {
		DeleteShieldEntry(2, (u8) sp44);
	}

	coss((u16) arg0->elevation);
	sins((u16) arg0->elevation);

	if (!(arg1->typeFlags & 0x20000)) {
		temp_v0 = D_80159268;
		if (temp_v0 != 0) {
			switch (temp_v0) {
				case 1:
					D_8015926C = 0xBB8;
					if ((arg0->elevation > 0) && ((s16) (arg0->elevation + 0x6A8) < 0)) {
						arg0->elevation = 0;
						arg0->facing += 0x8000;
						arg0->direction += 0x8000;
						arg0->roll += 0x8000;
						arg0->targetRoll = arg0->roll;
						D_80159268 = 2;
					} else {
						arg0->elevation = (s16) (arg0->elevation + 0x6A8);
						arg0->targetRoll = 0;
						arg0->targetPitch = -arg0->elevation;
						MoveVehicleY(arg0, -25.0f);
						D_801593EC = 0;
					}
					break;

				case 2:
					temp_v0 = D_801593EC;
					arg0->elevation = 0;
					arg0->targetPitch = 0;
					temp = func_800065A4_71A4(0x7FFF, 0, (u16) (temp_v0 << 12));
					arg0->roll = temp;
					arg0->targetRoll = temp;
					temp_v0 = Atan2s((f32) (D_80052B34->positionX - 0x3600), (f32) (D_80052B34->positionZ - 0x5000));
					player = D_80052B34;
					turn = player->facing - temp_v0;
					if (turn >= 0x1F5) {
						player->facing = player->facing - 0x1F4;
						player = D_80052B34_Read;
						turn = player->facing - temp_v0;
					}
					if (turn < -0x1F4) {
						player->facing = player->facing + 0x1F4;
					}

					counter = D_801593EC + 1;
					D_801593EC_Write = counter;
					if (counter >= 0x10) {
						D_80159268 = 4;
					}
					break;

				case 4:
					D_80159268 = 0;
					D_8015930E = 0;
					D_8015926C = 0x7D0;
					D_801593EC = 0;
					break;

			}
		} else {
			if (D_80159320 & 0x80000) {
				if ((arg0->pitch >= 0 ? arg0->pitch : -arg0->pitch) < 0x180) {
					D_80159230 = arg0->pitch;
				} else if (arg0->pitch > 0) {
					D_80159230 = -0x180;
				} else {
					D_80159230 = 0x180;
				}
			} else {
				D_80159230 = currentControllerStates[0].stick_y * (((currentLevel == LEVEL_SIBERIA) && (arg0->typeIndex == VEHICLE_SIBERIA_SCUD_MISSILE)) ? 0x10 : 6);
			}

			coss((u16) (-arg0->pitch - D_80159230));
			sins((u16) (-arg0->pitch - D_80159230));
			arg0->elevation = -arg0->pitch - D_80159230;
			arg0->targetPitch = -arg0->elevation;

			if (arg0->targetPitch <= -0x2001) {
				arg0->targetPitch = -0x2000;
			}
			if (arg0->targetPitch >= 0x4001) {
				arg0->targetPitch = 0x4000;
			}

			temp = tableEntry->minFlightSpeed - BH_ABS(arg0->speed);
			if (temp > 0) {
				arg0->targetPitch = (s16) (arg0->targetPitch + (temp * 0x32));
			}

			if (arg0->pitch > 0) {
				SetVehicleForwardSpeed(arg0, (f32) ((f64) (arg0->forwardSpeed + (f32) 1.0) * (1.0 + ((f64) arg0->pitch / 221920.0))));
			} else {
				SetVehicleForwardSpeed(arg0, (f32) ((f64) arg0->forwardSpeed * (1.0 + ((f64) arg0->pitch / 221920.0))));
			}
		}
	}

	temp_v0 = func_800F9C50_108C00(arg0->targetPitch, arg0->pitch);
	arg0->pitchVelocity += temp_v0 / arg1->tension;
	temp_v0 = func_800F9C50_108C00(arg0->targetRoll, arg0->roll);
	arg0->rollVelocity += temp_v0 / arg1->tension;
	arg0->pitch = arg0->pitch + arg0->pitchVelocity;
	arg0->roll = arg0->roll + arg0->rollVelocity;
	arg0->facing = arg0->facing + arg0->yawVelocity + arg0->bankYawVelocity;
	arg0->pitchVelocity = arg0->pitchVelocity * damping;
	arg0->rollVelocity = arg0->rollVelocity * damping;
	velocityDamping = 0.9;
	arg0->yawVelocity = arg0->yawVelocity * damping;
	arg0->bankYawVelocity = arg0->bankYawVelocity * damping;
	arg0->incrementX = (f32) ((f64) arg0->incrementX * velocityDamping);
	arg0->incrementY = (f32) ((f64) arg0->incrementY * velocityDamping);
	arg0->incrementZ = (f32) ((f64) arg0->incrementZ * velocityDamping);

	SetVehicleForwardSpeed(arg0, arg0->forwardSpeed * (f32) 1.0);
	temp_v0 = func_800F9C50_108C00(arg0->facing, arg0->direction);
	speedDelta = (s16) (s32) ((arg0->forwardSpeed - D_80158C58[tableIndex]) * (f32) arg1->tension * 30.0f);

	if (speedDelta >= 0x1556) {
		speedDelta = 0x1555;
	}
	if (speedDelta < -0x1555) {
		speedDelta = -0x1555;
	}

	temp = (s16) (temp_v0 / 5);
	arg0->direction = (s16) (arg0->direction + temp);

	if (!(arg1->typeFlags & 0x20000)) {
		arg0->targetPitch = (s16) (speedDelta * 4);
		arg0->targetRoll = (arg0->speed >= 0 ? -8 : 8) * temp;
	}
}

void func_8010895C_11790C(VehicleInstance *arg0)
{
	s32 sp24;
	s32 temp_a2;
	temp_a2 = waterLevel < arg0->positionY;
	if (vehicleTypes[arg0->typeIndex].typeFlags & 0x200000)
	{
		arg0->pitchVelocity = ((0.7 * (((func_800F9C50_108C00(-0x1333, arg0->pitch) / 20) + arg0->pitchVelocity))));
		arg0->incrementY = arg0->incrementY - 1.9500000000000001;
	}
	else
	{
		arg0->roll = (s16)(arg0->roll + arg0->rollVelocity);
		arg0->incrementY = (f32)(arg0->incrementY - 3.0f);
	}
	arg0->pitch = (s16)(arg0->pitch + arg0->pitchVelocity);
	arg0->facing = (s16)((arg0->facing + arg0->yawVelocity) + arg0->bankYawVelocity);
	arg0->bankYawVelocity = arg0->bankYawVelocity >> 1;
	if (arg0->yawVelocity >= 0x7D1)
	{
		arg0->yawVelocity = 0x7D0;
	}
	if (arg0->yawVelocity < (-0x7D0))
	{
		arg0->yawVelocity = -0x7D0;
	}
	if (arg0->rollVelocity >= 0x7D1)
	{
		arg0->rollVelocity = 0x7D0;
	}
	if (arg0->rollVelocity < (-0x7D0))
	{
		arg0->rollVelocity = -0x7D0;
	}
	if (arg0->pitchVelocity >= 0x7D1)
	{
		arg0->pitchVelocity = 0x7D0;
	}
	if (arg0->pitchVelocity < (-0x7D0))
	{
		arg0->pitchVelocity = -0x7D0;
	}
	if ((arg0->positionY < waterLevel) && temp_a2)
	{
		func_800FB238_10A1E8(arg0, arg0->positionX, arg0->positionZ, (s16)(vehicleTypes[arg0->typeIndex].collisionRadius + arg0->speed));
	}
}

// destroyed vehicle handler for airborne Hangman B, MK3 Halo, Hugh's 500, Huey, and Gyrocopter - spiraling/rotating crash
void func_80108B48_117AF8(VehicleInstance *arg0) {
	s16 temp_a1;
	s16 temp;
	s32 yawStep;
	s32 temp_v0;

	if (arg0->pitch > 0) {
		temp_v0 = -0x32;
	} else {
		temp_v0 = 0x32;
	}
	arg0->pitchVelocity = arg0->pitchVelocity + temp_v0;
	temp_a1 = arg0->roll;
	arg0->pitchVelocity = arg0->pitchVelocity - (arg0->pitchVelocity >> 4);
	if (temp_a1 > 0) {
		temp_v0 = -0x32;
	} else {
		temp_v0 = 0x32;
	}
	arg0->rollVelocity = arg0->rollVelocity + temp_v0;
	arg0->rollVelocity = arg0->rollVelocity - (arg0->rollVelocity >> 4);
	arg0->roll = temp_a1 + arg0->rollVelocity;
	arg0->pitch = arg0->pitch + arg0->pitchVelocity;
	arg0->yawVelocity += 0x28;
	temp = arg0->yawVelocity;
	yawStep = arg0->bankYawVelocity;
	arg0->facing = arg0->facing + temp + yawStep;
	arg0->bankYawVelocity = yawStep >> 1;
	if (D_80052A8C & 1) {
		arg0->incrementY = arg0->incrementY - 1.0f;
		temp = arg0->yawVelocity;
	}
	if (temp >= 0x7D1) {
		arg0->yawVelocity = 0x7D0;
		temp = arg0->yawVelocity;
	}
	if (temp < -0x7D0) {
		arg0->yawVelocity = -0x7D0;
	}
	if (arg0->rollVelocity >= 0x7D1) {
		arg0->rollVelocity = 0x7D0;
	}
	if (arg0->rollVelocity < -0x7D0) {
		arg0->rollVelocity = -0x7D0;
	}
	if (arg0->pitchVelocity >= 0x7D1) {
		arg0->pitchVelocity = 0x7D0;
	}
	if (arg0->pitchVelocity < -0x7D0) {
		arg0->pitchVelocity = -0x7D0;
	}
}

// airborne destroyed vehicle physics handler for most vehicles; separate spiraling crash for helicopter types is in func_80108B48_117AF8
void func_80108CA8_117C58(VehicleInstance *arg0) {
	arg0->roll = arg0->roll + arg0->rollVelocity;
	arg0->pitch = arg0->pitch + arg0->pitchVelocity;
	arg0->facing = arg0->facing + arg0->yawVelocity + arg0->bankYawVelocity;
	arg0->bankYawVelocity = arg0->bankYawVelocity >> 1;
	arg0->incrementY = arg0->incrementY - 1.0f;
	if (arg0->yawVelocity >= 0x7D1) {
		arg0->yawVelocity = 0x7D0;
	}
	if (arg0->yawVelocity < -0x7D0) {
		arg0->yawVelocity = -0x7D0;
	}
	if (arg0->rollVelocity >= 0x7D1) {
		arg0->rollVelocity = 0x7D0;
	}
	if (arg0->rollVelocity < -0x7D0) {
		arg0->rollVelocity = -0x7D0;
	}
	if (arg0->pitchVelocity >= 0x7D1) {
		arg0->pitchVelocity = 0x7D0;
	}
	if (arg0->pitchVelocity < -0x7D0) {
		arg0->pitchVelocity = -0x7D0;
	}
}

void func_80108D80_117D30(VehicleInstance *arg0, VehicleType *arg1) {
	s32 terrainHeight;
	f32 angularDamping;
	f32 speed;
	s16 angularStep;
	s16 headingCorrection;
	f32 drag;
	VehicleFlightSpec *flightSpec;
	s32 vehicleIndex;
	s16 flightSpecIndex;
	s16 sinHeading;
	s16 cosHeading;

	angularDamping = (f32)((f64)arg1->damping * 0.00390625);
	drag = (f32)((f64)arg1->waterDrag / 255.0);
	vehicleIndex = func_800FAE60_109E10(arg0);

	if (arg0 == D_80052B34) {
		D_80159320 &= ~0x800;
	}

	arg0->pitchVelocity += func_800F9C50_108C00(arg0->targetPitch, arg0->pitch) / arg1->tension;
	arg0->rollVelocity += func_800F9C50_108C00(arg0->targetRoll, arg0->roll) / arg1->tension;

	angularStep = arg0->pitchVelocity;
	arg0->pitch = (s16)(arg0->pitch + angularStep);
	arg0->roll = (s16)(arg0->roll + arg0->rollVelocity);
	arg0->facing = (s16)(arg0->facing + arg0->yawVelocity + arg0->bankYawVelocity);

	arg0->pitchVelocity = (s16)(s32)((f32)angularStep * angularDamping);
	arg0->rollVelocity = (s16)(s32)((f32)arg0->rollVelocity * angularDamping);
	arg0->yawVelocity = (s16)(s32)((f32)arg0->yawVelocity * angularDamping);
	arg0->bankYawVelocity = (s16)(s32)((f32)arg0->bankYawVelocity * angularDamping);

	arg0->incrementX = arg0->incrementX * drag;
	arg0->incrementY = arg0->incrementY * drag;
	arg0->incrementZ = arg0->incrementZ * drag;

	if (arg0->typeIndex != VEHICLE_ADAM) {
		headingCorrection = (s16)(func_800F9C50_108C00(arg0->facing, arg0->direction) / 5);
		arg0->direction = (s16)(arg0->direction + headingCorrection);
		angularStep = (s16)(s32)((((speed = arg0->forwardSpeed) - D_80158C58[vehicleIndex]) * (f32)arg1->tension) * 30.0f);
		if (angularStep >= 0x1556) {
			angularStep = 0x1555;
		}
		arg0->targetPitch = angularStep * 0;
		arg0->targetRoll = 0.0f < speed ? -headingCorrection * 3 : 0;
	}

	SetVehicleForwardSpeed(arg0, arg0->forwardSpeed * drag);
	cosHeading = coss((u16)arg0->direction);
	sinHeading = sins((u16)arg0->direction);
	MoveVehicleY(arg0, (f32)((func_800F9EC4_108E74(
		(s16)(s32)((((f64)(f32)cosHeading * (1.0 / 32768.0)) * (f64)arg0->speed) + (f64)arg0->positionX),
		(s16)(s32)((((f64)(f32)sinHeading * (1.0 / 32768.0)) * (f64)arg0->speed) + (f64)arg0->positionZ)) + arg0->targetSurfaceClearance - arg0->positionY) / 5));

	if ((waterLevel < arg0->positionY) || ((arg0->positionY < waterLevel) && !(arg1->typeFlags & 0x100))) {
		SetVehiclePositionY(arg0, (f32)waterLevel);
		arg0->elevation = 0;
		arg0->incrementY = 0.0f;
	}

	if (arg0->targetSurfaceClearance < 0x14) {
		arg0->targetSurfaceClearance = 0x14;
	}

	terrainHeight = func_800F9EC4_108E74(arg0->positionX, arg0->positionZ);

	if ((arg0->typeIndex == VEHICLE_ADAM) && (arg0->positionY < waterLevel)) {
		arg0->targetSurfaceClearance = (s16)(arg0->targetSurfaceClearance + 4);
	}

	if ((arg0->typeIndex == VEHICLE_ADAM) && ((waterLevel - 0x24) < terrainHeight) &&
		(GetTerrainCellSteepness((s16)(s32)arg0->realXPosition, (s16)(s32)arg0->realZPosition) < 0xA)) {
		arg0->flags &= ~VEHICLE_FLAG_AIRBORNE;
		arg0->targetSurfaceClearance = 1;
	} else {
		arg0->flags = (u16)(arg0->flags | VEHICLE_FLAG_AIRBORNE);
	}

	if (arg0 == D_80052B34) {
		flightSpec = D_80140768_14F718;
		flightSpecIndex = arg1->flightSpecIndex;
		if (flightSpecIndex != 0) {
			flightSpec = &flightSpec[flightSpecIndex];
			if ((f32)flightSpec->takeoffSpeed <= GetVehicleGroundSpeed(arg0)) {
				arg0->flags = (u16)(arg0->flags | VEHICLE_FLAG_AIRBORNE);
				arg0->targetSurfaceClearance = (s16)(arg0->targetSurfaceClearance + 1);
				MoveVehicleY(arg0, 1.0f);
				if (arg1->engineAudioProfile == 5) {
					func_801371B8_146168(arg0, 4, arg0->positionX, arg0->positionY, arg0->positionZ, -1.0f);
				}
			}
		}
	}
}

void func_80109370_118320(VehicleInstance *arg0, VehicleType *arg1) {
	s32 temp_v1;
	s32 temp_v0;
	f32 temp_f0;

	temp_v0 = arg1->typeFlags;
	if ((s32)(temp_v0 << 14) < 0) {
		if (waterLevel < (s32)arg0->positionY + (arg1->height >> 1)) {
			func_801081F0_1171A0(arg0, arg1);
			return;
		}
		func_80123E90_132E40(arg0, 0x7FFF);
		temp_v0 = arg1->typeFlags;
	}
	if ((s32)(temp_v0 << 2) < 0) {
		func_801081F0_1171A0(arg0, arg1);
		return;
	}

	MoveVehicleY(arg0, arg0->incrementY);
	temp_f0 = 2.0f;
	if (arg0->pitch > 0) {
		temp_v1 = -0x3E8;
	} else {
		temp_v1 = 0x3E8;
	}
	arg0->pitchVelocity = arg0->pitchVelocity + temp_v1;
	if (arg0->roll > 0) {
		temp_v1 = -0x3E8;
	} else {
		temp_v1 = 0x3E8;
	}
	arg0->rollVelocity = arg0->rollVelocity + temp_v1;
	arg0->incrementX = arg0->incrementX / temp_f0;
	arg0->roll = arg0->roll + arg0->rollVelocity;
	arg0->incrementY = arg0->incrementY - 5.0f;
	arg0->incrementZ = arg0->incrementZ / temp_f0;
	temp_v0 = arg0->bankYawVelocity;
	arg0->pitch = arg0->pitch + arg0->pitchVelocity;
	arg0->facing = arg0->facing + arg0->yawVelocity + temp_v0;
	arg0->bankYawVelocity = temp_v0 >> 1;
	SetVehicleForwardSpeed(arg0, (f32)(arg0->speed >> 1));
	if (arg0->incrementY < -20.0f) {
		arg0->incrementY = -20.0f;
	}
	if (!(arg1->typeFlags & 0x100)) {
		arg0->incrementY += 6.0f;
		if (arg0->incrementY > 20.0f) arg0->incrementY = 20.0f;
		if (waterLevel < arg0->realYPosition + arg0->incrementY) {
			arg0->flags &= ~VEHICLE_FLAG_AIRBORNE;
			SetVehiclePositionY(arg0, (f32)waterLevel);
			arg0->incrementY = 0.0f;
		}
	}
}

void func_801095BC_11856C(VehicleInstance *vehicle) {
	f64 scaledPitch;
	s32 maxTilt;
	VehicleType *type;
	f32 force;
	s32 tiltAngle;
	f32 steeringForce;
	f32 maxCorrection;
	f32 signedForce;
	s16 sine;
	s32 value;

	type = &vehicleTypes[vehicle->typeIndex];
	tiltAngle = type->hillClimb << 8;
	maxCorrection = (f32)(type->maxSteer * 240);
	if ((vehicle->typeIndex != VEHICLE_ADAM) || !(vehicle->flags & VEHICLE_FLAG_ON_BUILDING)) {
		if (!(vehicle->flags & VEHICLE_FLAG_HALF_ON_BUILDING)) {
			maxTilt = -vehicle->targetPitch < vehicle->targetPitch ? vehicle->targetPitch : -vehicle->targetPitch;
			if (maxTilt >= 0x961) {
				sine = sins((u16)vehicle->targetPitch);
				force = (f32)((((f64)(f32)coss((u16)tiltAngle) * (1.0 / 32768.0)) * (2.5 * ((f64)(f32)sine * (1.0 / 32768.0)))) *
						  (f64)D_8015922C->unk4);
				func_80102DDC_111D8C(vehicle, vehicle->facing, 0, force);
			}

			maxTilt = -vehicle->targetRoll < vehicle->targetRoll ? vehicle->targetRoll : -vehicle->targetRoll;
			if (maxTilt >= 0x961) {
				value = (u16)tiltAngle;
				sine = sins((u16)vehicle->targetRoll);
				force = (f32)((((f64)(f32)coss((u16)value) * (1.0 / 32768.0)) * (2.5 * ((f64)(f32)sine * (1.0 / 32768.0)))) *
						  (f64)D_8015922C->unk4);
				func_80102DDC_111D8C(vehicle, (s16)(vehicle->facing - 0x4000), 0, force);
			}

			steeringForce = (f32)((f64)vehicle->forwardSpeed / 10000.0);
			if (0.05 < (f64)steeringForce) {
				steeringForce = 0.05f;
			}
			if ((f64)steeringForce < -0.05) {
				steeringForce = -0.05f;
			}

			if (vehicle->targetRoll > 0) {
				signedForce = steeringForce;
			} else {
				signedForce = -steeringForce;
			}

			scaledPitch = (f64)vehicle->targetRoll * 0.0625;
			value = (s32)((f64)signedForce * (scaledPitch * scaledPitch));
			signedForce = -maxCorrection;
			if (maxCorrection < value) {
				value = (s32)maxCorrection;
			}
			if (value < signedForce) {
				value = (s32)signedForce;
			}

			if (vehicle->speed >= 0) {
				vehicle->bankYawVelocity = -value;
			} else {
				vehicle->bankYawVelocity = value;
			}
		}
	}
}

void func_801098E8_118898(VehicleInstance *vehicle) {
	D_8015922C = &D_8003E290_3EE90[GetTerrainSurfaceType(vehicle->positionX, vehicle->positionZ)];
	if ((vehicle->flags & VEHICLE_FLAG_ON_BUILDING) && (currentLevel != LEVEL_COMET)) {
		D_8015922C = &D_8003E3A0_3EFA0;
	}
}

// used to return the vehicleinstances address of the java cable car (vehicletype 5 - only one single instance exists)
VehicleInstance *func_80109960_118910(void)
{
  s32 i;
  for (i = 0x80; i--;)
  {
	if (vehicleInstances[i].typeIndex == VEHICLE_JAVA_CABLE_CAR)
	{
	  return &vehicleInstances[i];
	}
  }
}

void func_8010999C_11894C(VehicleInstance *vehicle)
{
	s32 xIndex;
	s16 xAdjust;
	s32 zIndex;
	s16 hitHeight;
	s16 ceilingHeight;
	s16 floorHeight;
	s16 zAdjust;
	s32 xOffset;
	s32 zOffset;

	xAdjust = 0;
	zAdjust = 0;
	if (vehicle->flags & VEHICLE_FLAG_AIRBORNE)
	{
		if (!(vehicleTypes[vehicle->typeIndex].typeFlags & 0x20000))
		{
			if (!(D_80159320 & 0x1800000))
			{
				for (xIndex = -1, xOffset = -0x1E; xIndex != 2; xIndex++, xOffset += 0x1E)
				{
					for (zIndex = -1, zOffset = -0x1E; zIndex != 2; zIndex++, zOffset += 0x1E)
					{
						if (((GetSurfaceHeightsAt(vehicle->positionX + xOffset, vehicle->positionZ + zOffset, &hitHeight, &ceilingHeight, &floorHeight) != (-1)) && (vehicle->positionY < floorHeight)) && (ceilingHeight < vehicle->positionY))
						{
							xAdjust = (s16)(xAdjust + xIndex);
							zAdjust = (s16)(zAdjust + zIndex);
						}
					}
				}

				vehicle->incrementX -= xAdjust;
				vehicle->incrementZ -= zAdjust;
			}
		}
	}
}

void func_80109B74_118B24(VehicleInstance *arg0) {
	if ((gameplayMode != GAMEPLAY_MODE_UNKB) && (D_8015922C->unk8 == 0x1F5) && !(arg0->flags & VEHICLE_FLAG_AIRBORNE)) {
		if (!(D_80052A8C & 3) && (arg0->typeIndex == VEHICLE_ADAM)) {
			StartFireEffect(arg0->positionX, arg0->positionY, arg0->positionZ, 0x10, 2, 0xFF, 0xEE, 0);
		}
		if ((currentLevel == LEVEL_JAVA) && ((arg0->typeIndex == VEHICLE_JAVA_LIFEBOAT) || (arg0->typeIndex == VEHICLE_JAVA_AIRBOAT))) {
			func_80123E90_132E40(arg0, 4);
			return;
		}
		if (currentLevel == LEVEL_COMET) {
			func_80123E90_132E40(arg0, 0x18);
			return;
		}
		func_80123E90_132E40(arg0, 8);
	}
}

void func_80109C84_118C34(VehicleInstance *vehicle, VehicleType *type) {
	s16 angleValue;
	u8 flightSpecIndex;
	s16 bridgeHeight;
	f32 speedFactor;
	f32 traction;
	f32 motionValue;
	VehicleFlightSpec *flightSpec;
	f32 velocityX;
	f32 velocityZ;
	f32 speedMagnitude;
	f32 floatScratch;
	s16 pitchCorrection;
	s16 travelSign;
	s16 rollCorrection;
	s32 firstX;
	s32 firstZ;
	s32 secondX;
	s32 integerScratch;
	s32 vehicleIndex;
	s16 referenceAngle;
	s16 angleScratch;
	f64 factor;

	motionValue = (f32) ((f64) type->damping * 0.00390625);
	vehicleIndex = func_800FAE60_109E10(vehicle);
	func_801098E8_118898(vehicle);
	func_80109B74_118B24(vehicle);

	if ((vehicle != D_80052B34) && !(vehicle->flags & VEHICLE_FLAG_PATH_GUIDED)) {
		SetVehicleForwardSpeed(vehicle, (f32) ((f64) vehicle->forwardSpeed * 0.9));
	}

	if (!(vehicle->flags & VEHICLE_FLAG_UNDER_BUILDING) && (vehicle->flags & VEHICLE_FLAG_HALF_ON_BUILDING) &&
		(func_80108138_1170E8(vehicle->positionX, vehicle->positionY, vehicle->positionZ) != 0)) {
		vehicle->flags &= (u16)~VEHICLE_FLAG_HALF_ON_BUILDING;
		vehicle->flags |= VEHICLE_FLAG_ON_BUILDING;
	}

	if ((vehicle->flags & VEHICLE_FLAG_ON_BUILDING) && (func_80108138_1170E8(vehicle->positionX, vehicle->positionY, vehicle->positionZ) == 0)) {
		vehicle->flags &= ~VEHICLE_FLAG_ON_BUILDING;
		if ((f64) bridgeHeight < ((f64) vehicle->positionY - ((f64) type->length * 0.33))) {
			vehicle->flags |= VEHICLE_FLAG_NEEDS_COLLISION | VEHICLE_FLAG_AIRBORNE;
			vehicle->flags &= ~VEHICLE_FLAG_HALF_ON_BUILDING;
			return;
		}

		vehicle->flags = (u16) (vehicle->flags | (VEHICLE_FLAG_NEEDS_COLLISION | VEHICLE_FLAG_HALF_ON_BUILDING));
		return;
	}

	angleValue = func_800F9C50_108C00(vehicle->targetPitch, vehicle->pitch);
	vehicle->pitchVelocity += angleValue / type->tension;
	angleValue = func_800F9C50_108C00(vehicle->targetRoll, vehicle->roll);
	vehicle->rollVelocity += angleValue / type->tension;
	vehicle->pitch = vehicle->pitch + vehicle->pitchVelocity;
	vehicle->roll = vehicle->roll + vehicle->rollVelocity;
	vehicle->facing = vehicle->facing + vehicle->yawVelocity + vehicle->bankYawVelocity;
	vehicle->pitchVelocity = vehicle->pitchVelocity * motionValue;
	vehicle->rollVelocity = vehicle->rollVelocity * motionValue;
	vehicle->yawVelocity = vehicle->yawVelocity * motionValue;
	func_801095BC_11856C(vehicle);

	if (type->typeFlags & 0x400000) {
		SetVehicleForwardSpeed(vehicle, 0.0f);
		if (waterLevel >= vehicle->positionY) {
			traction = (f32) ((f64)(u32)type->waterDrag / 255.0);
		} else if (!(type->typeFlags & 0x40000000)) {
			traction = D_8015922C->unk0;
		} else {
			traction = 0.98f;
		}
		vehicle->incrementX = (f32) (vehicle->incrementX * traction);
		vehicle->incrementZ = (f32) (vehicle->incrementZ * traction);
	} else if (vehicle->typeIndex == VEHICLE_ADAM) {
		factor = 0.78;
		vehicle->incrementX = (f32) ((f64) vehicle->incrementX * factor);
		vehicle->incrementZ = (f32) ((f64) vehicle->incrementZ * factor);
	} else if ((vehicle == D_80052B34) && (D_80159320 & 0x04000000)) {

		SetVehicleForwardSpeed(vehicle, 0.0f);
		floatScratch = GetVehicleGroundSpeed(vehicle);
		speedFactor = (f32) type->maxSpeed;
		vehicle->direction = vehicle->facing;

		if (floatScratch < speedFactor) {
			factor = (f64) (f32) sins((u32) (10000.0f + (floatScratch / speedFactor) * 6384.0f)) * (1.0 / 32768.0);
		} else {
			factor = 1.0;
		}

		speedFactor = (f32) (factor * 0.96);
		vehicle->incrementX = (f32) (vehicle->incrementX * speedFactor);
		vehicle->incrementZ = (f32) (vehicle->incrementZ * speedFactor);
	} else {

		velocityX = (f32) (((f64) (f32) coss(vehicle->direction + 0x4000) * (1.0 / 32768.0)) * (f64) vehicle->forwardSpeed);
		velocityZ = (f32) (((f64) (f32) sins(vehicle->direction + 0x4000) * (1.0 / 32768.0)) * (f64) vehicle->forwardSpeed);
		floatScratch = vehicle->forwardSpeed;
		if (floatScratch < 0.0f) {
			travelSign = -1;
		} else {
			travelSign = 1;
		}
		speedMagnitude = sqrtf((velocityX * velocityX) + (velocityZ * velocityZ));
		integerScratch = (s16) (Atan2s(velocityX, velocityZ) - vehicle->facing);
		velocityX = (f32) (((f64) (f32) coss(integerScratch) * (1.0 / 32768.0)) * (f64)speedMagnitude * 0.31);
		velocityZ = (f32) (((f64) (f32) sins(integerScratch) * (1.0 / 32768.0)) * (f64)speedMagnitude);
		traction = D_8015922C->unk0;
		floatScratch = (f32) (waterLevel - vehicle->positionY) / (f32) ((s16) type->height >> 1);

		if (!(type->typeFlags & 0x10000000) && (waterLevel >= vehicle->positionY)) {
			if (floatScratch > 0.0f) {
				traction *= 1.0f - (floatScratch / 4);
			} else {
				traction = 0.93f;
			}
		}

		if (waterLevel == vehicle->positionY) {
			traction = (f32) ((f64)(u32)type->waterDrag / 255.0);
		}

		if ((currentLevel == LEVEL_SIBERIA) && (vehicle->typeIndex == VEHICLE_SIBERIA_LOCOMOV)) {
			traction = 0.98f;
		}

		if (type->typeFlags & 0x20000) {
			traction = (f32) ((f64) traction - 0.2);
		}

		velocityX *= traction;
		velocityZ *= traction;
		referenceAngle = Atan2s(vehicle->incrementX, vehicle->incrementZ);
		angleScratch = sins(vehicle->facing - referenceAngle);
		factor = (-((f64) (f32) sins(vehicle->facing - referenceAngle) * (1.0 / 32768.0)) < ((f64) (f32) angleScratch * (1.0 / 32768.0))) ? (f64) (f32) sins(vehicle->facing - referenceAngle) * (1.0 / 32768.0) : -((f64) (f32) sins(vehicle->facing - referenceAngle) * (1.0 / 32768.0));

		vehicle->incrementX = (f32) ((f64) vehicle->incrementX * ((f64) traction - (0.1 * factor)));
		angleScratch = sins(vehicle->facing - referenceAngle);
		factor = (-((f64) (f32) sins(vehicle->facing - referenceAngle) * (1.0 / 32768.0)) < ((f64) (f32) angleScratch * (1.0 / 32768.0))) ? (f64) (f32) sins(vehicle->facing - referenceAngle) * (1.0 / 32768.0) : -((f64) (f32) sins(vehicle->facing - referenceAngle) * (1.0 / 32768.0));

		vehicle->incrementZ = (f32) ((f64) vehicle->incrementZ * ((f64) traction - (0.1 * factor)));
		floatScratch = sqrtf((velocityX * velocityX) + (velocityZ * velocityZ));
		SetVehicleForwardSpeed(vehicle, floatScratch);
		vehicle->direction = (s16) (Atan2s(velocityX, velocityZ) - 0x4000);
		if (travelSign == -1) {
			SetVehicleForwardSpeed(vehicle, vehicle->forwardSpeed * (f32) travelSign);
			vehicle->direction = (s16) (vehicle->direction + 0x8000);
		}
		vehicle->direction = (s16) (vehicle->direction + vehicle->facing);
	}

	if (type->typeFlags & 0x200000) {
		rollCorrection = vehicle->yawVelocity * -0x20;
		if (rollCorrection >= 0x3E81) {
			rollCorrection = 0x3E80;
		}
		if (rollCorrection < -0x3E80) {
			rollCorrection = -0x3E80;
		}
		if (vehicle->speed <= 0) {
			rollCorrection = 0;
		}
		D_801591EA += (s32) (rollCorrection - D_801591EA) / 7;
		vehicle->roll = D_801591EA;
	} else {

		motionValue = vehicle->forwardSpeed;
		if (motionValue >= 0.0f) {
			floatScratch = motionValue;
		} else {
			floatScratch = -motionValue;
		}

pitchCorrection = (s32) ((((f64) (sqrtf(floatScratch) * (f32) vehicle->yawVelocity) * ((f64) D_80159242 / 10.0)) - (f64) (f32) (angleValue = vehicle->targetRoll)) * 0.25);
		vehicle->targetRoll = (s16) (angleValue + pitchCorrection);

		if (((f64) GetVehicleGroundSpeed(vehicle) > 5.0) && (waterLevel != vehicle->positionY)) {
			if (!(vehicle->flags & 0x800) && !(vehicle->flags & 4)) {

				angleScratch = coss(vehicle->facing);
				firstX = (s32) ((((f64) (f32) sins(vehicle->facing) * (1.0 / 32768.0)) * (f64) ((s16) type->width >> 1)) +
					((f64) vehicle->positionX - (((f64) (f32) angleScratch * (1.0 / 32768.0)) * (f64) ((s16) type->length >> 1))));

				angleScratch = sins(vehicle->facing);
				firstZ = (s32) (((f64) vehicle->positionZ - (((f64) (f32) angleScratch * (1.0 / 32768.0)) * (f64) ((s16) type->length >> 1))) -
					(((f64) (f32) coss(vehicle->facing) * (1.0 / 32768.0)) * (f64) ((s16) type->width >> 1)));

				angleScratch = coss(vehicle->facing);
				secondX = (s32) (((f64) vehicle->positionX - (((f64) (f32) angleScratch * (1.0 / 32768.0)) * (f64) ((s16) type->length >> 1))) -
					(((f64) (f32) sins(vehicle->facing) * (1.0 / 32768.0)) * (f64) ((s16) type->width >> 1)));

				angleScratch = sins(vehicle->facing);
				integerScratch = (s32) ((((f64) (f32) coss(vehicle->facing) * (1.0 / 32768.0)) * (f64) ((s16) type->width >> 1)) +
					((f64) vehicle->positionZ - (((f64) (f32) angleScratch * (1.0 / 32768.0)) * (f64) ((s16) type->length >> 1))));

				if (pitchCorrection > 0) {
					func_800E75A0_F6550((s16)secondX, integerScratch, 0);
					func_800E75A0_F6550((s16)firstX, (s16)firstZ, (s16) (pitchCorrection >> 5));
				} else if (pitchCorrection < 0) {
					func_800E75A0_F6550((s16)firstX, (s16)firstZ, 0);
					func_800E75A0_F6550((s16)secondX, integerScratch, (s16) (-pitchCorrection >> 5));
				} else {
					func_800E75A0_F6550((s16)firstX, (s16)firstZ, 0);
					func_800E75A0_F6550((s16)secondX, integerScratch, 0);
				}
			}
		}
	}

	if (((type->typeFlags & 0x80000000) || (waterLevel != vehicle->positionY)) && !(type->typeFlags & 0x20000000)) {

		if ((vehicle != D_80052B34) || (vehicle->typeIndex != VEHICLE_ALPHA_I)) {

			referenceAngle = vehicle->targetPitch;
			vehicle->pitch += (D_80158C58[vehicleIndex] - vehicle->forwardSpeed) * (f32) (type->tension * 20);
			angleValue = vehicle->pitch - referenceAngle;
			if (angleValue >= 0xE39) {
				angleValue = 0xE38;
			}
			if (angleValue < -0xE38) {
				angleValue = -0xE38;
			}
			vehicle->pitch = (s16) (referenceAngle + angleValue);
		}

		if (vehicle->typeIndex != VEHICLE_ALPHA_I) {
			angleValue = vehicle->targetRoll;
			angleScratch = vehicle->roll - angleValue;

			if (angleScratch >= 0xE39) {
				vehicle->roll = (s16) (angleValue + 0xE38);
			}
			if (angleScratch < -0xE38) {
				vehicle->roll = (s16) (angleValue - 0xE38);
			}
		}
	}

	if (vehicle == D_80052B34) {
		flightSpec = D_80140768_14F718;
		flightSpecIndex = type->flightSpecIndex;
		if (flightSpecIndex != 0) {
			flightSpec = &flightSpec[flightSpecIndex];
			speedFactor = GetVehicleGroundSpeed(vehicle);
			if ((f32) flightSpec->takeoffSpeed <= speedFactor) {
				vehicle->flags = (u16) (vehicle->flags | VEHICLE_FLAG_AIRBORNE);
				vehicle->targetSurfaceClearance = (s16) ((vehicle->positionY - func_800F9D24_108CD4(vehicle->positionX, vehicle->positionZ)) + 2);
				if (type->engineAudioProfile == 5) {
					func_800156C8_162C8(0x10);
					func_801371B8_146168(vehicle, 4, vehicle->positionX, vehicle->positionY, vehicle->positionZ, -1.0f);
				}
			}
		}
	}
}

// Cable Car handling for java - only call is thru func_80113CEC_122C9C
void func_8010ADA4_119D54(VehicleInstance *arg0, VehicleType *arg1) {
	s16 temp_a2;
	s16 sp84;
	s16 sp82;
	f64 pad78;
	s16 sp76;
	s16 temp_v0;
	s16 sp72;
	s16 heightEnd;
	s16 heightStart;
	s32 pad68;
	s32 pad64;
	f32 sp60;
	f32 temp_f2;
	f32 temp_f12_2;
	f32 var_f14;
	f32 sp50;
	f32 sp4C;
	u32 temp_t8;

	temp_t8 = (s8)(arg0->positionX >> 8);
	sp84 = (s16)FindActiveBuildingAtTile(temp_t8, 0x4D);
	sp82 = (s16)FindActiveBuildingAtTile(temp_t8, 0x42);
	sp76 = buildingInstances[sp84].xCoord + 0xC;
	temp_a2 = buildingInstances[sp82].zCoord + 0x202;
	sp72 = buildingInstances[sp84].zCoord - 0x204;
	heightEnd = buildingInstances[sp82].yCoord + 0x84;
	heightStart = buildingInstances[sp84].yCoord + 0x84;
	sp60 = (f32)(sp72 - arg0->positionZ) / (f32)(sp72 - temp_a2);
	func_800FAE60_109E10(arg0);

	temp_v0 = FindActiveBuildingAtTile((s8) (D_80052B34->positionX >> 8), (s8) (D_80052B34->positionZ >> 8));
	sp50 = arg0->forwardSpeed;

	if ((((f64)sp60) != 0.0) && (((f64)sp60) != 1.0)) {
		D_8013FD70_14ED20 = 0x30;
		D_8013FD74_14ED24 = 0x8C;
	} else {
		D_8013FD70_14ED20 = 0x20;
		D_8013FD74_14ED24 = 0xAF;
	}

	if (D_80052B34->flags & VEHICLE_FLAG_ON_BUILDING) {
		if (temp_v0 == sp84) {
			D_80159248 = -1;
		}
		if (temp_v0 == sp82) {
			D_80159248 = 1;
		}
	}

	if (D_80159320 & 0x800000) {
		temp_f2 = D_80052B34->realZPosition;
		temp_f12_2 = arg0->realZPosition;
		var_f14 = temp_f2 - temp_f12_2;

		if ((temp_f12_2 <= temp_f2 ? var_f14 : -var_f14) > 15.0f) {
			if ((temp_f12_2 <= temp_f2 ? var_f14 : -var_f14) < 117.0f) {
				if (temp_f12_2 < temp_f2) {
					D_80159248 = -1;
				} else {
					D_80159248 = 1;
				}
			}
		} else {
			D_80159248 = 0;
		}
	}

	if ((func_8000726C_7E6C(0xBULL) != 0) ||
		(func_8000726C_7E6C(0xCULL) == 0)) {
		D_80159248 = 0;
	}

	switch (D_80159248) {
	case -1:
		if (((f64)sp60) != 0.0) {
			func_801371B8_146168(arg0, 0x32, arg0->positionX, arg0->positionY, arg0->positionZ, 0.3f);
			arg0->forwardSpeed = (f32) ((f64) arg0->forwardSpeed - ((f64)(u32)arg1->acceleration * 0.001));
		}
		break;
	case 1:
		if (((f64)sp60) != 1.0) {
			func_801371B8_146168(arg0, 0x32, arg0->positionX, arg0->positionY, arg0->positionZ, 0.3f);
			arg0->forwardSpeed = (f32) ((f64) arg0->forwardSpeed + ((f64)(u32)arg1->acceleration * 0.001));
		}
		break;
	}

	if ((f64) arg0->forwardSpeed < ((f64) -arg1->maxSpeed * 0.001)) {
		arg0->forwardSpeed = (f64) -arg1->maxSpeed * 0.001;
	}
	if (((f64) arg1->maxSpeed * 0.001) < (f64) arg0->forwardSpeed) {
		arg0->forwardSpeed = (f64) arg1->maxSpeed * 0.001;
	}

	sp60 += arg0->forwardSpeed;
	arg0->pitchVelocity = (s16) ((f64) arg0->pitchVelocity + ((f64) (arg0->forwardSpeed - sp50) * 10000.0));

	if (sp60 < 0.0) {
		func_80137130_1460E0(0, 0xD1, arg0->positionX, arg0->positionY, arg0->positionZ);
		sp60 = 0.0f;
		arg0->forwardSpeed = 0.0f;
	}
	if (sp60 > 1.0) {
		func_80137130_1460E0(0, 0xD1, arg0->positionX, arg0->positionY, arg0->positionZ);
		sp60 = 1.0f;
		arg0->forwardSpeed = 0.0f;
	}

	temp_t8 = (u32) ((sp60 * 16384.0f) + 40960.0f);
	sp4C = ((f64)(f32)sins(temp_t8) * (1.0 / 32768.0)) + 0.70710678;
	arg0->flags |= VEHICLE_FLAG_NEEDS_COLLISION | VEHICLE_FLAG_AIRBORNE;
	arg0->flags &= ~VEHICLE_FLAG_ON_BUILDING;

	SetVehiclePositionX(arg0, sp76);
	sp50 = (f32) (-((f64) (f32) coss(arg0->pitch) * (1.0 / 32768.0)) * 15.0);
	SetVehiclePositionY(arg0,
		(((f32) heightStart - (sp4C * -737.0f)) +
		(sp60 * (f32) (heightEnd - heightStart))) + sp50);
	SetVehiclePositionZ(arg0, (f32)sp72 - (sp60 * (f32)(sp72 - temp_a2)));

	D_80159246 = (s16) (((f64) (f32) coss(temp_t8) * (1.0 / 32768.0)) * -1400.0);
	arg0->pitchVelocity = 0;
	arg0->pitch = 0;
	arg0->rollVelocity = 0;
	arg0->roll = 0;
	arg0->facing = -0x4000;
	arg0->forwardSpeed *= ((f64)(u32)arg1->waterDrag / 255.0);

	if ((f64) ((arg0->forwardSpeed >= 0.0f) ? arg0->forwardSpeed : -arg0->forwardSpeed) < 0.0003) {
		arg0->forwardSpeed = 0.0f;
	}
	D_80159250 = 0;
}

// updater for greece vehicle type 0x11 - plane targets used during airplane training - holds them completely stationary
void func_8010B5C8_11A578(VehicleInstance *arg0, VehicleType *arg1) {
	SetVehicleForwardSpeed(arg0, 0.0f);
	arg0->incrementX = 0.0f;
	arg0->incrementY = 0.0f;
	arg0->incrementZ = 0.0f;
}

void func_8010B60C_11A5BC(VehicleInstance *arg0, VehicleType *arg1)
{
	f32 temp_f0;
	temp_f0 = arg1->damping * 0.00390625;
	arg0->pitchVelocity += (func_800F9C50_108C00(arg0->targetPitch, arg0->pitch) / arg1->tension);
	arg0->rollVelocity += (func_800F9C50_108C00(arg0->targetRoll, arg0->roll) / arg1->tension);

	arg0->pitch = arg0->pitch + arg0->pitchVelocity;
	arg0->roll = arg0->roll + arg0->rollVelocity;
	arg0->facing = arg0->facing + arg0->yawVelocity + arg0->bankYawVelocity;
	arg0->pitchVelocity = arg0->pitchVelocity * temp_f0;
	arg0->rollVelocity = arg0->rollVelocity * temp_f0;
	arg0->yawVelocity = arg0->yawVelocity * temp_f0;
	arg0->bankYawVelocity = arg0->bankYawVelocity * temp_f0;
	SetVehicleForwardSpeed(arg0, arg0->forwardSpeed / 4);
	arg0->incrementX = arg0->incrementX / 4;
	arg0->incrementY = arg0->incrementY / 4;
	arg0->incrementZ = arg0->incrementZ / 4;
	func_801098E8_118898(arg0);
	func_801095BC_11856C(arg0);
}

s32 func_8010B804_11A7B4(s32 arg0, VehicleInstance *arg1, s16 arg2, s16 arg3) {
	VehicleType *type;
	s32 pad;
	s32 damage;
	s32 speed;
	s16 limit;
	type = &vehicleTypes[arg1->typeIndex];
	speed = GetVehicleGroundSpeed(arg1);
	damage = type->mass * speed;
	arg2 &= 0xFFF0;
	arg3 &= 0xFFF0;
	if (arg1->typeIndex != VEHICLE_ADAM) {
		func_80122524_1314D4((EntityInstance *)arg1, (s16)(speed >> 4), arg2, arg3);
	}
	limit = ((s16 (*)[16])D_8013BB8C_14AB3C)[currentLevel - 1][arg0];
	if (limit * 300 < damage ||
		((type->typeFlags & 0x20000000) && (arg1->flags & VEHICLE_FLAG_AIRBORNE))) {
		if (func_80078828_877D8(arg2, arg3, (u16)func_800FB160_10A110(arg1), 1) != 0) {
			func_80014180_14D80((s8)arg0);
			return 1;
		}
	}
	return 0;
}

s32 func_8010B970_11A920(u8 *arg0, VehicleInstance *arg1) {
	VehicleType *sp1C;
	s32 sp18;

	sp1C = &vehicleTypes[arg1->typeIndex];
	if (func_80078FE0_87F90(arg0, arg1, &sp18) != 0 ||
			((sp1C->typeFlags & 0x20000000) && (arg1->flags & VEHICLE_FLAG_AIRBORNE))) {
		func_800792E0_88290(arg0, sp18);
		func_80014180_14D80(0);
		return 1;
	}
	return 0;
}

// case 0 from a switch in func_80113CEC_122C9C
void func_8010BA04_11A9B4(void) {
	VehicleType *type;
	s32 pad1;
	VehicleInstance *otherVehicle;
	s32 pad2;
	s32 modeTemp;
	s32 temp;
	u16 flags;
	f32 tempF0;

	type = &vehicleTypes[D_80052B34->typeIndex];

	if ((D_8015930E == 0) && (currentLevel == LEVEL_GREECE) && (D_80052B34->typeIndex == VEHICLE_GREECE_SAPWORTH_TRAINER)) {
		if ((D_80052B34->positionX < 0x3601) || (D_80052B34->positionZ >= -0x5400)) {
			if (!(D_80052B34->flags & VEHICLE_FLAG_AIRBORNE)) {
				vehicleLockCategory[D_80052B34 - vehicleInstances] = 0x20;
				func_800FDEA8_10CE58(D_80052B2C, 0);
			} else {
				D_8004DC58 = 3;
				D_8015930E = 1;
				D_80159268 = 1;
			}
		}
	}

	D_80159238 = 0.0f;
	D_8015923C = 0.0f;

	if (D_80159320 & 0x00800000) {
		otherVehicle = func_80109960_118910();
		tempF0 = (f32)((f64)(f32)sins(D_80159250) * (1.0 / 32768.0));
		D_80159238 = (f32)((f64)((D_80052B34->realZPosition - otherVehicle->realZPosition) * tempF0) * (0.845));
		D_8015923C = tempF0 * 418.0f;
		D_80052B34->incrementX = 0.0f;
		D_80052B34->incrementY = 0.0f;
		D_80052B34->incrementZ = 0.0f;
		MoveVehicleZ(D_80052B34, D_8015EA38 - D_8015EA34);
	}

	if (!(D_80052B34->flags & VEHICLE_FLAG_AIRBORNE) && (D_80159320 & 0x00400000) && (D_80159268 != 0)) {
		D_8015930E = 0;
		D_80159268 = 0;
	}

	if ((D_80052B34->typeIndex != VEHICLE_ADAM) && (D_80052B34->positionY >= waterLevel) && (D_801591AC != 6)) {
		func_800E1D48_F0CF8((u16)(u32)GetVehicleGroundSpeed(D_80052B34), (u8)(u32)(((f32)D_80052B34->hitPoints * 255.0f) / (f32)type->hitPoints));
	}

	if ((D_80052B34->typeIndex != VEHICLE_ADAM) && !(D_80052B34->flags & VEHICLE_FLAG_AIRBORNE) && (func_800F9C50_108C00(D_80052B34->facing, D_80052B34->direction) >= 0x4000)) {
		D_80052B34->direction += 0x8000;
		D_80052B34->speed = -D_80052B34->speed;
		D_80052B34->elevation = -D_80052B34->elevation;

		if (D_80052B34->speed < (vehicleTypes[D_80052B34->typeIndex].minSpeed * 2)) {
			D_80052B34->incrementY = -(D_80052B34->speed >> 1);
			D_80052B34->speed >>= 1;
			D_80052B34->flags |= 2;
			temp = func_800038E0_44E0();
			D_80052B34->rollVelocity = D_80052B34->rollVelocity + (temp & 0x3FF) - 0x1FF;
			temp = func_800038E0_44E0();
			D_80052B34->yawVelocity = D_80052B34->yawVelocity + (temp & 0x3FF) - 0x1FF;
			temp = func_800038E0_44E0();
			D_80052B34->pitchVelocity = D_80052B34->pitchVelocity + (temp & 0x3FF) - 0x1FF;
		}
	}

	if (D_801591C0 < 4) {
		D_801591C0--;
	} else {
		D_801591C0 = (s16)(D_801591C0 - (D_801591C0 >> 2));
	}

	if (D_801591C0 < 0) {
		D_801591C0 = 0;
	}

	modeTemp = D_80050AD4;
	if (modeTemp == 3) {
		gameplayMode = GAMEPLAY_MODE_LEVEL_MAP;
		modeTemp = D_80050AD4 = D_80050AD0;
	}

	if (modeTemp == 0xD) {
		gameplayMode = GAMEPLAY_MODE_INVENTORY;
		modeTemp = D_80050AD4 = D_80050AD0;
	}

	if (modeTemp == 0xC) {
		gameplayMode = GAMEPLAY_MODE_UNK8;
		D_80050AD4 = D_80050AD0;
	}

	if ((currentControllerStates[0].button & BUTTON_C_DOWN) && (gameplayMode != GAMEPLAY_MODE_LEVEL_START_CUTSCENE) && (gameplayMode != GAMEPLAY_MODE_UNKB) && (D_80159300 == 0)) {
		flags = D_80052B34->flags;
		if (!(flags & VEHICLE_FLAG_PATH_GUIDED)) {
			if (!(flags & VEHICLE_FLAG_AIRBORNE) || ((waterLevel >= D_80052B34->positionY) && !((vehicleTypes[D_80052B34->typeIndex].typeFlags & 0x20000000) && (vehicleTypes[D_80052B34->typeIndex].typeFlags & 0x100)))) {
				if (!((currentLevel == LEVEL_SIBERIA) && (D_80052B34->typeIndex == VEHICLE_SIBERIA_SCUD_MISSILE)) && (D_80159264 == 0)) {
					func_800FDEA8_10CE58(D_80052B2C, 0);
				}
			}
		}
	}

	// America type 3 is Mr Lolly; special handling for the truck music when pressing Z?
	if ((D_80050AD4 >= 2) && ((currentLevel != LEVEL_AMERICA) || (D_80052B34->typeIndex != VEHICLE_AMERICA_MR_LOLLY))) {
		func_8000345C_405C(0x2000);
	}

	if (!(D_80159320 & 2) && (D_80158E60 > 700.0f)) {
		D_80158E60 -= 10.0f;
	}
}

// case 2 from a switch in func_80113CEC_122C9C
void func_8010C14C_11B0FC(void) {
	static s32 state = 0;
	static s32 timer;
	s32 sp3C;
	s32 sp38;
	s32 sp34;

	switch (state) {
		case 0:
			D_80159312 = 0;
			QueueMessage(8);
			D_8013B934_14A8E4 = 1000;
			PlaySound2D(0xD0);
			state++;
			timer = 0;
			break;

		case 1:
			D_80159308 = func_800065A4_71A4(0, -0x1B58, timer);
			timer += 0x2C8;
			if (timer >= 0x10000) {
				func_800156C8_162C8(0xD0);
				PlaySound2D(0xD1);
				state++;
				timer = 0;
			}
			break;

		case 2:
			if (timer++ >= 10) {
				PlaySound2D(0x63);
				state++;
				timer = 0;
				func_80128428_1373D8((AlienInstance *) D_80052B34, 0, 0x64, -0xD8, &sp3C, &sp38, &sp34);
				func_800DF038_EDFE8((s16) sp3C, (s16) sp38, (s16) sp34, 0x46, 0, 0);
				return;
			}
			break;

		case 3:
			D_80159312 += timer;
			timer++;
			if (D_80159312 >= 0x1A9) {
				state++;
				timer = 0;
			}
			break;

		case 4:
			vehicleInstances[D_80159316].flags |= VEHICLE_FLAG_SCUD_LAUNCHED;
			D_80158E64 = &vehicleInstances[63];
			D_80158E64->typeIndex = 0xE;
			func_800FAE84_109E34(D_80158E64);
			SetVehiclePositionX(D_80158E64, D_80159284);
			SetVehiclePositionY(D_80158E64, D_80159288);
			SetVehiclePositionZ(D_80158E64, D_8015928C);
			SetVehicleForwardSpeed(D_80158E64, 30.0f);
			D_80158E64->facing = D_8015927E;
			D_80158E64->pitch = D_80159280;
			D_80158E64->roll = D_80159282;
			D_80158E64->flags |= (0x8000 | VEHICLE_FLAG_INSIDE_PLAY_BOUNDS | VEHICLE_FLAG_AIRBORNE);
			func_800FAD10_109CC0();
			func_800FD510_10C4C0(0, 0x3F);
			vehicleTypes[14].minSpeed = 0xC8;
			func_80107EBC_116E6C(D_80158E64);
			D_801591AC = 0;
			D_8015930E = 0;
			D_80159312 = 0;
			D_80159308 = 0;
			state = 0;
			break;
	}
}

// case 4 from a switch in func_80113CEC_122C9C
void func_8010C454_11B404(void) {
	VehicleInstance *vehicle;

	if (D_80159314-- == 0) {
		vehicle = D_80052B34;
		if (vehicle != vehicleInstances + D_80159316) {
			func_800FD510_10C4C0(0, D_80159316);
			vehicle = D_80052B34;
		}
		func_800E7B20_F6AD0(vehicle, D_801493D8);
		D_801591AC = 0;
		D_8015930E = 0;
	}
}

/* These follow func_8010C14C_11B0FC's timer in the BSS. */
f32 D_80159D14;
f32 D_80159D18;
f32 D_80159D1C;
f32 D_80159D20;
f32 D_80159D24;
f32 D_80159D28;
f32 D_80159D2C;
f32 D_80159D30;
f32 D_80159D34;
f32 D_80159D38;
f32 D_80159D3C;
f32 D_80159D40;
f32 D_80159D44;
f32 D_80159D48;
f32 D_80159D4C;
f32 D_80159D50;
f32 D_80159D54;
f32 D_80159D58;
VehicleInstance *cornerOffsetsVehicle; // US D_80159D5C
VehicleInstance *D_80159D60;
VehicleType *D_80159D64;
VehicleType *D_80159D68;
s32 D_80159D6C;
s32 D_80159D70;
s32 D_80159D74;
f32 vehicleCornerOffsetX[8]; // US D_80159D78, X corner offsets (vehicle 1: 0-3, vehicle 2: 4-7)
f32 vehicleCornerOffsetZ[8]; // US D_80159D98, Z corner offsets (vehicle 1: 0-3, vehicle 2: 4-7)
s32 D_80159DB8;
s32 D_80159DBC;

// US func_8010C4EC_11B49C
void UpdateVehicleCornerOffsets(VehicleInstance *arg0) {
	f32 sp24;
	s32 pad;
	s16 sp1E;
	s16 v0;
	s16 a0;
	u8 temp_v0;
	f32 neg34;
	f32 neg38;

	sp1E = func_800FAE60_109E10(arg0);
	if (arg0 != cornerOffsetsVehicle) {
		D_80159D64 = &vehicleTypes[arg0->typeIndex];
		cornerOffsetsVehicle = arg0;
		if (D_80159D64->collisionType == 1) {
			D_80159D34 = (f32)(D_80159D64->length >> 1);
			D_80159D38 = 0.0f;
			D_80159D3C = 0.0f;
			D_80159D40 = (f32)(-D_80159D64->width >> 1);
		} else {
			D_80159D34 = (f32)(((f32)coss(cornerOffsetsVehicle->facing) * (1.0 / 32768.0)) * (D_80159D64->length >> 1));
			D_80159D38 = (f32)(((f32)sins(cornerOffsetsVehicle->facing) * (1.0 / 32768.0)) * (D_80159D64->length >> 1));
			D_80159D3C = (f32)(((f32)sins(cornerOffsetsVehicle->facing) * (1.0 / 32768.0)) * (D_80159D64->width >> 1));
			D_80159D40 = (f32)(-((f32)coss(cornerOffsetsVehicle->facing) * (1.0 / 32768.0)) * (D_80159D64->width >> 1));
		}

		vehicleCornerOffsetX[0] = D_80159D34 + D_80159D3C;
		vehicleCornerOffsetZ[0] = D_80159D38 + D_80159D40;
		vehicleCornerOffsetX[1] = D_80159D34 - D_80159D3C;
		vehicleCornerOffsetZ[1] = D_80159D38 - D_80159D40;
		neg34 = -D_80159D34;
		vehicleCornerOffsetX[2] = neg34 - D_80159D3C;
		neg38 = -D_80159D38;
		vehicleCornerOffsetZ[2] = neg38 - D_80159D40;
		vehicleCornerOffsetX[3] = neg34 + D_80159D3C;
		vehicleCornerOffsetZ[3] = neg38 + D_80159D40;
		D_80159D14 = D_80159D18 = D_80159D1C = D_80159D20 = 0.0f;

		if ((IsShieldActive(2, (u8)sp1E) != 0) || (D_80159D64->collisionType == 1)) {
			D_80159D6C = 2;
			temp_v0 = arg0->typeIndex;
			if (temp_v0 == 0) {
				D_80159D54 = 14.0f;
			} else if (D_80159D64->collisionType == 1) {
				D_80159D54 = vehicleTypes[temp_v0].collisionRadius;
			} else {
				D_80159D54 = (f32)(vehicleTypes[temp_v0].collisionRadius * 1.2);
			}
			D_80159D54 *= D_80159D54;
			return;
		}

		v0 = cornerOffsetsVehicle->facing;
		if (((v0 < 100) && (v0 >= -99)) || (((a0 = v0 - 0x8000), (a0 < 100)) && (a0 >= -99))) {
			D_80159D6C = 1;
			return;
		}

		a0 = v0 - 0x4000;
		if (((a0 < 100) && (a0 >= -99)) || (((s16)(v0 + 0x4000) < 100) && ((s16)(v0 + 0x4000) >= -99))) {
			D_80159D6C = 0;
			return;
		}

		D_80159D14 = D_80159D40 / D_80159D3C;
		D_80159D18 = D_80159D38 / D_80159D34;
		sp24 = (f32)(D_80159D64->length >> 1);
		D_80159D1C = sp24 / (f32)((f32)sins(cornerOffsetsVehicle->facing) * (1.0 / 32768.0));
		sp24 = (f32)(D_80159D64->width >> 1);
		D_80159D20 = sp24 / (f32)((f32)coss(cornerOffsetsVehicle->facing) * (1.0 / 32768.0));
		D_80159D6C = 3;
	}
}

void func_8010CA38_11B9E8(VehicleInstance *arg0) {
	f32 sp24;
	s32 pad;
	s16 sp1E;
	s16 v0;
	s16 a0;
	u8 temp_v0;
	f32 neg34;
	f32 neg38;

	sp1E = func_800FAE60_109E10(arg0);
	if (arg0 == D_80159D60) {
		return;
	}
	D_80159D60 = arg0;
	D_80159D68 = &vehicleTypes[arg0->typeIndex];
	if (arg0->typeIndex == VEHICLE_ADAM) {
		D_80159D44 = (f32)(D_80159D68->length >> 1);
		D_80159D48 = 0.0f;
		D_80159D4C = 0.0f;
		D_80159D50 = (f32)(-D_80159D68->width >> 1);
	} else {
		D_80159D44 = (f32)(((f32)coss(D_80159D60->facing) * (1.0 / 32768.0)) * (D_80159D68->length >> 1));
		D_80159D48 = (f32)(((f32)sins(D_80159D60->facing) * (1.0 / 32768.0)) * (D_80159D68->length >> 1));
		D_80159D4C = (f32)(((f32)sins(D_80159D60->facing) * (1.0 / 32768.0)) * (D_80159D68->width >> 1));
		D_80159D50 = (f32)(-((f32)coss(D_80159D60->facing) * (1.0 / 32768.0)) * (D_80159D68->width >> 1));
	}

	vehicleCornerOffsetX[4] = D_80159D44 + D_80159D4C;
	vehicleCornerOffsetZ[4] = D_80159D48 + D_80159D50;
	vehicleCornerOffsetX[5] = D_80159D44 - D_80159D4C;
	vehicleCornerOffsetZ[5] = D_80159D48 - D_80159D50;
	neg34 = -D_80159D44;
	vehicleCornerOffsetX[6] = neg34 - D_80159D4C;
	neg38 = -D_80159D48;
	vehicleCornerOffsetZ[6] = neg38 - D_80159D50;
	vehicleCornerOffsetX[7] = neg34 + D_80159D4C;
	vehicleCornerOffsetZ[7] = neg38 + D_80159D50;
	D_80159D24 = D_80159D28 = D_80159D2C = D_80159D30 = 0.0f;

	if ((IsShieldActive(2, (u8)sp1E) != 0) || (D_80159D68->collisionType == 1)) {
		D_80159D70 = 2;
		temp_v0 = arg0->typeIndex;
		if (temp_v0 == 0) {
			D_80159D58 = 14.0f;
		} else if (D_80159D68->collisionType == 1) {
			D_80159D58 = vehicleTypes[temp_v0].collisionRadius;
		} else {
			D_80159D58 = (f32)(vehicleTypes[temp_v0].collisionRadius * 1.2);
		}
		D_80159D58 *= D_80159D58;
		return;
	}

	v0 = D_80159D60->facing;
	if (((v0 < 100) && (v0 >= -99)) || (((a0 = v0 - 0x8000), (a0 < 100)) && (a0 >= -99))) {
		D_80159D70 = 1;
		return;
	}

	a0 = v0 - 0x4000;
	if (((a0 < 100) && (a0 >= -99)) || (((s16)(v0 + 0x4000) < 100) && ((s16)(v0 + 0x4000) >= -99))) {
		D_80159D70 = 0;
		return;
	}

	D_80159D24 = D_80159D50 / D_80159D4C;
	D_80159D28 = D_80159D48 / D_80159D44;
	sp24 = (f32)(D_80159D68->length >> 1);
	D_80159D2C = sp24 / (f32)((f32)sins(D_80159D60->facing) * (1.0 / 32768.0));
	sp24 = (f32)(D_80159D68->width >> 1);
	D_80159D30 = sp24 / (f32)((f32)coss(D_80159D60->facing) * (1.0 / 32768.0));
	D_80159D70 = 3;
}

s32 func_8010CF7C_11BF2C(s16 arg0, s16 arg1) {
	VehicleInstance *vehicle;
	VehicleType *type;
	f32 dx;
	f32 dz;
	f32 temp;
	f32 absX;
	s32 count;

	vehicle = cornerOffsetsVehicle;
	dx = arg0 - vehicle->positionX;
	dz = arg1 - vehicle->positionZ;
	count = 0;

	switch (D_80159D6C) {
		case 3:
			temp = (-D_80159D14 * dx) + dz;
			if (((D_80159D1C <= temp) && (temp <= -D_80159D1C)) || ((temp <= D_80159D1C) && (-D_80159D1C <= temp))) {
				count = 1;
			}

			temp = (-D_80159D18 * dx) + dz;
			if (((D_80159D20 <= temp) && (temp <= -D_80159D20)) || ((temp <= D_80159D20) && (-D_80159D20 <= temp))) {
				count++;
			}
			break;
		case 0:
			absX = -dx < dx ? dx : -dx;
			type = D_80159D64;
			if (absX <= (type->width >> 1)) {
				temp = -dz < dz ? dz : -dz;
				if (temp <= (type->length >> 1)) {
					count = 2;
				}
			}
			break;

		case 1:
			absX = -dx < dx ? dx : -dx;
			type = D_80159D64;
			if (absX <= (type->length >> 1)) {
				temp = -dz < dz ? dz : -dz;
				if (temp <= (type->width >> 1)) {
					count = 2;
				}
			}
			break;

		case 2:
			if (((dx * dx) + (dz * dz)) < D_80159D54) {
				count = 2;
			}
			break;

	}

	return count == 2;
}

s32 func_8010D234_11C1E4(s16 arg0, s16 arg1) {
	VehicleInstance *vehicle;
	VehicleType *type;
	f32 dx;
	f32 dz;
	f32 temp;
	f32 absX;
	s32 count;

	vehicle = D_80159D60;
	dx = arg0 - vehicle->positionX;
	dz = arg1 - vehicle->positionZ;
	count = 0;

	switch (D_80159D70) {
		case 3:
			temp = (-D_80159D24 * dx) + dz;
			if (((D_80159D2C <= temp) && (temp <= -D_80159D2C)) || ((temp <= D_80159D2C) && (-D_80159D2C <= temp))) {
				count = 1;
			}

			temp = (-D_80159D28 * dx) + dz;
			if (((D_80159D30 <= temp) && (temp <= -D_80159D30)) || ((temp <= D_80159D30) && (-D_80159D30 <= temp))) {
				count++;
			}
			break;
		case 0:
			absX = -dx < dx ? dx : -dx;
			type = D_80159D68;
			if (absX <= (type->width >> 1)) {
				temp = -dz < dz ? dz : -dz;
				if (temp <= (type->length >> 1)) {
					count = 2;
				}
			}
			break;

		case 1:
			absX = -dx < dx ? dx : -dx;
			type = D_80159D68;
			if (absX <= (type->length >> 1)) {
				temp = -dz < dz ? dz : -dz;
				if (temp <= (type->width >> 1)) {
					count = 2;
				}
			}
			break;

		case 2:
			if (((dx * dx) + (dz * dz)) < D_80159D58) {
				count = 2;
			}
			break;

	}

	return count == 2;
}

s32 func_8010D4EC_11C49C(s16 arg0, s16 arg1, s16 *arg2, s16 *arg3, VehicleInstance *arg4)
{
	f32 slopeMain[1];
	f32 interceptMain;
	s32 absFirst;
	s32 pad;
	s32 sideFlags[4];
	s32 distSq;
	f32 x0;
	s32 bestDist;
	s32 worstDist;
	s32 closestCorner;
	s32 farthestCorner;
	s32 i;
	s16 chosenCorner;
	s32 startSide;
	s16 firstAng;
	s16 secondAng;
	s16 centerAng;
	s16 firstCorner;
	s16 secondCorner;
	f32 x1;
	f32 z1;
	f32 xIn;
	f32 zIn;
	f32 slopeEdge;
	f32 interceptEdge;
	f32 z0;
	f32 x2;
	f32 z2;
	f32 xHit;
	f32 zHit;

	bestDist = 0x7FFFFFFF;
	worstDist = 0;
	closestCorner = -1;
	farthestCorner = -1;

	Atan2s(*arg3 - arg1, *arg2 - arg0);
	secondCorner = -1;
	firstCorner = -1;
	UpdateVehicleCornerOffsets(arg4);

	if (arg4->realZPosition + arg4->realXPosition) {}
	if (closestCorner >= 0)
	{
		if (vehicleCornerOffsetX[closestCorner]) {}
		if (vehicleCornerOffsetZ[closestCorner]) {}
	}
	x0 = *arg2;
	z0 = *arg3;

	i = 4;
	if ((x0 <= arg0 ? arg0 - x0 : -(arg0 - x0)) < 5.0f)
	{
		x0 = arg0 + 5.0f;
	}

	slopeMain[0] = (z0 - arg1) / (x0 - arg0);
	slopeMain[0] = slopeMain[0];
	interceptMain = arg1 - (slopeMain[0] * arg0);

	while (i--)
	{
		sideFlags[i] = interceptMain <
			((cornerOffsetsVehicle->realZPosition + vehicleCornerOffsetZ[i]) -
			 (slopeMain[0] * (vehicleCornerOffsetX[i] + cornerOffsetsVehicle->realXPosition)));
	}

	for (i = 3;i--;)
	{
		if (sideFlags[3] == sideFlags[i])
		{
			continue;
		}

		xIn = *arg2;
		zIn = *arg3;

		i = 4;
		while (i--)
		{
			distSq = ((s32)((vehicleCornerOffsetX[i] + arg4->realXPosition) - arg0) * (s32)((vehicleCornerOffsetX[i] + arg4->realXPosition) - arg0)) + ((s32)((vehicleCornerOffsetZ[i] + arg4->realZPosition) - arg1) * (s32)((vehicleCornerOffsetZ[i] + arg4->realZPosition) - arg1));

			if (distSq < bestDist)
			{
				bestDist = distSq;
				closestCorner = i;
			}

			if (distSq > worstDist)
			{
				worstDist = distSq;
				farthestCorner = i;
			}
		}

		x1 = vehicleCornerOffsetX[closestCorner] + arg4->realXPosition;
		z1 = vehicleCornerOffsetZ[closestCorner] + arg4->realZPosition;

		slopeEdge = (arg1 - z1) / (arg0 - x1);
		interceptEdge = z1 - (slopeEdge * x1);
		startSide = interceptEdge < (zIn - (xIn * slopeEdge));

		i = 4;
		while (i--)
		{
			if ((i == closestCorner) || (i == farthestCorner))
			{
				continue;
			}

			x2 = vehicleCornerOffsetX[i] + cornerOffsetsVehicle->realXPosition;
			z2 = vehicleCornerOffsetZ[i] + cornerOffsetsVehicle->realZPosition;
			if (startSide == (interceptEdge < (z2 - (slopeEdge * x2))))
			{
				if (firstCorner == -1)
				{
					firstCorner = i;
					firstAng = Atan2s(z2 - arg1, x2 - arg0);
				}
				else
				{
					secondCorner = i;
					secondAng = Atan2s(z2 - arg1, x2 - arg0);
				}
			}
		}

		if (secondCorner == -1)
		{
			chosenCorner = firstCorner;
		}
		else
		{
			centerAng = Atan2s(z1 - arg1, x1 - arg0);
			firstAng = func_800F9C50_108C00(centerAng, firstAng);
			secondAng = func_800F9C50_108C00(centerAng, secondAng);
			absFirst = firstAng >= 0 ? firstAng : -firstAng;
			if ((secondAng >= 0 ? secondAng : -secondAng) < absFirst)
			{
				chosenCorner = firstCorner;
			}
			else
			{
				chosenCorner = secondCorner;
			}
		}

		if (chosenCorner == -1)
		{
			*arg2 = -0x7FFF;
			*arg3 = -0x7FFF;
			return 0;
		}

		x1 = vehicleCornerOffsetX[closestCorner] + arg4->realXPosition;
		z1 = vehicleCornerOffsetZ[closestCorner] + arg4->realZPosition;
		xIn = vehicleCornerOffsetX[chosenCorner] + arg4->realXPosition;
		zIn = vehicleCornerOffsetZ[chosenCorner] + arg4->realZPosition;

		if ((xIn <= x1 ? x1 - xIn : -(x1 - xIn)) < 5.0f)
		{
			xIn = x1 + 5.0f;
		}

		if ((zIn <= z1 ? z1 - zIn : -(z1 - zIn)) < 5.0f)
		{
			zIn = z1 + 5.0f;
		}

		slopeEdge = (zIn - z1) / (xIn - x1);
		interceptEdge = z1 - (slopeEdge * x1);

		sideFlags[0] = interceptEdge < (cornerOffsetsVehicle->realZPosition - (slopeEdge * cornerOffsetsVehicle->realXPosition));
		sideFlags[1] = interceptEdge < (arg1 - (slopeEdge * arg0));

		xHit = x2 = (interceptMain - interceptEdge) / (slopeEdge - slopeMain[0]);
		zHit = z2 = (slopeMain[0] * xHit) + interceptMain;

		if ((32767.0 < zHit) || (zHit < -32768.0) ||
			(32767.0 < xHit) || (xHit < -32768.0))
		{
			*arg2 = -0x7FFF;
			*arg3 = -0x7FFF;
		}
		else
		{
			*arg2 = x2;
			*arg3 = z2;
		}

		return sideFlags[0] != sideFlags[1];
	}

	return 0;
}

s32 func_8010DC00_11CBB0(s32 arg0, s32 arg1, s32 arg2) {
	VehicleInstance *vehicle;
	f32 dx;
	f32 dz;
	s32 i;
	s32 xDelta;
	s32 zDelta;
	s32 negX;
	s32 absZ;
	s16 trig[2];

	if (D_80159D6C == 2) {
		vehicle = cornerOffsetsVehicle;
		dx = (f32)(vehicle->positionX - arg0);
		dz = (f32)(vehicle->positionZ - arg1);
		return sqrtf((dx * dx) + (dz * dz)) <= (f32)(D_80159D64->collisionRadius + arg2);
	}

	i = 4;
	if (1) {
	while (i--) {
		xDelta = ((s32)vehicleCornerOffsetX[i] + cornerOffsetsVehicle->positionX) - arg0;
		zDelta = ((s32)vehicleCornerOffsetZ[i] + cornerOffsetsVehicle->positionZ) - arg1;


		negX = -xDelta;
		if (arg2 >= (negX < xDelta ? xDelta : negX)) {
			absZ = -zDelta < zDelta ? zDelta : -zDelta;

			if ((arg2 >= absZ) && (((xDelta * xDelta) + (zDelta * zDelta)) < (arg2 * arg2))) {
				return 1;
			}
		}
	}
	}

	trig[0] = coss(cornerOffsetsVehicle->facing);
	if (func_8010CF7C_11BF2C((s16)(s32)((((f32)trig[0] * (1.0 / 32768.0)) * arg2) + arg0),
			(s16)(s32)((((f32)sins(cornerOffsetsVehicle->facing) * (1.0 / 32768.0)) * arg2) + arg1)) != 0) {
		return 1;
	}

	trig[0] = coss(cornerOffsetsVehicle->facing);
	if (func_8010CF7C_11BF2C((s16)(s32)(arg0 - ((((f32)trig[0] * (1.0 / 32768.0)) * arg2))),
			(s16)(s32)(arg1 - ((((f32)sins(cornerOffsetsVehicle->facing) * (1.0 / 32768.0)) * arg2)))) != 0) {
		return 1;
	}

	trig[0] = sins(cornerOffsetsVehicle->facing);
	if (func_8010CF7C_11BF2C((s16)(s32)(arg0 - ((((f32)trig[0] * (1.0 / 32768.0)) * arg2))),
			(s16)(s32)((((f32)coss(cornerOffsetsVehicle->facing) * (1.0 / 32768.0)) * arg2) + arg1)) != 0) {
		return 1;
	}

	trig[0] = sins(cornerOffsetsVehicle->facing);
	if (func_8010CF7C_11BF2C((s16)(s32)((((f32)trig[0] * (1.0 / 32768.0)) * arg2) + arg0),
			(s16)(s32)(arg1 - ((((f32)coss(cornerOffsetsVehicle->facing) * (1.0 / 32768.0)) * arg2)))) != 0) {
		return 1;
	}

	return 0;
}

s32 func_8010E040_11CFF0(s32 arg0, s32 arg1, s32 arg2) {
	VehicleInstance *vehicle;
	s32 i;
	s32 xDelta;
	s32 zDelta;
	s32 negX;
	s32 absZ;
	s32 pad;
	s32 pad2;
	s16 trig[2];

	if (D_80159D70 == 2) {
		f32 dx;
		f32 dz;
		vehicle = D_80159D60;
		dx = (f32)(vehicle->positionX - arg0);
		dz = (f32)(vehicle->positionZ - arg1);
		return sqrtf((dx * dx) + (dz * dz)) <= (f32)(D_80159D68->collisionRadius + arg2);
	}

	i = 8;
	if (1) {
		while (i-- >= 5) {
			negX = D_80159D60->positionX;
			xDelta = ((s32)vehicleCornerOffsetX[i] + negX) - arg0;
			zDelta = ((s32)vehicleCornerOffsetZ[i] + D_80159D60->positionZ) - arg1;

			negX = -xDelta;
			if (arg2 >= (negX < xDelta ? xDelta : negX)) {
				absZ = -zDelta < zDelta ? zDelta : -zDelta;

				if ((arg2 >= absZ) && (((xDelta * xDelta) + (zDelta * zDelta)) < (arg2 * arg2))) {
					return 1;
				}
			}
		}
	}

	trig[0] = coss(D_80159D60->facing);
	if (func_8010D234_11C1E4((s16)(s32)((((f32)trig[0] * (1.0 / 32768.0)) * arg2) + arg0),
			(s16)(s32)((((f32)sins(D_80159D60->facing) * (1.0 / 32768.0)) * arg2) + arg1)) != 0) {
		return 1;
	}

	trig[0] = coss(D_80159D60->facing);
	if (func_8010D234_11C1E4((s16)(s32)(arg0 - ((((f32)trig[0] * (1.0 / 32768.0)) * arg2))),
			(s16)(s32)(arg1 - ((((f32)sins(D_80159D60->facing) * (1.0 / 32768.0)) * arg2)))) != 0) {
		return 1;
	}

	trig[0] = sins(D_80159D60->facing);
	if (func_8010D234_11C1E4((s16)(s32)(arg0 - ((((f32)trig[0] * (1.0 / 32768.0)) * arg2))),
			(s16)(s32)((((f32)coss(D_80159D60->facing) * (1.0 / 32768.0)) * arg2) + arg1)) != 0) {
		return 1;
	}

	trig[0] = sins(D_80159D60->facing);
	if (func_8010D234_11C1E4((s16)(s32)((((f32)trig[0] * (1.0 / 32768.0)) * arg2) + arg0),
			(s16)(s32)(arg1 - ((((f32)coss(D_80159D60->facing) * (1.0 / 32768.0)) * arg2)))) != 0) {
		return 1;
	}

	return 0;
}

s32 func_8010E480_11D430(void) {
	BuildingInstance *building;
	VehicleInstance *vehicle;
	s16 x;
	s16 z;
	s32 i;
	u8 index;
	s32 radius;

	i = D_80152C96;
	while (i--) {
		index = D_80152CA0[i].unk0;
		vehicle = &vehicleInstances[index];
		if (vehicle != cornerOffsetsVehicle) {
			switch (D_80152CA0[i].unk1) {
			case 1:
				building = &buildingInstances[index];
				x = building->xCoord;
				z = building->zCoord;
				x = (x << 8) + 0x80;
				z = (z << 8) + 0x80;
				if (func_8010DC00_11CBB0(x, z, 0x12)) {
					goto hit;
				}
				vehicle = &vehicleInstances[(s32)D_80152CA0[i].unk0];
			case 2:
				x = vehicle->positionX;
				z = vehicle->positionZ;
				radius = vehicleTypes[vehicle->typeIndex].collisionRadius / 12;
				vehicle = &vehicle[1];
				vehicle = &vehicle[-1];
				if (func_8010DC00_11CBB0(x, z, radius)) {
					goto hit;
				}
			default:
				continue;
			}
		}
	}
	return 0;
hit:
	func_80102D00_111CB0(cornerOffsetsVehicle, (cornerOffsetsVehicle->positionX - x) * 0.0625, 0.0f, (cornerOffsetsVehicle->positionZ - z) * 0.0625);
	return 1;
}

s32 func_8010E684_11D634(VehicleInstance *arg0, AlienInstance *arg1) {
	AlienType *type;
	f32 playerX;
	f32 alienX;
	f32 playerZ;
	f32 alienZ;
	s32 deltaX;
	s32 deltaZ;
	s32 i;

	type = &alienTypes[arg1->typeIndex];
	if (D_80159D6C == 2) {
		return 1;
	}

	playerX = arg0->positionX;
	alienX = arg1->positionX;
	playerZ = arg0->positionZ;
	alienZ = arg1->positionZ;

	for (i = 0; i < 4; i++) {
		deltaX = (s32)((vehicleCornerOffsetX[i] + playerX) - alienX);
		deltaZ = (s32)((vehicleCornerOffsetZ[i] + playerZ) - alienZ);

		if (((deltaX * deltaX) + (deltaZ * deltaZ)) < type->collisionRadiusSquared) {
			return 1;
		}
	}

	vehicleCornerOffsetX[4] =
		(((f32)coss(arg0->facing) * (1.0 / 32768.0)) * type->collisionRadius) + arg1->positionX;
	vehicleCornerOffsetZ[4] =
		(((f32)sins(arg0->facing) * (1.0 / 32768.0)) * type->collisionRadius) + arg1->positionZ;
	vehicleCornerOffsetX[5] =
		(arg1->positionX - (((f32)coss(arg0->facing) * (1.0 / 32768.0)) * type->collisionRadius));
	vehicleCornerOffsetZ[5] =
		(arg1->positionZ - (((f32)sins(arg0->facing) * (1.0 / 32768.0)) * type->collisionRadius));
	vehicleCornerOffsetX[6] =
		(arg1->positionX - (((f32)sins(arg0->facing) * (1.0 / 32768.0)) * type->collisionRadius));
	vehicleCornerOffsetZ[6] =
		(((f32)coss(arg0->facing) * (1.0 / 32768.0)) * type->collisionRadius) + arg1->positionZ;
	vehicleCornerOffsetX[7] =
		(((f32)sins(arg0->facing) * (1.0 / 32768.0)) * type->collisionRadius) + arg1->positionX;
	vehicleCornerOffsetZ[7] =
		(arg1->positionZ - (((f32)coss(arg0->facing) * (1.0 / 32768.0)) * type->collisionRadius));

	for (i = 4; i < 8; i++) {
		if (func_8010CF7C_11BF2C((s16)(s32)vehicleCornerOffsetX[i], (s16)(s32)vehicleCornerOffsetZ[i]) != 0) {
			return 1;
		}
	}

	return 0;
}

s32 func_8010EA54_11DA04(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 *arg4) {
	s16 camX;
	s16 camY;
	int temp;
	f32 hit[2];
	s32 absX;
	s32 absY;
	f32 savedX[1];
	s16 y;
	s32 padding;
	f32 endpoints[3];

	y = arg1;
	camX = cornerOffsetsVehicle->positionX;
	temp = (s16)(((arg0 - arg2) >> 1) + arg0) - camX;
	if (temp >= 0) {
		absX = temp;
	} else {
		absX = -temp;
	}
	camY = cornerOffsetsVehicle->positionZ;
	temp = (s16)(((y - arg3) >> 1) + y) - camY;
	if (temp >= 0) {
		absY = temp;
	} else {
		absY = -temp;
	}
	if ((absY + absX) >= ((D_80159D64->collisionRadius * 2) + 0x200)) {
		return 0;
	}

	savedX[0] = arg0;
	endpoints[2] = arg1;
	endpoints[1] = arg2;
	endpoints[0] = arg3;
	if (func_8010EF40_11DEF0(savedX[0], endpoints[2], endpoints[1], endpoints[0], vehicleCornerOffsetX[0] + camX, vehicleCornerOffsetZ[0] + camY, vehicleCornerOffsetX[1] + camX, vehicleCornerOffsetZ[1] + camY, &hit[1], &hit[0]) ||
		func_8010EF40_11DEF0(savedX[0], endpoints[2], endpoints[1], endpoints[0], vehicleCornerOffsetX[1] + cornerOffsetsVehicle->positionX, vehicleCornerOffsetZ[1] + cornerOffsetsVehicle->positionZ, vehicleCornerOffsetX[2] + cornerOffsetsVehicle->positionX, vehicleCornerOffsetZ[2] + cornerOffsetsVehicle->positionZ, &hit[1], &hit[0]) ||
		func_8010EF40_11DEF0(savedX[0], endpoints[2], endpoints[1], endpoints[0], vehicleCornerOffsetX[2] + cornerOffsetsVehicle->positionX, vehicleCornerOffsetZ[2] + cornerOffsetsVehicle->positionZ, vehicleCornerOffsetX[3] + cornerOffsetsVehicle->positionX, vehicleCornerOffsetZ[3] + cornerOffsetsVehicle->positionZ, &hit[1], &hit[0]) ||
		func_8010EF40_11DEF0(savedX[0], endpoints[2], endpoints[1], endpoints[0], vehicleCornerOffsetX[3] + cornerOffsetsVehicle->positionX, vehicleCornerOffsetZ[3] + cornerOffsetsVehicle->positionZ, vehicleCornerOffsetX[0] + cornerOffsetsVehicle->positionX, vehicleCornerOffsetZ[0] + cornerOffsetsVehicle->positionZ, &hit[1], &hit[0])) {
		*arg4 = func_800F9D24_108CD4((s16)(s32)hit[1], (s16)(s32)hit[0]);
		return 1;
	}
	*arg4 = 0;
	return 0;
}

int func_8010EF40_11DEF0(f32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7, f32 *arg8, f32 *arg9) {
	f32 slope;
	f32 hit;
	f32 intercept;
	f32 dx;

	if (arg2 < arg0) {
		slope = arg2;
		arg2 = arg0;
		arg0 = slope;
	}
	if (arg1 > arg3) {
		intercept = arg3;
		arg3 = arg1;
		arg1 = intercept;
	}
	if (arg0 == arg2) {
		if (arg4 == arg6) {
			return 0;
		}
		if (!(((arg4 <= arg0) && (arg0 <= arg6)) || ((arg0 <= arg4) && (arg6 <= arg0)))) {
			return 0;
		}
		intercept = arg7 - arg5;
		dx = arg6 - arg4;
		if (0.0 == intercept) {
			*arg8 = arg0;
			/* Empty conditions in this function preserve IDO's register allocation. */
			if ((arg4 + arg4) < arg0) {}
			*arg9 = arg5;
			if ((arg5 + arg5 + arg5 + arg5 + arg5) == arg5) {}
			return (arg1 <= arg5) && (arg5 <= arg3);
		}
		slope = intercept / dx;
		*arg8 = arg0;
		intercept = arg5 - slope * arg4;
		if (arg3 == arg2) {}
		hit = intercept + slope * arg0;
		*arg9 = hit;
		return (arg1 <= hit) && (hit <= arg3);
	}
	if (arg5 == arg7) {
		return 0;
	}
	if (!(((arg5 <= arg1) && (arg1 <= arg7)) || ((arg1 <= arg5) && (arg7 <= arg1)))) {
		return 0;
	}
	intercept = arg6 - arg4;
	if (0.0 == intercept) {
		*arg8 = arg4;
		*arg9 = arg1;
		return (arg0 <= arg4) && (arg4 <= arg2);
	}
	slope = (arg7 - arg5) / intercept;
	intercept = arg5 - slope * arg4;
	hit = (arg1 - intercept) / slope;
	if (arg4 <= arg6) {}
	if (arg5 <= hit) {}
	*arg8 = hit;
	*arg9 = arg1;
	return (arg0 <= hit) && (hit <= arg2);
}

void func_8010F218_11E1C8(void) {
	VehicleInstance *vehicle;

	vehicle = D_80052B34;
	if (!(vehicleTypes[vehicle->typeIndex].typeFlags & 0x10000000) || (vehicle->typeIndex == VEHICLE_ADAM)) {
		if ((gameplayMode != GAMEPLAY_MODE_UNKB) && (gameplayMode != GAMEPLAY_MODE_LEVEL_START_CUTSCENE)) {
			if ((currentLevel == LEVEL_COMET) && (drowningCounter < 0xC8)) {
				drowningCounter = 0xC8;
			}

			if (drowningCounter < 0) {
				drowningCounter = 0;
			}
			if (drowningCounter >= 0xC9) {
				drowningCounter = 0xC8;
			}

			drowningCounter++;

			if (vehicle->typeIndex == VEHICLE_ADAM) {
				if (drowningCounter == 0xC8) {
					QueueMessage(5);
					vehicle = D_80052B34;
				}
			} else if (drowningCounter < 0xC8) {
				drowningCounter = 0xC8;
			}

			if (drowningCounter >= 0xC9) {
				if (currentLevel != LEVEL_COMET) {
					func_80123E90_132E40(vehicle, 8);
					vehicle = D_80052B34;
				}

				if (currentLevel == LEVEL_COMET) {
					func_801371B8_146168(vehicle, 0xFE, vehicle->positionX, D_80222A72, vehicle->positionZ, 0.5f);
					vehicle = D_80052B34;
				}

				if (vehicle->typeIndex == VEHICLE_ADAM) {
					CreateWaterDropletsEffect(5, 0x28, 5, vehicle->positionX, vehicle->positionY, vehicle->positionZ);

					if (currentLevel == LEVEL_COMET) {
						if (!(D_80052A8C & 7)) {
							vehicle = D_80052B34;
							func_800DEA08_ED9B8(vehicle->positionX, vehicle->positionY, vehicle->positionZ, 0x1E, 4, 2,
												0x1E, 0xC8, 0xFF, 0xD2, 0xAA);
						}
						func_80123E90_132E40(D_80052B34, 8);
					}

					vehicle = D_80052B34;
				} else if (currentLevel == LEVEL_COMET) {
					if (!(D_80052A8C & 7)) {
						func_800DEA08_ED9B8(vehicle->positionX, vehicle->positionY + 0x32, vehicle->positionZ, 0xC8, 4, 4, 0x28,
											0xC8, 0xFF, 0xD2, 0xAA);
						vehicle = D_80052B34;
					}
					func_80123E90_132E40(vehicle, 0x28);
					vehicle = D_80052B34;
				}
			}

			if (D_80159320 & 0x20000) {
				if (vehicle == NULL) {
					func_80123E90_132E40(vehicle, 4);
					vehicle = D_80052B34;
				}

				if (drowningCounter >= 0xC9) {
					func_80123E90_132E40(vehicle, 8);
					vehicle = D_80052B34;
				}
			}

			if (vehicle->hitPoints <= 0) {
				D_80157A38 = 3;
				vehicle->targetSurfaceClearance -= 5;
				vehicle = D_80052B34;
				if (vehicle->targetSurfaceClearance < 0x32) {
					vehicle->targetSurfaceClearance = 0x32;
				}
			}

			D_8013FD84_14ED34 = 0x28;
		}
	}
}

int func_8010F72C_11E6DC(s16 arg0, s16 arg1, s16 arg2, s16 arg3) {
	s32 idx;
	BuildingInstance *building;
	s32 selected;

	idx = (s16)FindActiveBuildingAtTile((s8)(arg0 >> 8), (s8)(arg2 >> 8));
	if (idx == -1) {
		return 0;
	}

	building = &buildingInstances[idx];
	if ((building->buildingType != 0x1F) && (building->buildingType != D_8015EA28)) {
		return 0;
	}

	if ((arg1 + arg3) < building->yCoord) {
		return 0;
	}

	if ((u8)(building->packedFlags & 1)) {
		selected = arg0;
	} else {
		selected = arg2;
	}
	arg0 = (selected & 0xFF) >> 2;
	return (arg0 < 9) || (arg0 >= 0x38);
}

void func_8010F834_11E7E4(VehicleInstance *arg0, s32 arg1, s32 arg2, s32 arg3) {
	f32 x;
	f32 y;
	f32 z;
	f32 length;

	x = arg0->positionX - arg1;
	y = arg0->positionY - arg2;
	z = arg0->positionZ - arg3;
	length = sqrtf(x * x + y * y + z * z);
	if (length != 0.0f) {
		x /= length;
		y /= length;
		z /= length;
		if (!(arg0->flags & VEHICLE_FLAG_AIRBORNE)) {
			y = 0.0f;
		} else if (y > 0.0f) {
			y *= 2;
		}
		arg0->incrementX = 0.0f;
		arg0->incrementY = 0.0f;
		arg0->incrementZ = 0.0f;
		func_80102D00_111CB0(arg0, x * 10.0f, y * 10.0f, z * 10.0f);
	}
}

void func_8010F93C_11E8EC(VehicleInstance *arg0, Unk80052B40 *arg1) {
	func_8010F834_11E7E4(arg0, arg1->unk0, arg1->unk2, arg1->unk4);
}

void func_8010F96C_11E91C(VehicleInstance *arg0, Vec3i *arg1)
{
  Vec3i *temp = arg1;
  func_8010F834_11E7E4(arg0, arg1->x >> 16, temp->y >> 16, temp->z >> 16);
}

void func_8010F9B4_11E964(VehicleInstance *arg0, s32 arg1) {
	s32 var_s0;
	s32 var_a2;
	s32 var_a3;
	Unk80259D90 *entry;

	if (arg1 == -1) {
		var_s0 = arg0->positionX + 1;
		var_a2 = arg0->positionY;
		var_a3 = arg0->positionZ;
	} else {
		entry = &D_80259D90[arg1];
		if (entry->unk0 >= 0xE) {
			var_s0 = (entry->unk40 + entry->unk20) / 2;
			var_a2 = (entry->unk42 + entry->unk22) / 2;
			var_a3 = (entry->unk44 + entry->unk24) / 2;
		} else {
			var_s0 = entry->unk4;
			var_a3 = entry->unk6;
			var_a2 = GetTerrainHeightFixed(var_s0, var_a3) >> 8;
		}
	}
	func_8010F834_11E7E4(arg0, var_s0, var_a2, var_a3);
}

// US func_8010FABC_11EA6C
void ClearVehicleCollisionEvents(void) { D_80158FDC = 0; }

// US func_8010FAC8_11EA78
void QueueVehicleCollisionEvent(u8 arg0, s32 arg1) {
	s32 idx = D_80158FDC;
	D_80158F98[idx].unk0 = arg0;
	D_80158FDC = idx + 1;
	D_80158F98[idx].unk4 = arg1;
}

// US func_8010FAFC_11EAAC
s32 ProcessVehicleCollisionEvents(VehicleInstance *arg0) {
	Unk80158F98 *entry;
	s32 i;
	s32 ret;
	f64 scale;
	f64 twenty;
	f64 half;
	VehicleType *vtype;
	AlienType *atype;
	s32 speed;

	entry = D_80158F98;
	i = D_80158FDC;
	ret = 0;
	if (i--) {
		half = 0.5;
		twenty = 20.0;
		scale = 3000.0;
		atype = alienTypes;
		vtype = vehicleTypes;

		do {
			switch (entry->unk0) {
				case 1: {
					speed = entry->unk4;
					if (speed != 0) {
						func_8010F93C_11E8EC(arg0, (Unk80052B40 *)speed);
					}
					break;
				}

				case 10: {
					speed = entry->unk4;
					if (speed != 0) {
						func_8010F834_11E7E4(arg0, ((EntityInstance *)speed)->posX, ((EntityInstance *)speed)->posY, ((EntityInstance *)speed)->posZ);
					}
					break;
				}

				case 11: {
					speed = entry->unk4;
					if (speed != 0) {
						func_8010F96C_11E91C(arg0, (Vec3i *)speed);
					}
					break;
				}

				case 12: {
					speed = entry->unk4;
					if (speed != 0) {
						func_8010F9B4_11E964(arg0, speed);
					}
					break;
				}

				case 2:
					arg0->flags &= ~entry->unk4;
					break;

				case 3:
					arg0->flags |= entry->unk4;
					break;

				case 4:
					arg0->flags |= VEHICLE_FLAG_ON_BUILDING;
					arg0->flags &= ~VEHICLE_FLAG_AIRBORNE;
					SetVehiclePositionY(arg0, (f32)entry->unk4);
					if (arg0->incrementY < 0.0f) {
						arg0->incrementY = 0.0f;
					}
					if (currentLevel != LEVEL_SIBERIA) {
						break;
					}
					if (arg0->typeIndex != VEHICLE_SIBERIA_SCUD_MISSILE) {
						break;
					}
					func_800FDB58_10CB08(arg0);
					ret = 1;
					break;

				case 5:
					arg0->flags &= ~VEHICLE_FLAG_ON_BUILDING;
					D_80159320 |= 0x200000;
					break;

				case 6:
					SetVehiclePositionY(arg0, (f32)entry->unk4);
					arg0->incrementY = 0.0f;
					if (currentLevel != LEVEL_SIBERIA) {
						break;
					}
					if (arg0->typeIndex != VEHICLE_SIBERIA_SCUD_MISSILE) {
						break;
					}
					func_800FDB58_10CB08(arg0);
					ret = 1;
					break;

				case 7: {
					AlienInstance *other;
					s32 weight;
					f32 speedF;

					speedF = GetVehicleGroundSpeed(arg0);
					speed = (s32)((f64)((f32)(vtype[arg0->typeIndex].mass >= 0x1771 ? vtype[arg0->typeIndex].mass : 0x1770) * speedF) / scale);
					other = (AlienInstance *)entry->unk4;

					if ((twenty < (f64)GetVehicleGroundSpeed(arg0)) && (atype[other->typeIndex].mass < 0x7D1)) {
						func_80088154_97104((EntityInstance *)entry->unk4, speed, func_800FB160_10A110(arg0));
					}

					func_80083EF4_92EA4(other, arg0, (s16)(vtype[arg0->typeIndex].mass * arg0->speed), arg0->direction);
					if (D_800475F0 >= 0x33) {
						func_80083EF4_92EA4((AlienInstance *)entry->unk4, arg0, -0x63C0, (s16)-((AlienInstance *)entry->unk4)->direction);
					}

					if (((AlienInstance *)entry->unk4)->typeIndex >= ALIEN_FIRST_COMBAT_TYPE) {
						SetVehicleForwardSpeed(arg0, (f32)((f64)arg0->forwardSpeed * half));
						GetVehicleGroundSpeed(arg0);
						weight = atype[other->typeIndex].mass;
						if (weight >= 0x1771) {
							break;
						}
					}
					break;
				}

				case 8:
					break;

				case 9:
					func_80088154_97104((EntityInstance *)entry->unk4, 0x7FFE, arg0->facing);
					break;
			}

			entry++;
		} while (i--);
	}

	return ret;
}

s32 func_8010FF84_11EF34(VehicleInstance *arg0, s32 arg1)
{
	AlienInstance *alien;
	s32 i;
	s32 *noLog;
	AlienType *type;
	/* Only aliens with ALIEN_FLAG_ACTIVATION_PENDING or ALIEN_FLAG_IN_ACTIVE_LIST pass the test
	 * below, and those are all in D_8014D510, so the others are skipped without reading them
	 * while no alien has been added to the list since the scan started. */
	u32 listed[8];
	u32 activations = alienActivationCount;
	u32 k;

	for (k = 0; k < 8; k++) {
		listed[k] = 0;
	}
	for (k = 0; k < D_8014ECCC; k++) {
		listed[D_8014D510[k] >> 5] |= 1U << (D_8014D510[k] & 31);
	}
	i = 0xFF;
	noLog = &arg1;
	while (i--)
	{
		if (!(listed[i >> 5] & (1U << (i & 31))) && alienActivationCount == activations) {
			continue;
		}
		alien = &alienInstances[i];
		if (alien->flags & (ALIEN_FLAG_ACTIVATION_PENDING | ALIEN_FLAG_IN_ACTIVE_LIST) &&
			(((!(alien->flags & ALIEN_FLAG_DEAD)) || (alien->typeIndex == ALIEN_PROCESSOR)) || (alien->typeIndex == ALIEN_BOSS)))
		{
			type = &alienTypes[alien->typeIndex];
			if ((type->flags & 8) &&
				(func_8007E608_8D5B8(alien, arg0)) &&
				(func_8010E684_11D634(arg0, alien)))
			{
				if ((alien->typeIndex < ALIEN_FIRST_COMBAT_TYPE) || (alien->typeIndex == ALIEN_MENTAL_HCU))
				{
					if (!arg1)
					{
						func_80080D98_8FD48((alien - alienInstances), (u8)(arg0 - vehicleInstances));
					}
				}
				else
				{
					if (!arg1)
					{
						QueueVehicleCollisionEvent(7, (s32)alien);
					}
					if (!(arg0->flags & VEHICLE_FLAG_AIRBORNE))
					{
						return VEHICLE_COLLISION_BLOCKED;
					}
					if (!arg1)
					{
						QueueVehicleCollisionEvent(1, (s32)alien);
					}
					return VEHICLE_COLLISION_AIRBORNE_ALIEN;
				}
			}
		}
	}

	return VEHICLE_COLLISION_NONE;
}

// Push player away from shield wall
// Skipping call lets player go through shield walls
s32 func_80110144_11F0F4(VehicleInstance *arg0, s32 arg1) {
	s16 temp_v0;
	s32 var_s4;
	s32 var_v0;
	s32 i;

	i = 4;
	while (i--) {
		var_s4 = IsPositionOutsideCurrentStageShieldWall((s32) (vehicleCornerOffsetX[i] + arg0->realXPosition), (s32) (vehicleCornerOffsetZ[i] + arg0->realZPosition), 0);
		if ((var_s4 != 0) &&
			(func_800BD688_CC638((s16) (s32) (vehicleCornerOffsetX[i] + arg0->realXPosition), (s16) (s32) arg0->realYPosition, (s16) (s32) (vehicleCornerOffsetZ[i] + arg0->realZPosition), arg0) != 0)) {
			if (arg1 == 0) {
				temp_v0 = GetShieldWallPushbackAngle((s32) (vehicleCornerOffsetX[i] + arg0->realXPosition), (s32) (vehicleCornerOffsetZ[i] + arg0->realZPosition), 0, var_s4);
				if ((temp_v0 == 0x4000) || (temp_v0 == -0x4000)) {
					var_s4 = 1;
					if (temp_v0 == 0x4000) {
						var_v0 = 0x32;
					} else {
						var_v0 = -0x32;
					}
					arg0->incrementX += (f32) var_v0;
				} else {
					var_s4 = 0;
					if (temp_v0 != 0) {
						var_v0 = 0x32;
					} else {
						var_v0 = -0x32;
					}
					// Setting this value causes the pushback
					arg0->incrementZ += (f32) var_v0;
				}

				if ((arg0 == D_80052B34) && (D_80158F80 == 0)) {
					D_80158F80 = 6;
					CreateShieldWallRippleEffect((s16) (s32) (vehicleCornerOffsetX[i] + arg0->realXPosition), (s16) (arg0->positionY + 0x2D), (s16) (s32) (vehicleCornerOffsetZ[i] + arg0->realZPosition), var_s4, 0x78);
					func_800EBD5C_FAD0C((s16) (s32) temp_v0);
				}
			}

			return VEHICLE_COLLISION_SHIELD_WALL;
		}
	}

	return VEHICLE_COLLISION_NONE;
}

void func_801103B4_11F364(VehicleInstance *arg0, VehicleType *arg1) {
	PowerupItem *entry;
	s32 i;

	if (arg0 == D_80052B34) {
		entry = &powerupItems[15] + 1;
		i = 0x10;
		while (entry--, i--) {
			if (entry->powerupType != -1) {
				if ((arg0->positionY - 0xA) < entry->positionY && entry->positionY < (arg0->positionY + arg1->height + 0xA) && func_8010DC00_11CBB0(entry->positionX, entry->positionZ, 0x14) != 0) {
					if (func_800A8E18_B7DC8(entry->powerupType) != 0) {
						PlaySound2D(0xC5);
					}
					func_800CBD1C_DACCC(entry->unk10);
					entry->powerupType = -1;
				}
			}
		}
	}
}

s32 func_8011049C_11F44C(VehicleInstance *arg0, VehicleType *arg1, s32 arg2) {
	union {
		s32 unused;
		Unk8015FAD0 *volume;
	} scratch;
	s32 checkFlags;
	s32 var_s6;
	s16 maxY;
	s16 minY;
	s32 xMax;
	s32 zMax;
	s32 xMin;
	s32 zMin;
	s32 flags;
	union {
		int accumulated;
		volatile int sampled;
	} collisionFlags;
	s32 outY;

	collisionFlags.accumulated = 0;
	outY = 0;
	maxY = arg0->positionY + arg1->height;
	minY = arg0->positionY;

	var_s6 = 4;
	while (var_s6--) {
		checkFlags = func_8012DDA8_13CD58((s16) (s32) (vehicleCornerOffsetX[var_s6] + arg0->realXPosition), (s16) (s32) arg0->realYPosition,
			(s16) (s32) (vehicleCornerOffsetZ[var_s6] + arg0->realZPosition), arg1->height, arg0, arg2, &outY);
		if (checkFlags & 1) {
			if ((arg0->flags & VEHICLE_FLAG_AIRBORNE) != 0) {
				if (arg2 == 0) {
					if (!(checkFlags & 4) && (arg2 == 0)) {
						QueueVehicleCollisionEvent(0xB, scratch.unused);
					}
					return VEHICLE_COLLISION_BUILDING;
				}
			}
			if (checkFlags & 8) {
				return VEHICLE_COLLISION_BUILDING;
			}
			return VEHICLE_COLLISION_BLOCKED;
		}

		if (checkFlags & 2) {
			if (arg2 == 0) {
				QueueVehicleCollisionEvent(6, outY);
			}
		}
	}

	var_s6 = 25;
	while (var_s6--) {
		scratch.volume = &D_8015FAD0[var_s6];
		if (scratch.volume->unk2C >= 4) {
			if (((scratch.volume->unk4 >> 16) + scratch.volume->unk1C) >= minY) {
				if (maxY >= ((scratch.volume->unk4 >> 16) - scratch.volume->unk1C)) {
					xMax = (scratch.volume->unk0 >> 16) + scratch.volume->unk18;
					zMax = (scratch.volume->unk8 >> 16) + scratch.volume->unk1A;
					xMin = (scratch.volume->unk0 >> 16) - scratch.volume->unk18;
					zMin = (scratch.volume->unk8 >> 16) - scratch.volume->unk1A;

					if (func_8010CF7C_11BF2C((s16) xMax, (s16) zMax) || func_8010CF7C_11BF2C((s16) xMax, (s16) zMin) ||
						func_8010CF7C_11BF2C((s16) xMin, (s16) zMax) || func_8010CF7C_11BF2C((s16) xMin, (s16) zMin)) {
						checkFlags = func_8012DF90_13CF40(scratch.volume, arg0, arg2);
						if (checkFlags & 1) {
							if ((arg0->flags & VEHICLE_FLAG_AIRBORNE) != 0) {
								if (arg2 == 0) {
									if (!(checkFlags & 4)) {
										QueueVehicleCollisionEvent(0xB, (s32) scratch.volume);
									}
								}
							}
							collisionFlags.accumulated |= checkFlags;
						}

						if ((checkFlags & 2) && (arg2 == 0)) {
							QueueVehicleCollisionEvent(6, (scratch.volume->unk4 >> 16) + scratch.volume->unk1C);
						}
					}
				}
			}
		}
	}

	flags = collisionFlags.sampled;
	if (flags & 1) {
		if ((arg0->flags & VEHICLE_FLAG_AIRBORNE) || (flags & 8)) {
			return VEHICLE_COLLISION_BUILDING;
		}
		return VEHICLE_COLLISION_BLOCKED;
	}
	return VEHICLE_COLLISION_NONE;
}

s32 func_80110818_11F7C8(VehicleInstance *arg0, VehicleType *arg1, s32 arg2) {
	s16 sp76;
	s16 sp74;
	u8 temp_v0_2;
	s16 temp_s7;

	sp76 = func_800FAE60_109E10(arg0);
	sp74 = func_800FADF8_109DA8(sp76);

	temp_s7 = D_80158FD8;
	while (temp_s7--) {
		temp_v0_2 = D_80158E80[temp_s7];
		if (((arg0 != D_80158E64) || (temp_s7 != D_80159316)) && ((u32)temp_v0_2 != sp76) && ((currentLevel != LEVEL_JAVA) || (arg0->typeIndex != VEHICLE_ADAM) || (vehicleInstances[temp_v0_2].typeIndex != VEHICLE_JAVA_CABLE_CAR))) {
				VehicleInstance *var_s2 = &vehicleInstances[temp_v0_2];
				if ((var_s2->typeIndex != VEHICLE_ADAM) || (arg0->typeIndex != VEHICLE_JAVA_CABLE_CAR)) {
					s32 deltaX = arg0->positionX - var_s2->positionX;
					s32 deltaZ = arg0->positionZ - var_s2->positionZ;
					s32 bound = vehicleTypes[var_s2->typeIndex].collisionRadius + arg1->collisionRadius;
					s32 absX = deltaX >= 0 ? deltaX : -deltaX;
					
					if (absX < bound) {
						s32 absZ = deltaZ >= 0 ? deltaZ : -deltaZ;
						if (absZ < bound) {
							s32 var_s4;
							func_8010CA38_11B9E8(var_s2);
							var_s4 = 0;
							if ((D_80159D6C == 2) && (D_80159D70 == 2)) {
								if ((func_8007E500_8D4B0((EntityInstance *)arg0, (EntityType *)arg1, (EntityInstance *)var_s2, (EntityType *)&vehicleTypes[var_s2->typeIndex]) != 0) && (func_801073FC_1163AC(arg0, var_s2, 0, 0) != 0)) {
									var_s4 = 1;
											}
										} else {
											if (((vehicleTypes[var_s2->typeIndex].height + var_s2->positionY) >= arg0->positionY) && ((vehicleTypes[arg0->typeIndex].height + arg0->positionY) >= var_s2->positionY)) {
									if (D_80159D6C == 2) {
									if ((func_8010E040_11CFF0(arg0->positionX, arg0->positionZ, arg1->collisionRadius) != 0) && (func_801073FC_1163AC(arg0, var_s2, 0, 0) != 0)) {
											var_s4 = 1;
										}
										} else if (D_80159D70 == 2) {
										if ((func_8010DC00_11CBB0(var_s2->positionX, var_s2->positionZ, vehicleTypes[var_s2->typeIndex].collisionRadius) != 0) && (func_801073FC_1163AC(arg0, var_s2, 0, 0) != 0)) {
											var_s4 = 1;
										}
										} else {
											s32 i;
											i = 0;
											do {
											if ((func_8010D234_11C1E4((s16)(s32)(vehicleCornerOffsetX[i] + (f32)arg0->positionX), (s16)(s32)(vehicleCornerOffsetZ[i] + (f32)arg0->positionZ)) != 0) && (func_801073FC_1163AC(arg0, var_s2, (s32)vehicleCornerOffsetX[i], (s32)vehicleCornerOffsetZ[i]) != 0)) {
												var_s4 = 1; break;
											}
											i++;
										} while (i < 4);
											i = 4;
											do {
												if ((func_8010CF7C_11BF2C((s16)(s32)(vehicleCornerOffsetX[i] + (f32)var_s2->positionX), (s16)(s32)(vehicleCornerOffsetZ[i] + (f32)var_s2->positionZ)) != 0) && (func_801073FC_1163AC(arg0, var_s2, (s32)vehicleCornerOffsetX[i], (s32)vehicleCornerOffsetZ[i]) != 0)) {
													var_s4 = 1; break;
												}
												i++;
											} while (i < 8);
									}
								} else { continue; }
							}
							if (var_s4 != 0) {
								if ((currentLevel == LEVEL_SIBERIA) && (arg0->typeIndex == VEHICLE_SIBERIA_FUELSKI)) {
									s32 tempVal = vehicleTypes[var_s2->typeIndex].maxFuel << 8;
									if (var_s2->fuel < tempVal) { var_s2->fuel = tempVal; D_8014D17C++; }
								}
							if ((arg0->flags & VEHICLE_FLAG_PATH_GUIDED) && (var_s2->typeIndex == VEHICLE_ADAM)) {
									if (arg2 == 0) {
									func_80124118_1330C8(var_s2, (s16)(s32)(arg0->forwardSpeed * 10.0f));
									if (arg0->flags & VEHICLE_FLAG_AIRBORNE) { QueueVehicleCollisionEvent(1, var_s2); }
									}
									return VEHICLE_COLLISION_VEHICLE;
								}
							if ((arg0->typeIndex == VEHICLE_ADAM) && !(var_s2->flags & VEHICLE_FLAG_PATH_GUIDED)) {
									if (!(currentControllerStates[0].button & BUTTON_C_DOWN) && (D_80052A88 == 0) && (arg2 == 0)) {
									if (arg0->flags & VEHICLE_FLAG_AIRBORNE) { QueueVehicleCollisionEvent(1, var_s2); }
										return VEHICLE_COLLISION_VEHICLE;
									}
									if (arg2 != 0) { return VEHICLE_COLLISION_VEHICLE; }
					if (func_80076088_85038(vehicleLockCategory[D_80158E80[temp_s7]]) == 0) {
						if (vehicleLockCategory[D_80158E80[temp_s7]] == 3) { QueueMessage(0xD6); return VEHICLE_COLLISION_VEHICLE; }
										if (((currentLevel != LEVEL_GREECE) || (var_s2->typeIndex != VEHICLE_GREECE_SAPWORTH_CAMEL_STATIC)) && ((currentLevel != LEVEL_SIBERIA) || (var_s2->typeIndex != VEHICLE_SIBERIA_FREIGHT)) && (var_s2->typeIndex != VEHICLE_ALPHA_I)) {
											QueueMessage(0x12);
										}
										return VEHICLE_COLLISION_VEHICLE;
									}
									if (D_80159300 != 0) { return VEHICLE_COLLISION_VEHICLE; }
					if (IsShieldActive(2, D_80158E80[temp_s7]) != 0) { return VEHICLE_COLLISION_VEHICLE; }
									D_80158E68[0] = arg0->positionX;
									D_80158E68[1] = arg0->positionZ;
									D_80158E70[0] = 0xC8;
									D_80158E70[1] = 0xC8;
									D_80158E70[2] = 0xC8;
					func_800EBE74_FAE24(0, D_80158E80[temp_s7], sp74, D_80052B34);
									D_80159300 = 0x18;
									D_80052A88 = 0;
									return VEHICLE_COLLISION_NONE;
								}
							if ((arg0->flags & VEHICLE_FLAG_AIRBORNE) && (arg2 == 0)) { QueueVehicleCollisionEvent(1, var_s2); }
							D_80159320 |= 0x20000000;
							D_80158E7C = var_s2;
								return VEHICLE_COLLISION_BLOCKED;
							}
							if ((var_s2->typeIndex == VEHICLE_ADAM) || (arg0->typeIndex == VEHICLE_ADAM)) { D_80052A88 = 0; }
					}}
			}
			}
			}
	return VEHICLE_COLLISION_NONE;
}

/* IDO counts these cold reads when allocating registers, then removes their
 * empty checks. Keep the height snapshot separate from the bridge coordinates.
 * Arguments must be side-effect-free signed height locals. */
#define IDO_HEIGHT_READ4(value) if (value) {} if (value) {} if (value) {} if (value) {}
#define IDO_HEIGHT_READ16(value) IDO_HEIGHT_READ4(value) IDO_HEIGHT_READ4(value) IDO_HEIGHT_READ4(value) IDO_HEIGHT_READ4(value)
#define IDO_HEIGHT_COLD_SPAN(value) do { IDO_HEIGHT_READ16(value) IDO_HEIGHT_READ16(value) IDO_HEIGHT_READ16(value) IDO_HEIGHT_READ16(value) } while (0)
#define IDO_SIGNED_HEIGHT_READS(value) \
	((value) + (value) + (value) + (value) + (value) + (value) + (value) + \
	 (value) + (value) + (value) + (value) + (value) + (value) + (value) + \
	 (value) + (value) + (value) + (value) + (value) + (value) + (value))

// Mod: whether a corner of the vehicle the player is driving is at the end it's moving away from. Steep ground under these
// corners doesn't block it: the other end is already past the slope, as when it drives off a bridge over a steep bank, or
// turns at the bottom of a hill and its back swings up the slope. Before, it got stuck there.
static s32 IsTrailingPlayerVehicleCorner(VehicleInstance *arg0, s32 corner) {
	f32 ahead;

	if ((arg0 != D_80052B34) || (arg0->typeIndex == VEHICLE_ADAM)) {
		return 0;
	}
	ahead = (vehicleCornerOffsetX[corner] * coss(arg0->facing)) + (vehicleCornerOffsetZ[corner] * sins(arg0->facing));
	return (ahead * arg0->forwardSpeed) < 0.0f;
}

// US func_80110FB4_11FF64
s32 CheckVehicleCollision(VehicleInstance *arg0, s32 isRetest) {
	f64 var_f0;
	VehicleType *vehicleType;
	s16 spDA;
	s16 spD8;
	s16 spD6;
	union { u16 raw[1]; s16 signedValue; } topHeight;
	s16 spD2;
	s16 spD0;
	s16 spCE;
	s16 spCC;
	s16 spCA;
	s16 spC8;
	BuildingCollisionVolume *spawn;
	s32 spC0;
	s32 foundSurface;
	s32 foundBlocking;
	s32 minX;
	s32 maxX;
	s32 maxZ;
	s32 minZ;
	s32 gridX;
	u32 j;
	s32 bestY;
	f32 sp98;
	f32 sp94;
	Unk80259D90 *entry;
	f32 *xPoint;
	f32 *zPoint;
	s32 i;
	s32 bestX;
	s32 sp7C;
	BuildingInstance *building;
	BuildingType *buildingType;
	s32 sp70;
	s32 height;

	isRetest = (&isRetest)[0];
	func_800FAE60_109E10(arg0);
	vehicleType = &vehicleTypes[arg0->typeIndex];
	D_80159320 &= 0xDFFFFFFF;

	if (currentLevel == LEVEL_JAVA) {
		if (arg0->typeIndex == VEHICLE_JAVA_CABLE_CAR) {
			return VEHICLE_COLLISION_NONE;
		}
	}

	UpdateVehicleCornerOffsets(arg0);
	height = vehicleType->height;
	spD2 = arg0->positionY;
	topHeight.raw[0] = arg0->positionY + (height & 0xFFFF);

	if (isRetest == 0) {
		func_801103B4_11F364(arg0, vehicleType);
	}

	bestY = func_8011049C_11F44C(arg0, vehicleType, isRetest);
	if (bestY != 0) {
		return bestY;
	}

	j = 7;
	if (currentLevel == LEVEL_GREECE) {
		UnkF9230Func8010065CEntry *strip = &D_80158B90[7];

		do {
			if ((strip->unk6 != -0x8000) && (((s16)topHeight.raw[0]) >= strip->unk2) && (strip->unk6 >= spD2) && (func_8010CF7C_11BF2C(strip->unk0, strip->unk4) != 0)) {
				if (isRetest == 0) {
					SetVehicleForwardSpeed(arg0, (f32) (arg0->speed >> 1));
					arg0->incrementX = arg0->incrementX / 2;
					arg0->incrementZ = arg0->incrementZ / 2;
				}
				return VEHICLE_COLLISION_BUILDING;
			}
			strip--;
		} while (j--);
	}

	foundBlocking = 0;
	foundSurface = 0;
	minZ = 0x7FFF;
	minX = 0x7FFF;
	maxZ = -0x8000;
	maxX = -0x8000;

	{
		xPoint = vehicleCornerOffsetX;
		zPoint = vehicleCornerOffsetZ;
		do {
			bestY = *xPoint + arg0->positionX;
			if (minX >= bestY) minX = bestY;
			if (bestY >= maxX) maxX = bestY;
			bestY = *zPoint + arg0->positionZ;
			if (minZ >= bestY) minZ = bestY;
			if (bestY >= maxZ) maxZ = bestY;
			zPoint++;
			xPoint++;
		} while (zPoint < &vehicleCornerOffsetZ[4]);
	}

	minZ &= ~0x7F; minX &= ~0x7F;
	minX |= 0x40; minZ |= 0x40;
	gridX = minX;

	while (gridX < maxX + 0x80) {
		i = minZ;
		while (i < maxZ + 0x80) {
			bestY = func_80078B58_87B08(gridX, (s16) i);

			if (bestY > 0) {

				if (((func_800F9D24_108CD4((s16)gridX, (s16) i) + ((TerrainCollisionRow *)D_8013BB8C_14AB3C)[currentLevel].values[bestY - 16]) >= arg0->positionY) && (func_8010DC00_11CBB0(gridX, i, ((TerrainCollisionRow *)D_8013BC2C_14ABDC)[currentLevel].values[bestY - 16]) != 0)) {
					bestY = func_8010B804_11A7B4(bestY, arg0, gridX, (s16) i);
					foundSurface = 1;
					if (bestY == 0) {
						if (isRetest == 0) {
							QueueVehicleCollisionEvent(0xC, func_80078BC8_87B78(gridX, (s16) i));
						}
					} else {
						foundBlocking = 1;
					}
				}
			}
			i += 0x80;
		}
		gridX += 0x80;
	}

	if (foundSurface != 0) {
		if (foundBlocking == 0) {
			return VEHICLE_COLLISION_BLOCKED;
		}
		return VEHICLE_COLLISION_SMASHED_TERRAIN_OBJECT;
	}

	if ((currentLevel != LEVEL_AMERICA) || (arg0->typeIndex != VEHICLE_AMERICA_ALIEN_TANK)) {
		s16 cornerX = cornerOffsetsVehicle->positionX;
		s16 cornerZ = cornerOffsetsVehicle->positionZ;
		s32 reach = (D_80159D64->collisionRadius * 2) + 0x200;

		RefreshSceneryList();
		for (gridX = 0; gridX < sceneryListCount; gridX++) {
			s32 dx;
			s32 dz;

			entry = &D_80259D90[sceneryList[gridX]];
			/* func_8010EA54_11DA04's distance rejection, tested before the tile lookup. Both are
			 * free of side effects, and a rejected entry would fail that call anyway. */
			dx = (s16)(((entry->unk20 - entry->unk40) >> 1) + entry->unk20) - cornerX;
			dz = (s16)(((entry->unk24 - entry->unk44) >> 1) + entry->unk24) - cornerZ;
			if (dx < 0) {
				dx = -dx;
			}
			if (dz < 0) {
				dz = -dz;
			}
			if ((dz + dx) >= reach) {
				continue;
			}
			if ((func_80078B58_87B08(entry->unk4, entry->unk6) != 0) &&
				(func_8010EA54_11DA04(entry->unk20, entry->unk24, entry->unk40, entry->unk44, &spD6) != 0) &&
				(((spD6 + entry->unk12) - entry->unk22) >= spD2)) {
				if (func_8010B970_11A920((u8 *) entry, arg0) != 0) {
					return VEHICLE_COLLISION_SMASHED_OBJECT;
				}
				if (isRetest == 0) {
					QueueVehicleCollisionEvent(0xC, func_80078BC8_87B78(entry->unk4, entry->unk6));
				}
				return VEHICLE_COLLISION_BLOCKED;
			}
		}
	}

	if (!(vehicleTypes[arg0->typeIndex].typeFlags & 0x20000000)) {
		if (currentLevel == LEVEL_GREECE) {
			gridX = 3;
			xPoint = &vehicleCornerOffsetX[3]; zPoint = &vehicleCornerOffsetZ[3];
		do {
				if (func_8010F72C_11E6DC((s16) (s32) (*xPoint + arg0->realXPosition), (s16) (s32) arg0->realYPosition,
										(s16) (s32) (*zPoint + arg0->realZPosition), vehicleType->height) != 0) {
					return VEHICLE_COLLISION_BLOCKED;
				}
			
			xPoint--;
			zPoint--;
		} while (gridX--);
		}
	}

	building = &buildingInstances[func_80117508_1264B8((s16) (arg0->positionZ - 0x400)) - 1];
	while (1) {
		building++; if (((building - buildingInstances) >= 0xFF) || (arg0->positionZ < (building->zCoord - 0x400))) {
			break;
		}

		if ((building->statusFlags & 1) && !(building->statusFlags & 0x20000)) {
			buildingType = &buildingTypes[building->buildingType];
			spawn = bcPoints;
			spawn = &spawn[buildingType->collisionVolumeIndex];

			j = buildingType->collisionVolumeCount;
			if (j--) {
				height = topHeight.signedValue;
			do {
				spD8 = building->yCoord + spawn->unk8;
				spD6 = building->yCoord + spawn->unkA;
				spCA = spawn->unk4;
				spC8 = spawn->unk6;
				func_80116554_125504((s16) (building->packedFlags & 3), &spCA, &spC8);
				spCA += building->xCoord;
				spC8 += building->zCoord;

				if ((((height >= spD8) && (spD6 >= height)) || ((spD2 >= spD8) && (spD6 >= spD2)) || ((spD8 >= spD2) && (height >= spD8)) ||
					 ((spD6 >= spD2) && (height >= spD6))) &&
					(func_8010CF7C_11BF2C(spCA, spC8) != 0)) {
					if (isRetest == 0) {
						if ((arg0->flags & VEHICLE_FLAG_AIRBORNE) && !(vehicleType->typeFlags & 0x20000000)) {
							QueueVehicleCollisionEvent(0xA, (s32) building);
						}
						SetVehicleForwardSpeed(arg0, (f32) (arg0->speed >> 1));
						arg0->incrementX = arg0->incrementX / 2;
						arg0->incrementZ = arg0->incrementZ / 2;
						if ((currentLevel == LEVEL_SIBERIA) && (arg0->typeIndex == VEHICLE_SIBERIA_DOZER) && (arg0->speed >= 0xB) && !(((u32) building->packedFlags >> 0xC) & 0x1000) &&
							((buildingType->halfDepth * buildingType->halfWidth) < 0x10000)) {
							DestroyBuilding((u8)(building - buildingInstances));
						}
					}
					IDO_HEIGHT_COLD_SPAN(height); return VEHICLE_COLLISION_BUILDING;
				}
				height = topHeight.signedValue; spawn--;
			} while (j--);
			}
		}
	}

	bestY = -1;
	spC0 = 0;
	do {
	if ((D_80159260 != 0) && (D_80159262 == 0) && (arg0 == D_80052B34)) {
		continue;
	}

	if ((arg0->typeIndex == VEHICLE_ADAM) || (vehicleTypes[arg0->typeIndex].typeFlags & 0x20000000)) {
		func_8011DE60_12CE10(1);
	}

	xPoint = &vehicleCornerOffsetX[3]; zPoint = &vehicleCornerOffsetZ[3];
	gridX = 3;
	do {
		bestX = (s32) (*xPoint + (f32) arg0->positionX);
		sp7C = (s32) (*zPoint + (f32) arg0->positionZ);
		if ((GetSurfaceHeightsAt((s16) bestX, (s16) sp7C, &spDA, &spD8, &spD6) != -1) && (spDA < spD6) && (spD6 >= bestY)) {
			bestY = spD6;
			spCC = spDA;
			spD0 = spD6;
			spCE = spD8;
			sp98 = (f32) bestX;
			sp94 = (f32) sp7C;
		}
	
			xPoint--;
			zPoint--;
		} while (gridX--);

	if ((GetSurfaceHeightsAt(arg0->positionX, arg0->positionZ, &spDA, &spD8, &spD6) != -1) && (spDA < spD6) && (spD6 >= bestY)) {
		bestY = spD6;
		sp98 = (f32) arg0->positionX;
		sp94 = (f32) arg0->positionZ;
		spCC = spDA;
		spCE = spD8;
		spD0 = spD6;
	}

	if ((arg0->typeIndex == VEHICLE_ADAM) || (vehicleTypes[arg0->typeIndex].typeFlags & 0x20000000)) {
		func_8011DE60_12CE10(0);
	}

	if (bestY >= 0) {
		spC0 = 5;
		spDA = spCC;
		bestX = sp98;
		spD8 = spCE;
		spD6 = spD0;
		sp7C = sp94;
		building = &buildingInstances[FindActiveBuildingAtTile(bestX >> 8, sp7C >> 8)];
		sp70 = building->buildingType;
	}

	if (arg0->typeIndex == VEHICLE_ADAM) {
		if (spC0 == 0) {
			if (isRetest == 0) {
				QueueVehicleCollisionEvent(2, 0x80C);
			}
			continue;
		}
		if (((s16)topHeight.raw[0]) < spD8) {
			if (isRetest == 0) {
				QueueVehicleCollisionEvent(3, 8);
			}
			continue;
		}
		if ((spD6 + 0x14) < spD2) {
			if (isRetest == 0) {
				QueueVehicleCollisionEvent(2, 0x808);
			}
			continue;
		}
		if ((arg0->flags & VEHICLE_FLAG_AIRBORNE) && ((f32) (spD6 - 0x20) <= vehiclePrevY) && (spD6 >= spD2)) {
			if (isRetest == 0) {
				QueueVehicleCollisionEvent(4, spD6);
			}
			continue;
		}
		if ((arg0->flags & VEHICLE_FLAG_AIRBORNE) && (spD6 >= spD2) && (spD8 < ((s16)topHeight.raw[0]))) {
			if (isRetest == 0) {
				QueueVehicleCollisionEvent(5, 0);
				QueueVehicleCollisionEvent(0xA, (s32) building);
			}
			return VEHICLE_COLLISION_BUILDING;
		}
		if (!(arg0->flags & VEHICLE_FLAG_AIRBORNE) || (arg0->flags & VEHICLE_FLAG_ON_BUILDING) || (waterLevel >= arg0->positionY)) {
			if ((spDA < spD6) && !(arg0->flags & VEHICLE_FLAG_ON_BUILDING) && !(arg0->flags & VEHICLE_FLAG_UNDER_BUILDING) && ((spD6 - spD2) < 0x20) &&
				(func_801081AC_11715C(arg0->positionX, arg0->positionZ) != 0)) {
				if (isRetest == 0) {
					QueueVehicleCollisionEvent(3, 0x800);
					QueueVehicleCollisionEvent(2, 2);
					QueueVehicleCollisionEvent(6, spD6);
				}
			} else {
				if ((spD2 < spD6) && ((spD6 - spD2) >= 0x20) && (arg0->flags & VEHICLE_FLAG_ON_BUILDING)) {
					return VEHICLE_COLLISION_BUILDING_LEDGE;
				}
				if ((spD2 < spD6) && ((spD2 + 0x20) >= spD6) && (arg0->flags & VEHICLE_FLAG_ON_BUILDING)) {
					if (isRetest == 0) {
						QueueVehicleCollisionEvent(6, spD6);
					}
					continue;
				}
				if ((spDA < spD6) && !(arg0->flags & VEHICLE_FLAG_ON_BUILDING) && !(arg0->flags & VEHICLE_FLAG_UNDER_BUILDING) && ((spD6 - spD2) < 0x20) &&
					(func_801081AC_11715C(arg0->positionX, arg0->positionZ) == 0)) {
					if (isRetest == 0) {
						QueueVehicleCollisionEvent(3, 4);
						QueueVehicleCollisionEvent(2, 2);
						QueueVehicleCollisionEvent(6, spD6);
					}
				} else {
					if (((spD8 < ((s16)topHeight.raw[0])) && (((s16)topHeight.raw[0]) < spD6)) || ((spD8 < spD2) && (((s16)topHeight.raw[0]) < spD6)) || ((spD2 < spD8) && (spD8 < ((s16)topHeight.raw[0]))) ||
						((spD2 < spD6) && (spD6 < ((s16)topHeight.raw[0])))) {
						return VEHICLE_COLLISION_BUILDING_LEDGE;
					}

				}
			}
		}
		continue;
	}

	if (spC0 == 0) {
		if (isRetest == 0) {
			QueueVehicleCollisionEvent(2, 0x80C);
		}
		continue;
	}
	if (IDO_SIGNED_HEIGHT_READS(spD2)) {} if (((s16)(u16)topHeight.signedValue) < spD8) {
		if (isRetest == 0) {
			QueueVehicleCollisionEvent(3, 8);
		}
		continue;
	}
	if ((spD6 < spD2) && (arg0->flags & VEHICLE_FLAG_AIRBORNE)) {
		if ((waterLevel < arg0->positionY) && (isRetest == 0)) {
			QueueVehicleCollisionEvent(2, 0x808);
		}
		continue;
	}
	if (arg0->flags & VEHICLE_FLAG_AIRBORNE) {
		var_f0 = 0.33;
		if ((((f64) spD6 - ((f64) vehicleType->length * var_f0)) < (f64) vehiclePrevY) && (spD6 >= spD2)) {
			if (isRetest == 0) {
				if ((arg0 == D_80052B34) && (D_801591AC == 6)) {
					return VEHICLE_COLLISION_BUILDING_LEDGE;
				}
				QueueVehicleCollisionEvent(4, spD6);
			}
			continue;
		}
	}

	var_f0 = 0.33;
	if ((arg0->flags & VEHICLE_FLAG_AIRBORNE) && !(vehicleTypes[arg0->typeIndex].typeFlags & 0x20000000) && (spD6 >= spD2) && (spD8 < ((s16)(u16)topHeight.signedValue))) {
		if (isRetest == 0) {
			QueueVehicleCollisionEvent(5, 0);
			QueueVehicleCollisionEvent(0xA, (s32) building);
		}
		return VEHICLE_COLLISION_BUILDING;
	}

	if (!(arg0->flags & VEHICLE_FLAG_AIRBORNE) || (vehicleTypes[arg0->typeIndex].typeFlags & 0x20000000) || (arg0->flags & VEHICLE_FLAG_ON_BUILDING) || (waterLevel >= arg0->positionY)) {
		if (arg0->flags & VEHICLE_FLAG_HALF_ON_BUILDING) {
			if (isRetest == 0) {
				QueueVehicleCollisionEvent(2, 2);
			}
			continue;
		}

		if ((spDA < spD6) && !(arg0->flags & VEHICLE_FLAG_ON_BUILDING) && !(arg0->flags & VEHICLE_FLAG_UNDER_BUILDING) && ((f64) (spD6 - spD2) < ((f64) vehicleType->length * var_f0)) && (gridX = func_80108138_1170E8(arg0->positionX, arg0->positionY, arg0->positionZ), var_f0 = 0.33, gridX != 0)) {
			if (isRetest == 0) {
				QueueVehicleCollisionEvent(3, 0x800);
				QueueVehicleCollisionEvent(2, 2);
			}

		} else {

			if ((spD6 >= spD2) && (sp70 != D_8015EA28)) {
				if (!(arg0->flags & VEHICLE_FLAG_AIRBORNE) && (((f64) vehicleType->length * var_f0) <= (f64) (spD6 - spD2)) && (arg0->flags & VEHICLE_FLAG_ON_BUILDING)) {
					return VEHICLE_COLLISION_BLOCKED;
				}
			}

			if ((spD6 >= spD2) && !(arg0->flags & VEHICLE_FLAG_AIRBORNE) && ((f64) spD6 <= ((f64) spD2 + ((f64) vehicleType->length * var_f0))) && (arg0->flags & VEHICLE_FLAG_ON_BUILDING)) {
			} else {
				if ((vehicleType->typeFlags & 0x20) && (spDA < spD6) && !(arg0->flags & VEHICLE_FLAG_ON_BUILDING) && !(arg0->flags & VEHICLE_FLAG_UNDER_BUILDING) &&
					((f64) (spD6 - spD2) < ((f64) vehicleType->length * var_f0)) && (func_80108138_1170E8(arg0->positionX, arg0->positionY, arg0->positionZ) == 0)) {
					if (isRetest == 0) {
						QueueVehicleCollisionEvent(3, 4);
						QueueVehicleCollisionEvent(2, 2);
					}

				} else {

					if (((((s16)(u16)topHeight.signedValue) >= spD8) && (spD6 >= ((s16)(u16)topHeight.signedValue))) || ((spD2 >= spD8) && (spD6 >= spD2)) || ((spD8 >= spD2) && (((s16)(u16)topHeight.signedValue) >= spD8)) || ((spD6 >= spD2) && (((s16)(u16)topHeight.signedValue) >= spD6))) {
						bestY = (s32)(vehicleType->height + vehiclePrevY);
						if ((spD8 >= bestY) && (spD8 < ((s16)(u16)topHeight.signedValue)) && (((s16)(u16)topHeight.signedValue) < spD6)) {
							return VEHICLE_COLLISION_BUILDING_LEDGE;
						}

						if ((isRetest == 0) && (currentLevel == LEVEL_SIBERIA) && (((arg0->typeIndex == VEHICLE_SIBERIA_DOZER) && (arg0->speed >= 0xB)) || ((arg0->typeIndex == VEHICLE_SIBERIA_LOCOMOV) && (arg0->speed >= 0x10)))) {
							building = &buildingInstances[FindActiveBuildingAtTile(bestX >> 8, sp7C >> 8)];
							buildingType = &buildingTypes[building->buildingType];

							if (!(((u32) building->packedFlags >> 0xC) & 0x1000) && (((buildingType->halfDepth * buildingType->halfWidth) < 0x10000) || (buildingType->model == &D_C0067F0))) {
								DestroyBuilding((u8)(building - buildingInstances));
							}
						}

						if (isRetest == 0) {
							SetVehicleForwardSpeed(arg0, (f32) (arg0->speed >> 1));
							arg0->incrementX = arg0->incrementX / 2;
							arg0->incrementZ = arg0->incrementZ / 2;
						}
						return VEHICLE_COLLISION_BUILDING;
					}

				}
			}

		}
		continue;
	}

	} while (0);

	gridX = func_8010FF84_11EF34(arg0, isRetest);
	if (gridX != 0) {
		return gridX;
	}

	func_8010E480_11D430();
	gridX = func_80110144_11F0F4(arg0, isRetest);
	if (gridX != 0) {
		return gridX;
	}

	if (((waterLevel >= arg0->positionY) && !(vehicleTypes[arg0->typeIndex].typeFlags & 0x20)) ||
		(!(vehicleTypes[arg0->typeIndex].typeFlags & 0x20) && !(vehicleTypes[arg0->typeIndex].typeFlags & 0x20000000) && (vehicleTypes[arg0->typeIndex].typeFlags & 0x10000000))) {
		xPoint = &vehicleCornerOffsetX[3]; zPoint = &vehicleCornerOffsetZ[3];
		gridX = 3;
		do {
			height = func_800F9D24_108CD4((s16) (s32) (*xPoint + (f32) arg0->positionX), (s16) (s32) (*zPoint + (f32) arg0->positionZ));
			if ((waterLevel < height) && (height >= spD2)) {
				return VEHICLE_COLLISION_BLOCKED;
			}
		
			xPoint--;
			zPoint--;
		} while (gridX--);
	}

	else if ((! (arg0->flags & VEHICLE_FLAG_AIRBORNE) || ((arg0->typeIndex == VEHICLE_ADAM) && (waterLevel >= arg0->positionY))) && !(arg0->flags & VEHICLE_FLAG_ON_BUILDING) && !(arg0->flags & VEHICLE_FLAG_HALF_ON_BUILDING)) {
		gridX = 3;
		xPoint = &vehicleCornerOffsetX[3]; zPoint = &vehicleCornerOffsetZ[3];
		do {
			if ((GetTerrainCellSteepness((s16) (s32) (*xPoint + arg0->realXPosition), (s16) (s32) (*zPoint + arg0->realZPosition)) >= 0xA) &&
				((GetTerrainHeightFixed((s16) (s32) (*xPoint + arg0->realXPosition), (s16) (s32) (*zPoint + arg0->realZPosition)) >> 8) >= waterLevel) &&
				(HasVehicleCornerGroundRisen(arg0, gridX) != 0) && !IsTrailingPlayerVehicleCorner(arg0, gridX)) {
				return VEHICLE_COLLISION_BLOCKED;
			}
		
			xPoint--;
			zPoint--;
		} while (gridX--);
	}

	gridX = func_80110818_11F7C8(arg0, vehicleType, isRetest);
	if (gridX != 0) {
		return gridX;
	}

	return VEHICLE_COLLISION_NONE;
}

#undef IDO_SIGNED_HEIGHT_READS
#undef IDO_HEIGHT_COLD_SPAN
#undef IDO_HEIGHT_READ16
#undef IDO_HEIGHT_READ4

// US func_8011290C_1218BC
s16 UpdateVehicleGroundTilt(VehicleInstance *arg0) {
	volatile s16 sp26;
	s16 var_v1;
	VehicleType *type;

	type = &vehicleTypes[arg0->typeIndex];
	if ((arg0->typeIndex == VEHICLE_ADAM) || (type->typeFlags & 0x20000000)) {
		func_8011DE60_12CE10(1);
	}

	if ((!(arg0->flags & VEHICLE_FLAG_ON_BUILDING) && !(arg0->flags & VEHICLE_FLAG_HALF_ON_BUILDING)) || (arg0->flags & VEHICLE_FLAG_UNDER_BUILDING)) {
		arg0->targetPitch = GetTerrainSlopeAngle(arg0, arg0->facing, type->length);
		arg0->targetRoll = GetTerrainSlopeAngle(arg0, (s16)(arg0->facing - 0x4000), type->width);
		var_v1 = GetTerrainSlopeAngleAhead(arg0, arg0->direction, type->length + arg0->speed);
	} else {
		arg0->targetPitch = GetSurfaceSlopeAngle(arg0, arg0->facing, type->length);
		arg0->targetRoll = GetSurfaceSlopeAngle(arg0, (s16)(arg0->facing - 0x4000), type->width);
		var_v1 = GetSurfaceSlopeAngle(arg0, arg0->direction, type->length);
	}

	if ((arg0->typeIndex == VEHICLE_ADAM) || (type->typeFlags & 0x20000000)) {
		sp26 = var_v1;
		func_8011DE60_12CE10(0);
		var_v1 = sp26;
	}

	return var_v1;
}

s32 func_80112A64_121A14(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
	s32 temp_t6;
	s32 temp_t7;

	temp_t6 = (s32)(arg0 - arg2) >> 2;
	temp_t7 = (s32)(arg1 - arg3) >> 2;
	return (temp_t6 * temp_t6) + (temp_t7 * temp_t7);
}

void func_80112A98_121A48(s32 centerX, s32 centerZ, s32 radius) {
	VehicleInstance *vehicle;
	Unk80259490 *spawnData;
	s32 buildingIndex;
	s16 spawnX;
	s16 spawnZ;
	s32 i;
	s32 quarterRange;
	s16 groundHeight;

	if (radius == 0) {
		/* The full reset deliberately excludes slot zero. */
		i = 127;
		do {
			vehicle = &vehicleInstances[i];
			spawnData = &vehicleStartInfos[i];
			spawnX = ((spawnData->unk0 << 8) + 0x80);
			spawnZ = ((spawnData->unk2 << 8) + 0x80);

			if (spawnData->unk6 == 0) {
				vehicle->flags &= 0xFFFF7FFF;
			} else {

				vehicle->flags |= (0x8000 | VEHICLE_FLAG_NEEDS_COLLISION);
				SetVehiclePositionX(vehicle, spawnX);
				SetVehiclePositionZ(vehicle, spawnZ);
				buildingIndex = func_8011E6FC_12D6AC(vehicle->positionX, vehicle->positionZ, &groundHeight);
				SetVehiclePositionY(vehicle, groundHeight);

				if (buildingIndex != -1) {
					vehicle->flags |= VEHICLE_FLAG_ON_BUILDING;
				}

				vehicle->direction = -spawnData->unk8 + 0x4000;
				vehicle->facing = -spawnData->unk8 + 0x4000;
				vehicle->fuel = ((f32)(vehicleTypes[spawnData->unk6].maxFuel << 8) * ((f32)spawnData->unkA / 100.0));

				vehicle->hitPoints = ((f32)(u32)vehicleTypes[vehicle->typeIndex].hitPoints * ((f32)spawnData->unk10 / 100.0));
			}

		} while (i-- > 1);
	} else {

		i = D_80158FD8;
		if (i-- > 0) {

			do {
				vehicle = &vehicleInstances[D_80158E80[i]];

				if (vehicle != D_80052B34) {
					quarterRange = radius >> 2;

					if (func_80112A64_121A14(centerX, centerZ, vehicle->positionX, vehicle->positionZ) < (quarterRange * quarterRange)) {
						spawnData = &vehicleStartInfos[vehicle->spawnIndexAndPathState & 0x3F];
						spawnX = ((spawnData->unk0 << 8) + 0x80);
						spawnZ = ((spawnData->unk2 << 8) + 0x80);

						if (spawnData->unk6 == 0) {
							vehicle->flags &= 0xFFFF7FFF;
						} else {
							VehicleInstance *vehicleByI = &vehicleInstances[i];

							vehicle->flags |= (0x8000 | VEHICLE_FLAG_NEEDS_COLLISION);
							SetVehiclePositionX(vehicle, spawnX);
							SetVehiclePositionZ(vehicle, spawnZ);
							buildingIndex = func_8011E6FC_12D6AC(vehicle->positionX, vehicle->positionZ, &groundHeight);
							SetVehiclePositionY(vehicle, groundHeight);

							if (buildingIndex != -1) {
								vehicle->flags |= VEHICLE_FLAG_ON_BUILDING;
							}

							vehicle->direction = -spawnData->unk8 + 0x4000;
							vehicle->facing = -spawnData->unk8 + 0x4000;
							vehicle->fuel = ((f32)(vehicleTypes[spawnData->unk6].maxFuel << 8) * ((f32)spawnData->unkA / 100.0));

							vehicle->hitPoints = ((f32)(u32)vehicleTypes[vehicleByI->typeIndex].hitPoints * ((f32)spawnData->unk10 / 100.0));
						}
					}
				}

			} while (i-- > 0);
		}
	}

	func_800FAC90_109C40();
	func_800FAD10_109CC0();
}

static u32 vehicleSurfaceMasks[4];

static s32 vehicleTerrainCanDamage(void) {
	s32 level = currentLevel - 1;
	s32 i;
	u32 mask, surface;

	if (gameplayMode == GAMEPLAY_MODE_UNKB) return 0;
	if ((u32)level >= 4 || D_8003E3A0_3EFA0.unk8 == 0x1F5) return 1;
	mask = vehicleSurfaceMasks[level];
	if (!mask) {
		mask = 1; /* The no-material tile selects surface zero. */
		for (i = 0; i < 256; i++) {
			surface = D_8003E460_3F060[level * 192 + i];
			if (surface >= 29) return 1;
			mask |= 1U << surface;
		}
		vehicleSurfaceMasks[level] = mask;
	}
	/* Surface properties are editable, even while a level is loaded. */
	for (i = 0; mask; i++, mask >>= 1) {
		if ((mask & 1) && D_8003E290_3EE90[i].unk8 == 0x1F5) return 1;
	}
	return 0;
}

void func_80112F98_121F48(void)
{
	s32 i;
	f64 scale;
	u16 angle;
	s16 yawCos;
	VehicleInstance *lastSurface = NULL;
	s32 canDamage = vehicleTerrainCanDamage();
	scale = 1.1;
	i = 0x80;
	while (i--)
	{
		VehicleInstance *vehicle = &vehicleInstances[i];

		if ((vehicle->typeIndex == VEHICLE_GREECE_TRAINING_TARGET) && (!(vehicle->flags & 0x8000)))
		{
			if (vehicle->weaponCooldownOrWreckAge >= 0x100)
			{
				continue;
			}
			vehicle->weaponCooldownOrWreckAge++;
			vehicle->direction += 0x3AF;
			SetVehicleForwardSpeed(vehicle, (f32)((vehicle->weaponCooldownOrWreckAge) * scale));
			vehicle->elevation += 0x66;
			vehicle->facing = vehicle->direction;
			vehicle->pitch = vehicle->elevation * 5;
			vehicle->roll += 0x51E;
			angle = (u16)(vehicle->direction + 0x4000);
			yawCos = coss(angle);
			MoveVehicleX(vehicle, (f32)((((((f32)coss((u16)vehicle->elevation))) * (1.0 / 32768.0)) * ((((f32)yawCos)) * (1.0 / 32768.0))) * ((f64)vehicle->forwardSpeed)));
			MoveVehicleY(vehicle, (f32)(((((f32)sins((u16)vehicle->elevation))) * (1.0 / 32768.0)) * (vehicle->forwardSpeed)));
			angle = (u16)(vehicle->direction + 0x4000);
			yawCos = sins(angle);
			MoveVehicleZ(vehicle, (f32)((((((f32)coss((u16)vehicle->elevation))) * (1.0 / 32768.0)) * ((((f32)yawCos)) * (1.0 / 32768.0))) * ((f64)vehicle->forwardSpeed)));
		}
		if (canDamage) {
			func_801098E8_118898(vehicle);
			func_80109B74_118B24(vehicle);
		} else {
			lastSurface = vehicle;
		}
	}
	if (lastSurface != NULL) {
		func_801098E8_118898(lastSurface);
	}
}

// US func_801131D4_122184
void RevertVehicleMove(VehicleInstance *arg0) {
	SetVehiclePositionX(arg0, vehiclePrevX);
	SetVehiclePositionY(arg0, vehiclePrevY);
	SetVehiclePositionZ(arg0, vehiclePrevZ);
	arg0->facing = vehiclePrevFacing;
	arg0->pitch = vehiclePrevPitch;
	arg0->roll = vehiclePrevRoll;
}

void func_80113248_1221F8(VehicleInstance *arg0) {
	RevertVehicleMove(arg0);
	func_800FDEA8_10CE58(D_80052B2C, 1);
	func_800FDD8C_10CD3C(arg0);
	CreateExplosion(arg0->positionX, arg0->positionY, arg0->positionZ, 0x18);
	func_80135D44_144CF4(arg0->positionX, arg0->positionY, arg0->positionZ, 3.0f);
	D_801591AC = 0;
	D_80158E6C = arg0;
	D_8015931C = 0x64;
	D_80158E74 = 0;
	if ((D_80159320 & 0x400000) && (D_8004DC58 != 5) && (D_8004DC58 != 6) && (D_8004DC58 != 7)) {
		D_8004DC58 = 4;
	}
}

static f32 TrySlideAlongSteepSlope(VehicleInstance *arg0, f32 moveX, f32 moveZ);
static f32 TrySlideAlongAxis(VehicleInstance *arg0, f32 moveX, f32 moveZ);
static s32 TryMinorAxisNudge(VehicleInstance *arg0, f32 moveX, f32 moveZ);
static s32 TryTurnInPlace(VehicleInstance *arg0);

s32 ResolveVehicleCollision(VehicleInstance *arg0) {
	f32 temp_f0;
	f32 sp28;
	f32 temp_f2;
	s32 var_a2;
	s32 slid;
	s32 turnedInPlace;
	f32 slideKept;
	f32 savedSpeed;
	f32 savedIncrementX;
	f32 savedIncrementZ;

	var_a2 = 0;
	slid = 0;
	turnedInPlace = 0;
	ClearVehicleCollisionEvents();

	if (arg0->flags & VEHICLE_FLAG_NEEDS_COLLISION) {
		// Building hits halve these inside the collision check; a vehicle that slides gets them back.
		savedSpeed = arg0->forwardSpeed;
		savedIncrementX = arg0->incrementX;
		savedIncrementZ = arg0->incrementZ;
		var_a2 = CheckVehicleCollision(arg0, 0);
		if (var_a2 != 0) {
			if ((arg0 == D_80052B34) && (D_801591AC == 6)) {
				func_80113248_1221F8(arg0);
				return 1;
			}

			if (arg0->flags & VEHICLE_FLAG_AIRBORNE) {
				if (var_a2 == VEHICLE_COLLISION_BUILDING) {
					SetVehiclePositionX(arg0, vehiclePrevX);
					SetVehiclePositionZ(arg0, vehiclePrevZ);
					var_a2 = CheckVehicleCollision(arg0, 1);
					if ((var_a2 == 0) && (arg0->incrementY > 0.0f)) {
						SetVehicleForwardSpeed(arg0, 0.0f);
						arg0->incrementY = 0.0f;
					}
				}

				if (var_a2 != VEHICLE_COLLISION_AIRBORNE_ALIEN) {
					func_80107890_116840(arg0);
				}
			} else {
				temp_f0 = vehiclePrevX;
				temp_f2 = arg0->realXPosition - temp_f0;
				sp28 = arg0->realZPosition - vehiclePrevZ;
				if ((var_a2 == VEHICLE_COLLISION_BUILDING_LEDGE) || (var_a2 == VEHICLE_COLLISION_BLOCKED) || (var_a2 == VEHICLE_COLLISION_SMASHED_OBJECT) || (var_a2 == VEHICLE_COLLISION_BUILDING)) {
					if (arg0 == D_80052B34) {
						slideKept = 0.0f;
						if (var_a2 == VEHICLE_COLLISION_BLOCKED) {
							slideKept = TrySlideAlongSteepSlope(arg0, temp_f2, sp28);
						}
						if (slideKept <= 0.0f) {
							slideKept = TrySlideAlongAxis(arg0, temp_f2, sp28);
						}
						if (slideKept > 0.0f) {
							var_a2 = 0;
							slid = 1;
							// Scrape off speed in proportion to how directly the vehicle hit.
							SetVehicleForwardSpeed(arg0, savedSpeed * (0.5f + (slideKept * 0.5f)));
							arg0->incrementX = savedIncrementX;
							arg0->incrementZ = savedIncrementZ;
						} else if (TryMinorAxisNudge(arg0, temp_f2, sp28)) {
							var_a2 = 0;
						} else if (TryTurnInPlace(arg0)) {
							var_a2 = 0;
							turnedInPlace = 1;
						}
					}
				}
			}

			if (arg0->typeIndex != VEHICLE_ADAM) {
				if ((D_80159320 & 0x20000000) && (arg0 == D_80052B34) && (arg0->flags & VEHICLE_FLAG_AIRBORNE)) {
					if (currentLevel == LEVEL_SIBERIA) {
						if ((arg0->typeIndex == VEHICLE_SIBERIA_HANGMAN_B) && (D_80158E7C->positionY < arg0->positionY)) {
							func_800FDE00_10CDB0();
						}
						if ((D_80158E7C->typeIndex == VEHICLE_SIBERIA_HANGMAN_B) && (arg0->positionY < D_80158E7C->positionY)) {
							func_800FDE00_10CDB0();
						}
					}
				} else if (!slid) {
					temp_f0 = arg0->forwardSpeed;
					if (temp_f0 > 8.0f) {
						cameraBumpVelocity = (s16)(s32)((f32)cameraBumpVelocity + (temp_f0 * 121.0f));
					} else {
						SetVehicleForwardSpeed(arg0, (f32)((f64)temp_f0 * 0.73));
					}
				}
			}

			if (turnedInPlace) {
				SetVehicleForwardSpeed(arg0, 0.0f);
				arg0->incrementX = 0.0f;
				arg0->incrementY = 0.0f;
				arg0->incrementZ = 0.0f;
			}
		}
	}

	if (ProcessVehicleCollisionEvents(arg0) != 0) {
		return 1;
	}

	if (var_a2 != 0) {
		if ((currentLevel == LEVEL_SIBERIA) && (arg0->typeIndex == VEHICLE_SIBERIA_SCUD_MISSILE)) { // if scud missile
			func_800FDB58_10CB08(arg0);
			return 1;
		}

		RevertVehicleMove(arg0);
		arg0->yawVelocity = 0;

		switch (var_a2) {
			case VEHICLE_COLLISION_BOUNCE:
				SetVehicleForwardSpeed(arg0, (f32)(-(arg0->speed >> 4)));
				arg0->incrementX = (f32)((f64)arg0->incrementX * 0.9375);
				arg0->incrementY = (f32)((f64)arg0->incrementY * 0.9375);
				arg0->incrementZ = (f32)((f64)arg0->incrementZ * 0.9375);
				break;

			case VEHICLE_COLLISION_SMASHED_TERRAIN_OBJECT: {
				f64 damping;
				damping = 0.9;
				SetVehicleForwardSpeed(arg0, (f32)((f64)arg0->speed * damping));
				damping = 0.9;
				arg0->incrementX = (f32)((f64)arg0->incrementX * damping);
				arg0->incrementY = (f32)((f64)arg0->incrementY * damping);
				arg0->incrementZ = (f32)((f64)arg0->incrementZ * damping);
				break;

			}
			case VEHICLE_COLLISION_SHIELD_WALL:
				break;

			default:
				SetVehicleForwardSpeed(arg0, 0.0f);
				if (!(arg0->flags & VEHICLE_FLAG_AIRBORNE)) {
					arg0->incrementX = 0.0f;
					arg0->incrementY = 0.0f;
					arg0->incrementZ = 0.0f;
				}
				break;
		}
	}

	SaveVehicleCornerGroundHeights(arg0);
	return 0;
}

// US func_80113CEC_122C9C
// part of main doGameplay loop - substantial vehicleinstances updater function with some level-specific handling
void UpdateVehicles(void) {
	s32 remainingVehicles;
	u32 vehicleIndex;
	s32 value;
	s16 groundAngle;
	s16 shortValue;
	s16 height;
	s16 angle;
	u8 playerType;
	u8 destroyedType;
	s32 flags;
	s32 absDeltaX;
	s32 result;
	s32 scratch;
	VehicleInstance *vehicle;
	s32 radius;
	VehicleType *type;
	f64 factor;
	s16 x;
	s16 y;
	s16 z;
	s16 yaw;
	s32 waterHeight;
	s32 typeIndex;
	s16 oldSine;
	s32 spawnX;

	if (D_80159320 & 0x2000) {
		func_800FAD10_109CC0();
	}
	if (D_80159300 != 0) {
		D_80159300 -= 1;
	}

	// Nitro Fuel speed/visual handler for Miller Jeep - calls func_802D51B8_2548F8 in america overlay
	if (currentLevel == LEVEL_AMERICA) {
		RunLevelMissionFunction(5, 0);
	}

	D_801591F0 = (f32)((f64)D_80047726 / 1000.0);
	D_801591EC = (f32)((f64)D_80047728 / 1000.0);
	cornerOffsetsVehicle = 0;
	D_80159D60 = 0;
	if (D_80159260 != 0) {
		D_80159260 -= 1;
		if (D_80159260 == 0) {
			D_8015930E = 0;
			D_8015EA30 = -0.05f;
			D_80159320 &= 0xFFEFFFFF;
			func_801165FC_1255AC((u8)D_80052540, 0, &x, &y, &z, &yaw);
			radius = vehicleTypes[((VehicleInstance *)((VehicleAddressValue *)&D_80052B34)->address)->typeIndex].length;
			shortValue = coss((u16)(-0x4000 - yaw));
			factor = (f64) (f32) shortValue * (1.0 / 32768.0);
			spawnX = (s32) ((f64) x + (factor * (f64)radius));
			x = spawnX;
			shortValue = sins((u16)(-0x4000U - yaw));
			factor = (f32) shortValue * (1.0 / 32768.0);
			z = (s32) (z + factor * (f64)radius);
			angle = D_80052B34->positionX - x;
			shortValue = D_80052B34->positionZ - z;
			scratch = -angle;
			if (scratch < angle) {
				absDeltaX = angle;
			} else {
				absDeltaX = scratch;
			}
			value = -shortValue;
			if (value < shortValue) {
				result = shortValue;
			} else {
				result = value;
			}
			if ((result + absDeltaX) < (radius * 2)) {
				shortValue = coss((u16)(0x4000 - yaw));
				SetVehiclePositionX(D_80052B34, (f32) ((((f64) (f32) shortValue * (1.0 / 32768.0)) * 2 * (f64)radius) + (f64) x));
				SetVehiclePositionY(D_80052B34, (f32) y);
				shortValue = sins((u16)(0x4000U - yaw));
				SetVehiclePositionZ(D_80052B34, (f32) ((((f64) (f32) shortValue * (1.0 / 32768.0)) * 2 * (f64)radius) + (f64) z));
			}
		}

		// if player is in UFO, massive forward speed adjustment
		if ((D_80052B34->typeIndex == VEHICLE_AMERICA_UFO) && (currentLevel == LEVEL_AMERICA)) {
			SetVehicleForwardSpeed(D_80052B34, 40.0f);
		} else {
			SetVehicleForwardSpeed(D_80052B34, 8.0f);
		}

		D_80052B34->incrementX = 0.0f;
		D_80052B34->incrementZ = 0.0f;
	}

	// if in Croc Tank, run visual updates for the tank tread animation - calls func_802D6F7C_18FA8C
	if ((currentLevel == LEVEL_GREECE) && (D_80052B34->typeIndex == VEHICLE_GREECE_MK_I_CROCODILE)) {
		RunLevelMissionFunction(0x17, 0);
	}

	// height check to flag vehicle as underwater or not
	value = func_800F9D24_108CD4(D_80052B34->positionX, D_80052B34->positionZ);
	waterHeight = waterLevel;
	if (((waterHeight - 0x24) >= value) && (waterHeight >= D_80052B34->positionY)) {
		D_80159320 |= 0x1000;
	} else {
		D_80159320 &= ~0x1000;
	}

	if (gameplayMode != GAMEPLAY_MODE_UNKB) {
		playerType = D_80052B34->typeIndex;
		if ((playerType == VEHICLE_ADAM) && (D_80159300 == 0)) {
			if ((D_80159320 & 0x1000) || ((D_80052B34->positionY < waterHeight) && (currentLevel == LEVEL_COMET))) {
				func_8010F218_11E1C8();
			} else if (!(playerStateFlags & PLAYER_STATE_FLAG_SWIMMING)) {
				drowningCounter = 0;
				if (D_8013FD84_14ED34 != 0) {
					if (D_8013FD84_14ED34 == 0x1E) {
						func_800E0E9C_EFE4C(D_80052B34->positionX, D_80052B34->positionZ, vehicleTypes[D_80052B34->typeIndex].collisionRadius);
					}
					CreateWaterDropletsEffect(5, 0x28, 5, D_80052B34->positionX, (s32) D_80052B34->positionY, (s32) D_80052B34->positionZ);
					D_8013FD84_14ED34 -= 1;
				}
			} else {
				func_8010F218_11E1C8();
			}
		} else if (D_80052B34->positionY < (waterHeight - 0x28)) {
			if (vehicleTypes[playerType].typeFlags & 0x10000000) {
				drowningCounter = 0;
				D_8013FD84_14ED34 = 0;
			} else {
				func_8010F218_11E1C8();
			}
			if (D_80159320 & 0x20000) {
				func_80123E90_132E40(D_80052B34, 0xA);
				func_801371B8_146168(D_80052B34, 0xFE, D_80052B34->positionX, ((WaterLevelValue *)&waterLevel)->halves.low, (s32) D_80052B34->positionZ, 0.5f);
				if (!(D_80052A8C & 7)) {
					func_800DEA08_ED9B8(D_80052B34->positionX, (s16) (D_80052B34->positionY + 0x32), D_80052B34->positionZ, 0xC8, 4, 4, 0x28, 0xC8, 0xFF, 0xD2, 0xAA);
				}
			}
		} else if (vehicleTypes[playerType].typeFlags & 0x10000000) {
			drowningCounter = 0;
			D_8013FD84_14ED34 = 0;
		}
	}
	if (func_8000726C_7E6C(0x32) != 0) {
		func_80112A98_121A48(0, 0, 0);
		func_800073B8_7FB8(0x32);
	}
	switch (D_801591AC) {
		case 0:
		func_8010BA04_11A9B4();
		break;
		case 2:
		func_8010C14C_11B0FC();
		break;
		case 4:
		func_8010C454_11B404();
		break;
	}
	if (D_8015920C != 0) {
		((void (*)(void))D_8015920C)();
	}
	if (D_80052B34->fuel > 0) {
		if (vehicleTypes[D_80052B34->typeIndex].typeFlags & 0x400000) {
			D_8015930C -= (s16) D_8015930C >> 4;
			if (currentControllerStates[0].button & BUTTON_A) {
				D_8015930C += 0x415;
			}
			if (currentControllerStates[0].button & BUTTON_B) {
				D_8015930C -= 0x415;
			}
			if (D_8015930C >= 0x261A) {
				D_8015930C = 0x2619;
			}
			if (D_8015930C < -0x2619) {
				D_8015930C = -0x2619;
			}
		}
		D_80159232 += D_80159234;
		D_80159234 -= 0x29;
		if ((D_80159234 > 0) && (D_80158E74 != NULL) && (D_80052ACA != GAME_PHASE_BOSS)) {
			func_80014508_15108(D_80158E74, 1, D_80159234);
		} else {
			D_80159234 = 0;
		}
	} else {
		if (D_8015930C != 0) {
			D_8015930C = (s32)((f64)(f32)D_8015930C * 0.95);
		}
		D_80159234 = D_8015930C;
	}
	D_8015930A += D_8015930C;
	if (((currentLevel * 0x64) + D_80052B34->typeIndex) == (LEVEL_AMERICA * 0x64 + VEHICLE_AMERICA_MONSTER_BUG)) {
		D_801591C2 += D_80052B34->speed * 0x1CD;
	}
	factor = 0.69;
	D_801591D0 = (f32) ((f64) D_801591D0 * factor);
	D_801591CC = (f32) ((f64) D_801591CC * factor);
	D_801591CA += D_801591C8;
	if (cameraBumpOffset > 0) {
		cameraBumpVelocity -= 0xA3;
	}
	cameraBumpOffset += cameraBumpVelocity;
	if (cameraBumpOffset < 0) {
		cameraBumpOffset = 0;
		cameraBumpVelocity = (s16) (s32) ((f64) -cameraBumpVelocity * 0.6);
	}
	if (cameraBumpOffset >= 0x1771) {
		cameraBumpOffset = 0x1770;
		cameraBumpVelocity = (s16) (s32) ((f64) -cameraBumpVelocity * 0.6);
	}
	if (D_80158F80 != 0) {
		D_80158F80 -= 1;
	}
	if (D_801591C8 != 0) {
		D_801591C8 -= 0xFA;
	}
	if (D_801591F4 != 0) {
		D_801591F4 -= 1;
	}
	if (D_8015929E != 0) {
		D_8015929E -= 1;
		if (D_8015929E == 0) {
			D_8015930E = 0;
		}
	}
	if (D_8015931C != 0) {
		if (D_8015931C-- == 0) {
			if (D_80052B34 == D_80158E6C) {
				func_800FDEA8_10CE58(D_80052B2C, 1);
			}
			CreateExplosion(D_80158E6C->positionX, D_80158E6C->positionY, D_80158E6C->positionZ, 0x18);
			func_80135D44_144CF4(D_80158E6C->positionX, D_80158E6C->positionY, D_80158E6C->positionZ, 3.0f);
			func_800FDD8C_10CD3C(D_80158E6C);
		}
	}
	if (D_80159320 & 2) {
		func_80103D18_112CC8(D_80052B34, D_80158F8C);
	}
	if (D_80159320 & 0x80000000) {
		func_80102FA4_111F54();
	}
	remainingVehicles = D_80158FD8;
	while (remainingVehicles--) {
		vehicleIndex = D_80158E80[remainingVehicles];
		vehicle = &vehicleInstances[vehicleIndex];
		flags = vehicle->flags;
		type = &vehicleTypes[vehicle->typeIndex];
		if ((flags & 0x8000) && (flags & VEHICLE_FLAG_INSIDE_PLAY_BOUNDS)) {
			vehiclePrevX = vehicle->realXPosition;
			vehiclePrevZ = vehicle->realZPosition;
			vehiclePrevY = vehicle->realYPosition;
			vehiclePrevFacing = vehicle->facing;
			vehiclePrevPitch = vehicle->pitch;
			vehiclePrevRoll = vehicle->roll;
			if ((vehicle == D_80052B34) && ((gameplayMode == GAMEPLAY_MODE_LEVEL_START_CUTSCENE) || (D_801493E2 == 0))) {
				ResolveVehicleCollision(vehicle);
			} else {
				if (vehicle->weaponCooldownOrWreckAge != 0) {
					if (vehicle->weaponCooldownOrWreckAge-- == weaponTable[D_80159236].soundCooldownThreshold) {
						func_80015674_16274(weaponTable[D_80159236].fireSoundId);
					}
				}
				// Greece vehicletype 0xC Ambulance takes 32767 damage from touching water; failsafe for the bridge mission?
				if ((currentLevel == LEVEL_GREECE) && (vehicle->typeIndex == VEHICLE_GREECE_TRANSPORT_TRUCK) && (waterLevel >= vehicle->positionY)) {
					func_80123E90_132E40(vehicle, 0x7FFF);
				}
				if (gameplayMode != GAMEPLAY_MODE_PAUSE_MENU) {
					shortValue = vehicle->typeIndex;
					if ((currentLevel != LEVEL_SIBERIA) || (shortValue != 0xF)) {
						if (shortValue == 0) {
							if ((playerStateFlags & PLAYER_STATE_FLAG_SWIMMING) && (((u32)D_80052A8C % 60U) < 0x1EU)) {
								if (vehicle->positionY < (waterLevel - 0xA)) {
									func_800D8FA0_E7F50(vehicle->positionX, (s16)(vehicle->positionY + 0xA), vehicle->positionZ);
									func_800D8FA0_E7F50(vehicle->positionX, (s16)(vehicle->positionY + 0xA), vehicle->positionZ);
								}
							}
						} else if ((vehicle->positionY < (waterLevel - 0xA)) && (((u32)D_80052A8C % 60U) < 0x1EU)) {
							func_800D8FA0_E7F50(vehicle->positionX, (s16)(vehicle->positionY + 0xA), vehicle->positionZ);
							func_800D8FA0_E7F50(vehicle->positionX, (s16)(vehicle->positionY + 0xA), vehicle->positionZ);
						}
					}
				}
				if (type->weapon1 == 0x41) {
					vehicle->fuel = 0;
				}
				D_80159244 = 0;
				typeIndex = vehicle->typeIndex;
				// java vehicletype 5 is Cable Car
				if ((typeIndex == VEHICLE_JAVA_CABLE_CAR) && (currentLevel == LEVEL_JAVA)) {
					func_8010ADA4_119D54(vehicle, type);
					vehiclePrevFacing = vehicle->facing;
					vehiclePrevPitch = vehicle->pitch;
					vehiclePrevRoll = vehicle->roll;
				// greece vehicletype 0x11 is the target balloon used during airplane training - holds them stationary
				} else if ((typeIndex == VEHICLE_GREECE_TRAINING_TARGET) && (currentLevel == LEVEL_GREECE)) {
					func_8010B5C8_11A578(vehicle, type);
					vehiclePrevFacing = vehicle->facing;
					vehiclePrevPitch = vehicle->pitch;
					vehiclePrevRoll = vehicle->roll;

				} else {
					if ((vehicle->flags & VEHICLE_FLAG_PATH_GUIDED) && ((currentLevel != LEVEL_AMERICA) || (typeIndex != VEHICLE_AMERICA_ALIEN_TANK))) {
						func_80106628_1155D8(vehicle);

					} else {

						if (!(((vehicle->positionX >= (D_80052B34->positionX - 0x1200)) && ((D_80052B34->positionX + 0x1200) >= vehicle->positionX) && (vehicle->positionZ >= (D_80052B34->positionZ - 0x1200)) && ((D_80052B34->positionZ + 0x1200) >= vehicle->positionZ)) || ((remainingVehicles & 3) == (D_80052A8C & 3)) || ((currentLevel == LEVEL_AMERICA) && (typeIndex == VEHICLE_AMERICA_ALIEN_TANK)) || ((currentLevel == LEVEL_SIBERIA) && ((typeIndex == VEHICLE_SIBERIA_LOCOMOV) || (typeIndex == VEHICLE_SIBERIA_FREIGHT))))) {
							continue;
						}
					}

					if ((vehicle == D_80052B34) && (vehicle->typeIndex != VEHICLE_ADAM)) {
						func_80014508_15108(vehicle, D_8015930E, D_8015930C);
					}
					if (!(vehicle->flags & VEHICLE_FLAG_AIRBORNE)) {
						groundAngle = UpdateVehicleGroundTilt(vehicle);
						oldSine = sins(vehicle->elevation);
						angle = groundAngle;
						shortValue = sins(angle);
						factor = (f64)vehicle->speed;
						result = (s32) (((((f64) (f32) oldSine * (1.0 / 32768.0)) * factor) + (f64) vehicle->incrementY) - (((f64) (f32) shortValue * (1.0 / 32768.0)) * factor));
						vehicle->elevation = angle;
						if (result < -4) {
							vehicle->flags = (vehicle->flags | VEHICLE_FLAG_AIRBORNE);
							if (vehicle->pitchVelocity >= 0x191) {
								vehicle->pitchVelocity = 0x190;
							}
							if (vehicle->pitchVelocity < -0x190) {
								vehicle->pitchVelocity = -0x190;
							}
							if (vehicle->yawVelocity >= 0x191) {
								vehicle->yawVelocity = 0x190;
							}
							if (vehicle->yawVelocity < -0x190) {
								vehicle->yawVelocity = -0x190;
							}
							if (vehicle->rollVelocity >= 0x191) {
								vehicle->rollVelocity = 0x190;
							}
							if (vehicle->rollVelocity < -0x190) {
								vehicle->rollVelocity = -0x190;
							}
						}
					}
					if ((vehicle == D_80052B34) && (D_801591AC == 6)) {
						destroyedType = vehicle->typeIndex;
						if (vehicleTypes[destroyedType].typeFlags & 0x20000000) {
							// airborne crash handler branch for Hangman B, MK3 Halo, Hugh's 500, Huey, and Gyrocopter
							if (((currentLevel == LEVEL_SIBERIA) && (destroyedType == VEHICLE_SIBERIA_HANGMAN_B)) || ((currentLevel == LEVEL_SIBERIA) && (destroyedType == VEHICLE_SIBERIA_MK3_HALO)) || ((currentLevel == LEVEL_AMERICA) && (destroyedType == VEHICLE_AMERICA_HUGHS_500)) || ((currentLevel == LEVEL_AMERICA) && (destroyedType == VEHICLE_AMERICA_HUEY)) || ((currentLevel == LEVEL_JAVA) && (destroyedType == VEHICLE_JAVA_GYROCOPTER))) {
								func_80108B48_117AF8(vehicle);
							} else {
								func_80108CA8_117C58(vehicle);
							}
							if (D_801591B8-- == 0) {
								s32 particlePadding;
								u16 randomY;
								u16 randomX;
								radius = (s16) type->collisionRadius / 2;
								result = radius >> 1;
								randomX = func_800038E0_44E0();
								randomY = func_800038E0_44E0();
								value = func_800038E0_44E0();
								CreateExplosion((s16) (((randomX % radius) + vehicle->positionX) - result), (s16) (((randomY % radius) + vehicle->positionY) - result), (s16) (((value % radius) + vehicle->positionZ) - result), 0x16);
								D_801591B8 = func_800038E0_44E0() & 0xB;
							}
						} else {
							func_8010895C_11790C(vehicle);
						}
						if (GetSurfaceHeightAboveWater(vehicle->positionX, vehicle->positionZ) >= vehicle->positionY) {
							func_80113248_1221F8(vehicle);
							continue;
						}
					} else {
						waterHeight = waterLevel;
						height = vehicle->positionY;
						scratch = vehicle->flags & VEHICLE_FLAG_AIRBORNE;
						if (waterHeight >= height) {
							if (scratch != 0) {
								if (vehicle->typeIndex == VEHICLE_ADAM) {
									func_80108D80_117D30(vehicle, type);
								} else if ((type->typeFlags & 0x10000000) && (type->flightSpecIndex != 0)) {
									func_801081F0_1171A0(vehicle, type);
								} else {
									func_80109370_118320(vehicle, type);
								}
							} else if (type->typeFlags & 0x10000000) {
								func_80109C84_118C34(vehicle, type);
							} else if ((waterHeight - height) < ((s16) type->height >> 1)) {
								func_80109C84_118C34(vehicle, type);
							} else {
								func_8010B60C_11A5BC(vehicle, type);
							}
						} else if (scratch != 0) {
							if ((type->typeFlags & 0x20000000) && (vehicle == D_80052B34) && (vehicle->fuel != 0)) {
								func_801081F0_1171A0(vehicle, type);
							} else {
								func_8010895C_11790C(vehicle);
							}
						} else if (type->typeFlags & 0x20) {
							func_80109C84_118C34(vehicle, type);
						} else {
							func_8010B60C_11A5BC(vehicle, type);
						}
					}
				}

				if ((vehicle == D_80052B34) && (vehicle->typeIndex == VEHICLE_ADAM)) {
					if (!(vehicle->flags & VEHICLE_FLAG_AIRBORNE) || (waterLevel >= vehicle->positionY)) {
						D_80159320 &= 0xFFDFFFFF;
					}
					if (!(D_80159320 & 0x200000)) {
						MovePlayerByAnimation(vehicle);
					}
				}

				waterHeight = waterLevel;
				height = vehicle->positionY;
				if ((height == (u32)waterHeight) || ((vehicleTypes[vehicle->typeIndex].typeFlags & 0x20000) && (height < (waterHeight + 0xC8)))) {
					func_800E1F70_F0F20(vehicle);
				}
				func_80107EBC_116E6C(vehicle);
				func_8010999C_11894C(vehicle);
				func_80113310_1222C0(vehicle);
				if ((vehicle == D_80052B34) && (D_80159320 & 0x400)) {
					if (cornerOffsetsVehicle != D_80052B34) {
						UpdateVehicleCornerOffsets(D_80052B34);
					}
					if (func_8010CF7C_11BF2C(D_80159218.x, D_80159218.z) == 0) {
						D_80159320 &= ~0x400;
					}
				}
				if (ResolveVehicleCollision(vehicle) == 0) {
					if ((currentLevel == LEVEL_JAVA) && (vehicle->typeIndex == VEHICLE_JAVA_ACK_ACK)) { // java type 1 = Ack Ack turret
						SetVehiclePositionX(vehicle, vehiclePrevX);
						SetVehiclePositionZ(vehicle, vehiclePrevZ);
						vehicle->facing = vehiclePrevFacing;
						vehicle->yawVelocity = 0;
					}
					flags = vehicle->flags;
					if (!(flags & VEHICLE_FLAG_AIRBORNE) && (flags & VEHICLE_FLAG_NEEDS_COLLISION) && (vehicle->speed == 0) && (vehicle->pitchVelocity == 0) && (vehicle->rollVelocity == 0) && (vehicle->yawVelocity == 0) && (vehicle->incrementX == 0.0f) && (vehicle->incrementY == 0.0f) && (vehicle->incrementZ == 0.0f)) {
						vehicle->flags = (flags & ~VEHICLE_FLAG_NEEDS_COLLISION);
					}
					D_80158C58[vehicleIndex] = vehicle->forwardSpeed;
					if (vehicle == D_80052B34) {
						value = type->typeFlags;
						if ((value & 0x20000000) && !(value & 0x20000) && (vehicle->flags & VEHICLE_FLAG_AIRBORNE)) {
							if ((vehicle->positionX == (s32) vehiclePrevX) && (vehicle->positionY == (s32) vehiclePrevY) && (vehicle->positionZ == (s32) vehiclePrevZ)) {
								if (++D_80159306 > 20) {
									D_80159306 = 0;
									func_80123AC4_132A74(vehicle);
								}
							} else {
								D_80159306 = 0;
							}
						}
					}
				}

			}
		}
	}
	// run the Locomov + Poison Tank Car updater when in Siberia
	if (currentLevel == LEVEL_SIBERIA) {
		func_80115CC0_124C70();
	}
	if (D_80159320 & 0x2000) {
		func_800FAD10_109CC0();
	}
	D_80159050[D_8015904C].x = D_80052B2C->vehicle->positionX;
	D_80159050[D_8015904C].y = D_80052B2C->vehicle->positionY;
	D_80159050[D_8015904C].z = D_80052B2C->vehicle->positionZ;
	D_8015904C++;
	D_8015904C %= 50;
}

// US func_80115604_1245B4
void SaveVehicleCornerGroundHeights(VehicleInstance *arg0)
{
	s32 *base;
	s32 height;
	s32 i;
	base = (s32 *)((func_800FAE60_109E10(arg0) * 0x10) + ((s32)vehicleCornerGroundHeights));
	i = 3; do
	{
		height = GetTerrainHeightFixed((s16)((s32)(vehicleCornerOffsetX[i] + arg0->realXPosition)), (s16)((s32)(vehicleCornerOffsetZ[i] + arg0->realZPosition))) >> 8;
		if ((!(vehicleTypes[arg0->typeIndex].typeFlags & 0x100)) && (height < waterLevel))
		{
			height = waterLevel;
		}
		base[i] = height;
	} while (i--);
}

// US func_80115824_1247D4
s32 HasVehicleCornerGroundRisen(VehicleInstance *arg0, s32 arg1) {
	s32 var_v1;
	s32 temp_a3;

	temp_a3 = arg1 * 4;
	var_v1 = GetTerrainHeightFixed(
		(s16)(s32)(vehicleCornerOffsetX[arg1] + arg0->realXPosition),
		(s16)(s32)(vehicleCornerOffsetZ[arg1] + arg0->realZPosition)) >> 8;

	if (!(vehicleTypes[arg0->typeIndex].typeFlags & 0x100) && (var_v1 < waterLevel)) {
		var_v1 = waterLevel;
	}

	if (*(s32 *)((u8 *)vehicleCornerGroundHeights + (func_800FAE60_109E10(arg0) * 0x10) + temp_a3) < var_v1) {
		return 1;
	}
	return 0;
}

// Sets vehicle is airborne flag, and other things?
// AI - Updates vehicle physics flags (airborne, bridge, water) based on terrain and height checks
void func_80113310_1222C0(VehicleInstance *arg0) {
	VehicleType *type;
	VehicleFlightSpec *tableEntry;
	s16 sp4E;
	s16 sp4C;
	s16 sp4A;
	s16 varA2;
	s32 pad;
	s32 wasAboveWater;

	type = &vehicleTypes[arg0->typeIndex];
	tableEntry = &D_80140768_14F718[type->flightSpecIndex];
	wasAboveWater = waterLevel < arg0->positionY;

	if ((arg0->typeIndex == VEHICLE_ADAM) || (type->typeFlags & 0x20000000)) {
		func_8011DE60_12CE10(1);
	}

	GetSurfaceHeightsAt(arg0->positionX, arg0->positionZ, &sp4E, &sp4C, &sp4A);

	if ((arg0->typeIndex == VEHICLE_ADAM) || (type->typeFlags & 0x20000000)) {
		func_8011DE60_12CE10(0);
	}

	if (arg0->typeIndex == VEHICLE_ADAM) {
		sp4E = func_800F9D24_108CD4(arg0->positionX, arg0->positionZ);
	}

	if (!(type->typeFlags & 0x100) && (sp4E < waterLevel)) {
		sp4E = waterLevel;
	}

	varA2 = sp4E;
	if ((arg0->flags & VEHICLE_FLAG_ON_BUILDING) && (sp4A >= sp4E)) {
		varA2 = sp4A;
	}

	if (!(arg0->flags & VEHICLE_FLAG_AIRBORNE)) {
		if ((varA2 + 0x32) < arg0->positionY) {
			arg0->flags |= VEHICLE_FLAG_AIRBORNE;
		} else if ((arg0->typeIndex != VEHICLE_ADAM) || ((varA2 - 0x20) < arg0->positionY) || (varA2 == sp4E)) {
			SetVehiclePositionY(arg0, (f32)varA2);
		}
	} else {
		if (arg0->positionY < varA2) {
			func_80107890_116840(arg0);
			func_80107970_116920(arg0, varA2);
			SetVehiclePositionY(arg0, (f32)varA2);
		} else if ((type->typeFlags & 0x20000000) && (arg0->positionY < waterLevel) && ((arg0 != D_80052B34) || (D_801591AC != 6))) {
			if (arg0->pitch < tableEntry->maxLandingPitch) {
				if (!(type->typeFlags & 0x100)) {
					func_80107890_116840(arg0);
					func_80107970_116920(arg0, waterLevel);
				} else if ((f32)tableEntry->minFlightSpeed < arg0->forwardSpeed) {
					if (type->typeFlags & 0x20000) {
						arg0->positionY = (type->height >> 1) + waterLevel + 1;
					} else {
						arg0->positionY = waterLevel + 1;
						if (arg0->elevation < 0) {
							arg0->elevation = 0;
						}
						if (arg0->pitch > 0) {
							arg0->pitch -= 0x800;
						}
					}

					if (arg0->incrementY < 0.0f) {
						arg0->incrementY = 0.0f;
					}
				}
			} else {
				func_80123E90_132E40(arg0, (arg0->pitch - tableEntry->maxLandingPitch) >> 3);
			}
		} else if ((type->typeFlags & 0x20000000) && (D_8015926C < (arg0->positionY - func_800F9F00_108EB0(arg0->positionX, arg0->positionZ)))) {
			if (arg0->incrementY > 0.0f) {
				arg0->incrementY = 0.0f;
			}

			if (!(type->typeFlags & 0x20000)) {
				if (arg0->elevation > 0) {
					arg0->elevation = 0;
				}
				if (arg0->pitch < 0) {
					arg0->pitch += 0x800;
				}
			}

			SetVehiclePositionY(arg0, (f32)(func_800F9F00_108EB0(arg0->positionX, arg0->positionZ) + D_8015926C));
		}
	}

	if ((waterLevel >= arg0->positionY) && (arg0->typeIndex != VEHICLE_ADAM) && (arg0 == D_80052B34) && !(type->typeFlags & 0x10000000)) {
		if (wasAboveWater) {
			func_800FB238_10A1E8(arg0, arg0->positionX, arg0->positionZ, (s16)(vehicleTypes[arg0->typeIndex].collisionRadius + arg0->speed));
		} else if (((f64)arg0->forwardSpeed > 5.0) && (D_80052A8C & 1)) {
			func_800E1F70_F0F20(arg0);
			func_801372B4_146264(arg0->positionX, arg0->positionY, arg0->positionZ, 1);
		}
	}
}

// Sum the uphill terrain gradient at each of the vehicle's corners that sits on steep ground and can be blocked by it.
// Returns 0 if there are none.
static s32 GetSteepCornerGradient(VehicleInstance *arg0, f32 *gradX, f32 *gradZ) {
	s32 i;
	s32 found;
	s16 cornerX;
	s16 cornerZ;

	found = 0;
	*gradX = 0.0f;
	*gradZ = 0.0f;
	for (i = 0; i < 4; i++) {
		cornerX = (s16)(s32)(vehicleCornerOffsetX[i] + arg0->realXPosition);
		cornerZ = (s16)(s32)(vehicleCornerOffsetZ[i] + arg0->realZPosition);
		if ((GetTerrainCellSteepness(cornerX, cornerZ) >= 0xA) && !IsTrailingPlayerVehicleCorner(arg0, i)) {
			*gradX += (f32)((GetTerrainHeightFixed(cornerX + 0x80, cornerZ) >> 8) - (GetTerrainHeightFixed(cornerX - 0x80, cornerZ) >> 8));
			*gradZ += (f32)((GetTerrainHeightFixed(cornerX, cornerZ + 0x80) >> 8) - (GetTerrainHeightFixed(cornerX, cornerZ - 0x80) >> 8));
			found = 1;
		}
	}
	return found;
}

// When a grounded vehicle is blocked by terrain too steep to climb, remove the uphill part of
// its movement so it slides along the edge of the slope instead of stopping dead.
// Head-on hits are left to TryMinorAxisNudge.
// Returns the fraction of the movement that was kept (0 if the vehicle wasn't moved).
static f32 TrySlideAlongSteepSlope(VehicleInstance *arg0, f32 moveX, f32 moveZ) {
	f32 gradX;
	f32 gradZ;
	f32 len;
	f32 into;
	f32 slideX;
	f32 slideZ;
	f32 ratio;
	s32 attempt;

	if (!GetSteepCornerGradient(arg0, &gradX, &gradZ)) {
		return 0;
	}
	len = sqrtf((gradX * gradX) + (gradZ * gradZ));
	if (len < 1.0f) {
		return 0;
	}
	gradX /= len;
	gradZ /= len;

	// Only handle movement going up the slope.
	into = (moveX * gradX) + (moveZ * gradZ);
	if (into <= 0.0f) {
		return 0;
	}

	slideX = moveX - (gradX * into);
	slideZ = moveZ - (gradZ * into);
	ratio = sqrtf((slideX * slideX) + (slideZ * slideZ)) / sqrtf((moveX * moveX) + (moveZ * moveZ));
	// Nearly head-on: not a slide.
	if (ratio < 0.17f) {
		return 0;
	}

	for (attempt = 0; attempt < 2; attempt++) {
		// Nudge slightly away from the slope so the blocked corner doesn't keep catching on it.
		SetVehiclePositionX(arg0, vehiclePrevX + slideX - (gradX * into * 0.2f));
		SetVehiclePositionZ(arg0, vehiclePrevZ + slideZ - (gradZ * into * 0.2f));
		if (CheckVehicleCollision(arg0, 1) == 0) {
			return ratio;
		}
		slideX *= 0.5f;
		slideZ *= 0.5f;
		ratio *= 0.5f;
	}
	return 0.0f;
}

// When a grounded vehicle is blocked by a building (or anything else), keep only the X or Z part
// of its movement so it slides along the wall. Building footprints are aligned to the map grid,
// so their walls run along X or Z. The axis with the most movement is tried first, at full and
// then half distance. Head-on hits are left to TryMinorAxisNudge.
// Returns the fraction of the movement that was kept (0 if the vehicle wasn't moved).
static f32 TrySlideAlongAxis(VehicleInstance *arg0, f32 moveX, f32 moveZ) {
	f32 absX;
	f32 absZ;
	f32 moveLen;
	f32 scale;
	f32 kept;
	s32 attempt;
	s32 axis;
	s32 useX;

	absX = (moveX < 0.0f) ? -moveX : moveX;
	absZ = (moveZ < 0.0f) ? -moveZ : moveZ;
	moveLen = sqrtf((moveX * moveX) + (moveZ * moveZ));
	if (moveLen <= 0.0f) {
		return 0.0f;
	}

	for (attempt = 0; attempt < 2; attempt++) {
		scale = (attempt == 0) ? 1.0f : 0.5f;
		for (axis = 0; axis < 2; axis++) {
			useX = ((axis == 0) == (absX >= absZ));
			kept = ((useX ? absX : absZ) * scale) / moveLen;
			// Nearly head-on: not a slide.
			if (kept < 0.17f) {
				continue;
			}
			if (useX) {
				SetVehiclePositionX(arg0, vehiclePrevX + (moveX * scale));
				SetVehiclePositionZ(arg0, vehiclePrevZ);
			} else {
				SetVehiclePositionX(arg0, vehiclePrevX);
				SetVehiclePositionZ(arg0, vehiclePrevZ + (moveZ * scale));
			}
			if (CheckVehicleCollision(arg0, 1) == 0) {
				return kept;
			}
		}
	}
	return 0.0f;
}

// The original game's last resort for a blocked vehicle: half of its movement on the axis it moves least along. In a nearly
// head-on hit that is almost no movement, but as it isn't stopped dead it keeps its speed, and can push past small snags.
// Returns 1 if that worked.
static s32 TryMinorAxisNudge(VehicleInstance *arg0, f32 moveX, f32 moveZ) {
	if (((moveX < 0.0f) ? -moveX : moveX) >= ((moveZ < 0.0f) ? -moveZ : moveZ)) {
		moveX = 0.0f;
	} else {
		moveZ = 0.0f;
	}
	SetVehiclePositionX(arg0, vehiclePrevX + (moveX * 0.5f));
	SetVehiclePositionZ(arg0, vehiclePrevZ + (moveZ * 0.5f));
	return CheckVehicleCollision(arg0, 1) == 0;
}

// When a grounded vehicle is blocked, keep this frame's turning (at the previous position) so the
// player can steer away from the obstacle instead of having to reverse. Returns 1 if that worked.
static s32 TryTurnInPlace(VehicleInstance *arg0) {
	s16 facing;

	facing = arg0->facing;
	if (facing == vehiclePrevFacing) {
		return 0;
	}
	RevertVehicleMove(arg0);
	arg0->facing = facing;
	return CheckVehicleCollision(arg0, 1) == 0;
}

// US func_80113808_1227B8

void func_8011592C_1248DC(s16 arg0, s16 arg1) {
	D_80159274 = 0;
	D_80159278 = 0;
	D_8015927A = 0;
	D_8013FD78_14ED28->typeIndex = 0x13;
	func_800FAE84_109E34(D_8013FD78_14ED28);
	D_8013FD78_14ED28->flags |= (0x8000 | VEHICLE_FLAG_INSIDE_PLAY_BOUNDS | VEHICLE_FLAG_NEEDS_COLLISION);
	D_8013FD78_14ED28->direction = D_8013FD78_14ED28->facing;
	D_8013FD78_14ED28->pitch = func_800065A4_71A4(-0xA9F, (s16)(D_80052B34->pitch >> 1), (u16)(D_80159274 << 11));
	SetVehiclePositionX(D_8013FD78_14ED28, (f32)arg0);
	SetVehiclePositionZ(D_8013FD78_14ED28, (f32)arg1);
	SetVehiclePositionY(D_8013FD78_14ED28, (f32)(GetTerrainHeightFixed(arg0, arg1) >> 8));
	D_80159320 |= 0x10000000;
	func_800FAD10_109CC0();
	D_801591CA = 0;
	D_801591C8 = D_801591CA;
}

void func_80115A74_124A24(void) {
	s32 i;
	s16 value;
	s32 xRange;
	s32 zRange;

	if ((currentLevel == LEVEL_GREECE) && !(D_80159320 & 0x400000) && (D_80052B34->typeIndex == VEHICLE_GREECE_SAPWORTH_TRAINER)) { // type 3 is training plane
		D_80159320 |= 0x400000;
		RunLevelMissionFunction(7, 0); // calls Greece func StartAirportTraining
		setRandomSeed(0xFEEDABED);
		xRange = 12;
		zRange = 10;
		for (i = 115; i < 121; i++) {
			VehicleInstance *vehicle;

			vehicle = &vehicleInstances[i];
			vehicle->typeIndex = 0x11; // type 0x11 = training target balloons
			func_800FAE84_109E34(vehicle);
			do {
				SetVehiclePositionX(vehicle, (f32)(((func_800038E0_44E0() % xRange) + 0x4B) << 8));
				SetVehiclePositionZ(vehicle, (f32)(((func_800038E0_44E0() % zRange) - 0x66) << 8));
				SetVehiclePositionY(vehicle, (f32)(func_800F9D24_108CD4(vehicle->positionX, vehicle->positionZ) + 0x190));
				value = vehicle->positionX;
			} while ((value >= 0x4E00) && (value < 0x5501) && (vehicle->positionZ >= -0x6400) && (vehicle->positionZ < 0x5E01));
			value = func_800038E0_44E0();
			do {} while (0);
			vehicle->direction = value;
			vehicle->facing = value;
			vehicle->spawnIndexAndPathState |= 0x3F;
			vehicleLockCategory[i] = 2;
			vehicle->flags = vehicle->flags | (0x8000 | VEHICLE_FLAG_INSIDE_PLAY_BOUNDS);
			vehicle->flags = vehicle->flags & -2;
		}
	}
	func_800FAD10_109CC0();
}

// called per frame, only when in Siberia, thru vehicleinstance updater func_80113CEC_122C9C 
// movement/orientation for Locomov and poison tank cars following (vehicletypes 0x11 and 0x12)
void func_80115CC0_124C70(void)
{
	VehicleInstance *var_s0;
	VehicleInstance *var_s3;
	VehicleInstance *var_s4;
	s32 var_s1;
	s32 var_s2;
	var_s0 = vehicleInstances;
	var_s2 = 0;
	var_s1 = 0x7F;
	do
	{
		if (var_s0->typeIndex == VEHICLE_SIBERIA_LOCOMOV)
		{
			if ((var_s0->facing + 0x2000) & 0x4000)
			{
				var_s0->facing = -0x4000;
				var_s0->direction = var_s0->facing;
				SetVehiclePositionX(var_s0, (f32)((s16)((var_s0->positionX & 0xFF00) + 0xC3)));
				var_s3 = var_s0;
			}
			else
			{
				var_s0->facing = -0x8000;
				var_s0->direction = var_s0->facing;
				SetVehiclePositionZ(var_s0, (f32)((s16)((var_s0->positionZ & 0xFF00) + 0x37)));
				var_s4 = var_s0;
			}
		}
		var_s0++;
	} while (var_s1--);
	var_s0 = vehicleInstances;
	for (var_s1 = 0x80; var_s1--;) {
		if (var_s0->typeIndex == VEHICLE_SIBERIA_FREIGHT)
		{
			if (var_s2 & 1)
			{
				if (var_s4->flags & 0x8000)
				{
					SetVehiclePositionX(var_s0, (var_s4->realXPosition + 452.0f) + ((f32)((var_s2 >> 1) * 0x165)));
					SetVehiclePositionZ(var_s0, var_s4->realZPosition);
					var_s0->facing = -0x8000;
					var_s0->direction = var_s0->facing;
				}
			}
			else if (var_s3->flags & 0x8000)
			{
				SetVehiclePositionX(var_s0, var_s3->realXPosition);
				SetVehiclePositionZ(var_s0, (var_s3->realZPosition + 452.0f) + ((f32)((var_s2 >> 1) * 0x165)));
				var_s0->facing = -0x4000;
				var_s0->direction = var_s0->facing;
			}
			var_s0->flags |= 1;
			SetVehicleForwardSpeed(var_s0, 0.0f);
			var_s2++;
		}
		var_s0++;
	}
}
