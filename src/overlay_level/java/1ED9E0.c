#include <ultra64.h>
#include "common.h"
#include "core/linker_symbols.h"
#include "linker/segmented_assets.h"
#include "overlay_gameplay/outside/constData2.h"
#include "overlay_gameplay/outside/linker_symbols.h"
#include "overlay_gameplay/outside/weaponData.h"
#include "core/17EE0.h"
#include "overlay_gameplay/outside/108BF0.h"
#include "overlay_gameplay/outside/1312D0.h"
#include "overlay_gameplay/outside/884C0.h"
#include "overlay_gameplay/outside/BF9C0.h"
#include "overlay_gameplay/outside/buildings.h"
#include "overlay_gameplay/outside/CFE30.h"
#include "overlay_gameplay/outside/FEC70.h"
#include "overlay_level/java/1ED9E0.h"
#include "overlay_gameplay/outside/missions.h"
#include "overlay_gameplay/outside/B8290_tail.h"
#include "overlay_gameplay/outside/B8290.h"
#include "overlay_gameplay/outside/B49C0.h"
#include "overlay_gameplay/outside/B2CB0.h"
#include "overlay_gameplay/outside/9BFF0.h"
#include "overlay_gameplay/outside/145D70.h"
#include "overlay_gameplay/outside/1416E0.h"
#include "core/53F0.h"
#include "core/12C80.h"
#include "core/1050.h"
#include "overlay_gameplay/outside/trigger.h"

static void func_802D5DDC_stub(void);

/* ====================== .data ====================== */

u8 javaBlackAdamId = 0xFF;

void (*javaMissionFuncTable[])(void) = {
	func_802D50B0_1EDDC0,
	func_802D5170_1EDE80,
	func_802D5560_1EE270,
	func_802D5BF8_1EE908,
	func_802D5A78_1EE788,
	EndJavaEvacuation,
	func_802D5DDC_stub,
	ReleaseJavaVehicle79FromPath,
	EmptyMission,
	func_802D60DC_1EEDEC,
	func_802D6840_1EF550,
	StartJavaStormCutscene,
	EnableJavaStorm,
	DisableJavaStorm,
	func_802D5F98_1EECA8,
	func_802D5FBC_1EECCC,
	CreateBlackAdam,
	EmptyMission,
	EmptyMission,
	func_802D4E6C_1EDB7C,
	NULL,
};

// stage 3 lava pools - processed through func UpdateJavaStorm, deactivated through func KillLavaPools
// AI's guesses- unk0 effect id?; unk2 x coord; unk4 z coord; pool effect/parameter?
Unk802E04F8Entry D_802E04F8_1F9208[] = {
	{ 0xFFFD, 0x2854, 0xCECC, 0x00C8 },
	{ 0xFFFD, 0x24A4, 0xE8E4, 0x0096 },
	{ 0xFFFD, 0x1FE4, 0xE5E0, 0x0096 },
	{ 0xFFFD, 0x1928, 0xDF2C, 0x0096 },
	{ 0xFFFD, 0x2218, 0xDE1C, 0x0096 },
	{ 0xFFFD, 0x2064, 0xE5BC, 0x0096 },
	{ 0xFFFD, 0x21E0, 0xDE5C, 0x0096 },
	{ 0xFFFD, 0x2CE0, 0xE194, 0x0096 },
	{ 0xFFFD, 0x338C, 0xE688, 0x0096 },
	{ 0xFFFD, 0xFA50, 0xA44C, 0x0096 },
	{ 0xFFFD, 0xF490, 0xA488, 0x0096 },
	{ 0xFFFD, 0xEF66, 0x9658, 0x0096 },
	{ 0xFFFD, 0xEFC9, 0x9D1C, 0x0096 },
	{ 0xFFFD, 0xF3AD, 0x9D10, 0x0096 },
};

s32 D_802E0568_1F9278 = 0x45284827;

void KillLavaPools(void);

// level mission dispatcher
// US func_802D4CD0_1ED9E0 (src: GUESS, high)
void RunJavaMissionFunction(s32 arg0, s32 arg1) {
	arg1 = arg0;

	if (arg0 < 0x14) {
		javaMissionFuncTable[arg0]();
		return;
	}

	switch (arg1) {
	case 0x14:
		KillLavaPools();
		PlayCutscene((void *)&BossCutsceneSetup, 9, 0); // boss cutscene setup
		break;
	case 0x15:
		PlayCutscene((void *)&Alpha1LandingCutscene, 8, 1); // level beginning cutscene
		break;
	case 0x45:
		func_802D7980_1F0690();
		break;
	case 0x44:
		IncrementObjective();
		break;
	default:
		osSyncPrintf("Unwritten Java Function %d\n", arg0);
		break;
	}
}

// allocate lava pool effect
s16 func_802D4DB0_1EDAC0(s16 arg0, s16 arg1, s16 arg2, s16 arg3) {
	s16 temp_v0;
	Unk80154318Entry *temp_v1;

	temp_v0 = AllocateEffectUnit(0xD, 1);
	if (temp_v0 != -3) {
		temp_v1 = &effectUnits[temp_v0];
		temp_v1->unk2 = arg3;
		temp_v1->unk8 = arg0;
		temp_v1->unkA = arg1;
		temp_v1->unkC = arg2;
	}
	return temp_v0;
}

// called through func KillLavaPools - FreeLavaPoolEffect?
void func_802D4E34_1EDB44(s16 arg0) {
	if (arg0 != -3) {
		FreeEffectUnit(arg0, 0xD, 1);
	}
}

// mission table offset 0x13 - called thru ParseMissionFile when file/level loads - level/state setup
void func_802D4E6C_1EDB7C(void) {
	s16 var_v1;

	 // Gryphon plane on aircraft carrier spawns at height 675 - is later moved higher so it falls cleanly onto roof/not clipped into building	
	SetVehiclePositionY(&vehicleInstances[8], 675.0f);
	vehicleInstances[8].flags = (u16) (vehicleInstances[8].flags | (VEHICLE_FLAG_NEEDS_COLLISION | VEHICLE_FLAG_AIRBORNE));
	
	// if kris knife mission complete, clear skies
	if (func_8000726C_7E6C((u64) 0x1E) != 0) {
		SetPrecipitationIntensity(0);
		for (var_v1 = 0; var_v1 < 0x100; var_v1++) {
			D_802D4AD0[var_v1] = skyBackDropCMAP[var_v1];
		}
	} else {
		RunJavaMissionFunction(0xC, 0); // func EnableJavaStorm
	}

	// stage 2 destroyed bunker beneath the Ack Ack (where speedrun "kubelwagen skip" is done)
	buildingInstances[38].statusFlags |= 0x10000; // flag invincible? it's already destroyed

	// destroy alien barrier and Pequod battleship if mission has been completed
	if (func_8000726C_7E6C((u64) 0x11) != 0) {
		DestroyBuilding(0x31); // alien barrier
		DestroyBuilding(0x32); // battleship
	}

	// stage 2 Ack-Ack on the hill is made invincible- so it cant be destroyed before radio tower mission
	vehicleInstances[58].flags = (u16) (vehicleInstances[58].flags | VEHICLE_FLAG_SHIELDED);
}

// called thru func below this one- update objective/progression from blackness harbor bladam encounter?
void func_802D4F70_1EDC80(s32 arg0) {
	func_800072CC_7ECC((u64)0x2C);
}

// mission table offset 0x10 - Blackness Harbor Black Adam encounter
// US func_802D4F98_1EDCA8 (src: GUESS, high)
// EU func_802D4FD8_1EE808
void CreateBlackAdam(void) {
	Unk80222A78 callback_struct;
	s16 position;

	javaBlackAdamId = func_8007956C_8851C(0x12); // spawn Black Adam
	if (javaBlackAdamId != 0xFF) {
		D_80256DEC = 0x6F;
		D_80157E7C = 2;
		func_8011E6FC_12D6AC(-0x5954, -0x2258, &position); // find alien barrier's coords
		(&alienInstances[javaBlackAdamId])->positionX = -0x5954; // spawn coords; height +10 to avoid clipping into alien barrier?
		(&alienInstances[javaBlackAdamId])->positionZ = -0x2258;
		(&alienInstances[javaBlackAdamId])->positionY = (s16) (position + 0xA);
		(&alienInstances[javaBlackAdamId])->unk24 = 4; // behavior - standing and shooting
		(&alienInstances[javaBlackAdamId])->stage = 3;
		callback_struct.triggerType = 3;
		callback_struct.unk8 = javaBlackAdamId;
		callback_struct.unkC = (void (*)(void *)) func_802D4F70_1EDC80;
		AddTrigger(&callback_struct);
		return;
	}
	osSyncPrintf("bladam creation fuckup\n");
}

// US func_802D507C_1EDD8C (src: GUESS, high)
// EU func_802D50BC_1EE8EC
void OnCableCarAlienDestroyed(s32 arg0) {
	osSyncPrintf("Destroyed alien holding cable car\n");
	func_800073B8_7FB8(0xBLL);
}

// mission table offset 0 - handles stage 1 Mantosaur inside the cable car building
void func_802D50B0_1EDDC0(void) {
	u8 alien_id;
	Unk80222A78 callback_struct;

	alien_id = func_8007956C_8851C(0x25); // spawn enemy type 0x25 Mantosaur
	if (alien_id != 0xFF) {
		alienInstances[alien_id].positionX = -0x109A; // coords -4250, 17376, 1131
		alienInstances[alien_id].positionY = 0x46B;
		alienInstances[alien_id].positionZ = 0x43E0;
		alienInstances[alien_id].direction = 0x4000;
		alienInstances[alien_id].stage = 0;
		callback_struct.triggerType = 3; // ties Mantosaur into event/trigger system to release cable car etc
		callback_struct.unk8 = alien_id;
		callback_struct.unkC = OnCableCarAlienDestroyed;
		AddTrigger(&callback_struct);
	}
}

// US func_802D513C_1EDE4C (src: GUESS, high)
void OnBatteryBlobDestroyed(s32 arg0) {
	osSyncPrintf("Destroyed battery blob\n");
	func_800072CC_7ECC(0xC);
}

// mission table offset 1 - handles stage 1 power station Jelly
void func_802D5170_1EDE80(void) {
	u8 alien_id;
	Unk80222A78 callback_struct;

	alien_id = func_8007956C_8851C(0x24); // spawn enemytype 0x24 Jelly ("Brain blob")
	if (alien_id != 0xFF) {
		alienInstances[alien_id].positionX = -0x14D8; // spawn coords on the power station -5336, 10496
		alienInstances[alien_id].positionZ = 0x2900;
		alienInstances[alien_id].stage = 0;
		callback_struct.triggerType = 3; // ties Jelly into event/trigger system
		callback_struct.unk8 = alien_id;
		callback_struct.unkC = OnBatteryBlobDestroyed;
		AddTrigger(&callback_struct);
	}
	func_800073B8_7FB8(0xCLL);
}

// radio tower cutscene per frame callback
s32 func_802D51F8_1EDF08(void) {
	s16 i;
	s16 pad;
	s16 position[3];
	Projectile *result;

	switch (D_80157F8C) {
	case 0:

		// rotate the Ack-Ack turret (vehicleinstance58)
		if (D_80157F8E >= 0x10) {
			vehicleInstances[58].facing += 0x28A;
		}
		if (D_80157F8E++ >= 0x29) {
			D_80157F8E = 0;
			D_80157F8C++;
		}
		break;
		
	case 1:
		if (D_80157F8E == 0xF) {
			func_800DF038_EDFE8(0x3950, 0x640, 0x3C9C, 0x50, 0, 0);
			func_80135D44_144CF4(0x3950, 0x640, 0x3C9C, 3.0f);
			func_801371B8_146168(0, 0x5B, 0x3950, 0x640, 0x3C9C, -1.0f);
		}
		if (D_80157F8E++ >= 0x29) {
			D_80157F8E = 0;
			D_80157F8C++;
		}
		break;

	case 2:
		if (D_80157F8E == 0xF) {
			func_800DF038_EDFE8(0x3950, 0x640, 0x3C9C, 0x50, 0, 0);
		}
		if (D_80157F8E++ >= 0x33) {
			D_80157F8E = 0;
			D_80157F8C++;
		}
		break;

	case 3:
		if (D_80157F8E == 0) {
			position[0] = 0x4500;
			position[2] = 0x2800;
			position[1] = i * 400 + 400;
			result = func_801226F8_1316A8(position, &weaponTable[29], 0, 0, 0, 0.0f, 0.0f, 0.0f);
			if (result != NULL) {
				result->unk28 = 100;
			}

			// kill the 4 roach gunners
			for (i = 0; i < 0xFF; i++) {
				if (alienInstances[i].typeIndex == ALIEN_JAVA_WARRIOR1 &&
					alienInstances[i].positionX < 0x4ADC &&
					alienInstances[i].positionX >= 0x3F25 &&
					alienInstances[i].positionZ < 0x2DDC &&
					alienInstances[i].positionZ >= 0x2225) {
					func_80088760_97710(&alienInstances[i]);
				}
			}
		}
		if (D_80157F8E++ >= 2) {
			D_80157F8E = 0;
			D_80157F8C++;
		}
		break;

	case 4:
		if (D_80157F8E++ >= 0x65) {
			D_80157F8E = 0;
			D_80157F8C++;
		}
		break;

	case 5:
		return 1;

	default:
		break;
	}
	return 0;
}

// start radio tower cutscene callback
void func_802D5508_1EE218(void) {
	if (javaEvacuationTimer-- <= 0) {
		PlayCutsceneMusic(6);
		PlayCutscene(&func_802D51F8_1EDF08, 0xC, 0);
		DequeueCallback(func_802D5508_1EE218);
	}
}

// mission table offset 2 = start radio tower cutscene
void func_802D5560_1EE270(void) {
	javaEvacuationTimer = 0x1E;
	EnqueueCallback(&func_802D5508_1EE218);
}

// freighter rescue mission per frame callback
// vehicleinstance80 is the old freighter
void func_802D5590_1EE2A0(void) {
	f64 temp_f20;
	s16 temp_s6;
	s16 var_s1;
	s32 var_v0;
	s32 var_v0_2;

	if (javaEvacuationTimer == -1) {
		SetObjective(8);
		PlayDialogue(0xDC); // "Old freighter wasnt built to work near lava..."
	}

	// 2 damage to the freighter every half second; freighter has 800 health so player has several minutes
	// happens if freighter is moved anywhere on the map; there is nothing special about the water in this area
	javaEvacuationTimer++;
	if (javaEvacuationTimer == 0xA) {
		func_80123E90_132E40(&vehicleInstances[80], 2);
		javaEvacuationTimer = 0;
	}

	// if freighter is destroyed, mission ends and # of humans on boat (D_801591C4) added to human meter
	if (vehicleInstances[80].hitPoints <= 0) {
		DequeueCallback(func_802D5590_1EE2A0);
		AddToHumanKilledCount(D_801591C4);

		temp_s6 = (s16) func_800DF9C8_EE978(vehicleInstances[80].positionX, (s16) (vehicleInstances[80].positionY + 0xA), vehicleInstances[80].positionZ, 0xC8, 0, 0);
		var_s1 = 0;
		if (D_801591C4 >= 9) {
			var_v0 = 8;
		} else {
			var_v0 = D_801591C4;
		}
		if (var_v0 > 0) {
			temp_f20 = 1000.0;
			do {
				if (var_s1 < 4) {
					func_801371B8_146168(0, 0x185, vehicleInstances[80].positionX, vehicleInstances[80].positionY, (s32) vehicleInstances[80].positionZ, (f32) (((f64) (f32) (func_800038E0_44E0() % 100) / temp_f20) + 0.25));
				}

				// explode humans out of destroyed freighter- happens VERY fast, hard to see them
				CreateExplosionChunk(vehicleInstances[80].positionX, (s16) (vehicleInstances[80].positionY + 0xA), vehicleInstances[80].positionZ, 0x10, temp_s6, vehicleTypes[vehicleInstances[80].typeIndex].length * 2, &D_502D390, 1);
				var_s1 += 1;
				if (D_801591C4 >= 9) {
					var_v0_2 = 8;
				} else {
					var_v0_2 = D_801591C4;
				}
			} while (var_s1 < var_v0_2);
		}
		D_801591C4 = 0;
		SetObjective(9);
	}
}

// old freighter mission cutscene
// buildinginstance38 is the hut in Rua Rua West
int func_802D57F4_1EE504(void) {
	static s16 missionFrames = 0;

	switch (D_80157F8C) {
	case 0:
		buildingInstances[38].statusFlags |= 0x10000;
		missionFrames = 0;
		if (D_80157F8E == 1) {
			osSyncPrintf("JAVA: Request native hut height map\n");
			func_8011D438_12C3E8(0xC, 0);
		}
		if (D_80157F8E++ >= 0x15) {
			D_80157F8E = 0;
			D_80157F8C += 1;
		}
		break;

	case 1:
		alienTypes[1].flags &= ~2;
		if (D_80157F8E == 5) {
			osSyncPrintf("JAVA: Start humans exiting\n");
			buildingInstances[38].statusFlags |= 0x20;
			buildingInstances[38].evacuationVehicleIndex = 0x50;
		}
		D_80157F8E++;
		if (buildingInstances[38].humansInside == 0) {
			D_80157F8E = 0;
			D_80157F8C += 1;
		}
		break;

	case 2:
		if (missionFrames == 0xB4) {
			func_800C0D1C_CFCCC(-0x50, 0x50, 0);
		}
		if ((missionFrames == 0x91) || (missionFrames == 0xC8)) {
			func_80014A3C_1563C(0, 0xDB, 800.0f, 0, -1.0f);
		}
		if (D_80157F8E++ >= 0x191) {
			D_80157F8E = 0;
			D_80157F8C += 1;
		}
		break;

	case 3:
		alienTypes[1].flags |= 2;
		osSyncPrintf("All done\n\n\n");
		javaEvacuationTimer = 0;
		EnqueueCallback(&func_802D5590_1EE2A0);
		javaEvacuationTimer = -0x32;
		return 1;
	default:
		break;
	}
	missionFrames++;
	return 0;
}

/* Remaining .data follows missionFrames in declaration order. */

// used by (unreferenced?) func_802D5FE4_1EECF4
s8 D_802E0570_1F9280[] = {
	0x06, 0x0C, 0x0D, 0x18, 0x14, 0x0B, 0x1F, 0x02,
	0x1C, 0xFB, 0x0E, 0xF1, 0x1D, 0xF1, 0x09, 0xE8,
};

Unk8014DD50 D_802E0580_1F9290[2] = {
	{ 0x0000, 0x0000, 0xFFD8, 0x0000, 0x0000, 0x0000, 0x01, 0x00, 0x0001 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x01, 0x00, 0x0003 }
};

Unk8014DD50 D_802E05A0_1F92B0[2] = {
	{ 0x0000, 0x0034, 0x0000, 0x0000, 0x0000, 0x0000, 0x01, 0x00, 0x0001 },
	{ 0x0000, 0x0030, 0x0000, 0x0000, 0x0000, 0x0000, 0x01, 0x00, 0x0003 }
};

// used by func_802D7B68_1F0878 - the two tables above this
Unk8014DD50 *D_802E05C0_1F92D0[2] = {
	D_802E0580_1F9290, D_802E05A0_1F92B0
};

Unk8014DD50 D_802E05C8_1F92D8[2] = {
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0xDCD8, 0x00, 0x01, 0x0002 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00, 0x01, 0x0007 }
};

Unk8014DD50 D_802E05E8_1F92F8[2] = {
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x1F40, 0x00, 0x01, 0x0002 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00, 0x01, 0x0007 }
};

Unk8014DD50 *D_802E0608_1F9318[2] = {
	D_802E05C8_1F92D8, D_802E05E8_1F92F8
};

Unk8014DD50 D_802E0610_1F9320[] = {
	{ 0x0000, 0x0000, 0x0000, 0x251C, 0x0000, 0x0000, 0x00, 0x01, 0x000A },
	{ 0x0000, 0x0000, 0x0000, 0x38A4, 0x0000, 0x0000, 0x00, 0x01, 0x0005 },
	{ 0x0000, 0x0000, 0x0000, 0x251C, 0x0000, 0x0000, 0x00, 0x01, 0x000F },
	{ 0x0000, 0x0000, 0x0000, 0xA240, 0x0000, 0x0000, 0x00, 0x01, 0x000A },
	{ 0x0000, 0x0000, 0x0000, 0xD120, 0x0000, 0x0000, 0x00, 0x01, 0x0005 },
	{ 0x0000, 0x0000, 0x0000, 0xC180, 0x0000, 0x0000, 0x00, 0x01, 0x000F },
	{ 0x0000, 0x0000, 0x0000, 0xD8F0, 0x0000, 0x0000, 0x00, 0x01, 0x000A },
	{ 0x0000, 0x0000, 0x0000, 0xC950, 0x0000, 0x0000, 0x00, 0x01, 0x0005 },
	{ 0x0000, 0x0000, 0x0000, 0xD8F0, 0x0000, 0x0000, 0x00, 0x01, 0x000F },
	{ 0x0000, 0x0000, 0x0000, 0x6658, 0x0000, 0x0000, 0x00, 0x01, 0x000A },
	{ 0x0000, 0x0000, 0x0000, 0x3778, 0x0000, 0x0000, 0x00, 0x01, 0x0005 },
	{ 0x0000, 0x0000, 0x0000, 0x4718, 0x0000, 0x0000, 0x00, 0x01, 0x000F },
};

Unk8014DD50 *D_802E06D0_1F93E0 = D_802E0610_1F9320;
Unk8014DD50 *D_802E06D4_1F93E4 = &D_802E0610_1F9320[3];
Unk8014DD50 *D_802E06D8_1F93E8 = &D_802E0610_1F9320[6];
Unk8014DD50 *D_802E06DC_1F93EC = &D_802E0610_1F9320[9];

Unk8014DD50 D_802E06E0_1F93F0[] = {
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0xF060, 0x00, 0x01, 0x0007 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x2EE0, 0x00, 0x01, 0x0004 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00, 0x01, 0x0006 },
};

Unk8014DD50 D_802E0710_1F9420[] = {
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x1F40, 0x00, 0x01, 0x0002 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00, 0x01, 0x0007 },
	{ 0x0000, 0x0000, 0x0000, 0xA628, 0x0000, 0x0000, 0x00, 0x01, 0x0006 },
	{ 0x0000, 0x0000, 0x0000, 0xE2B4, 0x0000, 0x0000, 0x00, 0x01, 0x0004 },
	{ 0x0000, 0x0000, 0x0000, 0xCB44, 0x0000, 0x0000, 0x00, 0x01, 0x0014 },
	{ 0x0000, 0x0000, 0x0000, 0xA628, 0x0000, 0x0000, 0x00, 0x01, 0x0006 },
	{ 0x0000, 0x0000, 0x0000, 0xE2B4, 0x0000, 0x0000, 0x00, 0x01, 0x0004 },
	{ 0x0000, 0x0000, 0x0000, 0xCB44, 0x0000, 0x0000, 0x00, 0x01, 0x0014 },
	{ 0x0000, 0x0000, 0x0000, 0xA628, 0x0000, 0x0000, 0x00, 0x01, 0x0006 },
	{ 0x0000, 0x0000, 0x0000, 0xE2B4, 0x0000, 0x0000, 0x00, 0x01, 0x0004 },
	{ 0x0000, 0x0000, 0x0000, 0xCB44, 0x0000, 0x0000, 0x00, 0x01, 0x0014 },
	{ 0x0000, 0x0000, 0x0000, 0xCB44, 0x0000, 0x0000, 0x00, 0x01, 0x004B },
	{ 0x0000, 0x0000, 0x0000, 0x2AF8, 0x0000, 0x0000, 0x00, 0x01, 0x0006 },
	{ 0x0000, 0x0000, 0x0000, 0x4268, 0x0000, 0x0000, 0x00, 0x01, 0x0004 },
	{ 0x0000, 0x0000, 0x0000, 0x4A38, 0x0000, 0x0000, 0x00, 0x01, 0x0014 },
	{ 0x0000, 0x0000, 0x0000, 0x2AF8, 0x0000, 0x0000, 0x00, 0x01, 0x0006 },
	{ 0x0000, 0x0000, 0x0000, 0x4268, 0x0000, 0x0000, 0x00, 0x01, 0x0004 },
	{ 0x0000, 0x0000, 0x0000, 0x4A38, 0x0000, 0x0000, 0x00, 0x01, 0x0014 },
	{ 0x0000, 0x0000, 0x0000, 0x2AF8, 0x0000, 0x0000, 0x00, 0x01, 0x0006 },
	{ 0x0000, 0x0000, 0x0000, 0x4268, 0x0000, 0x0000, 0x00, 0x01, 0x0004 },
	{ 0x0000, 0x0000, 0x0000, 0x4A38, 0x0000, 0x0000, 0x00, 0x01, 0x0014 },
	{ 0x0000, 0x0000, 0x0000, 0x4A38, 0x0000, 0x0000, 0x00, 0x01, 0x004B },
};

