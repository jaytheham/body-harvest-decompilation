#include <ultra64.h>
#include "common.h"
#include "core/linker_symbols.h"
#include "overlay_gameplay/outside/linker_symbols.h"
#include "core/17EE0.h"
#include "overlay_gameplay/outside/108BF0.h"
#include "overlay_gameplay/outside/884C0.h"
#include "overlay_gameplay/outside/CFE30.h"
#include "overlay_gameplay/outside/missions.h"
#include "overlay_gameplay/outside/cheats.h"
#include "overlay_gameplay/outside/B49C0.h"
#include "overlay_gameplay/outside/148000.h"
#include "core/53F0.h"
#include "core/1B100.h"
#include "core/12C80.h"
#include "core/1050.h"
#include "overlay_gameplay/outside/trigger.h"
#include "overlay_level/greece/18D7E0.h"

s32 D_8013BA90_14AA40[12] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 0};

s32 D_8013BAC0_14AA70[5][4] = {
	0x00000003, 0x00000009, 0x00000012, 0xFFFFFFFF,
	0x00000004, 0x00000008, 0x00000009, 0x00000010,
	0x00000006, 0x0000000C, 0x00000012, 0xFFFFFFFF,
	0x00000001, 0x00000006, 0x00000009, 0x00000026,
	0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF
};

// AI - Execute mission command opcodes (spawning, flags, etc.)
void func_80073DC0_82D70(s32 arg0) {
	MissionCommand *entry;
	u8 opcode;
	s16 variant;
	u16 rand;
	s16 sp5C;
	s16 sp5A;
	s32 cmd;
	s32 r1;
	s32 alienIdx;
	MissionCommand *waveEntry;

	if (arg0 == 0xFF) {
		return;
	}

	opcode = (entry = &D_801497C8[arg0++])->opcode;
	while (opcode ^ 0xA9) {
		switch (entry->opcode - 0x9C) {
			case 0:
				func_800FD858_10C808(entry->args[0]);
				break;

			case 1:
				func_80073B30_82AE0(entry->args[0]);
				break;

			case 2: {
				waveEntry = &((MissionCommand *)D_80149AF8)[entry->args[1]];
				if (waveEntry->opcode == 0x99) {
					buildingInstances[waveEntry->args[0]].rotationIndex = entry->args[0];
				} else {
					func_80007728_8328(&waveEntry->opcode, &sp5C, &sp5A);
					alienIdx = func_8007956C_8851C(((u8 (*)[2])D_8004D160)[entry->args[0]][0]);
					alienInstances[alienIdx].positionX = sp5C - 0x104;
					alienInstances[alienIdx].positionZ = sp5A;
					((u8 (*)[2])D_8004D160)[entry->args[0]][1] = alienIdx;
				}
				break;
			}

			case 3:
				func_800AF764_BE714(entry->args[0]);
				break;

			case 4: {
				rand = func_800038E0_44E0();
				r1 = func_800038E0_44E0();

				func_800A8A68_B7A18((s16)(((f32)(rand & 0x3FF) + ((f32)CurrentPlayerVehicle->positionX + (D_8003140C * 500.0f))) - 511.0f), CurrentPlayerVehicle->positionY + 0x100, (s16)(((f32)(r1 & 0x3FF) + ((f32)CurrentPlayerVehicle->positionZ + (D_80031404 * 500.0f))) - 511.0f), entry->args[0]);
				break;
			}

			case 6: {
				cmd = entry->args[0];
				if ((cmd >= 0xA5) && (cmd < 0xAC)) {
					variant = cmd - 0xA3;
					if (variant == 3) {
						AddInventoryItem(variant, 10);
						break;
					}
					if (variant == 4) {
						AddInventoryItem(variant, 10);
						break;
					}
					if (variant == 5) {
						AddInventoryItem(variant, 100);
						break;
					}
					if (variant == 6) {
						AddInventoryItem(variant, 5);
						break;
					}
					if (variant == 7) {
						AddInventoryItem(variant, 3);
						break;
					}
					if (variant == 9) {
						AddInventoryItem(variant, 8);
						break;
					}
					AddInventoryItem(variant, -0x8000);
					break;
				}

				if (cmd < 0x65) {
					D_80052B2C->unk30 += cmd * 100;
				} else {
					func_800072CC_7ECC(cmd - 0x64);
				}
				break;
			}

			case 7:
				RunLevelMissionFunction((entry->args[0] - (currentLevel * 20)) + 0x14, 0);
				break;

			case 9:
				D_8004D1B0[entry->args[0]] = 0;
				if (entry->args[0] == 1) {
					D_80149474 = D_80149B48;
					D_8004D1C0 = 0;
				}
				break;

			case 8:
				PlayDialogue((u16)(currentLevel * 50 - (0x32 - entry->args[0])));
				break;
		}

		opcode = (entry = &D_801497C8[arg0++])->opcode;
	}
}

