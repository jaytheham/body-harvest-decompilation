#include <ultra64.h>
#include "common.h"
#include "core/linker_symbols.h"
#include "overlay_gameplay/outside/101840.h"
#include "overlay_gameplay/outside/linker_symbols.h"
#include "overlay_gameplay/outside/108BF0.h"
#include "overlay_gameplay/outside/1312D0.h"
#include "overlay_gameplay/outside/884C0.h"
#include "overlay_gameplay/outside/CFE30.h"
#include "overlay_gameplay/outside/F9230.h"
#include "overlay_gameplay/outside/missions.h"
#include "overlay_gameplay/outside/cheats.h"
#include "overlay_gameplay/outside/B49C0.h"
#include "overlay_gameplay/outside/148000.h"
#include "core/1B100.h"
#include "core/1050.h"
#include "overlay_gameplay/outside/trigger.h"

Cheat cheatData[21] = {
	{ "annul", CheatKillNearbyAliens },
	{ "zfarewell", CheatCompleteLevel },
	{ "arsenal", CheatGiveWeapons },
	{ "durable", CheatRestorePlayerVehicle },
	{ "zwander", CheatEnableWanderMode },
	{ "snuffle", CheatToggleAlternateWeapons },
	{ "zaward", CheatUnlockAllLevels },
	{ "zsnared", CheatFreezeAliens },
	{ "zfreed", CheatUnfreezeAliens },
	{ "alfa", CheatSpawnAlphaWeaponPowerUps },
	{ "surreal", CheatToggleWobblingBuildings },
	{ "zdefender", CheatToggleShield },
	{ "bleed", CheatDamagePlayerVehicle },
	{ "suffer", CheatTurnHarvestersIntoMutants },
	{ "weasel", CheatToggleBlackAdamModel },
	{ "useful", CheatCollectAlienArtifacts },
	{ "banana", CheatMakeAdamTall },
	{ "dwarf", CheatMakeAdamShort },
	{ "dundee", CheatPlayScottishDance },
	{ "lard", CheatEnableFatAlienLegs },
	{ "feeble", CheatToggleWeakAliens }
};

// Cheat Annull - Kill all aliens within 0xA00 horizontal units of player
// US func_800731B0_82160 (src: GUESS, high)
// EU func_800731E0_82CC0
void CheatKillNearbyAliens(void)
{
	int new_var;
	AlienInstance *alien;
	s32 i;
	s32 temp;
	s32 adist;
	if (D_80052ACA == GAME_PHASE_BOSS)
	{
		return;
	}
	if (!(currentControllerStates[0].button & BUTTON_D_LEFT))
	{
		return;
	}
	temp = 0xFE;
	alien = &alienInstances[temp];
	i = temp;
	do
	{
		if (((alien->typeIndex >= ALIEN_TYPE_HCU) || ((alien->typeIndex == ALIEN_TYPE_HUMAN) && (alien->unk24 == 1))) && (!(alien->flags & ALIEN_FLAG_DEAD)))
		{
			temp = alien->positionX - currentPlayerVehicle->positionX;
			if (((temp >= 0) ? (temp) : (-temp)) < 0xA00)
			{
				new_var = alien->positionZ - currentPlayerVehicle->positionZ;
				temp = new_var;
				adist = (temp >= 0) ? (temp) : (-temp);
				if (adist < 0xA00)
				{
					func_80088760_97710(alien);
				}
			}
		}
		alien--;
	} while (i--);
}

// Cheat ZFarewell - Proceed to next level
// US func_800732C8_82278 (src: GUESS, high)
// EU func_800732F8_82DD8
void CheatCompleteLevel() {
	transitionRequest = 2;
	D_80052AD0 = 0;
}

