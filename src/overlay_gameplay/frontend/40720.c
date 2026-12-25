#include <ultra64.h>
#include <stddef.h>
#include "common.h"
#include "core/FD80.h"
#include "core/linker_symbols.h"
#include "core/world_tables.h"
#include "linker/segmented_assets.h"
#include "overlay_gameplay/frontend/data_61D50.h"
#include "overlay_gameplay/frontend/data_62550.h"
#include "overlay_gameplay/frontend/data_62650.h"
#include "overlay_gameplay/frontend/data_63850.h"
#include "overlay_gameplay/frontend/data_64750.h"
#include "overlay_gameplay/frontend/linker_symbols.h"
#include "overlay_gameplay/outside/linker_symbols.h"
#include "core/AD60.h"
#include "core/E830.h"
#include "overlay_gameplay/frontend/4DC90.h"
#include "overlay_gameplay/frontend/52690.h"
#include "overlay_gameplay/frontend/40720.h"
#include "overlay_gameplay/frontend/mod_publisher_tag.h"
#include "overlay_gameplay/frontend/mod_super_logo.h"
#include "core/loader.h"
#include "core/53F0.h"
#include "core/12C80.h"
#include "core/1050.h"
#include "40720.h"

typedef enum FrontEndState
{
		FE_STATE_INTRO_MOVIE = 0,
		FE_STATE_FILE_SELECT = 1,
		FE_STATE_INVALID_2 = 2,
		FE_STATE_CHOOSE_FILE_NAME = 3,
		FE_STATE_FILE_DETAILS = 4,
		FE_STATE_INVALID_5 = 5,
		FE_STATE_INVALID_6 = 6,
		FE_STATE_START_GAMEPLAY = 7,
		FE_STATE_FILE_OPTIONS = 8,
		FE_STATE_START_DEMO = 9,
		FE_STATE_UNUSED_START_GAMEPLAY_1 = 0xa,
		FE_STATE_UNUSED_START_GAMEPLAY_2 = 0xb,
		FE_STATE_UNUSED_START_GAMEPLAY_3 = 0xc,
		FE_STATE_CHANGE_AIM_OPTION = 0xd,
		FE_STATE_CHANGE_BLOOD_OPTION = 0xe,
		FE_STATE_REPLAY_LEVEL_SELECT = 0xf,
		FE_STATE_HIGH_SCORES = 0x10,
		FE_STATE_CHANGE_SFX_OPTION = 0x11,
		FE_STATE_CHANGE_MUSIC_OPTION = 0x12,
		FE_STATE_DELETE_FILE = 0x13,
		FE_STATE_COPY_FILE = 0x14,
		FE_STATE_PRESS_START = 0x15,
		FE_STATE_INVALID_16 = 0x16,
		FE_STATE_REPLAY_BOSS_SELECT = 0x17,
		FE_STATE_LANGUAGE_SELECT = 0x18
} FrontEndState;

// Frontend animation/frame data
s16 D_800946E0_64B90[0x70] = {
	0x0000, 0x0000, 0xFFF2, 0xFFF8, 0x0000, 0x0000, 0x0000, 0x0000,
	0x0103, 0x0000, 0xFFF8, 0xFFC0, 0x0008, 0x0000, 0x0000, 0x0000,
	0x01FF, 0x0000, 0xFFF8, 0xFFC4, 0xFFFD, 0x0000, 0x0000, 0x0000,
	0xFFFF, 0x0000, 0x0012, 0xFFF8, 0x0001, 0x0000, 0x0000, 0x0000,
	0x0103, 0x0000, 0x0005, 0xFFC1, 0x0006, 0x0000, 0x0000, 0x0000,
	0x01FF, 0x0000, 0x0002, 0xFFC3, 0xFFFF, 0x0000, 0x0000, 0x0000,
	0xFFFF, 0x0000, 0x0000, 0x000C, 0x0000, 0x0000, 0x0000, 0x0000,
	0x01FF, 0x0000, 0x0000, 0x0032, 0x0004, 0x0000, 0x0000, 0x0000,
	0x0102, 0x0000, 0x0000, 0x000F, 0x0002, 0x0000, 0x0000, 0x0000,
	0xFFFF, 0x0000, 0xFFE6, 0x002C, 0xFFFE, 0x0000, 0x0000, 0x0000,
	0x0103, 0x0000, 0xFFF1, 0xFFD8, 0xFFF9, 0x0000, 0x0000, 0x0000,
	0x01FF, 0x0000, 0xFFFA, 0xFFDA, 0x0015, 0x0000, 0x0000, 0x0000,
	0xFFFF, 0x0000, 0x001A, 0x002B, 0xFFFD, 0x0000, 0x0000, 0x0000,
	0x01FF, 0x0000, 0x000C, 0xFFD9, 0xFFFB, 0x0000, 0x0000, 0x0000,
};

// Weapon selection text pointers
s32 D_800947C0_64C70[6] = {
	0x01FF0000, 0x0007FFDB, 0x00150000, 0x00000000, 0xFFFF0000, (s32)"",
};
char *fuelLabels[3] = { // (US D_800947D8_64C88) (src: GUESS, high)
	"Fuel", "Carburant", "Sprit",
};
char *vehicleWeapon1Labels[3] = { // (US D_800947E4_64C94) (src: GUESS, high)
	"Vehicle Weapon 1", "Arme 1", "Waffe 1",
};
char *D_800947F0_64CA0[13] = {
	"Vehicle Weapon 2", "Arme 2", "Waffe 2", "Chaingun", "Fragcannon",
	"Lazer Missiles", "Resonator", "Plasma Bombs", "", "",
	NULL, NULL, NULL,
};

s16 D_80094824_64CD4 = 0;
s16 D_80094828_64CD8 = 0;
// Frontend overlay entry point; dispatches frontend actions.
s32 func_80070270_40720(s32 arg0) {
	switch (arg0)
	{
	case 1:
		DoBootToStartMenuSequence();
		break;
	case 2:
		D_800476A2 = 1;
		return ShowTransitionToNextLevel(currentLevel - 2, &D_80052B2C->unk30);
	case 3:
		ShowGameOverScreen();
		break;
	case 4:
		ShowHighScores(0, 0);
		break;
	case 5:
		ShowHighScores(StoreCurrentLevelStatsAndGetTotalScore(), 0);
		break;
	case 6:
		DoGameCompletedSequence();
		break;
	case 13:
		DoPalZeroGameCompletedSequence();
		break;
	case 9:
		return ShowSaveBeaconScreen(1);
	case 14:
		return ShowSaveBeaconScreen(0);
	case 11:
		return ShowInventoryScreen();
	case 12:
		currentFrontendState = FE_STATE_PRESS_START;
		DoBootToStartMenuSequence();
		break;
	}

	return 0;
}

// US func_80070390_40840
s32 StoreCurrentLevelStatsAndGetTotalScore(void) {
	s32 total;
	s32 i;
	D_80052A98[currentLevel - 1].score = D_80052B2C->unk30;
	D_80052A98[currentLevel - 1].humansKilled = D_8004816A;
	D_80052A98[currentLevel - 1].secondsElapsed = (u16)((u32)D_80052A90 / 1000U);
	total = 0;
	for (i = 0; i < 6; i++) {
		total += D_80052A98[i].score;
	}
	return total;
}

// US func_80070420_408D0
s32 StoreCurrentLevelPlayTimeAndGetTotalPlayTimeSeconds(void) {
	s32 totalSecondsElapsed;
	s32 i;
	D_80052A98[currentLevel - 1].secondsElapsed = (u16)((u32)D_80052A90 / 1000U);
	totalSecondsElapsed = 0;
	for (i = 0; i < 6; i++){
		totalSecondsElapsed += D_80052A98[i].secondsElapsed;
	}

	return totalSecondsElapsed;
}

// US func_80070494_40944
InterfaceItem* GetInterfaceItemById(s16 arg0) {
	s32 i;

	for (i = 0x2A; i--;) {
		if (interfaceItems[i].id == arg0) {
			return &interfaceItems[i];
		}
	}
	return 0;
}

void func_800704DC_4098C(void)
{
	s32 var_v1;
	for (var_v1 = 0x2A; var_v1--;) {
		if (interfaceItems[var_v1].itemState == 1)
		{
			interfaceItems[var_v1].itemState = 0U;
		}
	}
}

// US func_80070514_409C4 (src: GUESS, high)
// EU func_80070544_409F4
void AddInterfaceItem(s16 arg0)
{
	s32 var_v1 = 42;
	InterfaceItem *temp_a0;
	InterfaceItem *new_var2;
	if (arg0 == D_800D74AA)
	{
		return;
	}
	while ((var_v1--) && interfaceItems[var_v1].windowState)
	{
	}

	new_var2 = &interfaceItems[var_v1];
	if (var_v1 == -1)
	{
		
		return;
	}
	temp_a0 = new_var2;
	temp_a0->unk0 = D_800909B0_60E60[arg0].unk0 * 4;
	temp_a0->xCoord = D_800909B0_60E60[arg0].xCoord * 4;
	temp_a0->unk4 = D_800909B0_60E60[arg0].unk4 * 4;
	temp_a0->yCoord = D_800909B0_60E60[arg0].yCoord * 4;
	temp_a0->unk8 = D_800909B0_60E60[arg0].unk8;
	temp_a0->unkA = D_800909B0_60E60[arg0].unkA * 4;
	temp_a0->unkC = D_800909B0_60E60[arg0].unkC * 4;
	temp_a0->unkE = D_800909B0_60E60[arg0].unkE * 4;
	temp_a0->unk10 = D_800909B0_60E60[arg0].unk10 * 4;
	temp_a0->transitionProgress = D_800909B0_60E60[arg0].transitionProgress;
	temp_a0->transitionStep = D_800909B0_60E60[arg0].transitionStep;
	temp_a0->windowState = D_800909B0_60E60[arg0].windowState;
	if (D_800909B0_60E60[arg0].itemState == 3)
	{
		temp_a0->itemState = (D_800909B0_60E60[arg0].itemState = arg0 * 0);
	}
	else
	{
		temp_a0->itemState = D_800909B0_60E60[arg0].itemState;
	}
	temp_a0->id = arg0;
	temp_a0->fadeAlpha = -1;
	switch (languageIndex)
	{
	case 0:

	default:
		temp_a0->drawXOffset = D_800909B0_60E60[arg0].drawXOffset;
		break;

	case 2:
		temp_a0->drawXOffset = D_800909B0_60E60[arg0].unk18;
		break;

	case 1:
		temp_a0->drawXOffset = D_800909B0_60E60[arg0].unk1A;
		break;
	}

	temp_a0->yTextOffset = D_800909B0_60E60[arg0].yTextOffset;
	if (arg0 == windowSelection)
	{
		D_800909B0_60E60[arg0].itemState = 1;
	}
}

// US func_800706E8_40B98 (src: GUESS, medium)
InterfaceItem* AllocateInterfaceWindow(s16 arg0) {
	s32 index;
	InterfaceItem* entry;
	InterfaceItem* newSource;
	InterfaceItem* source;

	index = 0x29;
	if (D_800D7490 != 0) {
		do {} while (index-- && interfaceItems[index].windowState);
	}
	newSource = &D_800909B0_60E60[arg0];
	if (index == -1) {
		
		return NULL;
	}
	entry = &interfaceItems[index];
	source = newSource;
	entry->unk0 = source->unk0 * 4;
	entry->xCoord = source->xCoord * 4;
	entry->unk4 = source->unk4 * 4;
	entry->yCoord = source->yCoord * 4;
	entry->unk8 = source->unk8;
	entry->unkA = source->unkA * 4;
	entry->unkC = source->unkC * 4;
	entry->unkE = source->unkE * 4;
	entry->unk10 = source->unk10 * 4;
	entry->transitionProgress = 0xFFFF;
	entry->transitionStep = 0;
	entry->windowState = source->windowState;
	if (source->itemState == 3) {
		source->itemState = 0;
		entry->itemState = 0;
	} else {
		entry->itemState = source->itemState;
	}
	entry->id = arg0;
	entry->fadeAlpha = source->fadeAlpha;
	switch (languageIndex) {
	case 0:
	default:
		entry->drawXOffset = source->drawXOffset;
		break;
	case 2:
		entry->drawXOffset = source->unk18;
		break;
	case 1:
		entry->drawXOffset = source->unk1A;
		break;
	}
	entry->yTextOffset = source->yTextOffset;
	if (arg0 == windowSelection) {
		func_800704DC_4098C();
		entry->itemState = 1;
	}
	return entry;
}

// US func_800708B8_40D68 (src: GUESS, medium)
// EU func_800708E8_40D98
void CloseInterfaceItem(short arg0)
{
	int new_var;
	InterfaceItem *entry;
	entry = GetInterfaceItemById((s16)arg0);
	new_var = -0x400;
	if (entry != NULL)
	{
		if (entry->transitionProgress > 0x4000)
		{
			entry->transitionProgress = 0x4000;
		}
		entry->transitionStep = new_var;
	}
}

// US func_80070904_40DB4 (src: GUESS, medium)
// EU func_80070934_40DE4
void RemoveInterfaceItem(s16 arg0) {
	InterfaceItem* entry;

	entry = GetInterfaceItemById((s16)arg0);
	if (entry != NULL) {
		entry->transitionStep = 0;
		entry->transitionProgress = 0;
		entry->windowState = 0;
	}
}

// US func_80070940_40DF0 (src: GUESS, medium)
// EU func_80070970_40E20
void RemoveAllInterfaceItems(void)
{
	s32 i;
	i = 0x2A;
	while (i--) {
		interfaceItems[i].transitionStep = 0;
		interfaceItems[i].transitionProgress = 0;
		interfaceItems[i].windowState = 0;
	}
}

InterfaceItem *func_80070970_40E20(InterfaceItem *entry, s32 hasSelection)
{
	int new_var;
	InterfaceItem *selectedEntry;
	int new_var2;
	entry->transitionProgress = 0;
	entry->transitionStep = 0;
	entry->windowState = 0;
	new_var = hasSelection != 0;
	if (new_var)
	{
		selectedEntry = AllocateInterfaceWindow(D_800D74AA);
		new_var2 = selectedEntry->id != (currentSaveFileIndex + 2);
		if (new_var2)
		{
			selectedEntry->itemState = 0;
		}
		else
		{
			selectedEntry->itemState = 1;
			selectedEntry->fadeAlpha = -1;
		}
		D_800D74AA = 0;
		return selectedEntry;
	}
	D_800D74AA = 0;
	return NULL;
}

// US func_800709F0_40EA0 (src: GUESS, medium)
// EU func_80070A20_40ED0
void CloseAllInterfaceItems(void)
{
	s32 i;
	for (i = 0x2A; i--;) {
		if (interfaceItems[i].windowState == 4)
		{
			func_80070970_40E20(&interfaceItems[i], 0);
			continue;
		}
		if (interfaceItems[i].transitionProgress > 0x4000)
		{
			interfaceItems[i].transitionProgress = 0x4000;
		}
		interfaceItems[i].transitionStep = -0x400;
	}
}

// US func_80070A8C_40F3C (src: GUESS, medium)
// EU func_80070ABC_40F6C
void DisableInterfaceItem(s16 arg0)
{
	s32 temp_v0;
	s32 var_v1;
	s32 var_v2;
	if ((!arg0) != 0)
	{
	}
	for (var_v1 = 0x2A; var_v1--;) {
		if (arg0 == interfaceItems[var_v1].id)
		{
			D_800909B0_60E60[interfaceItems[var_v1].id].itemState = 3;
			interfaceItems[var_v1].itemState = 3;
		}
		temp_v0 = var_v1;
	}
}

// US func_80070AEC_40F9C (src: GUESS, medium)
// EU func_80070B1C_40FCC
void DisableInterfaceItemRange(s16 arg0, s16 arg1) {
	u8 missionId;
	s32 i;
	i = 0x2A;
	while (i--) {
		missionId = interfaceItems[i].id;
		if (missionId >= arg0 && missionId <= arg1) {
			D_800909B0_60E60[missionId].itemState = 3;
			interfaceItems[i].itemState = 3;
		}
	}
}

// US func_80070B68_41018 (src: GUESS, medium)
// EU func_80070B98_41048
void EnableInterfaceItem(s16 arg0) {
	u8 missionId;
	s32 i;

	i = 0x2A;
	while (i--) {
		missionId = interfaceItems[i].id;
		if (arg0 == missionId && interfaceItems[i].itemState == 3) {
			D_800909B0_60E60[missionId].itemState = 0;
			interfaceItems[i].itemState = 0;
			interfaceItems[i].fadeAlpha = 0;
		}
	}
}

// US func_80070BD8_41088 (src: GUESS, medium)
// EU func_80070C08_410B8
void EnableInterfaceItemRange(s16 arg0, s16 arg1) {
	u8 missionId;
	s32 var_v1;

	var_v1 = 0x2A;
	while (var_v1--) {
		missionId = interfaceItems[var_v1].id;
		if ((s32)missionId >= arg0 && arg1 >= (s32)missionId && interfaceItems[var_v1].itemState == 3) {
			D_800909B0_60E60[missionId].itemState = 0;
			interfaceItems[var_v1].itemState = 0;
			interfaceItems[var_v1].fadeAlpha = 0;
		}
	}
}

// AI - If arg2 is divisible by 8 and arg2/8 is less than arg1, calls func_80070514 to process the resulting slot index.
// US func_80070C64_41114 (src: GUESS, medium)
// EU func_80070C94_41144
void AddInterfaceItemsOverTime(s16 arg0, s16 arg1, s16 arg2)
{
	s32 temp_v0;
	if (!(arg2 & 7))
	{
		temp_v0 = arg2 >> 3;
		if (temp_v0 < arg1)
		{
			AddInterfaceItem((s16)((temp_v0 ^ 0) + arg0));
		}
	}
}

void func_80070CC4_41174(void)
{
	s16 selectedFileIndex;
	InterfaceItem* selectedFileData;
	s32 playAltMoveSfx = 0;
	static s16 horizontalRepeatDelay = 0x1E;

	if (currentControllerStates[0].stick_x < 0x15 && currentControllerStates[0].stick_x >= -0x14 && !isButtonNewlyPressed(0, 0x300)) {
		D_80094824_64CD4 = 1;
		horizontalRepeatDelay = 0x1E;
	}

	if (currentControllerStates[0].stick_y < 0x15 && currentControllerStates[0].stick_y >= -0x14 && !isButtonNewlyPressed(0, 0xC00)) {
		D_80094828_64CD8 = 1;
		D_80094830_64CE0 = 0x1E;
	}

	selectedFileData = &D_800909B0_60E60[windowSelection];
	selectedFileIndex = windowSelection;

	if (D_80094824_64CD4 || --horizontalRepeatDelay == 0) {
		if ((currentControllerStates[0].stick_x < -0x14 || isButtonNewlyPressed(0, 0x200)) && selectedFileData->unk22 != 0) {
				do {
					selectedFileIndex = D_800909B0_60E60[selectedFileIndex].unk22;
				} while (selectedFileIndex != 0 && D_800909B0_60E60[selectedFileIndex].itemState == 3);
		} else if (currentControllerStates[0].stick_x >= 0x15 || isButtonNewlyPressed(0, 0x100)) {
			if (selectedFileData->unk23 != 0) {
				do {
					selectedFileIndex = D_800909B0_60E60[selectedFileIndex].unk23;
				} while (selectedFileIndex != 0 && D_800909B0_60E60[selectedFileIndex].itemState == 3);
			}
		}
	}

	if (selectedFileIndex != windowSelection && selectedFileIndex != 0) {
		windowSelection = selectedFileIndex;
		D_80094824_64CD4 = 0;
		if (horizontalRepeatDelay < 8) {
			horizontalRepeatDelay = 8;
		}
		PlaySound2D(0xC9);
		return;
	}

	if (D_80094828_64CD8 || (D_80094830_64CE0 = D_80094830_64CE0 - 1) == 0) {
		if ((currentControllerStates[0].stick_y >= 0x15 || isButtonNewlyPressed(0, 0x800)) && selectedFileData->unk24 != 0) {
				do {
					selectedFileIndex = D_800909B0_60E60[selectedFileIndex].unk24;
				} while (selectedFileIndex != 0 && D_800909B0_60E60[selectedFileIndex].itemState == 3);
				playAltMoveSfx = 1;
		} else if (currentControllerStates[0].stick_y < -0x14 || isButtonNewlyPressed(0, 0x400)) {
			if (selectedFileData->unk25 != 0) {
				do {
					selectedFileIndex = D_800909B0_60E60[selectedFileIndex].unk25;
				} while (selectedFileIndex != 0 && D_800909B0_60E60[selectedFileIndex].itemState == 3);
			}
		}
	}

	if (selectedFileIndex != windowSelection && selectedFileIndex != 0) {
		windowSelection = selectedFileIndex;
		D_80094828_64CD8 = 0;
		if (D_80094830_64CE0 < 8) {
			D_80094830_64CE0 = 8;
		}
		if (playAltMoveSfx != 0) {
			PlaySound2D(0xCA);
		} else {
			PlaySound2D(0xC9);
		}
	}
}

s16 D_80094830_64CE0 = 0x1E;
s16 D_80094834_64CE4 = 0;
s16 D_80094838_64CE8 = 0;
// US func_800710D8_41588 (src: GUESS, high)
// EU func_80071108_415B8
void MoveInventoryCursor(s16 arg0, s16 arg1) {
	s16 selectedMissionBefore;
	s16 i;
	static s16 horizontalRepeatDelay = 0x1E;
	static s16 verticalRepeatDelay = 0x1E;

	D_800D74A8 = (windowSelection - arg0) - 1;
	selectedMissionBefore = windowSelection;

	if (currentControllerStates[0].stick_x < 0x15 && currentControllerStates[0].stick_x >= -0x14 && !isButtonNewlyPressed(0, 0x300)) {
		D_80094834_64CE4 = 1;
		horizontalRepeatDelay = 0x1E;
	}

	if (currentControllerStates[0].stick_y < 0x15 && currentControllerStates[0].stick_y >= -0x14 && !isButtonNewlyPressed(0, 0xC00)) {
		D_80094838_64CE8 = 1;
		verticalRepeatDelay = 0x1E;
	}

	if (D_80094834_64CE4 || --horizontalRepeatDelay == 0) {
		if (currentControllerStates[0].stick_x < -0x14 || isButtonNewlyPressed(0, 0x200)) {
			switch (arg1) {
			case 2:
					i = 0xD;
				do {
						if (D_800D74AC <= 0) {
							D_800D74AC = 0xD;
						} else {
						D_800D74AC--;
						}

					if (D_800AED78[D_800D74AC] != 0 && ((FrontendItemRenderData(*)[13])D_800942E0_64790)[currentLevel][D_800D74AC - 13].displayList != NULL) {
						break;
					}
				} while (--i >= 0);

					if (D_800D74AC != 0) {
						GetInterfaceItemById(0x4E)->fadeAlpha = 0x64;
						PlaySound2D(0xCB);
					}
				break;
			case 1:
				for (i = 8; i >= 0; i--) {
					if (D_800D74AE++ >= 8) {
						D_800D74AE = 0;
					}
					if (weaponSlots[D_800D74AE] != 0) {
						break;
					}
				}

				GetInterfaceItemById(0x4D)->fadeAlpha = 0x64;
				PlaySound2D(0xCB);
				break;
			default:
				PlaySound2D(0xC9);
				windowSelection = 0x48;
				break;
			}

			D_80094834_64CE4 = 0;
			if (horizontalRepeatDelay < 8) {
				horizontalRepeatDelay = 8;
			}
		}

		if (currentControllerStates[0].stick_x >= 0x15 || isButtonNewlyPressed(0, 0x100)) {
			switch (arg1) {
			case 2:
					i = 0xD;
				do {
					if (D_800D74AC >= 0xD) {
						D_800D74AC = 0;
					} else {
						D_800D74AC++;
					}
					if (D_800AED78[D_800D74AC] != 0 && ((FrontendItemRenderData(*)[13])D_800942E0_64790)[currentLevel][D_800D74AC - 13].displayList != NULL) {
						break;
					}
				} while (--i >= 0);

					if (D_800D74AC != 0) {
						GetInterfaceItemById(0x4E)->fadeAlpha = 0x64;
						PlaySound2D(0xCB);
					}
				break;
			case 1:
				i = 8;
				do {
					if (D_800D74AE-- <= 0) {
						D_800D74AE = 7;
					}
				} while (weaponSlots[D_800D74AE] == 0 && --i >= 0);

				GetInterfaceItemById(0x4D)->fadeAlpha = 0x64;
				PlaySound2D(0xCB);
				break;
			default:
				(windowSelection = 0x49), PlaySound2D(0xC9);
				break;
			}

			D_80094834_64CE4 = 0;
			if (horizontalRepeatDelay < 8) {
				horizontalRepeatDelay = 8;
			}
		}
	}

	if (D_80094838_64CE8 || --verticalRepeatDelay == 0) {
		if (currentControllerStates[0].stick_y >= 0x15 || isButtonNewlyPressed(0, 0x800)) {
			if (arg1 == 0) {
				windowSelection = 0x48;
			}

			D_80094838_64CE8 = 0;
			if (verticalRepeatDelay < 8) {
				verticalRepeatDelay = 8;
			}

			if (selectedMissionBefore != windowSelection) {
				PlaySound2D(0xCA);
			}
		}

		if (currentControllerStates[0].stick_y < -0x14 || isButtonNewlyPressed(0, 0x400)) {
			D_80094838_64CE8 = 0;
			if (arg1 == 0) {
				windowSelection = 0x4A;
			}

			if (verticalRepeatDelay < 8) {
				verticalRepeatDelay = 8;
			}

			if (selectedMissionBefore != windowSelection) {
				PlaySound2D(0xC9);
			}
		}
	}
}