// AI - Reset all mission data structures
void func_80074204_831B4(void)
{
	s32 i;
	u8 a1;
	u8 a2;
	u8 *v0;

	v0 = &D_80149B60[0][0][0];
	i = 0x2580;
	while (i--)
	{
		*v0++ = 0;
	}
	i = 24;
	a2 = 0x64;
	a1 = 0x6E;
	while (i--)
	{
		D_80149B60[i][0][0] = a1;
		D_80149B60[i][1][0] = a2;
		D_80149B60[i][2][0] = a2;
	}
	i = 64;
	while (i--)
	{
		D_8014CEF0[i].flags = (D_8014CEF0[i].flags & 0xFF80) | 0x7F;
	}
	i = 128;
	a1 = 0xFF;
	while (i--)
	{
		D_801494C0[i].unk0 = 0;
		D_801494C0[i].unk1 = a1;
		D_801494C0[i].unk2 = 0;
		D_801494C0[i].unk3 = 0;
		D_801494C0[i].dialogueIndex = a1;
	}
	i = 16;
	while (i--)
	{
		D_8004D1B0[i] = a1;
	}
	i = 192;
	a2 = 0xC1;
	while (i--)
	{
		((u8(*)[2])D_8014CFF0)[i][0] = a2;
		((u8(*)[2])D_8014CFF0)[i][1] = a2;
	}
	i = 16;
	while (i--)
	{
		D_8004D180[i].opcode = a1;
	}
	i = 16;
	while (i--)
	{
		D_80149478[i] = 0;
	}
	i = 16;
	while (i--)
	{
		((MissionCommand *)D_80149AF8)[i].opcode = a1;
	}
	i = 16;
	while (i--)
	{
		((u8(*)[2])D_8004D160)[i][0] = 0;
		((u8(*)[2])D_8004D160)[i][1] = 0;
	}
	i = 24;
	while (i--)
	{
		D_8014D188[i] = 0;
	}

	D_80149470 = 0;
	D_8004D15C = -1;

	D_80149B28 = D_80149B2C = D_80149B30 = D_80149B34 = D_80149B38 = D_80149B40 = D_80149B44 = 0;
	D_80149B3C = 0;

	D_80149B4A = 0;
	D_8014D180 = D_80149B4A;
	D_8014D17E = D_8014D180;
	D_8014D17C = D_8014D17E;
	D_80149B48 = D_8004D14C = D_8014D17C;

	D_80149474 = 0xFF;
	D_8004DC40 = (s8)a1;
}

// AI - Check if byte is a mission object type
int func_8007447C_8342C(u8 temp_t6) {

	return temp_t6 == 0x98 ||
		temp_t6 == 0x9A ||
		temp_t6 == 0x99 ||
		temp_t6 == 0x9B ||
		temp_t6 == 0xAD ||
		temp_t6 == 0xAF;
}

// AI - Check if byte is a command opcode (0x9C-0xA5)
int func_800744E0_83490(u8 arg0) {
	return arg0 >= 0x9C && arg0 < 0xA6;
}

// readMissionByteWithIncrement
// AI - Read next byte from mission data stream
// US func_80074500_834B0 (src: GUESS, high)
// EU func_80074530_84010
u8 ReadMissionByte(void) {
	
	D_801494BC = *D_801494B8;
	D_801494B8 += 1;
	return D_801494BC;
}

// readMissionByteWithIncrementCopy
// AI - Read next byte from mission data stream (returns s32)
s32 func_8007452C_834DC(void) {
	
	D_801494BC = *D_801494B8;
	D_801494B8 += 1;
	return D_801494BC;
}

// readMissionByteWithoutIncrement
// AI - Peek at current byte in mission data stream
// US func_80074558_83508 (src: GUESS, high)
// EU func_80074588_84068
u8 PeekMissionByte(void) {
	D_801494BC = *D_801494B8;
	return D_801494BC;
}

// readMissionObject
// AI - Read a mission object entry from stream
// US func_80074578_83528 (src: GUESS, medium)
// EU func_800745A8_84088
void ReadMissionObject(u8 *arg0) {
	arg0[0] = ReadMissionByte();

	switch (arg0[0]) {
		case 0x98:
			break;
		case 0x99:
		case 0x9A:
		case 0x9B:
		case 0xAF:
			arg0[1] = func_8007452C_834DC();
			break;
		case 0xAD:
			arg0[1] = func_8007452C_834DC();
			arg0[2] = func_8007452C_834DC();
			break;
	}
}

// AI - Read random object entry, return its index
s32 func_800745F0_835A0(void) {
	ReadMissionObject(&D_80149AF8[D_80149B40 * 3]);
	return D_80149B40++ & 0xFF;
}

// AI - Write a parsed mission command to command buffer
// US func_8007463C_835EC (src: GUESS, high)
// EU func_8007466C_8414C
void ParseMissionCommand(void) {
	u8 *entry;

	entry = &D_801497C8[D_80149B30].opcode;
	if (++D_80149B30 >= 0xFE) {
		osSyncPrintf("**** ERROR: MISSION COMMANDS OVERFLOW ****\n");
		D_80149B4A = 1;
	}
	entry[0] = ReadMissionByte();
	entry[1] = func_8007452C_834DC();
	if (entry[0] == 0x9E) {
		if (PeekMissionByte() == 0xB4) {
			ReadMissionByte();
			entry[2] = func_800745F0_835A0();
		}
	} else {
		entry[2] = 0;
	}
}

