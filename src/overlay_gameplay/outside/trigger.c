#include <ultra64.h>
#include "common.h"
#include "core/alien_waves.h"
#include "core/linker_symbols.h"
#include "overlay_gameplay/outside/1312D0.h"
#include "overlay_gameplay/outside/B8290.h"
#include "overlay_gameplay/outside/linker_symbols.h"
#include "core/17EE0.h"
#include "overlay_gameplay/outside/108BF0.h"
#include "overlay_gameplay/outside/884C0.h"
#include "overlay_gameplay/outside/BF9C0.h"
#include "overlay_gameplay/outside/buildings.h"
#include "overlay_gameplay/outside/CFE30.h"
#include "overlay_gameplay/outside/missions.h"
#include "overlay_gameplay/outside/B49C0.h"
#include "core/loader.h"
#include "core/FD80.h"
#include "core/53F0.h"
#include "core/1B100.h"
#include "core/12C80.h"
#include "overlay_gameplay/outside/trigger.h"
#include "core/1050.h"
#include "overlay_level/greece/18D7E0.h"

void func_800AE2C0_BD270(void) {
	u8 i;
	for (i = 0; i < 0xD0; i++) {
		triggers[i].triggerType = 0;
	}
	D_8014F820 = 0;
	nextTrigger = 0;
}

void func_800AE3AC_BD35C(Unk80222A78 *arg0) {
	if (arg0->triggerType == 2 && (u32)(arg0->unk4 - D_80052A8C) >= 0x3Du &&
		(arg0->unkC == (void (*)(void *))func_800AFD48_BECF8 || arg0->unkC == 0)) {
		arg0->unk1 = (s8)((s16)alienWaves[arg0->unk9].xPosition >> 8);
		arg0->unk2 = (s8)((s16)alienWaves[arg0->unk9].yPosition >> 8);
	}
	triggers[0] = *arg0;
}

// US func_800AE454_BD404 (src: GUESS, high)
// EU func_800AE484_BDF64
s32 AddTrigger(Unk80222A78 *arg0) {
	if (nextTrigger >= 0xD0) {
		return -1;
	}
	if (arg0->triggerType == 2 && (u32)(arg0->unk4 - D_80052A8C) >= 0x3Du &&
		(arg0->unkC == (void (*)(void *))func_800AFD48_BECF8 || arg0->unkC == NULL)) {
		arg0->unk1 = (s8)(alienWaves[arg0->unk9].xPosition >> 8);
		arg0->unk2 = (s8)(alienWaves[arg0->unk9].yPosition >> 8);
	}
	triggers[nextTrigger] = *arg0;
	nextTrigger = nextTrigger + 1;
	return (s16)(nextTrigger - 1);
}

// guess_initAlienWaves
void func_800AE588_BD538(void) {
	s32 i;

	D_8014F820 = 0;
	D_8014F824 = 0;

	for (i = 0xD0; i--;) {
		if (triggers[i].triggerType == 2) {
			triggers[i].unk1 = (s8)(alienWaves[triggers[i].unk9].xPosition >> 8);
			triggers[i].unk2 = (s8)(alienWaves[triggers[i].unk9].yPosition >> 8);
		}
	}

	for (i = 0; i < 0xC0; i++) {
		D_80048038[i] = 0;
		alienWaves[i].aliveAlienCount = 0;
		alienWaves[i].stage = func_800B0F20_BFED0(alienWaves[i].xPosition, alienWaves[i].yPosition);
		alienWaves[i].unk13 = -1;
	}


	if (currentLevel != LEVEL_COMET) {
		func_8007562C_845DC();
		func_800B0830_BF7E0(beaconsDeployed);
		DeleteWaves(beaconsDeployed);
	}
}