s32 D_80094844_64CF4 = 0;
s32 D_80094848_64CF8 = 0;

void func_8007166C_41B1C(void)
{
	InterfaceItem *entryA;
	InterfaceItem *entryB;

	entryA = GetInterfaceItemById(windowSelection);
	entryB = GetInterfaceItemById(D_800D74A6);

	if (entryA != NULL && ((entryA != entryB) || (entryB == NULL)) && entryA->itemState != 3)
	{
		D_800D74A6 = windowSelection;

		if (entryB != NULL && entryB->windowState == 4)
		{
			func_80070970_40E20(entryB, 1);
		}

		func_800704DC_4098C();
		entryA->itemState = 1;
		entryA->fadeAlpha = 0;

		if (entryA->transitionProgress >= 0x4001)
		{
			entryA->transitionProgress = 0x4000;
			entryA->transitionStep = 0x400;
		}
	}
}

void func_80071738_41BE8(void) {
	s32 i;
	i = 0x2A;
	while (i--) {
		interfaceItems[i].windowState = 0;
	}
}

s32 func_80071760_41C10(s32 arg0)
{
	s32 totalWidth;
	s16 digitCount;
	s16 i;
	s16 j;
	s32 value;
	s32 divisor;
	s32 pad1;
	s8 pad2;
	s8 pad3;
	u8 ch[2];
	s32 textWidth;

	digitCount = 0;
	totalWidth = 0;
	value = arg0;
	textWidth = func_8000A2B8_AEB8("7", 0) * 0x1C;
	while (value > 0)
	{
		value = value / 10.0f;
		digitCount++;
	}

	for (ch[1] = 0, i = 0; i < digitCount; i++)
	{
		divisor = 1;
		for (j = 0; j < i; j++)
		{
			divisor *= 10;
		}

		value = (f32)arg0 / divisor;
		ch[0] = value - (s32)(value / 10.0f) * 10 + '0';
		totalWidth += func_8000A2B8_AEB8(ch, 0) * 4;
	}
	if (arg0 == 0)
	{
		totalWidth = func_8000A2B8_AEB8("0", 0) * 4;
	}
	return textWidth - totalWidth;
}

// US func_80071900_41DB0
void DrawWeaponIcon(s32 xCoord, s32 yCoord, f32 xScale, f32 yScale) {
	s32 i;
	s32 weaponIndex;
	s32 sizeX;
	s32 sizeY;
	s16 posX;
	s16 posY;
	s32 texIndex;

	i = 0;
	for (weaponIndex = 8; weaponIndex-- >= 0;) {
		if (weaponSlots[weaponIndex] != 0) {
			posX = xCoord - (s16)((64.0f * xScale) / 2) + (((i % 3) * 32.0) * xScale);
			posY = yCoord - (s16)((64.0f * yScale) / 2) + (((i / 3) * 32.0) * yScale);
			i++;
			texIndex = D_80031474[weaponSlots[weaponIndex]];
			sizeX = 12 * xScale;
			sizeY = 12 * yScale;

			gDPSetTextureLUT(displayListCursor++, G_TT_RGBA16);
			gDPSetTexturePersp(displayListCursor++, G_TP_NONE);
			gDPSetTextureImage(displayListCursor++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, D_80260500);
			{ Gfx* palettePacket = displayListCursor++; gDPTileSync(palettePacket); }
			{ Gfx *tilePacket = displayListCursor++; tilePacket->force_structure_alignment =
					((u64)(_SHIFTL(G_SETTILE, 24, 8) | _SHIFTL(256, 0, 9)) << 32) |
					_SHIFTL(G_TX_LOADTILE, 24, 3); }
			gDPLoadSync(displayListCursor++);
			gDPLoadTLUTCmd(displayListCursor++, G_TX_LOADTILE, 255);
			gDPPipeSync(displayListCursor++);

			if (weaponSlots[weaponIndex] != 0) {
				gDPSetPrimColor(displayListCursor++, 1, 0, 0x00, 0xAA, 0xD2, 0xFF);
			} else {
				gDPSetPrimColor(displayListCursor++, 1, 0, 0x00, 0x23, 0x46, 0xFF);
			}

			gDPSetAlphaCompare(displayListCursor++, G_AC_NONE);
			gDPSetRenderMode(displayListCursor++, G_RM_OPA_SURF, G_RM_OPA_SURF2);
			gDPSetCombineMode(displayListCursor++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);

			gDPLoadTextureBlock(displayListCursor++, K0_TO_PHYS(&D_8025CCC0[texIndex * 0x240]), G_IM_FMT_CI, G_IM_SIZ_8b, 24, 24, 0, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
			gDPPipeSync(displayListCursor++);

			gSPTextureRectangle(displayListCursor++,
				((posX - sizeX) + 0xC) << 2,
				((posY - sizeY) + 0xC) << 2,
				((posX + sizeX) + 0xC) << 2,
				((posY + sizeY) + 0xC) << 2,
				G_TX_RENDERTILE, 0, 0,
				(s32)((1.0f / xScale) * 1024.0f),
				(s32)((1.0f / yScale) * 1024.0f));

			gDPPipeSync(displayListCursor++);
		}
	}
}

// US func_80071E80_42330
void DrawLargeWeaponIcon(s32 arg0, s32 arg1, f32 arg2, f32 arg3) {
	s32 textureIndex;
	s32 weaponType;
	s16 sizeX;
	s16 sizeY;
	s16 posX;
	s16 posY;

	weaponType = weaponSlots[D_800D74AE];
	if (weaponType == 0) {
		return;
	}

	posX = arg0;
	posY = arg1;

	textureIndex = D_80031474[weaponType];

	gDPSetTextureLUT(displayListCursor++, G_TT_RGBA16);
	gDPSetTexturePersp(displayListCursor++, G_TP_NONE);
	gDPLoadTLUT_pal256(displayListCursor++, D_80260500);

	arg2 = arg2 * 2;
	arg3 = arg3 * 2;

	if (weaponSlots[D_800D74AE] != 0) {
		gDPSetPrimColor(displayListCursor++, 1, 0, 0x00, 0xAA, 0xD2, 0xFF);
	} else {
		gDPSetPrimColor(displayListCursor++, 1, 0, 0x00, 0x23, 0x46, 0xFF);
	}

	gDPSetAlphaCompare(displayListCursor++, G_AC_NONE);
	gDPSetRenderMode(displayListCursor++, G_RM_OPA_SURF, G_RM_OPA_SURF2);
	gDPSetCombineMode(displayListCursor++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
	gDPLoadTextureBlock(displayListCursor++, K0_TO_PHYS(&D_8025CCC0[textureIndex * 0x240]), G_IM_FMT_CI, G_IM_SIZ_8b, 24, 24, 0, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);

	sizeX = 12.0f * arg2;
	sizeY = 12.0f * arg3;

	gDPPipeSync(displayListCursor++);

	gSPTextureRectangle(displayListCursor++,
		((posX - sizeX) + 0xC) << 2,
		((posY - sizeY) + 0xC) << 2,
		((posX + sizeX) + 0xC) << 2,
		((posY + sizeY) + 0xC) << 2,
		G_TX_RENDERTILE, 0, 0,
		(s32)((1.0f / arg2) * 1024.0f),
		(s32)((1.0f / arg3) * 1024.0f));

	gDPPipeSync(displayListCursor++);
}

// Something to do with inventory models
void func_800722A4_42754(void) {
	u16 perspNorm;
	s16 i;

	for (i = 0; i < 12; i++) {
		D_800AED78[i] = func_8000726C_7E6C((s64)i);
	}

	D_800AED78[0xB] = D_8004DC5C;
	D_800AED78[0xC] = D_8004DC5E;

	gDPPipeSync(displayListCursor++);
	gSPDisplayList(displayListCursor++, K0_TO_PHYS(D_800311A8));
	func_80004F64_5B64();
	gSPDisplayList(displayListCursor++, K0_TO_PHYS(D_800311D0));
	gDPSetColorImage(displayListCursor++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 320, K0_TO_PHYS(D_8005BB48[D_80031B84_32784]));

	guPerspective((Mtx *)(D_8005BB20 + 0x180), &perspNorm, 45.0f, 1.3333334f, 5.0f, 1000.0f, 1.0f);
	gSPPerspNormalize(displayListCursor++, perspNorm);

	guLookAt((Mtx *)(D_8005BB20 + 0x200), 0.0f, 0.0f, 100.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f);
	gSPMatrix(displayListCursor++, K0_TO_PHYS(D_8005BB20 + 0x180), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_PROJECTION);
	gSPMatrix(displayListCursor++, K0_TO_PHYS(D_8005BB20 + 0x200), G_MTX_NOPUSH | G_MTX_MUL | G_MTX_PROJECTION);

	gDPPipeSync(displayListCursor++);
	gDPSetCycleType(displayListCursor++, G_CYC_1CYCLE);
	gDPSetRenderMode(displayListCursor++, G_RM_AA_ZB_OPA_SURF, G_RM_AA_ZB_OPA_SURF2);
	gDPSetCombineLERP(displayListCursor++, PRIMITIVE, 0, SHADE, 0, PRIMITIVE, 0, SHADE, 0, PRIMITIVE, 0, SHADE, 0, PRIMITIVE, 0, SHADE, 0);
	gDPPipeSync(displayListCursor++);
	gSPSetLights1(displayListCursor++, D_800942A0_64750);
	gSPClearGeometryMode(displayListCursor++, 0xFFFFFFFF);
	gSPSetGeometryMode(displayListCursor++, G_ZBUFFER | G_SHADE | G_LIGHTING | G_SHADING_SMOOTH);
}

void func_80072604_42AB4(s32 arg0, s32 arg1, s32 arg2, f32 arg3) {
	s16 topPadding;
	u16 spacing;
	s32 padTop[4];
	Unk80052B40 position;
	Unk80052B40 scaleVector;
	Unk80052B40 rotation;
	s32 middlePadding[3];
	s32 startX;
	s32 scaleInt;
	s16 i;
	f32 scale;
	s32 count;
	s32 remaining;
	Gfx* displayList;

	D_80094844_64CF4 += 0x2D8;
	count = D_8004DC5C;
	remaining = count;
	startX = arg0;
	spacing = 0;

	if (count != 1) {
		if ((remaining & 0xFFFFFFFF) != 2) {
			if ((remaining & 0xFFFFFFFF) == 3) {
				spacing = 0x50; startX = arg0 - 0x28;
			}
		} else {
			spacing = 0x50; startX = arg0 - 0x55;
		}
	} else {
		spacing = 0x50; startX = arg0 - 0x78;
	}

	if (count > 0) {
		i = 0;
		do {
			displayList = D_800942D8_64788;
			if (displayList != NULL) {
				scale = arg3 * 1.5;
				scale = D_800942DC_6478C * scale;
				arg0 = ((u32)spacing * (u32)(3 - remaining)) + startX;
				remaining--;

				gDPPipeSync(displayListCursor++);
				gDPSetCombineMode(displayListCursor++, G_CC_SHADE, G_CC_SHADE);
				gSPTexture(displayListCursor++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_OFF);

				func_800039D0_45D0(NULL, NULL, &D_800311A0, matrixCursor);
				gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);

				scaleInt = 256.0f * scale;
				position.unk0 = arg0;
				position.unk2 = arg1;
				position.unk4 = arg2;

				rotation.unk0 = D_80094844_64CF4 & 0xFFFF;
				rotation.unk2 = 0;
				rotation.unk4 = 0;

				scaleVector.unk0 = scaleInt;
				scaleVector.unk2 = scaleInt;
				scaleVector.unk4 = scaleInt;

				func_800039D0_45D0(&position, &rotation, &scaleVector, matrixCursor);

				gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_NOPUSH | G_MTX_MUL | G_MTX_MODELVIEW);
				gSPDisplayList(displayListCursor++, K0_TO_PHYS(displayList));
				gDPPipeSync(displayListCursor++);

				count = D_8004DC5C;
			}

		} while (++i < count);
	}
}

// Renders the twelve artifact slots around the rotating inventory display.
// US func_800728F4_42DA4
void DrawAlienArtifactBackgroundModels(s32 arg0, s32 arg1, s32 arg2, f32 arg3) {
	s32 unused3;
	s32 unused4;
	s32 unused5;
	s32 unused6;
	s32 unused7;
	Unk80052B40 spA4;
	Unk80052B40 sp9C;
	Unk80052B40 sp94;
	s32 unused0;
	s32 unused1;
	s32 unused2;
	s32 unused8;
	s32 temp;
	s32 varS3;
	s32 varS4;
	s16 varS5;
	u32 mask = 0x1FFFFFFF;
	Gfx* tempS6;

	temp = (s32) ((0, 256.0f) * (f32) (arg3 * 0.7));
	varS3 = 0;
	varS4 = D_8004DC5E;
	spA4.unk0 = arg0;
	spA4.unk2 = arg1;
	spA4.unk4 = arg2;
	sp9C.unk0 = (s16) temp;
	sp9C.unk2 = (s16) temp;
	sp9C.unk4 = (s16) temp;

	for (varS5 = 0; varS5 < 12; varS5++) {
		tempS6 = D_800942D0_64780;
		if ((varS4 != 0) && (tempS6 != NULL)) {
			gDPPipeSync(displayListCursor++);
			varS4--;
			gDPSetCombineMode(displayListCursor++, G_CC_SHADE, G_CC_SHADE);
		} else {
			gDPPipeSync(displayListCursor++);
			gDPSetCombineMode(displayListCursor++, G_CC_PRIMITIVE, G_CC_PRIMITIVE);
		}

		gSPTexture(displayListCursor++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_OFF);
		func_800039D0_45D0(NULL, NULL, &D_800311A0, matrixCursor);
		gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);

		sp94.unk0 = 0;
		sp94.unk2 = (D_80094848_64CF8 & 0xFFFF) + varS3;
		sp94.unk4 = 0x2000;
		func_800039D0_45D0(&spA4, &sp94, &sp9C, matrixCursor);

		gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_NOPUSH | G_MTX_MUL | G_MTX_MODELVIEW);
		gSPDisplayList(displayListCursor++, (Gfx *)((u32)tempS6 & mask));
		varS3 += 0x1555;
		gDPPipeSync(displayListCursor++);
	}

	D_80094848_64CF8 = D_80094848_64CF8 + 0xB6;
}

// US func_80072B68_43018
void DrawLargeSelectedInventoryItemModel(s32 arg0, s32 arg1, s32 arg2, f32 arg3) {
	static s32 itemRotation = 0;
	Gfx *packet;
	s32 unusedPad1;
	s32 unusedPad2;
	s32 unusedPad3;
	Unk80052B40 sp60;
	Unk80052B40 sp58;
	Unk80052B40 sp50;
	Gfx* displayList;
	s32 padding[2];
	FrontendItemRenderData* itemEntry;
	Mtx *matrix;
	s32 scaleInt;
	s16 selectedItem;

	func_800722A4_42754();
	selectedItem = D_800D74AC;

	if (selectedItem == 0xB) {
		func_80072604_42AB4(-0xE6, -0x32, -0x190, arg3);
		return;
	}

	if (selectedItem == 0xC) {
		DrawAlienArtifactBackgroundModels(-0xB4, -0x32, -0x190, arg3);
		return;
	}

	if (selectedItem == 0) {
		return;
	}

	itemEntry = &((FrontendItemRenderData (*)[13])D_800942E0_64790)[currentLevel - 1][selectedItem];
	displayList = itemEntry->displayList;
	if ((D_800AED78[selectedItem] == 0) || (displayList == NULL)) {
		return;
	}

	if ((arg3 = (itemEntry->scale * 2) * arg3,1)) {} itemRotation = itemRotation + 0x16C;

	packet = displayListCursor++; gDPPipeSync(packet);
	gDPSetCombineMode(displayListCursor++, G_CC_SHADE, G_CC_SHADE);
	gSPTexture(packet = displayListCursor++, 0x8000, 0x8000, 0, 0, G_OFF);
	func_800039D0_45D0(NULL, NULL, &D_800311A0, matrixCursor);

	gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
	matrix = matrixCursor;

	sp60.unk0 = arg0;
	sp60.unk2 = arg1;
	sp60.unk4 = arg2;

	sp50.unk0 = itemRotation & 0xFFFF;
	sp50.unk2 = 0;
	sp50.unk4 = 0;

	scaleInt = 256.0f * arg3;
	sp58.unk0 = scaleInt;
	sp58.unk2 = scaleInt;
	sp58.unk4 = scaleInt;

	func_800039D0_45D0(&sp60, &sp50, &sp58, matrix);

	gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_NOPUSH | G_MTX_MUL | G_MTX_MODELVIEW);
	gSPDisplayList(displayListCursor++, K0_TO_PHYS(displayList));
	gDPPipeSync(displayListCursor++);
}

// US func_80072E18_432C8
void DrawSmallInventoryModels(s32 arg0, s32 arg1, s32 arg2, f32 arg3) {
	static s32 itemRotation = 0;
	s32 padding[3];
	f32 baseX;
	f32 baseY;
	Unk80052B40 position;
	Unk80052B40 scale;
	Unk80052B40 rotation;
	FrontendItemRenderData *itemEntry;
	Gfx *displayList;
	s32 scaleInt;
	s32 screenOrigin[2]; /* Y, X */
	s32 itemCount;
	s16 i;
	u32 xOffset;
	u32 yOffset;
	f32 itemScale;

	screenOrigin[1] = arg0;
	screenOrigin[0] = arg1;
	func_800722A4_42754();
	itemRotation += 0x2D8;

	itemCount = 0;
	for (i = 0; i < 0xD; i++) {
		itemEntry = &((FrontendItemRenderData (*)[13])D_800942E0_64790)[currentLevel - 1][i];
		displayList = itemEntry->displayList;
		if ((D_800AED78[i] != 0) && (displayList != NULL)) {
			xOffset = ((((itemCount % 3) * 0x5A) - 0x5A) & 0xFFFF);
			yOffset = (((-(itemCount / 3) * 0x50) + 0x50) & 0xFFFF);
			itemScale = itemEntry->scale * arg3;
			itemCount++;

			gDPPipeSync(displayListCursor++);
			gDPSetCombineMode(displayListCursor++, G_CC_SHADE, G_CC_SHADE);
			gSPTexture(displayListCursor++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_OFF);

			baseX = screenOrigin[1]; baseY = screenOrigin[0];
			func_800039D0_45D0(NULL, NULL, &D_800311A0, matrixCursor);
			gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);

			position.unk0 = (0, baseX) + ((f32)xOffset * arg3);
			position.unk2 = (0, baseY) + ((f32)yOffset * arg3);
			position.unk4 = arg2;

			rotation.unk0 = itemRotation & 0xFFFF;
			rotation.unk2 = 0;
			rotation.unk4 = 0;

			scaleInt = 256.0f * itemScale;
			scale.unk0 = scaleInt;
			scale.unk2 = scaleInt;
			scale.unk4 = scaleInt;

			func_800039D0_45D0(&position, &rotation, &scale, matrixCursor);
			if (i) {}
			if (displayList->words.w0 + displayList->words.w1) {}
			if ((baseX + baseX + arg3 + arg3 + arg3 + baseY) < (arg3 + baseX + arg3 + baseY + baseX + arg3)) {}
			gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_NOPUSH | G_MTX_MUL | G_MTX_MODELVIEW);
			gSPDisplayList(displayListCursor++, K0_TO_PHYS(displayList));
			gDPPipeSync(displayListCursor++);
		}
	}
}

s32 D_80094854_64D04 = 0;