// AI - Write terminator command (0xA9) to command buffer
// US func_800746F8_836A8 (src: GUESS, medium)
void WriteMissionTerminator(void) {
	u8 *temp_a1;

	temp_a1 = &D_801497C8[D_80149B30].opcode;
	if (++D_80149B30 >= 0xFE) {
		osSyncPrintf("**** ERROR: MISSION COMMANDS OVERFLOW ****\n", temp_a1);
		D_80149B4A = 1;
	}
	*temp_a1 = 0xA9;
}

// readMissionByteWithIncrementCopyWrapper
// AI - Read character/actor ID from mission stream
void func_80074768_83718(void) {
	D_8004D160[D_80149B44 * 2] = func_8007452C_834DC();
	D_80149B44 += 1;
}

// AI - Read weighted random object table and select entry
// US func_800747A8_83758 (src: GUESS, high)
// EU func_800747D8_842B8
void ParseRandomObject(void)
{
	s32 sum;
	s32 randomValue;
	s32 selectedIndex;

	sum = 0;
	selectedIndex = 0;
	while (PeekMissionByte() != 0x87)
	{
		randomValue = ReadMissionByte();
		sum += randomValue;
		if (selectedIndex >= 16)
		{
			osSyncPrintf("ERROR: SCRATCH SPACE OVERFLOW\n");
		}
		D_80149B50[selectedIndex] = randomValue;
		ReadMissionObject(&D_80149AC8[selectedIndex++].opcode);
	}

	randomValue = func_800038E0_44E0() % sum;
	selectedIndex = -1;
	while (randomValue >= 0)
	{
		randomValue -= D_80149B50[++selectedIndex];
	}
	if (D_80149B38 >= 0x10)
	{
		osSyncPrintf("ERROR: RANDOM OBJECT OVERFLOW\n");
		D_80149B4A = 1;
	}
	D_8004D180[D_80149B38] = D_80149AC8[selectedIndex];
	D_80149B38++;
}

// AI - Read map/tile data chunks from mission stream
void func_80074970_83920(void)
{
	s32 i;
	s32 chunkIndex;
	u8 curBC;
	chunkIndex = -1;
	if (PeekMissionByte() != 0xB7)
	{
		if (D_801494BC != 0xAC)
		{
			if (D_801494BC != 0xAE)
			{
				do
				{
					if (D_801494BC == 0x90)
					{
						chunkIndex += 1;
						i = 0;
						ReadMissionByte();
					}
					D_80149B60[D_80149B48][chunkIndex][i] = ReadMissionByte();
					i += 1;
					if ((D_801494BC == 0x80) || (D_801494BC == 0x81))
					{
						D_80149B60[D_80149B48][chunkIndex][i] = ReadMissionByte();
						i++;
					}
					if (PeekMissionByte() == 0xB7)
						break;
					if (D_801494BC == 0xAC)
						break;
				} while (D_801494BC != 0xAE);
			}
		}
	}
	if (chunkIndex >= 4)
	{
		func_800078E4_84E4(D_80149B48, &D_8004D15C);
	}
}

// readMissionInfo
// AI - Read mission info entries with type flags
// US func_80074B2C_83ADC (src: GUESS, high)
// EU func_80074B5C_8463C
void ParseMissionInfo(void) {
	MissionInfo *entry;
	u8 cmd;

	cmd = PeekMissionByte();
	while ((cmd == 0xAC) || (D_801494BC == 0xAE)) {
		if (D_801494BC == 0xAE) {
			D_8014D188[D_80149B48] += 1;
		}

		ReadMissionByte();
		if (D_80149B34 >= 0x3F) {
			osSyncPrintf("**** ERROR: MISSION INFO OVERFLOW ****\n");
			D_80149B4A = 1;
		}

		entry = &D_8014CEF0[D_80149B34], D_80149B34 += 1;
		if (D_801494BC == 0xAC) {
			entry->flags &= 0xFF7F;
		} else {
			entry->flags = (entry->flags & 0xFF7F) | 0x80;
		}

		entry->flags = (D_80149B48 & 0xFF & 0x7F) | (entry->flags & 0xFF80);
		ReadMissionObject(entry->command);
		cmd = PeekMissionByte();
	}
}

