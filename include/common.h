#ifndef COMMON_H
#define COMMON_H

#define ABS(x) ((x)<0 ? -(x) : (x))
#define BH_ABS(x) (-(x)<(x) ? (x) : -(x))
#define ABSF(x) ((x)<0.0f ? -(x) : (x))
#define ABSD(x) ((x)<0.0 ? -(x) : (x))

// opposite of ABS
#define NABS(x) ((x)>0 ? -(x) : (x))
#define BH_NABS(x) ((x)<(-x) ? (x) : -(x))

#define SIGNUM(x) ((x)<0 ? -1 : 1)
#define SIGNUMF(x) ((x)<0.0f ? -1 : 1)

#define SQ(x) ((x)*(x))

#define MAX_INT                0x7FFFFFFF
#define MAX_SHORT              0x7FFF

#define ARRAY_COUNT(arr) (s32)(sizeof(arr) / sizeof(arr[0]))

typedef u8 Addr[];

#ifdef VERSION_US
#include "common.us.h"
#endif

#ifdef VERSION_EU
#include "common.eu.h"
#endif

#define CONTROLLER_ONE 0
#define CONTROLLER_TWO 1
#define CONTROLLER_THREE 2
#define CONTROLLER_FOUR 3

#define BUTTON_NONE 0
#define BUTTON_D_RIGHT 0x0100
#define BUTTON_D_LEFT 0x0200
#define BUTTON_D_DOWN 0x0400
#define BUTTON_D_UP 0x0800
#define BUTTON_START 0x1000
#define BUTTON_Z 0x2000
#define BUTTON_B 0x4000
#define BUTTON_A 0x8000
#define BUTTON_C_RIGHT 0x0001
#define BUTTON_C_LEFT 0x0002
#define BUTTON_C_DOWN 0x0004
#define BUTTON_C_UP 0x0008
#define BUTTON_R 0x0010
#define BUTTON_L 0x0020

// Values for gameplayMode
#define GAMEPLAY_MODE_LEVEL_MAP 0 // Actually something else?
#define GAMEPLAY_MODE_NORMAL 1 // Normal gameplay
#define GAMEPLAY_MODE_PAUSE_MENU 2 // pause menu
#define GAMEPLAY_MODE_LEVEL_START_CUTSCENE 3 // AI - the cutscene that opens a level: func_800EFEB4_FEE64 enters this mode when called with arg2 != 0 (seen at the Greece start and again after a respawn)
#define GAMEPLAY_MODE_SAVE_BEACON 4 // Beacon UI (US GAMEPLAY_MODE_UNK4) (src: GUESS, medium)
#define GAMEPLAY_MODE_UNK5 5
#define GAMEPLAY_MODE_INSIDE 6 // AI - inside a building, held from entry to exit
#define GAMEPLAY_MODE_LOADING_LEVEL 7 // AI - set by LoadAndPlayLevels while the level loads (seen between FRONTEND and LEVEL_START_CUTSCENE)
#define GAMEPLAY_MODE_UNK8 8 // AI - set by the gameplay loop (101840.c) when D_80050AD4 is 0xC, as it sets LEVEL_MAP for 3 and INVENTORY for 0xD (pause-menu items); no store of 0xC was found, so this may be unreachable (read)
#define GAMEPLAY_MODE_DIALOGUE 9 // Talking to NPC/Signpost/Daisy
#define GAMEPLAY_MODE_END_OF_LEVEL 0xA // Show score screens
#define GAMEPLAY_MODE_UNKB 0xB // Beacon launch cutscene/Shield gen destroyed cutscene
#define GAMEPLAY_MODE_LEVEL_ENDING 0xC // AI - the level-ending sequence, about 300 frames: entered a few frames after the player hit points reach 0 (seen when drowning, in two runs), and when the attract demo ends; then LEVEL_ENDED. A boss kill or a quit may share it (not checked)
#define GAMEPLAY_MODE_FRONTEND 0xD // AI - the whole frontend sequence (intro to file select)
#define GAMEPLAY_MODE_UNKE 0xE
#define GAMEPLAY_MODE_LEVEL_ENDED 0xF // AI - set when the main loop has ended; followed LEVEL_ENDING in both observed deaths, then the level reloads
#define GAMEPLAY_MODE_INVENTORY 0x10

// Values for currentLevel
#define LEVEL_GREECE 1
#define LEVEL_JAVA 2
#define LEVEL_AMERICA 3
#define LEVEL_SIBERIA 4
#define LEVEL_COMET 5

// Values for D_80052ACA (game phase)
#define NORMAL_GAMEPLAY 0 // Set by the level/gameplay transition driver.
#define GAME_PHASE_UNKNOWN 1
#define GAME_PHASE_BOSS 2 // Boss encounter / boss phase
#define GAME_PHASE_FRONTEND 3 // Frontend / menus
#define GAME_PHASE_BETWEEN_LEVELS 4 // Between-level transition
#define GAME_PHASE_LEVEL_LOADING 5
#define GAME_PHASE_MOVIE_PLAYBACK 6 // Movie playback

