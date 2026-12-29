#include <ultra64.h>
#include <stdarg.h>
#include "common.h"
#include "overlay_gameplay/outside/weaponData.h"
#include "overlay_gameplay/outside/145D70.h"
#include "overlay_gameplay/outside/CFE30.h"

/* IDO always puts an initialised table that holds an address in .data, even when it is const. The original ROM has
 * mapFocusPoints in the overlay .rodata, so this file's .data is linked at that place (linker_section_order: .rodata in
 * bh.us.yaml and bh.eu.yaml). The weapon table comes first: the linker aligns every input section to 16 bytes and
 * mapFocusPoints starts on an 8-byte boundary, so the two must share a section. */

/* weapon entries (written at runtime, so not const) */
WeaponType weaponTable[] =	{
		// Name: none (zero/sentinel entry)
		// Vehicles using: none
		// Aliens using: none
		{ 0 },
		// Name: Pistol
		// Vehicles using: Scud launcher
		// Aliens using: none
		{  1200,    15,     0,    10, 0x02004200,    93,     0,     0,   0,   0,   7,   3,   0,   0 },
		// Name: Shotgun
		// Vehicles using: none
		// Aliens using: none
		{  1200,    35,     0,    15, 0x02004200,    95,     0,     0,   0,   0,  35,  10,   0,   0 },
		// Name: Rifle
		// Vehicles using: none
		// Aliens using: none
		{  3600,    90,     0,    20, 0x02004200,    94,     0,     0,   0,   0,  30,  10,   0,   0 },
		// Name: Machine gun
		// Vehicles using: Hugh's 500, Locomov, Miller J3P, Polokov 3850
		// Aliens using: Daisy
		{  1800,    14,     0,     5, 0x02004200,   130,     0,   180,   0,   0,   2,   0,   0,   0 },
		// Name: 7.62mm GPMG
		// Vehicles using: APC, Bulldog, Gunboat N-64, Panzerkampfwagen
		// Aliens using: Black Adam
		{  1800,    20,     0,     7, 0x00004400,   131,     0,   160,   0,   0,   3,   0,   0,   0 },
		// Name: 12.7mm minigun
		// Vehicles using: Adler DR1, Huey, Mk.3 Halo, Sapworth Camel, Sapworth Trainer, Undefined, Zero
		// Aliens using: none
		{  2400,    35,     0,    12, 0x00004400,   132,     0,   150,   0,   0,   3,   0,   0,   0 },
		// Name: 25mm cannonette
		// Vehicles using: Mk.I Crocodile
		// Aliens using: none
		{  3000,   520,     0,  1000, 0x00000400,    90,     0,     0,   0,   0,  25,  10,   0,   0 },
		// Name: mega tank gun
		// Vehicles using: Ack Ack, Lifeboat
		// Aliens using: none
		{  4200,   256,     0,  1000, 0x00000400,    90,     0,     0,   0,   0,   5,   0,   0,   0 },
		// Name: flak cannon
		// Vehicles using: none
		// Aliens using: none
		{  3000,   200,     0,     1, 0x00000400,    90,     0,     0,   0,   0,  15,  10,   0,   0 },
		// Name: 76.2mm cannon
		// Vehicles using: Jagdpanther, RGM Paton, T-341 'Fist', Tiger
		// Aliens using: none
		{  3000,   300,     0,  1285, 0x00000400,    91,     0,     0,   0,   0,  35,  10,   0,   0 },
		// Name: 155mm howitzer
		// Vehicles using: none
		// Aliens using: none
		{  3600,  4000,   500,  4200, 0x00000400,    92,     0,     0,   0,   0,  45,  10,   0,   0 },
		// Name: 240mm mortar
		// Vehicles using: Trekker ATJ
		// Aliens using: none
		{  3600,   150,   250,     0, 0x01A90800,   100,     0,     0,   0,  50,  10,   0,   1,   0 },
		// Name: wee laser
		// Vehicles using: none
		// Aliens using: Boss3, Mutant, Scout, Sniper, Warrior1, Warrior2
		{  3600,    50,    25,    40, 0x00808400,   116,     0,   150,   0,   0,   5,   0,   0,   0 },
		// Name: laser
		// Vehicles using: none
		// Aliens using: Raptor, Tomegatherion left arm
		{  3600,   200,    75,   100, 0x00808400,   117,     0,   150,   0,   0,  10,   0,   0,   0 },
		// Name: big laser
		// Vehicles using: none
		// Aliens using: Manticore, Mutant
		{  3600,   200,   250,   250, 0x00808400,   118,     0,   150,   0,   0,  12,   0,   0,   0 },
		// Name: huge laser
		// Vehicles using: none
		// Aliens using: Tomegatherion left arm, Tomegatherion visor
		{  3600,   250,   300,   500, 0x00808400,   119,     0,   150,   0,   0,  14,   0,   0,   0 },
		// Name: satellite beam
		// Vehicles using: none
		// Aliens using: none
		{  3600, 30000,  1000,     1, 0x00000500,   107,     0,     0,   0,   0,  82,  15,   0,   0 },
		// Name: 7.62mm GPMG
		// Vehicles using: none
		// Aliens using: none
		{  1800,    60,     0,     7, 0x00205000,   131,     0,     0,   0, 175,   3,   0,   0,   0 },
		// Name: 76.2mm shell
		// Vehicles using: none
		// Aliens using: none
		{  4500,  3000,     0,  1285, 0x00201000,    -1,     0,     0,   0, 135,   3,   0,   4,   0 },
		// Name: Grenades
		// Vehicles using: none
		// Aliens using: none
		{  3000,   250,   400,     1, 0x00280800,   106,     0,     0,   0,  50,  32,   0,   1,   0 },
		// Name: wee slow rocket
		// Vehicles using: none
		// Aliens using: none
		{  7500,   220,   250,   450, 0x01013038,    96,     1,     0,   0,  60,  23,   0,   4,   0 },
		// Name: wee fast rocket
		// Vehicles using: none
		// Aliens using: none
		{  7500,   300,   250,   740, 0x01013038,    98,     1,     0,   0, 150,  17,   0,   4,   0 },
		// Name: big slow rocket
		// Vehicles using: none
		// Aliens using: none
		{  7500,   220,   370,   550, 0x01013048,    97,     1,     0,   0,  60,  29,   0,   4,   0 },
		// Name: big fast rocket
		// Vehicles using: Gyrocopter, P38 Gryphon, Swordfish MTB, Zero
		// Aliens using: none
		{  7500,   400,   400,     0, 0x01013048,    99,     1,     0,   0, 200,  10,   0,   4,   0 },
		// Name: wee bomb
		// Vehicles using: none
		// Aliens using: none
		{  3000,   250,   245,     1, 0x00200800,    -1,     0,     0,   0,   1,  14,   0,   5,   0 },
		// Name: Big bomb
		// Vehicles using: Adler DR1, B25 Eagle
		// Aliens using: none
		{  3600,  5000,   400,     1, 0x00200800,   140,     0,     0,   0,   1,  14,   0,   5,   0 },
		// Name: wee projectile
		// Vehicles using: none
		// Aliens using: none
		{  3000,   255,   245,    10, 0x00200800,    -1,     0,     0,   0, 200,  13,   0,   5,   0 },
		// Name: big projectile
		// Vehicles using: none
		// Aliens using: none
		{  3000,   355,   340,    10, 0x00200800,    -1,     0,     0,   0, 200,  15,   0,   5,   0 },
		// Name: cluster bomb
		// Vehicles using: Howitzer
		// Aliens using: none
		{  3600,   800,   500,   800, 0x01290800,    92,     0,     0,   0,  85,  60,  10,   1,   0 },
		// Name: fire blob
		// Vehicles using: none
		// Aliens using: none
		{  3000,     1,  2000,     1, 0x00240800,    -1,     0,     0,   0,   1,   1,   0,   1,   0 },
		// Name: fire bomb
		// Vehicles using: none
		// Aliens using: none
		{  2100,     1,     0,   530, 0x00290800,    -1,     0,     0,   0,  50,  28,   0,   1,   0 },
		// Name: photon torp R
		// Vehicles using: none
		// Aliens using: BAD, Sentinel
		{  7500,   480,   250,   600, 0x00303061,   120,     0,     0,   0,  50,  29,   0,   3,   0 },
		// Name: photon torp G
		// Vehicles using: none
		// Aliens using: Processor, Warrior3
		{  7500,   200,   100,   250, 0x00303062,   121,     0,     0,   0,  50,  29,   0,   1,   0 },
		// Name: photon torp B
		// Vehicles using: none
		// Aliens using: Processor, Warrior3
		{  7500,   360,   175,   400, 0x00303063,   122,     0,     0,   0,  50,  29,   0,   2,   0 },
		// Name: photon torp W
		// Vehicles using: none
		// Aliens using: none
		{  7500,   640,   350,  1000, 0x00303060,   123,     0,     0,   0,  50,  29,   0,   4,   0 },
		// Name: wee torpedo
		// Vehicles using: Proto-RNV
		// Aliens using: none
		{  3900,   150,   250,    95, 0x00023100,   104,   800,   100,   3,  60,  10,   5,   6,   0 },
		// Name: big torpedo
		// Vehicles using: none
		// Aliens using: none
		{  3900,   280,   370,   135, 0x00023100,   105,   300,   250,   8,  40,  33,  10,   6,   0 },
		// Name: missile I
		// Vehicles using: Skorpion RAV
		// Aliens using: none
		{  9000,   400,   200,   400, 0x40013048,    97,   500,   250,  10, 150,  16,   0,   3,   0 },
		// Name: missile II
		// Vehicles using: Rapier launcher
		// Aliens using: none
		{  9000,   400,   200,   400, 0x40013048,    97,   500,   250,  16, 150,  16,   0,   3,   0 },
		// Name: missile III
		// Vehicles using: Spectre VTOL
		// Aliens using: none
		{ 15000,   200,   200,   200, 0x40013048,    99,     1,   500,  16, 255,   5,   0,   2,   0 },
		// Name: Rocket Launcher
		// Vehicles using: none
		// Aliens using: none
		{  3900,   650,   560,   200, 0x01013048,    99,   400,   250,  19, 110,  15,   0,   2,   0 },
		// Name: alien grenade
		// Vehicles using: none
		// Aliens using: Piranha
		{  1500,   200,   150,     1, 0x01280800,   106,     0,     0,   0,  40,  30,   0,  12,   0 },
		// Name: wee alien bomb
		// Vehicles using: none
		// Aliens using: Bomber
		{  2400,   300,   150,     0, 0x00408500,    -1,     0,     0,   0,   0,  12,   0,   0,   0 },
		// Name: big alien bomb
		// Vehicles using: none
		// Aliens using: none
		{  2400,   600,   300,     0, 0x00408500,    -1,     0,     0,   0,   0,  12,   0,   0,   0 },
		// Name: wee alien rocket
		// Vehicles using: none
		// Aliens using: none
		{  3600,   700,   300,     1, 0x00200800,    -1,     0,     0,   0,   1,  31,   0,  13,   0 },
		// Name: alien rocket
		// Vehicles using: none
		// Aliens using: none
		{ 12000,   170,   150,   740, 0x01213000,    98,     1,     0,   0,  65,  17,   0,  14,   0 },
		// Name: big alien rocket
		// Vehicles using: none
		// Aliens using: Gun enplacement, Processor, Scorpion2
		{ 12000,   240,   200,   550, 0x01213038,    97,     1,     0,   0,  60,  29,   0,  13,   0 },
		// Name: wee alien torpedo
		// Vehicles using: none
		// Aliens using: Crab Boss
		{ 12000,   400,   300,   860, 0x01213048,    99,     1,     0,   0, 100,  19,   0,  15,   0 },
		// Name: big alien torpedo
		// Vehicles using: none
		// Aliens using: Drone Cruiser
		{  3900,    50,   200,   100, 0x00023148,   104,   200,   100,  20,  30,  33,  20,  16,   0 },
		// Name: alien missile I
		// Vehicles using: none
		// Aliens using: none
		{  3900,   100,   250,   200, 0x00023148,   104,   200,   100,  20,  30,  33,  20,  16,   0 },
		// Name: alien missile II
		// Vehicles using: none
		// Aliens using: none
		{  3900,   250,   300,   500, 0x00023100,   105,     1,     0,   0,  40,  33,  20,  14,   0 },
		// Name: wee alien projectile
		// Vehicles using: none
		// Aliens using: none
		{  6000,   800,   300,  1200, 0x01213000,    99,    50,   100,  20, 140,   5,   0,  17,   0 },
		// Name: big alien projectile
		// Vehicles using: none
		// Aliens using: Rhinosaur, Scorpion3
		{  6000,   400,   300,   860, 0x01213048,    99,     1,   100,  20, 100,  18,   0,  17,   0 },
		// Name: 7.62mm GPMG
		// Vehicles using: none
		// Aliens using: none
		{  3000,   380,   150,    10, 0x00200848,    -1,     0,     0,   0,  20,  13,   0,  13,   0 },
		// Name: artillery strike
		// Vehicles using: none
		// Aliens using: none
		{  3000,   600,   300,    10, 0x00200800,    -1,     0,     0,   0,  20,  15,   0,  13,   0 },
		// Name: wee bite
		// Vehicles using: none
		// Aliens using: Hornet, Torabug, Warrior1
		{  2400,    30,     0,     7, 0x00004400,   131,     0,     0,   0, 175,   3,   2,   0,   0 },
		// Name: big bite
		// Vehicles using: none
		// Aliens using: none
		{   300,     1,     1,  1630, 0x00001000,   100,     0,     0,   0,   1,  30,   0,   1,   0 },
		// Name: wee stab
		// Vehicles using: none
		// Aliens using: Drone
		{     1,    60,     0,     1, 0x00000000,    -1,     0,     0,   0,   0,  28,   0,   0,   0 },
		// Name: big stab
		// Vehicles using: none
		// Aliens using: Spyder
		{     1,   400,     0,     1, 0x00000000,    -1,     0,     0,   0,   0,  10,   0,   0,   0 },
		// Name: thump
		// Vehicles using: none
		// Aliens using: none
		{     1,    80,     0,     1, 0x00000000,    -1,     0,     0,   0,   0,  10,   0,   0,   0 },
		// Name: fire breath
		// Vehicles using: none
		// Aliens using: Scorpion1, Snowbeast
		{     1,   125,     0,     1, 0x00000000,    -1,     0,     0,   0,   0,  10,   0,   0,   0 },
		// Name: bee sting
		// Vehicles using: none
		// Aliens using: none
		{     1,  2000,     0,     1, 0x00000000,    -1,     0,     0,   0,   0,   1,   0,   0,   0 },
		// Name: tow-point
		// Vehicles using: none
		// Aliens using: none
		{  1200,   700,     0,     1, 0x00043000,    -1,     0,     0,   0,  50,  60,   0,   0,   0 },
		// Name: big mental HCU
		// Vehicles using: none
		// Aliens using: none
		{     1,   400,     0,     1, 0x00000000,    -1,     0,     0,   0,  50,  60,   0,   0,   0 },
		// Name: mental HCU
		// Vehicles using: none
		// Aliens using: none
		{     1,   120,     0,     1, 0x00000000,    -1,     0,     0,   0,  50,  60,   0,   0,   0 },
		// Name: wee mental HCU
		// Vehicles using: none
		// Aliens using: none
		{     1,   600,     0,     1, 0x00000000,    -1,     0,     0,   0,  50,  60,   0,   0,   0 },
		// Name: doodlebug explosion
		// Vehicles using: none
		// Aliens using: none
		{     1,   300,     0,     1, 0x00000000,    -1,     0,     0,   0,  50,  60,   0,   0,   0 },
		// Name: sidekick pistol
		// Vehicles using: none
		// Aliens using: none
		{     1,   150,     0,     1, 0x00000000,    -1,     0,     0,   0,  50,  60,   0,   0,   0 },
		// Name: Khephra Breath
		// Vehicles using: none
		// Aliens using: none
		{   600,  1000,   300,     1, 0x00240800,    -1,     0,     0,   0,   1,  60,   0,   5,   0 },
		// Name: Kraken Photon
		// Vehicles using: none
		// Aliens using: Human
		{  1200,    15,     0,    10, 0x00004200,    93,     0,     0,   0,   0,   7,   3,   0,   0 },
		// Name: bomb
		// Vehicles using: none
		// Aliens using: Brain blob, Doombomb, Drone King
		{  4500,   120,   100,   450, 0x04000400,   111,     0,     0,   0,   0,  20,   0,   0,   0 },
		// Name: dynamic gun type
		// Vehicles using: none
		// Aliens using: Brain Gun, Cerberus Sphere, ScorpionKing, Shield Generator
		{  4500,   240,   200,   450, 0x04000400,   112,     0,     0,   0,   0,  20,   0,   0,   0 },
		// Name: Chaingun
		// Vehicles using: none
		// Aliens using: none
		{  4500,   500,   200,   450, 0x04000400,   112,     0,     0,   0,   0,  20,   0,   0,   0 },
		// Name: Fragcannon
		// Vehicles using: none
		// Aliens using: Cerberus, Tomegatherion right arm
		{  7500,   640,   470,   250, 0x00303160,   123,   300,   250,  20,  80,  29,   0,   3,   0 },
		// Name: T.N.T.
		// Vehicles using: none
		// Aliens using: none
		{     1,     0,     0,     1, 0x20000000,    -1,     0,     0,   0,   0,   1,   0,   0,   0 },
		// Name: Lazer Missiles
		// Vehicles using: none
		// Aliens using: none
		{  1500,     0,     0,     1, 0x00000400,    -1,     0,     0,   0,   0,   0,   0,   0,   0 },
		// Name: Resonator
		// Vehicles using: none
		// Aliens using: none
		{  1500,     0,     0,     1, 0x00000400,    -1,     0,     0,   0,   0,   0,   0,   0,   0 },
		// Name: Plasma Bombs
		// Vehicles using: none
		// Aliens using: none
		{   300,    20,     0,     0, 0x00000500,    -1,     0,     0,   0,   0,   2,   0,   0,   0 },
		// Name: Sunshield
		// Vehicles using: none
		// Aliens using: none
		{  2400,    20,     0,     1, 0x00008500,    -1,     0,     0,   0,   0,   2,   0,   0,   0 },
		// Name:
		// Vehicles using: none
		// Aliens using: none
		{  1500,    50,   100,     1, 0x00000800,    -1,     0,     0,   0,  30,  50,   0,   0,   0 },
		// Name:
		// Vehicles using: none
		// Aliens using: LavaTick
		{  1500,   100,   100,     1, 0x00000800,    -1,     0,     0,   0,  30,  50,   0,   0,   0 },
		// Name:
		// Vehicles using: none
		// Aliens using: none
		{  1500,   150,   150,     1, 0x00000800,    -1,     0,     0,   0,  30,  50,   0,   0,   0 },
		// Name:
		// Vehicles using: none
		// Aliens using: none
		{  1500,  2000,   500,     1, 0x00000800,    -1,     0,     0,   0,  30,  50,   0,   0,   0 },
		// Name: 84
		// Vehicles using: none
		// Aliens using: Hornet, Scout, Sniper
		{  3600,    80,     0,    10, 0x00203139,   117,     0,     0,   0,  35,   4,   0, 128,   0 },
		// Name: 85
		// Vehicles using: none
		// Aliens using: CrabThug, Cruiser, Gun Flea, Mutant, Scout
		{  3600,   100,     0,    30, 0x00203139,   117,     0,     0,   0,  45,   4,   0, 128,   0 },
		// Name: 86
		// Vehicles using: none
		// Aliens using: Cerberus Left Head, Cerberus Right Head, Scout
		{  3600,   120,     0,    60, 0x00203139,   117,     0,     0,   0,  55,   4,   0, 128,   0 },
		// Name: 87
		// Vehicles using: Alien Tank
		// Aliens using: none
		{  3600,   200,     0,   100, 0x00203139,   117,     0,     0,   0,  65,   4,   0, 128,   0 },
		// Name: 88
		// Vehicles using: none
		// Aliens using: none
		{  1800,    20,     0,     1, 0x00203139,   117,     0,     0,   0, 120,   6,   0, 128,   0 },
		// Name: 89
		// Vehicles using: none
		// Aliens using: none
		{ 15000,   400,     0,   200, 0x00203100,    -1,     0,     0,   0,  40,   4,   0,  19,   0 },
		// Name: Lightning Gun
		// Vehicles using: none
		// Aliens using: none
		{  3000,   800,   350,    20, 0x10008200,    -1,     0,   150,   0,   0,  10,   0,   0,   0 },
		// Name: Starburst
		// Vehicles using: none
		// Aliens using: none
		{ 12000,   800,   350,   150, 0x01003038,    96,   150,     0,   0,  60,   5,   0,   0,   0 },
		// Name: Disruptor
		// Vehicles using: none
		// Aliens using: none
		{ 12000,   800,   350,   150, 0x00003100,   110,   100,     0,   0,  60,  23,   0,   0,   0 },
		// Name: 93
		// Vehicles using: none
		// Aliens using: Locust, Processor
		{  9000,   140,   100,   150, 0x00103160,   121,     0,     0,   0,  50,  29,   0,   0,   0 },
		// Name: Tri-Spinner
		// Vehicles using: none
		// Aliens using: none
		{  9000,   800,   200,   500, 0x00003060,   110,   200,     0,   0,  50,  29,   0,   0,   0 },
		// Name: Smart Bomb
		// Vehicles using: none
		// Aliens using: Leech, Shark
		{  4500,   150,   100,    50, 0x00003138,   111,     0,     0,   0, 170,  10,   0,   0,   0 },
		// Name:
		// Vehicles using: none
		// Aliens using: Boss3 left arm, Boss3 right arm
		{  4500,   400,   300,   500, 0x00003048,    97,   100,     0,   0,  80,  20,   0,   0,   0 },
		// Name:
		// Vehicles using: none
		// Aliens using: none
		{  4500,   100,     0,    50, 0x00003128,    -1,   100,     0,   0,  60,   5,   0,   0,   0 },
		// Name:
		// Vehicles using: none
		// Aliens using: Cerberus Front Body, DoodleBug, Mutant, Warrior2
		{  3600,    50,     0,    10, 0x00808500,   116,     0,   150,   0,   0,   5,   0,   0,   0 },
		// Name:
		// Vehicles using: none
		// Aliens using: none
		{  4500,   600,   300,   500, 0x00003048,    97,   100,     0,   0,  80,  20,   0,   0,   0 },
		// Name:
		// Vehicles using: none
		// Aliens using: none
		{  4500,   400,     0,  1000, 0x00203100,    -1,     0,     0,   0, 144,   0,   0,  22,   0 },
		// Name:
		// Vehicles using: none
		// Aliens using: Burrower
		{  4500,   200,     0,   300, 0x00203100,    -1,     0,     0,   0,  60,   4,   0,  23,   0 },
		// Name:
		// Vehicles using: none
		// Aliens using: Tomegatherion right arm
		{  4500,  1000,   300,  1500, 0x00003160,   112,     0,     0,   0, 170,   5,   0,   0,   0 },
		// Name:
		// Vehicles using: none
		// Aliens using: Tomegatherion
		{  1200,    50,     0,     0, 0x00000460,    -1,     0,     0,   0,   0,   2,   0,   0,   0 },
		// Name:
		// Vehicles using: none
		// Aliens using: Beelzebub left arm, Beelzebub right arm
		{  4500,   600,   350,  3000, 0x00003138,   112,     0,     0,   0, 200,  10,   0,   0,   0 },
		// Name:
		// Vehicles using: Alpha I
		// Aliens using: none
		{  1800,   300,     0,     7, 0x00004400,   131,     0,   160,   0,   0,   3,   0,   0,   0 },
		// Name:
		// Vehicles using: none
		// Aliens using: none
		{  6000,   650,     0,  1000, 0x00203100,    91,     0,     0,   0, 144,  13,   0,   4,   0 },
		// Name:
		// Vehicles using: none
		// Aliens using: none
		{     1, 32000,  2000,     1, 0x20000000,    -1,     0,     0,   0,   0,  40,   0,   0,   0 },
		// Name:
		// Vehicles using: none
		// Aliens using: none
		{  2400,     0,   768,     1, 0x00280800,   100,     0,     0,   0,  60,  30,   0,   0,   0 },
		// Name:
		// Vehicles using: none
		// Aliens using: none
		{  6000,  2500,     0,     1, 0x40203160,    99,   800,   400,  20, 100,   5,   0,  21,   0 },
		// Name:
		// Vehicles using: UFO
		// Aliens using: none
		{     1,  5000,  1000,     1, 0x20000000,    -1,     0,     0,   0,   0,  10,   0,   0,   0 },
		// Name:
		// Vehicles using: none
		// Aliens using: none
		{  9000,   300,   100,   500, 0x00003060,   110,   200,     0,   0,  50,  29,   0,   0,   0 },
		// Name:
		// Vehicles using: none
		// Aliens using: Monopede
		{  2400,    60,     0,     7, 0x00004400,   131,     0,     0,   0, 175,   3,   2,   0,   0 },
		// Name: Flamethrower (Mod: MOD_FLAMETHROWER_WEAPON, 0x71; fired by FireFlamethrower in 1312D0.c)
		// Vehicles using: Adam (item MOD_FLAMETHROWER_ITEM), and those he can fire his pistol from
		// Aliens using: none
		// Range 600, fires every frame, which keeps its looping sound (251) playing. The damage only sizes the controller
		// rumble: flames hurt by setting aliens on fire.
		{   600,     4,     0,     0, 0x02004200,   251,     0,     0,   0,   0,   1,   0,   0,   0 },
		// Name: weak lightning (Mod: MOD_WEAK_LIGHTNING_WEAPON, 0x72; the Brain blob's lightning at a third of its damage)
		// Vehicles using: none
		// Aliens using: Lava Scout
		{  4500,    40,    60,   150, 0x04000400,   111,     0,     0,   0,   0,  20,   0,   0,   0 },
		// Name: plasma shotgun (Mod: MOD_PLASMA_SHOTGUN_WEAPON, 0x73; the shotgun with 1.3x its range and 20 pellets, drawn
		// by ModCreatePlasmaBolt in CFE30.c)
		// Vehicles using: Adam, and those he can fire his shotgun from, in Superhero mode with 2 weapon crystals
		// Aliens using: none
		{  1560,    35,     0,    15, 0x00000200,    95,     0,     0,   0,   0,  35,  10,   0,   0 },
		// Name: weak disruptor (Mod: MOD_WEAK_DISRUPTOR_WEAPON, 0x74; the Disruptor with 200 damage instead of 800)
		// Vehicles using: none
		// Aliens using: Gun Doodle (Java)
		{ 12000,   200,   350,   150, 0x00003100,   110,   100,     0,   0,  60,  23,   0,   0,   0 },
		// Name: blood hose (Mod: MOD_BLOOD_WEAPON, 0x75; one gob of boiling blood. ModSprayBlood in 1312D0.c throws them in an
		// arc, and each leaves a pool where it lands)
		// Vehicles using: none
		// Aliens using: Bloodbug (America)
		{  1350,    60,     0,   120, 0x00200800,    -1,     0,     0,   0,  30,   3,   0,   0,   0 },
		// The next three have twice the damage of the weapon they upgrade and its rate of fire and impulse. They have no blast,
		// which would damage what they hit a second time.
		// Name: pistol laser (Mod: MOD_PISTOL_LASER_WEAPON, 0x76; looks like the wee laser)
		// Vehicles using: Adam, and those he can fire his pistol from, in Superhero mode with 1 weapon crystal
		// Aliens using: none
		{  3600,    30,     0,    10, 0x00808400,   116,     0,     0,   0,   0,   7,   0,   0,   0 },
		// Name: rifle laser (Mod: MOD_RIFLE_LASER_WEAPON, 0x77; looks like the huge laser)
		// Vehicles using: Adam, and those he can fire his rifle from, in Superhero mode with 3 weapon crystals
		// Aliens using: none
		{  3600,   180,     0,    20, 0x00808400,   119,     0,     0,   0,   0,  30,   0,   0,   0 },
		// Name: Monopede machine gun (Mod: MOD_MONOPEDE_MACHINE_GUN_WEAPON, 0x78; looks like the Monopede's gun)
		// Vehicles using: Adam, and those he can fire his machine gun from, in Superhero mode with 2 weapon crystals
		// Aliens using: none
		{  2400,    28,     0,     5, 0x00004400,   131,     0,     0,   0, 175,   2,   0,   0,   0 },
		// The next five are for Siberia's new aliens. 1312D0.c mixes their looks from the effects of other weapons.
		// Name: firework (Mod: MOD_FIREWORK_WEAPON, 0x79)
		// Vehicles using: none
		// Aliens using: Rocket Scorpion (Siberia)
		{ 12000,    28,    38,   185, 0x00213062,    98,     1,     0,   0,  65,  17,   0,  14,   0 },
		// Name: plasma rocket (Mod: MOD_PLASMA_ROCKET_WEAPON, 0x7A)
		// Vehicles using: none
		// Aliens using: Rocket Scorpion (Siberia)
		{ 12000,    40,    50,   138, 0x00213062,    97,     1,     0,   0,  60,  29,   0,  13,   0 },
		// Name: frost spinner (Mod: MOD_FROST_SPINNER_WEAPON, 0x7B)
		// Vehicles using: none
		// Aliens using: Frost Warrior (Siberia)
		{  7500,   133,   100,   250, 0x00203065,   110,     0,     0,   0,  50,  29,   0,   0,   0 },
		// Name: ice comet (Mod: MOD_ICE_COMET_WEAPON, 0x7C)
		// Vehicles using: none
		// Aliens using: Frost Warrior (Siberia)
		{  3600,    53,     0,    10, 0x0020313D,   117,     0,     0,   0,  35,   4,   0, 128,   0 },
		// Name: magma ball (Mod: MOD_MAGMA_BALL_WEAPON, 0x7D)
		// Vehicles using: none
		// Aliens using: Crab Brute (Siberia)
		{  6000,   200,   300,   860, 0x00003061,    97,    40,   100,  20,  70,  18,   0,   0,   0 }
	};

