#include <ultra64.h>
#include "common.h"
#include "core/53F0.h"
#include "core/linker_symbols.h"
#include "overlay_gameplay/outside/1312D0.h"
#include "overlay_gameplay/outside/linker_symbols.h"
#include "overlay_gameplay/outside/101840.h"
#include "overlay_gameplay/outside/884C0.h"
#include "overlay_gameplay/outside/BF9C0.h"
#include "overlay_gameplay/outside/CFE30.h"
#include "overlay_gameplay/outside/B8290.h"
#include "overlay_gameplay/outside/145D70.h"
#include "core/1050.h"
#include "overlay_gameplay/outside/trigger.h"

/* Keep the death-effect literal pool before the human AI pool in B8290_tail.c. */

s32 D_8013D8C0_14C870[6] = { 0x00000000, 0x00000258, 0x00000258, 0x00000320, 0x00000320, 0x00000258 };
u32 D_8013D8D8_14C888[6] = { 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000 };

Vec2_S16 D_8013D8F0_14C8A0[] = {
	{-0x0100, -0x0100}, {0x0000, -0x0100}, {0x0100, -0x0100}, {0x0100, 0x0000},
	{0x0100, 0x0100}, {0x0000, 0x0100}, {-0x0100, 0x0100}, {-0x0100, 0x0000},
};

s32 D_8013D910_14C8C0[3] = { 0, 0, 0 };
Unk_8013D91C D_8013D91C[6] = {
	{ 0x0000, 0x0000 },
	{ 0x0000, 0x0258 },
	{ 0x0000, 0x0258 },
	{ 0x0000, 0x0320 },
	{ 0x0000, 0x0320 },
	{ 0x0000, 0x0258 },
};

// AI - Clear global if flag match
void func_800A92E0_B8290(u8 arg0, s32 arg1) {
	if ((alienInstances[arg0].flags & arg1) == arg1) {
		D_80140AC4_14FA74 = 0;
	}
}

// AI - Add type position offsets
void func_800A931C_B82CC(s8 arg0, s16 *arg1, s32 *arg2) {
	func_800044D4_50D4(arg1, arg2, &D_8014DD50[(s32)arg0].unk6);
	arg2[0] += D_8014DD50[(s32)arg0].unk0;
	arg2[1] += D_8014DD50[(s32)arg0].unk2;
	arg2[2] += D_8014DD50[(s32)arg0].unk4;
}

// AI - Position child relative to parent with rotation
void func_800A93A4_B8354(u8 arg0, s16 arg1, s16 arg2, s16 arg3) {
	s16 rotX;
	s16 temp;
	s16 rotY;
	s16 trig0;
	s16 trig1;
	s16 offA;
	s16 offB;
	s16 offC;
	u8 parentIndex;
	AlienInstance *parent;

	parentIndex = alienInstances[arg0].parentIndex;
	parent = &alienInstances[parentIndex];
	if ((parent->flags << 11) < 0) {
		func_80088760_97710(&alienInstances[arg0]);
	}

	rotX = parent->facing;
	temp = parent->pitch;
	rotY = parent->roll;

	alienInstances[arg0].positionX = parent->positionX;
	alienInstances[arg0].positionY = parent->positionY;
	alienInstances[arg0].positionZ = parent->positionZ;
	alienInstances[arg0].direction = parent->direction;
	alienInstances[arg0].facing = rotX;
	alienInstances[arg0].pitch = temp;
	alienInstances[arg0].roll = rotY;

	trig0 = coss(temp);
	trig1 = sins(temp);
	offA = (s32)((arg2 * ((f32)trig0 / 32768.0)) - (((f32)trig1 / 32768.0) * arg3));

	trig0 = sins(temp);
	trig1 = coss(temp);
	offB = (s32)((((f32)trig1 / 32768.0) * arg3) + (arg3 * ((f32)trig0 / 32768.0)));

	temp = arg1;
	trig0 = coss(rotY);
	trig1 = sins(rotY);
	offC = (s32)((temp * ((f32)trig0 / 32768.0)) - (((f32)trig1 / 32768.0) * offA));

	trig0 = sins(rotY);
	trig1 = coss(rotY);
	alienInstances[arg0].positionY += (s16)(s32)((((f32)trig1 / 32768.0) * offA) + (temp * ((f32)trig0 / 32768.0)));

	trig0 = coss(rotX);
	trig1 = sins(rotX);
	alienInstances[arg0].positionX = (s32)(alienInstances[arg0].positionX + ((offC * ((f32)trig1 / 32768.0)) + (offB * ((f32)trig0 / 32768.0))));

	trig0 = sins(rotX);
	trig1 = coss(rotX);
	alienInstances[arg0].positionZ = (s32)(alienInstances[arg0].positionZ + (((-offC) * ((f32)trig1 / 32768.0)) + (offB * ((f32)trig0 / 32768.0))));
}