// Values for VehicleInstance->typeIndex
#define VEHICLE_ADAM 0
#define VEHICLE_ALPHA_I 0x13

// The debug bump check uses this slot regardless of the active level.
#define VEHICLE_DEBUG_BUMP_TYPE_SLOT_7 7

#define VEHICLE_GREECE_SAPWORTH_CAMEL 2
#define VEHICLE_GREECE_SAPWORTH_TRAINER 3
#define VEHICLE_GREECE_CRUISER 4
#define VEHICLE_GREECE_FIRE_ENGINE 5
#define VEHICLE_GREECE_HOWITZER 6
#define VEHICLE_GREECE_PANZERKAMPFWAGEN 7
#define VEHICLE_GREECE_MK_I_CROCODILE 8
#define VEHICLE_GREECE_TRANSPORT_TRUCK 0xC
#define VEHICLE_GREECE_LIFEBOAT 0x10
#define VEHICLE_GREECE_TRAINING_TARGET 0x11
#define VEHICLE_GREECE_SAPWORTH_CAMEL_STATIC 0x12

#define VEHICLE_JAVA_ACK_ACK 1
#define VEHICLE_JAVA_AIRBOAT 2
#define VEHICLE_JAVA_CABLE_CAR 5
#define VEHICLE_JAVA_GYROCOPTER 6
#define VEHICLE_JAVA_HOWITZER 7
#define VEHICLE_JAVA_JAGDPANTHER 8
#define VEHICLE_JAVA_TIGER 0xE
#define VEHICLE_JAVA_LIFEBOAT 0x10
#define VEHICLE_JAVA_ZERO_STATIC 0x12

#define VEHICLE_AMERICA_SAND_MINX 1
#define VEHICLE_AMERICA_MONSTER_BUG 2
#define VEHICLE_AMERICA_MR_LOLLY 3
#define VEHICLE_AMERICA_DUSTY 5
#define VEHICLE_AMERICA_HUEY 7
#define VEHICLE_AMERICA_HUGHS_500 8
#define VEHICLE_AMERICA_MILLER_J3P 0xA
#define VEHICLE_AMERICA_ALIEN_TANK 0xD
#define VEHICLE_AMERICA_RGM_PATON 0xE
#define VEHICLE_AMERICA_UFO 0x11

#define VEHICLE_SIBERIA_APC 1
#define VEHICLE_SIBERIA_DOZER 2
#define VEHICLE_SIBERIA_UNUSED 3
#define VEHICLE_SIBERIA_HANGMAN_B 5
#define VEHICLE_SIBERIA_COMBINE 6
#define VEHICLE_SIBERIA_MK3_HALO 9
#define VEHICLE_SIBERIA_SKORPION_RAV 0xC
#define VEHICLE_SIBERIA_SCUD_LAUNCHER 0xD
#define VEHICLE_SIBERIA_SCUD_MISSILE 0xE
#define VEHICLE_SIBERIA_PROTO_RNV 0xF
#define VEHICLE_SIBERIA_FUELSKI 0x10
#define VEHICLE_SIBERIA_LOCOMOV 0x11
#define VEHICLE_SIBERIA_FREIGHT 0x12

// Values for AlienInstance->typeIndex
#define ALIEN_NULL 0
#define ALIEN_HUMAN 1
#define ALIEN_HCU 2
#define ALIEN_FIRST_COMBAT_TYPE 3
#define ALIEN_SCOUT 3
#define ALIEN_BLACK_ADAM 0x12
#define ALIEN_MUTANT 0x16
#define ALIEN_GUN_EMPLACEMENT 0x17
#define ALIEN_SHIELD_GENERATOR 0x18
#define ALIEN_DRONE_KING 0x19
#define ALIEN_PROCESSOR 0x1A
#define ALIEN_BOSS 0x1B
#define ALIEN_MENTAL_HCU 0x20
#define ALIEN_FIRST_EXTENDED_TYPE 0x21

/* Mod: was 7; the flamethrower takes one, and with 7 a full set of weapons left no room for the special weapon.
 * The save format has 7 of them together and the last on its own (see docs/save-format.md). */
#define WEAPON_SLOT_COUNT 8
#define SAVED_WEAPON_SLOT_COUNT 7