// guess_readMissionCondition
// AI - Read game conditions for a mission
// US func_80074CA0_83C50 (src: GUESS, high)
// EU func_80074CD0_847B0
void ParseGameConditions(void) {
	if ((PeekMissionByte() == 0xB7) || (D_801494BC == 0x82) || (D_801494BC == 0x83) || (D_801494BC == 0x85) ||
		(D_801494BC == 0x86) || (D_801494BC == 0x87) || (D_801494BC == 0x90) || (D_801494BC == 0xAC) ||
		(D_801494BC == 0xAE) || (D_801494BC == 0x84)) {
		return;
	}

	for (;;) {
		if (D_80149B2C >= 0xFE) {
			osSyncPrintf("**** ERROR: GAME CONDITION OVERFLOW ****\n");
			D_80149B4A = 1;
		}

		D_801497C4 = &D_8004D348[D_80149B2C++];

		if (PeekMissionByte() == 0x88) {
			ReadMissionByte();
		}

		if (func_8007447C_8342C(PeekMissionByte()) != 0) {
			ReadMissionObject(*D_801497C4);
			(*D_801497C4)[8] = ReadMissionByte();

			if (((*D_801497C4)[8] == 0x89) || ((*D_801497C4)[8] == 0x8A)) {
				(*D_801497C4)[6] = func_8007452C_834DC();
				if (ReadMissionByte() != 0x8B) {
					osSyncPrintf("**** ERROR: TILES_FROM EXPECTED ****\n");
				}

				ReadMissionObject(&(*D_801497C4)[3]);
			} else if (((*D_801497C4)[8] == 0x91) || ((*D_801497C4)[8] == 0x92)) {
				ReadMissionObject(&(*D_801497C4)[3]);
			}
		} else if ((D_801494BC == 0xB3) || (D_801494BC == 0xB2)) {
			(*D_801497C4)[8] = ReadMissionByte();
		} else {
			(*D_801497C4)[8] = ReadMissionByte();
			(*D_801497C4)[6] = func_8007452C_834DC();

			if ((*D_801497C4)[8] == 0x94) {
				if (ReadMissionByte() == 0x89) {
					(*D_801497C4)[8] = 0xA6;
					(*D_801497C4)[7] = func_8007452C_834DC();
				} else if (D_801494BC == 0x8A) {
					(*D_801497C4)[8] = 0xA7;
					(*D_801497C4)[7] = func_8007452C_834DC();
				} else {
					osSyncPrintf("**** ERROR: TIMER COMPARATOR EXPECTED ****\n");
				}

				if (ReadMissionByte() != 0x97) {
					osSyncPrintf("**** ERROR: SECONDS EXPECTED ****\n");
				}
			}
		}

		currentMissionEntry->unk3++;

		if ((PeekMissionByte() == 0xB7) || (D_801494BC == 0x82) || (D_801494BC == 0x83) || (D_801494BC == 0x85) ||
			(D_801494BC == 0x86) || (D_801494BC == 0x87) || (D_801494BC == 0x90) || (D_801494BC == 0xAC) ||
			(D_801494BC == 0xAE) || (D_801494BC == 0x84)) {
			return;
		}
	}
}

// readMissionConditions
// AI - Read mission conditions and link to mission IDs
// US func_80074FA8_83F58 (src: GUESS, high)
// EU func_80074FD8_84AB8
void ParseMissionConditions(void) {
	s32 count;
	u8 cmd;

	while (1) {
		count = D_80149B28;
		if (count >= 0x7F) {
			osSyncPrintf("**** ERROR: MISSION CONDITION OVERFLOW ****\n");
			D_80149B4A = 1;
			count = D_80149B28;
		}

		currentMissionEntry = &D_801494C0[count]; D_80149B28 = count + 1;
		currentMissionEntry->unk1 = D_80149B48;
		currentMissionEntry->unk2 = D_80149B2C;
		currentMissionEntry->unk3 = 0;
		currentMissionEntry->dialogueIndex = 0xFF;

		cmd = PeekMissionByte();
		switch (cmd) {
			case 0xB7:
				currentMissionEntry->unk0 = 1;
				ReadMissionByte();
				break;
			case 0x82:
				currentMissionEntry->unk0 = 2;
				ReadMissionByte();
				break;
			case 0x83:
				currentMissionEntry->unk0 = 3;
				ReadMissionByte();
				break;
			case 0x84:
			case 0x85:
			case 0x86:
				D_80149B28 -= 1;
				return;
		}

		ParseGameConditions();
	}
}

// AI - Link success conditions to command sequences
void func_80075148_840F8(void)
{
	MissionCondEntry *entry;
	s16 matchId;
	s32 count;
	s32 new_var2;
	s32 new_var;
	count = D_80149B28;
	if (count--)
	{
		entry = &D_801494C0[count], matchId = D_80149B48; do
		{
			if ((entry->unk1 == matchId) && (entry->unk0 == 1))
			{
				entry->dialogueIndex = (u8)D_80149B30;
			}
			entry--;
		} while (count--);
	}
	while (func_800744E0_83490(PeekMissionByte()))
	{
		ParseMissionCommand();
	}

	WriteMissionTerminator();
}

// AI - Link failure conditions to command sequences
void func_80075210_841C0(void)
{
	MissionCondEntry *entry;
	s16 matchId;
	s32 count;
	count = D_80149B28;
	if (count--)
	{
		entry = &D_801494C0[count], matchId = D_80149B48; do
		{
			if ((entry->unk1 == matchId) && (entry->unk0 == 2))
			{
				entry->dialogueIndex = (u8)D_80149B30;
			}
			entry--;
		} while (count--);
	}
	while (func_800744E0_83490(PeekMissionByte()))
	{
		ParseMissionCommand();
	}

	WriteMissionTerminator();
}