// AI - Propagate flag set to squad
void func_800A9738_B86E8(u8 arg0, s32 arg1)
{
	AlienInstance *a;
	s32 i, idx;
	alienInstances[arg0].flags |= arg1;
	a = &alienInstances[alienInstances[arg0].parentIndex];
	for (i = 0; i < 4; i++)
	{
		idx = a->alienIds[i];
		if (alienInstances[idx].typeIndex != ALIEN_NULL)
		{
			alienInstances[idx].flags |= arg1;
		}
	}
}

// AI - Propagate flag clear to squad
void func_800A9820_B87D0(u8 arg0, s32 arg1)
{
	AlienInstance *a;
	s32 i, idx;
	alienInstances[arg0].flags &= ~arg1;
	a = &alienInstances[alienInstances[arg0].parentIndex];
	for (i = 0; i < 4; i++)
	{
		idx = a->alienIds[i];
		if (alienInstances[idx].typeIndex != ALIEN_NULL)
		{
			alienInstances[idx].flags &= ~arg1;
		}
	}
}

// AI - Navigate zone hierarchy
void func_800A9908_B88B8(u8 arg0, s32 arg1) {
	s16 sp38[4];
	s32 sp30;
	s32 sp34;
	s32 sp3C;

	sp38[0] = D_8014DD50[alienInstances[arg0].rootJointIndex].unkC;
	sp38[1] = D_8014DD50[sp38[0]].unkC;
	sp38[2] = D_8014DD50[sp38[0]].unkD;
	sp38[3] = D_8014DD50[sp38[2]].unkC;
	if (func_80081F18_90EC8(arg0, 4, 3, sp38, arg1) == 3) {
		alienInstances[arg0].animCounter = 0;
	}
}

// AI - Rotate to face player
void func_800A99B8_B8968(u8 arg0)
{
	int new_var;
	int new_var2;
	s16 step;
	step = alienTypes[alienInstances[arg0].typeIndex].turnRate;
	new_var = CurrentPlayerVehicle->positionX - alienInstances[arg0].positionX;
	new_var2 = CurrentPlayerVehicle->positionZ - alienInstances[arg0].positionZ;
	new_var = Atan2s(new_var, new_var2);
	if (-step >= (s16)(new_var - alienInstances[arg0].facing))
	{
		alienInstances[arg0].facing -= step;
	}
	else if (step < (s16)(new_var - alienInstances[arg0].facing))
	{
		alienInstances[arg0].facing += step;
	}
}

s32 func_800A9A90_B8A40(u8 arg0, s32 arg1, f32 arg2) {
	u8 typeIndex;
	s32 hpDelta;
	s32 i;
	AlienInstance *parent;

	typeIndex = alienInstances[arg0].typeIndex;
	parent = &alienInstances[alienInstances[arg0].parentIndex];

	if ((u32)D_80052A8C % 100 == 0) {
		hpDelta = D_8013D8D8_14C888[0] - alienInstances[arg0].hitPoints;

		for (i = 1; i < arg1; i++) {
			if (parent->alienIds[i - 1] != 0xFF) {
				hpDelta = (hpDelta + D_8013D8D8_14C888[i]) - alienInstances[parent->alienIds[i - 1]].hitPoints;
			}
		}

		D_8013D8D8_14C888[0] = alienInstances[arg0].hitPoints;

		for (i = 1; i < arg1; i++) {
			if (parent->alienIds[i - 1] != 0xFF) {
				D_8013D8D8_14C888[i] = alienInstances[parent->alienIds[i - 1]].hitPoints;
			}
		}

		if (((f32)alienTypes[typeIndex].healthMeterSize * arg2) < (f32)hpDelta) {
			return 1;
		}
	}
	return 0;
}