// US func_800731A8_43658 (src: GUESS, high)
// EU func_800731D8_43688
void DrawInterfaceItems(void)
{
	static u8 D_80094858_64D08 = 0x28;
	s32 sp114[1];
	s32 var_s0;
	s32 temp_lo_3;
	s32 temp_lo_4;
	u32 temp_lo;
	u32 temp_lo_2;
	u32 temp_v0_14;
	u32 var_t0_3;
	u32 var_t1_3;
	u32 var_t2;
	f32 spEC;
	s16 spE8[1];
	u8 spE7;
	u8 spE6;
	u8 spE5;
	s32 sp64;
	InterfaceItem *var_s4;
	f32 var_f20;
	s16 textWidth;
	s16 temp_fp;
	s16 temp_s3;
	s16 temp_s6;
	s16 temp_v0;
	s16 temp_v0_2;
	s16 temp_v0_4;
	s32 temp_v1_10;
	s16 paddingDenominator;
	s16 temp_v1_13;
	s16 temp_v1_4;
	s32 temp_v1_7;
	s16 var_a1;
	s32 temp_t7;
	s32 temp_v0_16;
	s32 temp_v0_5;
	s32 temp_v0_8;
	s32 temp_v0_9;
	s32 temp_v1_14;
	s32 temp_v1_5;
	s32 temp_v1_8;
	s32 temp_v1_9;
	s32 bodyValue;
	s32 var_s5;
	s32 paddingLabel;
	s32 weaponType;
	s32 paddingPercentage;
	u16 paddingOffset;
	u32 temp_t6;
	u32 temp_t9;
	u16 *var_t6;
	u8 temp_v0_15;
	u8 temp_v0_3;
	s32 var_t0_4;
	s32 sp60;
	s32 sp5C;

	var_s4 = interfaceItems;
	func_800038E0_44E0();
	D_800946E0_64B90[0] += 0x320;
	gDPSetTexturePersp(displayListCursor++, G_TP_NONE);
	gSPTexture(displayListCursor++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
	gSPClearGeometryMode(displayListCursor++, G_ZBUFFER | G_LIGHTING);
	var_s5 = sp114[0];
	var_s0 = 0x29; do /* Same-line initialization preserves IDO scheduling. */
	{
		if (var_s4->windowState != 0)
		{
			temp_fp = func_800067B4_73B4(var_s4->unk0, var_s4->xCoord, var_s4->transitionProgress, 0, 0);
			temp_s3 = func_800067B4_73B4(var_s4->unk4, var_s4->yCoord, var_s4->transitionProgress, 0, 0);
			temp_s6 = func_800067B4_73B4(var_s4->unkE, var_s4->unk10, var_s4->transitionProgress, 0, 0);
			temp_v0 = func_800067B4_73B4(var_s4->unkA, var_s4->unkC, var_s4->transitionProgress, 0, 0);
			temp_v1_4 = var_s4->unkC;
			if (temp_v1_4 == 0)
			{
				var_f20 = 0.0f;
			}
			else
			{
				var_f20 = (f32)temp_v0 / (f32)temp_v1_4;
			}
			temp_v0_2 = var_s4->unk10;
			if (temp_v0_2 == 0)
			{
				spEC = 0.0f;
			}
			else
			{
				spEC = (f32)temp_s6 / (f32)temp_v0_2;
			}
			temp_v0_3 = var_s4->itemState;
			switch (temp_v0_3)
			{
			case 0x1:
				temp_v0_4 = var_s4->fadeAlpha;
				if (temp_v0_4 == -1)
				{
					D_80094858_64D08 = 0;
				}
				else if (temp_v0_4 != 0xAA)
				{
					var_s4->fadeAlpha = 0xAA;
					D_80094858_64D08 = 0x64;
				}
				if (D_80094858_64D08 > 0)
				{
					var_a1 = D_80094858_64D08 + 0x23;
					D_800946E0_64B90[0] = 0x4000;
					D_80094858_64D08 -= 0xA;
				}
				else
				{
					var_a1 = (s16)(((f32)sins(D_800946E0_64B90[0]) / 32768.0) * 35.0) + D_80094858_64D08;
				}
				temp_v0_5 = var_a1 + 0xFF;
				if (var_a1 < 0)
				{
					spE7 = 0;
				}
				else
				{
					spE7 = var_a1;
				}
				temp_v1_5 = var_a1 + 0x7F;
				if (temp_v0_5 >= 0x100)
				{
					spE6 = 0xFF;
				}
				else
				{
					spE6 = temp_v0_5;
				}
				if (temp_v1_5 >= 0x100)
				{
					spE5 = 0xFF;
				}
				else
				{
					spE5 = temp_v1_5;
				}
				gDPSetPrimColor(displayListCursor++, 0, 0, D_80094858_64D08, ((D_80094858_64D08 + 0xE6) > 0xFF ? 0xFF : D_80094858_64D08 + 0xE6), ((D_80094858_64D08 + 0xE6) > 0xFF ? 0xFF : D_80094858_64D08 + 0xE6), ((var_a1 + 0xAA) > 0xFF ? 0xFF : var_a1 + 0xAA));

				func_800092B8_9EB8(temp_fp, temp_s3, (s16)(temp_fp + temp_v0), (s16)(temp_s3 + temp_s6), 2);

				break;
			case 0x3:
				spE7 = 0;
				spE6 = 0x50;
				spE5 = 0x28;
				func_800092B8_9EB8(temp_fp, temp_s3, (s16)(temp_fp + temp_v0), (s16)(temp_s3 + temp_s6), 1);
				break;
			case 0x2:
				if (var_s4->fadeAlpha > 0)
				{
					temp_v1_7 = var_s4->fadeAlpha - 5;
					if (temp_v1_7 > 0)
					{
						var_s4->fadeAlpha = temp_v1_7;
					}
					else
					{
						var_s4->fadeAlpha = 0;
					}
				}
				var_a1 = var_s4->fadeAlpha;
				temp_v1_8 = var_a1 + 0x7F;
				if (temp_v1_8 >= 0x100)
				{
					spE7 = 0xFF;
				}
				else
				{
					spE7 = temp_v1_8;
				}
				temp_v0_8 = var_a1 + 0xC8;
				temp_v1_9 = var_a1 + 0xAA;
				if (temp_v0_8 >= 0x100)
				{
					spE6 = 0xFF;
				}
				else
				{
					spE6 = temp_v0_8;
				}
				temp_v0_9 = var_a1 + 0xDC;
				if (temp_v0_9 >= 0x100)
				{
					spE5 = 0xFF;
				}
				else
				{
					spE5 = temp_v0_9;
				}
				gDPSetPrimColor(displayListCursor++, 0, 0, ((var_a1 + 0x8C) > 0xFF ? 0xFF : var_a1 + 0x8C), ((var_a1 + 0x96) > 0xFF ? 0xFF : var_a1 + 0x96), ((var_a1 + 0xF0) > 0xFF ? 0xFF : var_a1 + 0xF0), (temp_v1_9 > 0xFF ? 0xFF : temp_v1_9));

				func_800092B8_9EB8(temp_fp, temp_s3, (s16)(temp_fp + temp_v0), (s16)(temp_s3 + temp_s6), 0);

				break;
			default:
				if (var_s4->fadeAlpha > 0)
				{
					temp_v1_10 = var_s4->fadeAlpha - 5;
					if (temp_v1_10 > 0)
					{
						var_s4->fadeAlpha = temp_v1_10;
					}
					else
					{
						var_s4->fadeAlpha = 0;
					}
					gDPSetPrimColor(displayListCursor++, 0, 0, 0, 0xE6, 0xE6, var_s4->fadeAlpha);
					spE7 = 0x26;
					spE6 = 0x94;
					spE5 = 0x46;
					func_800092B8_9EB8(temp_fp, temp_s3, (s16)(temp_fp + temp_v0), (s16)(temp_s3 + temp_s6), 2);
					spE5 = 0x46;
					spE6 = 0x94;
				}
				else
				{
					spE7 = 0x26;
					spE5 = 0x46;
					spE6 = 0x94;
					func_800092B8_9EB8(temp_fp, temp_s3, (s16)(temp_fp + temp_v0), (s16)(temp_s3 + temp_s6), 1);
					spE5 = 0x46;
					spE6 = 0x94;
				}
				break;
			}
			if (temp_s6) {}
			if (temp_v0) {}
			if (((s32)var_s4->transitionProgress >= 0x2001) || ((var_s4->unkA == var_s4->unkC) && (var_s4->unkE == var_s4->unk10)) || (var_s4->id == 0x32))
			{
				temp_v0_2 = var_s4->unk10;
				if ((var_s4->id == 0x32) && (var_s4->unkA != 0) && (var_s4->unkC != 0))
				{
					bodyValue = 0x400;
				}
				else
				{
					bodyValue = (s16)(s32)((f32)(temp_v0 << 0xA) / (f32)var_s4->unkC);
				}
				spE8[0] = (s16)(s32)((f32)(temp_s6 << 0xA) / (f32)temp_v0_2);
				drawText("%C%a", spE7, spE6, spE5, 0xFF);
				drawText("%H%V%X%Y", bodyValue, spE8[0], temp_fp + var_s4->drawXOffset + D_8009485C_64D0C, temp_s3 + var_s4->yTextOffset);
				switch (languageIndex)
				{
				default:
				case 0x0:
					var_t6 = D_800920A0_62550;
					D_800AED70 = (u8 *)D_800918A0_61D50;
					D_800AED74 = var_t6;
					break;
				case 0x1:
					D_800AED70 = (u8 *)D_800921A0_62650;
					D_800AED74 = D_800929A0_62E50;
					break;
				case 0x2:
					var_t6 = D_800932A0_63750;
					D_800AED70 = (u8 *)D_80092AA0_62F50;
					D_800AED74 = var_t6;
					break;
				}
				if (bodyValue) {}
				temp_v1_13 = var_s4->unk8;
				switch (temp_v1_13)
				{
				case 0x0:
					drawText("%@%s", -1, -1, &D_800AED70[D_800AED74[0]]);

				case 0x1:
					drawText("%@%s", -1, -1, &D_800AED70[D_800AED74[1]]);

				case 0x2:
					drawText("%@%s", -1, -1, &D_800AED70[D_800AED74[2]]);

				case 0x3:
					drawText("%@%s", -1, -1, &D_800AED70[D_800AED74[3]]);

				case 0x4:
					drawText("%@%s", -1, -1, &D_800AED70[D_800AED74[4]]);

				case 0x5:
					drawText("%@%s", -1, -1, &D_800AED70[D_800AED74[5]]);
					break;
				case 0x6:
					switch (languageIndex)
					{
					default:
					case 0x0:
						drawText("%@%s%@%s", -1, -1, D_800D6DA8, 0xA, -1, levelNamesEnglish[*D_800D6D90]);
						break;
					case 0x1:
						drawText("%@%s%@%s", -1, -1, D_800D6DA8, 0xA, -1, levelNamesFrench[*D_800D6D90]);
						break;
					case 0x2:
						drawText("%@%s%@%s", -1, -1, D_800D6DA8, 8, -1, levelNamesGerman[*D_800D6D90]);
						break;
					}
					textWidth = func_80071760_41C10(*D_800D6D98);
					drawText("%@%X%d", 0x14, -1, temp_fp + var_s4->drawXOffset + textWidth + 0x2C, *D_800D6D98);
					break;
				case 0x7:
					switch (languageIndex)
					{
					default:
					case 0x0:
						drawText("%@%s%@%s", -1, -1, D_800D6DA8[1], 0xA, -1, levelNamesEnglish[D_800D6D90[1]]);
						break;
					case 0x1:
						drawText("%@%s%@%s", -1, -1, D_800D6DA8[1], 0xA, -1, levelNamesFrench[D_800D6D90[1]]);
						break;
					case 0x2:
						drawText("%@%s%@%s", -1, -1, D_800D6DA8[1], 8, -1, levelNamesGerman[D_800D6D90[1]]);
						break;
					}
					textWidth = func_80071760_41C10(D_800D6D98[1]);
					drawText("%@%X%d", 0x14, -1, temp_fp + var_s4->drawXOffset + textWidth + 0x2C, D_800D6D98[1]);
					break;
				case 0x8:
					switch (languageIndex)
					{
					default:
					case 0x0:
						drawText("%@%s%@%s", -1, -1, &D_800D6DB6, 0xA, -1, levelNamesEnglish[(u8)D_800D6D92]);
						break;
					case 0x1:
						drawText("%@%s%@%s", -1, -1, &D_800D6DB6, 0xA, -1, levelNamesFrench[(u8)D_800D6D92]);
						break;
					case 0x2:
						drawText("%@%s%@%s", -1, -1, &D_800D6DB6, 8, -1, levelNamesGerman[(u8)D_800D6D92]);
						break;
					}
					textWidth = func_80071760_41C10(D_800D6DA0);
					drawText("%@%X%d", 0x14, -1, temp_fp + var_s4->drawXOffset + textWidth + 0x2C, D_800D6DA0);
					break;
				case 0x9:
					drawText("%@%s", -1, -1, &D_800AED70[D_800AED74[6]]);
					break;
				case 0xA:
					drawText("%@%s", -1, -1, &D_800AED70[D_800AED74[7]]);
					break;
				case 0xB:
					drawText("%@%s", -1, -1, &D_800AED70[D_800AED74[8]]);
					break;
				case 0xC:
					drawText("%@%s", -1, -1, &D_800AED70[D_800AED74[9]]);
					break;
				case 0xD:
					drawText("%@%s", -1, -1, &D_800AED70[D_800AED74[10]]);
					break;
				case 0xE:
					drawText("%@%s", -1, -1, &D_800AED70[D_800AED74[8]]);
					break;
				case 0xF:
					drawText("%@%s", -1, -1, &D_800AED70[D_800AED74[11]]);
					break;
				case 0x10:
					drawText("%@%s", -1, -1, &D_800AED70[D_800AED74[12]]);
					break;
				case 0x11:
					temp_t6 = (u32)(gameState & 0x60) >> 5;
					switch (temp_t6)
					{
					case 0x0:
						drawText("%@%s", -1, -1, &D_800AED70[D_800AED74[13]]);
						break;
					case 0x1:
						drawText("%@%s", -1, -1, &D_800AED70[D_800AED74[14]]);
						break;
					case 0x2:
						drawText("%@%s", -1, -1, &D_800AED70[D_800AED74[15]]);
						break;
					case 0x3:
						drawText("%@%s", -1, -1, &D_800AED70[D_800AED74[16]]);
						break;
					}
					break;
				case 0x12:
					temp_t9 = (u32)(gameState & 0x18) >> 3;
					switch (temp_t9)
					{
					case 0x0:
						drawText("%@%s", -1, -1, &D_800AED70[D_800AED74[17]]);
						break;
					case 0x1:
						drawText("%@%s", -1, -1, &D_800AED70[D_800AED74[18]]);
						break;
					case 0x2:
						drawText("%@%s", -1, -1, &D_800AED70[D_800AED74[19]]);
						break;
					case 0x3:
						drawText("%@%s", -1, -1, &D_800AED70[D_800AED74[20]]);
						break;
					}
					break;
				case 0x13:
					if (gameState & 4)
					{
						drawText("%@%s", -1, -1, &D_800AED70[D_800AED74[21]]);
					}
					else
					{
						drawText("%@%s", -1, -1, &D_800AED70[D_800AED74[22]]);
					}
					break;
				case 0x14:
					temp_t7 = gameState & 3;
					switch (temp_t7)
					{
					case 0x0:
						drawText("%@%s", -1, -1, &D_800AED70[D_800AED74[23]]);
						break;
					case 0x1:
						drawText("%@%s", -1, -1, &D_800AED70[D_800AED74[24]]);
						break;
					case 0x3:
						drawText("%@%s", -1, -1, &D_800AED70[D_800AED74[25]]);
						break;
					}
					break;
				case 0x15:
					drawText("%@%s", -1, -1, &D_800AED70[D_800AED74[11]]);
					break;
				case 0x16:
					drawText("%@%s", -1, -1, &D_800AED70[D_800AED74[26]]);
					break;
				case 0x17:
					drawText("%@%s", -1, -1, &D_800AED70[D_800AED74[27]]);
					break;
				case 0x18:
					drawText("%@%s", -1, -1, &D_800AED70[D_800AED74[28]]);
					break;
				case 0x19:
					drawText("%@%s", -1, -1, &D_800AED70[D_800AED74[29]]);
					break;
				case 0x1A:
					drawText("%@%s", -1, -1, &D_800AED70[D_800AED74[29]]);
					break;
				case 0x1B:
					drawText("%@%s", -1, -1, &D_800AED70[D_800AED74[30]]);
					break;
				case 0x1C:
					drawText("%@%s", -1, -1, &D_800AED70[D_800AED74[31]]);
					break;
				case 0x1D:
				case 0x1E:
				case 0x1F:
				case 0x20:
				case 0x21:
				case 0x22:
				case 0x23:
				case 0x24:
				case 0x25:
				case 0x26:
				case 0x27:
				case 0x28:
				case 0x29:
				case 0x2A:
				case 0x2B:
				case 0x2C:
				case 0x2D:
				case 0x2E:
				case 0x2F:
				case 0x30:
				case 0x31:
				case 0x32:
				case 0x33:
				case 0x34:
				case 0x35:
				case 0x36:
					drawText("%@%c", -1, -1, temp_v1_13 + 0x24);
					break;
				case 0x37:
					drawText("%@%c", -1, -1, 0x7C);
					break;
				case 0x38:
					drawText("%@%c", -1, -1, 0x7B);
					break;
				case 0x39:
					drawText("%@%s", -1, -1, D_80047FA8);
					break;
				case 0x3A:
					drawText("%@%s", -1, -1, &D_800AED70[D_800AED74[32]]);
					break;
				case 0x3B:
					drawText("%@%s", -1, -1, &D_800AED70[D_800AED74[33]]);
					break;
				case 0x3C:
					drawText("%@%s", -1, -1, &D_800AED70[D_800AED74[34]]);
					break;
				case 0x3D:
					drawText("%@%s", -1, -1, &D_800AED70[D_800AED74[35]]);
					break;
				case 0x3E:
					drawText("%@%s", -1, -1, &D_800AED70[D_800AED74[36]]);
					break;
				case 0x3F:
					drawText("%@%s", -1, -1, &D_800AED70[D_800AED74[37]]);
					break;
				case 0x40:
					drawText("%@%s", -1, -1, &D_800AED70[D_800AED74[38]]);
					DrawWeaponIcon(0x4F, 0x7E, var_f20, spEC);
					break;
				case 0x41:
					drawText("%@%s", -1, -1, &D_800AED70[D_800AED74[39]]);
					DrawSmallInventoryModels(0xB4, -0x3C, -0x190, var_f20);
					break;
				case 0x42:
					drawText("%@%s", -1, -1, &D_800AED70[D_800AED74[40]]);
					break;
				case 0x43:
					temp_v0_14 = StoreCurrentLevelPlayTimeAndGetTotalPlayTimeSeconds();
					temp_lo = temp_v0_14 / 60U;
					temp_lo_2 = temp_lo / 60U;
					var_t0_3 = temp_lo_2;
					var_t1_3 = temp_lo % 60U;
					var_t2 = temp_v0_14 % 60U;
					bodyValue = 0x10;
					if (temp_lo_2 >= 0x64U)
					{
						var_t0_3 = 0x63;
						var_t1_3 = 0x3B;
						var_t2 = 0x3B;
					}
					if (languageIndex == 1)
					{
						bodyValue = 0xF;
					}
					else
					{
						bodyValue = 0x10;
					}
					if ((var_t0_3 < 0xAU) && (var_t1_3 < 0xAU) && (var_t2 < 0xAU))
					{
						drawText("%@%s 0%d:0%d:0%d", bodyValue, 0, &D_800AED70[D_800AED74[41]], var_t0_3, var_t1_3, var_t2);
					}
					else if ((var_t1_3 < 0xAU) && (var_t2 < 0xAU))
					{
						drawText("%@%s %d:0%d:0%d", bodyValue, 0, &D_800AED70[D_800AED74[41]], var_t0_3, var_t1_3, var_t2);
					}
					else if ((var_t0_3 < 0xAU) && (var_t1_3 < 0xAU))
					{
						drawText("%@%s 0%d:0%d:%d", bodyValue, 0, &D_800AED70[D_800AED74[41]], var_t0_3, var_t1_3, var_t2);
					}
					else if ((var_t0_3 < 0xAU) && (var_t2 < 0xAU))
					{
						drawText("%@%s 0%d:%d:0%d", bodyValue, 0, &D_800AED70[D_800AED74[41]], var_t0_3, var_t1_3, var_t2);
					}
					else if (var_t0_3 < 0xAU)
					{
						drawText("%@%s 0%d:%d:%d", bodyValue, 0, &D_800AED70[D_800AED74[41]], var_t0_3, var_t1_3, var_t2);
					}
					else if (var_t1_3 < 0xAU)
					{
						drawText("%@%s %d:0%d:%d", bodyValue, 0, &D_800AED70[D_800AED74[41]], var_t0_3, var_t1_3, var_t2);
					}
					else if (var_t2 < 0xAU)
					{
						drawText("%@%s %d:%d:0%d", bodyValue, 0, &D_800AED70[D_800AED74[41]], var_t0_3, var_t1_3, var_t2);
					}
					else
					{
						drawText("%@%s %d:%d:%d", bodyValue, 0, &D_800AED70[D_800AED74[41]], var_t0_3, var_t1_3, var_t2);
					}
					if (languageIndex == 1)
					{
						temp_lo_3 = (s32)(D_8004816A * 0x64) / (s32)(u8)D_800314C4;
						drawText("%@%s %d%%", -2, 0, &D_800AED70[D_800AED74[42]], (temp_lo_3 > 0x64 ? 0x64 : temp_lo_3));
					}
					else
					{
						temp_lo_4 = (s32)(D_8004816A * 0x64) / (s32)(u8)D_800314C4;
						drawText("%@%s %d%%", -1, 0, &D_800AED70[D_800AED74[42]], (temp_lo_4 > 0x64 ? 0x64 : temp_lo_4));
					}
					if (bodyValue) {}
					switch (languageIndex)
					{
					default:
					case 0x0:
						drawText("%@%s%@%s", -1, -1, D_80047FA8, 0xA, -1, levelNamesEnglish[currentLevel]);
						break;
					case 0x1:
						drawText("%@%s%@%s", -1, -1, D_80047FA8, 0xA, -1, levelNamesFrench[currentLevel]);
						break;
					case 0x2:
						drawText("%@%s%@%s", -1, -1, D_80047FA8, 8, -1, levelNamesGerman[currentLevel]);
						break;
					}
					bodyValue = (s16)func_80071760_41C10(StoreCurrentLevelStatsAndGetTotalScore());
					drawText("%@%X%d", 0x14, -1, temp_fp + var_s4->drawXOffset + bodyValue + 0x2C, StoreCurrentLevelStatsAndGetTotalScore());
					break;
				case 0x44:
					drawText("%@%s", -1, -1, &D_800AED70[D_800AED74[38]]);
					DrawWeaponIcon(0x4F, 0x83, var_f20, spEC);
					break;
				case 0x45:
					drawText("%@%s", -1, -1, &D_800AED70[D_800AED74[39]]);
					DrawSmallInventoryModels(0xB4, -0x3C, -0x190, var_f20);
					break;
				case 0x46:
					drawText("%@%s", -1, -1, &D_800AED70[D_800AED74[43]]);
					break;
				case 0x47:
					drawText("%@%s", -1, -1, &D_800AED70[D_800AED74[44]]);
					break;
				case 0x48:
					drawText("%@%s", -1, -1, &D_800AED70[D_800AED74[45]]);
					break;
				case 0x49:
					drawText("%@%s", -1, -1, &D_800AED70[D_800AED74[46]]);
					break;
				case 0x4A:
					drawText("%@%s", -1, -1, &D_800AED70[D_800AED74[47]]);
					DrawLargeWeaponIcon(0xD7, 0x78, var_f20, spEC);
					break;
				case 0x4B:
					drawText("%@%s", -1, -1, &D_800AED70[D_800AED74[48]]);
					if (D_800D74AC == 0xC)
					{
						switch (languageIndex)
						{
						default:
						case 0x0:
							sp60 = levelNamesEnglish[3];
							sp5C = levelNamesEnglish[4];
							bodyValue = levelNamesEnglish[1];
							var_t0_4 = levelNamesEnglish[2];
							break;
						case 0x1:
							sp60 = levelNamesFrench[3];
							sp5C = levelNamesFrench[4];
							bodyValue = levelNamesFrench[1];
							var_t0_4 = levelNamesFrench[2];
							break;
						case 0x2:
							sp60 = levelNamesGerman[3];
							sp5C = levelNamesGerman[4];
							bodyValue = levelNamesGerman[1];
							var_t0_4 = levelNamesGerman[2];
							break;
						}
						sp64 = var_t0_4;
						drawText("%C%a", 0, 0, 0, 0xFF);
						temp_v1_14 = (alienArtefacts & 1) + (((s16)alienArtefacts >> 1) & 1) + (((s16)alienArtefacts >> 2) & 1);
						if (languageIndex == 2)
						{
							sp64 = var_t0_4;
							drawText("%@%X%YGriechen.: %d:3", -1, -1, 0x5A, 0x17C, temp_v1_14);
						}
						else
						{
							sp64 = var_t0_4;
							drawText("%@%X%Y%s: %d:3", -1, -1, 0x5A, 0x17C, bodyValue, temp_v1_14);
						}
						temp_v1_14 = (((s16)alienArtefacts >> 3) & 1) + (((s16)alienArtefacts >> 4) & 1) + (((s16)alienArtefacts >> 5) & 1);
						drawText("%@%X%Y%s: %d:3", -1, -1, 0x5A, 0x1C2, sp64, temp_v1_14);
						temp_v1_14 = (((s16)alienArtefacts >> 6) & 1) + (((s16)alienArtefacts >> 7) & 1) + (((s16)alienArtefacts >> 8) & 1);
						drawText("%@%X%Y%s: %d:3", -1, -1, 0x5A, 0x208, sp60, temp_v1_14);
#if defined(VERSION_EU)
						if (!(gameInfoFlags & 0x80)) {
#endif
						temp_v1_14 = (((s16)alienArtefacts >> 9) & 1) + (((s16)alienArtefacts >> 0xA) & 1) + (((s16)alienArtefacts >> 0xB) & 1);
						drawText("%@%X%Y%s: %d:3", -1, -1, 0x5A, 0x24E, sp5C, temp_v1_14);
#if defined(VERSION_EU)
						}
#endif
						drawText("%@", -1, -1);
					}
					DrawLargeSelectedInventoryItemModel(-0xC8, -0x32, -0x190, var_f20);
					break;
				case 0x4C:
					temp_v0_15 = weaponSlots[D_800D74AE];
					if (!temp_v0_15)
					{
						break;
					}
					switch (temp_v0_15)
					{
					case 0x1:
						var_s5 = (s32)fuelLabels[languageIndex];
						break;
					case 0x2:
						var_s5 = (s32)&D_800AED70[D_800AED74[49]];
						break;
					case 0x3:
						var_s5 = (s32)&D_800AED70[D_800AED74[50]];
						break;
					case 0x4:
						var_s5 = (s32)&D_800AED70[D_800AED74[51]];
						break;
					case 0x5:
						var_s5 = (s32)&D_800AED70[D_800AED74[52]];
						break;
					case 0x6:
						var_s5 = (s32)&D_800AED70[D_800AED74[53]];
						break;
					case 0x7:
						var_s5 = (s32)&D_800AED70[D_800AED74[54]];
						break;
					case 0x8:
						var_s5 = (s32)&D_800AED70[D_800AED74[55]];
						break;
					case 0x9:
						var_s5 = (s32)&D_800AED70[D_800AED74[56]];
						break;
					case 0xA:
						if (currentLevel == LEVEL_GREECE)
						{
							var_s5 = (s32)&D_800AED70[D_800AED74[57]];
						}
						else if (currentLevel == LEVEL_JAVA)
						{
							var_s5 = (s32)&D_800AED70[D_800AED74[58]];
						}
						else if (currentLevel == LEVEL_AMERICA)
						{
							var_s5 = (s32)&D_800AED70[D_800AED74[59]];
						}
						else if (currentLevel == LEVEL_SIBERIA)
						{
							var_s5 = (s32)&D_800AED70[D_800AED74[60]];
						}
						break;
					case 0xB:
						var_s5 = (s32)vehicleWeapon1Labels[languageIndex];
						break;
					case 0xC:
						var_s5 = (s32)D_800947F0_64CA0[languageIndex];
						break;
					case MOD_FLAMETHROWER_ITEM: // Mod: past the end of D_800947C0_64C70
						var_s5 = (s32)"Flamethrower";
						break;
					default:
						weaponType = temp_v0_15;
						var_s5 = D_800947C0_64C70[weaponType];
						break;
					}
					drawText("%X", 0);
					drawText("%@%s", 0x80, -1, var_s5);
					break;
				case 0x4D:
					if (D_800D74AC != 0)
					{
						if (currentLevel == LEVEL_GREECE)
						{
							switch (D_800D74AC)
							{
							case 0x1:
								var_s5 = (s32)&D_800AED70[D_800AED74[61]];
								break;
							case 0x6:
								var_s5 = (s32)&D_800AED70[D_800AED74[62]];
								break;
							case 0x7:
								var_s5 = (s32)&D_800AED70[D_800AED74[63]];
								break;
							case 0x8:
								var_s5 = (s32)&D_800AED70[D_800AED74[64]];
								break;
							case 0xA:
								var_s5 = (s32)&D_800AED70[D_800AED74[65]];
								break;
							case 0xB:
								var_s5 = (s32)&D_800AED70[D_800AED74[66]];
								break;
							case 0xC:
								var_s5 = (s32)&D_800AED70[D_800AED74[67]];
								break;
							}
						}
						else if (currentLevel == LEVEL_JAVA)
						{
							switch (D_800D74AC)
							{
							case 0x1:
								var_s5 = (s32)&D_800AED70[D_800AED74[68]];
								break;
							case 0x3:
								var_s5 = (s32)&D_800AED70[D_800AED74[69]];
								break;
							case 0x4:
								var_s5 = (s32)&D_800AED70[D_800AED74[70]];
								break;
							case 0x5:
								var_s5 = (s32)&D_800AED70[D_800AED74[71]];
								break;
							case 0x6:
								var_s5 = (s32)&D_800AED70[D_800AED74[72]];
								break;
							case 0x7:
								var_s5 = (s32)&D_800AED70[D_800AED74[73]];
								break;
							case 0xB:
								var_s5 = (s32)&D_800AED70[D_800AED74[66]];
								break;
							case 0xC:
								var_s5 = (s32)&D_800AED70[D_800AED74[67]];
								break;
							}
						}
						else if (currentLevel == LEVEL_AMERICA)
						{
							switch (D_800D74AC)
							{
							case 0x1:
								var_s5 = (s32)&D_800AED70[D_800AED74[74]];
								break;
							case 0x2:
								var_s5 = (s32)&D_800AED70[D_800AED74[75]];
								break;
							case 0x4:
								var_s5 = (s32)&D_800AED70[D_800AED74[76]];
								break;
							case 0x5:
								var_s5 = (s32)&D_800AED70[D_800AED74[77]];
								break;
							case 0x6:
								var_s5 = (s32)&D_800AED70[D_800AED74[78]];
								break;
							case 0x7:
								var_s5 = (s32)&D_800AED70[D_800AED74[79]];
								break;
							case 0x8:
								var_s5 = (s32)&D_800AED70[D_800AED74[80]];
								break;
							case 0xB:
								var_s5 = (s32)&D_800AED70[D_800AED74[66]];
								break;
							case 0xC:
								var_s5 = (s32)&D_800AED70[D_800AED74[67]];
								break;
							}
						}
						else if (currentLevel == LEVEL_SIBERIA)
						{
							switch (D_800D74AC)
							{
							case 0x3:
								var_s5 = (s32)&D_800AED70[D_800AED74[81]];
								break;
							case 0x4:
								var_s5 = (s32)&D_800AED70[D_800AED74[82]];
								break;
							case 0x5:
								var_s5 = (s32)&D_800AED70[D_800AED74[83]];
								break;
							case 0x6:
								var_s5 = (s32)&D_800AED70[D_800AED74[84]];
								break;
							case 0xB:
								var_s5 = (s32)&D_800AED70[D_800AED74[66]];
								break;
							case 0xC:
								var_s5 = (s32)&D_800AED70[D_800AED74[67]];
								break;
							}
						}
					}
					else
					{
						var_s5 = (s32)&D_800AED70[D_800AED74[85]];
					}
					drawText("%X", 0);
					drawText("%@%s", 0x80, -1, var_s5);
					break;
				case 0x4E:
					drawText("%@%s", -1, -1, &D_800AED70[D_800AED74[93]]);
					break;
				case 0x4F:
					drawText("%@Leviathan", -1, -1);
					break;
				case 0x50:
					drawText("%@Cerberus", -1, -1);
					break;
				case 0x51:
					drawText("%@Moloch", -1, -1);
					break;
				case 0x52:
					drawText("%@Beelzebub", -1, -1);
					break;
				case 0x53:
					drawText("%@Tomegatherion", -1, -1);
					break;
				case 0x55:
					drawText("%@Deutsch", -1, -1);
					break;
				case 0x56:
					drawText("%@English", -1, -1);
					break;
				case 0x57:
					drawText("%@Fran\347ais", -1, -1);
					break;
				case 0x58:
					drawText("%@%s", -1, -1, &D_800AED70[D_800AED74[96]]);
					break;
				case 0x59:
					drawText("%@%s", -1, -1, &D_800AED70[D_800AED74[94]]);
					break;
				case 0x5A:
					drawText("%@%s", -1, -1, &D_800AED70[D_800AED74[95]]);
					break;
				case 0x5B:
					drawText("%@Superhero", -1, -1);
					break;
				}
			}
			temp_v0_16 = var_s4->transitionProgress;
			temp_v0_16 += var_s4->transitionStep;
			if (temp_v0_16 >= 0x10000)
			{
				var_s4->transitionStep = 0;
				var_s4->transitionProgress = 0xFFFF;
				if (var_s4->windowState == 4)
				{
					func_80070970_40E20(var_s4, 1);
				}
				continue;
			}
			else if (temp_v0_16 <= 0)
			{
				var_s4->transitionStep = 0;
				var_s4->transitionProgress = 0;
				var_s4->windowState = 0;
				continue;
			}
			else
			{
				var_s4->transitionProgress = (u16)temp_v0_16;
			}
		}
	} while (var_s4++, var_s0--);
	sp114[0] = var_s5;
	drawText("%H%V%X%Y", 0x400, 0x400, 0, 0);
}

s32 D_8009485C_64D0C = 0;

// Draws the main menu items transparency effect ?
void func_80075710_45BC0(void) {
	s32 pad[22];

	guOrtho(matrixCursor, 0.0f, 160.0f, 120.0f, 0.0f, -10000.0f, 10000.0f, 1.0f);
	gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_PROJECTION);

	guRotate(matrixCursor, 0.0f, 1.0f, 0.0f, 0.0f);
	gSPMatrix(displayListCursor++, OS_PHYSICAL_TO_K0(matrixCursor), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
	matrixCursor++;

	gDPPipeSync(displayListCursor++);
	gDPLoadSync(displayListCursor++);
	gDPSetCycleType(displayListCursor++, G_CYC_COPY);
	gDPSetTexturePersp(displayListCursor++, G_TP_NONE);
	gSPTexture(displayListCursor++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
	gDPSetCombineMode(displayListCursor++, G_CC_DECALRGBA, G_CC_DECALRGBA);

	{
		s32 rowIndex;
		s32 rowTextureOffset;
		s32 pad2;
		s32 rowTopY;
		s32 rowBottomY;
		s32 pad3;
		u16 (*textureBase)[1024];
		u16 (*textureImage)[1024]; s16 right;
		textureBase = (u16 (*)[1024])D_800AED88; 	rowIndex = 0; rowBottomY = 0x20; rowTopY = 0; for (; rowBottomY != 0x120; rowIndex += 0xA, rowTopY += 0x20, rowBottomY += 0x20) {
			textureImage = &textureBase[rowIndex];  		for (rowTextureOffset = 0; rowTextureOffset != 0x140; rowTextureOffset += 0x20) {
				gDPSetTextureImage(displayListCursor++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, textureImage);
				textureImage++;
				gDPTileSync(displayListCursor++);
				gDPSetTile(displayListCursor++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 0, 0, G_TX_RENDERTILE, 0,
				G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOLOD,
				G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOLOD);
				gDPLoadSync(displayListCursor++);
				gDPLoadBlock(displayListCursor++, G_TX_RENDERTILE, 0, 0, 1023, 256);
				gDPTileSync(displayListCursor++);
				gDPSetTile(displayListCursor++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 8, 0, G_TX_RENDERTILE, 0,
				G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOLOD,
				G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOLOD);
				right = (s16)rowTextureOffset + 0x20; gDPSetTileSize(displayListCursor++, G_TX_RENDERTILE, 0, 0, 0x7C, 0x7C);

				gSPTextureRectangle(displayListCursor++, rowTextureOffset << 2, rowTopY << 2, (right << 2) - 1,
				(rowBottomY << 2) - 1, G_TX_RENDERTILE, 0, 0, 0x1000, 0x400);
			}
		}
	}
	gDPPipeSync(displayListCursor++);
	gDPSetCycleType(displayListCursor++, G_CYC_1CYCLE);
	gDPSetTexturePersp(displayListCursor++, G_TP_PERSP);
	gSPTexture(displayListCursor++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_OFF);
	gDPSetCombineMode(displayListCursor++, G_CC_SHADE, G_CC_SHADE);
}

// Sets background color of selectable interface items?
// US func_80075B64_46014 (src: GUESS, medium)
// EU func_80075BA4_46054
void DrawFrontendDimOverlay(s16 arg0) {
	gDPPipeSync(displayListCursor++);
	gDPSetCycleType(displayListCursor++, G_CYC_1CYCLE);
	gSPClearGeometryMode(displayListCursor++, G_ZBUFFER | G_FOG);
	gDPSetRenderMode(displayListCursor++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
	gDPSetTextureLUT(displayListCursor++, G_TT_NONE);
	gDPSetCombineMode(displayListCursor++, G_CC_PRIMITIVE, G_CC_PRIMITIVE);
	gDPSetPrimColor(displayListCursor++, 0, 0, 0x00, 0x00, 0x00, arg0);
	gDPPipeSync(displayListCursor++);
	gDPFillRectangle(displayListCursor++, 0, 0, 320, 240);
}

// Show version info on title screen if slot 3 named GRIMLN
// US func_80075C84_46134
void DrawBuildInfo(void) {
	if (D_800D6DA8[2][0] == 0x47) {
		if (D_800D6DA8[2][1] == 0x52) {
			if (D_800D6DA8[2][5] == 0x4E) {
				if (D_800D6DA8[2][3] == 0x4D) {
					if (D_800D6DA8[2][4] == 0x4C) {
						if (D_800D6DA8[2][2] == 0x49) {
							drawText("%W", 0x14, 0x14, 0x12C, 0xF0);
#ifdef VERSION_EU
							drawText("%@Made: %s on %s\n", 1, 0, "10:59:24", "Aug 28 1998");
#else
							drawText("%@Made: %s on %s\n", 1, 0, "19:43:03", "Aug 27 1998");
#endif
#ifdef VERSION_EU
							drawText("%@version F2.6 PAL", 1, 1);
#else
							drawText("%@version B6.5 Midway", 1, 1);
#endif
						}
					}
				}
			}
		}
	}
}

void func_80075D58_46208(s32 arg0) {
	static s32 D_80094860_64D10 = 0;
	u16 perspectiveNormal;

	PlayTitleMusic();
	if (currentFrontendState != FE_STATE_PRESS_START) {
		func_800791A0_49650(3);
		return;
	}

	func_800791A0_49650(2);
	guPerspective(matrixCursor, &perspectiveNormal, 73.0f, 1.25f, 150.0f, 1500.0f, 1.0f);
	gSPPerspNormalize(displayListCursor++, perspectiveNormal);
	gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_PROJECTION);

	guLookAt(matrixCursor, 0.0f, 300.0f, 370.0f, 0.0f, 0.0f, 0.0f, 0.2f, 1.0f, 0.0f);
	gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_NOPUSH | G_MTX_MUL | G_MTX_PROJECTION);

	gDPPipeSync(displayListCursor++);
	gDPSetCycleType(displayListCursor++, G_CYC_1CYCLE);
	gDPSetRenderMode(displayListCursor++, G_RM_AA_ZB_OPA_SURF, G_RM_AA_ZB_OPA_SURF2);
	gSPClearGeometryMode(displayListCursor++, 0xFFFFFFFF);
	gSPSetGeometryMode(displayListCursor++, G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH);
	gSPClipRatio(displayListCursor++, FRUSTRATIO_4);
	gDPPipeSync(displayListCursor++);
	gDPSetColorDither(displayListCursor++, G_CD_MAGICSQ);
	gDPSetTexturePersp(displayListCursor++, G_TP_PERSP);
	gDPSetTextureLUT(displayListCursor++, G_TT_NONE);
	gDPSetAlphaCompare(displayListCursor++, G_AC_NONE);
	gSPTexture(displayListCursor++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_OFF);
	gDPSetCombineMode(displayListCursor++, G_CC_SHADE, G_CC_SHADE);
	gDPPipeSync(displayListCursor++);

	D_80052B40.unk0 = 10;
	D_80052B40.unk2 = 120;
	D_80052B40.unk4 = 0;

	if (arg0 != 0) {
		D_80052B48.unk0 = (s16)((-D_80094860_64D10 * 30) + 30);
	} else {
		D_80052B48.unk0 = (s16)(-D_80094860_64D10 * 30);
	}
	D_80052B48.unk2 = 0;
	D_80052B48.unk4 = 0;
	D_80052B50.unk0 = 200;
	D_80052B50.unk2 = 200;
	D_80052B50.unk4 = 200;

	guLookAtReflect(matrixCursor, &D_800D78E0[D_80031B84_32784], 0.0f, 300.0f, 370.0f,
								(float)D_80052B40.unk0, (float)D_80052B40.unk2, (float)D_80052B40.unk4,
								0.0f, 1.0f, 0.0f);
	gSPLookAt(displayListCursor++, &D_800D78E0[D_80031B84_32784]);
	func_800039D0_45D0(&D_80052B40, &D_80052B48, &D_80052B50, matrixCursor);
	gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
	gSPDisplayList(displayListCursor++, D_4050010);
	gDPPipeSync(displayListCursor++);
	gDPSetCombineMode(displayListCursor++, G_CC_SHADE, G_CC_SHADE);

	if (arg0 != 0) {
		D_80052B48.unk0 = (s16)((D_80094860_64D10 * 63) - 63);
	} else {
		D_80052B48.unk0 = (s16)(D_80094860_64D10 * 63);
	}
	D_80052B48.unk2 = 0;
	D_80052B48.unk4 = 0;

	guLookAtReflect((Mtx *)matrixCursor, &D_800D7920[D_80031B84_32784], 0.0f, 300.0f, 370.0f,
								(float)D_80052B40.unk0, (float)D_80052B40.unk2, (float)D_80052B40.unk4,
								0.0f, 1.0f, 0.0f);
	gSPLookAt(displayListCursor++, &D_800D7920[D_80031B84_32784]);
	func_800039D0_45D0(&D_80052B40, &D_80052B48, &D_80052B50, matrixCursor);
	gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
	gSPDisplayList(displayListCursor++, D_40519B0);

	DrawBuildInfo();
	gDPPipeSync(displayListCursor++);

	if (arg0 == 0) {
		D_80094860_64D10 = D_80094860_64D10 + 1;
	}
}

// AI - Runs several frontend update/render passes for four ticks.
void func_800764B4_46964(void) {
	s32 i;

	i = 3;
	do {
		func_80075D58_46208(0);
		DrawInterfaceItems();
		func_8000B044_BC44();
		EndAndSubmitDisplayList();
	} while (i--);
}

// Comet explodes, credits, mission success screen, then kiss sequence
// US func_80076504_469B4
s32 DoGameCompletedSequence(void)
{
	s32 result;
	s32 fadeResult;
	result = 1;
	func_8007949C_4994C(StoreCurrentLevelStatsAndGetTotalScore(), 0);
	D_80052ACA = GAME_PHASE_MOVIE_PLAYBACK;
	D_8004772C = 0xFF;
	D_80047730 = 0x40;
	D_80047734 = 0;
	D_80047738 = D_80047739 = D_8004773A = 0;
	D_800D74AA = 0;
	D_800D6D8C = 1;
	gDPSetAlphaDither(displayListCursor++, G_AD_NOISE);
	gDPSetColorDither(displayListCursor++, G_CD_BAYER);
	drawText("%C%a", 0xE6, 0xE6, 0xE6, 0xFF);
	func_8007D7E0_4DC90();
	
	PlayGameCompletedMusic();
	do
	{
		func_800791A0_49650(1);
		gDPSetAlphaDither(displayListCursor++, G_AD_PATTERN);
		fadeResult = func_8007D91C_4DDCC(1);
		gDPFullSync(displayListCursor++);
		gSPEndDisplayList(displayListCursor++);
		osSendMesg(&displayListDoneMesgQueue, &D_800314CC_320CC, 1);
		if (fadeResult != 0)
		{
			result = 2;
			StartScreenFadeOut(0, 0, 0, 0x10);
		}
	} while (UpdateScreenFadeOut() == 0);
	ShowGameCredits();
	ShowMissionSuccessScreen();
	D_80052ACA = GAME_PHASE_MOVIE_PLAYBACK;
	D_8004772C = 0xFF;
	D_80047730 = 0x40;
	D_80047734 = 0;
	D_80047738 = D_80047739 = D_8004773A = 0;
	D_800D74AA = 0;
	D_800D6D8C = 1;
	gDPSetAlphaDither(displayListCursor++, G_AD_NOISE);
	gDPSetColorDither(displayListCursor++, G_CD_BAYER);
	func_8007D7E0_4DC90();
	
	do
	{
		func_800791A0_49650(1);
		gDPSetAlphaDither(displayListCursor++, G_AD_PATTERN);
		fadeResult = func_8007D91C_4DDCC(2);
		gDPFullSync(displayListCursor++);
		gSPEndDisplayList(displayListCursor++);
		osSendMesg(&displayListDoneMesgQueue, &D_800314CC_320CC, 1);
		if (fadeResult != 0)
		{
			result = 2;
			StartScreenFadeOut(0, 0, 0, 0x10);
		}
	} while (UpdateScreenFadeOut() == 0);
	D_80052ACA = GAME_PHASE_FRONTEND;
	func_800056A8_62A8();
	func_800056A8_62A8();
	RemoveAllInterfaceItems();
	return result;
}

// US func_8007685C_46D0C
s32 DoPalZeroGameCompletedSequence(void) {
	func_8007949C_4994C(StoreCurrentLevelStatsAndGetTotalScore(), 0);
	ShowMissionSuccessScreen();
	PlayGameCompletedMusic();
	ShowGameCredits();
	D_80052ACA = GAME_PHASE_FRONTEND;
	func_800056A8_62A8();
	func_800056A8_62A8();
	RemoveAllInterfaceItems();
	return 2;
}

// doIntroMovieLoop
u32 D_80094864_64D14 = 0;

// Intro movie event start frames
IntroStartFrames D_80094868_64D18 = {{
	0x00000000,
	0x0000021C,
	0x0000045B,
	0x00000596,
	0x000006E7,
	0x000008B1,
	0x00000A87,
	0x00000C03,
	0x00000D89,
	0x00000F87,
	0x0000128E,
}};

IntroStopFrames D_80094894_64D44 = {{
	0x00000002,
	0x000001C2,
	0x000004E2,
	0x0000064F,
	0x000007D0,
	0x00000997,
	0x00000BFE,
	0x00000FD2,
}};

// US func_800768C4_46D74
s32 StartIntroCutscene(void) {
	static s32 movieFrame = 0;
	static s8 startIndex = 0;
	static s8 stopIndex = 0;
	s32 result;
	s32 fadeResult;
	s32 idx;
	IntroStartFrames timingA;
	s32 elapsedSeconds;
	IntroStopFrames timingB;
	OSMesgQueue *messageQueue = &displayListDoneMesgQueue;
	s32 framesPerSecond;

	result = 1;
	framesPerSecond = 60;

	timingA = D_80094868_64D18;
	timingB = D_80094894_64D44;

	D_80052ACA = GAME_PHASE_MOVIE_PLAYBACK;
	D_8004772C = 0xFF;
	D_80047730 = 0x40;
	D_80047734 = 0;
	D_80047738 = D_80047739 = D_8004773A = 0;
	D_800D74AA = 0;
	D_800D6D8C = 1;

	gDPSetAlphaDither(displayListCursor++, G_AD_NOISE);
	gDPSetColorDither(displayListCursor++, G_CD_BAYER);

	drawText("%C%a", 0xE6, 0xE6, 0xE6, 0xFF);
	func_8007D7E0_4DC90();
	ShowIntroTextCrawl();

	do {
		if (result) {}
		func_800791A0_49650(1);

		gDPSetAlphaDither(displayListCursor++, G_AD_PATTERN);
		fadeResult = func_8007D91C_4DDCC(0);
		elapsedSeconds = viRetraceCount / framesPerSecond;
		if (elapsedSeconds) {}

		func_8000B044_BC44();
		gDPFullSync(displayListCursor++);
		gSPEndDisplayList(displayListCursor++);

		osSendMesg(messageQueue, &D_800314CC_320CC, 1);

		idx = startIndex;
		if (movieFrame == timingA.frames[idx]) {
			PlayIntroMovieCueA(startIndex++);
			D_800313E0++;
		}

		idx = stopIndex;
		if (movieFrame == timingB.frames[idx]) {
			PlayIntroMovieCueB(stopIndex++);
			D_800313DC++;
		}

		movieFrame++;

		if ((isButtonNewlyPressed(CONTROLLER_ONE, BUTTON_A | BUTTON_START) != 0) || (fadeResult != 0)) {
			result = 2;
			StartScreenFadeOut(0, 0, 0, 0x10);
		}
	} while (UpdateScreenFadeOut() == 0);

	D_800313D8++;
	movieFrame = 0;
	D_80052ACA = GAME_PHASE_FRONTEND;
	stopIndex = 0;
	startIndex = 0;

	func_800056A8_62A8();
	func_800056A8_62A8();
	RemoveAllInterfaceItems();

	return result;
}

// Weapon/vehicle display list offsets
DListPtrsCopy D_800948C0_64D70 = {{
	0x040A32C0,
	0x040A2850,
	0x040A20A0,
	0x040A1820,
	0x040A4348,
	0x040A0F98,
	0x040A09C0,
	0x040A5248,
}};

// US func_80076C98_47148
s16 ShowSelectSlotScreen(void) {
	s32 selectedFile;
	u32 frameCounter;
	s32 saveFile;
	s32 terminal;
	u8 saveFileName[28];
	s32 result;
	s32 fade;
	s32 hasCorruptSave;

	D_800D74A6 = currentSaveFileIndex + 2;
	windowSelection = D_800D74A6;
	frameCounter = 0;
	result = 1;
	hasCorruptSave = 0;
	if (result) {}
	func_8007166C_41B1C();

	D_800909B0_60E60[2].itemState = 0;
	D_800909B0_60E60[3].itemState = 0;
	D_800909B0_60E60[4].itemState = 0;
	D_800909B0_60E60[windowSelection].itemState = 1;

	if (D_80094900_64DB0) { saveFile = 3; } else { saveFile = 3; }
	if (saveFile--) {
		do {
			D_800D6D90[saveFile] = GetSaveFileLevel(saveFile);
			D_800D6D98[saveFile] = GetSaveFileTotalScore(saveFile);
			getSaveFileName(saveFile, D_800D6DA8[saveFile]);
			if (D_800D6DA8[saveFile][1] != 'm') {
				hasCorruptSave = 1;
			}
		} while (saveFile--);
	}

	D_800909B0_60E60[4].unk25 = 5;
	while (result == 1) {
		if (frameCounter < 0x3E8U) {
			AddInterfaceItemsOverTime(1, 6, (s16)frameCounter);
		}

		if (hasCorruptSave == 0) {
			DisableInterfaceItem(5);
			DisableInterfaceItem(6);
		} else {
			EnableInterfaceItem(5);
			EnableInterfaceItem(6);
		}

		if (frameCounter >= 0x41U) {
			func_80070CC4_41174();
			func_8007166C_41B1C();
			if (isButtonNewlyPressed(0, 0x9000) != 0) {
				result = windowSelection;
			}
			if (isButtonNewlyPressed(0, 0x4000) != 0) {
				result = 0;
			}
		}

		func_80075D58_46208(0);
		DrawInterfaceItems();
		func_8000B044_BC44();
		EndAndSubmitDisplayList();

		if (frameCounter < 0x3E8U) {
			frameCounter++;
		}
	}

	selectedFile = windowSelection - 2;
	if (selectedFile < 3) {
		currentSaveFileIndex = selectedFile;
	}

	PlaySound2D(0xC8);
	if (result == 0) {
		CloseAllInterfaceItems();
		fade = 0xA0;
		terminal = -8;
		for (; terminal != fade; fade -= 8) {
			func_80075D58_46208(0);
			DrawFrontendDimOverlay(fade);
			DrawInterfaceItems();
			func_8000B044_BC44();
			EndAndSubmitDisplayList();
		}
	} else {
		if ((windowSelection - 1) >= 4) {
			return result;
		}
		if (currentSaveFileIndex < 3) {
			guess_loadSavedGame(currentSaveFileIndex);
			getSaveFileName(currentSaveFileIndex, saveFileName);
			
			if (saveFileName[1] == 'm') {
				result = 1;
				
			}

			if (result < 5) {
				D_800D74AA = 0;
				CloseAllInterfaceItems();
			}
			ClearTextBuffer();
		}
	}
	return result;
}

#ifdef VERSION_EU
// US func_80076FD8_47488 (src: GUESS, high)
// EU func_80077018_474C8
s32 ShowLanguageSelectScreen(void) {
	u32 frames = 0;
	s32 result = 1;
	s32 holdFrames = 0;

	if (languageIndex == 2) {
		windowSelection = 0x55;
	} else if (languageIndex == 1) {
		windowSelection = 0x57;
	} else {
		windowSelection = 0x56;
	}
	D_800D74A6 = windowSelection;
	D_800909B0_60E60[windowSelection].itemState = 1;
	PlayTitleMusic();
	do {
		if (frames < 0x3E8U) {
			AddInterfaceItemsOverTime(0x55, 3, frames);
		}
		if (frames >= 0x21U) {
			func_80070CC4_41174();
			func_8007166C_41B1C();
			if (isButtonNewlyPressed(0, 0x9000) != 0 || holdFrames >= 0xBB8) {
				result = windowSelection - 0x53;
				StartScreenFadeOut(0, 0, 0, 0x40);
				PlaySound2D(0xC8);
			}
		}
		func_800791A0_49650(0);
		DrawInterfaceItems();
		func_8000B044_BC44();
		DrawScreenFade();
		EndAndSubmitDisplayList();
		if (frames < 0x3E8U) {
			frames += 1;
		}
		holdFrames += 1;
	} while (UpdateScreenFadeOut() == 0);
	CloseAllInterfaceItems();
	return (s16) result;
}
#else
// US func_80076FD8_47488 (src: GUESS, high)
s32 ShowLanguageSelectScreen(void) {
	return 3;
}
#endif

// AI - Copies tiled framebuffer data from a strided source to a contiguous destination.
void func_80076FE0_47490(s32 arg0, s32 arg1) {
	s32 *src;
	s32 *dst;
	s32 outer;

	if (TileHiresFramebuffer((void *)arg0, (void *)arg1, 8)) {
		return;
	}
	src = (s32 *)arg0;
	dst = (s32 *)arg1;
	outer = 7;
	do {
		arg1 = 9;
		do {
			s32 inner;
			inner = 0x1F;
			do {
				s32 tile;
				tile = 0xF;
				do {
					arg0 = tile;
					*dst++ = *src++;
					tile -= 1;
				} while (arg0 != 0);
				arg0 = inner;
				src += 0x90;
				inner -= 1;
			} while (arg0 != 0);
			arg0 = arg1;
			src -= 0x13F0;
			arg1 -= 1;
		} while (arg0 != 0);
		arg0 = outer;
		src += 0x1360;
		outer -= 1;
	} while (arg0 != 0);
}

// US func_8007704C_474FC
s32 ShowStartScreen(void) {
	u32 frameCounter;
	s32 state;
	s32 value;
	s32 temp;

	frameCounter = 0;
	state = 1;

	CloseAllInterfaceItems();
	D_800D74A6 = 0x3F;
	windowSelection = D_800D74A6;

	while (state == 1) {
		if (frameCounter < 0x3E8U) {
			AddInterfaceItemsOverTime(0x3F, 1, (s16) frameCounter);
		}

		if (frameCounter >= 0x11U) {
			if (isButtonNewlyPressed(CONTROLLER_ONE, BUTTON_A | BUTTON_START)) {
				state = 2;
			}

			if (isButtonNewlyPressed(CONTROLLER_ONE, BUTTON_B)) {
				state = 0;
			}
		}

		func_80075D58_46208(0);
		DrawInterfaceItems();
		func_8000B044_BC44();
		EndAndSubmitDisplayList();

		frameCounter++;
		if (frameCounter >= 0x640U) {
			state = 3;
		}
	}

	PlaySound2D(0xC8);

	if (state == 2) {
		CloseAllInterfaceItems();

		value = 0;
		while (value != 0xBE) {
			if (value < 0xAA) {
				func_80075D58_46208(0);
			} else {
				func_80075D58_46208(1);
			}

			if (value >= 0xAB) {
				temp = 0xAA;
			} else {
				temp = value;
			}
			DrawFrontendDimOverlay((s16) temp);

			DrawInterfaceItems();
			func_8000B044_BC44();
			EndAndSubmitDisplayList();

			value += 0xA;
		}

		/* The last two frames are the same picture, one in each framebuffer. The RDP may still be drawing
		 * the last one, so wait for the next frame to start and copy the other, which is finished by then. */
		BeginDisplayList();
		func_80076FE0_47490(D_8005BB48[D_80031B84_32784], D_800AED88);
		EndAndSubmitDisplayList();
	}

	ClearTextBuffer();
	CloseAllInterfaceItems();
	D_800D6D8C = 1;

	return state;
}

// US func_80077204_476B4
s32 ShowAreYouSureScreen(void)
{
	u32 frameCounter;
	s32 state;
	volatile s16 *selectedSaveSlot;
	frameCounter = 0;
	state = 1;
	CloseAllInterfaceItems();
	D_800D74A6 = 0x37;
	selectedSaveSlot = &windowSelection;
	*selectedSaveSlot = D_800D74A6;
	while (state == 1)
	{
		if (frameCounter < 0x3E8U)
		{
			AddInterfaceItemsOverTime(0x36, 3, (s16)frameCounter);
		}
		if (frameCounter >= 0x21U)
		{
			func_80070CC4_41174();
			func_8007166C_41B1C();
			if (isButtonNewlyPressed(CONTROLLER_ONE, BUTTON_A|BUTTON_START))
			{
				state = 0;
				if ((*selectedSaveSlot) == 0x38)
				{
					state = 2;
				}
				else
				{
					state = state ^ 0;
				}
			}
			if (isButtonNewlyPressed(CONTROLLER_ONE, BUTTON_B))
			{
				state = 0;
			}
		}
		func_80075D58_46208(0);
		DrawInterfaceItems();
		func_8000B044_BC44();
		EndAndSubmitDisplayList();
		if (frameCounter < 0x3E8U)
		{
			frameCounter++;
		}
	}

	ClearTextBuffer();
	PlaySound2D(0xC8);
	CloseAllInterfaceItems();
	return state;
}

// US func_80077344_477F4
s32 ShowSelectDifficultyScreen(void) {
	u32 frameCounter;
	s32 state;

	frameCounter = 0;
	state = 1;

	CloseAllInterfaceItems();
	D_800D74A6 = 0x5A;
	windowSelection = D_800D74A6;

	while (state == 1) {
		if (frameCounter < 0x3E8U) {
			AddInterfaceItemsOverTime(0x58, 4, (s16)frameCounter); // title, Hero, Easy, Superhero
		}

		if (frameCounter >= 0x21U) {
			func_80070CC4_41174();
			func_8007166C_41B1C();

			if (isButtonNewlyPressed(CONTROLLER_ONE, BUTTON_A|BUTTON_START)) {
				state = 2;
				gameInfoFlags &= ~(D_80052ACD_FLAG_EASY_SELECTED | D_80052ACD_FLAG_SUPERHERO_MODE);
				if (windowSelection == 0x5A) {
					gameInfoFlags |= D_80052ACD_FLAG_EASY_SELECTED;
				} else if (windowSelection == 0x5B) {
					// Superhero builds on Hero: Easy stays clear so every Hero behaviour applies
					gameInfoFlags |= D_80052ACD_FLAG_SUPERHERO_MODE;
				}
			}

			if (isButtonNewlyPressed(CONTROLLER_ONE, BUTTON_B)) {
				state = 0;
			}
		}

		func_80075D58_46208(0);
		DrawInterfaceItems();
		func_8000B044_BC44();
		EndAndSubmitDisplayList();

		if (frameCounter < 0x3E8U) {
			frameCounter++;
		}
	}

	ClearTextBuffer();
	PlaySound2D(0xC8);
	CloseAllInterfaceItems();

	return state;
}

// US func_80077494_47944
s32 ShowDeleteSaveSlotScreen(void)
{
	u32 frameCounter;
	s32 i;
	s32 nameIndex;
	s32 foundSelectableFile;
	s32 state;
	s32 saveSlot;

	frameCounter = 0;
	state = 1;
	foundSelectableFile = 0;

	CloseInterfaceItem(1);
	CloseInterfaceItem(5);
	CloseInterfaceItem(6);
	AddInterfaceItem(0x33);

	currentSaveFileIndex = 0;
	i = currentSaveFileIndex;
	nameIndex = 0;
	if (i < 3)
	{
		do
		{
			getSaveFileName(i, D_800D6DA8[nameIndex]);
			saveSlot = i + 2;

			if (D_800D6DA8[nameIndex][1] == 0x6D)
			{
				DisableInterfaceItem(saveSlot); // If the second letter of filename is "m" it cannot be copied or deleted
			}
			else
			{
				EnableInterfaceItem(saveSlot);
				if (foundSelectableFile == 0)
				{
					frontendSelectedEntry = saveSlot;
					foundSelectableFile = 1;
				}
			}
			i++;
			nameIndex++;
		} while (i < 3);
	}

	func_8007166C_41B1C();
	D_800909B0_60E60[4].unk25 = 0;

	while (state == 1)
	{
		if (frameCounter >= 0x29U)
		{
			func_80070CC4_41174();
			func_8007166C_41B1C();

			if (isButtonNewlyPressed(CONTROLLER_ONE, BUTTON_A | BUTTON_START) != 0)
			{
				if (D_800D6DA8[(0, frontendSelectedEntry - 2)][1] != 0x6D)
				{
					state = 2;
				}
			}

			if (isButtonNewlyPressed(CONTROLLER_ONE, BUTTON_B) != 0)
			{
				state = 0;
			}
		}

		func_80075D58_46208(0);
		DrawInterfaceItems();
		func_8000B044_BC44();
		EndAndSubmitDisplayList();

		if (frameCounter < 0x3E8U)
		{
			frameCounter++;
		}
	}

	PlaySound2D(0xC8);

	currentSaveFileIndex = frontendSelectedEntry - 2;
	if ((state != 0) && (ShowAreYouSureScreen() == 2))
	{
		D_800476A0 = 3;
	}

	ClearTextBuffer();
	CloseAllInterfaceItems();
	func_800764B4_46964();

	return currentSaveFileIndex;
}

// US func_800776BC_47B6C
s32 ShowCopySaveSlotScreen(void)
{
	s32 *indexPointer = &currentSaveFileIndex;
	s32 nameIndex;
	s32 padding[4];
	s32 saveSlotSp;
	s32 saveSlot;
	s32 i;
	s32 foundSelectableFile;
	s32 state;
	u32 frameCounter;

	frameCounter = 0;
	state = 1;
	foundSelectableFile = 0;

	CloseInterfaceItem(1);
	CloseInterfaceItem(5);
	CloseInterfaceItem(6);
	AddInterfaceItem(0x34);
	*indexPointer = 0;

	i = currentSaveFileIndex;
	nameIndex = 0;
	if (i < 3)
	{
		do
		{
			getSaveFileName(i, D_800D6DA8[nameIndex]);
			saveSlot = i + 2;
			if (D_800D6DA8[nameIndex][1] == 0x6D)
			{
				DisableInterfaceItem(i + 2);
			}
			else
			{
				saveSlotSp = saveSlot;
				EnableInterfaceItem(saveSlot);
				if (foundSelectableFile == 0)
				{
					frontendSelectedEntry = saveSlotSp;
					foundSelectableFile = 1;
				}
			}
			i++;
			nameIndex++;
		} while (i < 3);
	}

	func_8007166C_41B1C();
	D_800909B0_60E60[4].unk25 = 0;

	while (state == 1)
	{
		if (frameCounter >= 0x29U)
		{
			func_80070CC4_41174();
			func_8007166C_41B1C();

			if (isButtonNewlyPressed(CONTROLLER_ONE, BUTTON_A | BUTTON_START))
			{
				D_80047F88 = frontendSelectedEntry - 2;
				if (D_800D6DA8[D_80047F88][1] != 0x6D)
				{
					state = 2;
				}
			}
			if (isButtonNewlyPressed(CONTROLLER_ONE, BUTTON_B))
			{
				state = 0;
			}
		}

		func_80075D58_46208(0);
		DrawInterfaceItems();
		func_8000B044_BC44();
		EndAndSubmitDisplayList();

		if (frameCounter < 0x3E8U)
		{
			frameCounter++;
		}

		if (state == 0)
		{
			ClearTextBuffer();
			CloseAllInterfaceItems();
		}
	}

	EnableInterfaceItemRange(2, 4);
	PlaySound2D(0xC8);
	DisableInterfaceItem(frontendSelectedEntry);

	if (frontendSelectedEntry == 2)
	{
		frontendSelectedEntry = 3;
	}
	else
	{
		frontendSelectedEntry = 2;
	}

	func_80070CC4_41174();
	if (state != 0)
	{
		state = 1;
		CloseInterfaceItem(0x34);
		AddInterfaceItem(0x35);

		do
		{
			if (frameCounter >= 0x41U)
			{
				func_80070CC4_41174();
				func_8007166C_41B1C();

				if (isButtonNewlyPressed(CONTROLLER_ONE, BUTTON_A | BUTTON_START))
				{
					D_80047F8C = frontendSelectedEntry - 2;
					if ((0, D_80047F88) != D_80047F8C)
					{
						state = 2;
					}
				}

				if (isButtonNewlyPressed(CONTROLLER_ONE, BUTTON_B))
				{
					state = 0;
				}
			}

			func_80075D58_46208(0);
			DrawInterfaceItems();
			func_8000B044_BC44();
			EndAndSubmitDisplayList();
			frameCounter++;
		} while (state == 1);

		PlaySound2D(0xC8);
		if ((state == 2) && (ShowAreYouSureScreen() == 2))
		{
			D_800476A0 = 5;
		}

		ClearTextBuffer();
		if (state == 2)
		{
			func_800764B4_46964();
			CloseAllInterfaceItems();
		}
		else
		{
			CloseInterfaceItem(0x35);
			ShowCopySaveSlotScreen();
		}
	}

	return state;
}

// US func_800779FC_47EAC
s32 ShowSaveSlotDetailsScreen(void) {
	u32 frameCounter;
	s32 state;
	s32 saveFileIndex;
	s32 temp;
	InterfaceItem* selectedFileData;
	InterfaceItem* missionEntry;
	extern s32 currentSaveFileIndex;
	extern u8 D_800D6D90[];
	extern s32 D_800D6D98[];

	frameCounter = 0;
	state = 1;

	saveFileIndex = currentSaveFileIndex + 1;
	RemoveInterfaceItem((s16)(saveFileIndex + 1));

	if (D_800D6D8C != 0) {
		selectedFileData = &D_800909B0_60E60[saveFileIndex];
		*((s16*) ((u8*) D_800909B0_60E60 + 0x95E)) = *((s16*) ((u8*) selectedFileData + 0x30));
		*((s16*) ((u8*) D_800909B0_60E60 + 0x962)) = *((s16*) ((u8*) selectedFileData + 0x32));
	}

	D_800D74A6 = 0x3D;
	windowSelection = D_800D74A6;
	temp = GetSaveFileLevel(currentSaveFileIndex);
	D_800D6D90[currentSaveFileIndex] = temp;
	temp = GetSaveFileTotalScore(currentSaveFileIndex);
	D_800D6D98[currentSaveFileIndex] = temp;
	getSaveFileName(currentSaveFileIndex, D_800D6DA8[currentSaveFileIndex]);

	while (state == 1) {
		if (frameCounter < 0x3E8U) {
			AddInterfaceItemsOverTime(0x39, 6, (s16)frameCounter);
		}

		if (frameCounter >= 0x41U) {
			func_80070CC4_41174();
			func_8007166C_41B1C();

			if (isButtonNewlyPressed(CONTROLLER_ONE, BUTTON_A | BUTTON_START)) {
				state = windowSelection - 0x3A;
				missionEntry = GetInterfaceItemById(0x39);
				*((s16*) ((u8*) D_800909B0_60E60 + 0x95E)) = -0x20;
				missionEntry->unk4 = (s16)(*((s16*) ((u8*) D_800909B0_60E60 + 0x95E)) << 2);
				D_800D74AA = 0;
				CloseInterfaceItem(0x39);
				D_800D6D8C = 0;
				D_80052AE8.unk30 = D_800D6D98[currentSaveFileIndex];
				currentLevel = D_800D6D90[currentSaveFileIndex];
			}

			if (isButtonNewlyPressed(CONTROLLER_ONE, BUTTON_B)) {
				selectedFileData = &D_800909B0_60E60[saveFileIndex];
				state = 0;
				missionEntry = GetInterfaceItemById(0x39);
				missionEntry->unk4 = missionEntry->yCoord;
				missionEntry->yCoord = *((s16*) ((u8*) selectedFileData + 0x30)) * 4;
				missionEntry->windowState = 4;
				missionEntry->itemState = 1;
				missionEntry->fadeAlpha = -1;
				missionEntry->transitionProgress = 0;
				missionEntry->transitionStep = 0x400;
				D_800D6D8C = 1;
				D_800D74AA = currentSaveFileIndex + 2;
			}
		}

		func_80075D58_46208(0);
		DrawInterfaceItems();
		func_8000B044_BC44();
		EndAndSubmitDisplayList();

		if (frameCounter < 0x3E8U) {
			frameCounter++;
		}
	}

	PlaySound2D(0xC8);
	ClearTextBuffer();
	CloseInterfaceItem(0x3A);
	CloseInterfaceItem(0x3B);
	CloseInterfaceItem(0x3C);
	CloseInterfaceItem(0x3D);
	CloseInterfaceItem(0x3E);

	return state;
}

// US func_80077CE0_48190
s32 ShowOptionsScreen(s32 arg0) {
	u32 frameCounter;
	s32 state;
	s32 selectedSlot;

	if (arg0 != 0) {
		frameCounter = 0x11;
	} else {
		frameCounter = 0;
	}

	state = 1;
	selectedSlot = arg0 != 0 ? arg0 + 7 : 8;
	D_800D74A6 = selectedSlot;
	windowSelection = D_800D74A6;
	func_8007166C_41B1C();

	while (state == 1) {
		if (frameCounter < 0x3E8U) {
			if (arg0 == 0) {
				AddInterfaceItemsOverTime(7, 7, (s16) frameCounter);
			}
		}

		if (frameCounter >= 0x41U) {
			func_80070CC4_41174();
			func_8007166C_41B1C();

			if (isButtonNewlyPressed(CONTROLLER_ONE, BUTTON_A | BUTTON_START)) {
				state = windowSelection - 6;
			}

			if (isButtonNewlyPressed(CONTROLLER_ONE, BUTTON_B)) {
				state = 0;
			}
		}

		func_80075D58_46208(0);
		DrawInterfaceItems();
		func_8000B044_BC44();
		EndAndSubmitDisplayList();

		if (frameCounter < 0x3E8U) {
			frameCounter++;
		}
	}

	ClearTextBuffer();

	switch (state) {
	case 3: // View Scores
		PlaySound2D(0xC8);
		RemoveAllInterfaceItems();
		D_800476A0 = 1;
		break;
	case 0:
	case 2: // Replay Level
		PlaySound2D(0xC8);
		CloseAllInterfaceItems();
		D_800476A0 = 1;
		break;
	case 4: // Sfx
	case 5: // Music
	case 6: // Aim
	case 7: // Blood
		PlaySound2D(0xCB);
		break;
	}

	return state;
}

// US func_80077E88_48338
s32 ShowReplayLevelScreen(void) {
	s32 selectedSlot;
	s32 state;
	u32 frameCounter;

	D_800D74A6 = 0xF;
	frameCounter = 0;
	state = 1;
	windowSelection = D_800D74A6;
	

	while (state == 1) {
		if (frameCounter < 0x3E8U) {
			AddInterfaceItemsOverTime(0xE, 7, (s16) frameCounter);
		}

		EnableInterfaceItemRange(0xF, 0x14);

		if (levelsCompleted > 0) {
			DisableInterfaceItemRange((s16) (levelsCompleted + 0x10), 0x13);

#ifdef VERSION_EU
			if ((gameInfoFlags & 0x80) != 0) {
				DisableInterfaceItemRange(0x12, 0x13);
			}
#endif

			if ((alienArtefacts & 7) != 7
				&& ((alienArtefacts & 0x38) != 0x38 || levelsCompleted < 2)
				&& ((alienArtefacts & 0x1C0) != 0x1C0 || levelsCompleted < 3)
				&& ((alienArtefacts & 0xE00) != 0xE00 || levelsCompleted < 4)) {
				DisableInterfaceItem(0x14);
			}
		} else {
			DisableInterfaceItemRange((s16) (levelsCompleted + 0x10), 0x14);
		}

		if (frameCounter >= 0x41U) {
			func_80070CC4_41174();
			func_8007166C_41B1C();

			if (isButtonNewlyPressed(CONTROLLER_ONE, BUTTON_A | BUTTON_START)) {
				selectedSlot = windowSelection;
				if (windowSelection == 0x14) {
					state = 3;
				} else {
					selectedSlot = windowSelection;
					PlaySound2D(0xC8);
					if (ShowAreYouSureScreen() == 2) {
						currentObjective = 0;
						D_800D74A6 = selectedSlot;
						state = 2;
						windowSelection = D_800D74A6;
						currentLevel = windowSelection - 0xE;
					} else {
						D_800D74A6 = 0xF;
						frameCounter = 0;
						windowSelection = D_800D74A6;
						AddInterfaceItemsOverTime(0xE, 7, 0);
					}
				}
			}

			if (isButtonNewlyPressed(CONTROLLER_ONE, BUTTON_B)) {
				state = 0;
			}
		}

		func_80075D58_46208(0);
		DrawInterfaceItems();
		func_8000B044_BC44();
		EndAndSubmitDisplayList();

		if (frameCounter < 0x3E8U) {
			frameCounter++;
		}
	}

	if (state != 2) {
		PlaySound2D(0xC8);
	}

	ClearTextBuffer();
	CloseAllInterfaceItems();
	return state;
}

// ShowReplayBossScreen?
s32 func_80078110_485C0(void) {
	s32 state;
	u32 frameCounter;
	s16 completionFlags;
	s32 firstGroupMask;
	s16 *completedFlags = &alienArtefacts;

	frameCounter = 0;
	state = 1;
	completionFlags = *completedFlags;

	if ((completionFlags & 0xE07) == 0xE07 && (completionFlags & 0x38) != 0x38 && (completionFlags & 0x1C0) != 0x1C0) {
		D_800909B0_60E60[80].unk25 = 0x53;
		D_800909B0_60E60[83].unk24 = 0x50;
	} else {
		D_800909B0_60E60[80].unk25 = 0x52;
		D_800909B0_60E60[83].unk24 = 0x51;
	}

	if ((completionFlags & 0x1F8) == 0x1F8 && (firstGroupMask = completionFlags & 7, firstGroupMask != 7) && ((completionFlags & 0xE00) != 0xE00 || levelsCompleted < 4)) {
		D_800909B0_60E60[81].unk25 = 0x52;
		D_800909B0_60E60[82].unk24 = 0x51;
	} else {
		D_800909B0_60E60[81].unk25 = 0x53;
		D_800909B0_60E60[82].unk24 = 0x50;
		firstGroupMask = completionFlags & 7;
	}

	windowSelection = 0x50;
	if (firstGroupMask != 7) {
		windowSelection++;
		if ((completionFlags & 0x38) != 0x38) {
			windowSelection++;
			if ((completionFlags & 0x1C0) != 0x1C0) {
				windowSelection++;
			}
		}
	}

	D_800D74A6 = windowSelection;
	D_800909B0_60E60[windowSelection].itemState = 1;

	while (state == 1) {
		if (frameCounter < 0x3E8U) {
			AddInterfaceItemsOverTime(0x4F, 6, frameCounter);
		}

		EnableInterfaceItemRange(0x50, 0x54);
		DisableInterfaceItemRange(levelsCompleted + 0x50, 0x54);

		completionFlags = *completedFlags;
		if ((completionFlags & 7) != 7) {
			DisableInterfaceItemRange(0x50, 0x50);
			completionFlags = *completedFlags;
		}

		if ((completionFlags & 0x38) != 0x38) {
			DisableInterfaceItemRange(0x51, 0x51);
			completionFlags = *completedFlags;
		}

		if ((completionFlags & 0x1C0) != 0x1C0) {
			DisableInterfaceItemRange(0x52, 0x52);
			completionFlags = *completedFlags;
		}

		if ((completionFlags & 0xE00) != 0xE00) {
			DisableInterfaceItemRange(0x53, 0x53);
			completionFlags = *completedFlags;
		}

		if ((completionFlags & 0xFFF) != 0xFFF) {
			DisableInterfaceItemRange(0x54, 0x54);
		}

		if (frameCounter >= 0x41U) {
			func_80070CC4_41174();
			func_8007166C_41B1C();

			if (isButtonNewlyPressed(CONTROLLER_ONE, BUTTON_A | BUTTON_START)) {
				currentObjective = 0;
				state = 2;
				currentLevel = windowSelection - 0x4F;
			}

			if (isButtonNewlyPressed(CONTROLLER_ONE, BUTTON_B)) {
				state = 0;
			}
		}

		func_80075D58_46208(0);
		DrawInterfaceItems();
		func_8000B044_BC44();
		EndAndSubmitDisplayList();

		if (frameCounter < 0x3E8U) {
			frameCounter++;
		}
	}

	PlaySound2D(0xC8);
	ClearTextBuffer();
	CloseAllInterfaceItems();

	return state;
}

// US func_80078424_488D4
s32 ShowEnterSaveSlotNameScreen(void) {
	s32 state;
	u32 frameCounter;
	s32 changed;
	s16 nameLength;
	u8 backupName[6];
	s32 i;

	D_800D74A6 = 0x16;
	windowSelection = D_800D74A6;
	frameCounter = 0;
	state = 1;
	nameLength = 0;

	i = 5; do {
		backupName[i] = D_80047FA8[i];
		D_80047FA8[i] = 0x20;
	} while (i--);

	AddInterfaceItem(0x15);
	D_800909B0_60E60[50].unk0 = 0xA0; D_800909B0_60E60[50].xCoord = 0x88;
	D_800909B0_60E60[50].unk4 = 0xD2; D_800909B0_60E60[50].yCoord = 0xC2;
	D_800909B0_60E60[50].unkC = 0x30;
	D_800909B0_60E60[50].unkA = 0;
	D_800909B0_60E60[50].unk10 = 0x23;
	D_800909B0_60E60[50].unkE = 0;
	AddInterfaceItem(0x32);
	EnableInterfaceItemRange(0x16, 0x2F);
	DisableInterfaceItemRange(0x30, 0x31);
	D_800909B0_60E60[22].itemState = 1;

	while (state == 1) {
		InterfaceItem *entry;

		changed = 0;

		if ((frameCounter < 0x1C) && ((frameCounter & 3) == 0)) {
			AddInterfaceItem((frameCounter >> 2) + 0x16);
			AddInterfaceItem(0x23 - (frameCounter >> 2));
			AddInterfaceItem((frameCounter >> 2) + 0x24);
			AddInterfaceItem(0x31 - (frameCounter >> 2));
		}

		if (nameLength == 0) {
			DisableInterfaceItemRange(0x30, 0x31);
		}

		if (frameCounter >= 0x41) {
			func_80070CC4_41174();
			func_8007166C_41B1C();

			if (isButtonNewlyPressed(CONTROLLER_ONE, BUTTON_A | BUTTON_START)) {
				switch (windowSelection) {
				case 0x30:
					if (nameLength > 0) {
						D_80047FA8[--nameLength] = 0x20;
						changed = 1;
					}

					if (nameLength == 0) {
						DisableInterfaceItemRange(0x30, 0x31);
						windowSelection = 0x16;
					}

					if (nameLength == 5) {
						EnableInterfaceItemRange(0x16, 0x2F);
					}

					entry = GetInterfaceItemById(0x30);
					entry->transitionProgress = 0x36B0;
					entry->transitionStep = 0x100;
					PlaySound2D(0xCB);
					break;

				case 0x31:
					if (nameLength > 0) {
						state = 2;
						entry = GetInterfaceItemById(0x32);
						entry->unkA = 0;
						entry->unkE = 0;
						entry->unk4 = 0x308;
						entry->unk0 = 0x280;
					}
					break;

				default:
					if (nameLength < 6) {
						D_80047FA8[nameLength++] = windowSelection + 0x2B;
						changed = 1;
					}

					if (nameLength == 1) {
						EnableInterfaceItemRange(0x30, 0x31);
					}

					if (nameLength == 6) {
						windowSelection = 0x31;
						DisableInterfaceItemRange(0x16, 0x2F);
					}

					entry = GetInterfaceItemById(windowSelection);
					entry->transitionProgress = 0x36B0;
					entry->transitionStep = 0x100;
					PlaySound2D(0xCB);
					break;
				}
			}

			if (isButtonNewlyPressed(CONTROLLER_ONE, BUTTON_B)) {
				D_800476A0 = 3;
				state = 0;
				entry = GetInterfaceItemById(0x32);
				entry->unkA = 0;
				entry->unkE = 0;
				entry->unk4 = 0x308;
				entry->unk0 = 0x280;
			}
		}

		if (changed != 0) {
			s16 textWidth;
			u8 typedName[7];

			i = 0;
			while ((i < 6) && (D_80047FA8[i] != 0x20)) {
				typedName[i] = D_80047FA8[i];
				i++;
			}
			typedName[i] = 0;
			textWidth = func_8000A2B8_AEB8(typedName, 0) + 0x30;
			D_800909B0_60E60[50].unk0 = D_800909B0_60E60[50].xCoord;
			D_800909B0_60E60[50].unk4 = D_800909B0_60E60[50].yCoord;
			D_800909B0_60E60[50].unkA = D_800909B0_60E60[50].unkC;
			D_800909B0_60E60[50].unkE = D_800909B0_60E60[50].unk10;
			D_800909B0_60E60[50].xCoord = 0xA0 - (textWidth >> 1);
			D_800909B0_60E60[50].unkC = textWidth;

			GetInterfaceItemById(0x32)->windowState = 0;
			AddInterfaceItem(0x32);
			GetInterfaceItemById(0x32)->fadeAlpha = 0x64;
		}

		func_80075D58_46208(0);
		DrawInterfaceItems();
		func_8000B044_BC44();
		EndAndSubmitDisplayList();

		if (frameCounter < 0x3E8) {
			frameCounter++;
		}
	}

	PlaySound2D(0xC8);
	if (state != 0) {
		if (ShowSelectDifficultyScreen() == 2) {
			D_800476A0 = 1;
		} else {
			D_800476A0 = 3;
			state = ShowEnterSaveSlotNameScreen();
		}
	}

	ClearTextBuffer();
	CloseAllInterfaceItems();
	func_800764B4_46964();

	(void)backupName;
	return state;
}

// startFile (unused?)
// AI - Starts a new file at level 1 and enters the gameplay/frontend transition loop (LoadAndPlayLevels).
// US func_800788E4_48D94 (src: GUESS, medium)
// EU func_80078AD8_48F88
void RunGameplayFromFirstLevel(void) {
	currentLevel = LEVEL_GREECE;
	BeginDisplayList();
	CopyFramebuffer(D_8005BB48[D_80031B84_32784], D_8005BB48[D_80031B84_32784 ^ 1]);
	EndAndSubmitDisplayList();
	showDemoText = 0;
	D_800313C8 = 1;
	LoadAndPlayLevels();
	D_800313C8 = 0;
	LoadFrontendModels();
}

// Start saved game
// AI - Continues the saved game and enters the gameplay/frontend transition loop (LoadAndPlayLevels).
// US func_80078968_48E18 (src: GUESS, medium)
// EU func_80078B5C_4900C
void RunGameplay(void) {
	BeginDisplayList();
	CopyFramebuffer(D_8005BB48[D_80031B84_32784], D_8005BB48[D_80031B84_32784 ^ 1]);
	EndAndSubmitDisplayList();
	D_800313C8 = 1;
	LoadAndPlayLevels();
	D_800313C8 = 0;
	LoadFrontendModels();
	RemoveAllInterfaceItems();
}

// US func_800789E4_48E94
void DoBootToStartMenuSequence(void) {
	s32 result;
	s16 fileSelectCycle;
	s16 optionArg;

	optionArg = 0;
	D_80052ACA = GAME_PHASE_FRONTEND;
	gameplayMode = GAMEPLAY_MODE_FRONTEND;
	setProjectionDimensions(displayWidth, screenHeight);
	func_80071738_41BE8();
	D_800D6D88 = 0x30;
	D_800D6D89 = 0xB9;
	D_800D6D8A = 0x20;
	ClearTextBuffer();
	windowSelection = -1;
	D_800D74A6 = -1;
	currentSaveFileIndex = 0;
	LoadFrontendModels();
	func_800118F8_124F8();

	gDPSetAlphaDither(displayListCursor++, G_AD_NOISE);
	gDPSetColorDither(displayListCursor++, G_CD_BAYER);

	setFullResolution();

#if defined(BOOT_TO_DEMO)
	currentFrontendState = FE_STATE_START_DEMO;
#elif defined(BOOT_TO_BOSS)
	currentFrontendState = FE_STATE_REPLAY_BOSS_SELECT;
#else
	if (currentFrontendState != FE_STATE_PRESS_START) {
#ifdef VERSION_EU
		if (osTvType != 0)
#else
		if (osTvType == 0)
#endif
		{
			ShowWrongConsoleRegionScreen();
		}
		if (D_80047584 == 0) {
			ShowNoControllerScreen();
		}
		ShowClearSaveScreen();
		// The clear-save screen has polled the controller. Let any pending erase take priority.
		if (D_800476A0 != 4 && currentControllerStates[CONTROLLER_ONE].errno == 0 &&
			(currentControllerStates[CONTROLLER_ONE].button & BUTTON_Z) &&
			validateSaveVersionAndChecksum(offsetof(SaveData, slots), sizeof(SaveSlotData))) {
			u8 saveFileName[7];

			getSaveFileName(0, saveFileName);
			if (saveFileName[1] != 'm') {
				guess_loadSavedGame(0);
				D_80052AE8.unk30 = GetSaveFileTotalScore(0);
				currentFrontendState = FE_STATE_START_GAMEPLAY;
			}
		}
		if (currentFrontendState != FE_STATE_START_GAMEPLAY) {
			ShowCopyrightScreen();
			ShowPublisherLogoScreen();
			ShowDmaLogoScreen();
		}
	}
#endif

	fileSelectCycle = 0;

	while (1) {
		gDPSetColorDither(displayListCursor++, G_CD_DISABLE);
		D_800476A2 = 1;

		switch (*(u16*)&currentFrontendState) {
			case FE_STATE_INTRO_MOVIE:
				result = StartIntroCutscene();
				switch (result) {
					case 2:
						currentFrontendState = FE_STATE_PRESS_START;
						break;

					case 1:
						currentFrontendState = FE_STATE_INTRO_MOVIE;
						break;

				}
				break;

			case FE_STATE_PRESS_START:
				result = ShowStartScreen();
				switch (result) {
					case 2:
						currentLevel = LEVEL_GREECE;
						currentFrontendState = FE_STATE_FILE_SELECT;
						alienArtefacts = 0;
						D_80048028 = 0;
						break;

					case 0:
						currentFrontendState = FE_STATE_INTRO_MOVIE;
						break;

					case 3:
						fileSelectCycle = (fileSelectCycle + 1) % 3;
						if (fileSelectCycle == 0) {
							currentFrontendState = FE_STATE_INTRO_MOVIE;
						}
						if (fileSelectCycle == 1) {
							currentFrontendState = FE_STATE_START_DEMO;
						}
						if (fileSelectCycle == 2) {
							currentFrontendState = FE_STATE_HIGH_SCORES;
						}
						break;

				}
				break;

			case FE_STATE_FILE_SELECT:
				result = ShowSelectSlotScreen();

				switch (result) {

					case 1:
						currentFrontendState = FE_STATE_CHOOSE_FILE_NAME;
						break;
					case 0:
						currentFrontendState = FE_STATE_PRESS_START;
						break;

					case 2:
					case 3:
					case 4:
						currentFrontendState = FE_STATE_FILE_DETAILS;
						break;
					case 5:
						currentFrontendState = FE_STATE_DELETE_FILE;
						break;
					case 6:
						currentFrontendState = FE_STATE_COPY_FILE;
						break;
				}
				break;

			case FE_STATE_CHOOSE_FILE_NAME:
				result = ShowEnterSaveSlotNameScreen();
				switch (result) {
					case 2:
						currentFrontendState = FE_STATE_FILE_DETAILS;
						break;

					case 0:
						currentFrontendState = FE_STATE_FILE_SELECT;
						break;

				}
				break;

			case FE_STATE_FILE_DETAILS:
				optionArg = 0;
				result = ShowSaveSlotDetailsScreen();
				switch (result) {
					case 2:
						currentFrontendState = FE_STATE_FILE_OPTIONS;
						break;

					case 3:
						currentFrontendState = FE_STATE_START_GAMEPLAY;
						break;

					case 4:
						currentFrontendState = FE_STATE_START_DEMO;
						break;

					case 0:
						currentFrontendState = FE_STATE_FILE_SELECT;
						break;

				}
				break;

			case FE_STATE_START_GAMEPLAY:
				showDemoText = 0;
				RunGameplay();
#ifdef BOOT_TO_BOSS
				currentFrontendState = FE_STATE_REPLAY_BOSS_SELECT;
#else
				currentFrontendState = FE_STATE_PRESS_START;
#endif
				break;

			case FE_STATE_FILE_OPTIONS:
				result = ShowOptionsScreen(optionArg);

				switch (result) {

					case 2:
						currentFrontendState = FE_STATE_REPLAY_LEVEL_SELECT;
						break;
					case 3:
						currentFrontendState = FE_STATE_HIGH_SCORES;
						break;
					case 4:
						currentFrontendState = FE_STATE_CHANGE_SFX_OPTION;
						break;
					case 5:
						currentFrontendState = FE_STATE_CHANGE_MUSIC_OPTION;
						break;
					case 6:
						currentFrontendState = FE_STATE_CHANGE_AIM_OPTION;
						break;
					case 7:
						currentFrontendState = FE_STATE_CHANGE_BLOOD_OPTION;
						break;

					case 0:
						currentFrontendState = FE_STATE_FILE_DETAILS;
						break;
				}
				break;

			case FE_STATE_START_DEMO:
#ifdef BOOT_TO_DEMO
				displaySettings = DISPLAY_SETTING_WIDESCREEN | DISPLAY_SETTING_TERRAIN_2X;
#ifdef BOOT_TO_DEMO_3X
				displaySettings |= DISPLAY_SETTING_TERRAIN_3X;
#endif
#ifdef BOOT_TO_DEMO_AA_OFF
				/* Benchmark the pause menu's antialiasing-off setting. */
				displaySettings |= DISPLAY_SETTING_ANTIALIAS_OFF;
#endif
				ApplyDisplaySettings();
#endif
				showDemoText = 1;
				currentLevel = LEVEL_GREECE;
				func_80007570_8170();
				currentShieldWallIndex = 0;
				weaponSlots[0] = 2;
				warpPointNumber = 0;
				D_8004DC48.unk0 = 0;
				D_80048025 = 0;
				D_80048024 = 0;
				gameInfoFlags = 0;
				missionCompleteSet = 0;
				D_8004D150 = 0;
				missionFailSet = 0;
				setRandomSeed(0x00FACADE);
				RunGameplay();
#ifdef BOOT_TO_DEMO
				currentFrontendState = FE_STATE_START_DEMO;
#else
				currentFrontendState = FE_STATE_PRESS_START;
#endif
				break;

			case FE_STATE_UNUSED_START_GAMEPLAY_1:
				RunGameplayFromFirstLevel();
				break;

			case FE_STATE_UNUSED_START_GAMEPLAY_2:
				RunGameplayFromFirstLevel();
				break;

			case FE_STATE_UNUSED_START_GAMEPLAY_3:
				RunGameplayFromFirstLevel();
				break;

			case FE_STATE_REPLAY_LEVEL_SELECT:
				optionArg = 0;
				result = ShowReplayLevelScreen();
				switch (result) {
					case 2:
						func_80007570_8170();
						currentFrontendState = FE_STATE_START_GAMEPLAY;
						break;

					case 3:
						currentFrontendState = FE_STATE_REPLAY_BOSS_SELECT;
						break;

					case 0:
						currentFrontendState = FE_STATE_FILE_OPTIONS;
						break;

				}
				break;

			case FE_STATE_REPLAY_BOSS_SELECT:
				optionArg = 0;
#ifdef BOOT_TO_BOSS
				/* Boss benchmark: replay the boss of level BOOT_TO_BOSS at 320x240 with widescreen and
				 * 2x terrain distance. The outdoor loop scripts the input (see BossBenchmarkInput). */
				displaySettings = DISPLAY_SETTING_WIDESCREEN | DISPLAY_SETTING_TERRAIN_2X;
				ApplyDisplaySettings();
				currentLevel = BOOT_TO_BOSS;
				currentObjective = 0;
				weaponSlots[0] = 2;
				D_80048025 = 0;
				D_80048024 = 0;
				gameInfoFlags = 0;
				missionCompleteSet = 0;
				D_8004D150 = 0;
				missionFailSet = 0;
				setRandomSeed(0x00FACADE);
				result = 2;
#else
				result = func_80078110_485C0();
#endif
				switch (result) {
					case 2:
						func_80007570_8170();
						warpPointNumber = 5;
						beaconsDeployed = D_8003E0F0_3ECF0[currentLevel - 1];
						currentShieldWallIndex = D_8003E0F0_3ECF0[currentLevel - 1];
						if (currentLevel == LEVEL_COMET) {
							func_800072CC_7ECC(0x1FULL);
						}
						gameInfoFlags |= 0x11;
						currentFrontendState = FE_STATE_START_GAMEPLAY;
						break;

					case 0:
						currentFrontendState = FE_STATE_REPLAY_LEVEL_SELECT;
						break;

				}
				break;

			case FE_STATE_CHANGE_AIM_OPTION:
				optionArg = 5;
				if (D_80031420_Options[0] & 4) {
					D_80031420_Options[0] &= ~4;
				} else {
					D_80031420_Options[0] |= 4;
				}
				currentFrontendState = FE_STATE_FILE_OPTIONS;
				break;

			case FE_STATE_CHANGE_SFX_OPTION:
				optionArg = 3;
				result = ((D_80031420_Options[0] & 0x60) >> 5) - 1;
				if (result < 0) {
					result = 3;
				}
				D_80031420_Options[0] &= ~0x60;
				D_80031420_Options[0] |= (result << 5);
				SetSfxVolumeLevel(result);
				currentFrontendState = FE_STATE_FILE_OPTIONS;
				break;

			case FE_STATE_CHANGE_MUSIC_OPTION:
				optionArg = 4;
				result = ((D_80031420_Options[0] & 0x18) >> 3) - 1;
				if (result < 0) {
					result = 3;
				}
				D_80031420_Options[0] &= ~0x18;
				D_80031420_Options[0] |= (result << 3);
				SetMusicVolumeLevel(result);
				currentFrontendState = FE_STATE_FILE_OPTIONS;
				break;

			case FE_STATE_HIGH_SCORES:
				optionArg = 0;
				ShowHighScores(0, 0);
				currentFrontendState = FE_STATE_PRESS_START;
				break;

			case FE_STATE_CHANGE_BLOOD_OPTION:
				optionArg = 6;
				result = (D_80031420_Options[0] & 3) - 1;
				if (result < 0) {
					if (languageIndex == 2) {
						result = 1;
					} else {
						result = 3;
					}
				}
				if (result == 2) {
					result = 1;
				}
				D_80031420_Options[0] &= ~3;
				D_80031420_Options[0] |= result;
				currentFrontendState = FE_STATE_FILE_OPTIONS;
				break;

			case FE_STATE_DELETE_FILE:
				ShowDeleteSaveSlotScreen();
				currentFrontendState = FE_STATE_FILE_SELECT;
				break;

			case FE_STATE_COPY_FILE:
				ShowCopySaveSlotScreen();
				currentFrontendState = FE_STATE_FILE_SELECT;
				break;

			case FE_STATE_LANGUAGE_SELECT:
				optionArg = 0;
				switch (ShowLanguageSelectScreen()) {
					case 2:
						languageIndex = 2;
						currentFrontendState = FE_STATE_INTRO_MOVIE;
						break;
					case 0:
					case 3:
						languageIndex = 0;
						currentFrontendState = FE_STATE_INTRO_MOVIE;
						break;
					case 4:
						languageIndex = 1;
						currentFrontendState = FE_STATE_INTRO_MOVIE;
						break;
				}
				D_800476A0 = 6;
				break;

			case FE_STATE_INVALID_2:
			case FE_STATE_INVALID_5:
			case FE_STATE_INVALID_6:
			case FE_STATE_INVALID_16:
				break;
		}
	}
}

void func_800791A0_49650(s32 arg0) {
	f32 one;

	osRecvMesg(&frameStartMesgQueue, &D_80068038, OS_MESG_BLOCK);
	func_80011E14_12A14(0);
	func_80004CC8_58C8();
	func_80004D38_5938();

	gSPDisplayList(displayListCursor++, K0_TO_PHYS(D_800311A8));
	func_80004F64_5B64();
	gDPSetColorImage(displayListCursor++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 320, K0_TO_PHYS(D_8005BB48[D_80031B84_32784]));
	gDPPipeSync(displayListCursor++);

	if (arg0 == 3) {
		gDPSetTextureLUT(displayListCursor++, G_TT_NONE);
		func_80075710_45BC0();
	} else if ((arg0 == 0) || (arg0 == 2)) {
		one = 1.0f;
		func_80005C5C_685C(D_408A8F0, 2, 1, 8, 0, 0, 0x140, 0xF0, one, one, D_409E8F0);
		if (arg0 == 2) {
			gDPSetRenderMode(displayListCursor++, AA_EN | CVG_DST_CLAMP | ZMODE_OPA | CVG_X_ALPHA | ALPHA_CVG_SEL | FORCE_BL | G_RM_PASS,
							 AA_EN | CVG_DST_CLAMP | ZMODE_OPA | CVG_X_ALPHA | ALPHA_CVG_SEL | FORCE_BL | G_RM_NOOP2);
			gDPSetAlphaCompare(displayListCursor++, G_AC_THRESHOLD);
			func_80005C5C_685C(D_40856F0, 2, 1, 8, 0, 0xB0, 0x140, 0x40, one, one, D_408A6F0);
			// Mod: SUPER BODY HARVEST: "SUPER" above the logo, which moves down from y 0xC to 25 to make room
			func_80005C5C_685C((u8 *)sModSuperLogo, 2, 1, 8, 0x18, 4, 0x60, 0x20, one, one, D_40AAC40);
			func_80005C5C_685C(D_40A9440, 2, 1, 8, 0x18, 25, 0x60, 0x40, one, one, D_40AAC40);
			// Mod: "V1" directly below the logo, over the transparent rows at the bottom of its image
			gDPSetTextureLUT(displayListCursor++, G_TT_NONE);
			func_80005C5C_685C((u8 *)sModVersionText, G_IM_FMT_IA, G_IM_SIZ_8b, 8, 55, 83, 0x20, 0x20, one, one, NULL);
			gDPSetAlphaCompare(displayListCursor++, G_AC_NONE);
		}
	} else {
		func_80004DDC_59DC(0, 0, 0, 0, 0xEF);
	}

	gSPDisplayList(displayListCursor++, K0_TO_PHYS(D_800311D0));
}

// US func_8007946C_4991C
s32 GetLengthOfString(u8* arg0) {
	s32 len;
	u8* ptr;

	len = 0;
	ptr = arg0;
	if (*ptr != 0) {
		do {
			len++;
		} while (*++ptr != 0);
	}

	return len;
}

// Save high score?
void func_8007949C_4994C(s32 arg0, u16 arg1) {
	s32 i;
	s32 j;
	s32 k;

	for (i = 0; i < 5; i++) {
		if (D_80047FB8[i].score < arg0) {
			for (j = 4; j > i; j--) {
				for (k = 0; k != 6; k++) {
					D_80047FB8[j].name[k] = D_80047FB8[j - 1].name[k];
				}
				D_80047FB8[j].score = D_80047FB8[j - 1].score;
				D_80047FB8[j].humansKilled = D_80047FB8[j - 1].humansKilled;
				D_80047FB8[j].secondsTaken = D_80047FB8[j - 1].secondsTaken;
			}

			j = 0;
			do {
				D_80047FB8[i].name[j] = D_80047FA8[j];
				j++;
			} while (&D_80047FA8[j] < &D_80047FAE);

			D_80047FB8[i].score = arg0;
			D_80047FB8[i].humansKilled = 0;
			D_80047FB8[i].secondsTaken = 0;
			j = 0;
			do {
				D_80047FB8[i].secondsTaken += D_80052A98[j].secondsElapsed;
				D_80047FB8[i].humansKilled += D_80052A98[j].humansKilled;
				j++;
			} while (j < 6);
			i = 5;
		}
	}
}

// US func_800796D0_49B80
void ShowHighScores(s32 arg0, u16 arg1) {
	s16 shouldExit;
	s16 i;
	s16 timer;
	s32 t;
	s32 fade;
	u32 minutes;
	u32 seconds;
	u32 centiseconds;
	SaveSummary* entry;

	shouldExit = 0;
	timer = 0;

	func_8007949C_4994C(arg0, arg1);
	PlayHighScoresMusic();

	do {
		if (timer < 0x7D0) {
			timer++;
		}

		func_800791A0_49650(0);
		ClearTextBuffer();

		drawText("%C", 0xFF, 0, 0);
		drawText("%a", 0xFF);

		switch (languageIndex) {
		case 0:
		default:
			drawText("%@TOP SCORES", 0x80, 0);
			break;
		case 2:
			drawText("%@HIGH SCORES", 0x80, 0);
			break;
		case 1:
			drawText("%@TOP SCORES", 0x80, 0);
			break;
		}

		drawText("%W", 0x14, 0x32, 0x12C, 0xFA);

		for (i = 0; i < 5; i++) {
			if (timer < (i * 250 + 0x14)) {
				continue;
			}
			if ((i != 4) && (timer >= (i * 250 + 0x10E))) {
				continue;
			}

			fade = (timer - i * 250) - 0x14;
			if (fade < 0x1F) {
				continue;
			}

			fade -= 0x32;

			if (i != 4) {
				t = MIN(0x12C, MAX(0, (fade * 6) - 0x384));

				drawText("%Y", t);
				drawText("%a", (s32)(255.0f - (((f32)t / 300.0f) * 255.0f)));
			}

			drawText("%@%s", 0x80, 2, levelNumberStrings[4 - i]);

			if (fade >= 0x10) {
				if (i == 4) {
					SetRainbowTextColor();
				} else {
					drawText("%C", 0, 0xFF, 0);
				}

				drawText("%H", 0x800);

				entry = &D_80047FB8[4 - i];
				t = 6 - GetLengthOfString(entry->name);
				t /= 2;
				drawText("%@%s", t + 4, 3, entry->name);
				drawText("%H", 0x400);
			}

			t = MIN(0x280, MAX(0, (fade << 4) - 0x1E0));

			entry = &D_80047FB8[4 - i];
			drawText("%X", t);

			switch (languageIndex) {
			case 0:
			default:
				drawText("%@Score:", -0x10, 4);
				break;
			case 2:
				drawText("%@Punkte:", -0x10, 4);
				break;
			case 1:
				drawText("%@Score:", -0x10, 4);
				break;
			}

			drawText("%X", -t);
			drawText("%@%d", 0x30, 4, entry->score);

			t = MIN(0x280, MAX(0, (fade << 4) - 0x2D0));

			drawText("%X", t);

			switch (languageIndex) {
			case 0:
			default:
				drawText("%@Humans killed:", -0x10, 5);
				break;
			case 2:
				drawText("%@Opfer:", -0x10, 5);
				break;
			case 1:
				drawText("%@Humains tu\351s:", -0x10, 5);
				break;
			}

			drawText("%X", -t);
			drawText("%@%d", 0x30, 5, entry->humansKilled);

			t = MIN(0x280, MAX(0, (fade << 4) - 0x3C0));

			centiseconds = entry->secondsTaken;
			minutes = (centiseconds / 60) / 60;
			seconds = (centiseconds / 60) % 60;
			centiseconds %= 60;

			if (minutes >= 100) {
				minutes = 99;
				seconds = 59;
				centiseconds = 59;
			}

			drawText("%X", t);

			switch (languageIndex) {
			case 0:
			default:
				drawText("%@Time:", -0x10, 6);
				break;
			case 2:
				drawText("%@Zeit:", -0x10, 6);
				break;
			case 1:
				drawText("%@Dur\351e:", -0x10, 6);
				break;
			}

			drawText("%X", -t);

			if ((minutes < 10) && (seconds < 10) && (centiseconds < 10)) {
				drawText("%@0%d:0%d:0%d", 0x30, 6, minutes, seconds, centiseconds);
			} else if ((minutes < 10) && (seconds < 10)) {
				drawText("%@0%d:0%d:%d", 0x30, 6, minutes, seconds, centiseconds);
			} else if ((minutes < 10) && (centiseconds < 10)) {
				drawText("%@0%d:%d:0%d", 0x30, 6, minutes, seconds, centiseconds);
			} else if ((seconds < 10) && (centiseconds < 10)) {
				drawText("%@%d:0%d:0%d", 0x30, 6, minutes, seconds, centiseconds);
			} else if (minutes < 10) {
				drawText("%@0%d:%d:%d", 0x30, 6, minutes, seconds, centiseconds);
			} else if (seconds < 10) {
				drawText("%@%d:0%d:%d", 0x30, 6, minutes, seconds, centiseconds);
			} else if (centiseconds < 10) {
				drawText("%@%d:%d:0%d", 0x30, 6, minutes, seconds, centiseconds);
			} else {
				drawText("%@%d:%d:%d", 0x30, 6, minutes, seconds, centiseconds);
			}
		}

		if ((isButtonNewlyPressed(0, 0xD000) != 0) || ((i == 5) && (timer == 0x640))) {
			shouldExit = 1;
		}

		func_8000B044_BC44();
		gDPFullSync(displayListCursor++);
		gSPEndDisplayList(displayListCursor++);
		osSendMesg(&displayListDoneMesgQueue, &D_800314CC_320CC, 1);
	} while (shouldExit == 0);

	PlaySound2D(0xC8);
	drawText("%C", 0xFF, 0xFF, 0xFE);
}

// US func_8007A038_4A4E8
void ShowGameOverScreen(void) {
	s32 timer;
	s32 fade;
	s32 i;
	s32 blend;
	LookAt lookAt;
	DListPtrsCopy dlistPtrs;
	Unk80052B40 rot;
	Unk80052B40 trans;
	Unk80052B40 scale;
	s16 intensity;

	dlistPtrs = D_800948C0_64D70;

	if (showDemoText != 0) {
		return;
	}

	BeginDisplayList();
	CopyFramebuffer(D_8005BB48[D_80031B84_32784], D_8005BB48[D_80031B84_32784 ^ 1]);
	setProjectionDimensions(0x140, 0xF0);
	func_8000DC30_E830((s32)D_80267080, (s32)&D_802B2080);
	EndAndSubmitDisplayList();
	PlayGameOverMusic();

	fade = 0;
	D_80052ACC = 1;

	for (timer = 0x1F4; timer-- + D_80094900_64DB0 * 0; ) {
		fade += 2;
		osRecvMesg(&frameStartMesgQueue, &D_80068038, OS_MESG_BLOCK);
		func_80011E14_12A14(0);
		func_80004CC8_58C8();
		func_80004D38_5938();
		func_80004F64_5B64();
		func_80004DDC_59DC(0, 0, 0, 0, 0xEF);

		gDPSetColorImage(displayListCursor++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 320, K0_TO_PHYS(D_8005BB48[D_80031B84_32784]));
		func_80005C5C_685C((u8 *)&D_802B2080, 0, 2, 0x10, 0, 0, 0x140, 0xE0, 1.0f, 1.0f, 0);

		if (fade < 0x7F) {
			gDPSetColorImage(displayListCursor++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 320, K0_TO_PHYS(D_8005BB48[D_80031B84_32784]));
			DrawFullScreenColorQuad(0, 0, 0, fade * 2);
		} else {
			gDPSetColorImage(displayListCursor++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 320, K0_TO_PHYS(D_8005BB48[D_80031B84_32784]));
			DrawFullScreenColorQuad(0, 0, 0, 0xFF);
		}

		gDPPipeSync(displayListCursor++);
		gDPSetRenderMode(displayListCursor++, G_RM_AA_ZB_OPA_SURF, G_RM_AA_ZB_OPA_SURF2);
		gDPSetCombineMode(displayListCursor++, G_CC_SHADE, G_CC_SHADE);
		gDPSetTexturePersp(displayListCursor++, G_TP_PERSP);
		gSPSetGeometryMode(displayListCursor++, G_CULL_BACK | G_LIGHTING);

		guOrtho(matrixCursor, -320.0f, 320.0f, -240.0f, 240.0f, -1.0f, 1000.0f, 1.0f);
		gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_PROJECTION);
		gSPPerspNormalize(displayListCursor++, 0xFFFF);

		guLookAtReflect(matrixCursor, &lookAt, 0.0f, 0.0f, 100.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f);
		gSPLookAt(displayListCursor++, &lookAt);
		gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_NOPUSH | G_MTX_MUL | G_MTX_PROJECTION);
		gSPMatrix(displayListCursor++, K0_TO_PHYS(&D_80031120_31D20), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);

		for (i = 0; i < 8; i++) {
			s32 alphaStep = fade - i * 0x10;

			if (i >= 4) {
				alphaStep -= 0x20;
			}

			intensity = alphaStep * 2;
			if (intensity < 0) {
				intensity = 0;
			}
			if (intensity > 0x100) {
				intensity = 0x100;
			}

			scale.unk0 = intensity;
			scale.unk2 = intensity;
			scale.unk4 = intensity;
			func_800039D0_45D0(0, 0, &scale, matrixCursor);
			gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_PUSH | G_MTX_MUL | G_MTX_MODELVIEW);

			rot.unk0 = ((i & 3) * 0x6C) - 0xA2;
			rot.unk2 = 0x36 - ((i >> 2) * 0x6C);
			rot.unk4 = 0x32;
			func_800039D0_45D0(&rot, 0, 0, matrixCursor);
			gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_NOPUSH | G_MTX_MUL | G_MTX_MODELVIEW);

			blend = (alphaStep << 10) & 0xFFFF;
			if (intensity == 0x100) {
				blend = 0;
			}

			trans.unk0 = blend;
			trans.unk2 = 0;
			trans.unk4 = 0;
			func_800039D0_45D0(0, &trans, 0, matrixCursor);
			gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_NOPUSH | G_MTX_MUL | G_MTX_MODELVIEW);

			gSPDisplayList(displayListCursor++, dlistPtrs.words[i]);
			gSPPopMatrix(displayListCursor++, G_MTX_MODELVIEW);
		}

		EndAndSubmitDisplayList();
		if (isButtonNewlyPressed(0, 0xD000) != 0) {
			break;
		}
	}

	D_80052ACC = 0;
	func_800056A8_62A8();
	func_800056A8_62A8();
}