// guess_checkTriggers
void func_800AE6CC_BD67C(void)
{
	u8 i;
	Unk80222A78 tmp;
	u8 shouldRun;
	u8 waveId1;
	u8 waveId0;

	for (i = 0; i < nextTrigger; i++)
	{
		shouldRun = 0;
		switch (triggers[i].triggerType)
		{

		case 1:

			if (currentShieldWallIndex == alienWaves[triggers[i].unk9].stage && ((-(triggers[i].unk1 - (D_80052B34->positionX >> 8))) < (triggers[i].unk1 - (D_80052B34->positionX >> 8)) ? (triggers[i].unk1 - (D_80052B34->positionX >> 8)) : (-(triggers[i].unk1 - (D_80052B34->positionX >> 8)))) < triggers[i].pad3 && ((-(triggers[i].unk2 - (D_80052B34->positionZ >> 8))) < (triggers[i].unk2 - (D_80052B34->positionZ >> 8)) ? (triggers[i].unk2 - (D_80052B34->positionZ >> 8)) : (-(triggers[i].unk2 - (D_80052B34->positionZ >> 8)))) < triggers[i].pad3)
			{
				waveId0 = alienWaves[triggers[i].unk9].unkD;
				waveId1 = alienWaves[triggers[i].unk9].unkC;
				if ((0xFF == waveId0) || (func_8000726C_7E6C(waveId0) != 0))
				{
					if ((0xFF == waveId1) || (func_8000726C_7E6C(waveId1) == 0))
					{
						shouldRun = 1;
					}
				}
			}
			break;

		case 2:
			if ((triggers[i].unkC == ((void (*)(void *))func_800AFD48_BECF8)) || (triggers[i].unkC == NULL))
			{
				if (currentShieldWallIndex != alienWaves[triggers[i].unk9].stage)
				{
					triggers[i].unk4++;
				}
			}
			if (D_8014F820 >= triggers[i].unk4)
			{
				shouldRun = 1;
			}
			break;

		case 9:
			if ((triggers[i].unkC == ((void (*)(void *))func_800AFD48_BECF8)) || (triggers[i].unkC == NULL))
			{
				if (currentShieldWallIndex != alienWaves[triggers[i].unk9].stage)
				{
					triggers[i].unk4++;
				}
			}
			if (D_8014F820 >= triggers[i].unk4)
			{
				waveId0 = alienWaves[triggers[i].unk9].unkD;
				waveId1 = alienWaves[triggers[i].unk9].unkC;
				if ((0xFF == waveId0) || (func_8000726C_7E6C(waveId0) != 0))
				{
					if ((0xFF == waveId1) || (func_8000726C_7E6C(waveId1) == 0))
					{
						shouldRun = 1;
					}
				}
			}
			break;

		case 3:
			if ((alienInstances[triggers[i].unk8].flags & 0x00300000))
			{
				shouldRun = 1;
			}
			break;

		case 7:
			if (alienInstances[triggers[i].unk8].flags & ALIEN_FLAG_HIT_FLASH)
			{
				shouldRun = 1;
			}
			break;

		case 5:
			if (D_80149440 == triggers[i].unk8)
			{
				shouldRun = 1;
			}
			break;

		case 4:
			if (vehicleInstances[triggers[i].unk8].hitPoints <= 0)
			{
				shouldRun = 1;
			}
			break;

		case 6:
			if (((buildingInstances[triggers[i].unk8].packedFlags >> 0xC) & 1) == 0)
			{
				shouldRun = 1;
			}
			break;

		case 8:
			if (D_80052540 == triggers[i].unk8)
			{
				shouldRun = 1;
			}
			break;

		case 10:
			if (alienWaves[triggers[i].unk9].aliveAlienCount == 0)
			{
				shouldRun = 1;
			}
			break;

		case 0:
			nextTrigger--;
			if (nextTrigger > i)
			{
				triggers[i] = triggers[nextTrigger];
				i--;
			}
			break;
		default:
			break;
		}

		if (shouldRun == 0)
		{
			continue;
		}
		{
			tmp = triggers[i];
			nextTrigger--;
			if (nextTrigger > i)
			{
				triggers[i] = triggers[nextTrigger];
				i--;
			}
			if (tmp.unkC != NULL)
			{
				tmp.unkC(&tmp);
			}
			else
			{
				func_800AFD48_BECF8(&tmp);
			}
		}
	}

	D_8014F820++;
}

void func_800AEBC4_BDB74(s32 arg0) {
	if (currentLevel == LEVEL_SIBERIA && currentShieldWallIndex == 3) {
		func_80013314_13F14();
		D_80052AE0 = gameplayMode;
		gameplayMode = GAMEPLAY_MODE_END_OF_LEVEL;
		return;
	}
	LaunchNextBeacon();
}

void func_800AEC34_BDBE4(void *arg0)
{
	Unk80222A78 sp28;
	s16 i;
	s16 tmp;
	for (i = 0; i < 0xD0; i++)
	{
		if (currentShieldWallIndex == alienWaves[triggers[i].unk9].stage)
		{
			triggers[i].triggerType = 0;
		}
	}

	if (D_80052AD0 != 0)
	{
		if (D_8004816A < ((u8)D_800314C4))
		{
			PlayLevelEndMusic();
		}
		func_80087E30_96DE0();

		sp28.triggerType = 2;
		sp28.unk1 = 0;
		sp28.unk2 = 0;
		sp28.pad3 = 0;
		sp28.unk8 = 0;sp28.unk4 = D_8014F820 + 0x12C;
		sp28.unk9 = 0;
		sp28.unkC = func_800AEBC4_BDB74;
		AddTrigger(&sp28);
		openCurrentStageGate();
	}
	tmp = ((currentLevel * 10) + currentShieldWallIndex) - 10;
	switch (tmp)
	{
	case 0:
		currentObjective = 6;
		break;

	case 1:
		currentObjective = 0xB;
		break;

	case 2:
		currentObjective = 0x10;
		break;

	case 3:
	case 4:
	case 5:
	case 6:
	case 7:
	case 8:
	case 9:
		break;

	case 10:
		currentObjective = 2;
		break;

	case 11:
		currentObjective = 6;
		break;

	case 12:
		currentObjective = 0xA;
		break;

	case 13:
		currentObjective = 0xD;
		break;

	case 14:
	case 15:
	case 16:
	case 17:
	case 18:
	case 19:
		break;

	case 20:
		currentObjective = 2;
		break;

	case 21:
		currentObjective = 5;
		break;

	case 22:
		currentObjective = 7;
		break;

	case 23:
	case 24:
	case 25:
	case 26:
	case 27:
	case 28:
	case 29:
		break;

	case 30:
		currentObjective = 2;
		break;

	case 31:
		currentObjective = 4;
		break;

	case 32:
		currentObjective = 6;
		break;

	case 33:
		currentObjective = 9;
		break;

	default:
		break;
	}
}