Unk8014DD50 *D_802E0870_1F9580 = &D_802E0710_1F9420[2];
Unk8014DD50 *D_802E0874_1F9584 = &D_802E0710_1F9420[12];

s8 D_802E0878_1F9588[] = {
	0x78, 0x1E, 0x00, 0xFA, 0x46, 0x00, 0x50, 0x14,
	0x00, 0x50, 0x14, 0x00,
};

EffectRgb D_802E0884_1F9594[] = {
	{ 0x50, 0xC8, 0xF5 },
	{ 0xC8, 0x00, 0xFF },
	{ 0xFF, 0x14, 0x6F },
	{ 0x1E, 0xF0, 0x8C },
};

Unk8014DD50 D_802E0890_1F95A0[] = {
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x07D0, 0x00, 0x01, 0x0002 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0xE0C0, 0x00, 0x01, 0x0004 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0xDAE4, 0x00, 0x00, 0x0004 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0xD8F0, 0x00, 0x00, 0x0006 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00, 0x01, 0x000E },
	{ 0xFFB6, 0xFFE5, 0xFFC4, 0x0000, 0x0000, 0x0000, 0x01, 0x01, 0x0003 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00, 0x00, 0x0008 },
	{ 0xFFB6, 0xFFE5, 0xFFC4, 0x0000, 0xC180, 0x0000, 0x01, 0x01, 0x0005 },
	{ 0xFFB6, 0xFFE5, 0xFFC4, 0x0000, 0x0000, 0x0000, 0x01, 0x01, 0x0005 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00, 0x00, 0x0004 },
	{ 0xFFB6, 0xFFE5, 0xFFEA, 0x0000, 0x0000, 0x0000, 0x01, 0x01, 0x0003 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00, 0x00, 0x000F },
	{ 0x0045, 0xFFE5, 0xFFC4, 0x0000, 0x0000, 0x0000, 0x01, 0x01, 0x0003 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00, 0x00, 0x0008 },
	{ 0x0045, 0xFFE5, 0xFFC4, 0x0000, 0x3E80, 0x0000, 0x01, 0x01, 0x0005 },
	{ 0x0045, 0xFFE5, 0xFFC4, 0x0000, 0x0000, 0x0000, 0x01, 0x01, 0x0005 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00, 0x00, 0x0004 },
	{ 0x0045, 0xFFE5, 0xFFEB, 0x0000, 0x0000, 0x0000, 0x01, 0x01, 0x0003 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00, 0x00, 0x000F },
};

Unk8014DD50 *D_802E09C0_1F96D0 = &D_802E0890_1F95A0[5];
Unk8014DD50 *D_802E09C4_1F96D4 = &D_802E0890_1F95A0[12];

Unk8014DD50 D_802E09C8_1F96D8[] = {
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0xF0B7, 0x00, 0x01, 0x0014 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x159E, 0x00, 0x01, 0x0005 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x159E, 0x00, 0x01, 0x0005 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00, 0x01, 0x0014 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0xEBAA, 0x00, 0x01, 0x0014 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0222, 0x00, 0x01, 0x0005 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0222, 0x00, 0x01, 0x0005 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00, 0x01, 0x0014 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0xF223, 0x00, 0x01, 0x0014 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0xFE82, 0x00, 0x01, 0x0005 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0xFE82, 0x00, 0x01, 0x0005 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00, 0x01, 0x0014 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0xEFB8, 0x00, 0x01, 0x0014 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0xFDF1, 0x00, 0x01, 0x0005 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0xFDF1, 0x00, 0x01, 0x0005 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00, 0x01, 0x0014 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0xF8E4, 0x00, 0x01, 0x0014 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0xF99A, 0x00, 0x01, 0x0005 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0xF99A, 0x00, 0x01, 0x0005 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00, 0x01, 0x0014 },
};

Unk8014DD50 *D_802E0B08_1F9818 = D_802E09C8_1F96D8;
Unk8014DD50 *D_802E0B0C_1F981C = &D_802E09C8_1F96D8[4];
Unk8014DD50 *D_802E0B10_1F9820 = &D_802E09C8_1F96D8[8];
Unk8014DD50 *D_802E0B14_1F9824 = &D_802E09C8_1F96D8[12];
Unk8014DD50 *D_802E0B18_1F9828 = &D_802E09C8_1F96D8[16];
Unk8014DD50 D_802E0B1C_1F982C[] = {
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00, 0x01, 0x0014 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0xF78A, 0x00, 0x01, 0x0005 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0xF78A, 0x00, 0x01, 0x0005 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00, 0x01, 0x0023 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x082D, 0x00, 0x01, 0x0014 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0xF6D4, 0x00, 0x01, 0x0005 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0xF6D4, 0x00, 0x01, 0x0005 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00, 0x01, 0x0023 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0926, 0x00, 0x01, 0x0014 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0xD877, 0x00, 0x01, 0x0005 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0xD877, 0x00, 0x01, 0x0005 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00, 0x01, 0x0023 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0A49, 0x00, 0x01, 0x0014 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0xDCF2, 0x00, 0x01, 0x0005 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0xDCF2, 0x00, 0x01, 0x0005 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00, 0x01, 0x0023 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0xFE64, 0x00, 0x01, 0x0014 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0xD0C9, 0x00, 0x01, 0x0005 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0xD0C9, 0x00, 0x01, 0x0005 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00, 0x01, 0x0023 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x3D0F, 0x00, 0x01, 0x0014 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0xCC17, 0x00, 0x01, 0x0005 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0xCC17, 0x00, 0x01, 0x0005 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00, 0x01, 0x0023 },
};

Unk8014DD50 *D_802E0C9C_1F99AC = D_802E0B1C_1F982C;
Unk8014DD50 *D_802E0CA0_1F99B0 = &D_802E0B1C_1F982C[4];
Unk8014DD50 *D_802E0CA4_1F99B4 = &D_802E0B1C_1F982C[8];
Unk8014DD50 *D_802E0CA8_1F99B8 = &D_802E0B1C_1F982C[12];
Unk8014DD50 *D_802E0CAC_1F99BC = &D_802E0B1C_1F982C[16];
Unk8014DD50 *D_802E0CB0_1F99C0 = &D_802E0B1C_1F982C[20];

Vec3s D_802E0CB4_1F99C4 = { -35, 58, 80 };
Vec3s D_802E0CBC_1F99CC = { 30, 58, 80 };
Vec3s D_802E0CC4_1F99D4 = { -30, 36, 12 };
Vec3s D_802E0CCC_1F99DC = { 30, 36, 12 };
Vec3s D_802E0CD4_1F99E4 = { -30, 36, 12 };
Vec3s D_802E0CDC_1F99EC = { 30, 36, 12 };