// US func_8007A774_4AC24
void DrawDmaLogoAndHcu(s32 arg0) {
	static u32 D_800948E0_64D90 = 0;
	u16 perspNorm;
	s16 cameraPulse;
	s16 blend;
	s16 posZ;
	s16 rotZ;
	s16 rotX;
	s16 posX;
	s16 posY;
	s16 rotY;
	s16 phase;
	s32 isAnimated;

	phase = D_800D7962;

	isAnimated = 0;
	rotX = 0x154;
	posZ = 0;
	rotZ = 0;
	cameraPulse = 0;
	blend = 0;
	posX = 0x50;
	posY = 0x2A8;
	rotY = 0x1E0;
	D_80052A8C++;

	switch (phase - 5) {
	case 0:
		rotY = D_800D7960 * 480 / 120;
		if (D_800D7960++ >= 121) {
			D_800D7962 = phase + 1;
			D_800D7960 = 0;
		}
		break;

	case 1:
		if (D_800D7960++ >= 71) {
			D_800D7960 = 0;
			D_800D7962 = phase + 1;
		}
		break;

	case 2:
		blend = (-100 * D_800D7960);
		if (D_800D7960++ >= 101) {
			D_800D7960 = 0;
			D_800D7962 = phase + 1;
		}
		break;

	case 3:
		blend = D_800D7960 * 500 - 10000;
		rotX = (340.0 - (D_800D7960 * 19.25));
		posX = ((D_800D7960 * 8.5) + 80.0);
		posY = (680.0 - (D_800D7960 * 28.5));
		if (D_800D7960++ >= 21) {
			D_800D7960 = 0;
			D_800D7962 = phase + 1;
		}
		break;

	case 4:
		posZ = -D_800D7960 * 300;
		rotX = -0x2D;
		posX = (250 - D_800D7960);
		posY = D_800D7960 * 1.8 + 110.0;
		if (D_800D7960++ >= 51) {
			D_800D7960 = 0;
			D_800D7962 = phase + 1;
		}
		break;

	case 5:
		isAnimated = 1;
		rotX = -0x2D;
		posZ = -15000;
		rotZ = -D_800D7960 * 3;
		posX = 200;
		posY = 200;
		if (D_800D7960++ >= 301) {
			D_800D7962 = phase + 1;
			D_800D7960 = 0;
		}
		break;

	default:
		posX = 200;
		posY = 200;
		rotX = -0x2D;
		rotZ = -500;
		posZ = -15000;
	}

	guPerspective(matrixCursor, &perspNorm, 73.0f, 1.25f, 150.0f, 1500.0f, 1.0f);

	gSPPerspNormalize(displayListCursor++, perspNorm);
	gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_PROJECTION);

	guLookAt(matrixCursor, 0.0f, 120.0f, 300.0f, 0.0f, 85.0f, 0.0f, 0.0f, 1.0f, 0.0f);

	gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_NOPUSH | G_MTX_MUL | G_MTX_PROJECTION);

	gDPPipeSync(displayListCursor++);
	gDPSetCycleType(displayListCursor++, G_CYC_1CYCLE);
	gDPSetRenderMode(displayListCursor++, G_RM_AA_ZB_OPA_SURF, G_RM_AA_ZB_OPA_SURF2);
	gSPClearGeometryMode(displayListCursor++, G_ZBUFFER | G_TEXTURE_ENABLE | G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD | G_SHADING_SMOOTH | G_CLIPPING | 0xFF60CDF8);
	gSPSetGeometryMode(displayListCursor++, G_ZBUFFER | G_SHADE | G_LIGHTING | G_SHADING_SMOOTH);
	gSPClipRatio(displayListCursor++, FRUSTRATIO_4);
	gDPPipeSync(displayListCursor++);
	gDPSetColorDither(displayListCursor++, G_CD_MAGICSQ);
	gDPSetTexturePersp(displayListCursor++, G_TP_PERSP);
	gDPSetTextureLUT(displayListCursor++, G_TT_NONE);
	gDPSetAlphaCompare(displayListCursor++, G_AC_NONE);
	gSPTexture(displayListCursor++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_OFF);
	gDPSetCombineMode(displayListCursor++, G_CC_SHADE, G_CC_SHADE);
	gDPPipeSync(displayListCursor++);
	gDPPipeSync(displayListCursor++);
	gSPSetLights1(displayListCursor++, D_800942B8_64768);
	gSPClearGeometryMode(displayListCursor++, G_ZBUFFER | G_TEXTURE_ENABLE | G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD | G_SHADING_SMOOTH | G_CLIPPING | 0xFF60CDF8);
	gSPSetGeometryMode(displayListCursor++, G_ZBUFFER | G_SHADE | G_LIGHTING | G_SHADING_SMOOTH);

	D_80052B40.unk0 = rotZ;
	if (isAnimated == 1) {
		D_80052B40.unk2 = ((((f32)coss((D_80052A8C * 2000)) / 32768.0) * 8.0) + 40.0);
	} else {
		D_80052B40.unk2 = 0x28;
	}

	D_80052B40.unk4 = 0;
	D_80052B48.unk0 = (-0x898 - (posZ / 3));
	D_80052B48.unk2 = posZ;
	D_80052B48.unk4 = 0x3DB8;
	D_80052B50.unk0 = rotY;
	D_80052B50.unk2 = rotY;
	D_80052B50.unk4 = rotY;

	func_800039D0_45D0(&D_80052B40, &D_80052B48, &D_80052B50, matrixCursor);
	gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);

	if (isAnimated == 1) {
		D_80052B48.unk0 = (((f32)coss((D_80052A8C * 1000)) / 32768.0) * 1200.0);
	} else {
		D_80052B48_Reset.unk0 = 0;
	}

	D_80052B48.unk2 = 0;
	D_80052B48.unk4 = blend / 5;
	D_80052B40.unk0 = 0;
	D_80052B40.unk2 = 0;
	D_80052B40.unk4 = 0;

	func_800039D0_45D0(&D_80052B40, &D_80052B48, 0, matrixCursor);
	gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_PUSH | G_MTX_MUL | G_MTX_MODELVIEW);

	gSPDisplayList(displayListCursor++, D_040A6650);

	D_80052B40.unk0 = 0;
	D_80052B40.unk2 = 0x30;
	D_80052B40.unk4 = 0;
	if (isAnimated == 1) {
		cameraPulse = (((f32)coss((D_80052A8C * 2000)) / 32768.0) * 2000.0);
		blend = (((f32)sins((D_80052A8C * 1000)) / 32768.0) * 1000.0);
	}

	D_80052B48.unk0 = cameraPulse;
	D_80052B48.unk2 = 0;
	D_80052B48.unk4 = blend;
	func_800039D0_45D0(&D_80052B40, &D_80052B48, 0, matrixCursor);

	gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_NOPUSH | G_MTX_MUL | G_MTX_MODELVIEW);

	gSPPopMatrix(displayListCursor++, G_MTX_MODELVIEW);

	D_80052B40.unk0 = 0;
	D_80052B40.unk2 = -8;
	D_80052B40.unk4 = 0;
	D_80052B48.unk2 = 0;
	D_80052B48.unk4 = 0;

	if (isAnimated == 1) {
		D_80052B48.unk0 = (((f32)coss((D_80052A8C * 2000)) / 32768.0) * 2000.0);
	} else {
		D_80052B48.unk0 = 0;
	}

	func_800039D0_45D0(&D_80052B40, &D_80052B48, 0, matrixCursor);
	gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_NOPUSH | G_MTX_MUL | G_MTX_MODELVIEW);

	D_80052B40.unk0 = rotZ;
	D_80052B40.unk2 = rotX;
	D_80052B40.unk4 = 0;

	if (isAnimated == 1) {
		D_80052B50.unk0 = (200.0 - (((f32)sins((D_80052A8C * 2000)) / 32768.0) * 20.0));
		D_80052B50.unk2 = (200.0 + (((f32)sins((D_80052A8C * 2000)) / 32768.0) * 20.0));
		D_80052B50.unk4 = (200.0 - (((f32)sins((D_80052A8C * 2000)) / 32768.0) * 20.0));
	} else {
		D_80052B50.unk0 = posX;
		D_80052B50.unk2 = posY;
		D_80052B50.unk4 = posX;
	}

	func_800039D0_45D0(&D_80052B40, 0, &D_80052B50, matrixCursor);
	gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);

	gSPDisplayList(displayListCursor++, D_040A8F70);

	gDPPipeSync(displayListCursor++);

	if (arg0 == 0) {
		D_800948E0_64D90 = D_800948E0_64D90 + 1;
	}
}

