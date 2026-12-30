#include <ultra64.h>
#include "common.h"
#include "core/linker_symbols.h"
#include "overlay_gameplay/outside/A40B0.h"
#include "overlay_gameplay/outside/linker_symbols.h"
#include "overlay_gameplay/outside/weaponData.h"
#include "overlay_gameplay/outside/108BF0.h"
#include "overlay_gameplay/outside/1312D0.h"
#include "overlay_gameplay/outside/BF9C0.h"
#include "overlay_gameplay/outside/buildings.h"
#include "overlay_gameplay/outside/CFE30.h"
#include "overlay_gameplay/outside/missions.h"
#include "overlay_gameplay/outside/B8290_tail.h"
#include "overlay_gameplay/outside/B8290.h"
#include "overlay_gameplay/outside/B2CB0.h"
#include "overlay_gameplay/outside/9BFF0.h"
#include "overlay_gameplay/outside/145D70.h"
#include "overlay_gameplay/outside/1416E0.h"
#include "core/53F0.h"
#include "core/1050.h"
#include "884C0.h"

Unk8014DD50 *D_8013C610_14B5C0[] = {&D_8013C5B0_14B560[3], &D_8013C5B0_14B560[0]};

Unk8014DD50 D_8013C618_14B5C8[2] = {
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0xA240, 0x0000, 0x00, 0x01, 0x0003 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00, 0x01, 0x0004 }
};

Unk8014DD50 D_8013C638_14B5E8[2] = {
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x5DC0, 0x0000, 0x00, 0x01, 0x0003 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00, 0x01, 0x0004 }
};

Unk8014DD50 D_8013C658_14B608[2] = {
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0xE4A8, 0x0000, 0x00, 0x01, 0x0003 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x36B0, 0x0000, 0x00, 0x01, 0x0003 }
};

Unk8014DD50 D_8013C678_14B628[2] = {
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x1B58, 0x0000, 0x00, 0x01, 0x0003 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0xE4A8, 0x0000, 0x00, 0x01, 0x0003 }
};

Unk8014DD50 D_8013C698_14B648[2] = {
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x1F40, 0x0000, 0x00, 0x01, 0x0003 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0xCD38, 0x0000, 0x00, 0x01, 0x0003 }
};

Unk8014DD50 D_8013C6B8_14B668[2] = {
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0xE69C, 0x0000, 0x00, 0x01, 0x0003 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x1D4C, 0x0000, 0x00, 0x01, 0x0003 }
};

Unk8014DD50 D_8013C6D8_14B688[6] = {
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0BB8, 0x00, 0x01, 0x0005 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0xE4A8, 0x00, 0x01, 0x0003 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00, 0x01, 0x000A },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00, 0x00, 0x0005 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0xF060, 0x00, 0x01, 0x0003 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00, 0x01, 0x000A }
};

Unk8014DD50 *D_8013C738_14B6E8[2] = {
	D_8013C6D8_14B688, &D_8013C6D8_14B688[3]
};

Unk8014DD50 D_8013C740_14B6F0[6] = {
	{ 0x0000, 0xFFE2, 0x0000, 0x0000, 0x0000, 0xF060, 0x01, 0x01, 0x000A },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00, 0x00, 0x000F },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x01, 0x01, 0x0008 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0FA0, 0x00, 0x01, 0x000A },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00, 0x00, 0x000F },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00, 0x01, 0x0008 }
};

Unk8014DD50 *D_8013C7A0_14B750[2] = {
	D_8013C740_14B6F0, &D_8013C740_14B6F0[3]
};

Unk8014DD50 D_8013C7A8_14B758[10] = {
	{ 0x0000, 0x001E, 0x0000, 0x0000, 0x0000, 0x0FA0, 0x01, 0x01, 0x0012 },
	{ 0x0000, 0x001E, 0x0000, 0x0000, 0x0000, 0x0FA0, 0x00, 0x00, 0x000C },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00, 0x00, 0x000F },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x01, 0x01, 0x0008 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00, 0x00, 0x0008 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0xF830, 0x00, 0x01, 0x0012 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0xF830, 0x00, 0x00, 0x000C },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00, 0x00, 0x000F },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00, 0x01, 0x0008 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00, 0x00, 0x0008 }
};

Unk8014DD50 *D_8013C848_14B7F8[2] = {
	D_8013C7A8_14B758, &D_8013C7A8_14B758[5]
};

Unk8014DD50 D_8013C850_14B800[24] = {
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00, 0x01, 0x0005 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00, 0x01, 0x0003 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0xFA24, 0x00, 0x01, 0x0004 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0xF380, 0x00, 0x01, 0x0004 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0xE764, 0x00, 0x01, 0x0005 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0xDECC, 0x00, 0x01, 0x0003 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0xDCD8, 0x00, 0x01, 0x0004 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00, 0x01, 0x000C },
	{ 0x0000, 0x0000, 0x0000, 0xF5D8, 0x0000, 0x0000, 0x00, 0x01, 0x0005 },
	{ 0x0000, 0x0000, 0x0000, 0xFC18, 0x0000, 0x0000, 0x00, 0x01, 0x0003 },
	{ 0x0000, 0x0000, 0x0000, 0xF63C, 0x0000, 0x0000, 0x00, 0x01, 0x0004 },
	{ 0x0000, 0x0000, 0x0000, 0xFC18, 0x0000, 0x0000, 0x00, 0x01, 0x0004 },
	{ 0x0000, 0x0000, 0x0000, 0xF5D8, 0x0000, 0x0000, 0x00, 0x01, 0x0005 },
	{ 0x0000, 0x0000, 0x0000, 0xFC18, 0x0000, 0x0000, 0x00, 0x01, 0x0003 },
	{ 0x0000, 0x0000, 0x0000, 0xF448, 0x0000, 0x0000, 0x00, 0x01, 0x0004 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00, 0x01, 0x000C },
	{ 0x0000, 0x0000, 0x0000, 0x0A28, 0x0000, 0x0000, 0x00, 0x01, 0x0005 },
	{ 0x0000, 0x0000, 0x0000, 0x03E8, 0x0000, 0x0000, 0x00, 0x01, 0x0003 },
	{ 0x0000, 0x0000, 0x0000, 0x09C4, 0x0000, 0x0000, 0x00, 0x01, 0x0004 },
	{ 0x0000, 0x0000, 0x0000, 0x03E8, 0x0000, 0x0000, 0x00, 0x01, 0x0004 },
	{ 0x0000, 0x0000, 0x0000, 0x0A28, 0x0000, 0x0000, 0x00, 0x01, 0x0005 },
	{ 0x0000, 0x0000, 0x0000, 0x03E8, 0x0000, 0x0000, 0x00, 0x01, 0x0003 },
	{ 0x0000, 0x0000, 0x0000, 0x0BB8, 0x0000, 0x0000, 0x00, 0x01, 0x0004 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00, 0x01, 0x000C }
};

Unk8014DD50 *D_8013C9D0_14B980[3] = {
	D_8013C850_14B800, &D_8013C850_14B800[16], &D_8013C850_14B800[8]
};

Unk8014DD50 D_8013C9DC_14B98C = {0, 0, 0, 0, 0, 0, 0, 1, 7};
Unk8014DD50 D_8013C9EC_14B99C = {0, 0, 0, 0, 0, 0, 0, 1, 6};
u32 D_8013C9FC_14B9AC = 0;

typedef struct
{
	s8 unk0;
	s8 unk1;
} UnkD_8013CA00_14B9B0;

UnkD_8013CA00_14B9B0 D_8013CA00_14B9B0[0x6] = {
	{0x69, 0x09},
	{0x68, 0x08},
	{0x67, 0x07},
	{0x66, 0x06},
	{0x65, 0x07},
	{0x00, 0x00},
};

s8 D_8013CA0C_14B9BC[] = {
	0x66,
	(s8)0xFD,
	0x69,
	(s8)0xEF,
	0x62,
	(s8)0xDB,
	0x67,
	(s8)0xCF,
	0x61,
	(s8)0xC1,
	0x63,
	(s8)0xB8,
	0x5B,
	(s8)0xAF,
	0x4E,
	(s8)0xAB,
	0x45,
	(s8)0xAD,
	0x34,
	(s8)0xB7,
	0x2A,
	(s8)0xBF,
	0x00,
	0x00,
};

Unk8014DD50 D_8013CA24_14B9D4[12] = {
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0xE890, 0x00, 0x01, 0x0001 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00, 0x01, 0x0006 },
	{ 0x0000, 0x0000, 0xFFEC, 0x0000, 0x0000, 0x0000, 0x01, 0x00, 0x0001 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x01, 0x00, 0x0006 },
	{ 0x0000, 0x0000, 0xFFCE, 0x0000, 0x0000, 0x0000, 0x01, 0x00, 0x0001 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x01, 0x00, 0x0004 },
	{ 0x0000, 0x0000, 0xFFCE, 0x0000, 0x0000, 0x0000, 0x01, 0x00, 0x0001 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x01, 0x00, 0x0002 },
	{ 0x0000, 0x0000, 0xFFB5, 0x0000, 0x0000, 0x0000, 0x01, 0x00, 0x0001 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x01, 0x00, 0x0006 },
	{ 0x0000, 0x0000, 0xFFEC, 0x0000, 0x0000, 0x0000, 0x01, 0x00, 0x0001 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x01, 0x00, 0x0006 }
};

Unk8014DD50 *D_8013CAE4_14BA94[2] = { &D_8013CA24_14B9D4[2], &D_8013CA24_14B9D4[10] };
Unk8014DD50 *D_8013CAEC_14BA9C = &D_8013CA24_14B9D4[4];
Unk8014DD50 *D_8013CAF0_14BAA0[3] = { &D_8013CA24_14B9D4[6], &D_8013CA24_14B9D4[8], &D_8013CA24_14B9D4[10] };

EffectRgb D_8013CAFC_14BAAC = {0x00, 0x00, 0x00};
Unk8014DD50 D_8013CB00_14BAB0[] = {
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0xDCD8, 0x00, 0x01, 0x0002 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00, 0x01, 0x0007 },
};
Unk8014DD50 D_8013CB20_14BAD0[] = {
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x1F40, 0x00, 0x01, 0x0002 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00, 0x01, 0x0007 },
};

Unk8014DD50 *D_8013CB40_14BAF0[] = { D_8013CB00_14BAB0, D_8013CB20_14BAD0 }; // [1] was D_8013CB44_14BAF4
EffectRgb D_8013CB48_14BAF8 = {0xFF, 0xFF, 0xFF};
Unk8014DD50 D_8013CB4C_14BAFC[] = {
	{ 0x0000, 0x0000, 0xFFD8, 0x0000, 0x0000, 0x0000, 0x01, 0x00, 0x0001 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x01, 0x00, 0x0003 },
};
// First word of a record that continues in D_8013CB70_14BB20 (A40B0.c)
u32 D_8013CB6C_14BB1C = 0x00000034;

// AI - Busy-state handler for parent-child flag handshake
// unreferenced - guess this was HCU/harvester related based on nearby funcs
void func_8008D040_9BFF0(u8 arg0)
{
	u8 new_var;
	s32 parentUnk20;
	AlienInstance *parent;
	AlienInstance *inst;
	arg0 = arg0;
	inst = &alienInstances[arg0];
	new_var = inst->parentIndex;
	parent = &alienInstances[new_var];
	parentUnk20 = parent->flags;
	if ((parentUnk20 & 0x1000) && (inst->flags & (ALIEN_FLAG_UNKG | ALIEN_FLAG_UNKF | ALIEN_FLAG_UNKE | ALIEN_FLAG_UNKD)))
	{
		parent->flags = parentUnk20 & (~ALIEN_FLAG_UNKD);
		do
		{
		} while (0);
		do
		{
			osSyncPrintf("%s says I'm busy\n", *((s32 *)(&alienTypes[inst->typeIndex].name)), parent, parentUnk20);
		} while (0);
	}
}

// Free Adam from HCU if stick is wiggled
s32 func_8008D0E0_9C090(u8 arg0)
{
	s8 tempVar;
	u16 randVal;
	const s8 *tempPtr;
	AlienInstance *inst;

	inst = &alienInstances[arg0];
	SetVehiclePositionX(CurrentPlayerVehicle, inst->positionX);
	SetVehiclePositionY(CurrentPlayerVehicle, inst->positionY + 0xA);
	SetVehiclePositionZ(CurrentPlayerVehicle, inst->positionZ);
	SetVehicleForwardSpeed(CurrentPlayerVehicle, 0.0f);
	tempPtr = &D_8014ECE4;
	if ((((*tempPtr) < 0) && (currentControllerStates[0].stick_x > 0)) || (((*tempPtr) > 0) && (currentControllerStates[0].stick_x < 0)))
	{
		D_8014ECE0++;
		if (gameState & 3)
		{
			randVal = func_800038E0_44E0();
			CreateSpurtEffect(inst->positionX, inst->positionY, inst->positionZ, (s8)((randVal % 120) - 0x3C), 0x7F, (s8)((func_800038E0_44E0() % 120) - 0x3C), 0x32, 4, 3, 0x28, 0, 0xDC, 0x1E, 0xFF);
		}
		if (D_8014ECE0 >= 3)
		{
			func_80088760_97710(inst);
			return 1;
		}
		playerStateFlags |= PLAYER_STATE_FLAG_STRUGGLING;
	}
	else
	{
		playerStateFlags &= ~PLAYER_STATE_FLAG_STRUGGLING;
	}
	if (D_80052A8C & 1)
	{
		CurrentPlayerVehicle->hitPoints--;
		if (CurrentPlayerVehicle->hitPoints <= 0)
		{
			func_80006DAC_79AC(0x3C, 0);
		}
	}
	if (((tempVar = currentControllerStates[0].stick_x) ^ 0) != D_8014ECE4)
	{
		inst->direction += tempVar << 6;
	}
	D_8014ECE4 = tempVar;
	return 0;
}

// HCU behavior - set target back to parent Harvester?
void func_8008D3B0_9C360(u8 arg0)
{
	alienInstances[arg0].flags &= ~ALIEN_FLAG_TARGET_OBJ;
	alienInstances[arg0].flags |= ALIEN_FLAG_TARGET_PT | ALIEN_FLAG_UNKD;
	alienInstances[arg0].targetIndex = alienInstances[arg0].parentIndex;
}

// AI - Re-acquire target after cooldown
// HCU behavior helper
void func_8008D3F4_9C3A4(u8 arg0)
{
	AlienInstance *inst = &alienInstances[arg0];
	u8 unk25 = inst->parentIndex;
	inst->unk2C = 0x4B0 - alienTypes[inst->typeIndex].unk51 * 5;
	alienInstances[unk25].flags |= ALIEN_FLAG_UNKD;
	if (alienInstances[unk25].unk2C < 4)
	{
		alienInstances[unk25].unk2C = 4;
	}
	func_8008D3B0_9C360(arg0);
}

// AI - Target selection logic (buildings, aliens, zones)
// HCU behavior/targeting helper
void func_8008D4A0_9C450(unsigned int arg0)
{
	s32 dummy;
	s16 target;
	if (alienInstances[arg0].flags & ALIEN_FLAG_UNKF)
		return;
	target = func_80082394_91344(alienInstances[arg0].positionX, alienInstances[arg0].positionZ, ((s32)alienTypes[alienInstances[arg0].typeIndex].unk51) / 20);
	if ((target == 0x100) ||
		((target != 0xFF) && ((!(alienInstances[target].flags & ALIEN_FLAG_FALL)) || (!(alienInstances[target].flags & (ALIEN_FLAG_ACTIVATION_PENDING | ALIEN_FLAG_IN_ACTIVE_LIST))))))
	{
		alienInstances[arg0].flags |= ALIEN_FLAG_TARGET_OBJ;
		alienInstances[arg0].targetIndex = target;
		alienInstances[arg0].flags &= ~ALIEN_FLAG_UNKD;
		alienInstances[arg0].unk48 = 0xE0;
		return;
	}
	target = alienInstances[arg0].parentIndex;
	if (alienInstances[target].flags & ALIEN_FLAG_UNKF)
	{
		func_80080B44_8FAF4(arg0, alienInstances[target].targetIndex);
		alienInstances[arg0].targetY = alienInstances[arg0].targetY + 0x64;
		alienInstances[arg0].flags = alienInstances[arg0].flags & ~(ALIEN_FLAG_UNKD | ALIEN_FLAG_TARGET_OBJ);
		alienInstances[arg0].unk48 = 0xE0;
		return;
	}
	{
		s8 unk3D = alienInstances[arg0].unk3D;
		if ((unk3D == -1) || (D_80146688_155638[currentLevel - 1][unk3D].unk0A == 0))
		{
			func_8008D3B0_9C360(arg0);
		}
	}
}

// HCU - player capture
void func_8008D634_9C5E4(u8 arg0)
{
	if (!(D_8004DCA8 & 2) && !(CurrentPlayerVehicle->flags & VEHICLE_FLAG_SHIELDED) && (CurrentPlayerVehicle->typeIndex == VEHICLE_ADAM) && (D_80159300 == 0))
	{
		if (D_80048180 == 1)
		{
			func_8008D4A0_9C450(arg0);
			return;
		}
		D_80048180 = 1;
		D_80048184 = arg0;
		D_8014ECE0 = 0;
		CurrentPlayerVehicle->flags |= 0x1000;
		func_8008D3B0_9C360(arg0);
		alienInstances[arg0].flags |= ALIEN_FLAG_UNKE;
		alienInstances[arg0].unk48 = 0x60;
	}
}