// AI - Link special conditions to command sequences
void func_800752D8_84288(void)
{
	MissionCondEntry *entry;
	s16 matchId;
	s32 count;
	count = D_80149B28;
	if (count--)
	{
		entry = &D_801494C0[count], matchId = D_80149B48; do
		{
			if ((entry->unk1 == matchId) && (entry->unk0 == 3))
			{
				entry->dialogueIndex = (u8)D_80149B30;
			}
			entry--;
		} while (count--);
	}
	while (func_800744E0_83490(PeekMissionByte()))
	{
		ParseMissionCommand();
	}

	WriteMissionTerminator();
}

// AI - Read dialogue condition entries from stream
// US func_800753A0_84350 (src: GUESS, high)
// EU func_800753D0_84EB0
void ParseDialogueConditions(void)
{
	u8 *temp;
	s32 i;
	temp = &D_8004D342;
	i = 0x3F;
	do
	{
		*temp = 0;
		temp -= 6;
	} while (i--);
	if (PeekMissionByte() == 0xB7)
	{
		do
		{
			i = D_80149B3C;
			currentMissionEntry = &D_8004D1C8[i]; D_80149B3C++;
			currentMissionEntry->unk0 = 4;
			currentMissionEntry->unk2 = (u8)D_80149B2C;
			currentMissionEntry->unk3 = 0;
			ReadMissionByte();
			if (ReadMissionByte() == 0xB9)
			{
				currentMissionEntry->unk1 = (u8)func_8007452C_834DC();
				ReadMissionByte();
				if (PeekMissionByte() == 0x94)
				{
					ReadMissionByte();
					ReadMissionByte();
					ReadMissionByte();
					currentMissionEntry->delaySeconds = (u8)func_8007452C_834DC();
					ReadMissionByte();
				}
				else
				{
					currentMissionEntry->delaySeconds = 3;
				}
				ParseGameConditions();
				if ((currentMissionEntry->unk1 < 0x46) || (currentMissionEntry->unk1 >= 0x48))
				{
					osSyncPrintf("**** WARNING: UNKNOWN MESSAGE FORMAT IN MISSION %d\n", D_80149B48);
				}
			}
			else
			{
				ReadMissionByte();
				ReadMissionByte();
				ReadMissionByte();
				ReadMissionByte();
				currentMissionEntry->unk1 = (u8)func_8007452C_834DC();
				ParseGameConditions();
			}
			ReadMissionByte();
			ReadMissionByte();
			currentMissionEntry->dialogueIndex = (u8)(func_8007452C_834DC() - 1);
		} while (PeekMissionByte() == 0xB7);
	}
}

// AI - Reads one byte pair per wave into D_8014CFF0: the wave to start when this wave fails, then when it succeeds
// (0x93 = none; used by trigger.c "Wave failed %d" / "Wave successful %d")
// US func_80075574_84524 (src: GUESS, medium)
// EU func_800755A4_85084
void ParseFollowUpWaves(void) {
	s32 sp24[1];
	u8 *var_s0;

	sp24[0] = 0;
	if (PeekMissionByte() != 0x87) {
		var_s0 = &D_8014CFF0[sp24[0] * 2];
		do {
			var_s0[0] = ReadMissionByte();
			var_s0[1] = ReadMissionByte();
			var_s0 += 2;
		} while (PeekMissionByte() != 0x87);
	}
}

// AI - Clear all mission/dialogue conditions
// only called during full human meter game over sequence
void func_800755E0_84590(void)
{
	s32 i;
	func_80074204_831B4();
	for (i = 0; i < 0x40; i++)
	{
		D_8004D1C8[i].unk0 = 0;
	}

	D_8004D150 = 0;
}

// AI - Check and mark completed missions for current level
void func_8007562C_845DC(void)
{
	s32 i;

	for (i = 0; i < 4; i++)
	{
		if ((D_8013BAC0_14AA70[currentLevel - 1][i] >= 0) && (func_80076208_851B8(D_8013BAC0_14AA70[currentLevel - 1][i]) != 0))
		{
			func_800078E4_84E4(D_8013BAC0_14AA70[currentLevel - 1][i], &D_8004D150);
		}
	}
}