u32 D_800948E4_64D94 = 0x000000C8;
u32 D_800948E8_64D98 = 0x000000C8;
u32 D_800948EC_64D9C = 0;

// US func_8007B618_4BAC8
void ShowClearSaveScreen(void) {
	s32 pad0;
	s32 pad1;
	u8 sp3D;
	volatile u8 sp3E;
	u16 tempOsc;
	s32 selection;
	u8 oscillation;
	u16 startReleased;
	s32 timer;
	int one;

	timer = 0x4F;
	tempOsc = D_80094900_64DB0 * 0;
	startReleased = 0;
	func_800791A0_49650(1);
	gDPFullSync(displayListCursor++);
	gSPEndDisplayList(displayListCursor++);
	EndAndSubmitDisplayList();

	if (isButtonNewlyPressed(0, 0x1000) != 0) { selection = tempOsc; one = (int)(selection * 0) + 1; sp3D = sp3E; oscillation = sp3D; if (oscillation) {} do { func_800791A0_49650(one);
			if (&displayListCursor) {} tempOsc = oscillation;
			oscillation = (u8)(((s32)tempOsc + 2) % 64);
			drawText("%C", 0x82, 0xF0, 0x64);
			drawText("%@Clear Save Data", 0x80, 0);
			drawText("%C", 0x64, 0xB4, 0x3C);
			drawText("%@Are you sure you want", 0x80, 3);
			drawText("%@to clear ALL of the save data?", 0x80, 4);

			if (one == selection) {
				drawText("%C", (oscillation << 1) + 0x7F, 0x32, 0x32);
			} else {
				drawText("%C", 0x5A, 0x5A, 0x32);
			}

			drawText("%@Yes", 0xA, 7);
			if (selection == 0) {
				drawText("%C", (oscillation << 1) + 0x7F, 0x32, 0x32);
			} else {
				drawText("%C", 0x5A, 0x5A, 0x32);
			}

			drawText("%@No", 0x1A, 7);
			if ((selection == 0) && (currentControllerStates[0].stick_x < -0xA)) {
				selection = selection * 0 + 1;
			}

			if ((one == selection) && (currentControllerStates[0].stick_x >= 0xB)) {
				selection = 0;
			}

			if (isButtonNewlyPressed(0, 0x1000) == 0) {
				startReleased = 1;
			}

			if (isButtonNewlyPressed(0, 0x9000) != 0) {
				if (one == startReleased) {
					StartScreenFadeOut(0, 0, 0, 0x40);
				}
			}

			timer = (timer - 1) & 0xFFFF;
			func_8000B044_BC44();
			DrawScreenFade();
			gDPFullSync(displayListCursor++);
			gSPEndDisplayList(displayListCursor++);
			EndAndSubmitDisplayList();
		} while (UpdateScreenFadeOut() == 0);

		sp3E = oscillation;
		if (one == selection) {
			D_800476A0 = 4;
		}
	}
}