// AI - Human capture/processing logic
// HCU behavior helper
void func_8008D71C_9C6CC(u32 arg0)
{
	s16 target;
	AlienInstance *parent;
	s32 has100000;

	target = alienInstances[arg0].targetIndex;
	alienInstances[arg0].unk2C = 0x4B0 - (alienTypes[alienInstances[arg0].typeIndex].unk51 * 5);
	if (target == 0x100)
	{
		func_8008D634_9C5E4(arg0);
		return;
	}

	if (alienInstances[target].typeIndex == ALIEN_HUMAN)
	{
		if (!(alienInstances[target].flags & ALIEN_FLAG_FALL))
		{
			if (alienInstances[target].unk24 != 3 && alienInstances[target].unk24 != 0x1D && alienInstances[target].unk24 != 4)
			{
				has100000 = alienInstances[target].flags & ALIEN_FLAG_DEAD;
				if (!has100000 && alienInstances[target].unk24 >= 5 && alienInstances[target].unk24 < 0xF)
				{
					D_80048190 -= 1;
				}
				if (alienInstances[target].unk24 == 1)
				{
					func_80137468_146418(target, 0x194);
					alienInstances[target].unk24 = 0x1D;
				}
				else if (((alienInstances[target].unk24 == 0x14) || (alienInstances[target].unk24 == 0xC)) || (alienInstances[target].unk24 == 0xB))
				{
					if (!has100000)
					{
						func_80137468_146418(target, 0x274);
					}
					alienInstances[target].unk24 = 4;
				}
				else
				{
					if (!has100000)
					{
						func_80137468_146418(target, 0x263);
					}
					alienInstances[target].unk24 = 3; // set human to "being carried"
				}
				alienInstances[target].parentIndex = arg0;
				alienInstances[target].unk48 = 0;
				alienInstances[target].flags &= ~ALIEN_FLAG_UNKF;
				alienInstances[arg0].unk24 = target;
				if (0)
				{
				}
				func_8008D3B0_9C360(arg0);  // set target back to parent harvester

				alienInstances[arg0].flags |= ALIEN_FLAG_UNKE;
				alienInstances[arg0].unk48 = 0x60;
			}
		}
	}
	else if ((alienInstances[target].typeIndex == ALIEN_DRONE_KING) && (!(alienInstances[target].flags & (ALIEN_FLAG_DESPAWNING | ALIEN_FLAG_DEAD | ALIEN_FLAG_UNKG))))
	{
		alienInstances[arg0].flags |= ALIEN_FLAG_UNKF;
		alienInstances[target].flags |= ALIEN_FLAG_UNKG;
		alienInstances[arg0].unk48 = 0;
		alienInstances[arg0].unk2C = 0;
		parent = &alienInstances[alienInstances[target].parentIndex];
		*((s8 *)&parent->unk1E) = arg0;
	}
}

// Goliath/"Spyder" behavior - if parent (harvester) dies, set Goliath's parent to FF
// changes Goliath's behavior to attack player instead of buildings etc
s32 func_8008D978_9C928(u8 arg0)
{
	AlienInstance *inst = &alienInstances[arg0];
	u8 unk25 = inst->parentIndex;
	if (unk25 != 0xFF)
	{
		if (alienInstances[unk25].flags & (ALIEN_FLAG_DEAD | ALIEN_FLAG_DESPAWNING))
		{
			if ((*(inst = &alienInstances[alienInstances[unk25].parentIndex])).flags & ALIEN_FLAG_UNKE)
			{
				func_80087AAC_96A5C(arg0);
			}
			alienInstances[arg0].parentIndex = 0xFF;
			return 1;
		}
	}
	return 0;
}

// HCU - captured human/player handling with parent Harvester
void func_8008DA24_9C9D4(u8 arg0)
{
	AlienInstance *target;
	u8 idx;
	AlienInstance *other;
	s32 x;
	s32 y;
	s32 z;
	u8 humanType;

	idx = alienInstances[arg0].parentIndex;
	if (alienInstances[arg0].unk48 != 0)
	{
		func_80128428_1373D8(&alienInstances[idx], 0, 0, -0x32, &x, &y, &z); // HCU targets position 50 units below Harvester's mouth
		alienInstances[arg0].unk2C -= 1;
		if (alienInstances[arg0].unk2C == 0)
		{
			alienInstances[arg0].unk2C = 0x4B0 - (alienTypes[2].unk51 * 5);
			alienInstances[arg0].flags &= ~ALIEN_FLAG_UNKF;
		}
	}
	else
	{
		func_80128504_1374B4(&alienInstances[idx], 0, &x, &y, &z);
		alienInstances[arg0].unk2C += 1;
		other = (AlienInstance *)D_80048180;
		if ((other != 0) && (D_80048184 == arg0))
		{
			D_80157A3C = ((0xF - alienInstances[arg0].unk2C) << 6) / 15;
		}
		if ((alienInstances[arg0].unk2C >= 0x10) || (!(alienInstances[arg0].flags & (ALIEN_FLAG_ACTIVATION_PENDING | ALIEN_FLAG_IN_ACTIVE_LIST))))
		{
			target = &alienInstances[alienInstances[idx].parentIndex];
			alienInstances[idx].unk26 += 1;
			if (alienInstances[arg0].flags & ALIEN_FLAG_UNKE)
			{
				humanType = alienInstances[arg0].unk24;
				if ((other != 0) && (D_80048184 == arg0))
				{
					D_80157A3C = 0;
					func_80006DAC_79AC(0x3C, 0); // calls back to frontend with game over screen if Adam was eaten?
					other = &alienInstances[humanType];
					D_80048184 = idx;
				}
				else
				{
					other = &alienInstances[humanType];
					if (other->flags & ALIEN_FLAG_DEAD)
					{
						alienInstances[idx].flags &= ~ALIEN_FLAG_UNKG;
						RemoveAlien(humanType);
						if (alienInstances[idx].unk24 >= ((u8)D_80048168)) // check harvester's eaten count against the MutantSpawn value
						{
							target->flags |= ALIEN_FLAG_UNKG;
							target->flags |= ALIEN_FLAG_UNKF | ALIEN_FLAG_UNKE;
							func_80087AAC_96A5C(idx); // start harvester's despawn that eventually leads to mutant etc
							alienInstances[idx].unk26 = 4; // set harvester's "current blobs" to 4 so no more spawn?
						}
						if ((other->unk24 == 1) || (other->unk24 == 0x1D))
						{
							u16 random[2];
							random[0] = func_800038E0_44E0();
							random[1] = func_800038E0_44E0();
							CreateSpurtEffect(other->positionX, other->positionY, other->positionZ, (s8)((random[0] % 120) - 0x3C), 0x7F, (s8)((random[1] % 120) - 0x3C), 0x1E, 4, 0x14, (func_800038E0_44E0() % 90) + 0x28, 0, 0xFF, 0, 0xFF);
						}
						else
						{
							func_800E05B4_EF564(other->positionX, other->positionY, other->positionZ, 0xC8);
						}
					}
					else
					{
						target->stage = humanType;
						alienInstances[idx].animCounter = 0;
						other->parentIndex = idx;
						other->unk2C = 0x1E;
						func_80137468_146418(idx, 2);
						if ((other->unk24 == 0x14) || (other->unk24 == 4))
						{
							func_80137468_146418(humanType, 0x274);
						}
						else
						{
							func_80137468_146418(humanType, 0x263);
						}
					}
				}
				alienInstances[idx].waitCounter = 0;
				alienInstances[idx].unk24 += 1; // add one to this Harvester's humans eaten
				if (!(other->flags & ALIEN_FLAG_DEAD))
				{
					if (other->unk24 == 4)
					{
						D_8004816C -= 1;
					}
					IncrementHumanHarvestedCount();
				}
			}
			else
			{
				alienInstances[idx].flags &= ~ALIEN_FLAG_UNKG;
			}
			target->childAlienIndex = 0xFF;
			target->flags &= ~ALIEN_FLAG_UNKD;
			alienInstances[idx].unk2C = 0x32;
			RemoveAlien(arg0);
		}
	}
	alienInstances[arg0].positionX = x;
	alienInstances[arg0].positionZ = z;
}

// HCU behavior check
void func_8008DEF4_9CEA4(u8 arg0)
{
	s32 var_t0;
	s32 sp48;
	s32 sp44;
	s32 sp40;
	s32 pad;
	s32 temp_v0;
	var_t0 = 1;
	alienInstances[arg0].speed = alienInstances[arg0].unk48;

	if (!(alienInstances[arg0].flags & (ALIEN_FLAG_ACTIVATION_PENDING | ALIEN_FLAG_IN_ACTIVE_LIST)))
	{
		var_t0 = 4;
	}
	if (alienInstances[arg0].parentIndex == 0xFF || (alienInstances[arg0].parentIndex != 0xFF && alienInstances[alienInstances[arg0].parentIndex].flags & (ALIEN_FLAG_DESPAWNING | ALIEN_FLAG_DEAD)))
	{
		func_80088760_97710(&alienInstances[arg0]);
	}
	if (alienInstances[arg0].flags & ALIEN_FLAG_UNKF)
	{
		func_8008DA24_9C9D4(arg0);
		return;
	}
	if (!(alienInstances[arg0].flags & (ALIEN_FLAG_UNKG | ALIEN_FLAG_UNKF | ALIEN_FLAG_UNKE | ALIEN_FLAG_UNKD)))
	{
		if (alienInstances[arg0].unk2C != 0)
		{
			alienInstances[arg0].unk2C -= var_t0;
			if (alienInstances[arg0].unk2C <= 0)
			{
				func_8008D3F4_9C3A4(arg0);
			}
		}
	}
	if (alienInstances[arg0].flags & ALIEN_FLAG_UNKD)
	{
		func_80128504_1374B4(&alienInstances[alienInstances[arg0].parentIndex], 0, &sp48, &sp44, &sp40);
		alienInstances[arg0].targetX = sp48;
		alienInstances[arg0].targetZ = sp40;
	}
	if (func_80080840_8F7F0(arg0, var_t0 * 0x10) != 0)
	{
		func_8008D71C_9C6CC(arg0);
		if ((alienInstances[arg0].flags & ALIEN_FLAG_TARGET_PT) && (!(alienInstances[arg0].flags & ALIEN_FLAG_UNKD)))
		{
			temp_v0 = FindActiveBuildingAtTile((s8)(alienInstances[arg0].positionX >> 8), (s8)(alienInstances[arg0].positionZ >> 8));
			if ((temp_v0 != 0xFF) && (!((buildingInstances[temp_v0].packedFlags >> 12) & 1)))
			{
				func_8008D3F4_9C3A4(arg0);
			}
		}
	}
}

// HCU behavior/update - specs.unk4C - used in all levels incl Comet
void func_8008E0D8_9D088(u8 arg0)
{
	func_8008DEF4_9CEA4(arg0);
	if ((arg0 & 0x1C) == (D_80052A8C & 0x1C) && !(alienInstances[arg0].flags & ALIEN_FLAG_UNKE))
	{
		func_8008D4A0_9C450(arg0);
	}
	func_800808F0_8F8A0(arg0, &alienInstances[arg0].direction);
}

// HCU behavior/update specs.unk48 - used in all levels, incl Comet though no HCUs are normally encounterd on Comet
void func_8008E16C_9D11C(u8 arg0)
{

	s32 result;
	func_8008DEF4_9CEA4(arg0);
	func_80137468_146418(arg0, 0xB);
	if (D_80048184 == arg0)
	{
		result = func_8008D0E0_9C090(arg0);
		if (result)
		{
			return;
		}
	}
	if (!(alienInstances[arg0].flags & ALIEN_FLAG_FALL))
	{
		func_800808F0_8F8A0(arg0, &alienInstances[arg0].direction);
	}
	if (((arg0 & 0x1F) == (D_80052A8C & 0x1F)) && (!(alienInstances[arg0].flags & ALIEN_FLAG_UNKE)))
	{
		func_8008D4A0_9C450(arg0);
	}
}

// Mental HCU behavior func reused levels 1-3 - specs.unk48
void func_8008E23C_9D1EC(u8 arg0)
{
	if (!(alienInstances[arg0].flags & ALIEN_FLAG_FALL))
	{
		alienInstances[arg0].speed = 0xE0;
		func_800808F0_8F8A0(arg0, &alienInstances[arg0].direction);
	}
	if (alienInstances[arg0].collisionFlags & 8)
	{
		func_80088760_97710(&alienInstances[arg0]);
	}
}

// Drone/ant behavior helper
s32 func_8008E2B4_9D264(u8 arg0, s16 arg1, s16 arg2)
{
	s16 arr[2];
	arr[0] = arg1;
	arr[1] = arg2;
	return func_80081F18_90EC8(arg0, 2, 3, arr, &D_8013C610_14B5C0);
}

// AI - Check parent flag for player targeting
// behavior/target helper called thru a few different flying enemies
s32 func_8008E30C_9D2BC(u8 arg0, s32 arg1)
{
	u8 unk25 = alienInstances[arg0].parentIndex;

	if (alienInstances[unk25].flags & arg1)
	{
		func_80081BB0_90B60(arg0);
		alienInstances[arg0].flags |= ALIEN_FLAG_TARGET_PT | ALIEN_FLAG_PLAYER;
		alienInstances[arg0].waitCounter = 0xC8;
		return 1;
	}
	if (alienInstances[arg0].waitCounter != 0 && (alienInstances[arg0].flags & ALIEN_FLAG_PLAYER))
	{
		alienInstances[arg0].waitCounter = alienInstances[arg0].waitCounter - 1;
		if (alienInstances[arg0].waitCounter <= 0)
		{
			alienInstances[arg0].flags &= ~(ALIEN_FLAG_TARGET_PT | ALIEN_FLAG_PLAYER);
		}
		return 1;
	}
	return 0;
}

// AI - Check own UNKP flag for player targeting
// only one call, thru unreferenced func_80093164_A2114
s32 func_8008E3E8_9D398(u8 arg0)
{
	AlienInstance *inst = &alienInstances[arg0];
	s32 unk20 = inst->flags;
	if (unk20 & ALIEN_FLAG_HIT_FLASH)
	{
		inst->flags = unk20 | (ALIEN_FLAG_PLAYER | ALIEN_FLAG_TARGET_PT);
		inst->waitCounter = 0xC8;
		return 1;
	}
	if (inst->waitCounter != 0)
	{
		inst->waitCounter -= 1;
		if (inst->waitCounter <= 0)
		{
			inst->flags &= ~ALIEN_FLAG_PLAYER;
		}
		return 1;
	}
	return 0;
}

// AI - Detach from non-harvester parent and re-target
// targeting helper called thru a few different enemies
s32 func_8008E478_9D428(u8 arg0)
{
	u8 new_var;
	new_var = alienInstances[arg0].parentIndex;
	if (((alienInstances[arg0].parentIndex == 0xFF) ||
		 (alienInstances[new_var].typeIndex != ALIEN_DRONE_KING)) ||
		func_8008D978_9C928(arg0))
	{
		func_80081BB0_90B60(arg0);
		alienInstances[arg0].flags |= ALIEN_FLAG_PLAYER | ALIEN_FLAG_TARGET_PT;
		return 1;
	}
	return 0;
}

// AI - Height-adjustment calculation for slopes
// helper called thru several different enemies
s32 func_8008E524_9D4D4(u8 arg0, s32 arg1, u8 arg2)
{
	s16 sp8E;
	s16 sp8C;
	s16 sp8A;
	f32 f26;
	f32 f24;
	AlienInstance *inst;
	u16 heading;
	s16 sp78;
	s16 sp76;
	s16 i;
	u8 typeIndex;
	s16 found;

	found = 0;
	inst = &alienInstances[arg0];
	typeIndex = alienInstances[arg0].typeIndex;

	if (alienInstances[arg0].speed == 0)
	{
		return arg1;
	}

	f26 = (f32)(((f32)sins((u16)(alienInstances[arg0].facing - 0x4000)) / 32768.0) * 256.0);
	f24 = (f32)(((f32)coss((u16)(alienInstances[arg0].facing - 0x4000)) / 32768.0) * -256.0);

	if (alienInstances[arg0].speed < 0)
	{
		f26 = -f26;
		f24 = -f24;
	}

	switch ((s16)(D_80052A8C % 3U))
	{
	case 0:
		i = sins(alienInstances[arg0].facing);
		heading = alienInstances[arg0].facing;
		sp78 = (((f32)i / 32768.0) * alienTypes[typeIndex].shadowWidth * 2 +
						  inst->positionX);
		sp76 = (inst->positionZ - (((f32)coss(heading) / 32768.0) * alienTypes[typeIndex].shadowWidth * 2));
		break;

	case 1:
		sp78 = alienInstances[arg0].positionX;
		sp76 = alienInstances[arg0].positionZ;
		break;

	case 2:
		i = sins(alienInstances[arg0].facing);
		heading = alienInstances[arg0].facing;
		sp78 = (inst->positionX - (((f32)i / 32768.0) * alienTypes[typeIndex].shadowWidth * 2));
		sp76 = (((f32)coss(heading) / 32768.0) * alienTypes[typeIndex].shadowWidth * 2 +
						  inst->positionZ);
		break;
	}

	for (i = (s16)arg2; i >= 0; i--)
	{
		func_8011E6FC_12D6AC((sp78 - (f26 * i)), (sp76 - (f24 * i)), &sp8C);
		if (sp8C < waterLevel)
		{
			sp8C = (s16)waterLevel;
		}

		if (i == 0)
		{
			sp8E = sp8C;
		}

		if (sp8C < CurrentPlayerVehicle->positionY)
		{
			sp8C = CurrentPlayerVehicle->positionY;
		}

		if (alienInstances[arg0].positionY < (sp8C + arg1))
		{
			found = 1;
			sp8A = sp8C;
		}
	}

	if (found)
	{
		return (sp8A - sp8E) + arg1;
	}

	return (sp8C - sp8E) + arg1;
}