// AI - Parse entire mission data blob
// US func_800756DC_8468C (src: GUESS, high)
// EU func_8007570C_851EC
void ParseMissionFile(void) {
	u8 *missionStart;

	D_801494B8 = &missions;
	missionStart = D_801494B8;

	func_80074204_831B4();

	if (PeekMissionByte() != 0xA8) {
		if ((D_801494BC != 0x90) && (D_801494BC != 0xB0)) {
			osSyncPrintf("**** ERROR: NOT A MISSION FILE ****\n");
			goto doneParsing;
		}
	}

	if (PeekMissionByte() == 0xA8) {
		do {
			ReadMissionByte();
			func_80074768_83718();
		} while (PeekMissionByte() == 0xA8);
	}

	if (PeekMissionByte() == 0x87) {
		ReadMissionByte();
	}

	if (PeekMissionByte() == 0xB0) {
		do {
			ReadMissionByte();
			ParseRandomObject();
		} while (PeekMissionByte() == 0xB0);
	}

	if (PeekMissionByte() == 0x87) {
		ReadMissionByte();
	}

	if (PeekMissionByte() != 0x87) {
		do {
			D_80149470 += 1;

			if (PeekMissionByte() == 0x90) {
				func_80074970_83920();
			} else {
				func_800078CC_84CC(D_80149B48, &D_8004D15C);
			}

			ParseMissionInfo();
			ParseMissionConditions();

			if (PeekMissionByte() == 0x84) {
				ReadMissionByte();
				func_80075148_840F8();
			}

			if (PeekMissionByte() == 0x85) {
				ReadMissionByte();
				func_80075210_841C0();
			}

			if (PeekMissionByte() == 0x86) {
				ReadMissionByte();
				func_800752D8_84288();
			}

			D_80149B48 += 1;
			if (D_80149B48 >= 0x19) {
				osSyncPrintf("**** ERROR: TOO MANY MISSIONS ****\n");
				D_80149B4A = 1;
			}
		} while (PeekMissionByte() != 0x87);
	}

	ReadMissionByte();
	ParseDialogueConditions();
	ReadMissionByte();
	ParseFollowUpWaves();

	if (D_80149B4A != 0) {
		osSyncPrintf("\n");
		osSyncPrintf("  Number of Missions: %4d out of %d\n", D_80149B48, 0x18);
		osSyncPrintf("  Mission Conditions: %4d out of %d\n", D_80149B28, 0x80);
		osSyncPrintf(" Dialogue Conditions: %4d out of %d\n", D_80149B3C, 0x40);
		osSyncPrintf("     Game Conditions: %4d out of %d\n", D_80149B2C, 0xFF);
		osSyncPrintf("            Commands: %4d out of %d\n", D_80149B30, 0xFE);
		osSyncPrintf("     Map information: %4d out of %d\n", D_80149B34, 0x40);
		osSyncPrintf("      Random objects: %4d out of %d\n", D_80149B38, 0x10);
		osSyncPrintf("     Command objects: %4d out of %d\n", D_80149B40, 0x10);
		osSyncPrintf("          Characters: %4d out of %d\n", D_80149B44, 0x10);
		osSyncPrintf("Size of mission data: %4d out of %d\n", (s32)(D_801494B8 - missionStart), 0x800);
	}

doneParsing:
	switch (currentLevel) {
		case LEVEL_GREECE:
			RunLevelMissionFunction(0x12, 0); // func_802D4E28_18D938
			break;
		case LEVEL_JAVA:
			RunLevelMissionFunction(0x13, 0); // func_802D4E6C_1EDB7C
			break;
		case LEVEL_AMERICA: // func_802D4DD4_254514
		case LEVEL_SIBERIA: // func_802D5980_2B7DB0
		case LEVEL_COMET: // func_802D4F4C_31909C
			RunLevelMissionFunction(0, 0);
			break;
	}
}

// AI - Evaluate mission conditions and trigger callbacks
void func_80075AA4_84A54(void) {
	s32 condCount;
	s32 i;
	s32 *callback;
	MissionCondEntry *cond;

	if (D_8004771E == 10) {
		RunLevelMissionFunction(D_8004771C, 0);
		D_8004771E = 9;
	}

	switch (currentLevel) {
	case LEVEL_GREECE:
		if ((func_8000726C_7E6C(0x15) != 0) && (func_801393A0_148350(8) == 0)) {
			AddInventoryItem(8, -0x8000);
		}
		break;
	case LEVEL_JAVA:
		break;
	}

	if ((u32)D_80052A8C >= 0xDD) {
		guess_checkMissions();
	}

	{
		u8 *slot;
		s32 ageCount;

		ageCount = 14;
		if (((u32)D_80052A8C % 20) == 0) {
			slot = &D_8004D1B0[14];
			do {
					if (*slot != -1) {
						*slot = *slot + 1;
					}
					slot--;
				} while (ageCount--);
			}
		}

		condCount = D_80149B28;
		if (condCount--) {
			cond = &D_801494C0[condCount]; do {
				currentMissionEntry = cond;
				D_80149B48 = currentMissionEntry->unk1;

				do {
				if (currentMissionEntry->unk0 != 0) {
					if (currentMissionEntry->unk0 == 1) {
						if (func_800078B8_84B8(currentMissionEntry->unk1, &D_8004D150) != 0) {
							break;
						}
						if (func_800078B8_84B8(currentMissionEntry->unk1, &missionCompleteSet) != 0) {
							break;
						}
						if (func_800078B8_84B8(currentMissionEntry->unk1, &missionFailSet) != 0) {
							break;
						}
					} else {
						if (func_800078B8_84B8(currentMissionEntry->unk1, &D_8004D150) == 0) {
							break;
						}
					}

					{
						i = currentMissionEntry->unk3;
						D_801497C4 = &D_8004D348[currentMissionEntry->unk2];
						if (i--) {
							do {
								if (func_800081D4_8DD4(*D_801497C4) == 0) {
									break;
								}

								D_801497C4++;

								if (i == 0) {
									switch (currentMissionEntry->unk0) {
									case 1:
										if (func_800078B8_84B8(currentMissionEntry->unk1, &D_8004D15C) == 0) {
											D_8004D14C = 0x73;
										}

										if (D_80149B60[currentMissionEntry->unk1][0][0] != 0x6E) {
											func_8001A598_1B198(D_80149B60[currentMissionEntry->unk1][0]);
										}

										__dummy();
										func_800078CC_84CC(currentMissionEntry->unk1, &D_8004D150);
										func_80073DC0_82D70(currentMissionEntry->dialogueIndex);
										break;
									case 2:
										func_8007643C_853EC(currentMissionEntry->unk1);
										break;
									case 3:
										func_800765C4_85574(currentMissionEntry->unk1);
										break;
									}
								}
							} while (i--);
						}
					}
				}

			} while (0);
		i = condCount--; cond--;
		} while (i);
	}

	{
		for (condCount = 16; condCount--;) {
			callback = &D_80149478[condCount];
			if (*callback != 0) {
				((void (*)(void))*callback)();
			}
		}
	}
}