// AI - Clear teleport flags callback
void func_800A9DC0_B8D70(func_800A9DC0_B8D70_arg *arg0) {
	s32 idx = arg0->unk8;
	AlienInstance *temp2 = &alienInstances[alienInstances[idx].parentIndex];
	AlienInstance *temp = &alienInstances[idx];
	
	temp2->flags &= ~ALIEN_FLAG_UNKH;
	temp->flags &= ~(ALIEN_FLAG_NO_TERRAIN_SNAP | ALIEN_FLAG_INVINCIBLE);
}

// AI - Teleport alien to position
void func_800A9E1C_B8DCC(Unk80222A78 *arg0)
{
	u8 alienIdx;
	u8 temp;
	AlienInstance *alien;
	s32 x;
	s32 z;
	s32 a1, a2;
	alienIdx = arg0->unk8;
	alien = &alienInstances[alienIdx];
	x = (arg0->unk1 << 8) + 0x80;
	z = (arg0->unk2 << 8) + 0x80;
	alien->positionX = x;
	alien->positionZ = z;
	alien->positionY += 0x8000;
	alien->flags |= ALIEN_FLAG_NO_TERRAIN_SNAP;
	if (alien->flags & ALIEN_FLAG_WALKER_SLOT)
	{
		temp = alien->flags & 7;
		ForceWalker(temp, x, z);
	}
	arg0->unk4 += 9;
	arg0->unkC = func_800A9DC0_B8D70;
	AddTrigger(arg0);
	a1 = CurrentPlayerVehicle->positionX - alien->positionX;
	a2 = CurrentPlayerVehicle->positionZ - alien->positionZ;
	alien->direction = Atan2s(a1, a2);
}

// AI - Detect stuck and teleport
s32 func_800A9F34_B8EE4(u8 arg0) {
	AlienInstance *alien;
	u8 parentIndex;
	Unk80222A78 callback;
	s32 x;
	s32 z;
	s32 rndX;
	s32 rndZ;
	s32 absDx;
	s32 lateral;
	s32 dx;
	s32 terrainHeight;
	s32 dz;
	s32 angle;
	s32 effectY;

	alien = &alienInstances[arg0];
	parentIndex = alien->parentIndex;
	if (!(alienInstances[parentIndex].flags & ALIEN_FLAG_UNKH)) {

		x = alien->positionX;
		z = alien->positionZ;
		rndX = alienInstances[parentIndex].bossTargetX + (func_800038E0_44E0() % 1000) - 1000;
		rndZ = alienInstances[parentIndex].bossTargetZ + (func_800038E0_44E0() % 1000) - 1000;

		dx = x - rndX;
		angle = -dx;
		absDx = angle < dx ? dx : angle;

		dz = z - rndZ;
		angle = -dz;
		lateral = angle < dz ? dz : angle;

		sqrtf((f32)((absDx * absDx) + (lateral * lateral)));

		if (alien->speed >= 0) {
			absDx = (s32)(((f32)sins((u16)(alien->facing - 0x4000)) / 32768.0) * 256.0);
			lateral = (s32)(((f32)coss((u16)(alien->facing - 0x4000)) / 32768.0) * -256.0);
		} else {
			absDx = (s32)(((f32)sins((u16)(alien->facing + 0x4000)) / 32768.0) * 256.0);
			lateral = (s32)(((f32)coss((u16)(alien->facing + 0x4000)) / 32768.0) * -256.0);
		}

		terrainHeight = GetTerrainHeightFixed(alien->positionX - absDx, alien->positionZ - lateral) >> 8;
		if (terrainHeight > ((GetTerrainHeightFixed(alien->positionX, alien->positionZ) >> 8) + 5)) {
			alienInstances[parentIndex].flags |= ALIEN_FLAG_UNKH;
			alien->speed = 0;
			if (1) {
				alien->flags |= ALIEN_FLAG_INVINCIBLE;

				callback.unk1 = rndX >> 8;
				callback.unk2 = rndZ >> 8;
				callback.unk8 = arg0;
				callback.triggerType = 2;
				callback.unk4 = D_8014F820 + 8;
				callback.unkC = func_800A9E1C_B8DCC;
				AddTrigger(&callback);
			}

			CreateAlienSpawningBeamEffect(alien->positionX, alien->positionY, alien->positionZ, ((SignedWord *)D_8013D8C0_14C870)[currentLevel + 1].halves.low, 0xA0, 0xFF, 0, 3);

			x = (s16)rndX;
			z = (s16)rndZ;
			effectY = GetTerrainHeightFixed(x, z) >> (alienTypes[27].bodyHeight + 8);
			CreateAlienSpawningBeamEffect(x, effectY, z, ((SignedWord *)D_8013D8C0_14C870)[currentLevel + 1].halves.low, 0xA0, 0xFF, 0, 2);
			return 1;
		}

	}
	return 0;
}