// AI - Vertical velocity/gravity update
// helper called thru several different flying enemies
void func_8008E978_9D928(u8 arg0, s32 arg1)
{
	s32 sp2C;
	s16 sp2A;
	s32 sp24;

	sp24 = 0;
	func_8011E6FC_12D6AC(alienInstances[arg0].positionX, alienInstances[arg0].positionZ, &sp2A);

	if (sp2A < waterLevel)
	{
		sp2A = (s16)waterLevel;
	}
	arg1 += sp2A;
	if (alienInstances[arg0].flags & ALIEN_FLAG_PLAYER)
	{
		sp24 = CurrentPlayerVehicle->flags & VEHICLE_FLAG_AIRBORNE;
		if (sp24 && (waterLevel >= CurrentPlayerVehicle->positionY))
		{
			sp24 = 0;
		}
	}
	if (sp24)
	{
		arg1 = CurrentPlayerVehicle->positionY;
	}
	if (alienInstances[arg0].positionY < arg1)
	{
		alienInstances[arg0].pitch -= 0x1F4;
	}
	if (arg1 < alienInstances[arg0].positionY)
	{
		alienInstances[arg0].pitch += 0x1F4;
	}
	alienInstances[arg0].pitch *= 0.9;
	sp2C = -alienInstances[arg0].speed < alienInstances[arg0].speed ? alienInstances[arg0].speed : -alienInstances[arg0].speed;
	if (sp2C < 0x301)
	{
		sp2C = 0x300;
	}
	alienInstances[arg0].velocityY = -((s16)(((f32)sins(alienInstances[arg0].pitch) / 32768.0) * sp2C));
}

// AI - Gravity with type-driven height offset
// helper called thru several different enemies
void func_8008EB20_9DAD0(u8 arg0, s32 arg1, s32 arg2)
{
	s32 temp2;
	s32 pad;
	s16 sp46;
	s16 typeIndex;
	s32 sp24;
	f64 factor;

	typeIndex = alienInstances[arg0].typeIndex;
	sp24 = 0;
	func_8011E6FC_12D6AC(alienInstances[arg0].positionX, alienInstances[arg0].positionZ, &sp46);
	if (alienInstances[arg0].flags & ALIEN_FLAG_PLAYER)
	{
		sp24 = CurrentPlayerVehicle->flags & VEHICLE_FLAG_AIRBORNE;
		if (sp24 && (waterLevel >= CurrentPlayerVehicle->positionY))
		{
			sp24 = 0;
		}
	}
	if (alienTypes[typeIndex].flags & 0x10000000)
	{
		if (sp46 >= waterLevel)
		{
			sp46 = waterLevel - 0x64;
		}
	}
	else if (sp46 < waterLevel)
	{
		sp46 = waterLevel;
	}
	if (sp24)
	{
		arg1 = CurrentPlayerVehicle->positionY + 0xC8;
	}
	else
	{
		arg1 += sp46;
	}
	if (alienInstances[arg0].positionY < arg1)
	{
		factor = (((arg1 - alienInstances[arg0].positionY) / 160) > 1.0) ? (1.0) : ((arg1 - alienInstances[arg0].positionY) / 160);
		alienInstances[arg0].pitch = alienInstances[arg0].pitch - (arg2 * factor);
	}
	if (arg1 < alienInstances[arg0].positionY)
	{
		factor = (((alienInstances[arg0].positionY - arg1) / 160) > 1.0) ? (1.0) : ((alienInstances[arg0].positionY - arg1) / 160);
		alienInstances[arg0].pitch = alienInstances[arg0].pitch + (arg2 * factor);
	}
	alienInstances[arg0].pitch *= 0.9;
	temp2 = -alienInstances[arg0].speed < alienInstances[arg0].speed ? alienInstances[arg0].speed : -alienInstances[arg0].speed;
	if (temp2 < 0x101)
	{
		temp2 = 0x100;
	}
	alienInstances[arg0].velocityY = -((s16)((((f32)sins(alienInstances[arg0].pitch)) / 32768.0) * temp2));
}

// AI - Apply gravity using type height offset
// helper called thru several different flying enemies
void func_8008EDFC_9DDAC(u8 arg0)
{
	func_8008E978_9D928(arg0, alienTypes[alienInstances[arg0].typeIndex].bodyHeight);
}

// AI - Attach decals to alien path nodes
// build body with nodes (wings?) called by several different flying enemies incl Siberia boss
void func_8008EE5C_9DE0C(u8 arg0, s16 arg1, s16 arg2)
{
	func_80081E5C_90E0C(arg1);
	func_80081E5C_90E0C(arg2);
	if (D_8014DD50[arg1].unkE == 0)
	{
		func_80081C84_90C34(arg1, &D_8013C618_14B5C8[alienInstances[arg0].secondaryAnimCounter]);
		func_80081C84_90C34(arg2, &D_8013C638_14B5E8[alienInstances[arg0].secondaryAnimCounter]);
		alienInstances[arg0].secondaryAnimCounter++;
		alienInstances[arg0].secondaryAnimCounter &= 1;
	}
}

// AI - Create single decal at first path node
// called by several different flying type enemies
void func_8008EF1C_9DECC(u8 arg0)
{
	s8 tmp = D_8014DD50[alienInstances[arg0].rootJointIndex].unkC;
	func_8008EE5C_9DE0C(arg0, tmp, D_8014DD50[tmp].unkD);
}

// AI - Create chain of 4 decals on path nodes
// unreferenced - extremely similar to the func two above this one - may have helped build a flying enemy?
void func_8008EF7C_9DF2C(u8 arg0)
{
	s16 sp2E;
	s16 sp2C;
	s16 sp2A;
	s16 sp28;

	sp2E = D_8014DD50[alienInstances[arg0].rootJointIndex].unkC;
	sp2C = D_8014DD50[sp2E].unkD;
	sp2A = D_8014DD50[sp2C].unkD;
	sp28 = D_8014DD50[sp2A].unkD;
	func_80081E5C_90E0C(sp2E);
	func_80081E5C_90E0C(sp2C);
	func_80081E5C_90E0C(sp2A);
	func_80081E5C_90E0C(sp28);
	if (D_8014DD50[sp2E].unkE == 0)
	{
		func_80081C84_90C34((u8)sp2E, &D_8013C658_14B608[alienInstances[arg0].secondaryAnimCounter]);
		func_80081C84_90C34((u8)sp2C, &D_8013C678_14B628[alienInstances[arg0].secondaryAnimCounter]);
		func_80081C84_90C34((u8)sp2A, &D_8013C698_14B648[alienInstances[arg0].secondaryAnimCounter]);
		func_80081C84_90C34((u8)sp28, &D_8013C6B8_14B668[alienInstances[arg0].secondaryAnimCounter]);
		alienInstances[arg0].secondaryAnimCounter++;
		alienInstances[arg0].secondaryAnimCounter &= 1;
	}
}

// Scout (flying mosquito bug type 0x03, also 0x0D and 0x22 in Siberia) movement/state machine
void func_8008F0BC_9E06C(u8 arg0, s32 arg1)
{
	u8 buildingId;
	u8 parentId;
	s8 otherType;
	u8 alienType;
	s16 targetSpeed;
	s32 flags;
	s32 distX;
	s32 distZ;
	s32 step;
	Unk80146688 *zone;

	alienType = alienInstances[arg0].typeIndex;
	targetSpeed = alienTypes[alienType].defaultSpeed;
	step = 1;

	func_80137468_146418(arg0, 7);

	if (!(alienInstances[arg0].flags & (ALIEN_FLAG_ACTIVATION_PENDING | ALIEN_FLAG_IN_ACTIVE_LIST)))
	{
		step = 4;
	}

	if (alienInstances[arg0].unk2C > 0)
	{
		alienInstances[arg0].unk2C = alienInstances[arg0].unk2C - step;
	}

	if ((func_8008E478_9D428(arg0) == 0) && (func_8008E30C_9D2BC(arg0, 0x80000000) == 0) && !(alienInstances[arg0].flags & (ALIEN_FLAG_TARGET_PT | ALIEN_FLAG_TARGET_OBJ)))
	{
		if (arg1 != 0)
		{
			buildingId = func_8011B6C0_12A670(alienInstances[arg0].positionX, alienInstances[arg0].positionZ, alienTypes[alienInstances[arg0].typeIndex].unk51 / 15, 1, 0x100C);
			if (buildingId != 0xFF)
			{
				parentId = alienInstances[arg0].parentIndex;
				otherType = alienInstances[parentId].unk3D;
				if ((otherType == -1) || (otherType == (s8)buildingInstances[buildingId].civilianZoneIndex))
				{
					if (alienInstances[arg0].targetIndex != buildingId)
					{
						func_800ACF9C_BBF4C(buildingId);
					}

					func_80080B44_8FAF4(arg0, buildingId);
					alienInstances[arg0].targetY += buildingTypes[buildingInstances[buildingId].buildingType].height + 0x64;
					alienInstances[arg0].flags &= ~(ALIEN_FLAG_UNKH | ALIEN_FLAG_CIRCLING);

					func_80080B44_8FAF4(parentId, buildingId);
					alienInstances[parentId].waitCounter = 0;
					alienInstances[parentId].targetY += 0xC8;
					alienInstances[parentId].flags |= ALIEN_FLAG_UNKE;
				}
			}
		}

		flags = alienInstances[arg0].flags;
	}
	else
	{
		flags = alienInstances[arg0].flags;
		if ((flags & (ALIEN_FLAG_PLAYER | ALIEN_FLAG_UNKF)) && (flags & (ALIEN_FLAG_ACTIVATION_PENDING | ALIEN_FLAG_IN_ACTIVE_LIST)))
		{
			distX = alienInstances[arg0].positionX - alienInstances[arg0].targetX;
			distZ = alienInstances[arg0].positionZ - alienInstances[arg0].targetZ;
			distZ = MAX(MAX(distX, -distX), MAX(distZ, -distZ));

			if (distZ < 0x23A)
			{
				targetSpeed = -0x180;
			}
			else if (distZ >= 0x259)
			{
				targetSpeed = 0x180;
			}
			else
			{
				targetSpeed = 0;
			}

			func_80087720_966D0(arg0, distZ);
			flags = alienInstances[arg0].flags;
		}
		else
		{
			func_8009170C_A06BC(arg0);
			targetSpeed = 0x180;
			flags = alienInstances[arg0].flags;
		}
	}

	if ((flags & 0x800) && (arg1 != 0) && (alienInstances[arg0].unk3D != -1))
	{
		zone = &D_80146688_155638[currentLevel - 1][alienInstances[arg0].unk3D];

		distX = (alienInstances[arg0].positionX >> 8) - zone->unk0;
		distZ = (alienInstances[arg0].positionZ >> 8) - zone->unk1;
		distZ = MAX(MAX(distX, -distX), MAX(distZ, -distZ));

		if ((zone->unk2 + 6) < distZ)
		{
			if (1)
			{
				alienInstances[arg0].flags = flags | (ALIEN_FLAG_UNKE | ALIEN_FLAG_TARGET_OBJ);
			}
			alienInstances[arg0].flags &= ~ALIEN_FLAG_CIRCLING;
			flags = alienInstances[arg0].flags;
			alienInstances[arg0].targetIndex = alienInstances[arg0].parentIndex;
		}
	}
	else if ((flags & 0x2000) && (arg1 != 0))
	{
		distX = (alienInstances[arg0].positionX - alienInstances[alienInstances[arg0].parentIndex].positionX) >> 8;
		distZ = (alienInstances[arg0].positionZ - alienInstances[alienInstances[arg0].parentIndex].positionZ) >> 8;
		distZ = MAX(MAX(distX, -distX), MAX(distZ, -distZ));

		if (distZ < 2)
		{
			alienInstances[arg0].flags = flags & ~0x2020;
			alienInstances[arg0].targetIndex = alienInstances[arg0].parentIndex;
		}
	}

	flags = alienInstances[arg0].flags;
	if (flags & 0x4000)
	{
		if (flags & 0x08000000)
		{
			alienInstances[arg0].flags = flags & ~ALIEN_FLAG_UNKF;
		}

		alienInstances[arg0].waitCounter--;
		if (alienInstances[arg0].waitCounter <= 0)
		{
			alienInstances[arg0].flags &= ~(ALIEN_FLAG_UNKF | ALIEN_FLAG_TARGET_OBJ);
		}
	}

	if (targetSpeed >= alienInstances[arg0].speed)
	{
		alienInstances[arg0].speed += alienTypes[alienType].acceleration * step;
	}

	if (targetSpeed < alienInstances[arg0].speed)
	{
		alienInstances[arg0].speed -= alienTypes[alienType].acceleration * step;
	}
}

// Scout (flying mosquito bug type 0x03, also 0x0D and 0x22 in Siberia) behavior/targeting helper
void func_8008F6C0_9E670(u8 arg0)
{
	u8 temp_a0;
	u8 temp_a1;
	s16 temp_v0;
	if (!(alienInstances[alienInstances[arg0].parentIndex].flags & (ALIEN_FLAG_UNKE | ALIEN_FLAG_UNKF)))
	{
		alienInstances[arg0].flags = alienInstances[arg0].flags & (~ALIEN_FLAG_TARGET_PT);
		alienInstances[arg0].flags = ((0, alienInstances[arg0].flags)) | ALIEN_FLAG_CIRCLING;
		alienInstances[arg0].targetX = alienInstances[alienInstances[arg0].parentIndex].positionX;
		alienInstances[arg0].targetZ = alienInstances[alienInstances[arg0].parentIndex].positionZ;
		alienInstances[arg0].targetY = alienInstances[alienInstances[arg0].parentIndex].positionY + 0x12C;
		return;
	}
	if (!alienInstances[arg0].parentIndex)
	{
	}
	temp_v0 = func_80082394_91344(alienInstances[arg0].positionX, alienInstances[arg0].positionZ, 3);
	if ((temp_v0 < 0xFF) && (!(alienInstances[temp_v0].flags & ALIEN_FLAG_UNKF)))
	{
		alienInstances[arg0].targetIndex = temp_v0;
		alienInstances[arg0].flags |= ALIEN_FLAG_UNKF | ALIEN_FLAG_TARGET_OBJ;
		alienInstances[arg0].waitCounter = 0xC8;
	}
	temp_a1 = (u8)alienInstances[alienInstances[arg0].parentIndex].targetIndex;
	func_80080B44_8FAF4(arg0, temp_a1);
	alienInstances[arg0].targetY = buildingTypes[buildingInstances[temp_a1].buildingType].height + alienInstances[arg0].targetY + 0x64;
}

// Scout (flying mosquito bug type 0x03, also 0x0D and 0x22 in Siberia) behavior specs.unk4C
void func_8008F818_9E7C8(u8 arg0)
{
	AlienInstance *ai = &alienInstances[arg0];
	s32 moved = 0;
	if (ai->previousX >> 8 != ai->positionX >> 8 || ai->previousZ >> 8 != ai->positionZ >> 8)
	{
		moved = 1;
	}
	func_8008F0BC_9E06C(arg0, moved);
	func_800808F0_8F8A0(arg0, &ai->direction);
	if (moved && !(ai->flags & (ALIEN_FLAG_UNKE | ALIEN_FLAG_CIRCLING)))
	{
		func_8008F6C0_9E670(arg0);
	}
}

// helper called thru Scout behavior
void func_8008F8D4_9E884(u8 arg0, s16 arg1)
{
	s16 sp2C[2];
	s8 var_a3;
	if (alienInstances[arg0].flags & ALIEN_FLAG_UNKG)
	{
		sp2C[0] = arg1;
		sp2C[1] = D_8014DD50[arg1].unkC;
		var_a3 = func_80081F18_90EC8(arg0, 2, 3, sp2C, D_8013C738_14B6E8);
		if ((u32)var_a3 == 2)
		{
			alienInstances[arg0].unk1E = 0;
			if (func_80087188_96138(arg0, 0, 0x22) != 0)
			{
				if (currentLevel == LEVEL_GREECE)
				{
					alienInstances[arg0].unk1E = 0xF;
				}
				else
				{
					alienInstances[arg0].unk1E = 5;
				}
			}
		}
		if (var_a3 == 3)
		{
			alienInstances[arg0].flags &= ~ALIEN_FLAG_UNKG;
		}
	}
}

// Scout (flying mosquito bug type 0x03, also 0x0D and 0x22 in Siberia) behavior specs.unk48
void func_8008F9E4_9E994(u8 arg0)
{
	s8 node1;
	s8 node2;
	s8 node3;
	s8 node4;
	s32 tmpB;
	s16 sp36;
	s32 pad30;
	s32 moved = 0;
	s16 tmpA;
	s32 sp24;

	if (((alienInstances[arg0].positionX >> 8) != (alienInstances[arg0].previousX >> 8)) || ((alienInstances[arg0].positionZ >> 8) != (alienInstances[arg0].previousZ >> 8)))
	{
		moved = 1;
	}

	func_8008F0BC_9E06C(arg0, moved);

	if (alienInstances[arg0].flags & ALIEN_FLAG_UNKD)
	{
		node1 = D_8014DD50[alienInstances[arg0].rootJointIndex].unkC;
		node2 = D_8014DD50[node1].unkD;
		node3 = D_8014DD50[node2].unkD;
		node4 = D_8014DD50[node3].unkD;
		sp36 = D_8014DD50[node4].unkD;
		tmpA = alienInstances[arg0].pitch;
		tmpB = tmpA;

		if (alienInstances[arg0].flags & ALIEN_FLAG_PLAYER)
		{
			sp24 = 0x12C;
		}
		else
		{
			sp24 = alienTypes[alienInstances[arg0].typeIndex].bodyHeight;
		}

		if ((tmpB >= alienInstances[arg0].pitch) || (alienInstances[arg0].collisionFlags & 1))
		{
			if (!(alienInstances[arg0].flags & ALIEN_FLAG_UNKG))
			{
				alienInstances[arg0].flags |= ALIEN_FLAG_UNKG;
				alienInstances[arg0].flags &= ~ALIEN_FLAG_UNKD;
				alienInstances[arg0].animCounter = 0;
			}
		}

		func_8008F8D4_9E884(arg0, sp36);
	}
	else
	{
		sp24 = alienTypes[alienInstances[arg0].typeIndex].bodyHeight;
		if (alienInstances[arg0].flags & (ALIEN_FLAG_PLAYER | ALIEN_FLAG_UNKF))
		{
			if (alienInstances[arg0].unk1E != 0)
			{
				alienInstances[arg0].unk1E -= 1;
			}
			else if (func_800850DC_9408C(arg0, 0x400) != 0)
			{
			alienInstances[arg0].flags |= ALIEN_FLAG_UNKD;
			}
		}
		else if (moved && !(alienInstances[arg0].flags & (ALIEN_FLAG_UNKE | ALIEN_FLAG_CIRCLING)))
		{
			func_8008F6C0_9E670(arg0);
		}
	}

	func_800808F0_8F8A0(arg0, &alienInstances[arg0].roll);
	alienInstances[arg0].roll = alienInstances[arg0].roll * 0.9;
	alienInstances[arg0].direction += alienInstances[arg0].roll / 8;
	tmpB = func_8008E524_9D4D4(arg0, sp24, 2);
	func_8008E978_9D928(arg0, tmpB);
	func_8008EF1C_9DECC(arg0);
}

