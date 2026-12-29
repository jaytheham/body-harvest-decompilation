#include <ultra64.h>
#include "common.h"
#include "core/linker_symbols.h"
#include "linker/segmented_assets.h"
#include "overlay_gameplay/outside/101840.h"
#include "overlay_gameplay/outside/145D70.h"
#include "overlay_gameplay/outside/linker_symbols.h"
#include "overlay_gameplay/outside/F9230.h"
#include "overlay_gameplay/outside/B49C0.h"
#include "overlay_gameplay/outside/148000.h"
#include "core/53F0.h"
#include "core/1B100.h"
#include "core/1050.h"

/* ====================== .bss ====================== */

HudWeaponItem hudWeaponItems[WEAPON_SLOT_COUNT]; // 0x801601B0
s32 D_801601CC;
s32 D_801601D0; // Current weapon index?
s32 D_801601D4;
s32 D_801601D8;
s32 D_801601DC;
s32 D_801601E0;
s32 D_801601E4;
s32 D_801601E8;
s32 D_801601EC;
/* Filled per level by 101840.c; it is linked here, at the end of the overlay's BSS. */
Unk801601F0 D_801601F0[12];
s32 D_801602F8;
s32 D_801602FC;

// max ammo counts allowed for each weapon type- unlimited pistol, 100 shotgun, 999 machine gun...
s16 D_80140D40_14FCF0[] = {
	0x0000, 0x0000, -0x8000, 0x0064, 0x0032, 0x03E7, 0x0019, 0x0003,
	-0x8000, 0x0014, 0x0064, -0x8000, -0x8000, -0x8000, 0x0064, 0x00C8,
	0x0019, 0x0014, 0x03E7, 0x0064, // Mod: [0x12] flamethrower ammo cap 999 (was 0x64)
};

u8 D_80140D68_14FD18[][3] = {
	{0xFF, 0x64, 0x64},
	{0xD2, 0xFF, 0xFF},
	{0x87, 0xFF, 0x87},
	{0x00, 0x00, 0x00},
};

u8 D_80140D74_14FD24[][3] = {
	{0x64, 0x1E, 0x1E},
	{0x1E, 0x50, 0x64},
	{0x28, 0x50, 0x28},
	// Unused trailing data; the final zero byte is supplied by alignment.
	{0x00, 0x00, 0x00},
	{0x61, 0x62, 0x65},
	{0x66, 0x64, 0x00},
	{0x00, 0x00, 0x00},
	{0x00, 0x00, 0x00},
	{0x00, 0x00, 0x00},
};

// Mod (Superhero): the weapon crystals collected in the current level upgrade the weapons Adam carries, by changing the
// weaponTable entry that an item fires (D_80031424). The crystal count (D_8004DC5C) is saved with the slot.
#define MOD_FIRST_UPGRADED_ITEM 2 // pistol
#define MOD_LAST_UPGRADED_ITEM 6 // rocket launcher
#define MOD_FLAMETHROWER_UPGRADE_CRYSTALS 1

typedef struct ModWeaponUpgrade {
	u8 baseWeapon; // the weaponTable entry it normally fires
	u8 crystals; // crystals needed for the upgrade
	u8 upgradedWeapon;
	u8 message; // the upgraded weapon's name in the message table (D_800344B0_350B0)
} ModWeaponUpgrade;

// Indexed by item - MOD_FIRST_UPGRADED_ITEM
static ModWeaponUpgrade sModWeaponUpgrades[] = {
	{ 1, 1, MOD_PISTOL_LASER_WEAPON, MOD_MESSAGE_LASER_PISTOL }, // pistol: wee laser with twice the pistol's damage
	{ 2, 2, MOD_PLASMA_SHOTGUN_WEAPON, MOD_MESSAGE_PLASMA_SHOTGUN }, // shotgun: plasma shotgun
	{ 3, 3, MOD_RIFLE_LASER_WEAPON, MOD_MESSAGE_LASER_RIFLE }, // rifle: huge laser with twice the rifle's damage
	{ 4, 2, MOD_MONOPEDE_MACHINE_GUN_WEAPON, MOD_MESSAGE_GATLING_GUN }, // machine gun: the Monopede's gun with twice the machine gun's damage
	{ 0x29, 3, 109, MOD_MESSAGE_HOMING_MISSILES }, // rocket launcher: the Alpha I's laser missiles
};

static s32 ModGetWeaponCrystals(void) {
	return (gameInfoFlags & D_80052ACD_FLAG_SUPERHERO_MODE) ? D_8004DC5C : 0;
}

// Mod (Superhero): the flamethrower's crystal upgrade does more burn damage (1312D0.c) and shoots orange to red flames (CFE30.c)
s32 ModIsFlamethrowerUpgraded(void) {
	return ModGetWeaponCrystals() >= MOD_FLAMETHROWER_UPGRADE_CRYSTALS;
}

// Mod (Superhero): whether weapon crystals have upgraded the weapon this item fires. Not when the Snuffle cheat replaced it.
static s32 ModIsItemUpgraded(u8 item) {
	if (item == MOD_FLAMETHROWER_ITEM) {
		return ModIsFlamethrowerUpgraded();
	}
	if ((item < MOD_FIRST_UPGRADED_ITEM) || (item > MOD_LAST_UPGRADED_ITEM)) {
		return FALSE;
	}
	return D_80031424[item] == sModWeaponUpgrades[item - MOD_FIRST_UPGRADED_ITEM].upgradedWeapon;
}