#ifdef DEMO_ALIEN_STRESS
// Profiling aid: in the attract demo, spawn extra copies of every ordinary alien wave around
// the original so the alien code runs with a crowd. -DDEMO_ALIEN_STRESS=n gives n copies in total;
// n = 1 adds none, as a control. The copies belong to the same wave.
#define DEMO_ALIEN_STRESS_COPIES DEMO_ALIEN_STRESS
static u8 demoAlienStressSpawning;
static const s16 demoAlienStressOffsets[8][2] = {
	{ 0x300, 0 }, { -0x300, 0 }, { 0, 0x300 }, { 0, -0x300 },
	{ 0x220, 0x220 }, { -0x220, 0x220 }, { 0x220, -0x220 }, { -0x220, -0x220 },
};
#endif

// Mod (Superhero): how far a wave member's extra alien appears from it, in X and in Z (0x100 is one tile)
#define MOD_WAVE_EXTRA_OFFSET 0x60

// Mod (Superhero): whether a wave member of this type may get an extra alien. Never for humans and HCUs, Black Adam, the
// Mutant, the Shield Generator and its gun emplacements, Drone Kings, Processors, bosses and their parts, the Mental
// HCU, and the level specials: Java's cable car Mantosaur and battery Brain blob, America's Doombomb, Siberia's
// Snowbeast, and the Comet's ScorpionKing (spawning one kills every other alien) and Tomegatherion arm (0x22).
// These are also the aliens that may be moved to make room for a Drone King (ModEvictForDroneKing).
s32 ModCanGetWaveExtra(u8 type)
{
	if (type <= ALIEN_HCU) {
		return 0;
	}
	if ((type == ALIEN_BLACK_ADAM) || (type == ALIEN_MUTANT) || (type == ALIEN_GUN_EMPLACEMENT) || (type == ALIEN_MENTAL_HCU)) {
		return 0;
	}
	if ((type >= ALIEN_SHIELD_GENERATOR) && (type <= 0x1F)) { // Shield Generator, Drone King, Processor, bosses and parts
		return 0;
	}
	switch (currentLevel) {
	case LEVEL_JAVA:
		return (type != 0x24) && (type != 0x25);
	case LEVEL_AMERICA:
		return type != ALIEN_AMERICA_DOOMBOMB;
	case LEVEL_SIBERIA:
		return type != 0x13;
	case LEVEL_COMET:
		return (type != 0x14) && (type != ALIEN_COMET_TOMEGATHERION_LEFT_ARM_2);
	}
	return 1;
}

// Mod (Superhero): whether extra aliens in this stage (counted from 0) of the level may be of this type: any of the level's
// new alien types, but in Siberia's stage 3, the one under water, only the Crab Gunner and the Vampire. (The Crab Brute's
// magma balls go out in water.)
static s32 ModCanBeWaveExtra(u8 type, u8 stage)
{
	if ((currentLevel == LEVEL_SIBERIA) && (stage == 2)) {
		return (type == ALIEN_SIBERIA_CRAB_GUNNER) || (type == ALIEN_SIBERIA_VAMPIRE);
	}
	return ModIsNewAlienType(type);
}

// Mod (Superhero): the type of a wave member's extra alien: a random one of those allowed in its stage, or a copy of the
// wave member on levels that have none
static u8 ModPickExtraWaveAlienType(u8 type, u8 stage)
{
	u8 newType;
	s32 count;
	s32 pick;

	count = 0;
	for (newType = 0; newType < 0x30; newType++) {
		if (ModCanBeWaveExtra(newType, stage)) {
			count++;
		}
	}
	if (count == 0) {
		return type;
	}
	pick = func_800038E0_44E0() % count;
	for (newType = 0; newType < 0x30; newType++) {
		if (ModCanBeWaveExtra(newType, stage)) {
			if (pick == 0) {
				break;
			}
			pick--;
		}
	}
	return newType;
}

// Mod (Superhero): gives a wave member that was just placed a 23.75 + 6.25 * level % chance (30% in Greece to 55% on the
// Comet), plus 10% for each stage of the level completed (counted by the beacons launched), of an extra alien beside it
// (see ModPickExtraWaveAlienType), in the same wave and following the same leader
static void ModSuperheroMaybeAddWaveExtra(u8 type, u8 original, u8 leaderId, u8 waveIndex)
{
	u8 extra;

	if (!(gameInfoFlags & D_80052ACD_FLAG_SUPERHERO_MODE) || !ModCanGetWaveExtra(type)) {
		return;
	}
	if ((func_800038E0_44E0() % 400) >= (95 + 25 * currentLevel + 40 * beaconsDeployed)) { // out of 400, for the quarter percents
		return;
	}
	extra = func_8007956C_8851C(ModPickExtraWaveAlienType(type, alienInstances[original].stage));
	if (extra == 0xFF) {
		return;
	}
	alienInstances[extra].parentIndex = leaderId;
	alienInstances[extra].waveIndex = waveIndex;
	alienInstances[extra].unk3D = alienWaves[waveIndex].unk13;
	alienWaves[waveIndex].aliveAlienCount++;
	alienInstances[extra].positionX = alienInstances[original].positionX + MOD_WAVE_EXTRA_OFFSET;
	alienInstances[extra].positionZ = alienInstances[original].positionZ + MOD_WAVE_EXTRA_OFFSET;
	alienInstances[extra].previousX = alienInstances[extra].positionX;
	alienInstances[extra].previousZ = alienInstances[extra].positionZ;
	func_8011E6FC_12D6AC(alienInstances[extra].positionX, alienInstances[extra].positionZ, &alienInstances[extra].positionY);
	alienInstances[extra].stage = func_800B0F20_BFED0(alienInstances[extra].positionX, alienInstances[extra].positionZ);
	alienInstances[extra].direction = alienInstances[extra].facing = alienInstances[original].direction;
	func_80080510_8F4C0(extra);
}