// only call is from unreferenced func_8008FD0C_9ECBC below this; unused Mental HCU enemy splitting itself in two
u8 func_8008FC78_9EC28(u8 arg0)
{
	u8 result = func_8007956C_8851C(0x20) & 0xFF; // spawn type 0x20 - unused Mental HCU
	if (result != 0xFF)
	{
		AlienInstance *newInst = &alienInstances[result];
		AlienInstance *srcInst = &alienInstances[arg0];
		newInst->speed = 0xE0;
		newInst->positionX = srcInst->positionX;
		newInst->positionZ = srcInst->positionZ;
		if (currentLevel < LEVEL_AMERICA)
		{
			newInst->unk26 = 1;
		}
	}
	return result;
}

// AI - Spawn two aliens in opposite directions
// unreferenced - seems to be unused Mental HCU enemy splitting into two
void func_8008FD0C_9ECBC(u8 arg0)
{
	u8 sp1F;
	u8 temp_v0;
	AlienInstance *v1;

	sp1F = func_8008FC78_9EC28(arg0);
	temp_v0 = func_8008FC78_9EC28(arg0);

	if (sp1F != 0xFF)
	{
		v1 = &alienInstances[sp1F];
		v1->speed = 0x380;
		v1->unk26 = alienInstances[arg0].unk26 + 1;
		v1->flags |= ALIEN_FLAG_FALL;
		v1->velocityY = 0x320;
		v1->facing = alienInstances[arg0].facing;
		v1->direction = alienInstances[arg0].facing + 0x4000;
	}
	if (temp_v0 != 0xFF)
	{
		v1 = &alienInstances[temp_v0];
		v1->speed = 0x380;
		v1->unk26 = alienInstances[arg0].unk26 + 1;
		v1->flags |= ALIEN_FLAG_FALL;
		v1->velocityY = 0x320;
		v1->facing = alienInstances[arg0].facing;
		v1->direction = alienInstances[arg0].facing - 0x4000;
	}
}

// Harvester behavior helper
s32 func_8008FE18_9EDC8(u8 arg0)
{
	u8 sp4F;
	s32 res;
	s32 sp44;
	s32 sp40;
	s32 sp3C;

	sp4F = func_8007956C_8851C(2);
	if (sp4F != 0xFF)
	{
		func_80128428_1373D8(&alienInstances[arg0], 0, 0, -0x32, &sp44, &sp40, &sp3C);
		alienInstances[sp4F].positionX = sp44;
		alienInstances[sp4F].positionZ = sp3C;
		alienInstances[sp4F].unk48 = 0xE0;
		alienInstances[sp4F].targetIndex = arg0;
		alienInstances[sp4F].parentIndex = arg0;
		alienInstances[sp4F].unk3D = alienInstances[arg0].unk3D;
		alienInstances[sp4F].flags |= ALIEN_FLAG_UNKF;
		alienInstances[sp4F].unk2C = 0x10;
		if (!(alienInstances[arg0].flags & ALIEN_FLAG_UNKF))
		{
			res = func_80082394_91344(alienInstances[arg0].positionX, alienInstances[arg0].positionZ, 8);
			if (res != 0xFF)
			{
				alienInstances[sp4F].targetIndex = res;
				alienInstances[sp4F].flags |= ALIEN_FLAG_TARGET_OBJ;
				alienInstances[sp4F].unk48 = 0xE0;
			}
		}
		return 1;
	}
	return 0;
}

// called thru human behaviors case 3 when human is carried by HCU - animation/position helper?
void func_8008FF54_9EF04(u8 arg0, s32 *arg1, s32 *arg2, s32 *arg3)
{
	s16 root;
	s16 child;
	s32 angle;
	s32 x;
	s32 y;
	s32 z;

	root = alienInstances[arg0].rootJointIndex;
	child = D_8014DD50[root].unkC;
	x = D_8014DD50[root].unk0 + D_8014DD50[child].unk0;
	y = D_8014DD50[root].unk2 + D_8014DD50[child].unk2;
	z = D_8014DD50[root].unk4 + D_8014DD50[child].unk4;
	angle = D_8014DD50[child].unkA;

	y += ((-50.0 * ((f32)coss(angle) / 32768.0)) - (65.0 * ((f32)sins(angle) / 32768.0)));

	z += ((-50.0 * ((f32)sins(angle) / 32768.0)) + (65.0 * ((f32)coss(angle) / 32768.0)));

	func_80128428_1373D8(&alienInstances[arg0], (s16)x, (s16)y, (s16)z, arg1, arg2, arg3);
}

// Harvester behavior helper
void func_8009012C_9F0DC(u32 arg0)
{
	s32 radius;
	s32 pad68;
	u32 parentFlags;
	u8 typeIdx;
	s32 step;
	s16 targetSpeed;
	s32 dz;
	s16 parentNode;
	s8 pathResult;
	s16 pathNodes[3];
	s32 dx;
	AlienInstance *parent;
	s16 target;
	parentFlags = alienInstances[arg0].flags;
	parentNode = alienInstances[arg0].rootJointIndex;
	typeIdx = alienInstances[arg0].typeIndex;
	step = 1;
	targetSpeed = 0;
	if (!(alienInstances[arg0].flags & 0x600))
	{
		step = 4;
	}

	parent = &alienInstances[alienInstances[arg0].parentIndex];
	if ((alienInstances[arg0].waitCounter >= 0xBB9) && !(alienInstances[arg0].flags & 0x8000))
	{
		parent->flags |= ALIEN_FLAG_UNKE;
		func_80087AAC_96A5C(arg0);
	}

	alienInstances[arg0].waitCounter += step;
	if (!(alienInstances[arg0].flags & ALIEN_FLAG_UNKG))
	{
		if (func_800808F0_8F8A0(arg0, &alienInstances[arg0].direction) != 0)
		{
			return;
		}
	}

	if (alienInstances[arg0].unk2C > 0)
	{
		alienInstances[arg0].unk2C -= step;
	}

	if ((parentFlags & 0x100) && !(parentFlags & 0x4000))
	{
		targetSpeed = alienTypes[typeIdx].defaultSpeed;
		dx = alienInstances[arg0].positionX - alienInstances[arg0].targetX;
		dz = alienInstances[arg0].positionZ - alienInstances[arg0].targetZ;


		if (parentFlags & 0x2000)
		{
			radius = (((0xC8 - alienTypes[typeIdx].unk51) / 30) + 3) << 8;
		}
		else
		{
			radius = 0x300;
		}

		if (!(alienInstances[arg0].flags & (ALIEN_FLAG_ACTIVATION_PENDING | ALIEN_FLAG_IN_ACTIVE_LIST)) || (((dx * dx) + (dz * dz)) < (radius * radius)) || (alienInstances[arg0].collisionFlags & 1))
		{
			alienInstances[arg0].flags &= ~ALIEN_FLAG_TARGET_PT;
			if (parentFlags & 0x2000)
			{
				alienInstances[arg0].flags |= ALIEN_FLAG_UNKF;
			}
			else
			{
				parent->flags |= ALIEN_FLAG_UNKD;
			}
			alienInstances[arg0].waitCounter = 0;
		}
	}
	else
	{
		if (alienInstances[arg0].collisionFlags & 1)
		{
			targetSpeed = alienTypes[typeIdx].defaultSpeed;
		}
		else if (!(alienInstances[arg0].flags & (ALIEN_FLAG_UNKF | ALIEN_FLAG_TARGET_PT)) && !(parent->flags & ALIEN_FLAG_UNKD) && (alienInstances[arg0].unk26 > 0))
		{
			target = func_80082394_91344(alienInstances[arg0].positionX, alienInstances[arg0].positionZ, 8);
			if (target < 0xFF)
			{
				osSyncPrintf("nearest human %d @ %d,%d\n", target, alienInstances[target].positionX, alienInstances[target].positionZ);
				alienInstances[arg0].targetX = alienInstances[target].positionX;
				alienInstances[arg0].targetY = alienInstances[target].positionY;
				alienInstances[arg0].targetZ = alienInstances[target].positionZ;
				alienInstances[arg0].flags |= ALIEN_FLAG_TARGET_PT;
				targetSpeed = alienTypes[typeIdx].defaultSpeed;
			}
		}
	}

	if (!(alienInstances[arg0].flags & ALIEN_FLAG_UNKG) && (alienInstances[arg0].flags & (ALIEN_FLAG_ACTIVATION_PENDING | ALIEN_FLAG_IN_ACTIVE_LIST)))
	{
		if (alienInstances[arg0].speed < targetSpeed)
		{
			alienInstances[arg0].speed += alienTypes[typeIdx].acceleration * step;
		}
		else if (targetSpeed < alienInstances[arg0].speed)
		{
			alienInstances[arg0].speed -= alienTypes[typeIdx].acceleration * step;
		}
	}

	if (((parentFlags & 0x4000) || (parent->flags & ALIEN_FLAG_UNKD)) && (alienInstances[arg0].unk26 > 0) && (alienInstances[arg0].unk2C <= 0))
	{
		if (!(alienInstances[arg0].flags & ALIEN_FLAG_UNKG) && ((alienInstances[arg0].speed >> 5) == 0))
		{
			alienInstances[arg0].unk2C = 0x32;
			if (alienInstances[arg0].flags & (ALIEN_FLAG_ACTIVATION_PENDING | ALIEN_FLAG_IN_ACTIVE_LIST))
			{
				alienInstances[arg0].flags |= ALIEN_FLAG_UNKG;
				alienInstances[arg0].animCounter = 0;
			}
			else if (func_8008FE18_9EDC8(arg0) != 0)
			{
				alienInstances[arg0].unk26 -= 1;
			}
		}
	}

	if (alienInstances[arg0].flags & ALIEN_FLAG_UNKG)
	{
		if (parent->stage != 0xFF)
		{
			if (alienInstances[arg0].flags & (ALIEN_FLAG_ACTIVATION_PENDING | ALIEN_FLAG_IN_ACTIVE_LIST))
			{
				pathNodes[0] = D_8014DD50[parentNode].unkC;
				pathNodes[1] = D_8014DD50[pathNodes[0]].unkC;
				pathNodes[2] = D_8014DD50[pathNodes[1]].unkD;
				pathResult = func_80081F18_90EC8(arg0, 3, 8, pathNodes, D_8013C9D0_14B980);
			}

			if (!(alienInstances[arg0].flags & (ALIEN_FLAG_ACTIVATION_PENDING | ALIEN_FLAG_IN_ACTIVE_LIST)) || (pathResult == 8))
			{
				alienInstances[arg0].flags &= ~ALIEN_FLAG_UNKG;
				RemoveAlien(parent->stage);
				parent->stage = 0xFF;
				if (alienInstances[arg0].unk24 >= (u8)D_80048168)
				{
					parent->flags |= ALIEN_FLAG_UNKG;
					parent->flags |= (ALIEN_FLAG_UNKF | ALIEN_FLAG_UNKE);
					func_80087AAC_96A5C(arg0);
					alienInstances[arg0].unk26 = 4;
				}
			}
		}
		else if (parent->childAlienIndex == 0xFF)
		{
			if (alienInstances[arg0].flags & (ALIEN_FLAG_ACTIVATION_PENDING | ALIEN_FLAG_IN_ACTIVE_LIST))
			{
				pathNodes[0] = parentNode;
				pathNodes[1] = D_8014DD50[parentNode].unkC;
				pathResult = func_80081F18_90EC8(arg0, 2, 3, pathNodes, D_8013C7A0_14B750);
				if (pathResult == 1)
				{
					func_80137468_146418(arg0, 1);
					if (func_8008FE18_9EDC8(arg0) != 0)
					{
						alienInstances[arg0].unk26 -= 1;
					}
				}
				if (pathResult == 3)
				{
					alienInstances[arg0].flags &= ~ALIEN_FLAG_UNKG;
				}
			}
			else
			{
				alienInstances[arg0].flags &= ~ALIEN_FLAG_UNKG;
				if (func_8008FE18_9EDC8(arg0) != 0)
				{
					alienInstances[arg0].unk26 -= 1;
				}
			}
		}
	}
	else if ((parentFlags & 0x1000) && (alienInstances[arg0].unk2C <= 0))
	{
		alienInstances[arg0].flags &= ~(ALIEN_FLAG_UNKG | ALIEN_FLAG_UNKF | ALIEN_FLAG_UNKE | ALIEN_FLAG_UNKD);
	}
	if (((parentFlags & 0x2000) && ((buildingInstances[alienInstances[arg0].targetIndex].packedFlags >> 12) & 4)) ||
	!((buildingInstances[alienInstances[arg0].targetIndex].packedFlags >> 12) & 1))
	{
		alienInstances[arg0].flags &= ~(ALIEN_FLAG_UNKF | ALIEN_FLAG_UNKE);
	}
}

// Harvester/"Drone King" behavior.updates specs.unkC levels 1-4
void func_800908C4_9F874(u8 arg0)
{
	AlienInstance *inst = &alienInstances[alienInstances[arg0].parentIndex];
	s32 unk10 = inst->harvesterHitTimer;
	if (unk10 <= 0)
	{
		func_8009012C_9F0DC(arg0);
		return;
	}
	inst->flags &= ~(ALIEN_FLAG_UNKH | ALIEN_FLAG_FOLLOWER_SLOT);
	inst->harvesterHitTimer = unk10 - 1;
}

// AI - Spawn spark/particle at a path node
// not sure if AI description is accurate but called from about 10 other places
void func_80090948_9F8F8(s16 arg0, u16 arg1)
{
	Unk8014DD50 sp20 = D_8013C9DC_14B98C;
	func_80081E5C_90E0C(arg0);
	if (D_8014DD50[arg0].unkE == 0)
	{
		sp20.unk6 = (s16)((func_800038E0_44E0() * arg1) / 0x10000) - (arg1 / 2);
		sp20.unk8 = (s16)((func_800038E0_44E0() * arg1) / 0x10000) - (arg1 / 2);
		sp20.unkA = (s16)((func_800038E0_44E0() * arg1) / 0x10000) - (arg1 / 2);
		func_80081C84_90C34(arg0, &sp20);
	}
}

// AI - Conditional spark effect based on speed
// not sure if AI description is accurate, but this is called from 30ish different enemy behavior funcs
void func_80090A6C_9FA1C(u8 arg0, s16 arg1, u16 arg2)
{
	Unk8014DD50 sp28;
	s32 var_v0;
	s32 var_v1;
	sp28 = D_8013C9EC_14B99C;
	var_v0 = alienInstances[arg0].desiredDirection;
	var_v1 = alienInstances[arg0].direction;
	if (var_v0 >= 0x8001)
	{
		var_v0 = 0xFFFF - var_v0;
	}
	if (var_v1 >= 0x8001)
	{
		var_v1 = 0xFFFF - var_v1;
	}
	if ((((alienInstances[arg0].speed > 0) || (var_v0 >= (var_v1 + 0x3E8))) || ((var_v1 - 0x3E8) >= var_v0)) && (alienInstances[arg0].flags & (ALIEN_FLAG_TARGET_PT | ALIEN_FLAG_TARGET_VEHICLE | ALIEN_FLAG_TARGET_OBJ)))
	{
		func_80081E5C_90E0C(arg1);
		if (D_8014DD50[arg1].unkE == 0)
		{
			sp28.unk6 = (s16)((func_800038E0_44E0() * arg2) / 0x10000) - (arg2 / 2);
			sp28.unk8 = (s16)((func_800038E0_44E0() * arg2) / 0x10000) - (arg2 / 2);
			sp28.unkA = (s16)((func_800038E0_44E0() * arg2) / 0x10000) - (arg2 / 2);
			func_80081C84_90C34((u8)arg1, &sp28);
		}
	}
}

// Harvester behavior helper
void func_80090C14_9FBC4(u8 arg0)
{
	s16 playerAngle;
	s16 targetAngle;
	s32 diffX;
	s32 diffZ;

	diffX = alienInstances[arg0].targetX - alienInstances[arg0].positionX;
	diffZ = alienInstances[arg0].targetZ - alienInstances[arg0].positionZ;
	targetAngle = Atan2s(-diffZ, diffX);
	diffX = CurrentPlayerVehicle->positionX - alienInstances[arg0].positionX;
	diffZ = CurrentPlayerVehicle->positionZ - alienInstances[arg0].positionZ;
	playerAngle = Atan2s(diffX, diffZ);
	if (BH_ABS(targetAngle - playerAngle) < 0x4000)
	{
		targetAngle += 0x8000;
	}
	alienInstances[arg0].collisionCounter = 0x78;
	alienInstances[arg0].collisionFlags |= 1;
	alienInstances[arg0].desiredDirection = targetAngle;
}