// US func_8007B900_4BDB0
void ShowCopyrightScreen(void) {
	s32 counter;

	counter = 120;
	func_800791A0_49650(1);
	gDPFullSync(displayListCursor++);
	gSPEndDisplayList(displayListCursor++);
	EndAndSubmitDisplayList();

	do {
		func_800791A0_49650(1);
		drawText("%C", 240, 240, 240);
		drawText("%@Body Harvest %c and %c 1998", 128, 0, 92, 91);
		drawText("%@Gremlin Interactive Ltd.", 128, 1);
		drawText("%@All rights reserved.", 128, 2);
		drawText("%@Developed by DMA Design Ltd.", 128, 3);
#ifdef VERSION_EU
		drawText("%Y%@Published by", 48, 128, 4);
		drawText("%@Gremlin Interactive Ltd", 128, 5);
		drawText("%@under license.", 128, 6);
#else
		drawText("%Y%@MIDWAY is a registered", 48, 128, 4);
		drawText("%@trademark of Midway Games Inc.", 128, 5);
		drawText("%@Distributed by Midway Home", 128, 6);
		drawText("%@Entertainment Inc. under license.", 128, 7);
#endif
		drawText("%Y%@LICENSED BY NINTENDO", 0, 128, 9);

		if (counter == 0) {
			StartScreenFadeOut(0, 0, 0, 64);
		}

		counter = (counter - 1) & 0xFFFF;
		func_8000B044_BC44();
		DrawScreenFade();
		gDPFullSync(displayListCursor++);
		gSPEndDisplayList(displayListCursor++);
		EndAndSubmitDisplayList();
	} while (UpdateScreenFadeOut() == 0);
}