// spawn Alien Wave arg3 changes orientation?
u8 func_800AEE5C_BDE0C(s16 arg0, s16 arg1, u8 waveType, u8 arg3)
{
	Unk80222A78 sp68;
	u8 i;
	u8 leaderId;
	u8 followerIdx;
	AlienInstance *leaderGroup;

#ifdef DEMO_ALIEN_STRESS
	if (showDemoText && !demoAlienStressSpawning && waveType != ALIEN_WAVE_TYPE_PROCESSOR &&
		D_8003BCC0_3C8C0[waveType][0].alienTypeId != 0x1B) {
		s32 copy;

		demoAlienStressSpawning = 1;
		for (copy = 1; copy < DEMO_ALIEN_STRESS_COPIES; copy++) {
			func_800AEE5C_BDE0C(arg0 + demoAlienStressOffsets[(copy - 1) & 7][0] * (1 + ((copy - 1) >> 3)),
				arg1 + demoAlienStressOffsets[(copy - 1) & 7][1] * (1 + ((copy - 1) >> 3)), waveType, arg3);
		}
		demoAlienStressSpawning = 0;
	}
#endif
	leaderId = 0xFF;
	 // Wave type %d
	alienWaves[arg3].unk11 = 0;
	for (i = 0; i < 0xC; i++) {
		if (D_8003BCC0_3C8C0[waveType][i].alienTypeId == 0) {
			break;
		}
		if (i != 0) {
			followerIdx = func_8007956C_8851C(D_8003BCC0_3C8C0[waveType][i].alienTypeId);
			if (followerIdx == 0xFF) {
				break;
			}
			alienInstances[followerIdx].parentIndex = leaderId;
			((u8 *)leaderGroup)[i - 1] = followerIdx;
		} else {
			leaderId = func_8007956C_8851C(D_8003BCC0_3C8C0[waveType][i].alienTypeId);
			if (leaderId == 0xFF) {
				return 0;
			}
			leaderGroup = &alienInstances[alienInstances[leaderId].parentIndex];
			if (waveType == ALIEN_WAVE_TYPE_PROCESSOR) {
				sp68.triggerType = 3;
				sp68.unk8 = leaderId;
				sp68.unkC = func_800AEC34_BDBE4;
				AddTrigger(&sp68);
			}
			if (alienInstances[leaderId].typeIndex == ALIEN_TYPE_HARVESTER) {
				alienInstances[leaderId].unk26 = 4;
			}
			followerIdx = leaderId;
		}

		alienInstances[followerIdx].waveIndex = arg3;
		alienInstances[followerIdx].unk3D = alienWaves[arg3].unk13;
		alienWaves[arg3].aliveAlienCount++;
		alienInstances[followerIdx].positionX = D_8003BCC0_3C8C0[waveType][i].xOffset + arg0;
		alienInstances[followerIdx].positionZ = D_8003BCC0_3C8C0[waveType][i].zOffset + arg1;
		alienInstances[followerIdx].previousX = alienInstances[followerIdx].positionX;
		alienInstances[followerIdx].previousZ = alienInstances[followerIdx].positionZ;
		func_8011E6FC_12D6AC(alienInstances[followerIdx].positionX, alienInstances[followerIdx].positionZ, &alienInstances[followerIdx].positionY);
		alienInstances[followerIdx].stage = func_800B0F20_BFED0(alienInstances[followerIdx].positionX, alienInstances[followerIdx].positionZ);
		alienInstances[followerIdx].direction = alienInstances[followerIdx].facing = D_8003BCC0_3C8C0[waveType][i].unk4 + (alienWaves[arg3].alienYRotation << 8);
		func_80080510_8F4C0(followerIdx);
		ModSuperheroMaybeAddWaveExtra(D_8003BCC0_3C8C0[waveType][i].alienTypeId, followerIdx, leaderId, arg3); // Mod (Superhero)
	}

	return leaderId;
}

void func_800AF0C0_BE070(s16 arg0, s16 arg1, u8 arg2)
{
	s16 var_a1;

	if (currentLevel == LEVEL_AMERICA && (arg2 == 9 || arg2 == 8))
	{
		return;
	}

	var_a1 = GetTerrainHeightFixed(arg0, arg1) / 0x100;
	if ((alienTypes[arg2].flags & 0x81) != 0 && var_a1 < waterLevel)
	{
		var_a1 = waterLevel;
	}
	var_a1 += alienTypes[arg2].bodyHeight;
	CreateAlienSpawningBeamEffect(arg0, var_a1, arg1, alienTypes[arg2].collisionRadius * 1.5, 0xA0, 0xFF, 0, 0);
}