// AI - Post-process mission cleanup and bitmask building
void func_80075E50_84E00(void)
{
	u8 vehicleId;
	s32 count;
	MissionCommand *cmd;
	s32 bitId;
	u8 *stream;
	s32 has83After82;
	u8 val;
	u32 bitmask[8];

	stream = &missions;
	cmd = D_801497C8;
	count = D_80149B30;
	has83After82 = 0;
	for (; count--; cmd++)
	{
		switch (cmd->opcode)
		{
		case 0x9C:
			vehicleId = cmd->args[0];
			if (vehicleInstances[vehicleId].fuel == 1)
			{
				AddShield(2, vehicleId);
			}
			else
			{
				vehicleInstances[vehicleId].flags &= 0x7FFF;
			}
			break;
		default:
			continue;
		}
	}
	func_800FAD10_109CC0();
	count = 8;
	while (count--)
	{
		D_8014D1B8[count] = 0;
	}
	count = 0x40;
	while (count--)
	{
		if (D_8014CEF0[count].command[0] == 0x99)
		{
			bitId = D_8014CEF0[count].command[1];
			D_8014D1B8[bitId >> 5] |= 1 << (bitId & 0x1F);
		}
	}
	count = 0x800;
	while (count--)
	{
		if (stream[0] == 0x82 && stream[1] == 0x99 && stream[3] == 0x8E)
		{
			bitId = stream[2];
			bitmask[bitId >> 5] |= 1 << (bitId & 0x1F);
		}
		stream++;
	}
	count = 8;
	while (count--)
	{
		D_8014D1B8[count] &= bitmask[count];
	}
	stream = &missions;
	count = 0x800;
	while (count--)
	{
		val = *stream++;
		if (val == 0x82)
		{
			has83After82 = 0;
		}
		if (val == 0x83)
		{
			if (has83After82 == 1)
			{
				/* Keep the true constant live through IDO register allocation. */
			}
			if (!has83After82)
			{
				has83After82 = 1;
			}
		}
	}
}

// AI - Check if mission category is unlocked
s32 func_80076088_85038(s32 arg0) {
	switch (arg0) {
		case 0:
			return 1;
		case 1:
			return func_8000726C_7E6C(0xC);
		case 2:
			return 0;
		case 3:
			return func_8000726C_7E6C(1);
		case 4:
			return func_8000726C_7E6C(0xF);
		case 5:
			return func_8000726C_7E6C(0x20);
		case 6:
			return func_8000726C_7E6C(3);
		case 7:
			return func_8000726C_7E6C(0x30);
		case 8:
			return func_8000726C_7E6C(0x20);
		case 9:
			return func_8000726C_7E6C(0x1F);
		case 10:
			return func_8000726C_7E6C(0x22);
		case 11:
			return func_8000726C_7E6C(0x26);
		case 12:
			return func_8000726C_7E6C(0x1E);
		case 13:
			return func_8000726C_7E6C(0x24);
		case 14:
			return func_8000726C_7E6C(2);
		case 15:
			return func_8000726C_7E6C(0x23);
		case 16:
			return func_8000726C_7E6C(0x36);
		case 17:
			return func_8000726C_7E6C(0x21);
	}
}

// AI - Check if mission ID is in active list
s32 func_80076208_851B8(s32 arg0)
{
	return func_800078B8_84B8(arg0, &D_8004D150);
}