// Harvester/"Drone King" behavior and attacks
void func_80090D0C_9FCBC(u8 arg0)
{
	u8 typeIdx;
	AlienInstance *inst;
	s16 pathNodes[2];
	s16 typeSlot;
	s32 pad0;
	s8 pathResult;
	s32 pos2;
	s32 pos1;
	s32 pos0;
	s16 tmp;
	s32 pad1;
	s32 pad2;
	AlienInstance *parent;
	Unk8014DD50 *route;
	s8 node0;
	s8 node1;
	s8 node2;

	inst = &alienInstances[arg0];
	typeIdx = inst->typeIndex;
	typeSlot = D_8014DD5C[inst->rootJointIndex].unk0;
	func_80086230_951E0(arg0, typeSlot, 0x17E8);

	parent = &alienInstances[inst->parentIndex];
	inst->flags |= ALIEN_FLAG_TARGET_PT | (ALIEN_FLAG_PLAYER | ALIEN_FLAG_UNKG);
	parent->harvesterHitTimer--;

	if ((parent->flags << 15) < 0)
	{
		if (parent->harvesterHitTimer == 0)
		{
			parent->harvesterHitTimer = 1;
		}
		tmp = inst->rootJointIndex;
		pathNodes[1] = D_8014DD5C[tmp].unk0;
		pathNodes[0] = tmp;
		pathResult = func_80081F18_90EC8(arg0, 2, 5, pathNodes, D_8013C848_14B7F8);
		if ((inst->animCounter == 2) || pathResult == 1)
		{
			if (func_80086A34_959E4(arg0, 1, (s16)(func_800870D8_96088(0x40, 0x1F) + 0x8000)))
			{
				func_80137468_146418(arg0, 0xA);
				inst->unk1E = 8;
			}
			inst->unk1E--;
		}
		if (pathResult == 5)
		{
			parent->flags &= ~ALIEN_FLAG_UNKH;
		}
		return;
	}

	else if ((parent->flags << 0xE) < 0)
	{
		if (parent->harvesterHitTimer == 0)
		{
			parent->harvesterHitTimer = 1;
		}
		if ((&alienInstances[arg0])->unk1E > 0)
		{
			(&alienInstances[arg0])->unk1E--;
		}
		else
		{
			parent->flags &= ~ALIEN_FLAG_FOLLOWER_SLOT;
			func_800871CC_9617C(arg0, 0, 0x2D - (currentLevel * 5));
		}

		route = &D_8014DD50[typeSlot];
		func_80128428_1373D8(&alienInstances[arg0], route->unk0, route->unk2 + 0xA, route->unk4 + 0x37, &pos2, &pos1, &pos0);
		CreateRadialSparksEffect((s16)pos2, (s16)pos1, (s16)pos0, 0x8C, 0xA, 0x10, 0x28);
		return;
	}

	func_8008751C_964CC(arg0, 0x15E, 0x1F4);
	if (func_80084FE8_93F98(arg0, 0x4000))
	{
		(&alienInstances[arg0])->flags &= ~ALIEN_FLAG_AWAY;
		if (((u32)D_80052A8C % ((func_800038E0_44E0() % 5) + 4)) == 0)
		{
			route = &D_8014DD50[typeSlot];
			func_80128428_1373D8(&alienInstances[arg0], route->unk0, route->unk2 + 0xA, route->unk4 + 0x14, &pos2, &pos1, &pos0);
			CreateWaterDropletsEffect(0x28, 0x32, (u8)((func_800038E0_44E0() % 6) + 6), (s16)pos2, pos1, pos0);
			func_801371B8_146168((s32)(&alienInstances[arg0]), 0x13F, (&alienInstances[arg0])->positionX, (&alienInstances[arg0])->positionY, (s32)(&alienInstances[arg0])->positionZ, -1.0f);
		}
	}
	else
	{
		(&alienInstances[arg0])->flags |= ALIEN_FLAG_AWAY;
	}

	if ((parent->harvesterHitTimer <= 0) || ((&alienInstances[arg0])->collisionFlags & 1))
	{
		(&alienInstances[arg0])->flags &= ~(((ALIEN_FLAG_PLAYER | ALIEN_FLAG_UNKG) | ALIEN_FLAG_TARGET_PT) | ALIEN_FLAG_AWAY);
		parent->harvesterHitTimer = 0;
	node0 = D_8014DD50[typeSlot].unkC;
		node1 = D_8014DD50[node0].unkD;
		node2 = D_8014DD50[node1].unkD;
		D_8014DD50[node2].unk2 = -4;
		return;
	}

	//if player is close enough, choose lightning attack or green poop attack based on orientation?
	if (func_80084E54_93E04(inst, CurrentPlayerVehicle) < 0x2EE)
	{
		tmp = inst->direction - inst->desiredDirection;
		if (tmp >= 0)
		{
			pad0 = tmp;
		}
		else
		{
			pad0 = -tmp;
		}
		if (pad0 < alienTypes[typeIdx].turnRate)
		{
			if (inst->flags & ALIEN_FLAG_AWAY)
			{
				parent->flags |= ALIEN_FLAG_UNKH;
				inst->animCounter = 0;
				inst->unk1E = 0;
			}
			else
			{
				parent->flags |= ALIEN_FLAG_FOLLOWER_SLOT;
				inst->unk1E = 0x28;
			}
		}
	}
}

// Harvester/"Drone King" behavior/updates specs.unk48 levels 1-4
void func_80091220_A01D0(u8 arg0)
{
	AlienInstance *instance = &alienInstances[arg0];
	AlienInstance *parent;
	s16 child;
	s16 next;
	s16 end;
	s16 mask;
	s16 node;
	SignedWord x;
	SignedWord y;
	SignedWord z;
	node = instance->rootJointIndex;
	parent = &alienInstances[instance->parentIndex];
	if (parent->harvesterHitTimer != 0)
	{
		func_80090D0C_9FCBC(arg0);
	}
	else
	{
		func_8009012C_9F0DC(arg0);
		if (instance->flags & ALIEN_FLAG_HIT_FLASH)
		{
			if ((instance->flags & ALIEN_FLAG_UNKG) == 0)
			{
				parent->harvesterHitTimer = 0x190;
				instance->flags |= ALIEN_FLAG_UNKG;
				instance->collisionCounter = 1;
				child = D_8014DD50[D_8014DD50[instance->rootJointIndex].unkC].unkC;
				next = D_8014DD50[child].unkD;
				end = D_8014DD50[next].unkD;
				D_8014DD50[end].unk2 = -0x7D00;
			}
			else if ((instance->collisionFlags & 1) == 0)
			{
				func_80090C14_9FBC4(arg0);
			}
		}
	}

	mask = 3;
	if ((instance->unk24 != 0) && ((gameState & mask) == mask))
	{
		if (((u32)D_80052A8C % ((func_800038E0_44E0() % 0x28) + 0x14)) == 0)
		{
			func_80128428_1373D8(
				instance,
				D_8014DD50[next = D_8014DD50[node].unkC].unk0,
				D_8014DD50[next].unk2 - 0x14,
				D_8014DD50[next].unk4 + 0x38,
				&x.word,
				&y.word,
				&z.word);

			if ((currentLevel != LEVEL_SIBERIA) || (currentShieldWallIndex != 0))
			{
				CreateSpurtEffect(
					x.halves.low,
					y.halves.low,
					z.halves.low,
					0, 0, 0, 0xA, mask, 4, 0xFF, 0xFF, 0, 0, 0xFF);
			}
		}
	}
}

// US func_80091470_A0420 (src: GUESS, medium)
// helper called by a few different enemies
void DroneHunterStopTargetingBuilding(u8 arg0)
{
	u8 parentIdx;
	u8 found;
	u8 buildingIdx;
	parentIdx = alienInstances[arg0].parentIndex;
	alienInstances[arg0].waitCounter = 0xFF;
	if (alienInstances[arg0].flags & ALIEN_FLAG_TARGET_PT)
	{
		return;
	}
	if (alienInstances[arg0].flags & ALIEN_FLAG_UNKF)
	{
		u8 buildingType;
		u8 target;

		buildingIdx = (u8)alienInstances[arg0].targetIndex;
		buildingType = buildingInstances[buildingIdx].civilianZoneIndex;
		target = func_8011C338_12B2E8((s8 *)(&D_80146688_155638[currentLevel - 1][buildingType]), buildingIdx);
		func_80080B44_8FAF4(arg0, target);
		return;
	}

	if (alienInstances[parentIdx].flags & ALIEN_FLAG_UNKF)
	{
		func_80081BB0_90B60(arg0);
		buildingIdx = (u8)alienInstances[parentIdx].targetIndex;
		if (buildingInstances[buildingIdx].hitPoints < (buildingTypes[buildingInstances[buildingIdx].buildingType].maxHitPoints / 2))
		{
			osSyncPrintf("Drone Hunter stops targeting building %d\n", buildingIdx);
			found = (u8)func_8011B6C0_12A670(alienInstances[arg0].positionX, alienInstances[arg0].positionZ, alienTypes[alienInstances[arg0].typeIndex].unk51 / 20, 1, 0x100C);
			if (found != 0xFF)
			{
				func_80080B44_8FAF4(arg0, (s32)found);
				alienInstances[arg0].targetY += buildingTypes[buildingInstances[found].buildingType].height + 0xC8;
				return;
			}
			alienInstances[parentIdx].flags |= ALIEN_FLAG_UNKD;
			if (alienInstances[parentIdx].unk2C < 4)
			{
				alienInstances[parentIdx].unk2C = 4;
			}
			func_80081AD4_90A84(arg0, parentIdx);
			return;
		}
		else
		{
			func_80080B44_8FAF4(arg0, buildingIdx);
			alienInstances[arg0].targetY += buildingTypes[buildingInstances[buildingIdx].buildingType].height + 0xC8;
		}
	}
	else
	{
		func_80081AD4_90A84(arg0, parentIdx);
		return;
	}
}

// AI - Parent targeting helper
// helper called by a few different enemies
void func_8009170C_A06BC(u8 arg0)
{
	u8 unk25;
	unk25 = alienInstances[arg0].parentIndex;
	if ((&alienInstances[unk25])->flags & ALIEN_FLAG_UNKD)
	{
		if (alienInstances[arg0].flags & ALIEN_FLAG_TARGET_PT)
		{
			(&alienInstances[unk25])->flags &= ~ALIEN_FLAG_UNKD;
			func_80080B44_8FAF4(unk25, (u8)alienInstances[arg0].targetIndex);
			(&alienInstances[unk25])->flags |= ALIEN_FLAG_UNKE;
		}
	}
}

// AI - Player proximity check
// helper called thru Goliath behaviors
s32 func_8009179C_A074C(u8 arg0, s32 arg1)
{
	if (((-(alienInstances[arg0].positionX - CurrentPlayerVehicle->positionX) <
				  (alienInstances[arg0].positionX - CurrentPlayerVehicle->positionX)
			  ? (alienInstances[arg0].positionX - CurrentPlayerVehicle->positionX)
			  : -(alienInstances[arg0].positionX - CurrentPlayerVehicle->positionX)) > (-(alienInstances[arg0].positionZ - CurrentPlayerVehicle->positionZ) <
																			(alienInstances[arg0].positionZ - CurrentPlayerVehicle->positionZ)
																		? (alienInstances[arg0].positionZ - CurrentPlayerVehicle->positionZ)
																		: -(alienInstances[arg0].positionZ - CurrentPlayerVehicle->positionZ))
			 ? (-(alienInstances[arg0].positionX - CurrentPlayerVehicle->positionX) <
						(alienInstances[arg0].positionX - CurrentPlayerVehicle->positionX)
					? (alienInstances[arg0].positionX - CurrentPlayerVehicle->positionX)
					: -(alienInstances[arg0].positionX - CurrentPlayerVehicle->positionX))
			 : (-(alienInstances[arg0].positionZ - CurrentPlayerVehicle->positionZ) <
						(alienInstances[arg0].positionZ - CurrentPlayerVehicle->positionZ)
					? (alienInstances[arg0].positionZ - CurrentPlayerVehicle->positionZ)
					: -(alienInstances[arg0].positionZ - CurrentPlayerVehicle->positionZ))) < (arg1 << 8))
	{
		if (!(alienInstances[arg0].flags & ALIEN_FLAG_PLAYER))
		{
			func_80081BB0_90B60(arg0);
			alienInstances[arg0].flags |= ALIEN_FLAG_PLAYER | ALIEN_FLAG_TARGET_PT;
			alienInstances[arg0].flags &= ~ALIEN_FLAG_UNKE;
		}
		return 1;
	}
	if (alienInstances[arg0].flags & ALIEN_FLAG_PLAYER)
	{
		alienInstances[arg0].flags &= ~(ALIEN_FLAG_PLAYER | ALIEN_FLAG_TARGET_PT);
	}
	return 0;
}

// AI - Set target-distance flag
// helper called thru Goliath behaviors
void func_800918E0_A0890(u8 arg0)
{
	AlienInstance *alien;
	s32 flags;
	s32 dx, neg_dx, abs_dx;
	s32 dy, neg_dy, abs_dy;

		alien = &alienInstances[arg0];
	flags = alien->flags;
	if (flags & ALIEN_FLAG_TARGET_PT)
	{
		dx = alien->positionX - alien->targetX;
		neg_dx = -dx;
		if (neg_dx < dx)
		{
			abs_dx = dx;
		}
		else
		{
			abs_dx = neg_dx;
		}
		dy = alien->positionZ - alien->targetZ;
		neg_dy = -dy;
		if (neg_dy < dy)
		{
			abs_dy = dy;
		}
		else
		{
			abs_dy = neg_dy;
		}
		if (abs_dy < abs_dx)
		{
			if (neg_dx < dx)
			{
				abs_dx = dx;
			}
			else
			{
				abs_dx = neg_dx;
			}
			dx = abs_dx;
		}
		else
		{
			if (neg_dy < dy)
			{
				neg_dx = dy;
			}
			else
			{
				neg_dx = neg_dy;
			}
			dx = neg_dx;
		}
		if (dx < 0x400)
		{
			alien->flags = flags | ALIEN_FLAG_UNKD;
			return;
		}
	}
	alien->flags = flags & ~ALIEN_FLAG_UNKD;
}

// Goliath/"Spyder" attack AI
s32 func_800919C0_A0970(u8 arg0, u8 arg1)
{
	AlienInstance *alien;

	if (func_8008E478_9D428(arg0) == 0)
	{
		if (func_8009179C_A074C(arg0, 1) == 0)
		{
			func_8009170C_A06BC(arg0);
			DroneHunterStopTargetingBuilding(arg0);
		}
	}

	alien = &alienInstances[arg0];

	if (!(alien->flags & ALIEN_FLAG_UNKD))
	{
		if (func_800808F0_8F8A0(arg0, &alien->direction) != 0)
		{
			return 1;
		}
	}

	if (arg1)
	{
		func_800918E0_A0890(arg0);
	}

	return 0;
}

// AI - Stun/reset alien
// Goliath behavior helper
void func_80091A78_A0A28(u8 arg0)
{
	alienInstances[arg0].flags &= ~ALIEN_FLAG_UNKD;
	alienInstances[arg0].speed = 0;
	alienInstances[arg0].flags |= ALIEN_FLAG_UNKE;
	alienInstances[arg0].unk2C = 0x64;
}

// Goliath behavior helper
s32 func_80091AC0_A0A70(u8 arg0, s8 arg1, s8 arg2)
{
	AlienInstance *temp_s0;
	u8 sp7B;
	union {
		s32 value;
		s16 half[2];
	} sp74, sp70, sp6C;
	s32 var_a0;
	s32 var_a1;
	f32 sp60;
	f32 sp5C;
	s16 sp5A;

	temp_s0 = &alienInstances[arg0];
	sp5A = D_8014DD50[temp_s0->rootJointIndex].unkC;
	sp7B = FindActiveBuildingAtTile(arg1, arg2);
	if (sp7B == 0xFF)
	{
		return 0;
	}

	if (-(&alienInstances[arg0])->speed < (&alienInstances[arg0])->speed)
	{
		var_a1 = temp_s0->speed;
	}
	else
	{
		var_a1 = -temp_s0->speed;
	}
	var_a1 = (var_a0 = ((alienTypes[temp_s0->typeIndex].rushDamage * var_a1) / 0xC8) >> 5);
	if (((&alienInstances[arg0])->flags << 4) >= 0)
	{
		func_8011BEA0_12AE50(sp7B, var_a1);
		if ((&alienInstances[arg0])->flags & (ALIEN_FLAG_ACTIVATION_PENDING | ALIEN_FLAG_IN_ACTIVE_LIST))
		{
			func_80137468_146418(arg0, 8);
		}

		if ((&alienInstances[arg0])->flags & (ALIEN_FLAG_ACTIVATION_PENDING | ALIEN_FLAG_IN_ACTIVE_LIST))
		{
			sp60 = (f32)((f64)(f32)sins(temp_s0->facing - 0x4000) / 32768.0);
			sp5C = (f32)-((f64)(f32)coss(temp_s0->facing - 0x4000) / 32768.0);
			func_80128428_1373D8(&alienInstances[arg0], D_8014DD50[sp5A].unk0, D_8014DD50[sp5A].unk2, D_8014DD50[sp5A].unk4 + 0x1E,
					 &sp74.value, &sp70.value, &sp6C.value);
			func_800DE9B8_ED968(sp74.half[1], sp70.half[1], sp6C.half[1], 0xFF);
			func_800DEE5C_EDE0C(sp74.half[1], (GetTerrainHeightFixed(sp74.half[1], sp6C.half[1]) >> 8) + 5, sp6C.half[1], 0x78, 0x10);
			CreateDirectionalSparksEffect(sp74.half[1], sp70.half[1], sp6C.half[1], (s8)(s32)(sp60 * 127.0f), 0x50,
								(s32)(sp5C * 127.0f), 0x3C, 0xFF, 0x50, 0x28, 0xFF, 0xFF, 0x80);
			func_800DEA08_ED9B8(sp74.half[1], sp70.half[1], sp6C.half[1], 0x96, 8, 6, 0x28, 0xC8, 0x1E, 0x1E, 0x1E);
			func_80135D44_144CF4(sp74.value, sp70.value, sp6C.value, 3.0f);
		}
	}

	temp_s0->flags &= ~ALIEN_FLAG_UNKD;
	if (((&alienInstances[arg0])->flags << 4) >= 0)
	{
		if (!((buildingInstances[sp7B].packedFlags >> 12) & 0x100C))
		{
			alienInstances[(&alienInstances[arg0])->parentIndex].targetIndex = (s16)sp7B;
		}
		(&alienInstances[arg0])->flags &= ~ALIEN_FLAG_TARGET_PT;
	}

	func_80091A78_A0A28(arg0);
	return 1;
}