// Cheat Arsenal - Give player weapons and ammo
// US func_800732E0_82290 (src: GUESS, high)
// EU func_80073310_82DF0
void CheatGiveWeapons() {
	AddInventoryItem(ITEM_MACHINE_GUN, 0x3E7); // a0 = itemId, a1 = quantity. 999 Machine gun all levels
	if (currentLevel == LEVEL_GREECE) {
		AddInventoryItem(7, 3); // 3 T. N. T.
		AddInventoryItem(8, -0x8000); // unlimited Sunshield
		AddInventoryItem(0xA, 0x64); // 100 Tri-Spinner
		return;
	}
	if (currentLevel == LEVEL_JAVA) {
		AddInventoryItem(3, 0x64); // 100 shotgun
		AddInventoryItem(4, 0x32); // 50 rifle
		AddInventoryItem(9, 0x14); // 20 grenades
		AddInventoryItem(0xA, 0x64); // 100 Starburst
		return;
	}
	if (currentLevel == LEVEL_AMERICA) {
		AddInventoryItem(3, 0x64); // 100 shotgun
		AddInventoryItem(4, 0x32); // 50 rifle
		AddInventoryItem(0xA, 0x64); // 100 Lightning Gun
		return;
	}
	if (currentLevel == LEVEL_SIBERIA) {
		AddInventoryItem(3, 0x64); // 100 shotgun
		AddInventoryItem(4, 0x32); // 50 rifle
		AddInventoryItem(6, 0x19); // 25 rockets
		AddInventoryItem(0xA, 0x64); // 100 Disruptor
		return;
	}
	// else Comet
	AddInventoryItem(3, 0x64); // 100 shotgun
	AddInventoryItem(4, 0x32); // 50 rifle
	AddInventoryItem(6, 0x19); // 25 rockets
	AddInventoryItem(7, 3); // 3 TNT
}

// Cheat Durable - Restore current vehicle health and fuel, and ???
// US func_80073428_823D8 (src: GUESS, high)
// EU func_80073458_82F38
void CheatRestorePlayerVehicle() {   
	currentPlayerVehicle->hitPoints = (u16) vehicleTypes[currentPlayerVehicle->typeIndex].hitPoints;
	currentPlayerVehicle->fuel = (s16) (vehicleTypes[currentPlayerVehicle->typeIndex].maxFuel << 8);
	func_800FD410_10C3C0(&(vehicleTypes[currentPlayerVehicle->typeIndex]));
}

// doWanderingCheatEffect
void func_800734AC_8245C() {
	s32 var_v0 = currentPlayerVehicle->positionX;
	s32 var_v1 = currentPlayerVehicle->positionZ;

	D_801591AC = 5;
	var_v0 += currentControllerStates[0].stick_x * 4;
	var_v1 -= currentControllerStates[0].stick_y * 4;
	// Wandering is limited to +/- 27648, staying inside the outer shield walls
	if (var_v0 < -0x6C00) {
		var_v0 = -0x6C00;
	}
	if (var_v1 < -0x6C00) {
		var_v1 = -0x6C00;
	}
	if (var_v0 >= 0x6C01) {
		var_v0 = 0x6C00;
	}
	if (var_v1 >= 0x6C01) {
		var_v1 = 0x6C00;
	}

	SetVehiclePositionX(currentPlayerVehicle, (f32) var_v0);
	SetVehiclePositionY(currentPlayerVehicle, (f32) (GetSurfaceHeightAboveWater((s16) var_v0, (s16) var_v1) + 0xC8));
	SetVehiclePositionZ(currentPlayerVehicle, (f32) var_v1);
	currentPlayerVehicle->facing = -0x4000;
	currentPlayerVehicle->yawVelocity = 0;
	currentPlayerVehicle->incrementX = 0.0f;
	currentPlayerVehicle->incrementY = 0.0f;
	currentPlayerVehicle->incrementZ = 0.0f;
	currentPlayerVehicle->direction = -0x4000;
	SetVehicleForwardSpeed(currentPlayerVehicle, 0.0f);
	currentPlayerVehicle->flags = (u16) (currentPlayerVehicle->flags | VEHICLE_FLAG_AIRBORNE);
	if (currentControllerStates[0].button & BUTTON_Z) {
		currentPlayerVehicle->flags = (u16) (currentPlayerVehicle->flags | VEHICLE_FLAG_NEEDS_COLLISION);
		func_800762A8_85258(func_800734AC_8245C);
		D_801591AC = 0;
	}
}

// Cheat Wander - Move player around with left stick
// US func_8007364C_825FC (src: GUESS, high)
// EU func_8007367C_8315C
void CheatEnableWanderMode(void) {
	AddMissionCallback(func_800734AC_8245C);
}

// Cheat ZSnared - Freeze all aliens
// US func_80073670_82620 (src: GUESS, high)
// EU func_800736A0_83180
void CheatFreezeAliens() {
	D_8004D148 = 0;
}

// Cheat ZFreed - Unfreeze all aliens
// US func_8007367C_8262C (src: GUESS, high)
// EU func_800736AC_8318C
void CheatUnfreezeAliens() {
	D_8004D148 = 1;
}