// AI - Register a mission callback function
// US func_8007622C_851DC (src: GUESS, high)
// EU func_8007625C_85D3C
void AddMissionCallback(s32 arg0)
{
	s32 v1;

	v1 = 0x10;
	while (v1--)
	{
		if (arg0 == D_80149478[v1])
		{
			return;
		}
	}

	v1 = 0x10;
	while (v1-- && D_80149478[v1] != 0)
	{
	}
	D_80149478[v1] = arg0;
}

// Remove the current callback from the list of callbacks
// AI - Remove a mission callback from list
void func_800762A8_85258(void(*callback))
{
	s32 i;
	for (i = 0x10; i--;)
	{
		if ((s32)callback == D_80149478[i])
		{
			D_80149478[i] = 0;
			break;
		}
	}
}

// AI - Activate all secondary mission entries
void func_800762E0_85290(void)
{
	s32 *ptr154 = &missionCompleteSet;
	s32 *ptr150 = &D_8004D150;
	{ u8 *entry = &D_801497BA; s32 i = 0x7F; do {
			if ((entry[0] == 2) && (func_80076208_851B8(entry[1]) != 0))
			{
				func_800078E4_84E4(entry[1], ptr150);
				func_800078CC_84CC(entry[1], ptr154);
				func_80073DC0_82D70(entry[4]);
			}
			entry -= 6;
		} while (i--);
	}
	D_80149474 = 0xFF;
}

// AI - Activate all special mission entries
void func_80076390_85340(void)
{
  s32 *ptr158 = &missionFailSet;
  s32 *ptr150 = &D_8004D150;
 { u8 *entry = &D_801497BA; s32 i = 0x7F; do { if ((entry[0] == 3) && (func_80076208_851B8(entry[1]) != 0)) {
		func_800078E4_84E4(entry[1], ptr150);
		func_800078CC_84CC(entry[1], ptr158);
		func_80073DC0_82D70(entry[4]);
	  }
	  entry -= 6;
	}
	while (i--);
  }
  func_80013460();
}

// AI - Handle mission failure with effects
s32 func_8007643C_853EC(s32 arg0)
{
	s32 i;
	MissionCondEntry *foundEntry;

	if (func_800078B8_84B8(arg0, &D_8004D150) != 0)
	{
		i = 0x80;
	}
	else
	{
		return -1;
	}

	while (i-- && ((foundEntry = &D_801494C0[i])->unk0 != 2 || arg0 != foundEntry->unk1))
	{
	}
	if (arg0 == D_80149474)
	{
		D_80149474 = 0xFF;
	}

	if (i != -1)
	{
		switch (D_80149B60[arg0][1][0])
		{
		case 0x64:
			if (func_800078B8_84B8(arg0, &D_8004D15C) == 0)
			{
				QueueMessage(0xB);
			}
			break;
		case 0x6E:
			break;
		default:
			func_8001A598_1B198(D_80149B60[arg0][1]);
			break;
		}
		func_80073DC0_82D70(foundEntry->dialogueIndex);
	}

	func_800078E4_84E4(arg0, &D_8004D150);
	func_800078CC_84CC(arg0, &missionCompleteSet);
	return 0;
}

// AI - Handle mission success with effects
s32 func_800765C4_85574(s32 arg0)
{
	s32 i;
	MissionCondEntry *foundEntry;

	if (func_800078B8_84B8(arg0, &D_8004D150) != 0)
	{
		i = 0x80;
	}
	else
	{
		return -1;
	}

	while (i-- && ((foundEntry = &D_801494C0[i])->unk0 != 3 || arg0 != foundEntry->unk1))
	{
	}
	if (arg0 == D_80149474)
	{
		D_80149474 = 0xFF;
	}

	if (i != -1)
	{
		switch (D_80149B60[arg0][2][0])
		{
		case 0x64:
			if (func_800078B8_84B8(arg0, &D_8004D15C) == 0)
			{
				QueueMessage(0xC);
			}
			break;
		case 0x6E:
			break;
		default:
			func_8001A598_1B198(D_80149B60[arg0][2]);
			break;
		}
		func_80073DC0_82D70(foundEntry->dialogueIndex);
	}

	func_800078E4_84E4(arg0, &D_8004D150);
	func_800078CC_84CC(arg0, &missionFailSet);
	func_80013460();
	return 0;
}

// AI - Fail all active missions
void func_80076754_85704(void)
{
	s32 var_s0;
	var_s0 = 0x17;
	do
	{
		func_8007643C_853EC(var_s0);
	} while (var_s0--);
	missionFailSet = 0;
	missionCompleteSet = -1;
}

// AI - Mark a specific mission as completed
void func_8007679C_8574C(s16 arg0) {
	MissionCondEntry *entry;
	s32 i;

	entry = D_801494C0;
	i = 0x80;
	while (i--) {
		if (entry->unk1 == arg0 && entry->unk0 == 1) {
			func_80073DC0_82D70(entry->dialogueIndex);
			break;
		}
		entry++;
	}
	func_800078CC_84CC(arg0, &D_8004D150);
}

// placeholder/stub for unused slots in the mission/event tables in the level overlays
// US func_80076820_857D0
void EmptyMission() {}