void func_800AF1F8_BE1A8(s16 arg0, s16 arg1, u8 arg2)
{
	u8 i;
	s16 temp, temp2;

	for (i = 0; i < 0xC; i++)
	{
		if (!D_8003BCC0_3C8C0[arg2][i].alienTypeId)
		{
			return;
		}
		temp = D_8003BCC0_3C8C0[arg2][i].xOffset + arg0;
		temp2 = D_8003BCC0_3C8C0[arg2][i].zOffset + arg1;
		func_800AF0C0_BE070(temp, temp2, D_8003BCC0_3C8C0[arg2][i].alienTypeId);
	}
}

void func_800AF324_BE2D4(s32 arg0) { func_80088000_96FB0(-1); }

// guess_initTriggers
void func_800AF348_BE2F8(s32 arg0) {
	Unk80222A78 tmp;
	tmp.unk8 = 0;
	tmp.triggerType = 2;
	tmp.unk4 = arg0 + D_8014F820;
	tmp.unkC = func_800AF324_BE2D4;
	AddTrigger(&tmp);
}

void func_800AF390_BE340(Unk80222A78 *arg0) {
	arg0->triggerType = 1;
	arg0->unkC = 0;
	AddTrigger(arg0);
}

// US func_800AF3B8_BE368 (src: GUESS, medium)
// EU func_800AF3E8_BEEC8
void QueuePositionalWaveRegeneration(Unk80222A78 *arg0) {
	s32 sp1C;

	sp1C = alienWaves[arg0->unk9].respawnsWhenDestroyed * 200;
	if (sp1C != 0) {
		 // Create positional %d in %d seconds
		arg0->triggerType = 2;
		arg0->unk4 = sp1C + D_8014F820;
		arg0->unkC = func_800AF390_BE340;
		AddTrigger(arg0);
		return;
	}
	 // Do not regenerate %d
}

// US func_800AF4A4_BE454 (src: GUESS, high)
// EU func_800AF4D4_BEFB4
void QueueWaveRegeneration(s32 arg0, s32 arg1, s32 arg2) {
	Unk80222A78 tmp;
	 // Wave regenerated %d in %d seconds
	tmp.triggerType = 9;
	tmp.unk1 = 0;
	tmp.unk2 = 0;
	tmp.unk4 = arg1 + D_8014F820;
	tmp.unkC = 0;
	tmp.unk9 = arg0;
	AddTrigger(&tmp);
	alienWaves[arg0].unk13 = arg2;
}

// US func_800AF52C_BE4DC (src: GUESS, high)
void SetWaveFailed(s32 arg0) {
	if ((D_80048038[arg0] == 1) || (D_80048038[arg0] == 0)) {
		 // Wave failed %d
		D_80048038[arg0] = 3;
		if (D_8014CFF0[arg0 * 2] != 0x93) {
			func_800AF764_BE714((s16)D_8014CFF0[arg0 * 2]);
		}
	}
}

// US func_800AF5B0_BE560 (src: GUESS, high)
void SetWaveSuccessful(s32 arg0) {
	if ((D_80048038[arg0] == 1) || (D_80048038[arg0] == 0)) {
		 // Wave successful %d
		D_80048038[arg0] = 2;
		if (D_8014CFF1[arg0 * 2] != 0x93) {
			func_800AF764_BE714((s16)D_8014CFF1[arg0 * 2]);
		}
	}
}


// US func_800AF634_BE5E4 (src: GUESS, medium)
// EU func_800AF664_BF144
void OnHarvesterWaveKilled(Unk80222A78 *arg0) {
	u8 alienIdx = arg0->unk8;
	AlienInstance *parent;
	s32 waveIndex;

	if (alienInstances[alienIdx].typeIndex == ALIEN_TYPE_HARVESTER) {
		parent = alienInstances + alienInstances[alienIdx].parentIndex;
		waveIndex = alienInstances[alienIdx].waveIndex;

		if ((parent->flags & ALIEN_FLAG_UNKF) != 0) {
			if (alienWaves[waveIndex].respawnsWhenDestroyed != 0) {
				QueueWaveRegeneration(waveIndex, alienWaves[waveIndex].respawnsWhenDestroyed * 0xC8, alienInstances[alienIdx].unk3D);
			}
		}
		if ((parent->flags & ALIEN_FLAG_UNKG) != 0) {
			SetWaveSuccessful(arg0->unk9);
			QueueMutantSpawn(alienWaves[waveIndex].xPosition, alienWaves[waveIndex].yPosition);
		} else {
			SetWaveFailed(arg0->unk9);
		}
	}
}

void func_800AF764_BE714(s16 arg0) {
	Unk80222A78 tmp;
	s32 idx;
	idx = arg0;
	tmp.unk9 = idx;
	tmp.unk4 = alienWaves[idx].spawnDelaySeconds + D_8014F820 + 0xA;
	tmp.triggerType = 2;
	tmp.unkC = func_800AFD48_BECF8;
	AddTrigger(&tmp);
}