// Cheat Alfa - Spawn 4 Alpha tank ammo PowerupItems around player
// actual cheat entry is A → D-Left → Z → A ... cheat websites including GameFAQs have this wrong
// US func_8007368C_8263C (src: GUESS, high)
// EU func_800736BC_8319C
void CheatSpawnAlphaWeaponPowerUps(void) {
	func_800A8A68_B7A18((s16) (currentPlayerVehicle->positionX + 0x64), (s16) (currentPlayerVehicle->positionY - 0xFA), currentPlayerVehicle->positionZ, 0x15); // 20 fragcannon
	func_800A8A68_B7A18((s16) (currentPlayerVehicle->positionX + 0x64), (s16) (currentPlayerVehicle->positionY + 0xFA), currentPlayerVehicle->positionZ, 0x17); // 3 resonators
	func_800A8A68_B7A18((s16) (currentPlayerVehicle->positionX - 0xC8), (s16) (currentPlayerVehicle->positionY - 0xC8), currentPlayerVehicle->positionZ, 0x18); // 5 plasma bombs
	func_800A8A68_B7A18((s16) (currentPlayerVehicle->positionX - 0xC8), (s16) (currentPlayerVehicle->positionY + 0xC8), currentPlayerVehicle->positionZ, 0x19); // 30 laser missiles
}

// Cheat Snuffle - Increase weapon power?
// US func_8007377C_8272C (src: GUESS, medium)
// EU func_800737AC_8328C
void CheatToggleAlternateWeapons() {
	gameInfoFlags ^= D_80052ACD_FLAG_CHEAT_SNUFFLE;
}

// Cheat ZAward - Unlock all levels for Replay Level option (must save game)
// US func_80073794_82744 (src: GUESS, high)
// EU func_800737C4_832A4
void CheatUnlockAllLevels() {
	levelsCompleted = 5;
}

// Cheat Surreal - Buildings change size
// US func_800737A4_82754 (src: GUESS, high)
// EU func_800737D4_832B4
void CheatToggleWobblingBuildings() {
	D_80159320 ^= 0x80;
}

// Cheat ZDefender - Add or remove player shield
// US func_800737BC_8276C (src: GUESS, high)
// EU func_800737EC_832CC
void CheatToggleShield(void) {
	if (!(currentPlayerVehicle->flags & VEHICLE_FLAG_SHIELDED)) {
		AddShield(2, (u8)D_80149440);
		return;
	}
	DeleteShieldEntry(2, (u8)D_80149440);
}

// Cheat Bleed - Deal 0x7FFF damage to player vehicle
// US func_80073814_827C4 (src: GUESS, high)
// EU func_80073844_83324
void CheatDamagePlayerVehicle() {
	func_80124118_1330C8(currentPlayerVehicle, 0x7FFF);
}

// Cheat Suffer - Turn Harvesters into Mutants
// US func_8007383C_827EC (src: GUESS, high)
// EU func_8007386C_8334C
void CheatTurnHarvestersIntoMutants(void) {
	s32 i;
	s32 index;
	AlienInstance *alien;

	for (i = D_8014D509; i < D_8014D50A; i++) {

		index = D_8014D408[i];
		alien = &alienInstances[index];
		if (alien->typeIndex == ALIEN_TYPE_HARVESTER) {
			alien->unk24 = 6;
			func_80087AAC_96A5C(index);
			QueueMutantSpawn(alien->positionX, alien->positionZ);
			alien->unk26 = 4;
		}
	}
}

// Cheat Weasel - use Black Adam model for player
// US func_8007391C_828CC (src: GUESS, high)
// EU func_8007394C_8342C
void CheatToggleBlackAdamModel() {
	gameInfoFlags ^= D_80052ACD_FLAG_USE_BLACK_ADAM_MODEL;
}

// Cheat Useful -  Gain all alien artifacts
// US func_80073934_828E4 (src: GUESS, high)
// EU func_80073964_83444
void CheatCollectAlienArtifacts() {
	s32 temp_v0;

	temp_v0 = (s16) alienArtefacts >> ((currentLevel * 3) - 3);
	if (!(temp_v0 & 1)) {
		D_8004DC5E += 1;
	}
	if (!(temp_v0 & 2)) {
		D_8004DC5E += 1;
	}
	if (!(temp_v0 & 4)) {
		D_8004DC5E += 1;
	}
	alienArtefacts |= 7 << ((currentLevel * 3) - 3);
}

// Cheat Dwarf - Make Adam really short
// US func_800739B8_82968 (src: GUESS, high)
// EU func_800739E8_834C8
void CheatMakeAdamShort() {
	D_80157A3C = 0x68;
}

// Cheat Banana - Make Adam really tall
// US func_800739C8_82978 (src: GUESS, high)
// EU func_800739F8_834D8
void CheatMakeAdamTall() {
	D_80157A3C = 0x22;
}