void func_800AA340_B92F0(u8 arg0) {
	s16 outer;
	s16 phase;
	AlienInstance *alien;
	s32 phaseOffset;
	s16 beamLength;
	u16 sampleX;
	u16 sampleY;
	u16 sampleZ;
	f32 volume;
	s16 width;
	u16 angle;
	s32 height;
	s32 randomX;
	s32 randomY;
	s32 randomZ;
	s32 halfWidth;
	s32 halfHeight;
	s32 halfDepth;
	s32 depth;
	s16 segment;
	u8 beamCount;
	u8 segmentCount;
	s16 beamHeight;
	u8 emitDebris;
	s32 previousY;
	s32 previousZ;
	emitDebris = 0;
	D_80031414 = 1;
	func_80089200_981B0(arg0, 2, 300);
	alien = &alienInstances[arg0];
	phase = alien->unk2C;
	if (phase >= 81)
	{
		if (phase >= 131)
		{
			beamCount = 1;
			segmentCount = 6;
			beamHeight = ((-phase) * 4) + 680;
			alien->pitch = (s32) ((((f32) coss(D_80052A8C * 20000)) / 32768.0) * 200.0);
			if ((func_800038E0_44E0() % (-4)) == 0)
			{
				emitDebris = 1;
			}
		}
		else
			if ((phase < 131) && (phase >= 91))
		{
			beamCount = 2;
			segmentCount = 4;
			beamHeight = ((-phase) * 4) + 680;
			alien->pitch = (s32) ((((f32) coss(D_80052A8C * 20000)) / 32768.0) * 400.0);
			if ((func_800038E0_44E0() % (-2)) == 0)
			{
				emitDebris = 1;
			}
		}
		else
		{
			beamCount = 4;
			segmentCount = 3;
			beamHeight = 320;
			alien->pitch = (s32) ((((f32) coss(D_80052A8C * 20000)) / 32768.0) * 800.0);
			emitDebris = 1;
		}
		if (emitDebris)
		{
			width = alienTypes[27].shadowWidth - 200;
			depth = (s16) (alienTypes[27].shadowDepth - 200);
			height = (s16) (alienTypes[27].collisionHeight - 200);
			sampleX = (u16) func_800038E0_44E0();
			sampleY = (u16) func_800038E0_44E0();
			sampleZ = (u16) func_800038E0_44E0();
			halfWidth = width >> 1;
			halfHeight = height >> 1;
			halfDepth = depth >> 1;
			emitDebris = AllocateGenericFlatEffect(((sampleX % width) + alien->positionX) - halfWidth, ((sampleY % height) + alien->positionY) - halfHeight, ((sampleZ % depth) + alien->positionZ) - halfDepth, 7, (func_800038E0_44E0() % 300) + 200);
			func_800DDE1C_ECDCC_S32(emitDebris, 255);
			SetGenericFlatEffectDelay(emitDebris, 1);
			func_801371B8_146168(0, 232, alien->positionX, alien->positionY, alien->positionZ, (f32) ((((f32) (func_800038E0_44E0() % 100)) / 500.0f) + 0.9));
			sampleX = (u16) func_800038E0_44E0();
			sampleY = (u16) func_800038E0_44E0();
			sampleZ = (u16) func_800038E0_44E0();
			func_800DFA34_EE9E4(((sampleX % width) + alien->positionX) - halfWidth, ((sampleY % height) + alien->positionY) - halfHeight, ((sampleZ % depth) + alien->positionZ) - halfDepth, (u16) ((func_800038E0_44E0() % 50) + 30), 0);
			func_800E35E0_F2590(120);
		}
		outer = 0;
		if (beamCount > 0)
		{
			do
			{
				segment = 1;
				halfDepth = alien->positionX;
				previousY = alien->positionY + 100;
				previousZ = alien->positionZ;
				beamLength = (s16) (((s16) ((func_800038E0_44E0() % 500) + 500)) / segmentCount);
				switch (beamCount)
				{
					case 1:
						angle = func_800038E0_44E0() % 65536;
						break;

					case 2:
						phaseOffset = (u16) (D_80052A8C * 12800);
						angle = ((alien->facing + (outer * ((s16) (65536 / beamCount)))) + phaseOffset) + 0x4000;
						break;

					case 4:
						phaseOffset = (u16) (D_80052A8C * 6400);
						angle = ((alien->facing + (outer * ((s16) (65536 / beamCount)))) + phaseOffset) + 0x4000;
						break;

				}

				phaseOffset = ((f64) beamLength) + ((f64) beamHeight);
				if ((segmentCount + 1) >= 2)
				{
					halfHeight = (s16) (32768 / segmentCount);
					do
					{
						randomY = alien->positionX;
						randomZ = alien->positionZ;
						randomX = GetTerrainHeightFixed(randomY, randomZ) >> 8;
						randomY += ((((f32) sins(angle)) / 32768.0) * beamLength) * segment;
						randomZ += ((-(((f32) coss(angle)) / 32768.0)) * beamLength) * segment;
						randomX += (((f32) sins((u16) (segment * halfHeight))) / 32768.0) * beamHeight;
						CreateLightningEffect(randomY, randomX, randomZ, halfDepth, previousY, previousZ, 1);
						halfDepth = randomY;
						previousY = randomX;
						previousZ = randomZ;
						segment++;
					}
					while (segment < (segmentCount + 1));
				}
				outer++;
			}
			while (outer < beamCount);
		}
	}
	else
	{
		if (phase == 80)
		{
			CreateColoredExplosionEffect(alienInstances[arg0].positionX, alien->positionY, alien->positionZ, alienTypes[27].collisionRadius, 0);
			func_800E35E0_F2590(255);
			StartFireEffect(alien->positionX, alien->positionY, alien->positionZ, (u16) (alienTypes[27].collisionRadius * 1.5), 80, 240, 120, 0);
			phase = alien->unk2C;
		}
		if ((phase >= 41) && (phase < 70))
		{
			volume = 1.2f;
			angle = (phase * 5000) - 400000;
			for (outer = 0; outer < 2; outer++)
			{
				randomY = alien->positionX;
				randomZ = alien->positionZ;
				GetTerrainHeightFixed(randomY, randomZ);
				randomY += ((((f32) sins(angle)) / 32768.0) * (alien->unk2C - 80)) * 30.0;
				randomZ += ((-(((f32) coss(angle)) / 32768.0)) * (alien->unk2C - 80)) * 30.0;
				func_801371B8_146168(0, 232, alien->positionX, alien->positionY, alien->positionZ, volume);
				func_800DFA34_EE9E4(randomY, GetTerrainHeightFixed(randomY, randomZ) >> 8, randomZ, 76, 0);
				angle += 2500;
			}

			phase = alien->unk2C;
		}
		if ((phase < 40) && (((phase % 10) == 0) || (phase == 1)))
		{
			depth = func_800038E0_44E0() % 400;
			depth += alien->positionX;
			depth -= 200;
			halfWidth = alien->positionY;
			height = ((func_800038E0_44E0() % 400) + alien->positionZ) - 200;
			sampleZ = (u16) func_800038E0_44E0();
			CreateLightningEffect(depth, halfWidth, height, ((sampleZ % 2000) + depth) - 1000, 3000, ((func_800038E0_44E0() % 2000) + height) - 1000, 5);
			if (alien->unk2C == 1)
			{
				CreateColoredExplosionEffect(depth, halfWidth, height, (u16) (alienTypes[27].collisionRadius * 2), 8);
				func_800B8D80_C7D30(depth, height, 1, 2);
				func_800BED24_CDCD4();
			}
			else
			{
				CreateColoredExplosionEffect(depth, halfWidth, height, alienTypes[27].collisionRadius, 8);
			}
			func_800E35E0_F2590(255);
		}
		phase = alien->pitch;
		if (phase < 3000)
		{
			alien->pitch = phase + 50;
		}
	}
}