static void ModApplyCrystalWeapons(void) {
	s32 crystals = ModGetWeaponCrystals();
	s32 i;

	for (i = 0; i < ARRAY_COUNT(sModWeaponUpgrades); i++) {
		D_80031424[MOD_FIRST_UPGRADED_ITEM + i] = (crystals >= sModWeaponUpgrades[i].crystals)
			? sModWeaponUpgrades[i].upgradedWeapon : sModWeaponUpgrades[i].baseWeapon;
	}
}

// Mod (Superhero): call when the crystal count goes up. The Snuffle cheat's weapons stay in place of the upgrades.
void ModWeaponCrystalCollected(void) {
	if (!(gameInfoFlags & D_80052ACD_FLAG_SUPERHERO_MODE)) {
		return;
	}
	if (!(gameInfoFlags & D_80052ACD_FLAG_CHEAT_SNUFFLE)) {
		ModApplyCrystalWeapons();
	}
}

void func_801390F4_1480A4(s16 arg0) {
	if (arg0 == MOD_FLAMETHROWER_ITEM) { // Mod: not in the item -> weapon tables, which end before it
		if (D_80052B34->typeIndex == VEHICLE_ADAM) {
			weaponSelect = MOD_FLAMETHROWER_ANIM;
		}
		vehicleTypes[D_80052B34->typeIndex].weapon1 = MOD_FLAMETHROWER_WEAPON;
		return;
	}
	if (D_80052B34->typeIndex == VEHICLE_ADAM) {
		weaponSelect = arg0 - 1;
	}
	vehicleTypes[D_80052B34->typeIndex].weapon1 = D_80031424[arg0];
}

// update ammo counts, arg0 = ammo type, arg1 = amount
s32 func_80139150_148100(u8 arg0, u16 arg1) {
		
	if (aAmmunition[arg0] == D_80140D40_14FCF0[arg0]) { // if already at ammo cap, return
		return 0;
	}
	if (aAmmunition[arg0] == -0x8000) {
		return 1;
	}
	if (arg1 == -0x8000) { // -0x8000 treated as unlimited ammo
		aAmmunition[arg0] = D_80140D40_14FCF0[arg0];
	}
	aAmmunition[arg0] += arg1; // add to current ammo, not exceeding cap for that ammo type
	if (D_80140D40_14FCF0[arg0] < aAmmunition[arg0]) {
		aAmmunition[arg0] = D_80140D40_14FCF0[arg0];
	}
	return 1;
}

// guess_giveItem
// US func_801391DC_14818C (src: GUESS, high)
s32 AddInventoryItem(s32 arg0, s16 arg1)
{
	s32 pad1;
	s32 pad2;
	s32 result;
	s32 pad3;
	s32 i;
	u8 *p;
	u8 prev;
	if (func_801393A0_148350(arg0) != 0)
	{
		return (s16)func_80139150_148100(arg0, arg1);
	}
	p = weaponSlots;
	if (weaponSlots[WEAPON_SLOT_COUNT - 1] != 0)
	{
		if (weaponSlots[0] != 1)
		{
			return 0;
		}
		for (i = 1; i < WEAPON_SLOT_COUNT; i++)
		{
			weaponSlots[i - 1] = weaponSlots[i];
		}

		weaponSlots[WEAPON_SLOT_COUNT - 1] = 0;
	}
	for (i = WEAPON_SLOT_COUNT - 1; i > 0; i--)
	{
		if (arg0 < weaponSlots[i - 1])
		{
			weaponSlots[i] = weaponSlots[i - 1];
			continue;
		}
		if (weaponSlots[i - 1] != 0)
		{
			break;
		}
	}
	weaponSlots[i] = arg0;

	result = func_80139150_148100(arg0, arg1);
	return result;
}

void func_801392FC_1482AC(s32 arg0)
{
	s32 i;
	for (i = 0; (i < WEAPON_SLOT_COUNT) && (arg0 != weaponSlots[i]); i++)
	{
	}

	if (i == WEAPON_SLOT_COUNT)
	{
		return;
	}
	while (++i < WEAPON_SLOT_COUNT)
	{
		weaponSlots[i - 1] = weaponSlots[i];
	}
	weaponSlots[WEAPON_SLOT_COUNT - 1] = 0;
	EnsureSelectedWeaponValid(0);
	func_8013B004_149FB4();
}

s32 func_801393A0_148350(s32 arg0) {
	s32 i;
	if (arg0 == 1) {
		return 0;
	}
	for (i = 0; i < WEAPON_SLOT_COUNT; i++) {
		if (arg0 == weaponSlots[i]) {
			return i + 1;
		}
	}
	return 0;
}

void func_80139460_148410(void) {
	s32 i;

	for (i = 2; i < 11; i++) {
		if (func_801393A0_148350(i) != 0) {
			D_801601E8 |= 1 << i;
			func_801392FC_1482AC(i);
		}
	}
	// Mod: the flamethrower is an on-foot weapon too, put away in vehicles with weapons of their own
	if (func_801393A0_148350(MOD_FLAMETHROWER_ITEM) != 0) {
		D_801601E8 |= 1 << MOD_FLAMETHROWER_ITEM;
		func_801392FC_1482AC(MOD_FLAMETHROWER_ITEM);
	}
	D_801601D8 = -1;
}