// Goliath/"Spyder" behavior specs.unk4C - reused levels 1-4
void func_80091E70_A0E20(u8 arg0)
{
	u8 specIndex = alienInstances[arg0].typeIndex;
	u8 pad0;
	u8 pad1;
	u8 useAttack = 0;
	u8 pad2;
	u8 pad3;
	s16 targetSpeed;
	s32 x;
	s32 z;

	targetSpeed = alienTypes[specIndex].defaultSpeed;
	x = alienInstances[arg0].positionX >> 8;
	z = alienInstances[arg0].positionZ >> 8;
	if ((x != (alienInstances[arg0].previousX >> 8)) || (z != (alienInstances[arg0].previousZ >> 8)))
	{
		useAttack = 1;
	}
	func_800919C0_A0970(arg0, useAttack);
	if (useAttack && func_800B325C_C220C(x, z, 0x800))
	{
		func_80091AC0_A0A70(arg0, x, z);
	}

	if ((alienInstances[arg0].flags & 0x8000000) == 0)
	{
		if (((alienInstances[arg0].flags & 0x1000) != 0) && ((alienInstances[arg0].flags & 0x2000) == 0))
		{
			targetSpeed = 0x1000;
			if ((D_80052A8C & 0x1C) == (arg0 & 0x1C) && func_800B325C_C220C((alienInstances[arg0].targetX >> 8), (alienInstances[arg0].targetZ >> 8), 0x800) == 0)
			{
				alienInstances[arg0].flags &= ~0x1100;
			}
		}
		else if ((alienInstances[arg0].flags & 0x2000) != 0)
		{
			targetSpeed = -0x80;
			alienInstances[arg0].unk2C -= 4;
			if (alienInstances[arg0].unk2C <= 0)
			{
				alienInstances[arg0].flags &= ~0x2000;
			}
		}
	}
	if (alienInstances[arg0].speed < targetSpeed)
	{
		alienInstances[arg0].speed += alienTypes[specIndex].acceleration * 4;
	}
	else if (alienInstances[arg0].speed > targetSpeed)
	{
		alienInstances[arg0].speed -= alienTypes[specIndex].acceleration * 4;
	}
}

// Goliath/"Spyder" behavior specs.unk48 - reused levels 1-4
void func_800920C0_A1070(u8 arg0)
{
	u8 specIndex;
	u8 pad0;
	u8 pad1;
	u8 useAttack;
	u8 savedArg0;
	u8 pad3;
	s16 pad90;
	s16 swing;
	s16 targetSpeed;
	s16 fx;
	u16 angle;
	s16 sp86;
	s16 entryIdx;
	s16 arm;
	s16 sp80;
	s16 sp7E;
	s32 sp78;
	s32 sp74;
	s32 sp70;
	f32 sp6C;
	s32 cappedValue;
	f32 scale;
	s32 moveBlocked;
	s32 pad5C;

	specIndex = alienInstances[arg0].typeIndex;
	targetSpeed = alienTypes[specIndex].defaultSpeed;
	sp86 = D_8014DD50[alienInstances[arg0].rootJointIndex].unkC;
	useAttack = 0;
	entryIdx = D_8014DD50[sp86].unkC;
	arm = D_8014DD50[entryIdx].unkD;
	sp80 = D_8014DD50[arm].unkD;

	func_80128428_1373D8(&alienInstances[arg0], D_8014DD50[sp86].unk0, (s16)((D_8014DD50[sp86].unk2 + D_8014DD50[entryIdx].unk2) - 0x16), (s16)(D_8014DD50[sp86].unk4 + D_8014DD50[entryIdx].unk4 + 0x32), &sp78, &sp74, &sp70);
	if (sp80 != -1)
	{
		sp7E = D_8014DD50[sp80].unkD;
		func_80090948_9F8F8(sp80, 0x5DC);
		func_80090948_9F8F8(sp7E, 0x5DC);
	}

	func_80090948_9F8F8(sp86, 0x7D0);
	if ((alienInstances[arg0].previousX >> 8) != (alienInstances[arg0].positionX >> 8) || (alienInstances[arg0].previousZ >> 8) != (alienInstances[arg0].positionZ >> 8))
	{
		useAttack = 1;
	}

	moveBlocked = func_800919C0_A0970(arg0, useAttack);

	if (!(alienInstances[arg0].flags & ALIEN_FLAG_UNKE))
	{
		if ((alienInstances[arg0].collisionFlags & 4) && (func_80091AC0_A0A70(arg0, alienInstances[arg0].lastCollisionTileX, alienInstances[arg0].lastCollisionTileZ) != 0))
		{
			targetSpeed = 0;
			alienInstances[arg0].collisionFlags &= 0xFFFA;
		}

		if (alienInstances[arg0].collisionFlags & 8)
		{

			alienInstances[arg0].collisionFlags &= 0xFFF6;
			targetSpeed = 0;

			if ((CurrentPlayerVehicle->typeIndex != VEHICLE_ADAM) && (alienInstances[arg0].speed > 0))
			{
				func_80137468_146418(arg0, 0x135);

				cappedValue = MIN(0x2710, vehicleTypes[CurrentPlayerVehicle->typeIndex].mass);
				scale = ((f32)alienInstances[arg0].speed / (f32)0x200) * (f32)(1.0 - ((f32)cappedValue / (0, 12000.0f)));
				fx = (s16)((f32)weaponTable[alienTypes[alienInstances[arg0].typeIndex].weapon1].baseDamage * scale);
				func_80122524_1314D4(CurrentPlayerVehicle, fx, alienInstances[arg0].positionX, alienInstances[arg0].positionZ);

				func_80128288_137238(CurrentPlayerVehicle, alienInstances[arg0].facing, (s16)(scale * 1000.0), (s16)(scale * 1500.0));

				sp6C = (f32)((f32)sins((u16)(alienInstances[arg0].facing + 0x4000)) / 32768.0);
				fx = coss((u16)(alienInstances[arg0].facing + 0x4000));
				CreateDirectionalSparksEffect(
				CurrentPlayerVehicle->positionX,
				CurrentPlayerVehicle->positionY,
				CurrentPlayerVehicle->positionZ,
				(s8)(sp6C * 127.0f),
				0x50,
				(s8)((f32)-((f64)(f32)fx / 32768.0) * 127.0f),
				0x3C,
				0x80,
				0x14,
				0x14,
				0xFF,
				0xFF,
				0xC8);
			}

			func_80091A78_A0A28(arg0);
			if (alienInstances[arg0].unk1E != 0)
			{
				alienInstances[arg0].unk1E--;
			}
		}

		if (alienInstances[arg0].flags & ALIEN_FLAG_UNKD)
		{
			targetSpeed = 0x200;

			if (!(alienInstances[arg0].flags & ALIEN_FLAG_PLAYER) && ((D_80052A8C & 0xF) == (arg0 & 0xF)))
			{
				if (func_800B325C_C220C((s8)(alienInstances[arg0].targetX >> 8), (s8)(alienInstances[arg0].targetZ >> 8), 0x800) == 0)
				{
					alienInstances[arg0].flags &= ~(ALIEN_FLAG_UNKD | ALIEN_FLAG_TARGET_PT);
				}
			}

			if (alienInstances[arg0].collisionFlags & 1)
			{
				alienInstances[arg0].flags &= ~(ALIEN_FLAG_UNKD | ALIEN_FLAG_TARGET_PT);
			}
		}
	}
	else
	{
		alienInstances[arg0].unk2C--;
		entryIdx = D_8014DD50[sp86].unkC != -1 ? D_8014DD50[sp86].unkC : entryIdx;
		arm = D_8014DD50[entryIdx].unkD;

		if (alienInstances[arg0].unk2C < 0x46)
		{
			targetSpeed = -0x80;
			if ((alienInstances[arg0].unk2C <= 0) || (alienInstances[arg0].collisionFlags & 1))
			{
				alienInstances[arg0].flags &= ~ALIEN_FLAG_UNKE;
				alienInstances[arg0].collisionFlags &= 0xFFFA;
			}

			angle = alienInstances[arg0].unk2C * 0x17E8;
			D_8014DD50[sp86].unk6 = (s16)(((f32)sins(angle) / 32768.0) * 50.0);
		}
		else
		{
			targetSpeed = 0;
			if ((CurrentPlayerVehicle->typeIndex == VEHICLE_ADAM) && (alienInstances[arg0].flags & ALIEN_FLAG_PLAYER))
			{
				swing = (f32)(alienInstances[arg0].unk2C * 0x32) * sinf((f32)((9.424777962 * (f64)(alienInstances[arg0].unk2C - 0x46)) / 30.0));
				if (-swing >= swing)
				{
					swing = -swing;
				}

				D_8014DD50[entryIdx].unk6 = -swing;
				D_8014DD50[arm].unk6 = swing;

				if ((swing == 0) && (alienInstances[arg0].unk2C != 0x63))
				{
					savedArg0 = arg0;
					func_80137468_146418(arg0, 0x22);
					if (((s16)func_80084F00_93EB0(CurrentPlayerVehicle, &alienInstances[arg0]) < 0xC8) && (func_80084FE8_93F98(arg0, 0x400) != 0))
					{
						alienInstances[arg0].unk1E = 0;
						func_80122524_1314D4(CurrentPlayerVehicle, 0x64, alienInstances[arg0].positionX, alienInstances[arg0].positionZ);
						func_80137468_146418(savedArg0, 2);
					}
				}

				if (((alienInstances[arg0].unk2C + 5) % 10) == 0)
				{
					sp6C = (f32)((f64)(f32)sins((u16)(alienInstances[arg0].facing + 0x4000)) / 32768.0);
					fx = coss((u16)(alienInstances[arg0].facing + 0x4000));
					CreateSpurtEffect(
					(s16)sp78,
					(s16)sp74,
					(s16)sp70,
					(s8)(sp6C * 127.0f),
					0,
					(s8)((f32)-((f64)(f32)fx / 32768.0) * 127.0f),
					0x28,
					3,
					0xC,
					0xFF,
					0xAA,
					0xFF,
					0,
					0x8C);
				}
			}
		}
	}

	if (((u32)D_80052A8C % ((func_800038E0_44E0() % 20) + 0xA)) == 0)
	{
		CreateSpurtEffect((s16)sp78, (s16)sp74, (s16)sp70, 0, 0, 0, 0xA, 3, 6, 0xFF, 0xAA, 0xFF, 0, 0x8C);
	}

	if ((moveBlocked != 0) && (targetSpeed > 0))
	{
		targetSpeed = 0;
	}

	if (alienInstances[arg0].speed < targetSpeed)
	{
		alienInstances[arg0].speed += alienTypes[specIndex].acceleration;
		if (targetSpeed < alienInstances[arg0].speed)
		{
			alienInstances[arg0].speed = targetSpeed;
		}
	}
	else if (targetSpeed < alienInstances[arg0].speed)
	{
		alienInstances[arg0].speed -= alienTypes[specIndex].acceleration;
		if (alienInstances[arg0].speed < targetSpeed)
		{
			alienInstances[arg0].speed = targetSpeed;
		}
	}

	if (alienInstances[arg0].unk1E != 0)
	{
		alienInstances[arg0].unk1E--;
	}
}

// Spawn/allocate Doodlebug/Torabug
s32 func_80092A50_A1A00(s16 arg0, s16 arg1, s32 arg2)
{
	u8 result;
	AlienInstance *ptr;
	result = func_8007956C_8851C(0xA); // spawn 0xA = Doodlebug/Torabug depending on call from Greece or Java
	if (result != 0xFF)
	{
		ptr = &alienInstances[result];
		ptr->positionX = arg0;
		ptr->positionZ = arg1;
		ptr->flags &= ~ALIEN_FLAG_PLAYER;
		ptr->flags |= ALIEN_FLAG_UNKE;
		ptr->missionSubjectId = arg2;
	}
	return result;
}

// spawn 5 Doodlebugs to attack bridge during Greece ambulance mission
// US func_80092ADC_A1A8C (src: GUESS, medium)
// EU func_80092B0C_A25EC
void SpawnBridgeDoodlebugs(void)
{
	s32 i;
	u8 result;
	for (i = 0; i < 5; i++)
	{
		result = func_80092A50_A1A00(D_8013CA00_14B9B0[i].unk0 << 8, D_8013CA00_14B9B0[i].unk1 << 8, 0x10);
		if (result == 0xFF)
			continue;
		alienInstances[result].unk26 = 0;
		alienInstances[result].targetIndex = 0x2F;
		alienInstances[result].flags |= ALIEN_FLAG_UNKF;
		D_8004817C++;
		func_80092BBC_A1B6C(result);
	}
}

// Doodlebug targeting helper?
void func_80092BBC_A1B6C(u8 arg0)
{
	s8 x = 0;
	AlienInstance *inst;
	s8 *entry = &D_8013CA0C_14B9BC[((0, alienInstances[arg0].unk26)) * 2];
	x = entry[0];
	if ((!x) && (!entry[1]))
	{
		alienInstances[arg0].flags &= ~ALIEN_FLAG_UNKF;
	}

	alienInstances[arg0].targetX = (x << 8) + 0x80;
	alienInstances[arg0].targetZ = (entry[1] << 8) + 0x80;
	alienInstances[arg0].unk26++;
}

// distance check / state transition helper used by Doodlebugs and Torabugs
void func_80092C40_A1BF0(u8 arg0)
{
	s32 dz;
	s32 dx;
	s32 abs_dx;
	s32 abs_dz;
	dx = alienInstances[arg0].positionX - alienInstances[arg0].targetX;
	dz = alienInstances[arg0].positionZ - alienInstances[arg0].targetZ;
	abs_dx = -dx < dx ? dx : -dx;
	abs_dz = -dz < dz ? dz : -dz;
	dz = (0, abs_dz < abs_dx
				 ? -dx < dx ? dx : -dx
			 : -dz < dz ? dz
						: -dz);
	if (alienInstances[arg0].flags & ALIEN_FLAG_UNKF)
	{
		if (dz < 0x100)
		{
			func_80092BBC_A1B6C(arg0);
			if ((!(alienInstances[arg0].flags & ALIEN_FLAG_UNKF)) && (alienInstances[arg0].flags & ALIEN_FLAG_UNKE))
			{
				func_80080B44_8FAF4(arg0, (u8)alienInstances[arg0].targetIndex);
			}
		}
	}
	else
	{
		if ((alienInstances[arg0].flags & ALIEN_FLAG_TARGET_PT) && (dz < 0x1F4))
		{
			alienInstances[arg0].flags &= ~ALIEN_FLAG_TARGET_PT;
			alienInstances[arg0].flags |= ALIEN_FLAG_UNKH | ALIEN_FLAG_CIRCLING;
			return;
		}
		if (alienInstances[arg0].flags & ALIEN_FLAG_CIRCLING)
		{
			if (dz >= 0x321)
			{
				alienInstances[arg0].flags &= ~(ALIEN_FLAG_UNKH | ALIEN_FLAG_CIRCLING);
				alienInstances[arg0].flags |= ALIEN_FLAG_TARGET_PT;
				return;
			}
			if (dz < 0xC8)
			{
				if (alienInstances[arg0].waitCounter == 0)
				{
					alienInstances[arg0].flags &= ~(ALIEN_FLAG_UNKH | ALIEN_FLAG_CIRCLING);
					alienInstances[arg0].flags |= ALIEN_FLAG_FALL | ALIEN_FLAG_UNKD | ALIEN_FLAG_TARGET_PT;
					alienInstances[arg0].unk2C = 0x14;
					alienInstances[arg0].velocityY = 0xA0;
					if (alienInstances[arg0].flags & (ALIEN_FLAG_IN_ACTIVE_LIST | ALIEN_FLAG_ACTIVATION_PENDING))
					{
						func_80137468_146418(arg0, 0x13);
					}
				}
			}
		}
	}
}

// Doodlebug behavior/updates specs.unk4C for Greece, Java and Siberia types
void func_80092DFC_A1DAC(u8 arg0)
{
	AlienInstance *alien = &alienInstances[arg0];

	if (alien->flags & ALIEN_FLAG_CIRCLING)
	{
		func_8008064C_8F5FC(arg0);
	}
	else
	{
		func_8008076C_8F71C(arg0);
	}

	if (alien->flags & (ALIEN_FLAG_UNKE | ALIEN_FLAG_UNKF))
	{
		if (alien->flags & ALIEN_FLAG_UNKD)
		{
			if (alien->unk2C > 0)
			{
				alien->unk2C -= 4;
				return;
			}
			if (alien->missionSubjectId != 0xFF)
			{
				func_800765C4_85574(alien->missionSubjectId);
			}
			func_80129354_138304((s32)alien, 0, 0, 0, 0);
			func_80088760_97710(alien);
			func_80124B5C_133B0C(alien->positionX, alien->positionY, alien->positionZ, 0x12C, 0x100);
			return;
		}
		func_80092C40_A1BF0(arg0);
	}
}