// Cheat Dundee - Make Adam dance
// US func_800739D8_82988 (src: GUESS, high)
// EU func_80073A08_834E8
void CheatPlayScottishDance() {
	PlayScottishDanceAnimation();
}

// Cheat Lard - Make alien legs fat
// US func_800739F8_829A8 (src: GUESS, high)
// EU func_80073A28_83508
void CheatEnableFatAlienLegs() {
	D_8013FCD0_14EC80 = 1;
}

// Cheat Feeble - Make bosses weak (actually all aliens?)
// US func_80073A08_829B8 (src: GUESS, high)
// EU func_80073A38_83518
void CheatToggleWeakAliens() {
	s32 x = D_8013BD04_14ACB4;
	D_8013BD04_14ACB4 = x == 0;
}

// addCharToCheatInputBuffer
void func_80073A20_829D0(u8 arg0) {
  u8 *var_v0 = &cheatInputBuffer[9];
  s32 haveShiftedAllChars = 0;
  if (isCheatingEnabled == 0)
  {
	return;
  }
  haveShiftedAllChars |= 1;
  if (haveShiftedAllChars != 0)
  {
	for (var_v0 = &cheatInputBuffer[9];;) {
	  haveShiftedAllChars = var_v0-- < &cheatInputBuffer[2];
	  var_v0[1] = var_v0[0];
	  if (haveShiftedAllChars) {
		break;
	  }
	}
  }
  cheatInputBuffer[0] = arg0;
}

// initCheating
void func_80073A74_82A24(void) {
	s32 inputBufferIndex;
	u8 saveFileName[7];

	inputBufferIndex = 0xA;
	getSaveFileName(currentSaveFileIndex, saveFileName);
	while (inputBufferIndex--) {
		cheatInputBuffer[inputBufferIndex] = '-';
	}
	D_8014945C = 0;
	if ((saveFileName[0] == 'I') &&
		(saveFileName[1] == 'C') && 
		(saveFileName[2] == 'H') &&
		(saveFileName[3] == 'E') &&
		(saveFileName[4] == 'A') &&
		(saveFileName[5] == 'T')) {
		isCheatingEnabled = 1;
		return;
	}
	isCheatingEnabled = 0;
}

// activateCheat
void func_80073B30_82AE0(s32 arg0)
{
  QueueMessage((s16) (arg0 + 0x77));
  cheatData[arg0].cheatFunc();
}

// Update cheat input buffer and check for cheat codes
void func_80073B78_82B28(void)
{
	s32 bufferIndex;
	s32 charIndex;
	s32 var_s0;
	if ((currentControllerStates[0].button == BUTTON_NONE) || (D_8014945C != 1))
	{
		if ((currentControllerStates[0].button != BUTTON_NONE) && (D_8014945C == 0))
		{
			switch ((s32)currentControllerStates[0].button)
			{
			case BUTTON_A:
				func_80073A20_829D0('a');
				break;

			case BUTTON_B:
				func_80073A20_829D0('b');
				break;

			case BUTTON_C_LEFT:
				func_80073A20_829D0('w');
				break;

			case BUTTON_C_DOWN:
				func_80073A20_829D0('s');
				break;

			case BUTTON_C_UP:
				func_80073A20_829D0('n');
				break;

			case BUTTON_C_RIGHT:
				func_80073A20_829D0('e');
				break;

			case BUTTON_Z:
				func_80073A20_829D0('f');
				break;

			case BUTTON_D_UP:
				func_80073A20_829D0('u');
				break;

			case BUTTON_D_DOWN:
				func_80073A20_829D0('d');
				break;

			case BUTTON_D_LEFT:
				func_80073A20_829D0('l');
				break;

			case BUTTON_D_RIGHT:
				func_80073A20_829D0('r');
				break;
			}

			D_8014945C = 1;
		}
		else
		{
			D_8014945C = 0;
		}
		for (var_s0 = 0x15; var_s0--;)
		{
			for (bufferIndex = 3; cheatData[var_s0].cheatPattern[++bufferIndex] != 0;) {}
			charIndex = bufferIndex - 1;
			if (bufferIndex != 0)
			{
				do
				{
					if (cheatData[var_s0].cheatPattern[bufferIndex - charIndex - 1] !=
						cheatInputBuffer[charIndex])
						break;

				} while (charIndex--);
			}
			if (charIndex == -1)
			{
				func_80073B30_82AE0(var_s0);
				func_80073A74_82A24();
			}
		}
	}
}