void func_801394DC_14848C(void)
{
	s32 bit;
	s32 i;
	for (i = 2; i != 0xB; i++)
	{
		bit = 1 << i;
		if (bit & D_801601E8)
		{
			AddInventoryItem(i, 0);
			bit = 1 << i;
			D_801601E8 &= ~bit;
		}
	}
	if (D_801601E8 & (1 << MOD_FLAMETHROWER_ITEM)) // Mod: give the flamethrower back too
	{
		AddInventoryItem(MOD_FLAMETHROWER_ITEM, 0);
		D_801601E8 &= ~(1 << MOD_FLAMETHROWER_ITEM);
	}

	if (currentLevel == LEVEL_COMET)
	{
		aAmmunition[3] = 0x64;  // 100 shotgun ammo
		aAmmunition[4] = 0x190; // 400 rifle ammo? wtf
		aAmmunition[6] = 0x18;  // 24 rockets
	}
}

void func_8013958C_14853C(void)
{
	s32 i;
	s32 weapon;

	D_80031474[11] = 0;
	D_80031474[12] = 1;
	for (i = 2; i < 11; i++)
	{
		// Mod: match a vehicle's weapon with what Adam's normally fires, whatever crystals have changed it to
		weapon = (i <= MOD_LAST_UPGRADED_ITEM) ? sModWeaponUpgrades[i - MOD_FIRST_UPGRADED_ITEM].baseWeapon : D_80031424[i];
		if (D_80031424[11] == weapon)
		{
			D_80031474[11] = D_80031474[i];
		}
		if (D_80031424[12] == weapon)
		{
			D_80031474[12] = D_80031474[i];
		}
	}
}

// Mod: selects an item in the HUD's weapon list by its id, or the last of the list's other weapons if it isn't there.
// The list differs on foot and in vehicles that use Adam's weapons, and the flamethrower is last in both, so its place
// changes when he gets in or out while carrying a weapon he can only use on foot.
static void ModSelectHudWeaponItem(u8 item) {
	s32 i;
	s32 selected;

	selected = 0;
	for (i = 0; i < D_801601CC; i++) {
		if (weaponSlots[hudWeaponItems[i].weaponSlot] == item) {
			selected = i;
			break;
		}
		if (weaponSlots[hudWeaponItems[i].weaponSlot] != MOD_FLAMETHROWER_ITEM) {
			selected = i;
		}
	}
	D_801601D0 = selected;
}

void func_801396A8_148658(s32 arg0) {
	u8 item = weaponSlots[inventorySelect]; // Mod

	func_801392FC_1482AC(0xB);
	func_801392FC_1482AC(0xC);
	func_801392FC_1482AC(0xD);
	func_801392FC_1482AC(0xE);
	func_801392FC_1482AC(0x10);
	func_801392FC_1482AC(0x11);
	func_801392FC_1482AC(0xF);
	func_801394DC_14848C();
	func_8013A1CC_14917C();
	
	if (!(vehicleTypes[arg0].typeFlags & 0x04000000)) {
		D_801601D0 = D_801601D4;
	} else {
		ModSelectHudWeaponItem(item); // Mod: keep the weapon used in the vehicle
	}
	func_8013B004_149FB4();
	func_800EA2B0_F9260(weaponSelect);
	vehicleTypes[arg0].weapon1 = D_80031424[11];
	D_801601DC = 0;
	D_801601E4 = 0;
}

// US func_80139778_148728 (src: GUESS, medium)
void GiveVehicleWeapon(void) {
	u8 temp_v1;
	VehicleType *temp_v0;
	
	D_801601D4 = D_801601D0;
	D_80031424[11] = (s32) vehicleTypes[D_80052B34->typeIndex].weapon1;
	D_80031424[12] = (s32) vehicleTypes[D_80052B34->typeIndex].weapon2;
	temp_v1 = D_80052B34->typeIndex;
	if (temp_v1 == VEHICLE_ALPHA_I) {
		func_80139460_148410();
		AddInventoryItem(0xD, -0x8000);
		AddInventoryItem(0xE, 0);
		AddInventoryItem(0x10, 0);
		AddInventoryItem(0x11, 0);
		AddInventoryItem(0xF, 0);
		func_8013A1CC_14917C();
	} else {
		temp_v0 = &vehicleTypes[temp_v1];
		if (!(temp_v0->typeFlags & 0x04000000)) {
			func_80139460_148410();
			if (D_80031424[11]) {
				AddInventoryItem(0xB, -0x8000);
				if (D_80031424[12] && ((currentLevel != LEVEL_GREECE) || (D_80052B34->typeIndex != VEHICLE_GREECE_MK_I_CROCODILE))) {
					AddInventoryItem(0xC, -0x8000);
				}

				if ((currentLevel == LEVEL_GREECE) && (D_80052B34->typeIndex == VEHICLE_GREECE_HOWITZER) && !func_8000726C_7E6C(1)) {
					aAmmunition[11] = 0;
				}
			}
			func_8013A1CC_14917C();
			func_8013958C_14853C();
		} else {
			// Mod: keep the weapon Adam had selected
			func_80139D58_148D08();
			ModSelectHudWeaponItem(weaponSlots[inventorySelect]);
		}
	}
	func_8013B004_149FB4();
	D_801601DC = 0;
	D_801601E4 = 0;
}

