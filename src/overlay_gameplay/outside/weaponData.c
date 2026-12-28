#include <ultra64.h>
#include <stdarg.h>
#include "common.h"
#include "overlay_gameplay/outside/weaponData.h"

/* IDO always puts an initialised table that holds an address in .data, even when it is const. The original ROM has
 * mapFocusPoints in the overlay .rodata, so this file's .data is linked at that place (linker_section_order: .rodata in
 * bh.us.yaml and bh.eu.yaml). The weapon table comes first: the linker aligns every input section to 16 bytes and
 * mapFocusPoints starts on an 8-byte boundary, so the two must share a section. */

/* weapon entries (written at runtime, so not const) */
WeaponType weaponTable[] =	{
		// Name: none (zero/sentinel entry) 0x0
		// Vehicles using: none
		// Aliens using: none
		{ 0 },

		// Name: Pistol 0x1
		// Vehicles using: Scud launcher
		// Aliens using: none
		{  1200,    15,     0,    10, 0x02004200,    93,     0,     0,   0,   0,   7,   3,   0,   0 },
		
		// Name: Shotgun 0x2
		// Vehicles using: none
		// Aliens using: none
		{  1200,    35,     0,    15, 0x02004200,    95,     0,     0,   0,   0,  35,  10,   0,   0 },
		
		// Name: Rifle 0x3
		// Vehicles using: none
		// Aliens using: none
		{  3600,    90,     0,    20, 0x02004200,    94,     0,     0,   0,   0,  30,  10,   0,   0 },
		
		// Name: Machine gun 0x4
		// Vehicles using: Hugh's 500, Locomov, Miller J3P, Polokov 3850
		// Aliens using: Daisy
		{  1800,    14,     0,     5, 0x02004200,   130,     0,   180,   0,   0,   2,   0,   0,   0 },
		
		// Name: 7.62mm GPMG 0x5
		// Vehicles using: APC, Bulldog, Gunboat N-64, Panzerkampfwagen
		// Aliens using: Black Adam
		{  1800,    20,     0,     7, 0x00004400,   131,     0,   160,   0,   0,   3,   0,   0,   0 },
		
		// Name: 12.7mm minigun 0x6
		// Vehicles using: Adler DR1, Huey, Mk.3 Halo, Sapworth Camel, Sapworth Trainer, Undefined, Zero
		// Aliens using: none
		{  2400,    35,     0,    12, 0x00004400,   132,     0,   150,   0,   0,   3,   0,   0,   0 },
		
		// Name: 25mm cannonette 0x7
		// Vehicles using: Mk.I Crocodile
		// Aliens using: none
		{  3000,   520,     0,  1000, 0x00000400,    90,     0,     0,   0,   0,  25,  10,   0,   0 },
		
		// Name: mega tank gun 0x8
		// Vehicles using: Ack Ack, Lifeboat
		// Aliens using: none
		{  4200,   256,     0,  1000, 0x00000400,    90,     0,     0,   0,   0,   5,   0,   0,   0 },
		
		// Name: flak cannon 0x9
		// Vehicles using: none
		// Aliens using: none
		{  3000,   200,     0,     1, 0x00000400,    90,     0,     0,   0,   0,  15,  10,   0,   0 },
		
		// Name: 76.2mm cannon 0xA
		// Vehicles using: Jagdpanther, RGM Paton, T-341 'Fist', Tiger
		// Aliens using: none
		{  3000,   300,     0,  1285, 0x00000400,    91,     0,     0,   0,   0,  35,  10,   0,   0 },
		
		// Name: 155mm howitzer 0xB
		// Vehicles using: none
		// Aliens using: none
		{  3600,  4000,   500,  4200, 0x00000400,    92,     0,     0,   0,   0,  45,  10,   0,   0 },
		
		// Name: 240mm mortar 0xC
		// Vehicles using: Trekker ATJ
		// Aliens using: none
		{  3600,   150,   250,     0, 0x01A90800,   100,     0,     0,   0,  50,  10,   0,   1,   0 },

		// Name: wee laser 0xD
		// Vehicles using: none
		// Aliens using: Boss3, Mutant, Scout, Sniper, Warrior1, Warrior2
		{  3600,    50,    25,    40, 0x00808400,   116,     0,   150,   0,   0,   5,   0,   0,   0 },

		// Name: laser 0xE
		// Vehicles using: none
		// Aliens using: Raptor, Tomegatherion left arm
		{  3600,   200,    75,   100, 0x00808400,   117,     0,   150,   0,   0,  10,   0,   0,   0 },
		
		// Name: big laser 0xF
		// Vehicles using: none
		// Aliens using: Manticore, Mutant
		{  3600,   200,   250,   250, 0x00808400,   118,     0,   150,   0,   0,  12,   0,   0,   0 },
		
		// Name: huge laser 0x10
		// Vehicles using: none
		// Aliens using: Tomegatherion left arm, Tomegatherion visor
		{  3600,   250,   300,   500, 0x00808400,   119,     0,   150,   0,   0,  14,   0,   0,   0 },
		
		// Name: satellite beam 0x11
		// Vehicles using: none
		// Aliens using: none
		{  3600, 30000,  1000,     1, 0x00000500,   107,     0,     0,   0,   0,  82,  15,   0,   0 },
		
		// Name: 7.62mm GPMG 0x12
		// Vehicles using: none
		// Aliens using: none
		{  1800,    60,     0,     7, 0x00205000,   131,     0,     0,   0, 175,   3,   0,   0,   0 },
		
		// Name: 76.2mm shell 0x13
		// Vehicles using: none
		// Aliens using: none
		{  4500,  3000,     0,  1285, 0x00201000,    -1,     0,     0,   0, 135,   3,   0,   4,   0 },
		
		// Name: Grenades 0x14
		// Vehicles using: none
		// Aliens using: none
		{  3000,   250,   400,     1, 0x00280800,   106,     0,     0,   0,  50,  32,   0,   1,   0 },
		
		// Name: wee slow rocket 0x15
		// Vehicles using: none
		// Aliens using: none
		{  7500,   220,   250,   450, 0x01013038,    96,     1,     0,   0,  60,  23,   0,   4,   0 },
		
		// Name: wee fast rocket 0x16
		// Vehicles using: none
		// Aliens using: none
		{  7500,   300,   250,   740, 0x01013038,    98,     1,     0,   0, 150,  17,   0,   4,   0 },
		
		// Name: big slow rocket 0x17
		// Vehicles using: none
		// Aliens using: none
		{  7500,   220,   370,   550, 0x01013048,    97,     1,     0,   0,  60,  29,   0,   4,   0 },
		
		// Name: big fast rocket 0x18
		// Vehicles using: Gyrocopter, P38 Gryphon, Swordfish MTB, Zero
		// Aliens using: none
		{  7500,   400,   400,     0, 0x01013048,    99,     1,     0,   0, 200,  10,   0,   4,   0 },
		
		// Name: wee bomb 0x19
		// Vehicles using: none
		// Aliens using: none
		{  3000,   250,   245,     1, 0x00200800,    -1,     0,     0,   0,   1,  14,   0,   5,   0 },
		
		// Name: Big bomb 0x1A
		// Vehicles using: Adler DR1, B25 Eagle
		// Aliens using: none
		{  3600,  5000,   400,     1, 0x00200800,   140,     0,     0,   0,   1,  14,   0,   5,   0 },
		
		// Name: wee projectile 0x1B
		// Vehicles using: none
		// Aliens using: none
		{  3000,   255,   245,    10, 0x00200800,    -1,     0,     0,   0, 200,  13,   0,   5,   0 },
		
		// Name: big projectile 0x1C
		// Vehicles using: none
		// Aliens using: none
		{  3000,   355,   340,    10, 0x00200800,    -1,     0,     0,   0, 200,  15,   0,   5,   0 },
		
		// Name: cluster bomb 0x1D
		// Vehicles using: Howitzer
		// Aliens using: none
		{  3600,   800,   500,   800, 0x01290800,    92,     0,     0,   0,  85,  60,  10,   1,   0 },
		
		// Name: fire blob 0x1E
		// Vehicles using: none
		// Aliens using: none
		{  3000,     1,  2000,     1, 0x00240800,    -1,     0,     0,   0,   1,   1,   0,   1,   0 },
		
		// Name: fire bomb 0x1F
		// Vehicles using: none
		// Aliens using: none
		{  2100,     1,     0,   530, 0x00290800,    -1,     0,     0,   0,  50,  28,   0,   1,   0 },
		
		// Name: photon torp R 0x20
		// Vehicles using: none
		// Aliens using: BAD, Sentinel
		{  7500,   480,   250,   600, 0x00303061,   120,     0,     0,   0,  50,  29,   0,   3,   0 },
		
		// Name: photon torp G 0x21
		// Vehicles using: none
		// Aliens using: Processor, Warrior3
		{  7500,   200,   100,   250, 0x00303062,   121,     0,     0,   0,  50,  29,   0,   1,   0 },
		
		// Name: photon torp B 0x22
		// Vehicles using: none
		// Aliens using: Processor, Warrior3
		{  7500,   360,   175,   400, 0x00303063,   122,     0,     0,   0,  50,  29,   0,   2,   0 },
		
		// Name: photon torp W 0x23
		// Vehicles using: none
		// Aliens using: none
		{  7500,   640,   350,  1000, 0x00303060,   123,     0,     0,   0,  50,  29,   0,   4,   0 },
		
		// Name: wee torpedo 0x24
		// Vehicles using: Proto-RNV
		// Aliens using: none
		{  3900,   150,   250,    95, 0x00023100,   104,   800,   100,   3,  60,  10,   5,   6,   0 },
		
		// Name: big torpedo 0x25
		// Vehicles using: none
		// Aliens using: none
		{  3900,   280,   370,   135, 0x00023100,   105,   300,   250,   8,  40,  33,  10,   6,   0 },
		
		// Name: missile I 0x26
		// Vehicles using: Skorpion RAV
		// Aliens using: none
		{  9000,   400,   200,   400, 0x40013048,    97,   500,   250,  10, 150,  16,   0,   3,   0 },
		
		// Name: missile II 0x27
		// Vehicles using: Rapier launcher
		// Aliens using: none
		{  9000,   400,   200,   400, 0x40013048,    97,   500,   250,  16, 150,  16,   0,   3,   0 },
		
		// Name: missile III 0x28
		// Vehicles using: Spectre VTOL
		// Aliens using: none
		{ 15000,   200,   200,   200, 0x40013048,    99,     1,   500,  16, 255,   5,   0,   2,   0 },
		
		// Name: Rocket Launcher 0x29
		// Vehicles using: none
		// Aliens using: none
		{  3900,   650,   560,   200, 0x01013048,    99,   400,   250,  19, 110,  15,   0,   2,   0 },
		
		// Name: alien grenade 0x2A
		// Vehicles using: none
		// Aliens using: Piranha
		{  1500,   200,   150,     1, 0x01280800,   106,     0,     0,   0,  40,  30,   0,  12,   0 },
		
		// Name: wee alien bomb 0x2B
		// Vehicles using: none
		// Aliens using: Bomber
		{  2400,   300,   150,     0, 0x00408500,    -1,     0,     0,   0,   0,  12,   0,   0,   0 },
		
		// Name: big alien bomb 0x2C
		// Vehicles using: none
		// Aliens using: none
		{  2400,   600,   300,     0, 0x00408500,    -1,     0,     0,   0,   0,  12,   0,   0,   0 },
		
		// Name: wee alien rocket 0x2D
		// Vehicles using: none
		// Aliens using: none
		{  3600,   700,   300,     1, 0x00200800,    -1,     0,     0,   0,   1,  31,   0,  13,   0 },
		
		// Name: alien rocket 0x2E
		// Vehicles using: none
		// Aliens using: none
		{ 12000,   170,   150,   740, 0x01213000,    98,     1,     0,   0,  65,  17,   0,  14,   0 },
		
		// Name: big alien rocket 0x2F
		// Vehicles using: none
		// Aliens using: Gun enplacement, Processor, Scorpion2
		{ 12000,   240,   200,   550, 0x01213038,    97,     1,     0,   0,  60,  29,   0,  13,   0 },
		
		// Name: wee alien torpedo 0x30
		// Vehicles using: none
		// Aliens using: Crab Boss
		{ 12000,   400,   300,   860, 0x01213048,    99,     1,     0,   0, 100,  19,   0,  15,   0 },
		
		// Name: big alien torpedo 0x31
		// Vehicles using: none
		// Aliens using: Drone Cruiser
		{  3900,    50,   200,   100, 0x00023148,   104,   200,   100,  20,  30,  33,  20,  16,   0 },
		
		// Name: alien missile I 0x32
		// Vehicles using: none
		// Aliens using: none
		{  3900,   100,   250,   200, 0x00023148,   104,   200,   100,  20,  30,  33,  20,  16,   0 },
		
		// Name: alien missile II 0x33
		// Vehicles using: none
		// Aliens using: none
		{  3900,   250,   300,   500, 0x00023100,   105,     1,     0,   0,  40,  33,  20,  14,   0 },
		
		// Name: wee alien projectile 0x34
		// Vehicles using: none
		// Aliens using: none
		{  6000,   800,   300,  1200, 0x01213000,    99,    50,   100,  20, 140,   5,   0,  17,   0 },
		
		// Name: big alien projectile 0x35
		// Vehicles using: none
		// Aliens using: Rhinosaur, Scorpion3
		{  6000,   400,   300,   860, 0x01213048,    99,     1,   100,  20, 100,  18,   0,  17,   0 },
		
		// Name: 7.62mm GPMG 0x36
		// Vehicles using: none
		// Aliens using: none
		{  3000,   380,   150,    10, 0x00200848,    -1,     0,     0,   0,  20,  13,   0,  13,   0 },
		
		// Name: artillery strike 0x37
		// Vehicles using: none
		// Aliens using: none
		{  3000,   600,   300,    10, 0x00200800,    -1,     0,     0,   0,  20,  15,   0,  13,   0 },
		
		// Name: wee bite 0x38
		// Vehicles using: none
		// Aliens using: Hornet, Torabug, Warrior1
		{  2400,    30,     0,     7, 0x00004400,   131,     0,     0,   0, 175,   3,   2,   0,   0 },
		
		// Name: big bite 0x39
		// Vehicles using: none
		// Aliens using: none
		{   300,     1,     1,  1630, 0x00001000,   100,     0,     0,   0,   1,  30,   0,   1,   0 },
		
		// Name: wee stab 0x3A
		// Vehicles using: none
		// Aliens using: Drone
		{     1,    60,     0,     1, 0x00000000,    -1,     0,     0,   0,   0,  28,   0,   0,   0 },
		
		// Name: big stab 0x3B
		// Vehicles using: none
		// Aliens using: Spyder
		{     1,   400,     0,     1, 0x00000000,    -1,     0,     0,   0,   0,  10,   0,   0,   0 },
		
		// Name: thump 0x3C
		// Vehicles using: none
		// Aliens using: none
		{     1,    80,     0,     1, 0x00000000,    -1,     0,     0,   0,   0,  10,   0,   0,   0 },
		
		// Name: fire breath 0x3D
		// Vehicles using: none
		// Aliens using: Scorpion1, Snowbeast
		{     1,   125,     0,     1, 0x00000000,    -1,     0,     0,   0,   0,  10,   0,   0,   0 },
		
		// Name: bee sting 0x3E
		// Vehicles using: none
		// Aliens using: none
		{     1,  2000,     0,     1, 0x00000000,    -1,     0,     0,   0,   0,   1,   0,   0,   0 },
		
		// Name: tow-point 0x3F
		// Vehicles using: none
		// Aliens using: none
		{  1200,   700,     0,     1, 0x00043000,    -1,     0,     0,   0,  50,  60,   0,   0,   0 },
		
		// Name: big mental HCU 0x40
		// Vehicles using: none
		// Aliens using: none
		{     1,   400,     0,     1, 0x00000000,    -1,     0,     0,   0,  50,  60,   0,   0,   0 },
		
		// Name: mental HCU 0x41
		// Vehicles using: none
		// Aliens using: none
		{     1,   120,     0,     1, 0x00000000,    -1,     0,     0,   0,  50,  60,   0,   0,   0 },
		
		// Name: wee mental HCU 0x42
		// Vehicles using: none
		// Aliens using: none
		{     1,   600,     0,     1, 0x00000000,    -1,     0,     0,   0,  50,  60,   0,   0,   0 },
		
		// Name: doodlebug explosion 0x43
		// Vehicles using: none
		// Aliens using: none
		{     1,   300,     0,     1, 0x00000000,    -1,     0,     0,   0,  50,  60,   0,   0,   0 },
		
		// Name: sidekick pistol 0x44
		// Vehicles using: none
		// Aliens using: none
		{     1,   150,     0,     1, 0x00000000,    -1,     0,     0,   0,  50,  60,   0,   0,   0 },
		
		// Name: Khephra Breath 0x45 - sticks to ground and does a lot of damage if you touch it
		// Vehicles using: none
		// Aliens using: none
		{   600,  1000,   300,     1, 0x00240800,    -1,     0,     0,   0,   1,  60,   0,   5,   0 },
		
		// Name: Kraken Photon 0x46 - looks like a pistol shot
		// Vehicles using: none
		// Aliens using: Human (!)
		{  1200,    15,     0,    10, 0x00004200,    93,     0,     0,   0,   0,   7,   3,   0,   0 },
		
		// Name: bomb 0x47 - lightning
		// Vehicles using: none
		// Aliens using: Brain blob, Doombomb, Drone King
		{  4500,   120,   100,   450, 0x04000400,   111,     0,     0,   0,   0,  20,   0,   0,   0 },
		
		// Name: dynamic gun type 0x48
		// Vehicles using: none
		// Aliens using: Brain Gun, Cerberus Sphere, ScorpionKing, Shield Generator
		{  4500,   240,   200,   450, 0x04000400,   112,     0,     0,   0,   0,  20,   0,   0,   0 },
		
		// Name: Chaingun 0x49
		// Vehicles using: none
		// Aliens using: none
		{  4500,   500,   200,   450, 0x04000400,   112,     0,     0,   0,   0,  20,   0,   0,   0 },
		
		// Name: Fragcannon 0x4A
		// Vehicles using: none
		// Aliens using: Cerberus, Tomegatherion right arm
		{  7500,   640,   470,   250, 0x00303160,   123,   300,   250,  20,  80,  29,   0,   3,   0 },
		
		// Name: T.N.T. 0x4B
		// Vehicles using: none
		// Aliens using: none
		{     1,     0,     0,     1, 0x20000000,    -1,     0,     0,   0,   0,   1,   0,   0,   0 },
		
		// Name: Lazer Missiles 0x4C
		// Vehicles using: none
		// Aliens using: none
		{  1500,     0,     0,     1, 0x00000400,    -1,     0,     0,   0,   0,   0,   0,   0,   0 },
		
		// Name: Resonator 0x4D
		// Vehicles using: none
		// Aliens using: none
		{  1500,     0,     0,     1, 0x00000400,    -1,     0,     0,   0,   0,   0,   0,   0,   0 },
		
		// Name: Plasma Bombs 0x4E
		// Vehicles using: none
		// Aliens using: none
		{   300,    20,     0,     0, 0x00000500,    -1,     0,     0,   0,   0,   2,   0,   0,   0 },
		
		// Name: Sunshield 0x4F
		// Vehicles using: none
		// Aliens using: none
		{  2400,    20,     0,     1, 0x00008500,    -1,     0,     0,   0,   0,   2,   0,   0,   0 },
		
		// Name: 0x50
		// Vehicles using: none
		// Aliens using: none
		{  1500,    50,   100,     1, 0x00000800,    -1,     0,     0,   0,  30,  50,   0,   0,   0 },
		
		// Name: 0x51
		// Vehicles using: none
		// Aliens using: LavaTick
		{  1500,   100,   100,     1, 0x00000800,    -1,     0,     0,   0,  30,  50,   0,   0,   0 },
		
		// Name: 0x52
		// Vehicles using: none
		// Aliens using: none
		{  1500,   150,   150,     1, 0x00000800,    -1,     0,     0,   0,  30,  50,   0,   0,   0 },
		
		// Name: 0x53
		// Vehicles using: none
		// Aliens using: none
		{  1500,  2000,   500,     1, 0x00000800,    -1,     0,     0,   0,  30,  50,   0,   0,   0 },
		
		// Name: 84 - 0x54 confirmed ingame used by first Scout in greece
		// Vehicles using: none
		// Aliens using: Hornet, Scout, Sniper
		{  3600,    80,     0,    10, 0x00203139,   117,     0,     0,   0,  35,   4,   0, 128,   0 },
		
		// Name: 85 - 0x55 
		// Vehicles using: none
		// Aliens using: CrabThug, Cruiser, Gun Flea, Mutant, Scout
		{  3600,   100,     0,    30, 0x00203139,   117,     0,     0,   0,  45,   4,   0, 128,   0 },
		
		// Name: 86 - 0x56
		// Vehicles using: none
		// Aliens using: Cerberus Left Head, Cerberus Right Head, Scout
		{  3600,   120,     0,    60, 0x00203139,   117,     0,     0,   0,  55,   4,   0, 128,   0 },
		
		// Name: 87 - 0x57
		// Vehicles using: Alien Tank
		// Aliens using: none
		{  3600,   200,     0,   100, 0x00203139,   117,     0,     0,   0,  65,   4,   0, 128,   0 },
		
		// Name: 88 - 0x58
		// Vehicles using: none
		// Aliens using: none
		{  1800,    20,     0,     1, 0x00203139,   117,     0,     0,   0, 120,   6,   0, 128,   0 },
		
		// Name: 89 - 0x59
		// Vehicles using: none
		// Aliens using: none
		{ 15000,   400,     0,   200, 0x00203100,    -1,     0,     0,   0,  40,   4,   0,  19,   0 },
		
		// Name: Lightning Gun 0x5A
		// Vehicles using: none
		// Aliens using: none
		{  3000,   800,   350,    20, 0x10008200,    -1,     0,   150,   0,   0,  10,   0,   0,   0 },
		
		// Name: Starburst 0x5B
		// Vehicles using: none
		// Aliens using: none
		{ 12000,   800,   350,   150, 0x01003038,    96,   150,     0,   0,  60,   5,   0,   0,   0 },
		
		// Name: Disruptor 0x5C
		// Vehicles using: none
		// Aliens using: none
		{ 12000,   800,   350,   150, 0x00003100,   110,   100,     0,   0,  60,  23,   0,   0,   0 },
		
		// Name: 93 - 0x5D
		// Vehicles using: none
		// Aliens using: Locust, Processor
		{  9000,   140,   100,   150, 0x00103160,   121,     0,     0,   0,  50,  29,   0,   0,   0 },
		
		// Name: Tri-Spinner 0x5E
		// Vehicles using: none
		// Aliens using: none
		{  9000,   800,   200,   500, 0x00003060,   110,   200,     0,   0,  50,  29,   0,   0,   0 },
		
		// Name: Smart Bomb 0x5F
		// Vehicles using: none
		// Aliens using: Leech, Shark
		{  4500,   150,   100,    50, 0x00003138,   111,     0,     0,   0, 170,  10,   0,   0,   0 },
		
		// Name: - 0x60
		// Vehicles using: none
		// Aliens using: Boss3 left arm, Boss3 right arm
		{  4500,   400,   300,   500, 0x00003048,    97,   100,     0,   0,  80,  20,   0,   0,   0 },
		
		// Name: - 0x61
		// Vehicles using: none
		// Aliens using: none
		{  4500,   100,     0,    50, 0x00003128,    -1,   100,     0,   0,  60,   5,   0,   0,   0 },
		
		// Name: - 0x62
		// Vehicles using: none
		// Aliens using: Cerberus Front Body, DoodleBug, Mutant, Warrior2
		{  3600,    50,     0,    10, 0x00808500,   116,     0,   150,   0,   0,   5,   0,   0,   0 },
		
		// Name: - 0x63
		// Vehicles using: none
		// Aliens using: none
		{  4500,   600,   300,   500, 0x00003048,    97,   100,     0,   0,  80,  20,   0,   0,   0 },
		
		// Name: - 0x64
		// Vehicles using: none
		// Aliens using: none
		{  4500,   400,     0,  1000, 0x00203100,    -1,     0,     0,   0, 144,   0,   0,  22,   0 },
		
		// Name: - 0x65
		// Vehicles using: none
		// Aliens using: Burrower
		{  4500,   200,     0,   300, 0x00203100,    -1,     0,     0,   0,  60,   4,   0,  23,   0 },
		
		// Name: - 0x66
		// Vehicles using: none
		// Aliens using: Tomegatherion right arm
		{  4500,  1000,   300,  1500, 0x00003160,   112,     0,     0,   0, 170,   5,   0,   0,   0 },
		
		// Name: - 0x67
		// Vehicles using: none
		// Aliens using: Tomegatherion
		{  1200,    50,     0,     0, 0x00000460,    -1,     0,     0,   0,   0,   2,   0,   0,   0 },
		
		// Name: - 0x68
		// Vehicles using: none
		// Aliens using: Beelzebub left arm, Beelzebub right arm
		{  4500,   600,   350,  3000, 0x00003138,   112,     0,     0,   0, 200,  10,   0,   0,   0 },
		
		// Name: - 0x69
		// Vehicles using: Alpha I
		// Aliens using: none
		{  1800,   300,     0,     7, 0x00004400,   131,     0,   160,   0,   0,   3,   0,   0,   0 },
		
		// Name: - 0x6A
		// Vehicles using: none
		// Aliens using: none
		{  6000,   650,     0,  1000, 0x00203100,    91,     0,     0,   0, 144,  13,   0,   4,   0 },
		
		// Name: - 0x6B
		// Vehicles using: none
		// Aliens using: none
		{     1, 32000,  2000,     1, 0x20000000,    -1,     0,     0,   0,   0,  40,   0,   0,   0 },
		
		// Name: - 0x6C
		// Vehicles using: none
		// Aliens using: none
		{  2400,     0,   768,     1, 0x00280800,   100,     0,     0,   0,  60,  30,   0,   0,   0 },
		
		// Name: - 0x6D
		// Vehicles using: none
		// Aliens using: none
		{  6000,  2500,     0,     1, 0x40203160,    99,   800,   400,  20, 100,   5,   0,  21,   0 },
		
		// Name: - 0x6E
		// Vehicles using: UFO
		// Aliens using: none
		{     1,  5000,  1000,     1, 0x20000000,    -1,     0,     0,   0,   0,  10,   0,   0,   0 },
		
		// Name: - 0x6F
		// Vehicles using: none
		// Aliens using: none
		{  9000,   300,   100,   500, 0x00003060,   110,   200,     0,   0,  50,  29,   0,   0,   0 },
		
		// Name: - 0x70
		// Vehicles using: none
		// Aliens using: Monopede
		{  2400,    60,     0,     7, 0x00004400,   131,     0,     0,   0, 175,   3,   2,   0,   0 }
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