// Doodlebug behavior/updates specs.unk48 for Greece and Java types 
void func_80092EF4_A1EA4(u8 arg0)
{
	u8 typeIndex;
	u8 pad;
	s8 nextJointIndex;
	s16 jointIndex;
	s16 height;
	typeIndex = alienInstances[arg0].typeIndex;
	if (alienInstances[arg0].flags & ALIEN_FLAG_CIRCLING)
	{
		func_8008064C_8F5FC(arg0);
	}
	else
	{
		func_8008076C_8F71C(arg0);
	}
	if (alienInstances[arg0].flags & ALIEN_FLAG_UNKD)
	{
		func_80137468_146418(arg0, 0x25);
		alienInstances[arg0].facing = alienInstances[arg0].direction;
		jointIndex = D_8014DD50[alienInstances[arg0].rootJointIndex].unkC;
		nextJointIndex = D_8014DD50[jointIndex].unkD;
		if (D_8014DD50[jointIndex].unk8Unsigned >= 0x7D1)
		{
			D_8014DD50[jointIndex].unk8Unsigned -= 0x7D0;
			D_8014DD50[nextJointIndex].unk8Unsigned += 0x7D0;
		}

		func_8011E6FC_12D6AC(alienInstances[arg0].positionX, alienInstances[arg0].positionZ, &height);
		if ((alienInstances[arg0].collisionFlags & 0xE) || ((alienInstances[arg0].positionY - alienTypes[typeIndex].collisionRadius) < height))
		{
			if (alienInstances[arg0].missionSubjectId != 0xFF)
			{
				func_800765C4_85574(alienInstances[arg0].missionSubjectId);
			}
			alienInstances[arg0].flags &= ~0x40000000;
			func_80088760_97710(&alienInstances[arg0]);
			if (currentLevel == LEVEL_GREECE)
			{
				func_80124B5C_133B0C(alienInstances[arg0].positionX, alienInstances[arg0].positionY, alienInstances[arg0].positionZ, 0x50, 0x100);
			}
			else
			{
				func_80124B5C_133B0C(alienInstances[arg0].positionX, alienInstances[arg0].positionY, alienInstances[arg0].positionZ, 0x320, 0x100);
				CreateColoredExplosionEffect(alienInstances[arg0].positionX, alienInstances[arg0].positionY, alienInstances[arg0].positionZ, alienTypes[typeIndex].collisionRadius * 4, 0);
			}
		}
	}
	else
	{
		if (alienInstances[arg0].flags & ALIEN_FLAG_CIRCLING)
		{
			height = func_8008E524_9D4D4(arg0, 0x2EE, 4);
			func_8008E978_9D928(arg0, height);
		}
		else
		{
			func_8008EDFC_9DDAC(arg0);
		}
		func_8008EF1C_9DECC(arg0);
		func_80092C40_A1BF0(arg0);
	}
	if (alienInstances[arg0].waitCounter != 0)
	{
		alienInstances[arg0].waitCounter--;
	}
}

// AI - Support alien update
// only one call, thru unreferenced func immediately after this one
void func_80093164_A2114(u8 arg0)
{
	func_8008076C_8F71C(arg0);
	if (((func_8008E478_9D428(arg0) == 0) && (func_8008E30C_9D2BC(arg0, 0x80000000) == 0)) && (func_8008E3E8_9D398(arg0) == 0))
	{
		func_8009170C_A06BC(arg0);
		DroneHunterStopTargetingBuilding(arg0);
		if (!(D_80052A8C & 0x3F))
		{
			s16 targetIdx = func_80082394_91344(alienInstances[arg0].positionX, alienInstances[arg0].positionZ, 3);
			if ((targetIdx < 0xFF) && (!(alienInstances[targetIdx].flags & ALIEN_FLAG_UNKF)))
			{
				func_800E52E8_F4298(alienInstances[arg0].positionX, alienInstances[arg0].positionY, alienInstances[arg0].positionZ, alienInstances[targetIdx].positionX, alienInstances[targetIdx].positionY, alienInstances[targetIdx].positionZ, 0);
				alienInstances[targetIdx].flags |= ALIEN_FLAG_UNKD | ALIEN_FLAG_UNKF;
				alienInstances[targetIdx].speed = 0;
				alienInstances[targetIdx].unk2C = 0xC8;
			}
		}
	}
}

// AI - Support + patrol hybrid update
// unreferenced - not an obvious duplicate of another func from a level overlay
void func_800932A8_A2258(u8 arg0)
{
	func_8008EDFC_9DDAC(arg0);
	func_8008EF1C_9DECC(arg0);
	func_80093164_A2114(arg0);
	if (alienInstances[arg0].flags & ALIEN_FLAG_PLAYER)
	{
		if (func_80084FE8_93F98(arg0, 0x1000) != 0)
		{
			if (func_80087188_96138(arg0, 0, 0x10) != 0)
			{
				alienInstances[arg0].unk1E = 0x32;
			}
		}
	}
	if (alienInstances[arg0].unk1E != 0)
	{
		alienInstances[arg0].unk1E = alienInstances[arg0].unk1E - 1;
	}
}

// "Drone" (ant) behavior/updates unk4C - reused in Greece, Java, Siberia
void func_8009335C_A230C(u8 arg0)
{
	s32 dz;
	s32 dx;
	s32 abs_dx;
	s32 abs_dz;
	func_800873A8_96358(arg0);
	dz = alienInstances[arg0].positionX - CurrentPlayerVehicle->positionX;
	dx = alienInstances[arg0].positionZ - CurrentPlayerVehicle->positionZ;

	abs_dz = -dz < dz ? dz : -dz;
	abs_dx = -dx < dx ? dx : -dx;

	dz = abs_dx < abs_dz
			 ? (-dz < dz ? dz : -dz)
			 : (-dx < dx ? dx : -dx);
	if (dz < 0xC00)
	{
		alienInstances[arg0].speed = 0;
	}
}

// "Drone" (ant) behavior/updates specs.unk48 - reused for Greece, Java, Siberia
void func_80093438_A23E8(u8 arg0)
{
	struct
	{
		s8 path;
		s16 pad2;
		s16 pad3;
		s16 node;
	} nodeLocal;
	s32 dx;
	s32 dz;
	s32 dist;
	s32 absDx;
	s32 absDz;

	nodeLocal.node = D_8014DD50[alienInstances[arg0].rootJointIndex].unkC;
	func_80090948_9F8F8(nodeLocal.node, 0x7D0);

	dz = alienInstances[arg0].positionX - CurrentPlayerVehicle->positionX;
	dx = alienInstances[arg0].positionZ - CurrentPlayerVehicle->positionZ;
	absDz = (-dz < dz) ? dz : -dz;
	absDx = (-dx < dx) ? dx : -dx;
	dist = absDx < absDz
			   ? ((-dz < dz) ? dz : -dz)
			   : ((-dx < dx) ? dx : -dx);

	if (CurrentPlayerVehicle->typeIndex == VEHICLE_ADAM) // if player not in a vehicle
	{
		if (alienInstances[arg0].flags & ALIEN_FLAG_UNKF)
		{
			alienInstances[arg0].speed = 0;
			if (alienInstances[arg0].collisionFlags == 0)
			{
				alienInstances[arg0].flags &= ~ALIEN_FLAG_UNKF;
			}
		}
		else
		{
			func_8008735C_9630C(arg0);
		}

		if (alienInstances[arg0].collisionFlags & 8)
		{
			alienInstances[arg0].speed = 0;
			alienInstances[arg0].flags |= ALIEN_FLAG_UNKF;
			if ((CurrentPlayerVehicle->typeIndex == VEHICLE_ADAM) && !(alienInstances[arg0].flags & ALIEN_FLAG_UNKG))
			{
				alienInstances[arg0].flags |= ALIEN_FLAG_UNKG;
				alienInstances[arg0].animCounter = 0;
			}
		}
		else if ((dist < 0x1F4) && (alienInstances[arg0].unk1E == 0) && (alienInstances[arg0].collisionFlags == 0))
		{
			alienInstances[arg0].flags |= ALIEN_FLAG_UNKG;
			alienInstances[arg0].animCounter = 0;
			alienInstances[arg0].unk1E = 0x20;
		}
	}
	else
	{
		func_8008751C_964CC(arg0, 0xFA, 0x190);
		if ((dist < 0x1F4) && (alienInstances[arg0].unk1E == 0) && !(alienInstances[arg0].flags & ALIEN_FLAG_UNKG))
		{
			alienInstances[arg0].flags |= ALIEN_FLAG_UNKG;
			alienInstances[arg0].animCounter = 0;
		}
	}

	if (alienInstances[arg0].flags & ALIEN_FLAG_UNKG)
	{
		if ((nodeLocal.path = func_8008E2B4_9D264(arg0, D_8014DD50[nodeLocal.node].unkC, D_8014DD50[D_8014DD50[nodeLocal.node].unkC].unkD)) == 2)
		{
			if ((CurrentPlayerVehicle->typeIndex == VEHICLE_ADAM) && (dist < 0x64) && (func_80084FE8_93F98(arg0, 0x400) != 0))
			{
				alienInstances[arg0].unk1E = 0;
				func_80085690_94640(arg0, 0x400);
				func_80137468_146418(arg0, 9);
				func_80137468_146418(arg0, 2);
			}
		}
		else
		{
			func_80087188_96138(arg0, 1, 0x14);
			alienInstances[arg0].unk1E = 0x2D - (currentLevel * 5);
		}

		if (nodeLocal.path == 3)
		{
			alienInstances[arg0].flags &= ~ALIEN_FLAG_UNKG;
		}
	}

	if (alienInstances[arg0].unk1E != 0)
	{
		alienInstances[arg0].unk1E--;
	}
}

// unreferenced - seems identical to func_802D8BAC_1916BC for Greece GunFlea behavior/updates
void func_8009377C_A272C(u8 arg0)
{
	s16 dx;
	s16 nextNode;
	s16 dist;
	s16 dz;
	s32 abs_dx;
	s32 abs_dz;
	s8 temp_a1;

	temp_a1 = D_8014DD50[alienInstances[arg0].rootJointIndex].unkC;
	nextNode = D_8014DD50[temp_a1].unkD;
	func_80086230_951E0(arg0, temp_a1, 0x4000);
	func_800877E8_96798(arg0, 0x12C, 0x190);

	dx = alienInstances[arg0].positionX - alienInstances[arg0].targetX;
	dz = alienInstances[arg0].positionZ - alienInstances[arg0].targetZ;
	abs_dx = -dx < dx ? dx : -dx;
	abs_dz = -dz < dz ? dz : -dz;
	dist = (abs_dz < abs_dx
				? -dx < dx
					? dx
					: -dx
				: -dz < dz
					? dz
					: -dz);

	if (alienInstances[arg0].hasClearShot != 0)
	{
		if ((func_80084FE8_93F98(arg0, 0x800) != 0) && (dist < 0x3E8) && !(alienInstances[arg0].flags & ALIEN_FLAG_UNKG))
		{
			if (func_800871CC_9617C(arg0, 0, 0x28) != 0)
			{
				alienInstances[arg0].secondaryAnimCounter = 0;
				alienInstances[arg0].flags |= ALIEN_FLAG_UNKG;
				if (1)
				{
				}
				alienInstances[arg0].unk1E = 0x14;
			}
		}
	}

	func_800A3D00_B2CB0(arg0, nextNode, 2, &D_8013CA24_14B9D4);

	if (alienInstances[arg0].unk1E != 0)
	{
		alienInstances[arg0].unk1E--;
	}
}

// AI - Calculate heading from terrain samples
// Flea behavior helper
s16 func_8009395C_A290C(u8 arg0, s16 arg1)
{
	f32 sp24;
	f32 sp20;
	s16 sp1E;
	s16 sp1F;
	sp24 = ((f32)coss(arg1) / 32768.0) * 30.0;
	sp20 = ((f32)sins(arg1) / 32768.0) * 30.0;
	sp1E = GetTerrainHeightFixed((alienInstances[arg0].positionX - sp24),
							   (alienInstances[arg0].positionZ - sp20)) >>
		   8;
	sp1F = GetTerrainHeightFixed(
			   (alienInstances[arg0].positionX + sp24),
			   (alienInstances[arg0].positionZ + sp20)) >>
		   8;
	return Atan2s(100.0f, (sp1E - sp1F));
}

// helper called thru Mutant behavior func
void func_80093AE4_A2A94(u8 arg0, s32 arg1)
{
	u8 typeIdx;
	s16 type_val;

	typeIdx = alienInstances[arg0].typeIndex;
	type_val = alienTypes[typeIdx].defaultSpeed;
	if ((type_val >> 5) + 0xFA < arg1)
	{
		arg1 = (type_val >> 5) + 0xFA;
	}
	if (alienInstances[arg0].collisionFlags & 1)
	{
		alienInstances[arg0].speed = 0;
	}
	else if (arg1 >= 0xFB)
	{
		if (func_80084FE8_93F98(arg0, 0x800) != 0)
		{
			alienInstances[arg0].flags |= ALIEN_FLAG_UNKF;
		}
		else
		{
			alienInstances[arg0].flags &= ~ALIEN_FLAG_UNKF;
		}
		if (!(alienInstances[arg0].flags & ALIEN_FLAG_UNKF))
		{
			type_val = (s16)(type_val >> 1);
		}
		alienInstances[arg0].speed = (s16)(((arg1 - 0xFA) >> 1) << 5);
		if (type_val < alienInstances[arg0].speed)
		{
			alienInstances[arg0].speed = type_val;
		}
	}
	else
	{
		alienInstances[arg0].flags &= ~ALIEN_FLAG_UNKF;
		alienInstances[arg0].speed = (s16)(((arg1 - 0xFA) >> 2) << 5);
		if (alienInstances[arg0].speed < type_val >> 1)
		{
			alienInstances[arg0].speed = (s16)(-(type_val >> 1));
		}
	}
	if (alienInstances[arg0].flags & ALIEN_FLAG_UNKF)
	{
		alienInstances[arg0].velocityY = type_val;
	}
	else
	{
		alienInstances[arg0].velocityY = (s16)(type_val >> 1);
	}
	if (alienInstances[arg0].velocityY >= 0x401)
	{
		alienInstances[arg0].velocityY = 0x400;
	}
	alienInstances[arg0].flags |= ALIEN_FLAG_FALL;
}