/* Mod: the flamethrower, a weapon for use on foot and in vehicles the pistol works in, that Adam starts each level with in Superhero mode */
#define MOD_FLAMETHROWER_ITEM 0x12 // its inventory item id (weaponSlots); also its aAmmunition index
#define MOD_FLAMETHROWER_WEAPON 0x71 // its weaponTable entry
#define MOD_WEAK_LIGHTNING_WEAPON 0x72 // weaponTable entry after it, for new alien types
#define MOD_PLASMA_SHOTGUN_WEAPON 0x73 // weaponTable entry after that: the shotgun upgraded by weapon crystals (Superhero)
#define MOD_WEAK_DISRUPTOR_WEAPON 0x74 // weaponTable entry after that: the Disruptor (0x5C) with 200 damage, for new alien types
#define MOD_BLOOD_WEAPON 0x75 // weaponTable entry after that: the Bloodbug's hose of boiling blood
// weaponTable entries after that: weapons upgraded by weapon crystals (Superhero), each with twice the damage of the original
#define MOD_PISTOL_LASER_WEAPON 0x76 // looks like the wee laser (0xD)
#define MOD_RIFLE_LASER_WEAPON 0x77 // looks like the huge laser (0x10)
#define MOD_MONOPEDE_MACHINE_GUN_WEAPON 0x78 // looks like the Monopede's gun (0x70)
// weaponTable entries after that: weapons for Siberia's new aliens, each its own mix of effects that other weapons have (1312D0.c)
#define MOD_FIREWORK_WEAPON 0x79 // Rocket Scorpion: a small rocket that sheds sparks and bursts like a firework
#define MOD_PLASMA_ROCKET_WEAPON 0x7A // Rocket Scorpion: a small rocket inside a green photon glow
#define MOD_FROST_SPINNER_WEAPON 0x7B // Frost Warrior: the triple spinner in the colours of ice
#define MOD_ICE_COMET_WEAPON 0x7C // Frost Warrior: a pale laser bolt with a white photon glow at its head
#define MOD_MAGMA_BALL_WEAPON 0x7D // Crab Brute: a ball of fire that bends towards the player and sets the ground alight
#define MOD_PLASMA_SHOTGUN_PELLETS 20 // rays per shot
#define MOD_FLAMETHROWER_ANIM 10 // its weaponSelect value: Adam's firing animation (D_8013E45C_14D40C)
#define MOD_FLAMETHROWER_START_AMMO 100 // ammo at the start of a level
#define MOD_FLAMETHROWER_FUEL_AMMO 100 // ammo added by each fuel pickup
#define MOD_MESSAGE_FLAMETHROWER 0xF2 // its name in the message table (D_800344B0_350B0), shown when it's selected
// names of the weapons that weapon crystals have upgraded (Superhero), after it in the message table
#define MOD_MESSAGE_LASER_PISTOL 0xF3
#define MOD_MESSAGE_PLASMA_SHOTGUN 0xF4
#define MOD_MESSAGE_LASER_RIFLE 0xF5
#define MOD_MESSAGE_GATLING_GUN 0xF6
#define MOD_MESSAGE_HOMING_MISSILES 0xF7
#define MOD_MESSAGE_INCINERATOR 0xF8
#define MOD_FLAMETHROWER_FRAMES_PER_AMMO 3 // it fires every frame the trigger is held; one ammo per this many frames

// Shared alien checks use these slots regardless of the active level.
#define ALIEN_SPECIAL_EXPLOSION_SLOT 0xA
#define ALIEN_HEIGHT_OVERRIDE_SLOT 0xD

#define ALIEN_GREECE_SNIPER 9
#define ALIEN_GREECE_FLEA 0xD
#define ALIEN_GREECE_CRAB_UPPER_LEFT_ARM 0x1D
#define ALIEN_GREECE_CRAB_UPPER_RIGHT_ARM 0x1F
#define ALIEN_GREECE_GUN_FLEA_2 0x22

#define ALIEN_JAVA_WARRIOR1 7
#define ALIEN_JAVA_FLEA 0xD

#define ALIEN_AMERICA_BURROWER_1 8
#define ALIEN_AMERICA_BURROWER_2 9
#define ALIEN_AMERICA_DOOMBOMB 0x24

#define ALIEN_SIBERIA_SHARK 7
#define ALIEN_SIBERIA_BEELZEBUB 0x1B
#define ALIEN_SIBERIA_BEELZEBUB_TAIL 0x1C
#define ALIEN_SIBERIA_CRAB_GUNNER 0x2B // Mod: built from the CrabThug
#define ALIEN_SIBERIA_VAMPIRE 0x2C // Mod: built from Beelzebub's right arm

#define ALIEN_COMET_TOMEGATHERION 0x1B
#define ALIEN_COMET_TOMEGATHERION_RIGHT_ARM_1 0x1D
#define ALIEN_COMET_TOMEGATHERION_LEFT_ARM_1 0x1E
#define ALIEN_COMET_TOMEGATHERION_RIGHT_ARM_2 0x1F
#define ALIEN_COMET_TOMEGATHERION_LEFT_ARM_2 0x22

#endif