// US func_8013994C_1488FC (src: GUESS, high)
// EU func_8013997C_14945C
s16 GetHudWeaponAmmo(u8 arg0) {
	return aAmmunition[weaponSlots[hudWeaponItems[arg0].weaponSlot]];
}

// Mod (Superhero): a level starting afresh (every way it can: a new game, the next level, a replay) gives Adam the
// flamethrower with MOD_FLAMETHROWER_START_AMMO. Its item id is the highest, so the first empty slot keeps weaponSlots
// in order.
static void ModGiveStartingFlamethrower(void) {
	s32 i;

	for (i = 0; i < WEAPON_SLOT_COUNT; i++) {
		if (weaponSlots[i] == MOD_FLAMETHROWER_ITEM) {
			break;
		}
		if (weaponSlots[i] == 0) {
			weaponSlots[i] = MOD_FLAMETHROWER_ITEM;
			break;
		}
	}
	if (aAmmunition[MOD_FLAMETHROWER_ITEM] < MOD_FLAMETHROWER_START_AMMO) {
		aAmmunition[MOD_FLAMETHROWER_ITEM] = MOD_FLAMETHROWER_START_AMMO;
	}
}

// Initialize ammunition? guess_initInventory ?
// US func_80139984_148934 (src: GUESS, medium)
void InitAmmunition(void) {
	if (beaconsDeployed == 0) {
		aAmmunition[0] = 0;
		aAmmunition[1] = 0;
		aAmmunition[2] = -0x8000;
		aAmmunition[3] = 0;
		aAmmunition[4] = 0;
		aAmmunition[5] = 0;
		aAmmunition[6] = 0;
		aAmmunition[7] = 0;
		aAmmunition[8] = -0x8000;
		aAmmunition[9] = 0;
		aAmmunition[10] = 0;
		aAmmunition[11] = -0x8000;
		aAmmunition[12] = -0x8000;
		aAmmunition[13] = -0x8000;
		aAmmunition[14] = 0;
		aAmmunition[16] = 0;
		aAmmunition[17] = 0;
		aAmmunition[15] = 0;
		aAmmunition[18] = 0;
		aAmmunition[19] = 0;
		if (gameInfoFlags & D_80052ACD_FLAG_SUPERHERO_MODE) {
			ModGiveStartingFlamethrower(); // Mod (Superhero)
		}
	} else {
		aAmmunition[2] = -0x8000;
		aAmmunition[8] = -0x8000;
		aAmmunition[11] = -0x8000;
		aAmmunition[12] = -0x8000;
		aAmmunition[13] = -0x8000;
	}
	if (currentLevel == LEVEL_COMET) { // if reloading a save in comet, give tons of ammo...
		AddInventoryItem(3, 0xA); // 10 shotgun ammo
		AddInventoryItem(5, 0x64); // 100 machine gun
		AddInventoryItem(6, 5); // 5 rockets
		if (gameInfoFlags & 0x10) { // not sure what sets this flag but would give various alpha1 ammo
			func_800A8E18_B7DC8(0x15);
			func_800A8E18_B7DC8(0x15);
			func_800A8E18_B7DC8(0x19);
			func_800A8E18_B7DC8(0x19);
			func_800A8E18_B7DC8(0x17);
			func_800A8E18_B7DC8(0x18);
		}
	}
	// Mod (Superhero): give the special weapon to saves made when there was no slot left for it
	if ((gameInfoFlags & D_80052ACD_FLAG_SUPERHERO_MODE) && (currentLevel != LEVEL_COMET) && (D_8004DC5C >= 3) &&
		(weaponSlots[SAVED_WEAPON_SLOT_COUNT - 1] != 0) && (weaponSlots[SAVED_WEAPON_SLOT_COUNT] == 0) &&
		(func_801393A0_148350(ITEM_SPECIAL_WEAPON) == 0)) {
		AddInventoryItem(ITEM_SPECIAL_WEAPON, 0x32);
	}
	if (gameInfoFlags & D_80052ACD_FLAG_CHEAT_SNUFFLE) {
		D_80031424[2] = 0xD;
		D_80031424[3] = 0xF;
		D_80031424[4] = 0xB;
		D_80031424[5] = 0x6D;
		D_80031424[6] = 0x66;
		D_80031424[9] = 0x1D;
	} else {
		ModApplyCrystalWeapons(); // Mod: items 2-6, the normal weapons unless Superhero weapon crystals upgrade them
		D_80031424[9] = 0x14;
	}
}