// enemy specs for the boss's blue sphere; why does this live here instead of enemyspecs?
AlienType D_802E0CE4_1F99F4 = {
	0,                              /* unk0 */
	{ 0, 0, 0, 0 },                 /* pad4 */
	0x2710,                         /* unk8 */
	0x0064,                         /* unkC */
	{ 0, 0 },                       /* padE */
	0x0000,                         /* unk10 */
	0x0000,                         /* unk12 */
	0x01F4,                         /* unk14 */
	0x00,                           /* unk16 */
	0x00,                           /* pad17 */
	D_801481F8_1571A8,              /* unk18 */
	0x00000056,                     /* unk1C */
	0xFFE2,                         /* unk20 */
	0x0024,                         /* unk22 */
	0x000C,                         /* unk24 */
	0x0000,                         /* unk26 */
	0x00000056,                     /* unk28 */
	0x001E,                         /* unk2C */
	0x0024,                         /* unk2E */
	0x000C,                         /* unk30 */
	0x01F4,                         /* unk32 */
	0x0064,                         /* unk34 */
	0x0064,                         /* unk36 */
	0x0064,                         /* unk38 */
	0x1F40,                         /* hitPoints */
	0x2000,                         /* unk3C */
	0x0020,                         /* unk3E */
	0x0600,                         /* unk40 */
	0x0800,                         /* unk42 */
	NULL,                           /* unk44 */
	(void (*)(u8))func_802DF99C_1F86AC,       /* unk48 */
	(void *)func_802DF99C_1F86AC,             /* unk4C */
	0xFF,                           /* unk50 */
	0x00,                           /* unk51 */
	0x00,                           /* unk52 */
	0x00,                           /* unk53 */
	0x00000001,                     /* unk54 */
	0x012C,                         /* unk58 */
	0xFF,                           /* unk5A */
	0x00,                           /* pad5B */
	(void (*)(u8))func_802DFC28_1F8938,       /* unk5C */
	{ 0x13, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* pad60 */
};

// mission table offset 4
// start old freighter mission
void func_802D5A78_1EE788(void) {
	osSyncPrintf("Init\n");
	D_801591C4 = 0;
	D_802E0FB2 = 0;
	D_802E0FB4 = 0xA;
	javaEvacuationTimer = 0;
	PlayCutsceneMusic(8);
	PlayCutscene(&func_802D57F4_1EE504, 0xE, 0);
}

// US func_802D5ADC_1EE7EC (src: GUESS, high)
// EU func_802D5B1C_1EF34C
void UnloadJavaEvacuees(void) {
	s16 sp1E;
	s16 sp1C;

	sp1E = vehicleInstances[80].positionX;
	sp1C = vehicleInstances[80].positionZ;
	javaEvacuationTimer += 1;
	osSyncPrintf("finishing\n");
	if (javaEvacuationTimer == 3) {
		javaEvacuationTimer = 0;
		if (D_801591C4 != 0) {
			osSyncPrintf("add human\n");
			func_800AD554_BC504(sp1E + 0x64, sp1C + 0x64, 0x33);
			D_801591C4 -= 1;
			return;
		}
		DequeueCallback((void *) UnloadJavaEvacuees);
	}
}

// US func_802D5BA0_1EE8B0 (src: GUESS, high)
// EU func_802D5BE0_1EF410
// mission table offset 5 - guess call comes from func RunLevelMissionFunction with a variable arg
void EndJavaEvacuation(void) {
	osSyncPrintf("end evac\n");
	javaEvacuationTimer = 0;
	osSyncPrintf("stop boat damage\n");
	DequeueCallback(&func_802D5590_1EE2A0);
	EnqueueCallback(&UnloadJavaEvacuees);
	SetObjective(9);
}

// mission table offset 3 = initialize java environmental effects?
void func_802D5BF8_1EE908(void) {

	// this block will always be true since this is the java overlay?
	if (currentLevel == LEVEL_JAVA) {
		func_802D4DB0_1EDAC0(0x2CB7, (s16) (GetTerrainHeightFixed(0x2CB7, -0x42FA) >> 8), -0x42FA, 0x8C);
		func_802D4DB0_1EDAC0(0x25C3, (s16) (GetTerrainHeightFixed(0x25C3, -0x40E6) >> 8), -0x40E6, 0x64);
		func_802D4DB0_1EDAC0(0x2751, (s16) (GetTerrainHeightFixed(0x2751, -0x4D1F) >> 8), -0x4D1F, 0xAA);
		func_802D4DB0_1EDAC0(0x2779, (s16) (GetTerrainHeightFixed(0x2779, -0x307D) >> 8), -0x307D, 0x5A);
		func_802D4DB0_1EDAC0(0x2EAA, (s16) (GetTerrainHeightFixed(0x2EA7, -0x4E6E) >> 8), -0x4E6E, 0x64);
	}
	func_80135D08_144CB8(1.0f, 1, 0x3C, 1);
	func_800DF038_EDFE8(0x2CB7, (s16) ((GetTerrainHeightFixed(0x2CB7, -0x42FA) >> 8) + 0x32), -0x42FA, 0x1F4, 0, 0);
	func_800DF038_EDFE8(0x2751, (s16) ((GetTerrainHeightFixed(0x2751, -0x4D1F) >> 8) + 0x32), -0x4D1F, 0x1F4, 0, 0);
	func_800DF038_EDFE8(0x25C3, (s16) ((GetTerrainHeightFixed(0x25C3, -0x40E6) >> 8) + 0x1E), -0x40E6, 0x12C, 0, 0);
	func_800DF038_EDFE8(0x2EAA, (s16) ((GetTerrainHeightFixed(0x2EA7, -0x4E6E) >> 8) + 0x1E), -0x4E6E, 0x12C, 0, 0);
	func_800072CC_7ECC((u64)0x15);
}

// mission table offset 6 - unused/stub
static void func_802D5DDC_stub(void) {
}

// US func_802D5DE4_1EEAF4 (src: GUESS, high)
// mission/event table offset 7 - vehicleinstance 79 is the Javanese Queen in stage 3 
// this func would remove the GUIDED flag - simply used to unlock the boat, or does this suggest a planned auto-scroller section? hmm
void ReleaseJavaVehicle79FromPath(void) {
	vehicleInstances[79].flags = (u16) (vehicleInstances[79].flags & ~VEHICLE_FLAG_PATH_GUIDED);
}

// unreferenced
void func_802D5DFC_1EEB0C(Unk8004773C *arg0) {
	s32 sp24;
	s32 sp30;
	s32 sp28;

	sp28 = ((s16)arg0->unk1 << 8) + 0x80;
	sp24 = ((s16)arg0->unk2 << 8) + 0x80;

	sp30 = GetTerrainHeightFixed((s16)sp28, (s16)sp24) >> 8;

	func_80124B5C_133B0C((s16)sp28, (s16)sp30, (s16)sp24, 1000, 150);
	func_800DF038_EDFE8((s16)sp28, (s16)sp30, (s16)sp24, 200, 0, 0);
}

// execute stage 2 military base entrance per frame callback
// vehicleinstance 49 is NPC grimly truck; buildinginstance 147 is military base entrance gate entrance
void func_802D5E98_1EEBA8(void) {
	s32 v0;
	s32 v0_2;
	s32 v0_3;
	s32 v0_4;
	s32 a0;
	s32 v1;
	s32 v1_2;
	s32 v1_3;

	v0 = vehicleInstances[49].positionX - buildingInstances[147].xCoord;
	v1 = (v0 >= 0) ? v0 : -v0;

	// proximity check for bitflags - gate and turret behavior must happen somewhere else?
	if ((v1 < 0x500 && (v0_2 = vehicleInstances[49].positionZ - buildingInstances[147].zCoord, v1_2 = (v0_2 >= 0) ? v0_2 : -v0_2, v1_2 < 0x500)) || ((v0_3 = currentPlayerVehicle->positionX - buildingInstances[147].xCoord, a0 = (v0_3 >= 0) ? v0_3 : -v0_3, a0 < 0xC8) && (v0_4 = currentPlayerVehicle->positionZ - buildingInstances[147].zCoord, v1_3 = (v0_4 >= 0) ? v0_4 : -v0_4, v1_3 < 0x15E))) {
		func_800072CC_7ECC(0xDu);
	} else {
		func_800073B8_7FB8(0xDu);
	}

	// if the NPC grimly is destroyed, callback ends
	if (vehicleInstances[49].hitPoints <= 0) {
		DequeueCallback(func_802D5E98_1EEBA8);
	}
}

// mission table offset 0xE - start mission for stage 2 military base entry
void func_802D5F98_1EECA8(void) {
	EnqueueCallback(&func_802D5E98_1EEBA8);
}

// mission table offset 0xF - cutscene unknown
void func_802D5FBC_1EECCC(void) {
	PlayCutscene(0, 0xF, 0);
}

// unused? appears to spawn 8 Doodlebugs to attack the aircraft carrier in Blackness Naval Base (buildinginstance 34)
void func_802D5FE4_1EECF4(void)
{
	s32 i;
	u8 result;
	s16 x;
	s16 z;
	for (i = 0; i < 8; i++)
	{

		x = (s32)((D_802E0570_1F9280[i * 2] << 8) * 1.7);
		z = (s32)((D_802E0570_1F9280[(i * 2) + 1] << 8) * 1.5);
		x += buildingInstances[34].xCoord;
		z += buildingInstances[34].zCoord;

		result = func_80092A50_A1A00_WordArgs(x, z, -1);
		if (result == 0xFF)
		{
			continue;
		}
		func_80080B44_8FAF4(result, 0x22);
	}
}

// mission table offset 9 - calls func right above this one
void func_802D60DC_1EEDEC(void) {
	func_802D5FE4_1EECF4();
}

// next three funcs are unused/placeholder; just registers/unregisters a stub/empty func. 
static void func_802D60FC_stub(void) {
}

void func_802D6104_1EEE14(void) {
	EnqueueCallback((void *)func_802D60FC_stub);
}

void func_802D6128_1EEE38(void) {
	DequeueCallback((void *)func_802D60FC_stub);
}

// per frame callback - alien barrier/pequod destruction sequence
void func_802D614C_1EEE5C(void)
{
	s16 temp_v0;
	temp_v0 = D_802E0FB6;
	if (temp_v0 > 0)
	{
		D_802E0FB6 = temp_v0 - 1;
		temp_v0 = D_802E0FB6;
	}
	if (temp_v0 == 0)
	{
		DestroyBuilding(0x32); // Pequod battleship
		DestroyBuilding(0x31); // alien barrier 
		CreateExplosion(buildingInstances[49].xCoord, (s16)(waterLevel + 0x64), buildingInstances[49].zCoord, 0x19);
		DequeueCallback((void *)func_802D614C_1EEE5C);
		func_800DF038_EDFE8(buildingInstances[49].xCoord, (s16)(waterLevel + 0x96), buildingInstances[49].zCoord, 0x12C, 8, 0);
		func_800DF038_EDFE8(buildingInstances[50].xCoord, (s16)(waterLevel + 0x96), buildingInstances[50].zCoord, 0x12C, 0x10, 0);
		temp_v0 = D_802E0FB6;
	}
	if ((temp_v0 % 5) == 0)
	{
		CreateExplosion((s16)(((buildingInstances[50].xCoord) - (temp_v0 * 0x32)) + 0x3E8), (s16)(waterLevel + 0x96), buildingInstances[50].zCoord, 0x19);
	}
}

// callback for alien barrier destruction sequence
void func_802D62A0_1EEFB0(void)
{
	s16 v0;
	v0 = D_802E0FB6;
	if ((v0 < 0x1E) && ((((u32)D_80052A8C) % 5) == 0))
	{
		D_802E0FB6 = v0 + 1;
		v0 = D_802E0FB6;
	}
	buildingInstances[50].xCoord -= v0;
	if (buildingInstances[50].xCoord < (-0x5207))
	{
		D_802E0FB6 = 0x28;
		DequeueCallback(func_802D62A0_1EEFB0);
		EnqueueCallback(&func_802D614C_1EEE5C);
	}
}

// alien barrier/pequod destruction cutscene per frame
s32 func_802D6338_1EF048(void) {
	s16 temp_s1;

	switch (D_80157F8C) {

	case 0:
		if (((u32) D_80052A8C % 5U) == 0) {
			D_802E0FB6 += 2;
		}
		buildingInstances[50].xCoord = (s16) (buildingInstances[50].xCoord - D_802E0FB6);
		if (D_80157F8E++ >= 0x29) {
			D_80157F8C += 1;
			D_80157F8E = 0;
		}
		break;

	case 1:
		buildingInstances[50].xCoord = (s16) (buildingInstances[50].xCoord - D_802E0FB6);
		if (D_80157F8E++ >= 0x97) {
			D_80157F8C += 1;
			D_80157F8E = 0;
		}
		break;
	case 2:
		
		buildingInstances[50].xCoord = (s16) -0x4B00;
		if (D_80157F8E++ >= 2) {
			D_80157F8C += 1;
			D_80157F8E = 0;
		}
		break;

	case 3:
		buildingInstances[50].xCoord = (s16) (buildingInstances[50].xCoord - D_802E0FB6);
		if (D_80157F8E == 0x62) {
			func_800DF038_EDFE8((s16) (buildingInstances[49].xCoord + 0x64), (s16) (waterLevel + 0x96), buildingInstances[49].zCoord, 0x12C, 8, 0);
		}
		if (D_80157F8E++ >= 0x83) {
			D_80157F8C += 1;
			D_80157F8E = 0;
		}
		break;

	case 4:
		osSyncPrintf("4:%d\n", D_80157F8E);
		if (javaBlackAdamId != 0xFF) {
			func_80087AAC_96A5C(javaBlackAdamId);
		}
		if (D_80157F8E == 1) {
			func_80124B5C_133B0C((s16) -0x59A1, 0x2FF, (s16) -0x22CC, 0x2710, 0x3E8);
			CreateExplosion(buildingInstances[49].xCoord, (s16) (waterLevel + 0x64), buildingInstances[49].zCoord, 0x19);
			func_800DF038_EDFE8(buildingInstances[49].xCoord, (s16) (waterLevel + 0x96), buildingInstances[49].zCoord, 0x12C, 8, 0);
			func_800DF038_EDFE8(buildingInstances[50].xCoord, (s16) (waterLevel + 0x96), buildingInstances[50].zCoord, 0x12C, 0x10, 0);
		}
		if ((D_80157F8E % 5) == 0) {
			CreateExplosion((s16) (buildingInstances[50].xCoord - (D_80157F8E * 0x32) + 0x3E8), (s16) (waterLevel + 0x96), buildingInstances[50].zCoord, 0x19);
		}
		if (D_80157F8E++ >= 0x29) {
			D_80157F8E = 0;
			D_80157F8C += 1;
		}
		break;

	case 5:
		osSyncPrintf("5:%d\n", D_80157F8E);
		if (D_80157F8E == 1) {
			DestroyBuilding(0x32); // Pequod battleship
			func_800DF038_EDFE8(buildingInstances[49].xCoord, (s16) (waterLevel + 0x96), buildingInstances[49].zCoord, 0x12C, 8, 0);
			func_800DF038_EDFE8(buildingInstances[50].xCoord, (s16) (waterLevel + 0x96), buildingInstances[50].zCoord, 0x12C, 0x10, 0);
		}
		if (D_80157F8E == 0x1E) {
			DestroyBuilding(0x31); // alien barrier
		}
		if (D_80157F8E++ >= 0x29) {
			D_80157F8E = 0;
			D_80157F8C += 1;
		}
		break;

	case 6:
		return 1;
	}

	if (D_80157F8C < 4) {
		temp_s1 = func_80136ECC_145E7C(buildingInstances[50].xCoord, buildingInstances[50].yCoord, buildingInstances[50].zCoord);
		func_80014A3C_1563C(0, 0xB3, (f32) ((s16) func_80136DC0_145D70(buildingInstances[50].xCoord, buildingInstances[50].yCoord, buildingInstances[50].zCoord) / 5), temp_s1, -1.0f);
	}
	return 0;
}

// mission table offset 0xA - start alien barrier destruction cutscene
void func_802D6840_1EF550(void) {
	D_802E0FB6 = 0;
	PlayCutsceneMusic(7);
	PlayCutscene(&func_802D6338_1EF048, 0xD, 0);
}

s32 func_802D687C_1EF58C(s32 arg0, s32 arg1, s16 arg2, s16 arg3) {
	return (s32) (((arg3 - arg2) * arg0) + (arg1 * arg2)) / arg3;
}

// US func_802D68F4_1EF604
int UpdateJavaStormCutscene(void) {
	s16 randomX;
	s16 randomZ;
	s16 weight;
	s16 i;
	s32 color;
	s32 red;
	s32 green;
	s32 blue;
	s32 color1;
	s32 color2;
	u16 firstColor;
	u16 secondColor;

	switch (D_80157F8C) {
	case 0:
		SetPrecipitationIntensity(500 - D_80157F8E * 10);
		if (D_80157F8E++ >= 31) {
			D_80157F8E = 0;
			D_80157F8C += 1;
		}
		break;
	case 1:
		randomX = func_800038E0_44E0() >> 5;
		randomZ = func_800038E0_44E0() >> 5;
		if (D_80157F8E % 7 == 0) {
			CreateLightningEffect(0x3980, 0xB3B, 0x1400, randomX + 0x3778, 0x1194, randomZ + 0x13EC, 10);
		}
		if (D_80157F8E++ >= 161) { D_80157F8E = 0; D_80157F8C += 1; }
		break;
	case 2:
		randomX = func_800038E0_44E0() >> 5;
		randomZ = func_800038E0_44E0() >> 5;
		if (D_80157F8E < 60 && D_80157F8E % 12 == 0) {
			CreateLightningEffect(0x3980, 0xB3B, 0x1400, randomX + 0x3778, 0x1194, randomZ + 0x13EC, 10);
		}
		weight = 100 - D_80157F8E;
		for (i = 0; i < 256; i++) {

			color = skyBackDropCMAP[i];
			red = ((s32)(color & 0xF800) >> 11) & 0xFF;
			green = ((s32)(color & 0x7C0) >> 6) & 0xFF;
			blue = ((s32)(color & 0x3E) >> 1) & 0xFF;
			color = 12;
			color = func_802D687C_1EF58C(red >> 0, color, weight, 100);
			D_802D4AD0[i] = color << 11;
			D_802D4AD0[i] += func_802D687C_1EF58C(green, 12, weight, 100) << 6;
			D_802D4AD0[i] += func_802D687C_1EF58C(blue, 10, weight, 100) * 2;
		}
		if (weight > 0) {
			weight = 99 - D_80157F8E;
		}
		{

		color1 = skyBackDropCMAP[skyBackDrop];
		red = ((s32)(color1 & 0xF800) >> 11) & 0xFF;
		green = ((s32)(color1 & 0x7C0) >> 6) & 0xFF;
		blue = ((s32)(color1 & 0x3E) >> 1) & 0xFF;
		color1 = 12;
		color1 = func_802D687C_1EF58C(red >> 0, color1, weight, 100);
		firstColor = color1 << 11;
		firstColor += func_802D687C_1EF58C(green, 12, weight, 100) << 6;
		firstColor += func_802D687C_1EF58C(blue, 10, weight, 100) * 2;
		}
		{

		color2 = skyBackDropCMAP[D_802D48CF];
		red = ((s32)(color2 & 0xF800) >> 11) & 0xFF;
		green = ((s32)(color2 & 0x7C0) >> 6) & 0xFF;
		blue = ((s32)(color2 & 0x3E) >> 1) & 0xFF;
		color2 = 12;
		color2 = func_802D687C_1EF58C(red >> 0, color2, weight, 100);
		secondColor = color2 << 11;
		secondColor += func_802D687C_1EF58C(green, 12, weight, 100) << 6;
		secondColor += func_802D687C_1EF58C(blue, 10, weight, 100) * 2;
		}
		func_800049D4_55D4(firstColor, secondColor);
		leoInitUnit_atten();
		if (D_80157F8E++ >= 101) { D_80157F8E = 0; D_80157F8C += 1; }
		break;
	case 3:
		func_800072CC_7ECC(0x21);
		return 1;
	}
	return 0;
}

// US func_802D6DBC_1EFACC
// mission table offset 0xB
void StartJavaStormCutscene(void) {
	D_802E0FB8 = 0;
	PlayCutsceneMusic(5);
	PlayCutscene(&UpdateJavaStormCutscene, 0xB, 1);
}

// US func_802D6DF8_1EFB08 (src: GUESS, high)
void KillLavaPools(void) {
	s16 i;

	osSyncPrintf("Lava pools killed\n");
	for (i = 0; i < 0xE; i++) {
		func_802D4E34_1EDB44(D_802E04F8_1F9208[i].unk0);
		D_802E04F8_1F9208[i].unk0 = -3;
	}
}

// US func_802D6E70_1EFB80
// per frame callback - stays in callback queue entire level until storm mission is complete
void UpdateJavaStorm(void) {
	s16 boltStartX;
	s16 boltStartY;
	s16 boltStartZ;
	s16 strikeX;
	s16 strikeY;
	s16 strikeZ;
	s16 randomX;
	s16 defaultFogDistance;
	s16 targetFogDistance;
	s16 zoneZ;
	s16 poolIndexOrPlayerZ;
	s16 randomZ;
	f64 volumeJitterDouble;
	f32 volumeJitter;

	defaultFogDistance = D_80031634_32234[(currentLevel - 1) << 1];
	if ((currentShieldWallIndex == 2) && (beaconTable[currentLevel - 1][2].state == 0)) {
		targetFogDistance = (s16) (s32) ((f32) defaultFogDistance - ((f32) (currentPlayerVehicle->positionY - waterLevel) / 15.0f));
	} else {
		targetFogDistance = defaultFogDistance;
	}
	if (D_800313F8_31FF8 < targetFogDistance) {
		D_800313F8_31FF8 += 1;
	} else if (targetFogDistance < D_800313F8_31FF8) {
		D_800313F8_31FF8 -= 1;
	}

	// stage 3 lava pools
	if (D_802E04F8_1F9208[0].unk0 == -3) {
		poolIndexOrPlayerZ = 0;
		if (currentShieldWallIndex == 2) {
			do {
				if (D_802E04F8_1F9208[poolIndexOrPlayerZ].unk0 == -3) {
					D_802E04F8_1F9208[poolIndexOrPlayerZ].unk0 = func_802D4DB0_1EDAC0(D_802E04F8_1F9208[poolIndexOrPlayerZ].unk2, (s16) (GetTerrainHeightFixed(D_802E04F8_1F9208[poolIndexOrPlayerZ].unk2, D_802E04F8_1F9208[poolIndexOrPlayerZ].unk4) >> 8), D_802E04F8_1F9208[poolIndexOrPlayerZ].unk4, D_802E04F8_1F9208[poolIndexOrPlayerZ].unk6);
				}
				poolIndexOrPlayerZ += 1;
			} while (poolIndexOrPlayerZ < 0xE);
		}
	}

	SetPrecipitationIntensity(0x1F4);
	volumeJitter = (f32) (func_800038E0_44E0() % 100) / 2000.0f;
	if (currentShieldWallIndex != 3) {
		func_801371B8_146168(D_802E0FBA, 0x18C, currentPlayerVehicle->positionX, (s16) (currentPlayerVehicle->positionY - 0xFA0), currentPlayerVehicle->positionZ, (f32) (0.325 + (f64) volumeJitter));
		if ((((u32) D_80052A8C % 400U) == 0) && (((u32) D_80052A8C == 400U) || (((u32) D_80052A8C >= 0x191U) && ((func_800038E0_44E0() % 10) == 0)))) {
			func_800C0D1C_CFCCC(-0x50, 0x50, 0);
		}
	}

	// stage 4 lightning - different intensity/randomness based on how far north/south player is
	if (currentShieldWallIndex == 3) {
		poolIndexOrPlayerZ = currentPlayerVehicle->positionZ;

		// south of coord 15361 (pretty close to processor), lightning directly attacks player
		if (poolIndexOrPlayerZ >= 0x3C01) {
			osSyncPrintf("Damage\n");
			func_801371B8_146168(D_802E0FBA, 0x18C, currentPlayerVehicle->positionX, (s16) (currentPlayerVehicle->positionY - 0x5DC), currentPlayerVehicle->positionZ, 0.4f);
			if ((((u32) D_80052A8C % 10U) == 0) && !(func_800038E0_44E0() % 4) && (func_800C0D1C_CFCCC(-0x50, 0x50, 1) != 0)) {
				randomX = 0x400 - (func_800038E0_44E0_U16() >> 5);
				randomZ = 0x400 - (func_800038E0_44E0_U16() >> 5);
				boltStartX = currentPlayerVehicle->positionX + randomX;
				boltStartY = currentPlayerVehicle->positionY + 0x5DC;
				boltStartZ = currentPlayerVehicle->positionZ + randomZ;
				strikeX = currentPlayerVehicle->positionX;
				strikeY = currentPlayerVehicle->positionY;
				strikeZ = currentPlayerVehicle->positionZ;
				CreateLightningEffect(boltStartX, boltStartY, boltStartZ, strikeX, strikeY, strikeZ, 6);
				CreateDirectionalSparksEffect(strikeX, strikeY, strikeZ, 0, 0x7F, 0, 0x64, 0xFF, 0x18, 2, 0xD2, 0xD2, 0xFA);
				CreateLightningWithImpactBubbleEffect(strikeX, strikeY, strikeZ, 0xC8, 0xC8, 0xC8, 0xFF);
				func_800DEA08_ED9B8(strikeX, strikeY, strikeZ, 0xC8, 0xA, 8, 0x28, 0xDC, 0x50, 0x50, 0x50);
				func_800E35E0_F2590(0xFF);
				func_80135D44_144CF4(strikeX, strikeY, strikeZ, 3.0f);

				// different damage if adam or vehicle
				if (currentPlayerVehicle->typeIndex != VEHICLE_ADAM) {
					func_80123E90_132E40(currentPlayerVehicle, 0xC8); // on easy, vehicles observed to take 60 damage per strike
					return;
				}
				func_80123E90_132E40(currentPlayerVehicle, 0x4B); // on easy, adam observed to take 22 damage per strike
			}

		// farther north, lightning is more random with offsets; if player stands still, lightning never actually hits	
		} else {
			volumeJitterDouble = (f64) volumeJitter;
			if (poolIndexOrPlayerZ >= 0x2301) {
				func_801371B8_146168(D_802E0FBA, 0x18C, currentPlayerVehicle->positionX, (s16) (currentPlayerVehicle->positionY - (s16) (s32) ((2500.0f * ((f32) (0x3C00 - poolIndexOrPlayerZ) / 12800.0f)) + 1500.0f)), poolIndexOrPlayerZ, (f32) (((f64) (1.0f - ((f32) (0x3C00 - poolIndexOrPlayerZ) / 12800.0f)) * 0.075) + 0.325 + volumeJitterDouble));
				if ((((u32) D_80052A8C % 10U) == 0) && !(func_800038E0_44E0() % 8) && (func_800C0D1C_CFCCC(-0x50, 0x50, 1) != 0)) {
					randomX = 0x400 - (func_800038E0_44E0_U16() >> 5);
					randomZ = 0x400 - (func_800038E0_44E0_U16() >> 5);
					boltStartX = currentPlayerVehicle->positionX + randomX;
					boltStartY = currentPlayerVehicle->positionY + 0x5DC;
					boltStartZ = currentPlayerVehicle->positionZ + randomZ;
					strikeX = currentPlayerVehicle->positionX + (randomX / 2);
					strikeZ = currentPlayerVehicle->positionZ + (randomZ / 2);

					strikeY = GetTerrainHeightFixed_4Args(strikeX, strikeZ, boltStartZ, currentPlayerVehicle->positionX) >> 8;
					CreateLightningEffect(boltStartX, boltStartY, boltStartZ, strikeX, strikeY, strikeZ, 5);
					func_800DEA08_ED9B8(strikeX, strikeY, strikeZ, 0xC8, 0xA, 8, 0x28, 0xDC, 0x50, 0x50, 0x50);
					CreateDirectionalSparksEffect(strikeX, strikeY, strikeZ, 0, 0x7F, 0, 0x64, 0xFF, 0x10, 2, 0xD2, 0xD2, 0xFA);
					func_80135D44_144CF4(strikeX, strikeY, strikeZ, 3.0f);
				}
			} else if (poolIndexOrPlayerZ >= 0xA01) {
				func_801371B8_146168(D_802E0FBA, 0x18C, currentPlayerVehicle->positionX, (s16) (currentPlayerVehicle->positionY - (s16) (s32) ((2500.0f * ((f32) (0x3C00 - poolIndexOrPlayerZ) / 12800.0f)) + 1500.0f)), poolIndexOrPlayerZ, (f32) (((f64) (1.0f - ((f32) (0x3C00 - poolIndexOrPlayerZ) / 12800.0f)) * 0.075) + 0.325 + volumeJitterDouble));
				if ((((u32) D_80052A8C % 10U) == 0) && ((func_800038E0_44E0() % 12) == 0) && (func_800C0D1C_CFCCC(-0x50, 0x50, 1) != 0)) {
					randomX = 0x400 - (func_800038E0_44E0_U16() >> 5);
					randomZ = 0x400 - (func_800038E0_44E0_U16() >> 5);
					boltStartX = currentPlayerVehicle->positionX + randomX;
					boltStartY = currentPlayerVehicle->positionY + 0x5DC;
					boltStartZ = currentPlayerVehicle->positionZ + randomZ;
					strikeX = currentPlayerVehicle->positionX + (randomX * 2);
					strikeZ = currentPlayerVehicle->positionZ + (randomZ * 2);

					strikeY = GetTerrainHeightFixed(strikeX, strikeZ) >> 8;
					CreateLightningEffect(boltStartX, boltStartY, boltStartZ, strikeX, strikeY, strikeZ, 4);
					CreateDirectionalSparksEffect(strikeX, strikeY, strikeZ, 0, 0x7F, 0, 0x64, 0xFF, 0x10, 2, 0xD2, 0xD2, 0xFA);
					func_800DEA08_ED9B8(strikeX, strikeY, strikeZ, 0xC8, 0xA, 8, 0x28, 0xDC, 0x50, 0x50, 0x50);
					func_80135D44_144CF4(strikeX, strikeY, strikeZ, 3.0f);
				}
			} else {
				func_801371B8_146168(D_802E0FBA, 0x18C, currentPlayerVehicle->positionX, (s16) (currentPlayerVehicle->positionY - 0xFA0), poolIndexOrPlayerZ, (f32) (volumeJitterDouble + 0.325));
				if ((((u32) D_80052A8C % 100U) == 0) && ((func_800038E0_44E0() % 10) == 0)) {
					osSyncPrintf("CREATE LIGHTNING!\n");
					func_800C0D1C_CFCCC(-0x50, 0x50, 0);
				}
			}
		}
	}
}

// mission table offset 0xC - called through mission table offset 0x13 when level loads, if kris knife not complete
// US func_802D7938_1F0648
void EnableJavaStorm(void) {
	EnqueueCallback(&UpdateJavaStorm);
}

// mission table offset 0xD
// US func_802D795C_1F066C
void DisableJavaStorm(void) {
	DequeueCallback(&UpdateJavaStorm);
}

// level's objectives/progression
void func_802D7980_1F0690(void) {
	switch (currentObjective) {
	case 0:
		if (IsPlayerWithinXTilesOf(-0x11, 0x43, 2) != 0) {
			SetObjective(1);
		}
		break;
	case 1:
		if (func_8000726C_7E6C(1) != 0) {
			SetObjective(2);
		}
		break;
	case 2:
		if (IsPlayerWithinXTilesOf(0x2C, 0x61, 3) != 0) {
			SetObjective(3);
		}
		break;
	case 3:
		if (IsPlayerWithinXTilesOf(0x5B, 0x5F, 3) != 0) {
			SetObjective(4);
		}
		break;
	case 4:
		if (IsPlayerWithinXTilesOf(0x49, 0x23, 2) != 0) {
			SetObjective(5);
		}
		break;
	case 5:
		if (IsPlayerWithinXTilesOf(0x4E, 0x12, 2) != 0) {
			SetObjective(6);
		}
		break;
	case 6:
		if (IsPlayerWithinXTilesOf(0x6A, -0xB, 3) != 0) {
			SetObjective(7);
		}
		break;
	case 7:
	case 8:
		break;
	case 9:
		if (IsPlayerWithinXTilesOf(7, -0x50, 8) != 0) {
			SetObjective(0xA);
		}
		break;
	case 10:
		if (IsPlayerWithinXTilesOf(-0x2F, -0x46, 3) != 0) {
			SetObjective(0xB);
		}
		break;
	case 11:
		if (IsPlayerWithinXTilesOf(-0x64, -0x23, 6) != 0) {
			SetObjective(0xC);
		}
		break;
	case 12:
		if (func_8000726C_7E6C(0x21) != 0) {
			SetObjective(0xD);
		}
		break;
	case 13:
		break;
	}
}

// Sniper behavior/updates specs.unk48
void func_802D7B68_1F0878(u8 arg0) {
	s16 sp5E;
	s16 sp5C;
	s16 sp5A;
	s16 sp58;
	s16 sp56;
	s16 sp50[3];
	s32 sp44[3];
	s32 sp40;
	s16 sp3E;
	s16 sp38[2];
	s16 sp36;
	s16 sp34;

	sp3E = alienInstances[arg0].typeIndex;
	sp5E = alienInstances[arg0].rootJointIndex;
	sp5C = D_8014DD50[sp5E].unkC;
	sp58 = D_8014DD50[sp5C].unkC;
	sp5A = D_8014DD50[sp58].unkD;
	sp56 = D_8014DD50[sp5A].unkD;
	func_800808F0_8F8A0(arg0, &alienInstances[arg0].direction);
	D_8014DD50[sp5E].unk6Unsigned = alienInstances[arg0].facing;
	D_8014DD50[sp5C].unk6 = -D_8014DD50[sp5E].unk6Unsigned;
	func_80086164_95114(arg0, sp5C);
	sp50[0] = 0x3C;
	sp50[1] = -8;
	sp50[2] = 0x70;
	func_800A931C_B82CC(sp5C, sp50, sp44);
	sp50[0] = sp44[0];
	sp50[1] = sp44[1];
	sp50[2] = sp44[2];
	func_800A931C_B82CC(sp5E, sp50, sp44);
	alienTypes[sp3E].gun1X = sp44[0];
	alienTypes[sp3E].gun1Y = sp44[1];
	alienTypes[sp3E].gun1Z = sp44[2];
	sp40 = func_80084E54_93E04(currentPlayerVehicle, &alienInstances[arg0]);
	if ((func_8000726C_7E6C(0x11) != 0) && (func_8000726C_7E6C(0x2C) == 0) && (func_80084FE8_93F98(arg0, 0x418) != 0)) {
		alienInstances[arg0].flags &= ~ALIEN_FLAG_PLAYER;
		alienInstances[arg0].targetX = buildingInstances[50].xCoord;
		alienInstances[arg0].targetY = buildingInstances[50].yCoord;
		alienInstances[arg0].targetZ = buildingInstances[50].zCoord;
		if (func_80087188_96138(arg0, 0, 0x28) != 0) {
			alienInstances[arg0].unk1E = 5;
		}
		if (alienInstances[arg0].unk1E != 0) {
			alienInstances[arg0].unk1E--;
		}
	} else {
		if (currentLevel == LEVEL_GREECE) {
			sp34 = 0x3C;
		} else {
			sp34 = 0x1E;
		}
		if ((func_80084FE8_93F98(arg0, 0x830) != 0) && (sp40 < 0x7D0)) {
			alienInstances[arg0].unk26++;
			if ((sp34 + 0x28) < alienInstances[arg0].unk26) {
				alienInstances[arg0].unk1E = 0x28;
				alienInstances[arg0].flags &= ~ALIEN_FLAG_UNKE;
				alienInstances[arg0].unk26 = 0;
			}
			if (func_80087188_96138(arg0, 0, 0x28) != 0) {
				alienInstances[arg0].animCounter = 0;
					alienInstances[arg0].flags |= (ALIEN_FLAG_UNKG | ALIEN_FLAG_UNKE);
				alienInstances[arg0].flags |= ALIEN_FLAG_UNKD;
			alienInstances[arg0].unk1E = 6;
			}
		} else {
			alienInstances[arg0].unk26 = 0;
			alienInstances[arg0].unk1E = 0;
		}
		if (alienInstances[arg0].flags & (ALIEN_FLAG_UNKG | ALIEN_FLAG_UNKD)) {
			if (alienInstances[arg0].flags & ALIEN_FLAG_Z) {
				sp38[0] = sp58;
			} else {
				sp38[0] = sp5A;
			}
			sp38[1] = sp56;
			if (func_80081F18_90EC8(arg0, 2, 2, sp38, D_802E05C0_1F92D0) == 2) {
				alienInstances[arg0].flags &= ~ALIEN_FLAG_UNKG;
			}
		}
		if (alienInstances[arg0].unk1E != 0) {
			alienInstances[arg0].unk1E--;
		}
	}
}

// called thru Sentry on-death function below this
void func_802D7EAC_1F0BBC(u8 arg0) {
	if (alienInstances[arg0].flags & (ALIEN_FLAG_ACTIVATION_PENDING | ALIEN_FLAG_IN_ACTIVE_LIST)) {
		CreateColoredExplosionEffect(alienInstances[arg0].positionX, alienInstances[arg0].positionY + 0x14, alienInstances[arg0].positionZ, alienTypes[alienInstances[arg0].typeIndex].collisionRadius, 0);
		alienInstances[arg0].unk24 = func_800C2274_D1224(alienInstances[arg0].positionX, alienInstances[arg0].positionY + 0x64, alienInstances[arg0].positionZ, 2);
		alienInstances[arg0].unk2C = 0x5A;
		alienInstances[arg0].unk3D = 0;
		StartFireEffect(alienInstances[arg0].positionX, alienInstances[arg0].positionY, alienInstances[arg0].positionZ, alienTypes[alienInstances[arg0].typeIndex].collisionRadius + 0x32, 0x5A, 0xF0, 0x78, 0);
	}
}

// Sentry on-death function with child Flea spawn 
void func_802D7FCC_1F0CDC(u8 arg0) {
	u8 rootId;
	u8 bodyId;
	u8 limbId;
	u8 tipId;
	u8 sp73;
	s16 childId;
	s16 childValue;
	s32 sp68;
	s32 sp64;
	s32 sp60;
	s32 randomSize;
	s32 pad1[2];
	u16 randomOffset[3];

	if ((alienInstances[arg0].flags << 11) >= 0) {
		func_802D7EAC_1F0BBC(arg0);
		return;
	}

	rootId = alienInstances[arg0].rootJointIndexLowByte;
	bodyId = D_8014DD50[rootId].unkC;
	limbId = D_8014DD50[bodyId].unkC;
	tipId = D_8014DD50[limbId].unkD;
	sp73 = D_8014DD50[tipId].unkD;

	if (alienInstances[arg0].unk2C < 0x51) {
		func_80128428_1373D8(&alienInstances[arg0], D_8014DD50[bodyId].unk0 + D_8014DD50[sp73].unk0, D_8014DD50[bodyId].unk2 + D_8014DD50[sp73].unk2, D_8014DD50[bodyId].unk4 + D_8014DD50[sp73].unk4, &sp68, &sp64, &sp60);

		if (alienInstances[arg0].unk2C >= 0x4B) {
			D_8014DD50[sp73].unk2 += 0xA;
			if (alienInstances[arg0].unk24 != 0xFC) {
				CreateSmokePuffEffect(sp68, sp64, sp60, alienInstances[arg0].unk3C, 2);
			}
		} else if (alienInstances[arg0].unk2C == 0x4A) {
			D_8014DD50[sp73].unk2 += 0xA;
			childId = func_8007956C_8851C(0xD); // spawn type 0xD Flea
			alienInstances[arg0].unk3C = childId;
			alienInstances[arg0].unk26 = 0;
			alienInstances[childId].unk48 = sp64 + 0xA;
			alienInstances[childId].stage = alienInstances[arg0].stage;
			alienInstances[childId].previousX = sp68;
			alienInstances[childId].positionX = sp68;
			alienInstances[childId].previousZ = sp60;
			alienInstances[childId].positionZ = sp60;
			childValue = alienInstances[childId].unk48;
			alienInstances[childId].previousY = childValue;
			alienInstances[childId].positionY = childValue;
			childValue = alienInstances[arg0].facing;
			alienInstances[childId].facing = childValue;
			alienInstances[childId].direction = childValue;
			alienInstances[childId].flags |= ALIEN_FLAG_FALL;
			alienInstances[childId].speed = 0x200;
			AddActiveObject(childId);
		} else if (alienInstances[arg0].unk26 == 0) {
			childId = (s8)alienInstances[arg0].unk3C;

			if (alienInstances[childId].flags & (ALIEN_FLAG_ACTIVATION_PENDING | ALIEN_FLAG_IN_ACTIVE_LIST)) {
				func_80088E10_97DC0(sp73);
				alienInstances[arg0].unk26 = 1;
			} else {
				D_8014DD50[sp73].unk2 += 0xA;
				alienInstances[childId].unk48 = sp64 + 0xA;
				if (alienInstances[arg0].unk24 != 0xFC) {
					CreateSmokePuffEffect(sp68, sp64, sp60, alienInstances[arg0].unk3C, 2);
				}
			}
		}
	}

	if (D_8014DD50[tipId].unkAUnsigned < 0x1000) {
		D_8014DD50[tipId].unkAUnsigned += 0x400;
		D_8014DD50[limbId].unkAUnsigned += 0x400;
	}

	if (alienInstances[arg0].unk2C < 0x4A) {
		D_8014DD50[bodyId].unk6Unsigned += 0x96;
		if ((alienInstances[arg0].unk2C % ((func_800038E0_44E0() % 7) + 1)) == 0) {
			randomOffset[0] = func_800038E0_44E0();
			randomOffset[1] = func_800038E0_44E0();
			randomOffset[2] = func_800038E0_44E0();
			randomSize = func_800038E0_44E0();
			func_800DFA34_EE9E4(
					alienInstances[arg0].positionX + randomOffset[0] % 100 - 0x32,
					alienInstances[arg0].positionY + randomOffset[1] % 100 - 0x32,
					alienInstances[arg0].positionZ + randomOffset[2] % 100 - 0x32,
				(randomSize % 20) + 0x14,
				0);
		}
	}

	if (alienInstances[arg0].unk2C == 1) {
		CreateColoredExplosionEffect(alienInstances[arg0].positionX, alienInstances[arg0].positionY, alienInstances[arg0].positionZ, alienTypes[alienInstances[arg0].typeIndex].collisionRadius * 1.5, 6);
	}
}

// SwampFlea behavior helper
s32 func_802D8578_1F1288(u8 arg0, s32 arg1, s32 arg2) {
	s32 sp24;
	AlienInstance *alien;

	alien = &alienInstances[arg0];
	sp24 = 0;

	alien->pitch = func_8009395C_A290C(arg0, alien->facing);
	alien->roll = func_8009395C_A290C(arg0, alien->facing + 0x4000);

	if (((GetTerrainHeightFixed(alien->positionX, alien->positionZ) >> 8) + 0x12C) < alien->positionY) {
		func_80088760_97710(alien);
	}

	if (alien->flags & ALIEN_FLAG_FALL) {
		alien->facing = alien->direction;
		if (waterLevel < alien->positionY) {
			alien->velocityY = alien->velocityY + 0x30;
		}
		if (alien->collisionFlags & 4) {
			alien->speed = 0;
		}
		if ((alien->collisionFlags & 2) && ((alien->waitCounter == 0) || (alien->velocityY != 0))) {
			alien->flags = alien->flags | (ALIEN_FLAG_FALL | ALIEN_FLAG_UNKD);
			alien->animCounter = 0;
			alien->velocityY = arg2;
			alien->unk2C = arg1;
			sp24 = 1;
		}
		alien->waitCounter = alien->velocityY;
	} else {
		alien->speed = 0;
		if (alien->unk2C != 0) {
			alien->unk2C = alien->unk2C - 1;
		} else {
			alien->flags = alien->flags | (ALIEN_FLAG_FALL | ALIEN_FLAG_UNKD);
			alien->animCounter = 0;
			alien->velocityY = arg2;
			alien->unk2C = arg1;
			sp24 = 1;
		}
		if (alien->collisionFlags & 1) {
			alien->unk2C = 0;
		}
	}

	return sp24;
}

// Flea enemy behavior helper
void func_802D872C_1F143C(u8 arg0) {
	s32 sp24;
	AlienInstance *alien;
	alien = &alienInstances[arg0];
	if ((alien->flags & ALIEN_FLAG_UNKE) && (alien->unk2C >= 0xF)) {
		func_80088760_97710(alien);
	}
	if (alien->unk2C == 0xE) {
		sp24 = func_80084F00_93EB0((EntityInstance *)currentPlayerVehicle, (EntityInstance *)alien) - vehicleTypes[currentPlayerVehicle->typeIndex].collisionRadius - alienTypes[alien->typeIndex].collisionRadius;
		if ((func_80084FE8_93F98(arg0, 0x800) != 0) && (sp24 < 0x8C)) {
			alien->flags = alien->flags | ALIEN_FLAG_UNKE;
		}
	}
}

// Flea (enemytype 0xD) behavior/updates specs.unk48
void func_802D8830_1F1540(u8 arg0) {
	s16 sp3C[2];
	AlienInstance *alien;
	s32 sp34;

	alien = &alienInstances[arg0];

	if (alien->unk48 != 0) {
		alien->positionY = alien->unk48;
		alien->unk48 = 0;
	}

	sp34 = func_802D8578_1F1288(arg0, 0x14, 0x180);

	if (alien->collisionFlags & 0x8) {
		func_80088760_97710(alien);
	}

	if ((s32)(alien->flags << 1) < 0) {
		if (sp34 != 0) {
			if (!(alien->collisionFlags & 0x1)) {
				alien->speed = alienTypes[alien->typeIndex].defaultSpeed;
			}
		}
		func_800808F0_8F8A0(arg0, &alien->direction);
		if (alien->flags & 0x1000) {
			s16 tempc;

			tempc = D_8014DD50[(s32)alien->rootJointIndex].unkC;
			sp3C[0] = tempc;
			sp3C[1] = D_8014DD50[(s32)tempc].unkD;
			if (func_80081F18_90EC8(arg0, 2, 2, sp3C, D_802E0608_1F9318) == 2) {
				alien->flags = (s32)(alien->flags & ~ALIEN_FLAG_UNKD);
			}
		}
	} else {
		func_802D872C_1F143C(arg0);
	}

	if (alien->flags & 0x2000) {
		if (D_80052A8C & 0x1) {
			alien->flags = (s32)(alien->flags | 0x80000000);
		}
	}
}

// on-death function shared by Flea and SwampFlea
void func_802D89C4_1F16D4(u8 arg0)
{
	u8 alienTypeIndex;
	s32 newv;
	AlienInstance *alien;
	AlienInstance *parentAlien;
	s16 parentAlienIndex;
	alien = &alienInstances[arg0];
	parentAlienIndex = alien->parentIndex;
	alienTypeIndex = alien->typeIndex;
	if (!(alien->flags & ALIEN_FLAG_DEAD))
	{
		// bookkeep against flea parent's "minion" counter unk24 ONLY if parent is a Processor
		// Greece's processor spawns Fleas, not Java's, so assume this func was just copied over from Greece
		if (parentAlienIndex != 0xFF)
		{
			parentAlien = &alienInstances[parentAlienIndex];
			if (parentAlien->typeIndex == ALIEN_PROCESSOR)
			{
				parentAlien->unk24 = (u8)(parentAlien->unk24 - 1);
			}
		}

		if (alien->flags & (ALIEN_FLAG_ACTIVATION_PENDING | ALIEN_FLAG_IN_ACTIVE_LIST))
		{
			func_80137468_146418(arg0, 0xD);
			if ((alien->collisionFlags & 8) || (alien->flags & ALIEN_FLAG_UNKE))
			{
				alien->flags = (s32)(alien->flags | ALIEN_FLAG_DEAD);
				func_80124B5C_133B0C(alien->positionX, alien->positionY, alien->positionZ, 0x12C, 0xC8);
				CreateColoredExplosionEffect(alien->positionX, alien->positionY, alien->positionZ, (alienTypes[alienTypeIndex].collisionRadius * 3), 4);
				alien->unk2C = 1;
				return;
			}
			CreateColoredExplosionEffect(alien->positionX, alien->positionY, alien->positionZ, (alienTypes[alienTypeIndex].collisionRadius * 2), 0);
			newv = (func_800038E0_44E0() >> 7);
			alien->velocityY = ((alien->velocityY + newv) + 0x300);
			alien->flags = (alien->flags | ALIEN_FLAG_FALL);
			alien->targetX = (0x1000 - (func_800038E0_44E0() >> 5));
			alien->targetZ = (0x1000 - (func_800038E0_44E0() >> 5));
			alien->unk26 = 1U;
			alien->unk2C = 0x50;
			alien->speed = 0x300;
		}
	}
	if ((alien->velocityY <= 0) && (alien->unk26 != 0))
	{
		newv = (func_800038E0_44E0() >> 7);
		alien->velocityY = ((alien->velocityY + newv) + 0x300);
		alien->unk26 = 0U;
		if (alien->flags & (ALIEN_FLAG_ACTIVATION_PENDING | ALIEN_FLAG_IN_ACTIVE_LIST))
		{
			CreateColoredExplosionEffect(alien->positionX, alien->positionY, alien->positionZ, (alienTypes[alienTypeIndex].collisionRadius * 2), 0);
		}
		alien->unk24 = func_800C2274_D1224(alien->positionX, alien->positionY, alien->positionZ, 2);
	}
	if (((!(alien->flags & 0x40000000)) || (alien->collisionFlags & 1)) && (alien->unk2C > 0))
	{
		if (alien->flags & 0x600)
		{
			CreateColoredExplosionEffect(alien->positionX, alien->positionY, alien->positionZ, (alienTypes[alienTypeIndex].collisionRadius * 2), 2);
		}
		alien->unk2C = 1;
		return;
	}
	alien->roll = (s16)(alien->roll + alien->targetZ);
	alien->pitch = (s16)(alien->pitch + alien->targetX);
	if (alien->unk26 == 0)
	{
		CreateSmokePuffEffect(alien->positionX, alien->positionY, alien->positionZ, alien->unk24, 2);
	}
}

// Piranha behavior/updates specs.unk4C
void func_802D8D14_1F1A24(u8 arg0) {
	alienInstances[arg0].flags = alienInstances[arg0].flags & 0xBFFFEFFF;
	func_800873A8_96358(arg0);
}

// Piranha behavior/updates specs.unk48
void func_802D8D68_1F1A78(u8 arg0)
{
	s32 temp_v0;
	s32 temp_v1;
	s32 distSq;
	s8 sp43;
	s8 sp42;
	s16 pad;
	s8 sp33;
	s8 sp2F;

	if (alienInstances[arg0].collisionFlags & 1)
	{
		func_8008064C_8F5FC(arg0);
	}
	else
	{
		func_8008076C_8F71C(arg0);
	}
	distSq = ((alienInstances[arg0].positionZ - alienInstances[arg0].targetZ) *
			  (alienInstances[arg0].positionZ - alienInstances[arg0].targetZ)) +
			 ((alienInstances[arg0].positionX - alienInstances[arg0].targetX) *
			  (alienInstances[arg0].positionX - alienInstances[arg0].targetX));
	if ((distSq >= 0x225511) || (alienInstances[arg0].collisionFlags & 1))
	{
		alienInstances[arg0].flags |= ALIEN_FLAG_TARGET_PT;
		alienInstances[arg0].flags &= ~(ALIEN_FLAG_CIRCLING | ALIEN_FLAG_AWAY);
	}
	else if (distSq >= 0xF4241)
	{
		alienInstances[arg0].flags |= ALIEN_FLAG_CIRCLING;
		alienInstances[arg0].flags &= ~(ALIEN_FLAG_TARGET_PT | ALIEN_FLAG_AWAY);
	}
	else
	{
		alienInstances[arg0].flags |= ALIEN_FLAG_TARGET_PT | ALIEN_FLAG_AWAY;
		alienInstances[arg0].flags &= ~ALIEN_FLAG_CIRCLING;
	}
	if (alienInstances[arg0].flags & ALIEN_FLAG_UNKD)
	{
		if (alienInstances[arg0].unk2C != 0)
		{
			alienInstances[arg0].unk2C--;
		}
		else
		{
			alienInstances[arg0].velocityY = alienInstances[arg0].velocityY + 0x40;
		}
		if ((alienInstances[arg0].velocityY < 0) && (waterLevel < alienInstances[arg0].positionY))
		{
			alienInstances[arg0].unk1E = 0;
			if (alienInstances[arg0].flags & ALIEN_FLAG_PLAYER)
			{
				func_800871CC_9617C(arg0, 0, 0x18);
			}
			else
			{
				func_80129354_138304(&alienInstances[arg0], 0, alienInstances[arg0].targetX, alienInstances[arg0].targetY, alienInstances[arg0].targetZ);
			}
			alienInstances[arg0].flags &= ~ALIEN_FLAG_UNKD;
		}
		if (!(alienInstances[arg0].flags & ALIEN_FLAG_FALL))
		{
			alienInstances[arg0].flags |= ALIEN_FLAG_FALL;
			alienInstances[arg0].unk2C = 0;
		}
	}
	else if (alienInstances[arg0].flags & ALIEN_FLAG_FALL)
	{
		if (alienInstances[arg0].positionY < waterLevel)
		{
			if (alienInstances[arg0].velocityY < (-0x60))
			{
				alienInstances[arg0].velocityY += 0x40;
			}
		}
		if (alienInstances[arg0].positionY < (waterLevel - 0x14))
		{
			alienInstances[arg0].flags &= ~ALIEN_FLAG_FALL;
		}
	}
	else if ((func_800038E0_44E0() < 1000) && (alienInstances[arg0].unk1E == 0) &&
			 (alienInstances[arg0].speed >= 0x81))
	{
		sp43 = alienInstances[arg0].positionX >> 8;
		sp42 = alienInstances[arg0].positionZ >> 8;
		temp_v0 = sp43 - 1;
		sp33 = sp42 - 1;
		sp2F = sp42 + 1;
		if ((func_800B325C_C220C(temp_v0, sp33, 0x1000) != 0) &&
			(func_800B325C_C220C(temp_v0, sp42, 0x1000) != 0))
		{
			if (func_800B325C_C220C(temp_v0, sp42 + 1, 0x1000) != 0)
			{
				temp_v0 = sp43 + 1;
				if (func_800B325C_C220C(temp_v0, sp33, 0x1000) &&
					func_800B325C_C220C(temp_v0, sp42, 0x1000) &&
					func_800B325C_C220C(temp_v0, sp2F, 0x1000) &&
					func_800B325C_C220C(sp43, sp33, 0x1000) &&
					func_800B325C_C220C(sp43, sp2F, 0x1000))
				{
					alienInstances[arg0].flags |= ALIEN_FLAG_FALL | ALIEN_FLAG_UNKD;
					alienInstances[arg0].unk2C = 6;
					alienInstances[arg0].velocityY = 0;
				}
			}
		}
	}
	else
	{
		alienInstances[arg0].velocityY = 0;
	}
	if (alienInstances[arg0].positionY < (waterLevel + 5))
	{
		func_800E24B8_F1468(arg0);
	}
	temp_v0 = D_8014DD50[alienInstances[arg0].rootJointIndex].unkC;
	temp_v1 = D_8014DD50[temp_v0].unkD;
	alienInstances[arg0].pitch = -alienInstances[arg0].velocityY * 8;

	D_8014DD50[temp_v1].unkA = alienInstances[arg0].pitch;
	D_8014DD50[temp_v0].unk6 = (4000.0 * ((((f32)sins((arg0 + D_80052A8C) * 0x7D0))) / 32768.0));
	D_8014DD50[temp_v1].unk6 = D_8014DD50[temp_v0].unk6Unsigned;
	if (alienInstances[arg0].unk1E != 0)
	{
		alienInstances[arg0].unk1E--;
	}
}

// "Warrior1" / Roach Gunner behavior/updates specs.unk48
void func_802D91F8_1F1F08(u8 arg0) {
	u16 sp6A;
	s16 spC4;
	s32 var_a3;
	s16 spBE;
	s16 spBC;
	s16 spBA;
	s16 spB8;
	s32 joint1;
	s16 joints[2];
	s8 spAF;
	s32 joint2;
	s32 scaleOrFlags;
	Unk8014DD50 *root;
	s32 sp9C;
	s32 sp98;
	s32 sp94;
	s16 sp92;
	u16 temp_u16;
	s16 tmp;
	s32 dx;
	AlienType *sp54;
	s32 tempV1;
	f32 sp7C;
	s16 new_var;
	s32 new_var2;
	s16 sp72;

	sp6A = alienInstances[arg0].typeIndex;
	var_a3 = alienInstances[arg0].rootJointIndex;
	spC4 = D_8014DD50[var_a3].unkC;
	root = &D_8014DD50[spC4];
	joint1 = root->unkD;
	joint2 = D_8014DD50[joint1].unkD;
	spBE = D_8014DD50[joint2].unkD;
	spBC = D_8014DD50[spBE].unkD;
	spBA = D_8014DD50[spBE].unkC;
	spB8 = D_8014DD50[spBC].unkC;
	sp54 = &alienTypes[sp6A];
	if (alienInstances[arg0].hitPoints < (((s32)sp54->healthMeterSize) / 4)) {
		func_80089200_981B0(arg0, 4, 0x5A);
	}

	func_80085780_94730(arg0);

	if ((alienInstances[arg0].flags & ALIEN_FLAG_PLAYER) || (func_800859F4_949A4(arg0) != 0)) {
		func_80085E2C_94DDC(arg0, spC4, 0x2000);
		func_800808F0_8F8A0(arg0, &alienInstances[arg0].direction);
		func_8008554C_944FC(arg0);
		if ((func_80084FE8_93F98(arg0, 0x800) != 0) && (alienInstances[arg0].hasClearShot != 0)) {
			alienInstances[arg0].unk48 = 1;
		}
		if ((alienInstances[arg0].unk48 == 1) && (alienInstances[arg0].unk3C == 0)) {
			if ((f64)tempV1 * (f64)tempV1) {
			}
			if ((f32)tempV1 * (f32)tempV1) {
			}
			if (!(alienInstances[arg0].flags & ALIEN_FLAG_UNKD) && (currentLevel == LEVEL_AMERICA)) {
				alienInstances[arg0].flags |= ALIEN_FLAG_UNKD;
				alienInstances[arg0].unk3C = 0x3C;
			}
		}
		if ((currentLevel == LEVEL_JAVA) && (alienInstances[arg0].unk48 != 0)) {
			alienInstances[arg0].unk3C = 1;
		}
	}

	if (alienInstances[arg0].flags & ALIEN_FLAG_UNKD) {
		if (alienInstances[arg0].unk3C < 0x1E) {
			D_8014DD50[joint1].unk4 = (s16)(((s32)(D_80052A8C & 1) * -16) - 0x18);
			D_8014DD50[joint2].unk4 = (s16)(((s32)(D_80052A8C & 1) * -16) - 0x1C);

			root->unkA = (u16)(root->unkAUnsigned - 0xC8);
			func_80128428_1373D8(&alienInstances[arg0], alienTypes[alienInstances[arg0].typeIndex].gun1X, alienTypes[alienInstances[arg0].typeIndex].gun1Y, alienTypes[alienInstances[arg0].typeIndex].gun1Z, &sp9C, &sp98, &sp94);
			CreateRadialSparksEffect((s16)sp9C, (s16)sp98, (s16)sp94, 0xC8, 3, 0xF, 0xA);

			func_80128428_1373D8(&alienInstances[arg0], -alienTypes[alienInstances[arg0].typeIndex].gun1X, alienTypes[alienInstances[arg0].typeIndex].gun1Y, alienTypes[alienInstances[arg0].typeIndex].gun1Z, &sp9C, &sp98, &sp94);
			CreateRadialSparksEffect((s16)sp9C, (s16)sp98, (s16)sp94, 0xC8, 3, 0xF, 0xA);
		}

		scaleOrFlags = currentLevel;
		if (alienInstances[arg0].unk3C == 0) {
			alienInstances[arg0].flags &= ~ALIEN_FLAG_UNKD;
			alienInstances[arg0].unk3C = 0x50;
			alienInstances[arg0].unk48 = 0;
		}
	} else {
		root->unkAUnsigned += 0x1F4;
		scaleOrFlags = currentLevel;
		if (((s32)root->unkAUnsigned > 0) && ((s32)root->unkAUnsigned < 0x1F5)) {
			root->unkA = 0U;
		}
	}

	dx = alienInstances[arg0].unk26;
	if (dx != 0) {
		alienInstances[arg0].unk26 = dx - 1;
	}
	dx = alienInstances[arg0].unk26;
	tempV1 = dx;
	if ((f32)dx * (f32)dx) {
	}
	if (dx >= 0x21) {
		tempV1 = alienInstances[arg0].unk26 = 0;
	}
	if ((f32)scaleOrFlags * (f32)scaleOrFlags) {
	}
	if (scaleOrFlags == 2) {
		D_8014DD50[joint1].unk8 = (u16)((tempV1 * 128) + D_8014DD50[joint1].unk8Unsigned);
		D_8014DD50[joint2].unk8 = (u16)(D_8014DD50[joint2].unk8Unsigned - (tempV1 * 128));
	} else {
		scaleOrFlags = tempV1 * 230;
		D_8014DD50[joint1].unk8 = (u16)(D_8014DD50[joint1].unk8Unsigned + scaleOrFlags);
		D_8014DD50[joint2].unk8 = (u16)(D_8014DD50[joint2].unk8Unsigned - scaleOrFlags);
	}

	if (spBA == -1) {
		scaleOrFlags = tempV1 * 128;
		D_8014DD50[spBE].unk8 = (u16)(D_8014DD50[spBE].unk8Unsigned + scaleOrFlags);
		D_8014DD50[spBC].unk8 = (u16)(D_8014DD50[spBC].unk8Unsigned - scaleOrFlags);
	}

	if ((f64)tempV1 * (f64)tempV1) {
	}
	if ((f32)tempV1 * (f32)tempV1) {
	}
	if (!(alienInstances[arg0].flags & ALIEN_FLAG_UNKD) && (alienInstances[arg0].unk3C != 0) && (alienInstances[arg0].hasClearShot != 0) && !(alienInstances[arg0].collisionFlags & 1)) {
		if (func_80084FE8_93F98(arg0, 0xBB8) != 0) {
			func_800871CC_9617C(arg0, 0, 0x1E);
		} else {
			new_var2 = func_800870D8_96088(0xC8, 0x10);
			func_80086D70_95D20(arg0, 0, new_var2);
		}
		if (spBA == -1) {
			alienInstances[arg0].unk1E = 0;
			func_80087188_96138(arg0, 1, 0x3F);
		}
		if (alienInstances[arg0].unk26 < 0x20) {
			func_80137468_146418(arg0, 0xC9);
			alienInstances[arg0].unk26 += 2;
		}
	}

	if (alienInstances[arg0].unk1E != 0) {
		alienInstances[arg0].unk1E--;
	}

	if (alienInstances[arg0].unk3C != 0) {
		alienInstances[arg0].unk3C--;
	}

	if ((spBA != -1) && (alienInstances[arg0].flags & ALIEN_FLAG_PLAYER))
	{
		if (alienInstances[arg0].flags & 0x6000)
		{
			if (alienInstances[arg0].flags & 0x4000)
			{
				joints[1] = spBA;
				joints[0] = spBE;
				spAF = func_80081F18_90EC8(arg0, 2, 3, joints, &D_802E06D0_1F93E0);
			}
			else
			{
				joints[0] = spBC;
				joints[1] = spB8;
				spAF = func_80081F18_90EC8(arg0, 2, 3, joints, &D_802E06D8_1F93E8);
			}
			if ((spAF == 2) || (alienInstances[arg0].animCounter == 2))
			{
				sp9C = (s32)((((f32)sins((u16)D_8014DD50[joints[1]].unk6Unsigned)) / 32768.0) * 120.0);
				sp94 = (s32)(188.0 + ((((f32)coss((u16)D_8014DD50[joints[1]].unk6Unsigned)) / 32768.0) * 120.0));
				sp92 = D_8014DD50[joints[0]].unk6;
				sp72 = coss((u16)sp92);
				if (((!ALIEN_FLAG_UNKD) && (!ALIEN_FLAG_UNKD)) && (!ALIEN_FLAG_UNKD))
				{
				}
				sp54->gun2X = (s16) ((s32) ((D_8014DD50[joints[0]].unk0 + (sp9C * (((f32) sp72) / 32768.0))) + ((((f32) sins((u16) sp92)) / 32768.0) * sp94)));
				sp72 = sins((u16)sp92);
				sp54->gun2Z = (s16)((s32)((D_8014DD50[joints[0]].unk4 + ((-sp9C) * (((f32)sp72) / 32768.0))) + ((((f32)(tempV1 = coss((u16)sp92), root = &D_8014DD50[joints[0]], tempV1)) / 32768.0) * sp94)));
				sp54->gun2Y = root->unk2;
				sp92 += D_8014DD50[joints[1]].unk6Unsigned;
				if (alienInstances[arg0].flags & ALIEN_FLAG_UNKF)
				{
					sp92 = (alienInstances[arg0].facing - sp92) - 0x4000;
				}
				else
				{
					sp92 = (alienInstances[arg0].facing - sp92) + 0x4000;
				}

				if (func_800879A4_96954(arg0, 0x87, 1) != 0)
				{
					func_80102DDC_111D8C(currentPlayerVehicle, sp92, 0, 30.0f);
					if (currentPlayerVehicle->typeIndex != VEHICLE_ADAM)
					{
						func_80137468_146418(arg0, 0x258);
						sp7C = (f32)(((f32)sins((u16)(alienInstances[arg0].facing + 0x4000))) / 32768.0);
						new_var = coss((u16) (alienInstances[arg0].facing + 0x4000));
						CreateDirectionalSparksEffect(currentPlayerVehicle->positionX, currentPlayerVehicle->positionY, currentPlayerVehicle->positionZ, (s8) ((s32) (sp7C * 127.0f)), -0x50, (s8) ((s32) (((f32) (-(((f32) new_var) / 32768.0))) * 127.0f)), 0x5A, 0xFF, 0x28, 0x14, 0xFF, 0xFF, 0xC8);
					}
					else
					{
						func_80137468_146418(arg0, 0x134);
					}
					func_80122524_1314D4(currentPlayerVehicle, 0xC8, alienInstances[arg0].positionX, alienInstances[arg0].positionZ);
				}
			}
			if (spAF == 3)
			{
				alienInstances[arg0].flags &= ~(ALIEN_FLAG_UNKE | ALIEN_FLAG_UNKF);
			}
		}
		else
			if ((((alienInstances[arg0].positionZ - currentPlayerVehicle->positionZ) * (alienInstances[arg0].positionZ - currentPlayerVehicle->positionZ)) + ((alienInstances[arg0].positionX - currentPlayerVehicle->positionX) * (alienInstances[arg0].positionX - currentPlayerVehicle->positionX))) < 0x1D4C0)
			{
				if (alienInstances[arg0].desiredDirection < alienInstances[arg0].direction)
				{
					alienInstances[arg0].flags |= ALIEN_FLAG_UNKF;
				}
				else
				{
					alienInstances[arg0].flags |= ALIEN_FLAG_UNKE;
				}
				alienInstances[arg0].animCounter = 0;
		}
	}
}

// "Warrior1" (Roach Gunner) on-death function
void func_802D9CB8_1F29C8(u8 alienIdx) {
	s16 sp9E;
	s16 sp9C;
	s16 sp9A;
	s16 sp98;
	s16 sp96;
	s32 tmp32;
	f32 fltVal;
	AlienInstance *alien;
	Unk8014DD50 *ptr1;
	Unk8014DD50 *ptr2;
	Unk8014DD50 *ptr3;
	Unk8014DD50 *ptr4;
	s32 pad;
	s32 posX;
	s32 posZ;

	func_80089EB4_98E64(alienIdx, 0x46, 3, 6, 5);
	alien = &alienInstances[alienIdx];

	sp9E = D_8014DD50[alien->rootJointIndex].unkC;
	ptr1 = &D_8014DD50[sp9E];
	sp9C = ptr1->unkD;
	ptr2 = &D_8014DD50[sp9C];
	sp9A = ptr2->unkD;
	ptr3 = &D_8014DD50[sp9A];
	sp98 = ptr3->unkD;
	ptr4 = &D_8014DD50[sp98];
	sp96 = ptr4->unkD;

	func_800893C8_98378(alienIdx, sp9E, 0xBB8, 0x3E8, 0, -0xFA0, 0x7D0, 0xA, 0xE);
	func_800893C8_98378(alienIdx, sp9C, 0xBB8, 0x1388, 0x7D0, -0xFA0, 0xFA0, 6, 0xC);
	func_800893C8_98378(alienIdx, sp9A, 0xBB8, 0x1388, -0x7D0, -0xFA0, 0xFA0, 6, 0xC);
	func_800893C8_98378(alienIdx, sp98, 0, 0xBB8, 0x2710, -0x7D0, 0x7D0, 4, 8);
	func_800893C8_98378(alienIdx, sp96, 0, 0xBB8, -0x2904, -0x7D0, 0x7D0, 4, 8);

	if ((alien->unk2C % 25 == 0) && (alien->unk2C >= 0x19)) {
		posX = (s16)alien->positionX;
		posZ = (s16)alien->positionZ;
		tmp32 = GetTerrainHeightFixed(posX, posZ) >> 8,
		CreateColoredExplosionEffect(posX, (s16)tmp32, posZ, (u16)(alienTypes[alien->typeIndex].collisionRadius * 0.75), 2);
	}

	if (alien->unk2C == 1) {
		u32 angle1;
		u32 angle2;
		s32 pad2;
		s32 sinVal;
		s32 cosVal;

		func_80088E40_97DF0(alienIdx, sp9E, D_8014DD50[sp9E].unk0, D_8014DD50[sp9E].unk2, D_8014DD50[sp9E].unk4, 0, 4, 0);

		angle1 = (alien->facing + 0x2000);
		sinVal = sins(angle1);
		fltVal = (f32)(((f64)(f32)sinVal / 32768.0) * 15.0);
		cosVal = coss(angle1);
		func_80088E40_97DF0(alienIdx, sp9C, D_8014DD50[sp9C].unk0, D_8014DD50[sp9C].unk2, D_8014DD50[sp9C].unk4, (s32)fltVal, 0, (s32)(f32)(((f64)(f32)cosVal / 32768.0) * -15.0));

		angle2 = (alien->facing + 0x6000);
		sinVal = sins(angle2);
		fltVal = (f32)(((f64)(f32)sinVal / 32768.0) * 15.0);
		cosVal = coss(angle2);
		func_80088E40_97DF0(alienIdx, sp9A, D_8014DD50[sp9A].unk0, D_8014DD50[sp9A].unk2, D_8014DD50[sp9A].unk4, (s32)fltVal, 0, (s32)(f32)(((f64)(f32)cosVal / 32768.0) * -15.0));
	}
}

// helper called thru Mantosaur behavior
void func_802DA18C_1F2E9C(u8 arg0, s16 arg1, s16 arg2) {
	alienInstances[arg0].flags = alienInstances[arg0].flags | ALIEN_FLAG_UNKD;
	if ((func_800038E0_44E0() & 1) && (arg2 != -1)) {
		alienInstances[arg0].unk26 = (u8)arg2;
	} else {
		alienInstances[arg0].unk26 = (u8)arg1;
	}
	alienInstances[arg0].animCounter = 0;
}

// animation helper called thru Mantosaur
void func_802DA210_1F2F20(u8 arg0, s16 arg1, s16 arg2)
{
	u8 currentNode;
	u8 typeIndex;
	s16 state;
	s32 turnSpeed;
	s32 pad0;
	s32 pad1;
	AlienInstance *alienInst;

	alienInst = &alienInstances[arg0];
	currentNode = alienInst->unk26;
	typeIndex = alienInst->typeIndex;
	if (alienInst->flags & ALIEN_FLAG_UNKD)
	{
		if (arg1 == alienInst->unk26)
		{
			alienInst->desiredDirection = (s16)(alienInst->desiredDirection + 0x1000);
		}
		else
		{
			alienInst->desiredDirection = (s16)(alienInst->desiredDirection - 0x1000);
		}
		func_80081E5C_90E0C(currentNode);
		if (D_8014DD50[currentNode].unkE == 0)
		{
			s32 hit;
			state = alienInst->animCounter;
			if (state == 3)
			{
				alienInst->flags = (s32)(alienInst->flags & (~ALIEN_FLAG_UNKD));
				return;
			}
			func_80081C84_90C34(currentNode, &D_802E06E0_1F93F0[state]);
			alienInst->animCounter++;
			state = alienInst->animCounter;
			if (state == 3)
			{
				s32 sp5C;
				s32 sp58;
				s32 sp54;
				AlienType *type;

				func_80137468_146418(arg0, 0x64);
				if (arg1 == alienInst->unk26)
				{
					hit = func_800879A4_96954(arg0, 0, 1);
				}
				if (arg2 == alienInst->unk26)
				{
					type = &alienTypes[typeIndex];
					type->gun2X = (-type->gun2X);
					hit = func_800879A4_96954(arg0, 0x96, 1);
					type->gun2X = (-type->gun2X);
				}
				type = &alienTypes[typeIndex];
				if (hit != 0)
				{
					func_80122524_1314D4(currentPlayerVehicle, 0x190, alienInst->positionX, alienInst->positionZ);
				}
				if (arg2 == alienInst->unk26)
				{
					turnSpeed = -type->gun2X;
				}
				else
				{
					turnSpeed = type->gun2X;
				}
				func_80128428_1373D8(alienInst, turnSpeed, type->gun2Y, type->gun2Z, &sp5C, &sp58, &sp54);
				func_800DEE5C_EDE0C(sp5C, (sp58 + 5), sp54, 0x50, 0x14);
				CreateDirectionalSparksEffect(sp5C, sp58, sp54, 0, -1, 0, 0x64, 0xFF, 0x28, 0x14, 0xFF, 0xFF, 0x80);
				func_800DEA08_ED9B8(sp5C, sp58, sp54, 0x96, 8, 6, 0x28, 0xC8, 0xA6, 0x85, 0x2F);
				func_80135D44_144CF4(sp5C, sp58, sp54, 3.0f);
				state = alienInst->animCounter;
			}
			if (state == 4)
			{
				alienInst->flags = (alienInst->flags & (~ALIEN_FLAG_UNKD));
			}
		}
	}
}

// "Warrior2" (Mantosaur) behavior/updates specs.unk48
void func_802DA548_1F3258(u8 arg0)
{
	s16 sp4E;
	s16 sp4C;
	s16 sp4A;
	s16 pad48;
	s16 sp46;
	s16 sp44;
	AlienInstance *alien;
	s32 var_v1;
	s32 var_v0;
	s32 pad0;
	s32 pad1;
	s32 pad2;
	s32 pad3;
	s32 pad4;

	alien = &alienInstances[arg0];
	sp4E = D_8014DD50[alien->rootJointIndex].unkC;
	sp4A = D_8014DD50[sp4E].unkD;
	sp4C = D_8014DD50[sp4A].unkD;
	func_802DA210_1F2F20(arg0, sp4A, sp4C);
	if (currentPlayerVehicle->typeIndex == VEHICLE_ADAM)
	{
		func_800877E8_96798(arg0, 0x73, 0x78);
	}
	else
	{
		func_800877E8_96798(arg0, 0x2BC, 0x320);
	}
	if (!(alien->flags & ALIEN_FLAG_UNKD) && !(alien->collisionFlags & 1))
	{
		sp46 = alien->positionX - currentPlayerVehicle->positionX;
		sp44 = alien->positionZ - currentPlayerVehicle->positionZ;
		if (func_80086230_951E0(arg0, sp4E, 0x2000) == 0)
		{
			var_v1 = BH_ABS(sp46);
			var_v0 = BH_ABS(sp44);
			var_v1 = (var_v0 < var_v1) ? BH_ABS(sp46) : BH_ABS(sp44);

			if ((var_v1 >= 0x79) && (alien->hasClearShot != 0) && (func_80087188_96138(arg0, 0, 0x20) != 0))
			{
				alien->unk1E = 8;
			}
		}
		var_v1 = BH_ABS(sp46);
		var_v0 = BH_ABS(sp44);
		var_v1 = (var_v0 < var_v1) ? BH_ABS(sp46) : BH_ABS(sp44);

		if (var_v1 < 0x79)
		{
			var_v1 = BH_ABS(sp46);
			var_v0 = BH_ABS(sp44);
			var_v1 = (var_v0 < var_v1) ? BH_ABS(sp46) : BH_ABS(sp44);

			if (var_v1 >= 0x73)
			{
				func_802DA18C_1F2E9C(arg0, sp4A, sp4C);
			}
		}
		func_80090A6C_9FA1C(arg0, sp4C, 0xBB8);
		func_80090A6C_9FA1C(arg0, sp4A, 0xBB8);
	}
	if (alien->unk1E != 0)
	{
		alien->unk1E--;
	}
}

// helper called thru Mantosaur on-death func
void func_802DA844_1F3554(u8 arg0) {
	s32 sp6C;
	s32 sp68;
	s32 sp64;
	s32 sp60;
	s32 sp5C;
	s16 sp5A;
	s16 sp58;
	s16 sp56;
	s16 sp54;
	s16 sp52;
	s32 s0;
	s16 jointId;

	if (alienInstances[arg0].flags & (ALIEN_FLAG_ACTIVATION_PENDING | ALIEN_FLAG_IN_ACTIVE_LIST)) {
				sp5A = D_8014DD50[alienInstances[arg0].rootJointIndex].unkC;
				sp58 = D_8014DD50[sp5A].unkD;
				sp56 = D_8014DD50[sp58].unkD;
				sp54 = D_8014DD50[sp58].unkC;
				sp52 = D_8014DD50[sp56].unkC;
				s0 = func_8008916C_9811C(arg0, sp5A);
				func_80128428_1373D8(&alienInstances[arg0], D_8014DD50[sp5A].unk0, D_8014DD50[sp5A].unk2, D_8014DD50[sp5A].unk4, &sp6C, &sp68, &sp64);
				func_800C80F0_D70A0((-(u16) D_8014DD50[sp5A].unk6 - alienInstances[arg0].facing) + 0x4000, 0, 0,
						CreateExplosionChunk(sp6C, sp68, sp64, 0x40, -8, alienTypes[alienInstances[arg0].typeIndex].collisionRadius, s0, 1));
		func_800E093C_EF8EC(sp6C, sp68, sp64, 0);
		func_800E093C_EF8EC(sp6C, sp68, sp64, 0x1E);
				alienInstances[arg0].targetX = sp6C;
				alienInstances[arg0].targetY = sp68;
				alienInstances[arg0].targetZ = sp64;
				sp5C = alienInstances[arg0].facing;
				sp60 = (((f32) coss(sp5C) / 32768.0) * 6.0);
				sp5C = (((f32) sins(sp5C) / 32768.0) * 6.0);
				s0 = func_8008916C_9811C(arg0, sp58);
				func_80128428_1373D8(&alienInstances[arg0], D_8014DD50[sp58].unk0, D_8014DD50[sp58].unk2, D_8014DD50[sp58].unk4, &sp6C, &sp68, &sp64);
				jointId = CreateExplosionChunk(sp6C, sp68, sp64, 0x40, -8, alienTypes[alienInstances[arg0].typeIndex].collisionRadius, s0, 1);

		func_800C80F0_D70A0(0x4000 - alienInstances[arg0].facing, 0, 0, jointId);
				func_800C820C_D71BC(0, 0, 0, jointId);
				func_800C8184_D7134((s8)sp5C, 3, -sp60, jointId);
				if (sp54 != -1) {
			s0 = func_8008916C_9811C(arg0, sp54);
						func_80128428_1373D8(&alienInstances[arg0], D_8014DD50[sp58].unk0 + D_8014DD50[sp54].unk0, D_8014DD50[sp58].unk2 + D_8014DD50[sp54].unk2, D_8014DD50[sp58].unk4 + D_8014DD50[sp54].unk4, &sp6C, &sp68, &sp64);
						jointId = CreateExplosionChunk(sp6C, sp68, sp64, 0x40, -8, alienTypes[alienInstances[arg0].typeIndex].collisionRadius, s0, 1);

			func_800C80F0_D70A0(0x4000 - alienInstances[arg0].facing, 0, 0, jointId);
			func_800C820C_D71BC(0, 0, 0, jointId);
			
						func_800C8184_D7134((s8)sp5C, 3, (s8)(-sp60), jointId);
		}
		s0 = func_8008916C_9811C(arg0, sp56);
				func_80128428_1373D8(&alienInstances[arg0], D_8014DD50[sp56].unk0, D_8014DD50[sp56].unk2, D_8014DD50[sp56].unk4, &sp6C, &sp68, &sp64);
				jointId = CreateExplosionChunk(sp6C, sp68, sp64, 0x40, -8, alienTypes[alienInstances[arg0].typeIndex].collisionRadius, s0, 1);

		func_800C80F0_D70A0(0x4000 - alienInstances[arg0].facing, 0, 0, jointId);
		func_800C820C_D71BC(0, 0, 0, jointId);

				func_800C8184_D7134((s8)(-sp5C), 3, (s8)sp60, jointId);
				if (sp52 != -1) {
			s0 = func_8008916C_9811C(arg0, sp52);
						func_80128428_1373D8(&alienInstances[arg0], D_8014DD50[sp56].unk0 + D_8014DD50[sp52].unk0, D_8014DD50[sp56].unk2 + D_8014DD50[sp52].unk2, D_8014DD50[sp56].unk4 + D_8014DD50[sp52].unk4, &sp6C, &sp68, &sp64);
						jointId = CreateExplosionChunk(sp6C, sp68, sp64, 0x40, -8, alienTypes[alienInstances[arg0].typeIndex].collisionRadius, s0, 1);
			func_800C80F0_D70A0(0x4000 - alienInstances[arg0].facing, 0, 0, jointId);
						func_800C820C_D71BC(0, 0, 0, jointId);
						func_800C8184_D7134((s8)(-sp5C), 3, (s8)sp60, jointId);
		}
		func_80088E10_97DC0(sp5A);
		func_80088E10_97DC0(sp58);
		func_80088E10_97DC0(sp56);
	}
}

// Warrior2/Mantosaur on-death function
void func_802DAF5C_1F3C6C(u8 arg0) {
	if (!(alienInstances[arg0].flags & ALIEN_FLAG_DEAD)) {
		func_80137468_146418(arg0, 0xF);
		func_802DA844_1F3554(arg0);
	}
	func_80089EB4_98E64(arg0, 0x3C, 0, 6, 3);
}

// helper called thru SwampFlea behavior
void func_802DAFD0_1F3CE0(u8 arg0, s16 arg1) {
	s32 pad;
	s16 sp48[2];
	s8 sp47;
	s8 tmp;
	s32 pad2[1];
	AlienInstance *temp_s0;
	AlienType *temp_v0_3;
	u8 typeIndex;

	sp48[0] = arg1;
	tmp = D_8014DD5C[arg1].unk0;
	sp48[1] = tmp;
	sp47 = func_80082084_91034(arg0, 2, 0xA, sp48, &D_802E0870_1F9580);

	if (sp47 == 2 || sp47 == 5 || sp47 == 8) {
		func_80137468_146418(arg0, 0xCC);
	}

	temp_s0 = &alienInstances[arg0];

	if (temp_s0->secondaryAnimCounter == 2 || temp_s0->secondaryAnimCounter == 5 || temp_s0->secondaryAnimCounter == 8) {
		typeIndex = temp_s0->typeIndex;
		temp_v0_3 = &alienTypes[typeIndex];
		temp_v0_3->gun1X = 0;
		temp_v0_3->gun1Y = -0x14;
		temp_v0_3->gun1Z = 0x3C;

		if (func_800879A4_96954(arg0, 0x1E, 0) != 0) {
			func_80122524_1314D4(currentPlayerVehicle, 0x28, temp_s0->positionX, temp_s0->positionZ);
		}
	}

	if (sp47 == 0xA) {
		temp_s0->flags &= ~(ALIEN_FLAG_UNKG | ALIEN_FLAG_UNKF);
		temp_s0->collisionFlags |= 1;
		temp_s0->collisionCounter = (func_800038E0_44E0() >> 0xB) + 0x20;
		temp_s0->secondaryAnimCounter = 0xFF;
	}
}

// SwampFlea (enemytypes 0xC and 0x23) behavior/updates specs.unk48
void func_802DB14C_1F3E5C(u8 arg0) {
	s16 firstJoint;
	s16 secondJoint;
	AlienInstance *alien;
	Unk8014DD50 *joint;
	s32 range;
	s32 collision;
	s32 dx;
	s32 dz;
	s32 distance;
	s32 negativeX;
	s32 negativeZ;

	u8 animation;
	s32 animationState;

	alien = &alienInstances[arg0];
	firstJoint = D_8014DD50[alien->rootJointIndex].unkC;
	joint = &D_8014DD50[firstJoint];
	secondJoint = joint->unkD;
	func_80086230_951E0(arg0, secondJoint, 0x2000);
	collision = func_802D8578_1F1288(arg0, 0x14, 0x180);
	if (alien->flags & ALIEN_FLAG_FALL) {
		range = vehicleTypes[currentPlayerVehicle->typeIndex].collisionRadius + 35;
		if (collision && !(alien->collisionFlags & 1)) {
			alien->speed = alienTypes[alien->typeIndex].defaultSpeed;
		}
		if ((alien->flags & ALIEN_FLAG_UNKG) && alien->secondaryAnimCounter == 10) {
			func_8008751C_964CC(arg0, 1000, 1000);
		} else {
			func_8008751C_964CC(arg0, range, range + 20);
		}
		if (alien->flags & ALIEN_FLAG_UNKD) {
			animation = alien->animCounter;
			animationState = animation;
			if (animationState < 3) {
				if (joint->unkE == 0) {
					if (animationState < 2) {
						func_80081C84_90C34((u8)firstJoint, &D_802E0710_1F9420[animation]);
					}
					alien->animCounter++;
				}
				func_80081E5C_90E0C(firstJoint);
			}
		}
	} else {
		joint->unkA = 0;
	}
	dx = alien->positionX - currentPlayerVehicle->positionX;
	dz = alien->positionZ - currentPlayerVehicle->positionZ;
	negativeX = -dx;
	negativeZ = -dz;
	distance = MAX(MAX(dx, negativeX), MAX(dz, negativeZ));
	if (distance < 100 && !(alien->flags & (ALIEN_FLAG_UNKG | ALIEN_FLAG_UNKF))) {
		if (func_80084FE8_93F98(arg0, 0x800)) {
			alien->secondaryAnimCounter = 0;
			alien->flags |= ALIEN_FLAG_UNKG;
		}
	}
	if (alien->flags & ALIEN_FLAG_UNKG) {
		func_802DAFD0_1F3CE0(arg0, D_8014DD50[secondJoint].unkD);
	}
}

// LavaTick enemytype 0x9 behavior/updates specs.unk4C
void func_802DB428_1F4138(u8 arg0) {
	func_80137468_146418(arg0, 0x25);
	alienInstances[arg0].speed = 0;
}

// LavaTick enemytype 0x9 behavior/updates specs.unk48
void func_802DB468_1F4178(u8 arg0) {
	s32 sp6C;
	AlienInstance *alien;
	SignedWord sp64;
	SignedWord sp60;
	SignedWord sp5C;
	s16 sp5A;
	s16 pad58;
	s16 sp56;

	func_80137468_146418(arg0, 0x25);
	alien = &alienInstances[arg0];
	if (alien->flags & ALIEN_FLAG_HIT_FLASH) {
		CreateSpurtEffect(alien->positionX, alien->positionY, alien->positionZ, 0, 1, 0, 0x50, 4, 0xA, 0xFF, 0xC8, 0x32, 0, 0xFF);
	}
	if (alien->flags & ALIEN_FLAG_FALL) {
		if (alien->velocityY < 0) {
			alien->flags &= ~ALIEN_FLAG_FALL;
		}
	} else {
		sp6C = func_80084E54_93E04(alien, currentPlayerVehicle);
		if (sp6C < 0x258) {
			func_8008E978_9D928(arg0, 0xC8);
		} else {
			func_8008E978_9D928(arg0, 0x190);
		}
		if (alien->flags & ALIEN_FLAG_UNKE) {
			if (alien->unk2C != 0) {
				alien->unk2C--;
			}
			if ((alien->unk2C >= 9) && (alien->unk2C & 1)) {
				alien->modelYOffset++;
			}
			if (alien->unk2C == 2) {
				func_80128504_1374B4(alien, 0, &sp64.word, &sp60.word, &sp5C.word);
				sp5A = alien->facing;
				if (func_800868A4_95854(arg0, 0, 0, 0x1194) != 0) {
					sp56 = coss(sp5A);
					CreateSpurtEffect(sp64.halves.low, sp60.halves.low, sp5C.halves.low, (s8)(s32)((f64)(f32)sp56 / 32768.0 * 100.0), -0x2E, (s32)((f64)(f32)sins(sp5A) / 32768.0 * 100.0), 0x96, 7, 0x1E, 0x14, 0xC8, 0x32, 0, 0xFF);
					alien->unk1E = 0x28;
					func_80137468_146418(arg0, 0xCD);
				}
			}
			if (alien->unk2C < 3) {
				alien->modelYOffset /= 2;
			}
			if (alien->unk2C == 0) {
				alien->modelYOffset = 0;
				alien->flags &= ~ALIEN_FLAG_UNKE;
			}
		} else {
			GetTerrainHeightFixed(alien->positionX, alien->positionZ);
			if ((sp6C < 0x190) && (alien->unk1E == 0)) {
				alien->flags |= ALIEN_FLAG_UNKE;
				alien->unk2C = 0x20;
			}
		}
	}
	func_8008EF1C_9DECC(arg0);
	func_8008751C_964CC(arg0, 0xFA, 0xF0);
	if (alien->unk1E != 0) {
		alien->unk1E--;
	}
}

// LavaTick enemytype 0x9 on-death function
void func_802DB7A4_1F44B4(u8 arg0) {
	s16 storedType[2];
	u8 typeIndex;
	AlienInstance *alien;

	alien = &alienInstances[arg0];
	typeIndex = alien->typeIndex;
	storedType[1] = typeIndex;
	if (!(alien->flags & (ALIEN_FLAG_ACTIVATION_PENDING | ALIEN_FLAG_IN_ACTIVE_LIST))) {
		return;
	}
	if (!(alien->flags & ALIEN_FLAG_DEAD)) {
		if (alien->flags & (ALIEN_FLAG_ACTIVATION_PENDING | ALIEN_FLAG_IN_ACTIVE_LIST)) {
			CreateColoredExplosionEffect(alienInstances[arg0].positionX, alienInstances[arg0].positionY, alienInstances[arg0].positionZ, (u16)(u32)((f64)alienTypes[typeIndex].collisionRadius * 0.75), 0);
		}
		alien->unk2C = 0x7FFF;
		alien->flags |= ALIEN_FLAG_FALL;
		return;
	}
	if (alien->flags & ALIEN_FLAG_FALL) {
		alien->velocityY += 0x40;
	}
	if (((alien->flags & ALIEN_FLAG_FALL) == 0) || ((alien->collisionFlags & 1) != 0)) {
		if (alien->unk2C >= 0x4C) {
			if (waterLevel >= alien->positionY) {
				CreateColoredExplosionEffect(alienInstances[arg0].positionX, alienInstances[arg0].positionY, alienInstances[arg0].positionZ, (u16)(alienTypes[arg0].collisionRadius * 3), 0);
				func_800DEF2C_EDEDC(alienInstances[arg0].positionX, alienInstances[arg0].positionY, alienInstances[arg0].positionZ, 0xFF, 2);
				alien->unk2C = 0;
			} else {
				func_800DEA08_ED9B8(alienInstances[arg0].positionX, alienInstances[arg0].positionY, alienInstances[arg0].positionZ, 0xC8, 8, 6, 0x1E, 0xC8, 0xC8, 0x32, 0);
				func_80135D44_144CF4(alienInstances[arg0].positionX, alienInstances[arg0].positionY, alienInstances[arg0].positionZ, 2.0f);
				func_800DEE5C_EDE0C(alien->positionX, (s16)(alien->positionY + 5), alien->positionZ, 0x78, 0x14);
				if (!(alien->flags & ALIEN_FLAG_FALL)) {
					alien->unk2C = 0x4B;
				} else {
					alien->unk2C = 1;
				}
			}
		}
	}
	if ((alien->unk2C < 0x4C) && (alien->unk2C != 0) && ((alien->unk2C % 25) == 0)) {
		if (waterLevel < alien->positionY) {
			CreateSpurtEffect(alienInstances[arg0].positionX, alienInstances[arg0].positionY, alienInstances[arg0].positionZ, 0, 1, 0, 0x3C, 8, 0xC, 0xFF, 0xC8, 0x32, 0, 0xFF);
		}
	}
	if (alien->unk2C == 1) {
		func_800DF038_EDFE8(alienInstances[arg0].positionX, alienInstances[arg0].positionY, alienInstances[arg0].positionZ, (u16)(alienTypes[storedType[1]].collisionRadius * 2), 0, &D_802E0878_1F9588);
	}
}

// helper called thru Bomber behavior
void func_802DBB58_1F4868(u8 arg0) {
	s32 sp18;
	AlienInstance *alien;
	sp18 = 0;
	alien = &alienInstances[arg0];
	if (alien->flags & (ALIEN_FLAG_ACTIVATION_PENDING | ALIEN_FLAG_IN_ACTIVE_LIST)) {
		if ((func_80085448_943F8(arg0) != 0) && (func_80129354_138304((s32) alien, sp18, sp18, sp18, sp18) != 0)) {
			func_80137468_146418(arg0, 0x65);
			alien->unk1E = 0x1E;
		}
	}
}

// helper called thru Bomber behavior
void func_802DBBE4_1F48F4(u8 arg0) {
	AlienInstance *alien;
	DroneHunterStopTargetingBuilding(arg0);
	alien = &alienInstances[arg0];
	if (!(alien->flags & ALIEN_FLAG_UNKF)) {
		func_8009170C_A06BC(arg0);
	}
	if ((alien->flags & ALIEN_FLAG_TARGET_PT) && (func_800B325C_C220C((s8)((s16)alien->positionX >> 8), (s8)((s16)alien->positionZ >> 8), 0x800) != 0) && (func_80129354_138304((s32)alien, 0, 0, 0, 0) != 0)) {
		func_80137468_146418(arg0, 0x65);
		alien->unk1E = 0x1E;
	}
}

// Bomber (green glider enemy) behavior specs.unk4C
void func_802DBCB0_1F49C0(u8 arg0) {
	u8 new_var;
	s16 temp_v0;

	if (!(alienInstances[arg0].flags & ALIEN_FLAG_UNKF) && ((func_8008E478_9D428(arg0) != 0) || (func_8008E30C_9D2BC(arg0, 0x80000000) != 0))) {
		func_802DBB58_1F4868(arg0);
	} else {
		func_802DBBE4_1F48F4(arg0);
		if ((arg0 & 0x3C) == (D_80052A8C & 0x3C)) {
			if (alienInstances[arg0].flags & 0x100) {
				new_var = alienInstances[arg0].targetIndex;
				if (((((u32) buildingInstances[new_var].packedFlags >> 0xC) & 1) == 0) || (((u32) buildingInstances[new_var].packedFlags >> 0xC) & 4)) {
					alienInstances[arg0].flags &= ~ALIEN_FLAG_TARGET_PT;
				}
			}
		}
	}
	func_8008076C_8F71C(arg0);
	temp_v0 = alienInstances[arg0].unk1E;
	if (temp_v0 > 0) {
		alienInstances[arg0].unk1E = temp_v0 - 4;
	} else {
		alienInstances[arg0].unk1E = 0;
	}
}

// "Bomber" enemy type 0x6 behavior/updates specs.unk48
void func_802DBDDC_1F4AEC(u8 arg0)
{
	u8 new_var;
	if ((!(alienInstances[arg0].flags & ALIEN_FLAG_UNKF)) &&
		((func_8008E478_9D428(arg0) != 0) || (func_8008E30C_9D2BC(arg0, 0x80000000) != 0)))
	{
		func_80085900_948B0(arg0, 0x3E8);
		func_802DBB58_1F4868(arg0);
	}
	else
	{
		func_802DBBE4_1F48F4(arg0);
		if ((alienInstances[arg0].flags & ALIEN_FLAG_TARGET_PT) && ((arg0 & 0x3F) == (D_80052A8C & 0x3F)))
		{
			new_var = alienInstances[arg0].targetIndex;
			if ((((buildingInstances[new_var].packedFlags >> 0xC) & 1) == 0) ||
				((buildingInstances[new_var].packedFlags >> 0xC) & 0x10))
			{
				alienInstances[arg0].flags &= ~ALIEN_FLAG_TARGET_PT;
			}
		}
	}
	if (alienInstances[arg0].unk1E != 0)
	{
		alienInstances[arg0].unk1E--;
	}
	func_8008076C_8F71C(arg0);
	func_800A53C0_B4370(arg0, 0x100, 0x1000);
	func_8008EDFC_9DDAC(arg0);
	func_8008EF1C_9DECC(arg0);
	func_80137468_146418(arg0, 7);
}

// Bomber enemy type 0x6 on-death function
void func_802DBF34_1F4C44(u8 arg0) {
	if (alienInstances[arg0].flags & 0x600) {
		if (!(alienInstances[arg0].flags & 0x100000)) {
			alienInstances[arg0].unk2C = 0x7FFF;
			alienInstances[arg0].velocityY = 0;
			alienInstances[arg0].flags |= 0x40000000;
			alienInstances[arg0].targetIndex = 0;
			alienInstances[arg0].targetX = arg0 & 1;
			if (alienInstances[arg0].flags & 0x600) {
				CreateColoredExplosionEffect(alienInstances[arg0].positionX, alienInstances[arg0].positionY, alienInstances[arg0].positionZ, (u16)(((f64)alienTypes[alienInstances[arg0].typeIndex].collisionRadius) * 0.75), 0);
				return;
			}
		} else {
			if (alienInstances[arg0].flags & 0x40000000) {
				if (waterLevel < alienInstances[arg0].positionY) {
					if (alienInstances[arg0].targetX != 0 && alienInstances[arg0].targetIndex >= (-9)) {
						alienInstances[arg0].targetIndex = alienInstances[arg0].targetIndex - 1;
					} else if (alienInstances[arg0].targetX == 0) {
						if (alienInstances[arg0].targetIndex < 0xA) {
							alienInstances[arg0].targetIndex = alienInstances[arg0].targetIndex + 1;
						}
					}
					alienInstances[arg0].direction += alienInstances[arg0].targetIndex * 0xC8;
					alienInstances[arg0].facing += alienInstances[arg0].targetIndex * 0xC8;
					alienInstances[arg0].velocityY = alienInstances[arg0].velocityY + 0x60;
					alienInstances[arg0].speed = alienInstances[arg0].speed + 0x10;
				}
				alienInstances[arg0].roll = (s16)(alienInstances[arg0].targetIndex << 8);
				alienInstances[arg0].pitch = (s16)((-alienInstances[arg0].velocityY) * 4);
				if (!(alienInstances[arg0].unk2C & 3)) {
					func_800DEA08_ED9B8(alienInstances[arg0].positionX, alienInstances[arg0].positionY, alienInstances[arg0].positionZ, 0xFA, 2, 2, 0x1E, 0xC8, 0x82, 0x82, 0x82);
				}
				if ((waterLevel < alienInstances[arg0].previousY) && (alienInstances[arg0].positionY < waterLevel)) {
					alienInstances[arg0].targetIndex = 0;
					alienInstances[arg0].speed = (s16)(alienInstances[arg0].speed >> 1);
					alienInstances[arg0].velocityY = (s16)(alienInstances[arg0].velocityY >> 1);
				}
			}
			func_8008AAFC_99AAC(arg0, alienTypes[alienInstances[arg0].typeIndex].collisionRadius, 3);
		}
	}
}

// Brain Blob behavior/updates specs.unk48
void func_802DC230_1F4F40(u8 arg0) {
	AlienInstance *alien;
	s32 temp;
	s32 pad;
	s32 pad2;
	s16 sp56;

	alien = &alienInstances[arg0];
	if (!(alien->flags & ALIEN_FLAG_UNKE)) {
		if (func_8011E6FC_12D6AC(alien->positionX, alien->positionZ, &sp56) != -1) {
			alien->flags |= ALIEN_FLAG_UNKD;
			alien->positionY = sp56 - 0x1E;
		}
	}
	if (func_80084E54_93E04(currentPlayerVehicle, alien) < 0x5DC) {
		if (alien->positionY < currentPlayerVehicle->positionY || (alien->flags & ALIEN_FLAG_UNKD)) {
			func_800871CC_9617C(arg0, 0, 0);
		}
	}
	if (alien->unk1E != 0) {
		alien->unk1E--;
	}
	if (alien->unk2C != 0) {
		alien->unk2C--;
	} else {
		alien->unk2C = func_800038E0_44E0() % 8;
		temp = func_800038E0_44E0();
		CreateWaterDropletsEffect(0x3C, alienTypes[alien->typeIndex].collisionRadius, (u8)((temp % 6) + 6), alien->positionX, alien->positionY + 0x28, alien->positionZ);
		temp = func_800038E0_44E0();
		if (temp % 10 != 0) {
			func_801371B8_146168((s32)alien, 0x13F, alien->positionX, alien->positionY, alien->positionZ, -1.0f);
		}
	}
	if (alien->flags & ALIEN_FLAG_HIT_FLASH) {
		temp = func_800038E0_44E0();
		temp = temp % 4;
		CreateSpurtEffect(alien->positionX, (s16)(alien->positionY + 0x80), alien->positionZ, 0, 0x7F, 0, 0x5A, 0xC, 0xA, 0xFF, D_802E0884_1F9594[temp].r, D_802E0884_1F9594[temp].g, D_802E0884_1F9594[temp].b, 0x96);
	}
	func_80137468_146418(arg0, 0xCB);
}

// Brain Blob on-death function
void func_802DC4A8_1F51B8(u8 idx) {
	u16 size;
	s16 colorIndex;
	s16 x;
	s16 y;
	s16 z;

	if (!(alienInstances[idx].flags & ALIEN_FLAG_DEAD) && (alienInstances[idx].flags & (ALIEN_FLAG_ACTIVATION_PENDING | ALIEN_FLAG_IN_ACTIVE_LIST))) {
		alienInstances[idx].unk2C = 0x50;
		CreateLightningWithImpactBubbleEffect(alienInstances[idx].positionX, alienInstances[idx].positionY, alienInstances[idx].positionZ, 0x7D0, D_802E0884_1F9594[0].r, D_802E0884_1F9594[0].g, D_802E0884_1F9594[0].b);
		return;
	}
	if ((alienInstances[idx].unk2C % ((func_800038E0_44E0() % 10) + 4)) == 0) {

		colorIndex = func_800038E0_44E0() % 4;

		x = ((func_800038E0_44E0() % 90) + ((const AlienInstance *)&alienInstances[idx])->positionX) - 0x2D;

		y = (func_800038E0_44E0() % 160) + ((const AlienInstance *)&alienInstances[idx])->positionY;

		z = ((func_800038E0_44E0() % 90) + ((const AlienInstance *)&alienInstances[idx])->positionZ) - 0x2D;
		size = (func_800038E0_44E0() % 400) + 0x64;

		CreateLightningWithImpactBubbleEffect(x, y, z, size, D_802E0884_1F9594[colorIndex].r, D_802E0884_1F9594[colorIndex].g, D_802E0884_1F9594[colorIndex].b);

		CreateSpurtEffect(x, y, z, 0, 0x7F, 0, 0x64, 0xC, 0x8, 0xFF,
			D_802E0884_1F9594[colorIndex].r, D_802E0884_1F9594[colorIndex].g, D_802E0884_1F9594[colorIndex].b, 0x96);
	}

	if (alienInstances[idx].unk2C == 1) {
		func_801371B8_146168(&alienInstances[idx], 0xEB, alienInstances[idx].positionX, alienInstances[idx].positionY, alienInstances[idx].positionZ, -1);

		CreateLightningWithImpactBubbleEffect(alienInstances[idx].positionX, alienInstances[idx].positionY, alienInstances[idx].positionZ, 0x7D0, D_802E0884_1F9594[0].r, D_802E0884_1F9594[0].g, D_802E0884_1F9594[0].b);
	}
}

// helper called thru Locust behavior
void func_802DC738_1F5448(u8 arg0) {
	u8 animation;
	u8 child;
	u8 jointId;
	u8 typeIndex;
	AlienInstance *alien;
	s32 x;
	s32 y;
	s32 z;

	alien = &alienInstances[arg0];
	child = D_8014DD50[alien->rootJointIndex].unkC;
	jointId = D_8014DD50[child].unkD;
	animation = alien->animCounter;
	if (animation < 4) {
		s32 x1;
		s32 y1;
		s32 z1;
		s32 x2;
		s32 y2;
		s32 z2;
		s16 angle;
		s16 cosine;
		angle = D_8014DD50[jointId].unkA;
		x = D_8014DD50[jointId].unk0 + 23;
		cosine = coss(angle);
		y = (s32)((f64)D_8014DD50[jointId].unk2 + -166.0 * ((f64)(f32)cosine / 32768.0) - ((f64)(f32)sins(angle) / 32768.0) * 0);
		cosine = sins(angle);
		z = (s32)(((f64)D_8014DD50[jointId].unk4 + -166.0 * ((f64)(f32)cosine / 32768.0)) + ((f64)(f32)coss(angle) / 32768.0) * 0);
		func_80128428_1373D8(alien, x, y, z, &x1, &y1, &z1);
		func_80128428_1373D8(alien, -x, y, z, &x2, &y2, &z2);
		CreateLightningEffect(x1, y1, z1, x2, y2, z2, 1);
	}
	if (D_8014DD50[jointId].unkE == 0) {
		if (animation == 3) {
			typeIndex = alien->typeIndex;
			alienTypes[typeIndex].gun1X = 0;
			alien->unk1E = 0;
			alienTypes[typeIndex].gun1Y = y;
			alienTypes[typeIndex].gun1Z = z;
			func_80087188_96138(arg0, 0, 0x20);
		}
		if (animation < 5) {
			func_80081C84_90C34(jointId, &D_802E0890_1F95A0[animation]);
		} else {
			alien->flags &= ~(ALIEN_FLAG_UNKG | ALIEN_FLAG_UNKE);
		}
		alien->animCounter++;
	}
	func_80081E5C_90E0C(jointId);
}

// Locust behavior/updates specs.unk48
void func_802DCA54_1F5764(u8 arg0) {
	u8 needsLift;
	u8 child;
	AlienInstance *alien;
	s32 xDelta;
	s32 zDelta;
	s32 clearance;
	s16 groundY;
	s16 step;
	s16 maxHeight;
	s16 sampleHeight;
	s16 sampleX;
	s16 sampleZ;
	f32 scale;
	f32 xStep;
	f32 zStep;

	alien = &alienInstances[arg0];
	clearance = 0x1C2;
	needsLift = 0;
	child = D_8014DD50[alien->rootJointIndex].unkC;
	xDelta = alien->positionX - alien->targetX;
	zDelta = alien->positionZ - alien->targetZ;
	if (((xDelta * xDelta) + (zDelta * zDelta)) < 0x57E40) {
		if (!(alien->flags & ALIEN_FLAG_UNK5)) {
			alien->flags |= ALIEN_FLAG_UNK5;
			alien->flags |= ALIEN_FLAG_UNKE;
			alien->unk26 = 0x96U;
			alien->unk1E = 0;
		}
	}
	if (alien->flags & ALIEN_FLAG_UNKE) {
		if (alien->flags & ALIEN_FLAG_UNKG) {
			func_802DC738_1F5448(arg0);
		} else if (func_800850DC_9408C(arg0, 0x1000) != 0) {
			alien->animCounter = 0;
			alien->flags = alien->flags | ALIEN_FLAG_UNKG;
		}
		clearance = 0x190;
	}
	xStep = (f32) (((f64) (f32) sins((u16) (alien->facing - 0x4000)) / 32768.0) * 256.0);
	zStep = (f32) (((f64) (f32) coss((u16) (alien->facing - 0x4000)) / 32768.0) * -256.0);
	for (step = 3; step >= 0; step--) {
		scale = (f32) step;
		sampleX = (s16) (s32) ((f32) alien->positionX - (xStep * scale));
		sampleZ = (s16) (s32) ((f32) alien->positionZ - (zStep * scale));
		func_8011E6FC_12D6AC(sampleX, sampleZ, &groundY);
		if (groundY < waterLevel) {
			groundY = (s16) waterLevel;
		}
		if (groundY < currentPlayerVehicle->positionY) {
			sampleHeight = currentPlayerVehicle->positionY;
		} else {
			sampleHeight = groundY;
		}
		if (alien->positionY < (alienTypes[alien->typeIndex].bodyHeight + sampleHeight)) {
			needsLift = 1;
			if (maxHeight < sampleHeight) {
				maxHeight = sampleHeight;
			}
		}
	}
	if (needsLift != 0) {
		func_800A5554_B4504(arg0, (maxHeight - groundY) + clearance, 0.05f, child);
	} else {
		func_800A5554_B4504(arg0, (sampleHeight - groundY) + clearance, 0.05f, child);
	}
	if (alien->unk26 != 0) {
		alien->unk26--;
	} else {
		alien->flags = alien->flags & ~ALIEN_FLAG_UNK5;
	}
	if (alien->unk1E != 0) {
		alien->unk1E--;
	}
}

// Locust behavior/updates specs.unk4C
void func_802DCDD4_1F5AE4(u8 arg0) {
	AlienInstance *alien;

	func_80137468_146418(arg0, 0x1C);
	func_800873A8_96358(arg0);
	alien = &alienInstances[arg0];
	alien->flags = (s32) (alien->flags & ~ALIEN_FLAG_UNK5);
	alien->facing = (s16) alien->direction;
}

// helper called thru Cruiser and Drone Cruiser death helper (the func below this one)
void func_802DCE34_1F5B44(u8 arg0) {
	s16 x;
	s16 z;
	s16 width;
	s16 depth;
	s16 height;
	s16 typeIndex;

	typeIndex = alienInstances[arg0].typeIndex;

	if (alienInstances[arg0].flags & (ALIEN_FLAG_ACTIVATION_PENDING | ALIEN_FLAG_IN_ACTIVE_LIST)) {
		s32 result;
		s16 offset;
		x = alienInstances[arg0].positionX;
		z = alienInstances[arg0].positionZ;
		result = GetTerrainHeightFixed(x, z);
		if ((alienTypes[typeIndex].bodyHeight + (result >> 8)) < alienInstances[arg0].positionY) {
			alienInstances[arg0].velocityY += 24.0;
			offset = (s16)(((f32)sins((D_80052A8C & 31) << 11) / 32768.0) * 512.0);
			alienInstances[arg0].roll += offset;
			offset = (s16)(((f32)coss(((D_80052A8C + 12) & 31) << 11) / 32768.0) * 512.0);
			alienInstances[arg0].pitch += offset;
		} else {
			result = GetTerrainHeightFixed(x, z);
			alienInstances[arg0].positionY = alienTypes[typeIndex].bodyHeight + (result >> 8);
		}

		if (!(D_80052A8C & 3)) {
			u16 randomZ;
			u16 randomY;
			u16 randomX;
			width = alienTypes[typeIndex].shadowWidth;
			depth = alienTypes[typeIndex].shadowDepth;
			height = alienTypes[typeIndex].collisionHeight;
			randomX = func_800038E0_44E0();
			randomY = func_800038E0_44E0();
			randomZ = func_800038E0_44E0();
			result = func_800038E0_44E0(),
			CreateColoredExplosionEffect(
				(randomX % width) + ((const AlienInstance *)&alienInstances[arg0])->positionX - (width >> 1),
				(randomY % (height >> 1)) + ((const AlienInstance *)&alienInstances[arg0])->positionY - (height >> 1),
				(randomZ % depth) + ((const AlienInstance *)&alienInstances[arg0])->positionZ - (depth >> 1),
				(result % 40) + 0x1E,
				0
			);
		}
	}
}

// death helper called thru Cruiser and Drone Cruiser on-death funcs
void func_802DD140_1F5E50(u8 arg0, u8 arg1) {
	if (alienInstances[arg0].flags & (ALIEN_FLAG_ACTIVATION_PENDING | ALIEN_FLAG_IN_ACTIVE_LIST)) {
		alienInstances[arg0].flags |= ALIEN_FLAG_FALL;

		if (!(alienInstances[arg0].flags & ALIEN_FLAG_DEAD)) {
			CreateColoredExplosionEffect(alienInstances[arg0].positionX, alienInstances[arg0].positionY, alienInstances[arg0].positionZ, alienTypes[alienInstances[arg0].typeIndex].collisionRadius, 4);
			alienInstances[arg0].unk2C = 0x50;
		}

		func_802DCE34_1F5B44(arg0);

		if (alienInstances[arg0].unk2C == 1) {
			CreateColoredExplosionEffect(alienInstances[arg0].positionX, alienInstances[arg0].positionY, alienInstances[arg0].positionZ, alienTypes[alienInstances[arg0].typeIndex].collisionRadius, 4);
		}
	}
}

// "Drone Cruiser" updates/behaviors specs.unk4C
void func_802DD244_1F5F54(u8 arg0) {
	alienInstances[arg0].flags |= ALIEN_FLAG_PLAYER;
	func_800873A8_96358(arg0);
}

// "Drone Cruiser" updates/behaviors specs.unk48
void func_802DD294_1F5FA4(u8 arg0) {
	AlienInstance *alien;
	AlienType *type;
	s32 var_a0;
	s32 var_v0;
	s32 temp_f10;
	s32 var_a2;
	s16 typeIndex;

	alien = &alienInstances[arg0];
	var_v0 = alien->speed;
	typeIndex = alien->typeIndex;
	var_a2 = var_v0 - alien->unk48;

	if (var_a2 > 0) {
		func_80137468_146418(arg0, 0xD0);
		var_v0 = alien->speed;
	}

	if ((var_v0 == 0) && (var_a2 == 0)) {
		func_80137468_146418(arg0, 0xD1);
	}

	type = &alienTypes[typeIndex];
	var_a0 = type->defaultSpeed;
	temp_f10 = (s32)(((f32)var_a2 / (f32)var_a0) * 5000.0f * 2);

	if ((temp_f10 == 0) || (alien->speed >= (var_a0 - (type->acceleration * 2)))) {
		var_a0 = alien->pitch - 0x80;
		if (alien->pitch > 0) {
			if (var_a0 < 0) {
				alien->pitch = 0;
			} else {
				alien->pitch = var_a0;
			}
		}
		var_a0 = alien->pitch + 0x80;
		if (alien->pitch < 0) {
			if (var_a0 > 0) {
				alien->pitch = 0;
			} else {
				alien->pitch = var_a0;
			}
		}
	} else {
		alien->pitch = alien->pitch - temp_f10;
	}

	alien->pitch = alien->pitch >= -0x1387 ? alien->pitch : -0x1388;

	alien->pitch = alien->pitch < 0x1388 ? alien->pitch : 0x1388;

	alien->unk48 = alien->speed;
	func_8008751C_964CC(arg0, 0x1F4, 0x320);

	if (func_80084FE8_93F98(arg0, 0x400) == 0) {
		alien->flags = alien->flags & ~ALIEN_FLAG_UNKD;
	}

	if (alien->flags & ALIEN_FLAG_UNKD) {
		alien->desiredDirection = alien->facing;
		if (alien->unk1E == 0) {
			alien->unk2C = alien->unk2C + 1;
			var_a0 = alien->unk2C;
			if ((var_a0 < 4) && !(alien->collisionFlags & 1)) {
				func_80087188_96138(arg0, 0, 0xF);
				var_a0 = alien->unk2C;
			}
			if (var_a0 >= 4) {
				func_80084904_938B4(arg0);
				alien->flags = alien->flags & ~ALIEN_FLAG_UNKD;
			}
		}
	} else {
		if ((func_80084FE8_93F98(arg0, 0x400) != 0) && !(alien->collisionFlags & 1) &&
			(waterLevel >= currentPlayerVehicle->positionY)) {
			alien->unk2C = 0;
			alien->flags = alien->flags | ALIEN_FLAG_UNKD;
		}
	}

	if (alien->unk1E != 0) {
		alien->unk1E--;
	}

	func_800E24B8_F1468(arg0);
	func_800A53C0_B4370(arg0, -0xFA, 0xBB8);
}

// "Drone Cruiser" on-death function
void func_802DD5A0_1F62B0(u8 arg0) {
	func_802DD140_1F5E50(arg0, 4);
}

// "Cruiser" enemytype 0xB behavior/updates specs.unk48
void func_802DD5CC_1F62DC(u8 arg0) {
	s16 rootNode;
	s16 firstNode;
	s16 selectedNode;
	s16 joints[2];
	s16 secondNode;
	s16 thirdNode;
	s32 flags;
	s16 typeIndex;
	s8 animationResult;
	s16 coords[3];
	s32 output[3];
	s32 value;
	AlienInstance *alien;

	alien = &alienInstances[arg0];

	rootNode = alien->rootJointIndex;
	firstNode = D_8014DD50[rootNode].unkC;

	value = D_8014DD50[firstNode].unkC;
	secondNode = D_8014DD50[value].unkD;

	thirdNode = D_8014DD50[secondNode].unkD;
	typeIndex = alien->typeIndex;

	func_8008751C_964CC(arg0, 0x2BC, 0x384);

	value = func_80086230_951E0(arg0, firstNode, 0xFFFF);

	flags = alien->flags;
	if (flags & ALIEN_FLAG_UNKE) {
		selectedNode = secondNode;
		if (flags & ALIEN_FLAG_Z) {
			selectedNode = thirdNode;
		}
		D_8014DD50[selectedNode].unk4 += 0x19;
		alien->flags = flags & ~ALIEN_FLAG_UNKE;
	}

	flags = alien->flags;
	if (flags & ALIEN_FLAG_UNKD) {
		joints[0] = secondNode;
		joints[1] = thirdNode;
		value = func_80081F18_90EC8(arg0, 2, 7, joints, &D_802E09C0_1F96D0);
		animationResult = value;
		if (value == 1) {
			func_80137468_146418(arg0, 0xCF);
		}
		if (animationResult == 7) {
			alien->flags &= ~ALIEN_FLAG_UNKD;
		}
	} else if (value == 0) {
		if (flags & ALIEN_FLAG_Z) {
			coords[0] = 0x4A;
		} else {
			coords[0] = -0x4A;
		}
		coords[1] = -0x13;
		coords[2] = 0xA5;

		func_800A931C_B82CC(firstNode, coords, output);
		coords[0] = output[0];
		coords[1] = output[1];
		coords[2] = output[2];
		func_800A931C_B82CC(rootNode, coords, output);

		alienTypes[typeIndex].gun1X = output[0];
		alienTypes[typeIndex].gun1Y = output[1];
		alienTypes[typeIndex].gun1Z = output[2];

		if (func_800871CC_9617C(arg0, 0, 0x32) != 0) {
			flags = alien->flags;
			selectedNode = secondNode;
			if (flags & ALIEN_FLAG_Z) {
				selectedNode = thirdNode;
			}
			D_8014DD50[selectedNode].unk4 -= 0xF;
			alien->flags = flags | ALIEN_FLAG_UNKE;
			alienInstances[arg0].positionY = waterLevel + 4;

			value = alien->unk26;
			if ((value % -4) == 0) {
				func_800DEF2C_EDEDC(alien->positionX, waterLevel, alien->positionZ, 0xB4, 1);
				value = alien->unk26;
			}

			alien->unk1E = 5;
			alien->unk26 = value + 1;

			if (alien->unk26 >= 0x11) {
				alien->animCounter = 0;
				alien->unk26 = 0;
				alien->flags |= ALIEN_FLAG_UNKD;
			}
			alien->flags ^= ALIEN_FLAG_Z;
		}
	}

	func_800E24B8_F1468(arg0);

	value = alien->unk1E;
	if (value != 0) {
		alien->unk1E = value - 1;
	}
}

// "Cruiser" enemytype 0xB on-death function
void func_802DD8E8_1F65F8(u8 arg0) {
	s32 flags;
	u8 firstChild;
	u8 secondChild;
	s16 sine;
	u8 thirdChild;
	AlienInstance *alien;

	alien = &alienInstances[arg0];
	flags = alien->flags;
	if (flags & 0x600) {
		if (!(flags & 0x100000)) {
			sine = sins(alien->facing);
			CreateColoredExplosionEffect((alien->positionX - (((f32)sine / 32768.0) * 70.0)), alien->positionY, ((((f32)coss(alien->facing) / 32768.0) * 70.0) + alien->positionZ), alienTypes[alien->typeIndex].collisionRadius, 2);
			firstChild = D_8014DD50[alien->rootJointIndex].unkC;
			secondChild = D_8014DD50[firstChild].unkC;
			thirdChild = D_8014DD50[secondChild].unkD;
			func_80088E10_97DC0(thirdChild);
		}
		func_802DD140_1F5E50(arg0, 4);
		alien->roll -= 0x12C;
	}
}

// helper called thru Cerberus main body behavior/updater
void func_802DDA64_1F6774(u8 arg0, u8 arg1, u8 arg2) {
	AlienInstance *parentAlien;
	s32 x;
	s32 y;
	s32 z;
	s8 firstNode;
	s16 secondNode;
	s16 thirdNode;
	s16 coords[3];
	s32 transformed[3];

	parentAlien = &alienInstances[alienInstances[arg0].parentIndex];
	firstNode = D_8014DD50[alienInstances[arg1].rootJointIndex].unkC;
	secondNode = D_8014DD50[firstNode].unkD;
	thirdNode = D_8014DD50[secondNode].unkD;

	if (!(alienInstances[arg2].flags & ALIEN_FLAG_UNKD) && (alienInstances[arg2].unk2C < 0x960)) {
		if (func_80084FE8_93F98(arg0, 0x400) != 0) {
			alienInstances[arg2].flags = alienInstances[arg2].flags | ALIEN_FLAG_UNKD;
		}
	} else {
		if (alienInstances[arg2].flags & ALIEN_FLAG_UNKD) {
			D_8014DD50[secondNode].unkA = ((D_80052A8C & 1) * 0x258) - 0x258;
			D_8014DD50[thirdNode].unkA = ((D_80052A8C & 1) * 0x258) - 0x258;
			D_8014DD50[secondNode].unk6Unsigned -= 0x78;
			D_8014DD50[thirdNode].unk6Unsigned += 0x78;
			coords[0] = 0x6E;
			coords[1] = -0xA;
			coords[2] = 0x1B8;
			func_800A931C_B82CC(secondNode, coords, transformed);
			func_80128428_1373D8(&alienInstances[arg0], transformed[0], transformed[1], transformed[2], &x, &y, &z);
			CreateLightningEffect(x, y, z, alienInstances[arg2].positionX, alienInstances[arg2].positionY, alienInstances[arg2].positionZ, 1);
			coords[0] = -0x50;
			coords[1] = -0x19;
			coords[2] = 0x1B8;
			func_800A931C_B82CC(thirdNode, coords, transformed);
			func_80128428_1373D8(&alienInstances[arg0], transformed[0], transformed[1], transformed[2], &x, &y, &z);
			CreateLightningEffect(x, y, z, alienInstances[arg2].positionX, alienInstances[arg2].positionY, alienInstances[arg2].positionZ, 1);
		} else {
			if (D_8014DD50[secondNode].unk6Unsigned != 0) {
				D_8014DD50[secondNode].unk6Unsigned += 0x3E8;
				if (D_8014DD50[secondNode].unk6Unsigned < 0x3E8) {
					D_8014DD50[secondNode].unk6Unsigned = 0;
				}
			}
			if (D_8014DD50[thirdNode].unk6Unsigned - 0x3E8 < 0) {
				D_8014DD50[thirdNode].unk6Unsigned = 0;
			} else {
				D_8014DD50[thirdNode].unk6Unsigned = D_8014DD50[thirdNode].unk6Unsigned - 0x3E8;
			}
		}

		if (alienInstances[arg1].flags & 0x1000) {
			if (alienInstances[arg0].unk2C != 0) {
				alienInstances[arg0].unk2C--;
				if (alienInstances[arg0].unk2C < 0xF) {
					parentAlien->flags = parentAlien->flags | ALIEN_FLAG_UNKD;
				}
			} else {
				alienInstances[arg1].flags = alienInstances[arg1].flags & ~ALIEN_FLAG_UNKD;
				alienInstances[arg2].flags = alienInstances[arg2].flags & ~ALIEN_FLAG_UNKD;
				parentAlien->flags = parentAlien->flags & ~ALIEN_FLAG_UNKD;
				D_8014DD50[secondNode].unkA = 0;
				alienInstances[arg2].flags = alienInstances[arg2].flags | ALIEN_FLAG_UNKE;
				D_8014DD50[thirdNode].unkA = 0;
				alienInstances[arg2].unk26 = 4;
				alienInstances[arg2].animCounter = 4;
				CreateLightningWithImpactBubbleEffect(alienInstances[arg2].positionX, alienInstances[arg2].positionY, alienInstances[arg2].positionZ, 0x1F4, 0xFF, 0xFF, 0xFF);
			}
		} else if (alienInstances[arg2].unk2C >= 0x7D1) {
			alienInstances[arg1].flags = alienInstances[arg1].flags | ALIEN_FLAG_UNKD;
			alienInstances[arg0].unk2C = 0x32;
		}
	}
}

// helper called thru Cerberus main body behavior/updates
void func_802DDE04_1F6B14(u8 arg0) {
	s32 parentId;
	s16 joints[5];
	AlienInstance *parentAlien;
	s8 animationResult;
	s16 targetSpinSpeed;
	s8 weaponNode;

	parentId = alienInstances[arg0].parentIndex;
	parentAlien = &alienInstances[parentId];

	if (!(parentAlien->flags & (ALIEN_FLAG_UNKE | ALIEN_FLAG_UNKF)) && ((alienInstances[arg0].flags & (ALIEN_FLAG_UNKG | ALIEN_FLAG_UNKF | ALIEN_FLAG_UNKE | ALIEN_FLAG_UNKD)) != (ALIEN_FLAG_UNKG | ALIEN_FLAG_UNKF | ALIEN_FLAG_UNKE | ALIEN_FLAG_UNKD)) && (alienInstances[arg0].unk1E == 0) && (alienInstances[arg0].unk2C != 0)) {
		if (func_80084FE8_93F98(arg0, 0x800) != 0) {
			parentAlien->flags = (parentAlien->flags | ALIEN_FLAG_UNKE);
			alienInstances[arg0].animCounter = 0;
			alienInstances[arg0].unk2C = alienInstances[arg0].unk2C - 1;
		}
	} else {
		joints[0] = D_8014DD50[alienInstances[arg0].rootJointIndex].unkC;
		joints[1] = D_8014DD50[joints[0]].unkC;
		joints[2] = D_8014DD50[joints[1]].unkC;
		joints[3] = D_8014DD50[joints[2]].unkC;
		joints[4] = D_8014DD50[joints[3]].unkC;
		weaponNode = D_8014DD50[joints[4]].unkC;

		if (parentAlien->flags & ALIEN_FLAG_UNKE) {
			targetSpinSpeed = 0x2710;
		} else if ((alienInstances[arg0].flags & (ALIEN_FLAG_UNKG | ALIEN_FLAG_UNKF | ALIEN_FLAG_UNKE | ALIEN_FLAG_UNKD)) == (ALIEN_FLAG_UNKG | ALIEN_FLAG_UNKF | ALIEN_FLAG_UNKE | ALIEN_FLAG_UNKD)) {
			targetSpinSpeed = 0x1D4C;
		} else {
			targetSpinSpeed = 0;
		}

		if (alienInstances[arg0].unk2C < targetSpinSpeed) {
			alienInstances[arg0].unk2C = alienInstances[arg0].unk2C + 0x64;
		} else if (targetSpinSpeed < alienInstances[arg0].unk2C) {
			alienInstances[arg0].unk2C = alienInstances[arg0].unk2C - 0x64;
		}

		D_8014DD50[weaponNode].unk8Unsigned += alienInstances[arg0].unk2C;

		func_80137468_146418(arg0, 0x261);

		if ((alienInstances[arg0].unk2C >= 0x26AD) && ((parentAlien->flags & ALIEN_FLAG_UNKE) != 0)) {
			parentAlien->flags = (parentAlien->flags | ALIEN_FLAG_UNKD);
			animationResult = func_80081F18_90EC8(arg0, 5, 4, joints, &D_802E0B08_1F9818);

			if (animationResult == 2) {
				func_80087188_96138(arg0, 0, 0);

				if ((alienInstances[arg0].flags & 0xF000) != 0xF000) {
					if (alienInstances[arg0].flags & 0x6000) {
						alienInstances[arg0].unk1E = (func_800038E0_44E0() % 70) + 0x1E;
						return;
					}
					alienInstances[arg0].unk1E = (func_800038E0_44E0() % 100) + 0x32;
				}
			} else if (animationResult == 4) {
				parentAlien->flags = (parentAlien->flags & ~(ALIEN_FLAG_UNKE | ALIEN_FLAG_UNKD));
			}
		}
	}
}

// helper called thru Cerberus main body behavior/updates
void func_802DE0C8_1F6DD8(u8 arg0) {
	AlienInstance *parentAlien;
	s16 joints[6];
	s32 maxAngle;
	s32 dx;
	const s32 radiusSquared = 1500 * 1500;
	s32 x;
	s32 y;
	s32 z;
	s16 angle;
	s32 distanceScale;
	s8 result;

	parentAlien = &alienInstances[alienInstances[arg0].parentIndex];

	if (!(parentAlien->flags & (ALIEN_FLAG_UNKE | ALIEN_FLAG_UNKF)) && ((alienInstances[arg0].flags & (ALIEN_FLAG_UNKG | ALIEN_FLAG_UNKF | ALIEN_FLAG_UNKE | ALIEN_FLAG_UNKD)) != (ALIEN_FLAG_UNKG | ALIEN_FLAG_UNKF | ALIEN_FLAG_UNKE | ALIEN_FLAG_UNKD)) && (alienInstances[arg0].unk1E == 0)) {
		angle = Atan2s(
			(f32)(currentPlayerVehicle->positionX - alienInstances[arg0].positionX),
			(f32)(currentPlayerVehicle->positionZ - alienInstances[arg0].positionZ)
		);

		maxAngle = BH_ABS((s16)(angle - alienInstances[arg0].direction));
		if (maxAngle >= 0x4001) {
			parentAlien->flags |= ALIEN_FLAG_UNKF;
			alienInstances[arg0].animCounter = 0;
		}
		return;
	}

	joints[0] = alienInstances[arg0].rootJointIndex;
	joints[1] = D_8014DD50[joints[0]].unkC;
	joints[2] = D_8014DD50[joints[1]].unkC;
	joints[3] = D_8014DD50[joints[2]].unkC;
	joints[4] = D_8014DD50[joints[3]].unkC;
	joints[5] = D_8014DD50[joints[4]].unkC;

	if (parentAlien->flags & ALIEN_FLAG_UNKF) {
		result = func_80081F18_90EC8(arg0, 6, 4, joints, &D_802E0C9C_1F99AC);

		if (result == 2) {
			s32 dz;

			func_80137468_146418(arg0, 0x259);
			func_80128504_1374B4(&alienInstances[arg0], 1, &x, &y, &z);
			CreateLightningWithImpactBubbleEffect(x, y, z, 0x3E8, 0x8C, 0x8C, 0xC8);
			func_800DEE5C_EDE0C(x, y + 5, z, 0x50, 0xA);
			func_800DEA08_ED9B8(x, y, z, 0x258, 8, 6, 0x28, 0xDC, 0xA6, 0x85, 0x2F);
			CreateDirectionalSparksEffect(x, y, z, 0, 0x7F, 0, 0x78, 0xFF, 0x3C, 0x14, 0x6A, 0x53, 0);
			alienInstances[arg0].flags |= ALIEN_FLAG_INVINCIBLE;
			func_80124B5C_133B0C(x, y, z, 0x2710, 0x1F4);
			alienInstances[arg0].flags &= ~ALIEN_FLAG_INVINCIBLE;

			dx = currentPlayerVehicle->positionX - x;
			dz = currentPlayerVehicle->positionZ - z;
			distanceScale = (dx * dx) + (dz * dz);

			if ((distanceScale < radiusSquared) && !(currentPlayerVehicle->flags & VEHICLE_FLAG_AIRBORNE)) {
				distanceScale = radiusSquared - distanceScale;

				dx = alienInstances[arg0].positionX - currentPlayerVehicle->positionX;
				dz = alienInstances[arg0].positionZ - currentPlayerVehicle->positionZ;
				func_80102DDC_111D8C(
					currentPlayerVehicle,
					Atan2s(
						-dx,
						-dz
					),
					(distanceScale / 549.31640625f) + 8192.0f,
					(f32)(distanceScale * 0x32) / 2250000.0f
				);

				currentPlayerVehicle->yawVelocity = 0x3E8 - (func_800038E0_44E0() % 2000);
				currentPlayerVehicle->rollVelocity = 0x3E8 - (func_800038E0_44E0() % 2000);
				currentPlayerVehicle->pitchVelocity = 0x3E8 - (func_800038E0_44E0() % 2000);
			}
		} else if (result == 3) {
			parentAlien->flags &= ~ALIEN_FLAG_UNKD;
		} else if (result == 4) {
			parentAlien->flags &= ~ALIEN_FLAG_UNKF;
		}
	}

}

// Cerberus boss main body behavior/updates specs.unk48 and unk4C both
void func_802DE594_1F72A4(u8 arg0) {
	AlienInstance *parentAlien;
	s32 flags;
	f32 sine;
	s16 angle;
	u8 childA;
	u8 childB;
	s32 x;
	s32 y;
	s32 z;
	s32 distance;

	parentAlien = &alienInstances[alienInstances[arg0].parentIndex];

	if (!(parentAlien->flags & ALIEN_FLAG_UNKH)) {
		if (alienInstances[arg0].speed != 0) {
			func_80137468_146418(arg0, 0x25E);
		} else {
			func_80137468_146418(arg0, 0x25D);
		}
		if (!(parentAlien->flags & ALIEN_FLAG_UNKD)) {
			distance = func_80084E54_93E04((EntityInstance *)currentPlayerVehicle, (EntityInstance *)&alienInstances[arg0]);
			angle = Atan2s((f32) (currentPlayerVehicle->positionX - alienInstances[arg0].positionX), (f32) (currentPlayerVehicle->positionZ - alienInstances[arg0].positionZ));
			if (((alienInstances[arg0].flags & 0xF000) != 0xF000) && (alienInstances[arg0].flags & 0x8000) && (distance < 0x7D0) &&
				(MAX((s16)(angle - alienInstances[arg0].direction), -(s16)(angle - alienInstances[arg0].direction)) >= 0x4001)) {
				func_8008751C_964CC(arg0, 0x1F4, 0x258);
				alienInstances[arg0].flags |= ALIEN_FLAG_AWAY;
			} else {
				func_8008751C_964CC(arg0, 0x44C, 0x514);
				alienInstances[arg0].flags &= ~ALIEN_FLAG_AWAY;
			}
		} else {
			alienInstances[arg0].desiredDirection = alienInstances[arg0].facing;
			func_8008741C_963CC(arg0, 0);
		}
		if (!(alienInstances[arg0].flags & ALIEN_FLAG_UNKG)) {
			childA = parentAlien->alienIds[0];
			childB = parentAlien->alienIds[3];
			func_802DDA64_1F6774(arg0, childA, childB);
		} else {
			func_802DE0C8_1F6DD8(arg0);
			func_802DDE04_1F6B14(arg0);
		}
		if ((alienInstances[arg0].flags & (ALIEN_FLAG_UNKG | ALIEN_FLAG_UNKF | ALIEN_FLAG_UNKE | ALIEN_FLAG_UNKD)) == (ALIEN_FLAG_UNKG | ALIEN_FLAG_UNKF | ALIEN_FLAG_UNKE | ALIEN_FLAG_UNKD)) {
			if (gameState & 3) {
				func_80128428_1373D8(&alienInstances[arg0], 0, 0, 0xC6, &x, &y, &z);
				sine = ((f64) (f32) sins(alienInstances[arg0].facing + 0x4000) / 32768.0);
				CreateSpurtEffect(x, y, z, (s8) (s32) (sine * 128.0f), 0, (s32) ((f32) -((f64) (f32) coss(alienInstances[arg0].facing + 0x4000) / 32768.0) * 128.0f), 0x28, 0x14, 1, 0x96, D_8013E3C0_14D370[1].r, D_8013E3C0_14D370[1].g, D_8013E3C0_14D370[1].b, 0xFF);
			}
			flags = parentAlien->flags;
			switch (flags & 0x6000) {
			case 0:
				parentAlien->flags = flags | (ALIEN_FLAG_UNKF | ALIEN_FLAG_UNKD);
				alienInstances[arg0].animCounter = 0;
				alienInstances[arg0].flags = (alienInstances[arg0].flags & ~ALIEN_FLAG_PLAYER);
				alienInstances[arg0].targetX = ((alienInstances[arg0].positionX - (func_800038E0_44E0() >> 3)) + 0x1000);
				alienInstances[arg0].targetZ = ((alienInstances[arg0].positionZ - (func_800038E0_44E0() >> 3)) + 0x1000);
				break;
			}
		}
		if (alienInstances[arg0].unk1E != 0) {
			alienInstances[arg0].unk1E = (alienInstances[arg0].unk1E - 1);
		}
		func_800A92E0_B8290(arg0, 0xF000);
		if (alienInstances[arg0].unk26 != 0) {
			alienInstances[arg0].flags = (alienInstances[arg0].flags | ALIEN_FLAG_INVINCIBLE);
		} else {
			alienInstances[arg0].flags &= ~ALIEN_FLAG_INVINCIBLE;
		}
		if (!(alienInstances[arg0].flags & 0x1000)) {
			if (alienInstances[arg0].flags & 0x6000) {
				func_80137468_146418(arg0, 0xD4);
			} else {
				func_80137468_146418(arg0, 0xD3);
			}
		}
		func_800A9F34_B8EE4(arg0);
	}
}

// Cerberus front body 0x1C behavior/updates specs.unk48 and unk4C both
void func_802DE9B8_1F76C8(u8 arg0) {
	Vec3s sp90;
	Vec3s sp88;
	Vec3i sp7C;
	Vec3i sp70;
	s32 pad1;
	s32 pad2;
	s32 pad3;
	s32 pad4;
	s32 pad5;
	Unk8014DD50 *entry2;
	u8 typeIndex;
	AlienInstance *alien;
	AlienInstance *parentAlien;
	Unk8014DD50 *entry3;
	s16 entryIdx;
	s16 secondIdx;
	s16 entryIdx3;
	u8 parentId;
	AlienInstance *grandparentAlien;

	sp90 = D_802E0CB4_1F99C4;
	sp88 = D_802E0CBC_1F99CC;

	alien = &alienInstances[arg0];
	typeIndex = alien->typeIndex;
	parentId = alien->parentIndex;
	func_800A93A4_B8354(arg0, 0, -1, 0xC6);

	parentAlien = &alienInstances[parentId];
	grandparentAlien = &alienInstances[parentAlien->parentIndex];
	entryIdx = D_8014DD50[alien->rootJointIndex].unkC;
	entry2 = &D_8014DD50[entryIdx];
	secondIdx = entry2->unkD;
	entry3 = &D_8014DD50[secondIdx];
	entryIdx3 = entry3->unkD;

	func_80086230_951E0(arg0, entryIdx, 0x2000);

	if (parentAlien->flags & 0x8000) {
		entry3->unk6Unsigned = (65535.0 - ((((float)coss(D_80052A8C * 2000) / 32768.0) + 1.0) * 3000.0));
		D_8014DD50[entryIdx3].unk6Unsigned = ((((float)coss(D_80052A8C * 2000) / 32768.0) + 1.0) * 3000.0);
	}

	if ((parentAlien->flags & 0x6000) != 0x6000 || (grandparentAlien->flags & ALIEN_FLAG_UNKD)) {
		return;
	}

	if (alien->unk1E != 0) {
		alien->unk1E--;
		return;
	}
	if (func_800851C8_94178(arg0, entryIdx, 0x800) && !(grandparentAlien->flags & ALIEN_FLAG_UNKE)) {

		func_800A931C_B82CC(entryIdx, &sp90.x, &sp7C.x);
		func_800A931C_B82CC(entryIdx, &sp88.x, &sp70.x);

		alienTypes[typeIndex].gun1X = sp7C.x;
		alienTypes[typeIndex].gun1Y = sp7C.y;
		alienTypes[typeIndex].gun1Z = sp7C.z;
		alienTypes[typeIndex].gun2X = sp70.x;
		alienTypes[typeIndex].gun2Y = sp70.y;
		alienTypes[typeIndex].gun2Z = sp70.z;

		func_80086D70_95D20(arg0, 0, func_800870D8_96088(0x200, 0x10) - entry2->unk6Unsigned);
		alien->unk1E = 0;
		func_80086D70_95D20(arg0, 1, func_800870D8_96088(0x200, 0x10) - entry2->unk6Unsigned);
		alien->unk1E = 1;
	}
}

void func_802DEE18_1F7B28(u8 arg0) {
	func_800A93A4_B8354(arg0, 0, -1, 0xC6);
}

// Cerberus sphere (blue orb) behavior/updates specs.unk48 and unk4C both
void func_802DEE4C_1F7B5C(u8 arg0) {
	AlienInstance *alien;
	s32 var_a3;
	u8 modelIndex;

	func_800A93A4_B8354(arg0, 0, -0x45, 0x2B3);
	alien = &alienInstances[arg0];
	modelIndex = alien->rootJointIndex;
	D_8014DD50[modelIndex].unk8 = D_8014DD50[modelIndex].unk8Unsigned + alien->unk2C;
	if (alien->flags & ALIEN_FLAG_UNKD) {
		var_a3 = 0x2710;
	} else {
		var_a3 = 0x7D0;
	}
	if (alien->flags & ALIEN_FLAG_UNKE) {
		alien->unk1E = 0;
		func_80137468_146418(arg0, 0x25C);
		func_80086A34_959E4(arg0, 0, (s16) func_800870D8_96088(0x100, alien->unk26));
		if (alien->animCounter != 0) {
			alien->animCounter--;
		} else {
			alien->flags &= ~ALIEN_FLAG_UNKE;
		}
	}
	if (alien->unk2C < var_a3) {
		alien->unk2C += 0x190;
	} else if (var_a3 < alien->unk2C) {
		alien->unk2C -= 0x190;
	}
}

// unreferenced? same args appear in Cerberus Sphere behavior
void func_802DEF70_1F7C80(u8 arg0) {
	alienInstances[arg0].waitCounter = 0x7D0;
	func_800A93A4_B8354(arg0, 0, -0x45, 0x2B3);
}

// called thru Cerberus heads- position helper/attacher?
void func_802DEFC0_1F7CD0(u8 arg0, s16 arg1, s16 arg2, s16 arg3) {
	s16 sum;
	s32 pad1;
	s32 firstAngle;
	Unk8014DD50 *savedFirst[1];
	s32 type_val;
	s32 pitch;
	s16 diff;
	s32 firstIndex;
	s32 typeIndex;
	s32 child;
	Unk8014DD50 *type2;

	typeIndex = alienInstances[arg0].typeIndex;
	firstIndex = D_8014DD5C[alienInstances[arg0].rootJointIndex].unk0;
	savedFirst[0] = &D_8014DD50[firstIndex];
	child = savedFirst[0]->unkC;
	alienInstances[arg0].flags &= ~ALIEN_FLAG_UNKG;
	type2 = &D_8014DD50[child];
	sum = (u32)(firstAngle = savedFirst[0]->unk6Unsigned) + type2->unk6Unsigned + arg1;
	type_val = alienTypes[typeIndex].turnRate;
	if (sum < -type_val) {
		if ((s16)firstAngle < 0x1000) {
			savedFirst[0]->unk6Unsigned = firstAngle + type_val;
		}
		if ((s16)type2->unk6Unsigned < 0x2000) {
			type2->unk6 = type2->unk6Unsigned + type_val;
		}
	} else if (type_val < sum) {
		if ((s16)firstAngle >= -0xFFF) {
			savedFirst[0]->unk6Unsigned = firstAngle - type_val;
		}
		if ((s16)type2->unk6Unsigned >= -0x1FFF) {
			type2->unk6 = type2->unk6Unsigned - type_val;
		}
	} else {
		alienInstances[arg0].flags |= ALIEN_FLAG_UNKG;
	}
	pitch = type2->unkAUnsigned;
	diff = pitch - arg2;
	if (diff < -type_val) {
		type2->unkAUnsigned = pitch + type_val;
		alienInstances[arg0].flags &= ~ALIEN_FLAG_UNKG;
	} else if (type_val < diff) {
		type2->unkAUnsigned = pitch - type_val;
		alienInstances[arg0].flags &= ~ALIEN_FLAG_UNKG;
	}
	pitch = alienInstances[arg0].pitch;
	diff = pitch - arg3;
	if (diff < -type_val) {
		alienInstances[arg0].pitch = pitch + type_val;
		alienInstances[arg0].flags &= ~ALIEN_FLAG_UNKG;
		return;
	}
	if (type_val < diff) {
		alienInstances[arg0].pitch = pitch - type_val;
		alienInstances[arg0].flags &= ~ALIEN_FLAG_UNKG;
	}
}

// helper called thru Cerberus head behaviors (the func below this one)
void func_802DF1F8_1F7F08(u8 arg0) {
	AlienInstance *alien;
	s16 type_idx;
	s16 type_idx2;
	s16 dx;
	s16 dz;
	s32 pad;
	Vec3i position;
	s32 x;
	s32 y;
	s32 z;
	s16 yaw;
	s32 pad2;
	s16 pitch;

	alien = &alienInstances[arg0];
	type_idx = D_8014DD50[alien->rootJointIndex].unkC;
	type_idx2 = D_8014DD50[type_idx].unkC;
	func_800A931C_B82CC(type_idx, &D_8014DD50[type_idx2].unk0, &position.x);
	func_80128428_1373D8(alien, position.x, position.y, position.z, &x, &y, &z);
	dx = currentPlayerVehicle->positionX - x;
	dz = currentPlayerVehicle->positionZ - z;
	yaw = Atan2s(dx, dz) - alien->facing;
	pitch = (s16)(Atan2s(sqrtf(dx * dx + dz * dz), (alien->positionY + position.y) - currentPlayerVehicle->positionY) - D_80047710 - 0x2000) / 2;
	if (pitch < -0x2000) {
		pitch = -0x2000;
	} else if (pitch >= 0x801) {
		pitch = 0x800;
	}
	func_802DEFC0_1F7CD0(arg0, yaw, pitch, 0);
}

// helper called thru Cerberus left/right heads behaviors
void func_802DF3C0_1F80D0(u8 arg0, s16 *arg1, s16 *arg2) {
	s32 sp64[3];
	s32 sp58[3];
	s16 type_idx;
	s16 type_idx2;
	u8 typeIndex;

	type_idx = D_8014DD50[alienInstances[arg0].rootJointIndex].unkC;
	type_idx2 = D_8014DD50[type_idx].unkC;
	typeIndex = alienInstances[arg0].typeIndex;

	if (alienInstances[arg0].flags & ALIEN_FLAG_UNKE) {
		func_802DF1F8_1F7F08(arg0);

		if (alienInstances[arg0].unk1E != 0) {
			alienInstances[arg0].unk1E--;
			return;
		}

		if (alienInstances[arg0].flags & ALIEN_FLAG_UNKG) {

			func_800A931C_B82CC(type_idx2, arg1, sp64);
			arg1[0] = sp64[0];
			arg1[1] = sp64[1];
			arg1[2] = sp64[2];

			func_800A931C_B82CC(type_idx, arg1, sp64);

			func_800A931C_B82CC(type_idx2, arg2, sp58);
			arg2[0] = sp58[0];
			arg2[1] = sp58[1];
			arg2[2] = sp58[2];

			func_800A931C_B82CC(type_idx, arg2, sp58);

			alienTypes[typeIndex].gun1X = sp64[0];
			alienTypes[typeIndex].gun1Y = sp64[1];
			alienTypes[typeIndex].gun1Z = sp64[2];
			alienTypes[typeIndex].gun2X = sp58[0];
			alienTypes[typeIndex].gun2Y = sp58[1];
			alienTypes[typeIndex].gun2Z = sp58[2];

			func_80086D70_95D20(arg0, 0, func_800870D8_96088(0x80, 0x10) - D_8014DD50[type_idx2].unk6Unsigned - D_8014DD50[type_idx].unk6Unsigned);
			alienInstances[arg0].unk1E = 0;
			func_80086D70_95D20(arg0, 1, func_800870D8_96088(0x80, 0x10) - D_8014DD50[type_idx2].unk6Unsigned - D_8014DD50[type_idx].unk6Unsigned);
			alienInstances[arg0].flags &= ~ALIEN_FLAG_UNKE;
		}
	} else {
		if (alienInstances[alienInstances[arg0].parentIndex].flags & ALIEN_FLAG_UNKG) {
			alienInstances[arg0].flags |= ALIEN_FLAG_UNKE; alienInstances[arg0].unk1E = 5; D_8014DD50[type_idx2].unkE = 0;
			D_8014DD50[type_idx].unkE = 0;
		}

		func_800893C8_98378(arg0, type_idx2, 0x5DC, 0x9C4, 0, -0x3E8, 0x7D0, 0x14, 0x1E);
		func_800893C8_98378(arg0, type_idx, 0x3E8, 0x7D0, 0, -0x5DC, 0xBB8, 0x14, 0x1E);
	}
}

// Cerberus left head 0x1D behavior/updates specs.unk48 and unk4C both
void func_802DF69C_1F83AC(u8 arg0) {
	Vec3s sp28;
	Vec3s sp20;
	u8 parentId;

	sp28 = D_802E0CC4_1F99D4;
	sp20 = D_802E0CCC_1F99DC;
	parentId = alienInstances[arg0].parentIndex;
	func_800A93A4_B8354(arg0, -0xAE, 0x7E, 0x183);
	if ((alienInstances[parentId].unk24 != 0) && (alienInstances[parentId].unk2C < 0xA0)) {
		func_802DEFC0_1F7CD0(arg0, 0x2328, -0x2000, -0x1000);
		return;
	}
	func_802DF3C0_1F80D0(arg0, &sp28.x, &sp20.x);
}

// unreferenced? same args appear in cerberus left head updater (func above this one)
void func_802DF788_1F8498(u8 arg0) {
	func_800A93A4_B8354(arg0, -0xAE, 0x7E, 0x183);
}

// Cerberus right head behavior/updates specs unk48 and unk4C both
void func_802DF7BC_1F84CC(u8 arg0) {
	Vec3s sp28;
	Vec3s sp20;
	u8 parentId;

	sp28 = D_802E0CD4_1F99E4;
	sp20 = D_802E0CDC_1F99EC;
	parentId = alienInstances[arg0].parentIndex;
	func_800A93A4_B8354(arg0, 0xAE, 0x7E, 0x183);
	if ((alienInstances[parentId].unk24 != 0) && (alienInstances[parentId].unk2C < 0xA0)) {
		func_802DEFC0_1F7CD0(arg0, -0x2328, -0x2000, -0x1000);
		return;
	}
	func_802DF3C0_1F80D0(arg0, &sp28.x, &sp20.x);
}

// unreferenced? same args appear in Cerberus right head behavior (func above this one)
void func_802DF8A8_1F85B8(u8 arg0) {
	func_800A93A4_B8354(arg0, 0xAE, 0x7E, 0x183);
}

// AI - Copies template type data into an alien's type entry and initializes its instance fields
// alientype here is Cerberus Sphere - its specs table live here in java overlay, not in separate enemyspecs file
void func_802DF8DC_1F85EC(u8 arg0, s32 arg1) {
	u8 typeIndex;
	AlienInstance *inst;
	AlienType *type;

	typeIndex = alienInstances[arg0].typeIndex;
	inst = &alienInstances[arg0];
	type = &alienTypes[typeIndex];
	*type = D_802E0CE4_1F99F4;
	inst->flags = 0x8004500;
	inst->hitPoints = type->healthMeterSize;
	type->modelDL = arg1;
	alienInstances[inst->parentIndex].unk26++;
}

// "Cereberus Sphere" (boss's blue orb) updates/behavior unk48 and unk4C
void func_802DF99C_1F86AC(u8 arg0) {
	AlienInstance *inst = &alienInstances[arg0];
	s32 flags = inst->flags;
	u8 parentId = inst->parentIndex;
	u8 typeIndex = inst->typeIndex;

	if (flags & ALIEN_FLAG_FALL) {
		inst->facing = inst->facing + (arg0 % 7) * 200 - 0x276;
		inst->pitch = inst->pitch + (arg0 % 7) * 250 + 0x64;
	} else {
		AlienInstance *parent = &alienInstances[parentId];
		AlienType *type = &alienTypes[typeIndex];

		type->flags |= 4;

		if (parent->unk24 != 0) {
			if (parent->unk2C == 0xA0) {
				inst->flags |= (ALIEN_FLAG_PLAYER | ALIEN_FLAG_AWAY);
			} else if (parent->unk2C == 0xA) {
				inst->flags &= ~ALIEN_FLAG_AWAY;
			}

			if (parent->unk2C >= 0xA1) {
				func_800A57E4_B4794(arg0);
			} else {
				func_8008064C_8F5FC(arg0);
			}
		} else {
			func_800A57E4_B4794(arg0);
		}

		func_800A53C0_B4370(arg0, 0x190, 0x1F40);
		func_8008E978_9D928(arg0, 0xFA);

		{
			s32 val = GetTerrainHeightFixed(inst->positionX, inst->positionZ);
			s32 threshold = (val >> 8) + 0xC8;
			if (inst->positionY < threshold) {
				inst->positionY = threshold;
			}
		}

		if (inst->unk1E != 0) {
			inst->unk1E--;
		} else {
			if (func_80084FE8_93F98(arg0, 0x800)) {
				func_80087188_96138(arg0, 0, 0x10);
				inst->unk1E = 0;
				func_80087188_96138(arg0, 1, 0x10);
				inst->unk1E = 5;
			}
		}
	}
}

// Cerberus main body 0x1B on-death function
void func_802DFB94_1F88A4(u8 arg0) {
	if (!(alienInstances[arg0].flags & ALIEN_FLAG_DEAD)) {
		func_8012B21C_13A1CC();
		func_800A92B0_B8260();
		alienInstances[arg0].unk2C = 0xAA;
		CreateColoredExplosionEffect(alienInstances[arg0].positionX, alienInstances[arg0].positionY, alienInstances[arg0].positionZ, (u16)alienTypes[27].collisionRadius, 8);
	} else {
		func_800AA340_B92F0(arg0);
	}
}

// "Cerberus Sphere" (boss blue orb) on-death function
void func_802DFC28_1F8938(u8 arg0) {
	if (!(alienInstances[arg0].flags & ALIEN_FLAG_DEAD)) {
		alienInstances[alienInstances[arg0].parentIndex].unk26--;
		func_80137468_146418(arg0, 0xF);
	}
	func_8008B02C_99FDC(arg0);
}

// Cerberus front body 0x1C on-death function
void func_802DFCA8_1F89B8(u8 arg0) {

	if (!(alienInstances[arg0].flags & ALIEN_FLAG_DEAD)) {
		func_80137468_146418(arg0, 0x11);
	}
	if (alienInstances[arg0].unk2C == 1) {
		u8 parentId;

		parentId = alienInstances[arg0].parentIndex;
		alienInstances[parentId].flags &= ~ALIEN_FLAG_PLAYER;
		alienTypes[alienInstances[parentId].typeIndex].turnRate = 0x400;
	}
	func_80089EB4_98E64(arg0, 0x14, 3, 7, 1);
}

// Cerberus left head on-death function
void func_802DFD80_1F8A90(u8 arg0) {
	AlienInstance *self;
	s16 pad;
	u8 parentId;
	s16 pad2;
	s16 typeIndex;

	self = &alienInstances[arg0];
	typeIndex = self->typeIndex;
	if (!(self->flags & ALIEN_FLAG_DEAD)) {
		parentId = self->parentIndex;
		if (alienInstances[parentId].flags & ALIEN_FLAG_UNKF) {
			self = &alienInstances[alienInstances[parentId].parentIndex];
			alienInstances[self->alienIds[0]].flags &= ~ALIEN_FLAG_INVINCIBLE;
			self = &alienInstances[arg0];
		}
		func_80137468_146418(arg0, 0x11);
		func_800797A4_88754(arg0, 2);
		alienInstances[parentId].unk2C += 4;
		self->unk2C = 2;
		return;
	}
	if (self->unk2C == 1) {
		s32 skeletonIndex;

		skeletonIndex = D_8014DD50[self->rootJointIndex].unkC;
		skeletonIndex = func_8008916C_9811C(arg0, D_8014DD50[skeletonIndex].unkC);
		func_802DF8DC_1F85EC(arg0, skeletonIndex);
		CreateColoredExplosionEffect(self->positionX, self->positionY, self->positionZ, (u16)alienTypes[typeIndex].collisionRadius, 0);
		CreateDirectionalSparksEffect(self->positionX, self->positionY, self->positionZ, 0, 0x7F, 0, 0x64, 0xFF, 0x14, 0xA, 0xFF, 0xFF, 0);
		CreateDirectionalSparksEffect(self->positionX, self->positionY, self->positionZ, 0, -0x7F, 0, 0x64, 0xFF, 0x14, 0xA, 0xFF, 0xFF, 0);
	}
}

// Cerberus right head on-death function
void func_802DFF90_1F8CA0(u8 arg0) {
	AlienInstance *self;
	s16 pad;
	u8 parentId;
	s16 pad2;
	s16 typeIndex;

	self = &alienInstances[arg0];
	typeIndex = self->typeIndex;
	if (!(self->flags & ALIEN_FLAG_DEAD)) {
		parentId = self->parentIndex;
		if (alienInstances[parentId].flags & ALIEN_FLAG_UNKE) {
			self = &alienInstances[alienInstances[parentId].parentIndex];
			alienInstances[self->alienIds[0]].flags &= ~ALIEN_FLAG_INVINCIBLE;
			self = &alienInstances[arg0];
		}
		func_80137468_146418(arg0, 0x11);
		func_800797A4_88754(arg0, 2);
		alienInstances[parentId].unk2C += 4;
		self->unk2C = 2;
		return;
	}
	if (self->unk2C == 1) {
		s32 skeletonIndex;

		skeletonIndex = D_8014DD50[self->rootJointIndex].unkC;
		skeletonIndex = func_8008916C_9811C(arg0, D_8014DD50[skeletonIndex].unkC);
		func_802DF8DC_1F85EC(arg0, skeletonIndex);
		CreateColoredExplosionEffect(self->positionX, self->positionY, self->positionZ, (u16)alienTypes[typeIndex].collisionRadius, 0);
		CreateDirectionalSparksEffect(self->positionX, self->positionY, self->positionZ, 0, 0x7F, 0, 0x64, 0xFF, 0x14, 0xA, 0xFF, 0xFF, 0);
		CreateDirectionalSparksEffect(self->positionX, self->positionY, self->positionZ, 0, -0x7F, 0, 0x64, 0xFF, 0x14, 0xA, 0xFF, 0xFF, 0);
	}
}

// Cerberus Sphere (blue orb) on-death function
void func_802E01A0_1F8EB0(u8 arg0) {
	s32 sp74;
	s32 sp70;
	s32 sp6C;
	s32 sp68;
	s32 sp64;
	s32 groundHeight;
	AlienInstance *grandparent;
	AlienInstance *self;
	AlienInstance *parent;
	s16 trigResult;
	u8 parentId;

	self = &alienInstances[arg0];
	if (!(self->flags & ALIEN_FLAG_DEAD)) {
		CreateLightningWithImpactBubbleEffect(self->positionX, self->positionY, self->positionZ, 0x12C, 0x8C, 0x8C, 0xC8);
		self->unk2C = (func_800038E0_44E0() % 200) + 0x3C;
		parentId = self->parentIndex;
		parent = &alienInstances[parentId];
		parent->flags = parent->flags & ~ALIEN_FLAG_UNKD;
		grandparent = &alienInstances[parent->parentIndex];
		alienInstances[grandparent->alienIds[1]].flags &= ~ALIEN_FLAG_INVINCIBLE;
		alienInstances[grandparent->alienIds[2]].flags &= ~ALIEN_FLAG_INVINCIBLE;
		return;
	}
	sp74 = self->positionX;
	sp6C = self->positionZ;
	sp70 = self->positionY;
	groundHeight = GetTerrainHeightFixed(sp74, sp6C) >> 8;
	if (groundHeight < sp70) {
		self->positionY = self->positionY - 0x70;
		if (groundHeight >= self->positionY) {
			self->positionY = groundHeight;
			CreateWaterDropletsEffect(0x32, 0x19, 0x5F, (s16)sp74, sp70, (s16)sp6C);
		}
	} else if ((func_800038E0_44E0() % 3) == 0) {
		sp68 = (func_800038E0_44E0() % 150) + 0x32;
		trigResult = sins(func_800038E0_44E0() % 0xFFFF);
		sp64 = ((f32)trigResult / 32768.0) * (f64)sp68;
		trigResult = coss(func_800038E0_44E0() % 0xFFFF);
		CreateLightningEffect((s16)sp74, sp70, (s16)sp6C, sp74 + sp64, sp70, (u32)sp6C + (s32)(-((f32)trigResult / 32768.0) * (f64)sp68), 2);
	}
	if (self->unk2C == 1) {
		func_800DF038_EDFE8(self->positionX, self->positionY, self->positionZ, 0x190, 0, 0);
	}
}