// Mutant behavior/updates specs.unk48 for Greece, Java, America
void func_80093C7C_A2C2C(u8 arg0)
{
	u8 typeIndex;
	s16 pathNode;
	s16 yawTarget;
	s16 pathNext;
	u16 jointPitch;
	u16 jointYaw;
	s16 pathNodes[2];
	s16 path2Index;
	s16 secondNode;
	Vec3f *vector;
	VehicleInstance *vehicle;
	s32 dist;
	s16 terrainPitch;
	Unk8014DD50 *path3;
	s32 level;
	s32 deltaZ;
	s32 absVal;
	s32 sign;
	EffectRgb sp84;
	s32 pad80;
	s32 x;
	s32 height;
	s32 z;
	Vec3f normal;
	s8 pathResult;
	u16 pad64;

	typeIndex = alienInstances[arg0].typeIndex;
	sp84 = D_8013CAFC_14BAAC;
	absVal = alienInstances[arg0].rootJointIndex;
	pathNode = D_8014DD50[absVal].unkC;
	path2Index = D_8014DD50[pathNode].unkD;
	pathNext = (s16)D_8014DD50[path2Index].unkD;

	if ((alienInstances[arg0].hitPoints < (alienTypes[typeIndex].healthMeterSize / 4)) && (waterLevel < alienInstances[arg0].positionY))
	{
		func_80089200_981B0(arg0, 4, 0x5A);
	}

	vehicle = CurrentPlayerVehicle;
	if ((vehicle->typeIndex == VEHICLE_ADAM) && (waterLevel >= vehicle->positionY))
	{
		func_800877E8_96798(arg0, 0x1F4, 0x320);
	}
	else if (func_800B325C_C220C((s8)(alienInstances[arg0].positionX >> 8), (s8)(alienInstances[arg0].positionZ >> 8), 0x1000) != 0)
	{
		func_8008735C_9630C(arg0);
		alienInstances[arg0].hasClearShot = 1;
	}
	else
	{
		func_80087720_966D0(arg0, dist);
	}

	x = (s32)(alienInstances[arg0].positionX - CurrentPlayerVehicle->positionX) >> 2;
	z = (s32)(alienInstances[arg0].positionZ - CurrentPlayerVehicle->positionZ) >> 2;
	dist = (s32)sqrtf((f32)((x * x) + (z * z))) * 4;

	if (!(alienInstances[arg0].flags & ALIEN_FLAG_FALL))
	{
		alienInstances[arg0].previousY = alienInstances[arg0].positionY;
		if ((alienInstances[arg0].unk3C != 0) && (waterLevel < alienInstances[arg0].positionY))
		{
			vector = &normal;
			x = alienInstances[arg0].positionX;
			z = alienInstances[arg0].positionZ;
			absVal = x >> 2;
			deltaZ = z >> 2;
			vector->z = (f32)absVal - D_80047954;
			vector->y = 0.0f;
			vector->x = (f32)deltaZ - D_8004795C;
			guNormalize(&vector->z, &vector->y, &vector->x);
			vector->z *= 120.0f;
			vector->x *= 120.0f;
			x -= vector->z;
			z -= vector->x;

			if (alienInstances[arg0].flags & ALIEN_FLAG_UNKF)
			{
				height = (GetTerrainHeightFixed(x, z) >> 8) + 0x32;
				func_800DEA08_ED9B8(x, height, z, 0xC8, 0x14, 0, 0x32, 0xC8, 0x88, 0x67, 0x11);
				func_800DEE5C_EDE0C(x, (s16)(height - 0x28), z, 0x50, 0x14);
				func_80135D44_144CF4(alienInstances[arg0].positionX, alienInstances[arg0].positionY, alienInstances[arg0].positionZ, 3.0f);
			}
			else
			{
				sign = (GetTerrainHeightFixed(x, z) >> 8) + 0x14;
				func_800DEA08_ED9B8(x, sign, z, 0x64, 0xA, 0, 0x1E, 0xC8, 0x88, 0x67, 0x11);
				func_80135D44_144CF4(alienInstances[arg0].positionX, alienInstances[arg0].positionY, alienInstances[arg0].positionZ, 2.0f);
			}

			func_80137468_146418(arg0, 0xC);
			alienInstances[arg0].unk3C = 0;
		}

		alienInstances[arg0].speed = 0; if (alienInstances[arg0].flags & ALIEN_FLAG_UNKD) { if (alienInstances[arg0].unk2C != 0) { alienInstances[arg0].unk2C--; } else { alienInstances[arg0].flags &= ~ALIEN_FLAG_UNKD; func_80093AE4_A2A94(arg0, dist); } } else { deltaZ = D_8014DD50[pathNode].unk6; absVal = (-deltaZ < deltaZ) ? deltaZ : -deltaZ; if ((absVal >= (0x2000 - alienTypes[typeIndex].turnRate)) || (dist >= 0xFB) || (dist < 0xFA)) { alienInstances[arg0].unk2C = 8; alienInstances[arg0].flags |= ALIEN_FLAG_UNKD; } } 
		D_8014DD50[pathNext].unkA = func_8009395C_A290C(arg0, alienInstances[arg0].facing);
		D_8014DD50[pathNext].unk8 = func_8009395C_A290C(arg0, (s16)(alienInstances[arg0].facing + 0x4000));
		if (alienInstances[arg0].collisionFlags & 1)
		{
			alienInstances[arg0].collisionCounter++;
		}
	}
	else
	{
		if (alienInstances[arg0].velocityY > 0)
		{
			path3 = &D_8014DD50[pathNext];
			jointPitch = path3->unkAUnsigned;
			if ((s16)jointPitch < 0x1000)
			{
				path3->unkAUnsigned += 0x320;
			}

			jointYaw = path3->unk8Unsigned;
			yawTarget = (s16)jointYaw;
			absVal = (-yawTarget < yawTarget) ? yawTarget : -yawTarget;
			if (absVal >= 0x321)
			{
				sign = (yawTarget > 0) ? 1 : ((yawTarget < 0) ? -1 : 0);
				path3->unk8Unsigned = jointYaw - (sign * 0x320);
			}
			alienInstances[arg0].unk3C = 1;
		}
		else
		{
			terrainPitch = func_8009395C_A290C(arg0, alienInstances[arg0].facing);
			x = func_8009395C_A290C(arg0, (s16)(alienInstances[arg0].facing + 0x4000));


			path3 = &D_8014DD50[pathNext];
			jointPitch = path3->unkAUnsigned;
			if (terrainPitch < (s16)jointPitch)
			{
				path3->unkAUnsigned -= 0x320;
			}
			else
			{
				path3->unkAUnsigned = terrainPitch;
			}

			jointYaw = path3->unk8Unsigned;
			deltaZ = (s16)jointYaw - x;
			absVal = (-deltaZ < deltaZ) ? deltaZ : -deltaZ;
			if (absVal >= 0x321)
			{
				sign = (x > 0) ? 1 : ((x < 0) ? -1 : 0);
				path3->unk8Unsigned = jointYaw + (sign * 0x320);
			}
			else
			{
				path3->unk8Unsigned = x;
			}

			if (alienInstances[arg0].collisionFlags & 0xE)
			{
				alienInstances[arg0].unk3C = 0;
				alienInstances[arg0].flags &= ~(ALIEN_FLAG_FALL | ALIEN_FLAG_UNKD);
				func_80093AE4_A2A94(arg0, dist);
			}
		}

		if (alienInstances[arg0].collisionFlags & 8)
		{
			if (alienInstances[arg0].flags & ALIEN_FLAG_UNKF)
			{
				func_80123AC4_132A74(CurrentPlayerVehicle);
			}
			else
			{
				func_80123E90_132E40(CurrentPlayerVehicle, 0x1F4);
			}

			if (D_80052AD0 == 0)
			{
				D_80157A38 = 0;
			}

			vehicle = CurrentPlayerVehicle;
			func_80137130_1460E0(vehicle, 2, vehicle->positionX, vehicle->positionY, vehicle->positionZ);
		}

		alienInstances[arg0].velocityY += 0x40;
		func_800808F0_8F8A0(arg0, &alienInstances[arg0].direction);
		alienInstances[arg0].facing = alienInstances[arg0].direction;
		if (alienInstances[arg0].collisionFlags & 4)
		{
			alienInstances[arg0].speed = 0;
		}
	}

	if ((s16)D_8014DD50[pathNode].unk6Unsigned) {}
	if ((s16)D_8014DD50[pathNode].unk6Unsigned >= 0x2001)
	{
		D_8014DD50[pathNode].unk6Unsigned = 0x2000;
	}
	else if ((s16)D_8014DD50[pathNode].unk6Unsigned < -0x2000)
	{
		D_8014DD50[pathNode].unk6Unsigned = 0xE000;
	}

	D_8014DD50[path2Index].unk6 = D_8014DD50[pathNode].unk6Unsigned;

	if ((func_80086230_951E0(arg0, pathNode, 0x8000) == 0) && (dist < 0x5DC) && (dist >= 0xC9) && (alienInstances[arg0].hasClearShot != 0) && !(alienInstances[arg0].flags & ALIEN_FLAG_UNKE))
	{
		alienInstances[arg0].facing = (s16)(alienInstances[arg0].facing - D_8014DD50[path2Index].unk6Unsigned);
		if (func_800871CC_9617C(arg0, 0, 0x14) != 0)
		{
			alienInstances[arg0].animCounter = 0;
			alienInstances[arg0].flags |= ALIEN_FLAG_UNKE;
			if (currentLevel) {}
			switch (currentLevel)
			{
			case LEVEL_GREECE:
				alienInstances[arg0].unk1E = 0xC;
				break;
			case LEVEL_JAVA:
				alienInstances[arg0].unk1E = 8;
				break;
			case LEVEL_AMERICA:
				alienInstances[arg0].unk1E = 6;
				break;
			}
		}
		alienInstances[arg0].facing += D_8014DD50[path2Index].unk6Unsigned;
	}

	absVal = alienInstances[arg0].flags;
	if (absVal & ALIEN_FLAG_UNKE)
	{
		pathNode = D_8014DD50[path2Index].unkC;
		path3 = (Unk8014DD50 *)(s32)&D_8014DD50[pathNode];
		secondNode = path3->unkC;
		pathNodes[0] = pathNode;
		pathNodes[1] = secondNode;

		level = currentLevel; level *= 1;
		if (level == LEVEL_GREECE)
		{
			pathResult = func_80081F18_90EC8(arg0, 2, 2, &pathNodes[0], D_8013CAE4_14BA94);
		}
		else
		{
			if (alienInstances[arg0].flags & ALIEN_FLAG_Z)
			{
				pathNodes[0] = secondNode;
			}
			else
			{
				path2Index = ((s8 (*)[8])D_8014DD5C)[path3->unkD << 1][0];
				pathNodes[0] = path2Index;
			}

			if (level == LEVEL_JAVA)
			{
				pathResult = func_80081F18_90EC8(arg0, 1, 2, &pathNodes[0], &D_8013CAEC_14BA9C);
			}
			else
			{
				pathResult = func_80081F18_90EC8(arg0, 1, 2, &pathNodes[0], D_8013CAF0_14BAA0);
			}
		}

		if (pathResult == 2)
		{
			alienInstances[arg0].flags &= ~ALIEN_FLAG_UNKE;
		}
	}

	if (alienInstances[arg0].unk1E != 0)
	{
		alienInstances[arg0].unk1E--;
	}
}

// Mutant behavior/updates specs.unk4C in Greece overlay - just wraps a different generic behavior func
void func_800946A4_A3654(u8 arg0)
{
	func_8008735C_9630C(arg0);
}

// only one call thru func_8009490C_A38BC, an unreferenced duplicate Flea behavior handler
s32 func_800946CC_A367C(u8 arg0, s32 arg1, s32 arg2)
{
	s32 result;

	result = 0;
	alienInstances[arg0].pitch = func_8009395C_A290C(arg0, alienInstances[arg0].facing);
	alienInstances[arg0].roll = func_8009395C_A290C(arg0, (s16)(alienInstances[arg0].facing + 0x4000));
	if (alienInstances[arg0].flags & ALIEN_FLAG_FALL)
	{
		alienInstances[arg0].facing = alienInstances[arg0].direction;
		if (waterLevel < alienInstances[arg0].positionY)
		{
			alienInstances[arg0].velocityY += 0x30;
		}
		if (alienInstances[arg0].collisionFlags & 4)
		{
			alienInstances[arg0].speed = 0;
		}
	}
	else
	{
		alienInstances[arg0].speed = 0;
		if (alienInstances[arg0].unk2C != 0)
		{
			alienInstances[arg0].unk2C--;
		}
		else
		{
			alienInstances[arg0].flags |= ALIEN_FLAG_UNKD | ALIEN_FLAG_FALL;
			alienInstances[arg0].animCounter = 0;
			alienInstances[arg0].velocityY = (s16)arg2;
			alienInstances[arg0].unk2C = (s16)arg1;
			result = 1;
		}
		if (alienInstances[arg0].collisionFlags & 1)
		{
			alienInstances[arg0].collisionCounter++;
		}
	}
	return result;
}

// only one call, thru the unreferenced func immediately below this one
void func_80094808_A37B8(u8 arg0)
{
	s32 sp24;
	AlienInstance *alien;

	alien = &alienInstances[arg0];
	if ((alien->flags & ALIEN_FLAG_UNKE) && (alien->unk2C >= 0xF))
	{
		func_80088760_97710(alien);
	}
	if (alien->unk2C == 0xE)
	{
		sp24 = func_80084F00_93EB0((EntityInstance *)CurrentPlayerVehicle, (EntityInstance *)alien) - vehicleTypes[CurrentPlayerVehicle->typeIndex].collisionRadius - alienTypes[alien->typeIndex].collisionRadius;
		if ((func_80084FE8_93F98(arg0, 0x800) != 0) && (sp24 < 0x8C))
		{
			alien->flags |= ALIEN_FLAG_UNKE;
		}
	}
}

// unreferenced - seems identical to func_802D7FC0_190AD0 and func_802D8830_1F1540 in Java, which both handle Flea enemy updates
void func_8009490C_A38BC(u8 arg0)
{
	s16 sp3C[2];
	AlienInstance *alien;
	s32 sp34;
	s16 tempc;

	alien = &alienInstances[arg0];
	if (alien->unk48 != 0)
	{
		alien->positionY = alien->unk48;
		alien->unk48 = 0;
	}
	sp34 = func_800946CC_A367C(arg0, 0x14, 0x180);
	if (alien->collisionFlags & 8)
	{
		func_80088760_97710(alien);
	}
	if (alien->flags & ALIEN_FLAG_FALL)
	{
		if (sp34 != 0 && !(alien->collisionFlags & 1))
		{
			alien->speed = alienTypes[alien->typeIndex].defaultSpeed;
		}
		func_800808F0_8F8A0(arg0, &alien->direction);
		if (alien->flags & ALIEN_FLAG_UNKD)
		{
			tempc = D_8014DD50[alien->rootJointIndex].unkC;
			sp3C[0] = tempc;
			sp3C[1] = D_8014DD50[tempc].unkD;
			if (func_80081F18_90EC8(arg0, 2, 2, sp3C, &D_8013CB40_14BAF0) == 2)
			{
				alien->flags &= ~ALIEN_FLAG_UNKD;
			}
		}
	}
	else
	{
		func_80094808_A37B8(arg0);
	}
	if ((alien->flags & ALIEN_FLAG_UNKE) && (D_80052A8C & 1))
	{
		alien->flags |= ALIEN_FLAG_HIT_FLASH;
	}
}

// State machine/invincibility flag for Shield Generator levels 1-4
// Shield Generator instance's unk26 tracks number of remaining turrets; unk20 contains invincibility flag
void func_80094AA0_A3A50(u8 arg0, s32 arg1)
{
	s32 pad1;
	EffectRgb sp8;
	sp8 = D_8013CB48_14BAF8;
	alienInstances[arg0].unk2C -= arg1;
	if (alienInstances[arg0].unk2C < 0)
	{
		alienInstances[arg0].unk2C = 0x19;
	}
	if (alienInstances[arg0].unk3D == -1)
	{
		alienInstances[arg0].unk26 = 4;
		alienInstances[arg0].flags |= ALIEN_FLAG_INVINCIBLE;
		alienInstances[arg0].unk3D = 0;
	}
	if (alienInstances[arg0].unk26 == 0)
	{
		alienInstances[arg0].flags &= ~ALIEN_FLAG_INVINCIBLE;
	}
}

// Shield Generator behavior/updates specs.unk48 for levels 1-4
void func_80094B4C_A3AFC(u8 arg0)
{
	func_80137468_146418(arg0, 0x1B);
	func_80094AA0_A3A50(arg0, 1);
}

// Called thru Shield Generator turret behavior - check status of parent Shield Generator?
void func_80094B80_A3B30(u8 arg0)
{
	AlienInstance *inst = &alienInstances[arg0];
	if (alienInstances[inst->parentIndex].flags & ALIEN_FLAG_DEAD)
	{
		func_80088760_97710(inst);
	}
}

// "Gun Emplacement" (Shield Generator turret) behavior/updates specs.unk48 - used in levels 1-4
void func_80094BE0_A3B90(u8 arg0)
{
	u8 sp37;
	u8 typeIndex;
	sp37 = D_8014DD50[alienInstances[arg0].rootJointIndex].unkC;
	func_80094B80_A3B30(arg0);
	alienInstances[arg0].positionY = alienInstances[alienInstances[arg0].parentIndex].positionY;
	if ((func_80085E2C_94DDC(arg0, sp37, 0x4000) == 0) && (alienInstances[arg0].unk1E == 0))
	{
		typeIndex = alienInstances[arg0].typeIndex;
		alienTypes[typeIndex].gun1X = ((((f32)sins(D_8014DD50[sp37].unk6))) / 32768.0) * 50.0;
		alienTypes[typeIndex].gun1Z = ((((f32)coss(D_8014DD50[sp37].unk6))) / 32768.0) * 50.0;
		func_80086A34_959E4(arg0, 0, (func_800870D8_96088(0x80, 0x18) - (u16)D_8014DD50[sp37].unk6));
		alienInstances[arg0].unk24++;
		if (alienInstances[arg0].unk24 == 3)
		{
			alienInstances[arg0].unk24 = 0;
			alienInstances[arg0].unk1E = 0x6E - (currentLevel * 10);
		}
		else
		{
			alienInstances[arg0].unk1E = 0x14;
		}
	}
	if (alienInstances[arg0].unk1E != 0)
	{
		alienInstances[arg0].unk1E--;
	}
}

// unreferenced - identical to func_802D738C_18FE9C in Greece overlay that handles behavior for turret enemy
void func_80094DE0_A3D90(u8 arg0)
{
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
	sp40 = func_80084E54_93E04(CurrentPlayerVehicle, &alienInstances[arg0]);
	if (currentLevel == LEVEL_GREECE)
	{
		sp34 = 0x3C;
	}
	else
	{
		sp34 = 0x1E;
	}
	if (func_80084FE8_93F98(arg0, 0x1000) != 0 && sp40 < 0x7D0)
	{
		alienInstances[arg0].unk26++;
		if ((sp34 + 0x28) < alienInstances[arg0].unk26)
		{
			alienInstances[arg0].unk1E = 0x28;
			alienInstances[arg0].flags &= ~ALIEN_FLAG_UNKE;
			alienInstances[arg0].unk26 = 0;
		}
		if (func_80087188_96138(arg0, 0, 0x28) != 0)
		{
			alienInstances[arg0].animCounter = 0;
			alienInstances[arg0].flags |= (ALIEN_FLAG_UNKG | ALIEN_FLAG_UNKE);
			alienInstances[arg0].flags |= ALIEN_FLAG_UNKD;
			alienInstances[arg0].unk1E = 6;
		}
	}
	else
	{
		if (alienInstances[arg0].unk1E < 0x28)
		{
			alienInstances[arg0].unk1E = 0x28;
		}
		alienInstances[arg0].unk26 = 0x28;
	}
	if (alienInstances[arg0].flags & (ALIEN_FLAG_UNKG | ALIEN_FLAG_UNKD))
	{
		if (alienInstances[arg0].flags & ALIEN_FLAG_Z)
		{
			sp38[0] = sp58;
		}
		else
		{
			sp38[0] = sp5A;
		}
		sp38[1] = sp56;
		if (func_80081F18_90EC8(arg0, 2, 2, sp38, &D_8013CB8C_14BB3C) == 2)
		{
			alienInstances[arg0].flags &= ~ALIEN_FLAG_UNKG;
		}
	}
	if (alienInstances[arg0].unk1E != 0)
	{
		alienInstances[arg0].unk1E--;
	}
}

// unreferenced - wraps HCU behavior
void func_800950A8_A4058(u8 arg0)
{
	func_8008E0D8_9D088(arg0);
}

// unreferenced - wraps HCU behavior
void func_800950D0_A4080(u8 arg0)
{
	func_8008E16C_9D11C(arg0);
}

#pragma weak func_80092A50_A1A00_WordArgs = func_80092A50_A1A00