void func_80139B34_148AE4(void) {
	s32 temp_v1;
	
	D_801601E4 = 0;
	D_801601E0 = 0;
	D_801601DC = 0;
	D_801601D8 = -1;
	temp_v1 = 1;
	vehicleTypes[0].weapon1 = temp_v1;
	D_801601D0 = 0;
	inventorySelect = 0;
	weaponSelect = temp_v1;
	D_801601E8 = 0;
	switch (currentLevel) {
	default:
		D_80031424[10] = 0;
		return;
	case LEVEL_GREECE:
		D_80031424[10] = 0x5E;
		return;
	case LEVEL_JAVA:
		D_80031424[10] = 0x5B;
		return;
	case LEVEL_AMERICA:
		D_80031424[10] = 0x5A;
		return;
	case LEVEL_SIBERIA:
		D_80031424[10] = 0x5C;
		return;
	}
}

void func_80139BF8_148BA8(void)
{
	s32 i;

	D_801601CC = 0;
	for (i = 0; i < WEAPON_SLOT_COUNT; i++)
	{
		if (weaponSlots[i] >= 2)
		{
			hudWeaponItems[D_801601CC].weaponSlot = i;
			D_801601CC++;
		}
	}
}

// Vehicle weapon UI related?
void func_80139D58_148D08(void)
{
	s32 i;

	D_801601CC = 0;
	if (D_80052B34->typeIndex == VEHICLE_ALPHA_I)
	{
		for (i = 0; i < WEAPON_SLOT_COUNT; i++)
		{
			if (weaponSlots[i] >= 0xD)
			{
				hudWeaponItems[D_801601CC].weaponSlot = i;
				D_801601CC++;
			}
		}
	}
	if (vehicleTypes[D_80052B34->typeIndex].typeFlags & 0x04000000)
	{
		for (i = 0; i < WEAPON_SLOT_COUNT; i++)
		{
			// Mod: the flamethrower too
			if (((weaponSlots[i] >= 2) && (weaponSlots[i] < 6)) || (weaponSlots[i] == MOD_FLAMETHROWER_ITEM))
			{
				hudWeaponItems[D_801601CC].weaponSlot = i;
				D_801601CC++;
			}
		}
	}
	else
	{
		for (i = 0; i < WEAPON_SLOT_COUNT; i++)
		{
			if ((weaponSlots[i] == 0xB) || (weaponSlots[i] == 0xC))
			{
				hudWeaponItems[D_801601CC].weaponSlot = i;
				D_801601CC++;
			}
		}
	}
}

void func_8013A1CC_14917C(void) {
	if (D_80052B34->typeIndex == VEHICLE_ADAM) {
		func_80139BF8_148BA8();
	} else {
		func_80139D58_148D08();
	}
	func_8013B004_149FB4();
}

void func_8013A218_1491C8(s16 arg0, s16 arg1, u8 arg2)
{
	gDPLoadTextureBlock_4b(displayListCursor++, K0_TO_PHYS(&D_1009C70[arg2 << 7]), G_IM_FMT_I, 16, 16, 0, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, 5, 5, G_TX_NOLOD, G_TX_NOLOD);
	gDPPipeSync(displayListCursor++);

	gSPTextureRectangle(displayListCursor++, MAX((s16)(arg0 << 2), 0), MAX((s16)(arg1 * 4), 0),
						MAX((s16)((arg0 + 8) << 2), 0), MAX((s16)((arg1 + 8) << 2), 0), G_TX_RENDERTILE,
						-(((s16)(arg0 << 2) < 0) ? MIN((((s16)(arg0 << 2) << 11) >> 7), 0) : 0),
						-(((arg1 * 4) < 0) ? MIN((((s16)(arg1 * 4)) << 11) >> 7, 0) : 0),
						0x0800, 0x0800);
	gDPPipeSync(displayListCursor++);
}

void func_8013A4C8_149478(s16 arg0, s16 arg1)
{
	u8 hundreds;
	u8 tens;
	u8 ones;

	if (arg0 == -0x8000)
	{
		hundreds = 14;
		tens = 14;
		ones = 14;
	}
	else
	{
		hundreds = arg0 / 100;
		arg0 -= hundreds * 100;
		tens = arg0 / 10;
		arg0 -= tens * 10;
		ones = arg0;
	}

	func_8013A218_1491C8(0x2C - D_8014F1FA, arg1 + 4, hundreds);
	func_8013A218_1491C8(0x33 - D_8014F1FA, arg1 + 4, tens);
	func_8013A218_1491C8(0x3A - D_8014F1FA, arg1 + 4, ones);
}