void func_800AF9C0_BE970(Unk80222A78 *arg0)
{
	u8 alienIdx;

	alienIdx = func_8007956C_8851C(arg0->unk9);
	if (alienIdx != 0xFF)
	{
		alienInstances[alienIdx].parentIndex = arg0->unk8;
		alienInstances[alienIdx].positionX = (arg0->unk1 << 8) + 0x80;
		alienInstances[alienIdx].positionZ = (arg0->unk2 << 8) + 0x80;
		alienInstances[alienIdx].previousX = alienInstances[alienIdx].positionX;
		alienInstances[alienIdx].previousZ = alienInstances[alienIdx].positionZ;
		alienInstances[alienIdx].stage = func_800B0F20_BFED0(alienInstances[alienIdx].positionX, alienInstances[alienIdx].positionZ);
		func_8011E6FC_12D6AC(
			alienInstances[alienIdx].positionX,
			alienInstances[alienIdx].positionZ,
			&alienInstances[alienIdx].positionY);
		if (arg0->unk8 != 0xFF)
		{
			alienInstances[alienIdx].direction = alienInstances[arg0->unk8].direction;
		}
	}
}

void func_800AFA98_BEA48(Unk80222A78 *arg0) {
	Unk80222A78 tmp;
	func_800AF0C0_BE070((s16)((arg0->unk1 << 8) + 0x80), (s16)((arg0->unk2 << 8) + 0x80), arg0->unk9);
	tmp.unk1 = arg0->unk1;
	tmp.unk2 = arg0->unk2;
	tmp.unk9 = arg0->unk9;
	tmp.unk8 = arg0->unk8;
	tmp.unk4 = D_8014F820 + 0x12;
	tmp.triggerType = 2;
	tmp.unkC = func_800AF9C0_BE970;
	AddTrigger(&tmp);
}

void func_800AFB38_BEAE8(s16 arg0, s16 arg1, s32 arg2, s32 arg3, s32 arg4) {
	Unk80222A78 tmp;
	tmp.unk1 = arg0 >> 8;
	tmp.unk2 = arg1 >> 8;
	tmp.unk9 = arg2;
	tmp.unk8 = arg3;
	tmp.unk4 = arg4 + D_8014F820;
	tmp.triggerType = 2;
	tmp.unkC = func_800AFA98_BEA48;
	AddTrigger(&tmp);
}

// US func_800AFBA4_BEB54 (src: GUESS, medium)
// EU func_800AFBD4_BF6B4
void QueueMutantSpawn(s16 arg0, s16 arg1) {
	func_800AFB38_BEAE8(arg0, arg1, 0x16, 0xFF, 0x96);
	QueueMessage(0x18);
	D_80031410 = 1;
}

void func_800AFBF8_BEBA8(Unk80222A78 *arg0)
{
	Unk80222A78 tmp;
	s32 var1;
	s32 var2;
	s32 var3;
	s32 var4;
	s32 var5;
	u8 alienIdx;
	s32 var6;
	u8 waveIdx;
	waveIdx = arg0->unk9;
	alienIdx = func_800AEE5C_BDE0C(alienWaves[waveIdx].xPosition, alienWaves[waveIdx].yPosition, alienWaves[waveIdx].waveTypeId, waveIdx);
	D_80048038[waveIdx] = 1;
	if ((*(alienWaves + waveIdx)).waveTypeId == 0x1C)
	{
		tmp.unk1 = (s8)(((s16)alienWaves[waveIdx].xPosition) >> 8);
		tmp.unk2 = (s8)(((s16)alienWaves[waveIdx].yPosition) >> 8);
		tmp.unkC = func_800B0390_BF340;
		tmp.triggerType = 3;
		tmp.unk8 = alienIdx;
		if (AddTrigger(&tmp) == (-1))
		{
			QueueMessage(7);
			func_800AE3AC_BD35C(&tmp);
		}
	}
	if (alienInstances[alienIdx].typeIndex == ALIEN_TYPE_HARVESTER)
	{
		tmp.unk9 = waveIdx;
		tmp.unk8 = alienIdx;
		tmp.unkC = OnHarvesterWaveKilled;
		tmp.triggerType = 3;
		AddTrigger(&tmp);
		return;
	}
	if (arg0->pad3 != 0)
	{
		arg0->unkC = QueuePositionalWaveRegeneration;
		arg0->triggerType = 0xA;
		AddTrigger(arg0);
	}
}

void func_800AFD48_BECF8(Unk80222A78 *arg0) {
	Unk80222A78 tmp;
	u8 waveIdx;

	waveIdx = arg0->unk9;
	func_800AF1F8_BE1A8(alienWaves[waveIdx].xPosition, alienWaves[waveIdx].yPosition, alienWaves[waveIdx].waveTypeId);
	tmp.unk4 = D_8014F820 + 0x12;
	tmp.triggerType = 2;
	tmp.unkC = func_800AFBF8_BEBA8;
	tmp.unk9 = waveIdx;
	if (arg0->triggerType == 1 && D_8003BCC0_3C8C0[(s8)alienWaves[waveIdx].waveTypeId][0].alienTypeId != 0x19) {
		tmp.unk1 = arg0->unk1;
		tmp.unk2 = arg0->unk2;
		tmp.pad3 = arg0->pad3;
	} else {
		tmp.pad3 = 0;
	}
	if (D_8003BCC0_3C8C0[(s8)alienWaves[waveIdx].waveTypeId][0].alienTypeId == 0x19) {
		QueueMessage(0x17);
		func_800BECE0_CDC90();
	}
	AddTrigger(&tmp);
}