// The values that place the publisher logo and the tag over it; PAL's picture is taller.
#ifdef VERSION_EU
#define PUBLISHER_LOGO_RECT 116, 58, 96, 128
#define PUBLISHER_TAG_X 156
#define PUBLISHER_TAG_Y 166
#else
#define PUBLISHER_LOGO_RECT 24, 80, 288, 96
#define PUBLISHER_TAG_X 199
#define PUBLISHER_TAG_Y 134
#endif

// US func_8007BB0C_4BFBC
void ShowPublisherLogoScreen(void) {
	s32 counter;

	LoadPublisherLogo(); // Mod: LoadFrontendModels leaves it out
	counter = 100;
	func_800791A0_49650(1);
	gDPFullSync(displayListCursor++);
	gSPEndDisplayList(displayListCursor++);
	EndAndSubmitDisplayList();

	do {
		func_800791A0_49650(1);
		gDPSetTextureFilter(displayListCursor++, G_TF_POINT);
		func_80005C5C_685C(D_040AAE40, 2, 1, 8, PUBLISHER_LOGO_RECT, 1.0f, 1.0f, D_040B1A40);

		// Mod: "JaytheHam" over the bottom right of the logo
		gDPPipeSync(displayListCursor++);
		gDPSetTextureLUT(displayListCursor++, G_TT_NONE);
		gDPSetTexturePersp(displayListCursor++, G_TP_NONE);
		gDPSetRenderMode(displayListCursor++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
		gDPSetPrimColor(displayListCursor++, 0, 0, 138, 250, 1, 0xFF);
		gDPSetEnvColor(displayListCursor++, 0, 160, 8, 0xFF);
		gDPSetCombineLERP(displayListCursor++, PRIMITIVE, ENVIRONMENT, TEXEL0, ENVIRONMENT, 0, 0, 0, TEXEL0,
						  PRIMITIVE, ENVIRONMENT, TEXEL0, ENVIRONMENT, 0, 0, 0, TEXEL0);
		gDPLoadTextureBlock(displayListCursor++, sModPublisherTag, G_IM_FMT_IA, G_IM_SIZ_16b, PUBLISHER_TAG_WIDTH,
							PUBLISHER_TAG_HEIGHT, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD,
							G_TX_NOLOD);
		gSPTextureRectangle(displayListCursor++, PUBLISHER_TAG_X << 2, PUBLISHER_TAG_Y << 2,
							(PUBLISHER_TAG_X + PUBLISHER_TAG_WIDTH) << 2, (PUBLISHER_TAG_Y + PUBLISHER_TAG_HEIGHT) << 2,
							G_TX_RENDERTILE, 0, 0, 1 << 10, 1 << 10);
		gDPPipeSync(displayListCursor++);
		gSPDisplayList(displayListCursor++, K0_TO_PHYS(D_800311D0));

		if (counter == 0) {
			StartScreenFadeOut(0, 0, 0, 64);
		}

		counter = (counter - 1) & 0xFFFF;
		func_8000B044_BC44();
		DrawScreenFade();
		gDPFullSync(displayListCursor++);
		gSPEndDisplayList(displayListCursor++);
		EndAndSubmitDisplayList();
	} while (UpdateScreenFadeOut() == 0);
}

// US func_8007BC90_4C140
void ShowNoControllerScreen(void) {
	func_800791A0_49650(1);
	gDPFullSync(displayListCursor++);
	gSPEndDisplayList(displayListCursor++);

	EndAndSubmitDisplayList();

	while (1) {
		func_800791A0_49650(0);
		drawText("%C", 250, 200, 200);
		drawText("%@Controller is not connected.", 128, 5);
		func_8000B044_BC44();
		DrawScreenFade();
		gDPFullSync(displayListCursor++);
		gSPEndDisplayList(displayListCursor++);

		EndAndSubmitDisplayList();

		if (UpdateScreenFadeOut() != 0) {
			break;
		}
	}
}

// US func_8007BD98_4C248
void ShowWrongConsoleRegionScreen(void) {
	func_800791A0_49650(1);
	gDPFullSync(displayListCursor++);
	gSPEndDisplayList(displayListCursor++);

	EndAndSubmitDisplayList();

	do {
		func_800791A0_49650(0);
		drawText("%C", 250, 200, 200);
		drawText("%@This game pak is only available", 128, 4);
#ifdef VERSION_EU
		drawText("%@for the PAL market", 128, 5);
#else
		drawText("%@for the NTSC and MPAL markets.", 128, 5);
#endif
		func_8000B044_BC44();
		DrawScreenFade();
		gDPFullSync(displayListCursor++);
		gSPEndDisplayList(displayListCursor++);

		EndAndSubmitDisplayList();
	} while (UpdateScreenFadeOut() == 0);
}

// US func_8007BEC0_4C370
void ShowDmaLogoScreen(void)
{
	u16 counter;
	counter = 0x4F;
	PlayDmaLogoMusic();
	D_800D7960 = 0;
	D_800D7962 = 5;
	while (1)
	{
		func_800791A0_49650(1);
		DrawDmaLogoAndHcu(0);
		if ((D_800D7962 == 0xB) || (isButtonNewlyPressed(CONTROLLER_ONE, BUTTON_A | BUTTON_START)))
		{
			StartScreenFadeOut(0, 0, 0, 0x40);
			if (!D_800D7962)
			{
			}
		}
		counter--;
		DrawScreenFade();
		gDPFullSync(displayListCursor++);
		gSPEndDisplayList(displayListCursor++);
		EndAndSubmitDisplayList();
		if (UpdateScreenFadeOut() != 0)
		{
			break;
		}
	}
}

// US func_8007BFC4_4C474
void ShowIntroTextCrawl(void) {
	s16 lineCount;
	s16 currentLine;
	u16 fadeCounter;
	s16 startIndex;
	s16 holdCounter;
	u8* lineText;
	u8 textBuffer[52];
	s16 lineOffsets[100];

	fadeCounter = 0x4F;
	holdCounter = 0;
	startIndex = 4;
	lineOffsets[0] = 0;
	lineCount = 1;

	switch (languageIndex) {
	case 0:
	default:
		for (currentLine = 0; currentLine < 0x400U; currentLine++) {
			if ((D_800933A0_63850[currentLine] == 0x40) || (D_800933A0_63850[currentLine] == 0x3B)) {
				if (D_800933A0_63850[currentLine] == 0x40) {
					lineOffsets[lineCount++] = currentLine;
				}
				lineOffsets[lineCount++] = currentLine + 1;
			}
		}
		break;
	case 1:
		for (currentLine = 0; currentLine < 0x400U; currentLine++) {
			if ((D_800938A0_63D50[currentLine] == 0x40) || (D_800938A0_63D50[currentLine] == 0x3B)) {
				if (D_800938A0_63D50[currentLine] == 0x40) {
					lineOffsets[lineCount++] = currentLine;
				}
				lineOffsets[lineCount++] = currentLine + 1;
			}
		}
		break;
	case 2:
		for (currentLine = 0; currentLine < 0x400U; currentLine++) {
			if ((D_80093DA0_64250[currentLine] == 0x40) || (D_80093DA0_64250[currentLine] == 0x3B)) {
				if (D_80093DA0_64250[currentLine] == 0x40) {
					lineOffsets[lineCount++] = currentLine;
				}
				lineOffsets[lineCount++] = currentLine + 1;
			}
		}
		break;
	}

	PlayIntroTextCrawlMusic();

	do {
		func_800791A0_49650(0);
		ClearTextBuffer();

		if (startIndex >= 0x23) {
			holdCounter++;
		}

		currentLine = startIndex;
		if ((fadeCounter == 0) && (startIndex < 0x59)) {
			startIndex++;
			fadeCounter = 0x4F;
			drawText("%Y", 0x4F);
		} else {
			if (startIndex < 0x59) {
				drawText("%Y", fadeCounter);
			}
		}

		do {
			if (currentLine > 0) {
				if (currentLine < 3) {
					drawText("%C", 0xB4, 0xD7, 0xFE);
				} else {
					drawText("%C", 0xEB, 0xE1, 0xFE);
				}

					drawText("%a", 0xFF);
				if (((0xC - startIndex) + currentLine) == 8) {
					drawText("%a", 0xFF - (fadeCounter * 3));
				}
				if (((0xC - startIndex) + currentLine) == 0) {
					drawText("%a", fadeCounter * 3);
				}
			}
			if (((0xC - startIndex) + currentLine) < 9) {
				switch (languageIndex) {
				case 0:
				default:
					lineText = &D_800933A0_63850[lineOffsets[currentLine - 1]];
					break;
				case 1:
					lineText = &D_800938A0_63D50[lineOffsets[currentLine - 1]];
					break;
				case 2:
					lineText = &D_80093DA0_64250[lineOffsets[currentLine - 1]];
					break;
				}

				if (*lineText == 0x40) {
					textBuffer[0] = 0;
				} else {
					lineCount = 0;
					while ((*lineText != 0x40) && (*lineText != 0x3B)) {
						textBuffer[lineCount++] = *lineText++;
					}
					textBuffer[lineCount] = 0;
				}

				drawText("%@%s", 0x80, ((0xC - startIndex) + currentLine), textBuffer);
			}

		} while ((--currentLine > 0) && ((startIndex - 0xD) < currentLine));

		func_8000B044_BC44();
		if ((holdCounter == 0x12C) || (isButtonNewlyPressed(0, BUTTON_A | BUTTON_START) != 0)) {
			StartScreenFadeOut(0, 0, 0, 0x40);
		}

		fadeCounter--;
		DrawScreenFade();
		gDPFullSync(displayListCursor++);
		gSPEndDisplayList(displayListCursor++);
		EndAndSubmitDisplayList();
	} while (UpdateScreenFadeOut() == 0);
}

// US func_8007C4BC_4C96C
void ShowGameCredits(void) {
	u16 fadeCounter;
	s16 foundCount;
	s16 startIndex;
	s16 i;
	s32 line;
	s32 row;
	s32 ch;

	fadeCounter = 0x4F;
	foundCount = 0;
	startIndex = 4;

	do {
		func_800791A0_49650(0);
		ClearTextBuffer();

		ch = D_800944E8_64998[startIndex + D_80047710][0];
		if (ch == 0x23) {
			foundCount++;
		}

		i = startIndex;
		if ((fadeCounter == 0) && (foundCount == 0)) {
			startIndex++;
			fadeCounter = 0x4F;
			drawText("%Y", 0x4F);
			line = 0xC - startIndex;
		} else {
			drawText("%Y", fadeCounter);
			line = 0xC - startIndex;
		}

		do {
			if (i > 0) {
				if (D_800944E8_64998[i - 1][0] == 0) {
					drawText("%C", 0xAA, 0xAA, 0xEB);
				} else {
					drawText("%C", 0x6E, 0x6E, 0xAA);
				}

				drawText("%a", 0xFF);
				row = (line + 0) + i;

				if (foundCount == 0) {
					if (row == 8) {
						drawText("%a", 0xFF - (fadeCounter * 3));
					}
					if (row == 0) {
						drawText("%a", fadeCounter * 3);
					}
				}

			}
			row = (line + 0) + i;
			if (row < 9) {
				drawText("%@%s", 0x80, row, D_800944E8_64998[i]);
			}

			i--;
		} while ((i > 0) && ((startIndex - 0xD) < i));

		func_8000B044_BC44();
		if (foundCount == 0x190) {
			StartScreenFadeOut(0, 0, 0, 0x40);
		}

		if (foundCount == 0) {
			fadeCounter--;
		}

		DrawScreenFade();
		gDPFullSync(displayListCursor++);
		gSPEndDisplayList(displayListCursor++);
		EndAndSubmitDisplayList();
	} while (UpdateScreenFadeOut() == 0);
}

// US func_8007C764_4CC14 (src: GUESS, high)
// EU func_8007C940_4CDF0
void SetTextFadeInAlpha(u16 arg0, u16 arg1) {
	if (arg1 < arg0) {
		drawText("%a", 0);
		return;
	}
	if ((arg0 + 0x14) < arg1) {
		drawText("%a", 0xFF);
		return;
	}
	drawText("%a", (s32)((arg1 - arg0) * 0xFF) / 20);
}

// US func_8007C7F4_4CCA4
void ShowMissionSuccessScreen(void) {
	s16 level;
	u16 fadeTimer;
	s32 timer;
	s32 score;
	s32 humans;
	u32 totalSeconds;
	u32 minutes;
	u32 seconds;
	u32 hours;
	u32 totalMinutes;

	levelsCompleted = 5;
	currentFrontendState = FE_STATE_PRESS_START;
	D_80052A98[4].score = D_80052B2C->unk30;
	D_80052A98[4].humansKilled = 0;

	fadeTimer = 0;
	score = 0;
	humans = 0;
	totalSeconds = 0;
	D_80052A98[4].secondsElapsed = D_80052A90 / 1000U;

	level = 0;
	do {
		score += D_80052A98[level].score;
		totalSeconds += D_80052A98[level].secondsElapsed;
		humans += D_80052A98[level].humansKilled;
		level += 1;
	} while (level < 6);

	totalMinutes = totalSeconds / 60U;
	minutes = totalMinutes % 60U;
	hours = totalMinutes / 60U;
	seconds = totalSeconds % 60U;

	timer = fadeTimer;
	do {
		func_80075D58_46208(0);
		if (timer < 10) {
			DrawFrontendDimOverlay((s16)(timer * 16));
		} else {
			DrawFrontendDimOverlay(0xAA);
		}

		ClearTextBuffer();
		SetTextFadeInAlpha(0x19, fadeTimer);
		SetRainbowTextColor();

		switch (languageIndex) {
			case 0:
			default:
#ifdef VERSION_EU
				if ((gameInfoFlags & 0x80) != 0) {
					drawText("%@Well done, trooper!", 0x80, 0);
					SetTextFadeInAlpha(0x3C, fadeTimer);
					drawText("%C", 0xC8, 0xC8, 0xFE);
					drawText("%@You saved Earth's past from the", 0x80, 1);
					SetTextFadeInAlpha(0x46, fadeTimer);
					drawText("%@alien threat. Now return to", 0x80, 2);
					SetTextFadeInAlpha(0x50, fadeTimer);
					drawText("%@the past to free the future and", 0x80, 3);
					SetTextFadeInAlpha(0x5A, fadeTimer);
					drawText("%@become a HERO! Good luck!", 0x80, 4);
					SetTextFadeInAlpha(0x82, fadeTimer);
					drawText("%@Score:   %d", 0x80, 6, score);
					SetTextFadeInAlpha(0x96, fadeTimer);

					if (minutes < 10U && seconds < 10U) {
						drawText("%@Total Time:    %d:0%d:0%d", 0x80, 7, hours, minutes, seconds);
					} else if (minutes < 10U) {
						drawText("%@Total Time:    %d:0%d:%d", 0x80, 7, hours, minutes, seconds);
					} else if (seconds < 10U) {
						drawText("%@Total Time:    %d:%d:0%d", 0x80, 7, hours, minutes, seconds);
					} else {
						drawText("%@Total Time:    %d:%d:%d", 0x80, 7, hours, minutes, seconds);
					}

					SetTextFadeInAlpha(0xAA, fadeTimer);
					drawText("%C", 0xAA, 0xAA, 0xE0);
					drawText("%@Humans lost: %d\n", 0x80, 8, humans);
				} else {
#endif
				drawText("%@Good work, soldier!", 0x80, 0);
				SetTextFadeInAlpha(0x3C, fadeTimer);
				drawText("%C", 0xC8, 0xC8, 0xFE);
				drawText("%@The mission was successful. You", 0x80, 1);
				SetTextFadeInAlpha(0x46, fadeTimer);
				drawText("%@have saved mankind from the aliens.", 0x80, 2);
				SetTextFadeInAlpha(0x50, fadeTimer);
				drawText("%@Come on home.", 0x80, 3);
				SetTextFadeInAlpha(0x78, fadeTimer);
				drawText("%@Score:   %d", 0x80, 5, score);
				SetTextFadeInAlpha(0x8C, fadeTimer);

				if (minutes < 10U && seconds < 10U) {
					drawText("%@Total Time:    %d:0%d:0%d", 0x80, 6, hours, minutes, seconds);
				} else if (minutes < 10U) {
					drawText("%@Total Time:    %d:0%d:%d", 0x80, 6, hours, minutes, seconds);
				} else if (seconds < 10U) {
					drawText("%@Total Time:    %d:%d:0%d", 0x80, 6, hours, minutes, seconds);
				} else {
					drawText("%@Total Time:    %d:%d:%d", 0x80, 6, hours, minutes, seconds);
				}

				SetTextFadeInAlpha(0xA0, fadeTimer);
				drawText("%C", 0xAA, 0xAA, 0xE0);
				drawText("%@Humans lost: %d\n", 0x80, 7, humans);
				SetTextFadeInAlpha(0xB4, fadeTimer);
				drawText("%@Artifacts: %d of 12", 0x80, 8, D_8004DC5E);
#ifdef VERSION_EU
				}
#endif
				break;

			case 1:
#ifdef VERSION_EU
				if ((gameInfoFlags & 0x80) != 0) {
					drawText("%@Du bon travail, mon gars!", 0x80, 0);
					SetTextFadeInAlpha(0x3C, fadeTimer);
					drawText("%C", 0xC8, 0xC8, 0xFE);
					drawText("%@Ta's sauv\351 la Terre de la menace", 0x80, 1);
					SetTextFadeInAlpha(0x46, fadeTimer);
					drawText("%@extra-terrestre. Rentre au pass\351", 0x80, 2);
					SetTextFadeInAlpha(0x50, fadeTimer);
					drawText("%@pour lib\351rer l'avenir et devenir", 0x80, 3);
					SetTextFadeInAlpha(0x5A, fadeTimer);
					drawText("%@un HEROS! Bon courage!", 0x80, 4);
					SetTextFadeInAlpha(0x82, fadeTimer);
					drawText("%@Score:   %d", 0x80, 6, score);
					SetTextFadeInAlpha(0x96, fadeTimer);

					if (minutes < 10U && seconds < 10U) {
						drawText("%@Dur\351e totale:    %d:0%d:0%d", 0x80, 7, hours, minutes, seconds);
					} else if (minutes < 10U) {
						drawText("%@Dur\351e totale:    %d:0%d:%d", 0x80, 7, hours, minutes, seconds);
					} else if (seconds < 10U) {
						drawText("%@Dur\351e totale:    %d:%d:0%d", 0x80, 7, hours, minutes, seconds);
					} else {
						drawText("%@Dur\351e totale:    %d:%d:%d", 0x80, 7, hours, minutes, seconds);
					}

					SetTextFadeInAlpha(0xAA, fadeTimer);
					drawText("%C", 0xAA, 0xAA, 0xE0);
					drawText("%@Pertes humaines: %d\n", 0x80, 8, humans);
				} else {
#endif
				drawText("%@Beau travail, soldat!", 0x80, 0);
				SetTextFadeInAlpha(0x3C, fadeTimer);
				drawText("%C", 0xC8, 0xC8, 0xFE);
				drawText("%@Cette mission est un triomphe.", 0x80, 1);
				SetTextFadeInAlpha(0x46, fadeTimer);
				drawText("%@L'humanit\351 est sauv\351e.", 0x80, 2);
				SetTextFadeInAlpha(0x50, fadeTimer);
				drawText("%@Rentre chez toi, en paix.", 0x80, 3);
				SetTextFadeInAlpha(0x78, fadeTimer);
				drawText("%@Score:   %d", 0x80, 5, score);
				SetTextFadeInAlpha(0x8C, fadeTimer);

				if (minutes < 10U && seconds < 10U) {
					drawText("%@Dur\351e totale:    %d:0%d:0%d", 0x80, 6, hours, minutes, seconds);
				} else if (minutes < 10U) {
					drawText("%@Dur\351e totale:    %d:0%d:%d", 0x80, 6, hours, minutes, seconds);
				} else if (seconds < 10U) {
					drawText("%@Dur\351e totale:    %d:%d:0%d", 0x80, 6, hours, minutes, seconds);
				} else {
					drawText("%@Dur\351e totale:    %d:%d:%d", 0x80, 6, hours, minutes, seconds);
				}

				SetTextFadeInAlpha(0xA0, fadeTimer);
				drawText("%C", 0xAA, 0xAA, 0xE0);
				drawText("%@Pertes humaines: %d\n", 0x80, 7, humans);
				SetTextFadeInAlpha(0xB4, fadeTimer);
				drawText("%@Reliques: %d de 12", 0x80, 8, D_8004DC5E);
#ifdef VERSION_EU
				}
#endif
				break;

			case 2:
#ifdef VERSION_EU
				if ((gameInfoFlags & 0x80) != 0) {
					drawText("%@Gute Arbeit, Soldat!", 0x80, 0);
					SetTextFadeInAlpha(0x3C, fadeTimer);
					drawText("%C", 0xC8, 0xC8, 0xFE);
					drawText("%@Du hast die Erde in der Vergangenheit", 0x80, 1);
					SetTextFadeInAlpha(0x46, fadeTimer);
					drawText("%@vor den Aliens bewahrt. Jetzt reise", 0x80, 2);
					SetTextFadeInAlpha(0x50, fadeTimer);
					drawText("%@wieder zur\374ck und rette die Zukunft", 0x80, 3);
					SetTextFadeInAlpha(0x5A, fadeTimer);
					drawText("%@- und erweise Dich als wahrer HELD.", 0x80, 4);
					SetTextFadeInAlpha(0x64, fadeTimer);
					drawText("%@Viel Gl\374ck!", 0x80, 5);
					SetTextFadeInAlpha(0x8C, fadeTimer);
					drawText("%@Punkte:   %d", 0x80, 7, score);
					SetTextFadeInAlpha(0xA0, fadeTimer);

					if (minutes < 10U && seconds < 10U) {
						drawText("%@Gesamtzeit:    %d:0%d:0%d", 0x80, 8, hours, minutes, seconds);
					} else if (minutes < 10U) {
						drawText("%@Gesamtzeit:    %d:0%d:%d", 0x80, 8, hours, minutes, seconds);
					} else if (seconds < 10U) {
						drawText("%@Gesamtzeit:    %d:%d:0%d", 0x80, 8, hours, minutes, seconds);
					} else {
						drawText("%@Gesamtzeit:    %d:%d:%d", 0x80, 8, hours, minutes, seconds);
					}

					SetTextFadeInAlpha(0xB4, fadeTimer);
					drawText("%C", 0xAA, 0xAA, 0xE0);
					drawText("%@Menschl. Verluste: %d\n", 0x80, 9, humans);
				} else {
#endif
				drawText("%@Gute Arbeit, Soldat!", 0x80, 0);
				SetTextFadeInAlpha(0x3C, fadeTimer);
				drawText("%C", 0xC8, 0xC8, 0xFE);
				drawText("%@Der Einsatz war erfolgreich. Du", 0x80, 1);
				SetTextFadeInAlpha(0x46, fadeTimer);
				drawText("%@hast die Menschheit vor den Aliens", 0x80, 2);
				SetTextFadeInAlpha(0x50, fadeTimer);
				drawText("%@gerettet. Zeit, nach Hause zu gehen.", 0x80, 3);
				SetTextFadeInAlpha(0x78, fadeTimer);
				drawText("%@Punkte:   %d", 0x80, 5, score);
				SetTextFadeInAlpha(0x8C, fadeTimer);

				if (minutes < 10U && seconds < 10U) {
					drawText("%@Gesamtzeit:    %d:0%d:0%d", 0x80, 6, hours, minutes, seconds);
				} else if (minutes < 10U) {
					drawText("%@Gesamtzeit:    %d:0%d:%d", 0x80, 6, hours, minutes, seconds);
				} else if (seconds < 10U) {
					drawText("%@Gesamtzeit:    %d:%d:0%d", 0x80, 6, hours, minutes, seconds);
				} else {
					drawText("%@Gesamtzeit:    %d:%d:%d", 0x80, 6, hours, minutes, seconds);
				}

				SetTextFadeInAlpha(0xA0, fadeTimer);
				drawText("%C", 0xAA, 0xAA, 0xE0);
				drawText("%@Menschl. Verluste: %d\n", 0x80, 7, humans);
				SetTextFadeInAlpha(0xB4, fadeTimer);
				drawText("%@Artefakte: %d of 12", 0x80, 8, D_8004DC5E);
#ifdef VERSION_EU
				}
#endif
				break;

		}

		func_8000B044_BC44();
		gDPFullSync(displayListCursor++);
		gSPEndDisplayList(displayListCursor++);
		EndAndSubmitDisplayList();

		if (timer < 0x258) {
			timer = ++fadeTimer;
		}

		if (((timer >= 0x258) && (isButtonNewlyPressed(0, 0x9000) != 0)) || (timer >= 0x7D0)) {
			StartScreenFadeOut(0, 0, 0, 0x40);
		}

		DrawScreenFade();
	} while (UpdateScreenFadeOut() == 0);
}

// US func_8007CFB4_4D464
s32 ShowSaveBeaconScreen(s32 isWarpEnabled) {
	static u32 frameCounter = 0;
	s16 timer;
	s32 selection;

	selection = 0;
	timer = -1;
	gameplayMode = GAMEPLAY_MODE_SAVE_BEACON;
	ClearTextBuffer();
	RemoveAllInterfaceItems();
	D_800D74A6 = 0x44;
	windowSelection = D_800D74A6;
	frameCounter = 0;

	while (timer != 0) {
		BeginDisplayList();
		func_80011E14_12A14(0);
		func_80004DDC_59DC(0, 0, 0, 0, 0xEF);
		func_80008CA8_98A8(0);

		if (frameCounter >= 0x41U) {
			if (frameCounter < 0x3E8U) {
				AddInterfaceItemsOverTime(0x3F, 7, (s16)(frameCounter - 0x3D));
			}
		}

		if (isWarpEnabled == 0) {
			DisableInterfaceItem(0x45);
		}

		if (frameCounter >= 0x81U) {
			if (timer == -1) {
				func_80070CC4_41174();
				func_8007166C_41B1C();

				if (isButtonNewlyPressed(CONTROLLER_ONE, BUTTON_A | BUTTON_START)) {
					selection = windowSelection - 0x42;
					CloseInterfaceItem(0x43);
					CloseInterfaceItem(0x44);
					CloseInterfaceItem(0x45);
					PlaySound2D(0xC8);
					if (selection == 1) {
						AddInterfaceItemsOverTime(0x46, 1, 0);
						timer = 0x50;
					} else {
						timer = 0x10;
					}
				}

				if (isButtonNewlyPressed(CONTROLLER_ONE, BUTTON_B)) {
					selection = 2;
					timer = 0x10;
				}
			}
		}

		if (frameCounter >= 0x41U) {
			DrawInterfaceItems();
		}

		func_8000B044_BC44();

		if (frameCounter < 0x3E8U) {
			frameCounter++;
		}

		if (timer == 0x10) {
			CloseInterfaceItem(0x40);
			CloseInterfaceItem(0x41);
			CloseInterfaceItem(0x42);
			if (selection == 1) {
				CloseInterfaceItem(0x46);
			} else {
				CloseInterfaceItem(0x43);
				CloseInterfaceItem(0x44);
				CloseInterfaceItem(0x45);
			}
		}

		if ((timer != -1) && (timer > 0)) {
			timer = (s16)(timer - 1);
		}

		if (frameCounter < 0x55U) {
			gDPSetTextureLUT(displayListCursor++, G_TT_NONE);
			gDPSetCombineMode(displayListCursor++, G_CC_DECALRGBA, G_CC_DECALRGBA);
			DrawFramebufferTransition();
		}

		EndAndSubmitDisplayList();
	}

	ClearTextBuffer();
	if (selection == 1) {
		return 1;
	}
	if (selection == 3) {
		return 2;
	}
	return 0;
}

// US func_8007D2B0_4D760
s32 ShowInventoryScreen(void) {
	static u32 frameCounter = 0;
	s16 timer;
	s32 i;
	s32 selection;
	s16 menuWarmup;
	s32 renderSetupDone[4];
	u8* weaponSlot;

	selection = 0;
	timer = -1;
	renderSetupDone[0] = 0;

	gameplayMode = GAMEPLAY_MODE_INVENTORY;
	RemoveAllInterfaceItems();

	D_800D74A6 = 0x4A;
	windowSelection = D_800D74A6;
	frameCounter = 0;

	menuWarmup = 0;
	setFullResolution();

	D_800D74AE = 0;
	D_800D74AC = 0;
	D_800D74B0 = 0;

	for (i = 0; i < 12; i++) {
		D_800AED78[i] = func_8000726C_7E6C((s64)i);
	}

	D_800AED78[0xB] = D_8004DC5C;
	D_800AED78[0xC] = D_8004DC5E;

	for (i = 0; i < 14; i++) {
		
		if (D_800AED78[i] != 0) {
			if (((FrontendItemRenderData(*)[13])D_80094278_64728)[currentLevel][i].displayList != NULL) {
				D_800D74AC = i;
				break;
			}
		}
	}

	weaponSlot = &weaponSlots[7];
	for (i = 7; i >= 0; i--, weaponSlot--) {
		if (*weaponSlot != 0) {
			D_800D74AE = i;
			break;
		}
	}

	while (timer != 0) {
		BeginDisplayList();
		func_80011E14_12A14(0);
		func_80004DDC_59DC(0, 0, 0, 0, 0xEF);
		func_80008CA8_98A8(0);

		if ((frameCounter >= 0x41) && (frameCounter < 0x3E8)) {
			AddInterfaceItemsOverTime(0x46, 5, (s16)(frameCounter - 0x3D));
		}

		if ((frameCounter >= 0x4D) && (timer == -1)) {
			MoveInventoryCursor(0x47, selection);
			func_8007166C_41B1C();

			if (menuWarmup < 0x10) {
				menuWarmup++;
			} else if (isButtonNewlyPressed(CONTROLLER_ONE, BUTTON_A | BUTTON_START)) {
				selection = windowSelection - 0x47;
				

				switch (selection) {
				case 0:
					break;

				case 3:
					timer = 0x10;
					
					break;

				case 1:
					CloseInterfaceItem(0x49);
					menuWarmup = 0;
					CloseInterfaceItem(0x4A);
					AddInterfaceItem(0x4D);
					AddInterfaceItem(0x4B);
					windowSelection = 0x4B;
					GetInterfaceItemById(0x48)->itemState = 2;
					PlaySound2D(0xC8);
					break;

				case 2:
					CloseInterfaceItem(0x48);
					menuWarmup = 0;
					CloseInterfaceItem(0x4A);
					AddInterfaceItem(0x4E);
					AddInterfaceItem(0x4C);
					GetInterfaceItemById(0x49)->itemState = 2;
					windowSelection = 0x4C;
					PlaySound2D(0xC8);
					break;

				case 4:
					CloseInterfaceItem(0x4D);
					menuWarmup = 0;
					CloseInterfaceItem(0x4B);
					AddInterfaceItem(0x49);
					AddInterfaceItem(0x4A);
					windowSelection = 0x48;
					GetInterfaceItemById(0x48)->itemState = 1;
					selection = 0;
					PlaySound2D(0xC8);
					break;

				case 5:
					CloseInterfaceItem(0x4E);
					menuWarmup = 0;
					CloseInterfaceItem(0x4C);
					AddInterfaceItem(0x48);
					AddInterfaceItem(0x4A);
					windowSelection = 0x49;
					GetInterfaceItemById(0x49)->itemState = 1;
					selection = 0;
					PlaySound2D(0xC8);
					break;

				default:
					windowSelection = D_800D74A6;
					break;
				}
			}
		}

		if (frameCounter >= 0x41) {
			DrawInterfaceItems();
		}

		func_8000B044_BC44();

		if (frameCounter < 0x3E8) {
			frameCounter++;
		}

		if (timer == 0x10) {
			PlaySound2D(0xC8);
			CloseInterfaceItem(0x47);
			CloseInterfaceItem(0x48);
			CloseInterfaceItem(0x49);
			CloseInterfaceItem(0x4A);
		}

		if ((timer != -1) && (timer > 0)) {
			timer = (s16)(timer - 1);
		}

		if (renderSetupDone[0] == 0) {
			gDPSetTextureLUT(displayListCursor++, G_TT_NONE);
			gDPSetCombineMode(displayListCursor++, G_CC_DECALRGBA, G_CC_DECALRGBA);
			renderSetupDone[0] = DrawFramebufferTransition();
		}

		EndAndSubmitDisplayList();
	}

	ClearTextBuffer();
	weaponSelect = D_800D74AE;
	
	return 0;
}

u32 D_800948F8_64DA8 = 0;
u32 D_800948FC_64DAC = 0;

s32 D_80094900_64DB0 = 0;
u8 D_80094904_64DB4 = 0;
u8 D_80094908_64DB8 = 0x07;
u8 D_8009490C_64DBC = 0x07;

s32 D_80094910_64DC0[8] = { 1, 1, 2, 3, 4, 5, 6, 7 };

s32 D_80094930_64DE0 = 0;
s32 D_80094934_64DE4 = 0;
s32 D_80094938_64DE8 = 0;
u32 D_8009493C_64DEC = 0;
u32 D_80094940_64DF0 = 0x0E000000;

u8 D_80094944_64DF4 = 0xFF;
s32 D_80094948_64DF8 = 0;
u8 D_8009494C_64DFC = 0;