void func_8013A630_1495E0(void) {
	gDPPipeSync(displayListCursor++);
	gDPSetCycleType(displayListCursor++, G_CYC_1CYCLE);
	gSPClearGeometryMode(displayListCursor++, G_ZBUFFER | G_TEXTURE_ENABLE | G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD | G_SHADING_SMOOTH | G_CLIPPING | 0xFF60CDF8);
	gSPTexture(displayListCursor++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
	gDPSetTextureFilter(displayListCursor++, G_TF_BILERP);
	gDPSetColorDither(displayListCursor++, G_CD_MAGICSQ);
	gDPSetTexturePersp(displayListCursor++, G_TP_NONE);
	gDPSetRenderMode(displayListCursor++, G_RM_ZB_XLU_SURF, G_RM_ZB_XLU_SURF2);
	gDPSetTextureLUT(displayListCursor++, G_TT_NONE);
	gSPSetGeometryMode(displayListCursor++, G_SHADE);
}

void func_8013A764_149714(u8 arg0)
{
	s16 ammo;
	s16 yPos;
	u8 state;
	u8 padding[4];
	s16 clipX;
	s16 clipY;
	s32 textureIndex;
	if (D_8014F1FA >= 0x51)
	{
		return;
	}
	ammo = GetHudWeaponAmmo(arg0);
	func_8013A630_1495E0();
	if (ammo == 0)
	{
		state = 0;
	}
	else if (D_801601D0 == arg0)
	{
		state = 1;
	}
	else
	{
		state = 2;
	}
	if ((state == 1) && ModIsItemUpgraded(weaponSlots[hudWeaponItems[arg0].weaponSlot]))
	{
		gDPSetPrimColor(displayListCursor++, 0, 0, 0x00, 0xFF, 0x00, hudWeaponItems[arg0].opacity); // Mod (Superhero): bright green
	}
	else
	{
		gDPSetPrimColor(displayListCursor++, 0, 0, D_80140D68_14FD18[state][0], D_80140D68_14FD18[state][1], D_80140D68_14FD18[state][2], hudWeaponItems[arg0].opacity);
	}
	gDPLoadTLUT_pal256(displayListCursor++, D_80260500);
	gDPPipeSync(displayListCursor++);
	gDPSetCombineLERP(displayListCursor++, PRIMITIVE, 0, TEXEL0, 0, 0, 0, 0, PRIMITIVE, PRIMITIVE, 0, TEXEL0, 0, 0, 0, 0, PRIMITIVE);
	textureIndex = D_80031474[weaponSlots[hudWeaponItems[arg0].weaponSlot]];
	gDPLoadTextureBlock(displayListCursor++, ((u32)(&D_8025CCC0[textureIndex * 0x240])) & 0x1FFFFFFF, 2, G_IM_SIZ_8b, 24, 24, 0, 0x1 | 0x2, 0x1 | 0x2, 0, 0, 0, 0);
	gDPPipeSync(displayListCursor++);
	if (D_801601D0 != arg0)
	{
		gSPTextureRectangle(displayListCursor++, (0x1B - D_8014F1FA) << 2, (hudWeaponItems[arg0].yPosition + 2) << 2, (0x29 - D_8014F1FA) << 2, (hudWeaponItems[arg0].yPosition + 0x10) << 2, 0, 0, 0, 0x06DB, 0x06DB);
		yPos = hudWeaponItems[arg0].yPosition + 1;
	}
	else
	{
		gSPTextureRectangle(displayListCursor++, (0x15 - D_8014F1FA) << 2, (hudWeaponItems[arg0].yPosition + 3) << 2, (0x27 - D_8014F1FA) << 2, (hudWeaponItems[arg0].yPosition + 0x15) << 2, 0, 0, 0, 0x0555, 0x0555);
		yPos = hudWeaponItems[arg0].yPosition + 4;
	}
	gDPPipeSync(displayListCursor++);
	gDPSetCombineLERP(displayListCursor++, 0, 0, 0, PRIMITIVE, PRIMITIVE, 0, TEXEL0, 0, 0, 0, 0, PRIMITIVE, PRIMITIVE, 0, TEXEL0, 0);
	gDPSetPrimColor(displayListCursor++, 0, 0, D_80140D74_14FD24[state][0], D_80140D74_14FD24[state][1], D_80140D74_14FD24[state][2], hudWeaponItems[arg0].opacity);
	gDPPipeSync(displayListCursor++);
	clipX = 0;
	clipY = 0;
	gDPLoadTextureBlock_4b(displayListCursor++, ((u32)D_100ADF0) & 0x1FFFFFFF, 4, 32, 16, 0, 0x2, 0x2, 0, 0, 0, 0);
	gDPPipeSync(displayListCursor++);
	gSPTextureRectangle(displayListCursor++, MAX((s16)((0x27 - D_8014F1FA) * 4), 0), MAX((s16)(yPos * 4), 0), MAX((s16)((0x47 - D_8014F1FA) << 2), clipX), MAX((s16)((yPos + 0x10) << 2), clipY), 0, -((((s16)((0x27 - D_8014F1FA) * 4)) < 0) ? (MIN((((s16)((0x27 - D_8014F1FA) * 4)) << 10) >> 7, 0)) : (0)), -(((yPos * 4) < 0) ? (MIN((((s16)(yPos * 4)) << 10) >> 7, 0)) : (0)), 0x400, 0x400);
	gDPPipeSync(displayListCursor++);
	if (state == 1)
	{
		gDPSetPrimColor(displayListCursor++, 0, 0, 0xFF, 0xFF, 0xFF, hudWeaponItems[arg0].opacity);
	}
	func_8013A4C8_149478(ammo, yPos);
}

// US func_8013AF58_149F08 (src: GUESS, medium)
// EU func_8013AF88_14AA68
void DrawHudWeapons(void) {
	u8 i;

	if (cullDisabled != 3) {
		func_8013A630_1495E0();
		if ((D_801601DC == 0) && (D_801601CC > 0)) {
			func_8013A764_149714((u8)D_801601D0);
			return;
		}
		for (i = 0; i < D_801601CC; i++) {
			func_8013A764_149714(i);
		}
	}
}

void func_8013B004_149FB4(void) {
	inventorySelect = hudWeaponItems[D_801601D0].weaponSlot;
	func_801390F4_1480A4(weaponSlots[inventorySelect]);
}

void func_8013B054_14A004(void) {
	u8 item;

	if (D_80048188 != 0) {
		return;
	}

	if (D_80052B34 == D_8013FD78_14ED28) {
		D_801601D8 = ((u8 *)D_80140D10_14FCC0.values)[vehicleTypes[D_80052B34->typeIndex].weapon1 + 7];
	} else {
		D_801601D8 = vehicleTypes[D_80052B34->typeIndex].weapon1 + 0x18;
	}
	item = weaponSlots[inventorySelect];
	// Mod (Superhero): weapons upgraded by crystals have names of their own, in English only
	if (ModIsItemUpgraded(item)) {
		D_801601D8 = (item == MOD_FLAMETHROWER_ITEM) ? MOD_MESSAGE_INCINERATOR
			: sModWeaponUpgrades[item - MOD_FIRST_UPGRADED_ITEM].message;
		return;
	}
	// The Snuffle cheat's weapons go by the names of the ones they replaced
	if ((ModGetWeaponCrystals() > 0) && (item >= MOD_FIRST_UPGRADED_ITEM) && (item <= MOD_LAST_UPGRADED_ITEM)) {
		D_801601D8 = sModWeaponUpgrades[item - MOD_FIRST_UPGRADED_ITEM].baseWeapon + 0x18;
	}
	if (vehicleTypes[D_80052B34->typeIndex].weapon1 == MOD_FLAMETHROWER_WEAPON) {
		D_801601D8 = MOD_MESSAGE_FLAMETHROWER; // Mod: weapon + 0x18 would be the "Dundee Cheat" message
		return;
	}

	if (languageIndex == 0) {
		return;
	}

	switch (D_801601D8) {
		case 0x19:
			D_801601D8 = 0xD8;
			if (languageIndex == 2) {
				D_801601D8 += 0xC;
			}
			return;
		case 0x1A:
			D_801601D8 = 0xD9;
			if (languageIndex == 2) {
				D_801601D8 += 0xC;
			}
			return;
		case 0x1B:
			D_801601D8 = 0xDA;
			if (languageIndex == 2) {
				D_801601D8 += 0xC;
			}
			return;
		case 0x2C:
			D_801601D8 = 0xDF;
			if (languageIndex == 2) {
				D_801601D8 += 0xC;
			}
			return;
		case 0x67:
			D_801601D8 = 0xDE;
			if (languageIndex == 2) {
				D_801601D8 += 0xC;
			}
			return;
		case 0x63:
			D_801601D8 = 0xDD;
			if (languageIndex == 2) {
				D_801601D8 += 0xC;
			}
			return;
		case 0x1C:
			D_801601D8 = 0xDB;
			if (languageIndex == 2) {
				D_801601D8 += 0xC;
			}
			return;
		case 0x41:
			D_801601D8 = 0xDC;
			if (languageIndex == 2) {
				D_801601D8 += 0xC;
			}
			return;
		case 0x76:
			D_801601D8 = 0xE0;
			if (languageIndex == 2) {
				D_801601D8 += 0xC;
			}
			return;
		case 0x73:
			D_801601D8 = 0xE1;
			if (languageIndex == 2) {
				D_801601D8 += 0xC;
			}
			return;
		case 0x72:
			D_801601D8 = 0xE2;
			if (languageIndex == 2) {
				D_801601D8 += 0xC;
			}
			return;
		case 0x74:
			D_801601D8 = 0xE3;
			if (languageIndex == 2) {
				D_801601D8 += 0xC;
			}
			return;
		default:
			return;
	}
}

// US func_8013B298_14A248 (src: GUESS, high)
// EU func_8013B2C8_14ADA8
void SelectPreviousWeapon(void) {
	s32 old_value;

	old_value = D_801601D0;
	if (D_801601CC != 0) {
		if (D_801601D0 == 0) {
			D_801601D0 = D_801601CC - 1;
		} else {
			D_801601D0 -= 1;
		}
		func_8013B004_149FB4();
		if (old_value != D_801601D0) {
			func_8013B054_14A004();
		}
	}
}

// US func_8013B30C_14A2BC (src: GUESS, high)
// EU func_8013B33C_14AE1C
void SelectNextWeapon(void) {
	s32 old_value;

	old_value = D_801601D0;
	if (D_801601CC != 0) {
		if (!(D_801601D0 < (D_801601CC - 1))) {
			D_801601D0 = 0;
		} else {
			D_801601D0 += 1;
		}
		func_8013B004_149FB4();
		if (old_value != D_801601D0) {
			func_8013B054_14A004();
		}
	}
}

void func_8013B384_14A334(void) {
	s16 temp_v0;
	s16 temp_a1;
	s16 var_a2;
	s16 var_a3;
	s8 var_t1;

	temp_v0 = (s16)((D_801601CC - D_801601D0) * 0x12 - 0x12);
	temp_a1 = (s16)(temp_v0 / 6);
	var_a2 = 0xAF;
	if (currentLevel == LEVEL_COMET) {
		var_a2 = 0xC3;
	}
	var_a3 = (s16)(((s16)var_a2 + temp_v0) - (temp_a1 * D_801601E4) - 4);
	var_t1 = (s8)(D_801601CC - 1);
	if (var_t1 >= 0) {
		do {
			if (var_t1 == D_801601D0) {
				var_a3 = (s16)(var_a3 - 0x18);
				hudWeaponItems[var_t1].opacity = 0xFF;
			} else {
				var_a3 = (s16)(var_a3 - 0x12);
				hudWeaponItems[var_t1].opacity = (u8)(D_801601E4 * 0x26);
			}
			hudWeaponItems[var_t1].yPosition = var_a3;
			var_t1 -= 1;
		} while (var_t1 >= 0);
	}
}

// US func_8013B480_14A430 (src: GUESS, medium)
// EU func_8013B4B0_14AF90
int CanCurrentVehicleUseWeapon(s16 arg0)
{
	u8 type;
	if (arg0 == 1)
	{
		return 0;
	}
	type = D_80052B34->typeIndex;
	if (type == VEHICLE_ADAM)
	{
		return arg0 < 0xB || arg0 == MOD_FLAMETHROWER_ITEM; // Mod: Adam can use the flamethrower
	}
	if (type == VEHICLE_ALPHA_I)
	{
		return arg0 >= 0xD && arg0 < 0x14 && arg0 != MOD_FLAMETHROWER_ITEM; // Mod: it isn't an Alpha I weapon
	}
	else if (vehicleTypes[type].typeFlags & 0x04000000)
	{
		return arg0 < 6 || arg0 == 0xB || arg0 == MOD_FLAMETHROWER_ITEM; // Mod: the flamethrower too
	}
	else
	{
		return arg0 == 0xB || arg0 == 0xC;
	}
}

// US func_8013B534_14A4E4 (src: GUESS, high)
// EU func_8013B564_14B044
s32 IsSelectedWeaponValid(void) {
	s32 temp_v0;
	u8 temp_v1;

	temp_v0 = GetHudWeaponAmmo((u8)D_801601D0);
	inventorySelect = hudWeaponItems[D_801601D0].weaponSlot;
	if (D_801601D0 < D_801601CC) {
		temp_v1 = weaponSlots[inventorySelect];
		if ((temp_v1 != 0) && (temp_v0 != 0) && (CanCurrentVehicleUseWeapon((s16) temp_v1) != 0)) {
			return 1;
		}
	}
	return 0;
}

// US func_8013B5E4_14A594 (src: GUESS, high)
// EU func_8013B614_14B0F4
s32 EnsureSelectedWeaponValid(s32 arg0) {
	if (IsSelectedWeaponValid() != 0) {
		return 1;
	}

	if (D_801601D0 == 0) {
		vehicleTypes[D_80052B34->typeIndex].weapon1 = 0;
		return 1;
	}

	if (arg0 == 0) {
		SelectPreviousWeapon();
	} else {
		SelectNextWeapon();
	}

	EnsureSelectedWeaponValid(arg0);
	return 0;
}

// guess_doWeaponChange
// US func_8013B688_14A638 (src: GUESS, high)
// EU func_8013B6B8_14B198
void UpdateWeaponSelection(void) {
	VehicleInstance* temp_v0;

	temp_v0 = D_80052B34;
	if ((temp_v0->typeIndex == VEHICLE_ADAM)
		&& ((temp_v0->flags & 0x1000)
			|| ((temp_v0->flags & VEHICLE_FLAG_AIRBORNE) && ((D_80159320 << 8) >= 0)))) {
		D_801601DC = 0;
		D_801601E4 = 0;
		func_8013B384_14A334();
		return;
	}

	GetHudWeaponAmmo((u8)D_801601D0);
	func_8013A1CC_14917C();

	if (EnsureSelectedWeaponValid(0) == 0) {
		if ((D_801601DC == 0) || (D_801601DC == 1)) {
			D_801601DC = 2;
		}
	} else {
		if (isButtonNewlyPressed(0, 0x800) != 0) {
			if (D_801601DC == 3) {
				SelectPreviousWeapon();
				EnsureSelectedWeaponValid(0);
				D_801601E0 = 0x23;
			} else {
				D_801601DC = 2;
			}
		}

		if (isButtonNewlyPressed(0, 0x400) != 0) {
			if (D_801601DC == 3) {
				SelectNextWeapon();
				EnsureSelectedWeaponValid(1);
				D_801601E0 = 0x23;
			} else {
				D_801601DC = 2;
			}
		}
	}

	if (D_801601DC == 2) {
		if (D_801601E4 == 6) {
			D_801601DC = 3;
			D_801601E0 = 0x23;
		} else {
			D_801601E4 += 1;
		}
	} else if (D_801601DC == 1) {
		if (D_801601E4 == 0) {
			D_801601DC = 0;
		} else {
			D_801601E4 -= 1;
		}
	} else if (D_801601DC == 3) {
		if (D_801601E0 == 0) {
			D_801601DC = 1;
			if (D_801601D8 != -1) {
				QueueMessage(D_801601D8);
				D_801601D8 = -1;
			}
		} else {
			D_801601E0 -= 1;
		}
	}

	func_8013B384_14A334();
}

s32 func_8013B8C8_14A878(void) {
	if (D_801601DC == 0) {
		return 0;
	}
	return 1;
}