void func_800AFE68_BEE18(Unk80222A78 *arg0)
{
	s32 sp34;
	s32 sp30;
	s32 sp2C;
	s32 sp28;
	s32 sp24;
	s32 sp20;
	s32 temp;
	s16 sp22;
	if (alienInstances[arg0->unk8].typeIndex == ALIEN_TYPE_HARVESTER)
	{
		sp24 = alienInstances[arg0->unk8].positionX;
		sp20 = alienInstances[arg0->unk8].positionZ;
		sp24 -= (400.0 * ((((f32)coss(alienInstances[arg0->unk8].direction))) * (1.0 / 32768.0)));
		sp20 -= (400.0 * ((((f32)sins(alienInstances[arg0->unk8].direction))) * (1.0 / 32768.0)));

		func_800AFB38_BEAE8((s16)sp24, sp20, arg0->unk9, arg0->unk8, 0);
	}
}

void func_800AFF9C_BEF4C(s32 arg0, s32 arg1, s32 arg2) {
	Unk80222A78 tmp;
	tmp.triggerType = 2;
	tmp.unk8 = arg0;
	tmp.unk9 = arg1;
	tmp.unk4 = arg2 + D_8014F820;
	tmp.unkC = func_800AFE68_BEE18;
	AddTrigger(&tmp);
}

void func_800AFFF0_BEFA0(s32 arg0) {
	D_801493E0 = 0;
}

void func_800B0068_BF018(void *arg0) {
	Unk80222A78 tmp;
	tmp.triggerType = 2;
	tmp.unk4 = D_8014F820 + 0x20;
	tmp.unkC = func_800AFFF0_BEFA0;
	func_800FDEA8_10CE58(D_80052B2C, 1);
	D_801493E2 = 0;
	CreateAlienSpawningBeamEffect(D_80052B34->positionX, D_80052B34->positionY, D_80052B34->positionZ, -0x64, 0xA0, 0xFF, 0, 1);
	SetVehicleForwardSpeed(D_80052B34, 0);
	AddTrigger(&tmp);
}

void func_800B018C_BF13C(s32 arg0) {
	Unk80222A78 tmp;
	func_80013314_13F14();
	gameplayMode = GAMEPLAY_MODE_END_OF_LEVEL;
	tmp.triggerType = 2;
	tmp.unk4 = D_8014F820 + 0xC8;
	tmp.unkC = func_800B0068_BF018;
	AddTrigger(&tmp);
}

// AI - End-of-level trigger callback; on the final level (currentLevel==LEVEL_COMET) requests the end-game credits via func_80006DAC_79AC(0x50, 2).
void func_800B01E4_BF194(void *arg0) {
	Unk80222A78 tmp;
	PlayLevelEndMusic();
	if (gameInfoFlags & 0x10) {
		func_80006DAC_79AC(0x50, 1);
		return;
	}
	if (currentLevel != LEVEL_COMET) {
		tmp.triggerType = 2;
		tmp.unk4 = D_8014F820 + 0x3C;
		tmp.unkC = func_800B018C_BF13C;
		AddTrigger(&tmp);
		func_80006DAC_79AC(0x96, 2);
		return;
	}
	func_80006DAC_79AC(0x50, 2);
}

// AI - After boss spawn, schedules the end-of-level callback func_800B01E4_BF194 (skipped on the final level 5).
void func_800B0288_BF238(s32 arg0) {
	Unk80222A78 tmp;
	tmp.triggerType = 2;
	if (currentLevel != LEVEL_GREECE) {
		if (currentLevel == LEVEL_COMET) {
			return;
		}
		tmp.unk4 = D_8014F820 + 0x10E;
	} else {
		tmp.unk4 = D_8014F820 + 0x172;
	}
	tmp.unkC = func_800B01E4_BF194;
	AddTrigger(&tmp);
}

void func_800B02FC_BF2AC(Unk80222A78 *arg0) {
	u8 idx = arg0->unk2;
	D_8014F828 += 1;
	alienInstances[idx].flags |= (1 << (arg0->unk1 + 0xB));
}

// AI - Schedules the end-of-level callback func_800B01E4_BF194; used on the final level after the last alien is defeated.
void func_800B034C_BF2FC(void) {
	Unk80222A78 tmp;
	tmp.triggerType = 2;
	tmp.unk4 = D_8014F820 + 0x50;
	tmp.unkC = func_800B01E4_BF194;
	AddTrigger(&tmp);
}

void func_800B0390_BF340(Unk80222A78 *arg0) {
	func_800AE2C0_BD270();
	D_80157F94 = arg0->unk8;
	RunLevelMissionFunction(0x14, 0); // 0x14 leads to boss fight cutscene in levels 1-4
}