/* Unknown, always zero. */
u8 D_80146678_155628[8] = { 0 };

/* Number of map focus points in each level. */
s8 D_80146680_155630[8] = { 32, 32, 32, 29, 16, 0, 0, 0 };

/* Map focus points and their place names, 0x20 per level (see D_80146688_155638). The ROM
 * data stops half way through the last entry, so its first half is D_80147078_156028. */
Unk80146688 mapFocusPoints[159] = {
	{ -33, -37, 6, 0, "Parenthos Village" },
	{ -57, -73, 8, 0, "Trumptonas Town" },
	{ -83, -53, 9, 0, "Pollstura Suburbs" },
	{ -80, 42, 11, 0, "Perikonous Settlement" },
	{ -19, 98, 6, 0, "Genakos Coastal Village" },
	{ -101, 90, 7, 0, "Mikatos Hamlet" },
	{ 42, 15, 13, 0, "Mixapolous Town" },
	{ 31, -79, 10, 0, "Nestavosi Suburbs" },
	{ 78, -60, 16, 0, "Tamalopolous Settlement" },
	{ -96, -5, 5, 2, "ALIEN PROCESSOR" },
	{ -13, 45, 5, 2, "ALIEN PROCESSOR" },
	{ 94, 78, 5, 2, "ALIEN PROCESSOR" },
	{ -3, -1, 5, 2, "SHIELD GENERATOR" },
	{ -80, -91, 5, 1, "Mackenzie Military Hangar" },
	{ -66, -91, 5, 1, "The Red Mountains Entrance" },
	{ -97, 24, 5, 1, "Saint Mungo's Monastery" },
	{ -61, 34, 5, 1, "Summit Of Light" },
	{ -33, 56, 5, 1, "The Statues Of Talosous" },
	{ -40, 74, 5, 1, "Xerxas Military Depot" },
	{ -94, 98, 5, 1, "Mikatos Windmill" },
	{ -90, 77, 5, 1, "Mikatos Watergate" },
	{ 67, 10, 5, 1, "Mixapolous Chapel" },
	{ 68, 27, 5, 1, "Captain Punto's Boatshed" },
	{ 66, -27, 5, 1, "The Pointer Statues" },
	{ 70, -36, 5, 1, "Atlantous Temple" },
	{ 46, -38, 5, 1, "Ancient Tunnel" },
	{ 84, -96, 5, 1, "Winthropp Airfield" },
	{ 52, 79, 5, 1, "Davrosi Airfield South" },
	{ 104, -63, 5, 1, "Crossing Point" },
	{ -95, 0, 5, 2, "SHIELD PORTAL" },
	{ -2, 85, 5, 2, "SHIELD PORTAL" },
	{ 15, 25, 5, 2, "SHIELD PORTAL" },
	{ -32, 101, 7, 0, "Swampville" },
	{ -33, 74, 5, 1, "Bob's Bargain Boathouse" },
	{ 15, 46, 5, 1, "Rob's Reliable Rentals" },
	{ -16, 72, 5, 1, "Swampville Cable Car" },
	{ 42, 97, 5, 2, "SHIELD PORTAL" },
	{ 107, -8, 5, 2, "SHIELD PORTAL" },
	{ 90, 97, 8, 0, "Jonesville Military Base" },
	{ 106, 97, 5, 1, "Elemental Earth Temple" },
	{ 59, -85, 5, 1, "Guardian of Mount Rua-Rua" },
	{ 57, 20, 8, 1, "Great Elemental Temple" },
	{ -44, -70, 5, 2, "SHIELD PORTAL" },
	{ 23, -42, 8, 0, "Rua-Rua West Village" },
	{ 70, -34, 8, 0, "Rua-Rua East Village" },
	{ 40, -72, 10, 1, "Mount Rua-Rua" },
	{ -6, -21, 6, 0, "Mosy Isle Village" },
	{ 80, -88, 7, 0, "Port Humphrey" },
	{ -9, -104, 5, 1, "Elemental Fire Temple" },
	{ -43, 15, 5, 2, "SHIELD PORTAL" },
	{ -64, -93, 5, 1, "Elemental Water Temple" },
	{ -87, -100, 7, 0, "North Fang Village" },
	{ -86, -73, 7, 0, "South Fang Village" },
	{ -98, -51, 9, 0, "Blackness Naval Base" },
	{ -80, -16, 8, 1, "Blackness Airfield" },
	{ -33, 0, 9, 1, "Wavell Gunnery Range" },
	{ 33, 96, 5, 2, "ALIEN PROCESSOR" },
	{ 94, 15, 5, 2, "ALIEN PROCESSOR" },
	{ -31, -64, 5, 2, "ALIEN PROCESSOR" },
	{ -54, 104, 5, 2, "ALIEN PROCESSOR" },
	{ 0, 0, 5, 2, "SHIELD GENERATOR" },
	{ -89, -35, 5, 2, "ALIEN BARRIER" },
	{ 51, 52, 5, 1, "Craggy Island Generator" },
	{ 73, 51, 5, 1, "Radio Station" },
	{ -102, 66, 5, 1, "Karl's Kustom Kars" },
	{ -109, 51, 5, 1, "Temporary Sewer Outlet" },
	{ -99, 93, 5, 1, "SpringVille SW Police Station" },
	{ -108, 107, 10, 0, "SpringVille Suburbs" },
	{ -96, 9, 10, 0, "Campbellfield District Church" },
	{ -85, -10, 5, 0, "Campbellfield Elementary" },
	{ -48, 85, 5, 0, "Halsall Hospital Grounds" },
	{ -36, 11, 5, 1, "Halsall Storm Drain" },
	{ -68, 23, 10, 0, "Halsall Suburbs" },
	{ -48, 63, 5, 1, "Halsall Bridge" },
	{ -82, -81, 12, 0, "Pitts Industrial Works" },
	{ -10, -97, 5, 1, "Blackfoot Gulch" },
	{ -16, -67, 10, 0, "Terra Pueblos" },
	{ 21, -65, 5, 1, "Creek of the Running Buffalo" },
	{ 17, -49, 5, 1, "Slow Bull Point" },
	{ 14, -33, 5, 2, "ALIEN PROCESSOR" },
	{ 56, -86, 10, 0, "Wakon-Tinka Reservation" },
	{ 58, -106, 5, 1, "Chieftain Payohteh's Hut" },
	{ 69, -74, 5, 1, "Wakon-Tinka Ridge" },
	{ 81, -60, 5, 1, "Base Station 508" },
	{ 72, 6, 5, 1, "Administration Office" },
	{ 55, 10, 7, 0, "Main Barracks 01-08" },
	{ 84, 36, 8, 0, "Barracks 09-16" },
	{ 73, 57, 5, 1, "Science Block" },
	{ 18, 70, 10, 0, "Military Complex" },
	{ 43, 95, 5, 2, "ALIEN PROCESSOR" },
	{ 4, 3, 5, 2, "SHIELD GENERATOR" },
	{ -59, 103, 5, 2, "ALIEN PROCESSOR" },
	{ -53, -47, 5, 2, "SHIELD PORTAL" },
	{ 86, -48, 5, 2, "SHIELD PORTAL" },
	{ 0, 23, 5, 2, "SHIELD PORTAL" },
	{ 64, 83, 5, 2, "SHIELD PORTAL" },
	{ 41, 79, 10, 0, "Petrozansk" },
	{ 82, 75, 8, 0, "East Petrozansk" },
	{ 101, 98, 9, 1, "Dorzet" },
	{ 101, -83, 7, 1, "Chemical Factory" },
	{ 18, 74, 8, 0, "Pelatz" },
	{ 16, 105, 12, 1, "Research Base" },
	{ 93, 57, 5, 1, "Railway Station" },
	{ -89, 53, 12, 1, "Novoscale Nuclear Base" },
	{ 107, -45, 10, 0, "Djugashvilli" },
	{ 61, -87, 11, 0, "Tibernaya" },
	{ -10, 0, 9, 0, "Zhivago" },
	{ -15, -68, 13, 1, "Military Base" },
	{ -89, -100, 14, 1, "Vadensk" },
	{ 41, 44, 5, 2, "ALIEN PROCESSOR" },
	{ -42, 46, 5, 2, "ALIEN PROCESSOR" },
	{ -94, -9, 5, 2, "ALIEN PROCESSOR" },
	{ 7, -84, 5, 2, "ALIEN PROCESSOR" },
	{ -60, 104, 12, 0, "Novoscale" },
	{ -77, 9, 5, 1, "Oil Rig Adnah" },
	{ -99, 1, 5, 1, "Oil Rig Dvah" },
	{ -83, -11, 5, 1, "Oil Rig Tree" },
	{ -68, -19, 5, 1, "Oil Rig Chetree" },
	{ 23, -4, 5, 2, "SHIELD GENERATOR" },
	{ 32, 42, 5, 2, "SHIELD PORTAL" },
	{ -89, 28, 5, 2, "SHIELD PORTAL" },
	{ -52, -14, 5, 2, "SHIELD PORTAL" },
	{ 24, -86, 5, 2, "SHIELD PORTAL" },
	{ 42, 28, 5, 2, "SHIELD PORTAL" },
	{ 20, -40, 5, 2, "SHIELD PORTAL" },
	{ 0 },
	{ 0 },
	{ 0 },
	{ -59, -59, 5, 1, "Thruster Engine Lambda" },
	{ 16, -59, 5, 1, "Thruster Engine Omicron" },
	{ 16, 55, 5, 1, "Thruster Engine Epsilon" },
	{ -59, 55, 5, 1, "Thruster Engine Gamma" },
	{ -63, 0, 5, 1, "Detention Center" },
	{ -12, 0, 5, 1, "Central Command Tower" },
	{ -20, -90, 7, 1, "Crystal Wastes" },
	{ -55, 80, 8, 1, "Alien Spore Pod" },
	{ -98, -74, 5, 1, "Acid Processor" },
	{ -94, -50, 5, 1, "Acid Processor" },
	{ -90, 21, 5, 1, "Acid Processor" },
	{ -94, 61, 5, 1, "Acid Processor" },
	{ 48, 0, 6, 1, "Alien City Entrance" },
	{ 40, 33, 5, 1, "Alien Radar Station" },
	{ 0, 0, 7, 1, "Fundus Forest" },
	{ 2, 92, 8, 1, "Alien Power Station" },
	{ 0 },
	{ 0 },
	{ 0 },
	{ 0 },
	{ 0 },
	{ 0 },
	{ 0 },
	{ 0 },
	{ 0 },
	{ 0 },
	{ 0 },
	{ 0 },
	{ 0 },
	{ 0 },
	{ 0 },
};

u8 D_80147078_156028[8] = { 0 };

/* Here, as the last read-only data of the overlay, so that no other data moves. The padding brings the
 * two to 0x2000 bytes, the size of the data cache, so the BSS after them keeps its place in it. */
const BuildingBounds buildingBounds[BUILDING_BOUNDS_COUNT] = {
#include "overlay_gameplay/outside/building_bounds.inc.h"
};
const u8 buildingBoundsPadding[0x2000 - ((sizeof(buildingBounds) + 15) & ~15)] = { 0 };