// https://decomp.me/scratch/67lnk
// AI - Spawns the level's boss alien with followers and schedules the follow-up end-of-level callback.
// US func_800B03CC_BF37C (src: GUESS, medium)
u8 AddBossComponent(u8 arg0, s16 arg1, s16 arg2)
{
	Unk80222A78 sp60;
	u8 temp_v0;
	u8 temp_v1;
	s16 i;
	AlienInstance *parentAlien;

	u8 followerId;
	if (currentLevel != LEVEL_COMET)
	{
		func_80011A40_12640(6, D_8006AA70);
	}
	temp_v0 = func_8007956C_8851C(D_8003CEC0_3DAC0[arg0].slots[0].type);
	temp_v1 = temp_v0;
	if (temp_v0 == 0xFF)
	{
		return 0xFF;
	}

	alienInstances[temp_v0].positionX = arg1;
	alienInstances[temp_v0].positionZ = arg2;
	alienInstances[temp_v0].stage = (u8)func_800B0F20_BFED0(arg1, arg2);
	alienInstances[temp_v0].unk2C = 0;
	if (currentLevel == LEVEL_COMET)
	{
		alienInstances[temp_v0].direction = 0;
		alienInstances[temp_v0].facing = alienInstances[temp_v0].direction;
	}
	else
	{
		alienInstances[temp_v0].direction = 0x4000;
		alienInstances[temp_v0].facing = alienInstances[temp_v0].direction;
	}
	parentAlien = &alienInstances[alienInstances[temp_v0].parentIndex];
	*((s16 *)&parentAlien->unk24) = arg1;
	*((s16 *)&parentAlien->unk26) = arg2;
	D_80140AC4_14FA74 = &alienInstances[temp_v0];
	D_80140AB0_14FA60[0] = &alienInstances[temp_v0];

	for (i = 1; i < 5; i++)
	{
		if (D_8003CEC0_3DAC0[arg0].slots[i].type == 0)
		{
			break;
		}
		followerId = func_8007956C_8851C(D_8003CEC0_3DAC0[arg0].slots[i].type);
		if (followerId == 0xFF)
		{
			alienInstances[temp_v0].flags |= 1 << (i + 0xB);
		}
		else
		{
			alienInstances[followerId].positionX = D_8003CEC0_3DAC0[arg0].slots[i].relX + arg1;
			alienInstances[followerId].positionZ = arg2 - D_8003CEC0_3DAC0[arg0].slots[i].relZ;
			alienInstances[followerId].parentIndex = temp_v0;
			alienInstances[followerId].stage = alienInstances[temp_v0].stage;
			sp60.unk2 = (s8)temp_v0;
			sp60.unk1 = i;
			sp60.triggerType = 3;
			sp60.unk8 = followerId;
			sp60.unkC = func_800B02FC_BF2AC;
			AddTrigger(&sp60);
			((u8 *)parentAlien)[i - 1] = followerId;
			D_80140AB0_14FA60[i] = &alienInstances[followerId];
		}
	}

	sp60.triggerType = 3;
	sp60.unk8 = temp_v1;
	sp60.unkC = func_800B0288_BF238;
	AddTrigger(&sp60);
	D_8013D8C0_14C870[0] = 0;
	D_8014F828 = 0;
	D_801493E2 = 1;
	return temp_v0;
}

void func_800B06C4_BF674(Unk80222A78 *arg0) {
	AddBossComponent(arg0->unk8, (s16)((arg0->unk1 << 8) + 0x80), (s16)((arg0->unk2 << 8) + 0x80));
}

// Spawn boss alien at position, kind of
void func_800B0710_BF6C0(s16 arg0, s16 arg1)
{
	u8 levelIdx;
	u8 alienTypeId;
	s16 y;
	Unk80222A78 tmp;
	s32 g2, g3, g4, g5;

	levelIdx = (currentLevel - 1);
	alienTypeId = D_8003CEC0_3DAC0[levelIdx].slots[0].type;
	y = (GetTerrainHeightFixed(arg0, arg1) >> 8) + alienTypes[alienTypeId].bodyHeight;
	CreateAlienSpawningBeamEffect(arg0, y, arg1, D_8013D91C[currentLevel].unk2, 0xA0, 0xFF, 0, 0);
	func_800BECF0_CDCA0();
	tmp.unk1 = arg0 >> 8;
	tmp.unk2 = arg1 >> 8;
	tmp.unk8 = levelIdx;
	tmp.triggerType = 2;
	tmp.unk4 = D_8014F820 + 0x12;
	tmp.unkC = func_800B06C4_BF674;
	AddTrigger(&tmp);
}

void func_800B0830_BF7E0(s32 arg0)
{
	AlienWaveInstance *new_var;
	s32 v0;
	Unk80222A78 *a0;
	v0 = nextTrigger;
	while (v0--)
	{
		a0 = &triggers[v0];
		if (((a0->unkC == (void (*)(void *))func_800AFD48_BECF8) || (a0->unkC == 0)) &&
			(*(new_var = &alienWaves[a0->unk9])).waveTypeId == 0x1F &&
			((*new_var).stage < arg0))
		{
			a0->triggerType = 0;
			D_80048038[a0->unk9] = 0;
		}
	}
}

// US func_800B08DC_BF88C (src: GUESS, medium)
void DeleteWaves(s32 arg0)
{
	s32 v0 = nextTrigger;
	Unk80222A78 *a0;
	while (v0--)
	{
		a0 = &triggers[v0];
		if (((a0->unkC == (void (*)(void *))func_800AFD48_BECF8) || (a0->unkC == 0)) &&
			D_8003BCC0_3C8C0[alienWaves[a0->unk9].waveTypeId][0].alienTypeId != 0x18 &&
			(alienWaves[a0->unk9].stage < arg0))
		{
			if (((!a0->unkC) && (!a0->unkC)) && (!a0->unkC))
			{
			}
			a0->triggerType = 0;
		}
	}
}

