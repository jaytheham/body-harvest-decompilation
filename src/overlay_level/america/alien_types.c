#include <ultra64.h>
#include "common.h"
#include "core/alien_parts.h"
#include "overlay_gameplay/outside/constData2.h"
#include "overlay_gameplay/outside/884C0.h"
#include "overlay_level/america/254410.h"
#include "overlay_gameplay/outside/B8290_tail.h"
#include "overlay_gameplay/outside/B2CB0.h"
#include "overlay_gameplay/outside/9BFF0.h"

AlienType D_8032B7D0_2ADA00[0x30] = {
	/* [0x00] */
	{
		0x0, /* modelDL */
		{ 0x00, 0x00, 0x00, 0x00 }, /* pad4 */
		0x0, /* collisionRadiusSquared */
		0x0, /* collisionRadius */
		{ 0x00, 0x00 }, /* frontalArmour */
		0x0, /* sideArmour */
		0x0, /* rearArmour */
		0x0, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		D_80147F40_156EF0, /* unk18 */
		0x0, /* weapon1 */
		0x0, /* gun1X */
		0x0, /* gun1Y */
		0x0, /* gun1Z */
		0x0, /* unk26 */
		0x0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0x0, /* mass */
		0x0, /* unk34 */
		0x0, /* unk36 */
		0x0, /* collisionHeight */
		0x0, /* unk3A */
		0x0, /* maxAimPitch */
		0x0, /* acceleration */
		0x0, /* unk40 */
		0x0, /* unk42 */
		NULL, /* skeletonTemplate */
		NULL, /* unk48 */
		NULL, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0x00, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x0, /* unk54 */
		0x0, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		NULL, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x01] */
	{
		0x0, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0xE1, /* collisionRadiusSquared */
		0xF, /* collisionRadius */
		{ 0x00, 0x00 }, /* frontalArmour */
		0x0, /* sideArmour */
		0x0, /* rearArmour */
		0x0, /* unk14 */
		0x01, /* collisionFlags */
		0x00, /* pad17 */
		D_80147F48_156EF8, /* unk18 */
		0x46, /* weapon1 */
		0x0, /* gun1X */
		0x28, /* gun1Y */
		0x0, /* gun1Z */
		0x0, /* unk26 */
		0x1, /* weapon2 */
		0x0, /* gun2X */
		0x28, /* gun2Y */
		0x0, /* gun2Z */
		0x96, /* mass */
		0x1E, /* unk34 */
		0x1E, /* unk36 */
		0x32, /* collisionHeight */
		0x1E, /* unk3A */
		0x800, /* maxAimPitch */
		0x8, /* acceleration */
		0x0, /* unk40 */
		0x800, /* unk42 */
		NULL, /* skeletonTemplate */
		func_800ACE40_BBDF0, /* unk48 */
		(void *)func_800ACC5C_BBC0C, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0x64, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x8011403A, /* unk54 */
		0x0, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		OnDeathHandlerHuman, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x02] */
	{
		0x503CE20, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x384, /* collisionRadiusSquared */
		0x1E, /* collisionRadius */
		{ 0x00, 0x00 }, /* frontalArmour */
		0x0, /* sideArmour */
		0x0, /* rearArmour */
		0x19, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		D_80147F50_156F00, /* unk18 */
		0x0, /* weapon1 */
		0x0, /* gun1X */
		0x0, /* gun1Y */
		0x0, /* gun1Z */
		0x0, /* unk26 */
		0x0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0x12C, /* mass */
		0x1E, /* unk34 */
		0x28, /* unk36 */
		0x1E, /* collisionHeight */
		0xF, /* unk3A */
		0x800, /* maxAimPitch */
		0x8, /* acceleration */
		0x0, /* unk40 */
		0x800, /* unk42 */
		NULL, /* skeletonTemplate */
		func_8008E16C_9D11C, /* unk48 */
		(void *)func_8008E0D8_9D088, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0x78, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x19403A, /* unk54 */
		0x0, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_80089A2C_989DC, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x03] */
	{
		0xB04A618, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x3840, /* collisionRadiusSquared */
		0x78, /* collisionRadius */
		{ 0x00, 0x0A }, /* frontalArmour */
		0x0, /* sideArmour */
		0x0, /* rearArmour */
		0xC8, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		D_80147F6C_156F1C, /* unk18 */
		0x56, /* weapon1 */
		0x0, /* gun1X */
		0xFFB5, /* gun1Y */
		0xFFD8, /* gun1Z */
		0x0, /* unk26 */
		0x0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0x578, /* mass */
		0x8F, /* unk34 */
		0x13F, /* unk36 */
		0x64, /* collisionHeight */
		0x31, /* unk3A */
		0x2000, /* maxAimPitch */
		0x8, /* acceleration */
		0x400, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003A7E0_3B3E0, /* skeletonTemplate */
		func_8008F9E4_9E994, /* unk48 */
		(void *)func_8008F818_9E7C8, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0x64, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x18803D, /* unk54 */
		0x1F4, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		OnDeathHandlerScout, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x04] */
	{
		0xB04A6D0, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x2710, /* collisionRadiusSquared */
		0x64, /* collisionRadius */
		{ 0x00, 0x14 }, /* frontalArmour */
		0x0, /* sideArmour */
		0x0, /* rearArmour */
		0x96, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		D_80147FC8_156F78, /* unk18 */
		0x3B, /* weapon1 */
		0x0, /* gun1X */
		0x0, /* gun1Y */
		0x0, /* gun1Z */
		0x0, /* unk26 */
		0x0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0x5DC, /* mass */
		0x50, /* unk34 */
		0xC3, /* unk36 */
		0x54, /* collisionHeight */
		0x4A, /* unk3A */
		0x800, /* maxAimPitch */
		0xC, /* acceleration */
		0xC0, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003A560_3B160, /* skeletonTemplate */
		func_800920C0_A1070, /* unk48 */
		(void *)func_80091E70_A0E20, /* unk4C */
		0x01, /* walkerTypeIndex */
		0x64, /* unk51 */
		0x46, /* unk52 */
		0x00, /* unk53 */
		0x30003E, /* unk54 */
		0x28, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_8008B190_9A140, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x05] */
	{
		0x0, /* modelDL */
		{ 0x00, 0x00, 0x00, 0x00 }, /* pad4 */
		0x0, /* collisionRadiusSquared */
		0x0, /* collisionRadius */
		{ 0x00, 0x00 }, /* frontalArmour */
		0x0, /* sideArmour */
		0x0, /* rearArmour */
		0x0, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		0, /* unk18 */
		0x0, /* weapon1 */
		0x0, /* gun1X */
		0x0, /* gun1Y */
		0x0, /* gun1Z */
		0x0, /* unk26 */
		0x0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0x0, /* mass */
		0x0, /* unk34 */
		0x0, /* unk36 */
		0x0, /* collisionHeight */
		0x0, /* unk3A */
		0x0, /* maxAimPitch */
		0x0, /* acceleration */
		0x0, /* unk40 */
		0x0, /* unk42 */
		NULL, /* skeletonTemplate */
		NULL, /* unk48 */
		NULL, /* unk4C */
		0x00, /* walkerTypeIndex */
		0x00, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x0, /* unk54 */
		0x0, /* unk58 */
		0x00, /* armourIndex */
		0x00, /* pad5B */
		NULL, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x06] */
	{
		0xB04AA60, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x3840, /* collisionRadiusSquared */
		0x78, /* collisionRadius */
		{ 0x00, 0x14 }, /* frontalArmour */
		0xA, /* sideArmour */
		0x0, /* rearArmour */
		0x96, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		D_801480F0_1570A0, /* unk18 */
		0x5D, /* weapon1 */
		0x0, /* gun1X */
		0xFFCE, /* gun1Y */
		0x64, /* gun1Z */
		0x0, /* unk26 */
		0x0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0xBB8, /* mass */
		0x50, /* unk34 */
		0xB4, /* unk36 */
		0x3C, /* collisionHeight */
		0xA0, /* unk3A */
		0x2000, /* maxAimPitch */
		0x10, /* acceleration */
		0x200, /* unk40 */
		0x1F4, /* unk42 */
		(void *)D_8003B5E0_3C1E0, /* skeletonTemplate */
		func_802D6684_255DC4, /* unk48 */
		(void *)func_802D6824_255F64, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0x64, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x4018843D, /* unk54 */
		0x1C2, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_8008C0F8_9B0A8, /* onDeath */
		{ 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x07] */
	{
		0xB04A8F8, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x7390, /* collisionRadiusSquared */
		0xAC, /* collisionRadius */
		{ 0x00, 0x19 }, /* frontalArmour */
		0x19, /* sideArmour */
		0x0, /* rearArmour */
		0x1F4, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		D_80147FEC_156F9C, /* unk18 */
		0xD, /* weapon1 */
		0x69, /* gun1X */
		0x84, /* gun1Y */
		0xB4, /* gun1Z */
		0x0, /* unk26 */
		0x38, /* weapon2 */
		0x82, /* gun2X */
		0x46, /* gun2Y */
		0xB3, /* gun2Z */
		0x898, /* mass */
		0xC8, /* unk34 */
		0x118, /* unk36 */
		0x112, /* collisionHeight */
		0xC8, /* unk3A */
		0x17E8, /* maxAimPitch */
		0x0, /* acceleration */
		0x0, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003AAA0_3B6A0, /* skeletonTemplate */
		func_802D6890_255FD0, /* unk48 */
		(void *)func_800800DC_8F08C, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0x78, /* unk51 */
		0x14, /* unk52 */
		0x00, /* unk53 */
		0xC038423E, /* unk54 */
		0x0, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802D736C_256AAC, /* onDeath */
		{ 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x08] */
	{
		0xB04AD60, /* modelDL */
		{ 0x00, 0x00, 0x00, 0x00 }, /* pad4 */
		0x9C4, /* collisionRadiusSquared */
		0x32, /* collisionRadius */
		{ 0x00, 0x32 }, /* frontalArmour */
		0x0, /* sideArmour */
		0x0, /* rearArmour */
		0x2EE, /* unk14 */
		0x10, /* collisionFlags */
		0x00, /* pad17 */
		D_801481DC_15718C, /* unk18 */
		0x65, /* weapon1 */
		0xC, /* gun1X */
		0x3A, /* gun1Y */
		0xAA, /* gun1Z */
		0x0, /* unk26 */
		0x0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0x7D00, /* mass */
		0x64, /* unk34 */
		0x64, /* unk36 */
		0x32, /* collisionHeight */
		0x96, /* unk3A */
		0x800, /* maxAimPitch */
		0x20, /* acceleration */
		0x300, /* unk40 */
		0x400, /* unk42 */
		NULL, /* skeletonTemplate */
		func_802DA878_259FB8, /* unk48 */
		(void *)func_802DA878_259FB8, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0xC8, /* unk51 */
		0xFF, /* unk52 */
		0x00, /* unk53 */
		0x420047E, /* unk54 */
		0x0, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802DAAF0_25A230, /* onDeath */
		{ 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x09] */
	{
		0xB04ACA8, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x57E4, /* collisionRadiusSquared */
		0x96, /* collisionRadius */
		{ 0x00, 0x32 }, /* frontalArmour */
		0x0, /* sideArmour */
		0x0, /* rearArmour */
		0x2EE, /* unk14 */
		0x10, /* collisionFlags */
		0x00, /* pad17 */
		D_801481DC_15718C, /* unk18 */
		0x65, /* weapon1 */
		0xC, /* gun1X */
		0x3A, /* gun1Y */
		0xAA, /* gun1Z */
		0x0, /* unk26 */
		0x0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0x7D00, /* mass */
		0xC8, /* unk34 */
		0xC8, /* unk36 */
		0x12C, /* collisionHeight */
		0x96, /* unk3A */
		0x800, /* maxAimPitch */
		0x20, /* acceleration */
		0x300, /* unk40 */
		0x400, /* unk42 */
		(void *)D_8003B0A0_3BCA0, /* skeletonTemplate */
		func_802DA878_259FB8, /* unk48 */
		(void *)func_802DA878_259FB8, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0xC8, /* unk51 */
		0xFF, /* unk52 */
		0x00, /* unk53 */
		0x420047E, /* unk54 */
		0x0, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802DAAF0_25A230, /* onDeath */
		{ 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x0A] */
	{
		0xB04A9C8, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x1900, /* collisionRadiusSquared */
		0x50, /* collisionRadius */
		{ 0x00, 0x0F }, /* frontalArmour */
		0xF, /* sideArmour */
		0xF, /* rearArmour */
		0xFA, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		D_80148100_1570B0, /* unk18 */
		0x38, /* weapon1 */
		0x28, /* gun1X */
		0xA, /* gun1Y */
		0x0, /* gun1Z */
		0x0, /* unk26 */
		0x0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0x1F4, /* mass */
		0x5C, /* unk34 */
		0x38, /* unk36 */
		0x78, /* collisionHeight */
		0x23, /* unk3A */
		0x800, /* maxAimPitch */
		0x20, /* acceleration */
		0x320, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003B6A0_3C2A0, /* skeletonTemplate */
		func_802D5D08_255448, /* unk48 */
		(void *)func_802D5CA8_2553E8, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0xC8, /* unk51 */
		0x50, /* unk52 */
		0x00, /* unk53 */
		0x401AC53F, /* unk54 */
		0x258, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802D6138_255878, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x0B] */
	{
		0xB04A728, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x3D09, /* collisionRadiusSquared */
		0x7D, /* collisionRadius */
		{ 0x00, 0x32 }, /* frontalArmour */
		0x0, /* sideArmour */
		0xA, /* rearArmour */
		0x2EE, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		D_80148044_156FF4, /* unk18 */
		0x3D, /* weapon1 */
		0x0, /* gun1X */
		0xFF83, /* gun1Y */
		0xF5, /* gun1Z */
		0x0, /* unk26 */
		0x10, /* weapon2 */
		0x0, /* gun2X */
		0x55, /* gun2Y */
		0xD2, /* gun2Z */
		0x7D00, /* mass */
		0x79, /* unk34 */
		0x79, /* unk36 */
		0x102, /* collisionHeight */
		0xC8, /* unk3A */
		0xC00, /* maxAimPitch */
		0x12, /* acceleration */
		0x100, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003AD80_3B980, /* skeletonTemplate */
		func_802D803C_25777C, /* unk48 */
		(void *)func_800800DC_8F08C, /* unk4C */
		0x06, /* walkerTypeIndex */
		0xC8, /* unk51 */
		0x96, /* unk52 */
		0x00, /* unk53 */
		0x2A043E, /* unk54 */
		0x78, /* unk58 */
		0x01, /* armourIndex */
		0x00, /* pad5B */
		func_802D86D8_257E18, /* onDeath */
		{ 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x0C] */
	{
		0xB04A840, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x77A1, /* collisionRadiusSquared */
		0xAF, /* collisionRadius */
		{ 0x00, 0x32 }, /* frontalArmour */
		0x1E, /* sideArmour */
		0xA, /* rearArmour */
		0x3E8, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		D_80148050_157000, /* unk18 */
		0x2F, /* weapon1 */
		0xAA, /* gun1X */
		0x7, /* gun1Y */
		0x186, /* gun1Z */
		0x0, /* unk26 */
		0x48, /* weapon2 */
		0x0, /* gun2X */
		0x12C, /* gun2Y */
		0xFF9C, /* gun2Z */
		0x7D00, /* mass */
		0x93, /* unk34 */
		0x93, /* unk36 */
		0x161, /* collisionHeight */
		0xFA, /* unk3A */
		0x800, /* maxAimPitch */
		0x12, /* acceleration */
		0x100, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003AE30_3BA30, /* skeletonTemplate */
		func_802D83D0_257B10, /* unk48 */
		(void *)func_800800DC_8F08C, /* unk4C */
		0x07, /* walkerTypeIndex */
		0x64, /* unk51 */
		0xFF, /* unk52 */
		0x00, /* unk53 */
		0x32063E, /* unk54 */
		0xA0, /* unk58 */
		0x01, /* armourIndex */
		0x00, /* pad5B */
		func_802D9038_258778, /* onDeath */
		{ 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x0D] */
	{
		0x0, /* modelDL */
		{ 0x00, 0x00, 0x00, 0x00 }, /* pad4 */
		0x0, /* collisionRadiusSquared */
		0x0, /* collisionRadius */
		{ 0x00, 0x00 }, /* frontalArmour */
		0x0, /* sideArmour */
		0x0, /* rearArmour */
		0x0, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		0, /* unk18 */
		0x0, /* weapon1 */
		0x0, /* gun1X */
		0x0, /* gun1Y */
		0x0, /* gun1Z */
		0x0, /* unk26 */
		0x0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0x0, /* mass */
		0x0, /* unk34 */
		0x0, /* unk36 */
		0x0, /* collisionHeight */
		0x0, /* unk3A */
		0x0, /* maxAimPitch */
		0x0, /* acceleration */
		0x0, /* unk40 */
		0x0, /* unk42 */
		NULL, /* skeletonTemplate */
		NULL, /* unk48 */
		NULL, /* unk4C */
		0x00, /* walkerTypeIndex */
		0x00, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x0, /* unk54 */
		0x0, /* unk58 */
		0x00, /* armourIndex */
		0x00, /* pad5B */
		NULL, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x0E] */
	{
		0xB04AAA0, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x9C4, /* collisionRadiusSquared */
		0x32, /* collisionRadius */
		{ 0x00, 0x0A }, /* frontalArmour */
		0xA, /* sideArmour */
		0xA, /* rearArmour */
		0x64, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		D_80147FD0_156F80, /* unk18 */
		0x3A, /* weapon1 */
		0x0, /* gun1X */
		0x0, /* gun1Y */
		0x0, /* gun1Z */
		0x0, /* unk26 */
		0x54, /* weapon2 */
		0x0, /* gun2X */
		0xFFFC, /* gun2Y */
		0x7A, /* gun2Z */
		0x1C2, /* mass */
		0x30, /* unk34 */
		0x6E, /* unk36 */
		0x1E, /* collisionHeight */
		0x10, /* unk3A */
		0x800, /* maxAimPitch */
		0x10, /* acceleration */
		0xA0, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003A5F0_3B1F0, /* skeletonTemplate */
		func_80093438_A23E8, /* unk48 */
		(void *)func_8009335C_A230C, /* unk4C */
		0x00, /* walkerTypeIndex */
		0x64, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x10043E, /* unk54 */
		0x28, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_80089FAC_98F5C, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x0F] */
	{
		0x0, /* modelDL */
		{ 0x00, 0x00, 0x00, 0x00 }, /* pad4 */
		0x0, /* collisionRadiusSquared */
		0x0, /* collisionRadius */
		{ 0x00, 0x00 }, /* frontalArmour */
		0x0, /* sideArmour */
		0x0, /* rearArmour */
		0x0, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		0, /* unk18 */
		0x0, /* weapon1 */
		0x0, /* gun1X */
		0x0, /* gun1Y */
		0x0, /* gun1Z */
		0x0, /* unk26 */
		0x0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0x0, /* mass */
		0x0, /* unk34 */
		0x0, /* unk36 */
		0x0, /* collisionHeight */
		0x0, /* unk3A */
		0x0, /* maxAimPitch */
		0x0, /* acceleration */
		0x0, /* unk40 */
		0x0, /* unk42 */
		NULL, /* skeletonTemplate */
		NULL, /* unk48 */
		NULL, /* unk4C */
		0x00, /* walkerTypeIndex */
		0x00, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x0, /* unk54 */
		0x0, /* unk58 */
		0x00, /* armourIndex */
		0x00, /* pad5B */
		NULL, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x10] */
	/* Mod: "Photon Scout", built from type 0x03 */
	{
		0xB04A618, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x7E90, /* collisionRadiusSquared */
		0xB4, /* collisionRadius */
		{ 0x00, 0x0A }, /* frontalArmour */
		0x0, /* sideArmour */
		0x0, /* rearArmour */
		0xC8, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		NULL, /* unk18 */
		0x21, /* weapon1 */
		0x0, /* gun1X */
		0xFFB5, /* gun1Y */
		0xFFD8, /* gun1Z */
		0x0, /* unk26 */
		0x0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0x578, /* mass */
		0xD6, /* unk34 */
		0x1DE, /* unk36 */
		0x64, /* collisionHeight */
		0x40, /* unk3A */
		0x2000, /* maxAimPitch */
		0x8, /* acceleration */
		0x400, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003A7E0_3B3E0, /* skeletonTemplate */
		func_8008F9E4_9E994, /* unk48 */
		(void *)func_8008F818_9E7C8, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0x64, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x18803D, /* unk54 */
		0x1F4, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		OnDeathHandlerScout, /* onDeath */
		{ 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x11] */
	/* Mod: "Kamikaze", built from type 0x0E with the Torabug's body */
	{
		0xB04A9C8, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0xE10, /* collisionRadiusSquared */
		0x3C, /* collisionRadius */
		{ 0x00, 0x0A }, /* frontalArmour */
		0xA, /* sideArmour */
		0xA, /* rearArmour */
		0x96, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		NULL, /* unk18 */
		0x47, /* weapon1 */
		0x0, /* gun1X */
		0x0, /* gun1Y */
		0x0, /* gun1Z */
		0x0, /* unk26 */
		0x0, /* weapon2 */
		0x0, /* gun2X */
		0xFFFC, /* gun2Y */
		0x7A, /* gun2Z */
		0x1C2, /* mass */
		0x45, /* unk34 */
		0x2A, /* unk36 */
		0x3C, /* collisionHeight */
		0x8, /* unk3A */
		0x800, /* maxAimPitch */
		0x10, /* acceleration */
		0xE0, /* unk40 */
		0x200, /* unk42 */
		(void *)modDroneTorabugParts, /* skeletonTemplate */
		func_80093438_A23E8, /* unk48 */
		(void *)func_8009335C_A230C, /* unk4C */
		0x00, /* walkerTypeIndex */
		0x64, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x10043E, /* unk54 */
		0x32, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_80089FAC_98F5C, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x12] */
	{
		0x5040770, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x144, /* collisionRadiusSquared */
		0x12, /* collisionRadius */
		{ 0x00, 0x50 }, /* frontalArmour */
		0x50, /* sideArmour */
		0x50, /* rearArmour */
		0x7D0, /* unk14 */
		0x01, /* collisionFlags */
		0x00, /* pad17 */
		D_80148180_157130, /* unk18 */
		0x5, /* weapon1 */
		0x0, /* gun1X */
		0x46, /* gun1Y */
		0x0, /* gun1Z */
		0x0, /* unk26 */
		0x1, /* weapon2 */
		0x0, /* gun2X */
		0x46, /* gun2Y */
		0x0, /* gun2Z */
		0xC8, /* mass */
		0x28, /* unk34 */
		0x28, /* unk36 */
		0x46, /* collisionHeight */
		0x64, /* unk3A */
		0x17E8, /* maxAimPitch */
		0x10, /* acceleration */
		0x180, /* unk40 */
		0x200, /* unk42 */
		NULL, /* skeletonTemplate */
		func_800ADB4C_BCAFC, /* unk48 */
		(void *)func_800ADAF8_BCAA8, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0x64, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x8019003C, /* unk54 */
		0x0, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_80089D04_98CB4, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x13] */
	/* Mod: "Steel Drone", built from type 0x0E */
	{
		0xB04AAA0, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x1210, /* collisionRadiusSquared */
		0x44, /* collisionRadius */
		{ 0x00, 0x0A }, /* frontalArmour */
		0xA, /* sideArmour */
		0xA, /* rearArmour */
		0xFA, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		NULL, /* unk18 */
		0x3B, /* weapon1 */
		0x0, /* gun1X */
		0x0, /* gun1Y */
		0x0, /* gun1Z */
		0x0, /* unk26 */
		0x54, /* weapon2 */
		0x0, /* gun2X */
		0xFFFC, /* gun2Y */
		0x7A, /* gun2Z */
		0x1C2, /* mass */
		0x42, /* unk34 */
		0x97, /* unk36 */
		0x1E, /* collisionHeight */
		0x30, /* unk3A */
		0x800, /* maxAimPitch */
		0x10, /* acceleration */
		0x80, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003A5F0_3B1F0, /* skeletonTemplate */
		func_80093438_A23E8, /* unk48 */
		(void *)func_8009335C_A230C, /* unk4C */
		0x00, /* walkerTypeIndex */
		0x64, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x10043E, /* unk54 */
		0x28, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_80089FAC_98F5C, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x14] */
	{
		0x0, /* modelDL */
		{ 0x00, 0x00, 0x00, 0x00 }, /* pad4 */
		0x0, /* collisionRadiusSquared */
		0x0, /* collisionRadius */
		{ 0x00, 0x00 }, /* frontalArmour */
		0x0, /* sideArmour */
		0x0, /* rearArmour */
		0x0, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		0, /* unk18 */
		0x0, /* weapon1 */
		0x0, /* gun1X */
		0x0, /* gun1Y */
		0x0, /* gun1Z */
		0x0, /* unk26 */
		0x0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0x0, /* mass */
		0x0, /* unk34 */
		0x0, /* unk36 */
		0x0, /* collisionHeight */
		0x0, /* unk3A */
		0x0, /* maxAimPitch */
		0x0, /* acceleration */
		0x0, /* unk40 */
		0x0, /* unk42 */
		NULL, /* skeletonTemplate */
		NULL, /* unk48 */
		NULL, /* unk4C */
		0x00, /* walkerTypeIndex */
		0x00, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x0, /* unk54 */
		0x0, /* unk58 */
		0x00, /* armourIndex */
		0x00, /* pad5B */
		NULL, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x15] */
	{
		0xB04AAF8, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x57E4, /* collisionRadiusSquared */
		0x96, /* collisionRadius */
		{ 0x00, 0x14 }, /* frontalArmour */
		0xA, /* sideArmour */
		0x0, /* rearArmour */
		0x12C, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		D_801480F8_1570A8, /* unk18 */
		0x54, /* weapon1 */
		0x41, /* gun1X */
		0xFFDD, /* gun1Y */
		0x8C, /* gun1Z */
		0x0, /* unk26 */
		0x5D, /* weapon2 */
		0x0, /* gun2X */
		0xFF8E, /* gun2Y */
		0x64, /* gun2Z */
		0xFA0, /* mass */
		0xA0, /* unk34 */
		0x122, /* unk36 */
		0x64, /* collisionHeight */
		0xC8, /* unk3A */
		0x2000, /* maxAimPitch */
		0x10, /* acceleration */
		0x300, /* unk40 */
		0x2BC, /* unk42 */
		(void *)D_8003B600_3C200, /* skeletonTemplate */
		func_802D9510_258C50, /* unk48 */
		(void *)func_802D998C_2590CC, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0x64, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x401A853D, /* unk54 */
		0x190, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_8008C0F8_9B0A8, /* onDeath */
		{ 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x16] */
	{
		0xB04AB50, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x1324, /* collisionRadiusSquared */
		0x46, /* collisionRadius */
		{ 0x00, 0x00 }, /* frontalArmour */
		0x32, /* sideArmour */
		0x32, /* rearArmour */
		0xBB8, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		D_80148138_1570E8, /* unk18 */
		0xD, /* weapon1 */
		0x46, /* gun1X */
		0x41, /* gun1Y */
		0x32, /* gun1Z */
		0x0, /* unk26 */
		0x20, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0x7D00, /* mass */
		0x50, /* unk34 */
		0x8C, /* unk36 */
		0x4E, /* collisionHeight */
		0x1F4, /* unk3A */
		0xC00, /* maxAimPitch */
		0x40, /* acceleration */
		0x800, /* unk40 */
		0x3E8, /* unk42 */
		(void *)D_8003B220_3BE20, /* skeletonTemplate */
		func_80093C7C_A2C2C, /* unk48 */
		(void *)func_8008735C_9630C, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0xC8, /* unk51 */
		0xFF, /* unk52 */
		0x00, /* unk53 */
		0x6018463C, /* unk54 */
		0x23, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_8008C8B8_9B868, /* onDeath */
		{ 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x17] */
	{
		0x5037D10, /* modelDL */
		{ 0x00, 0x00, 0x00, 0x00 }, /* pad4 */
		0x4C90, /* collisionRadiusSquared */
		0x8C, /* collisionRadius */
		{ 0x00, 0x14 }, /* frontalArmour */
		0x14, /* sideArmour */
		0x14, /* rearArmour */
		0xFA, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		D_80148090_157040, /* unk18 */
		0x2F, /* weapon1 */
		0x0, /* gun1X */
		0x78, /* gun1Y */
		0x32, /* gun1Z */
		0x0, /* unk26 */
		0x0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0x7D0, /* mass */
		0x50, /* unk34 */
		0x50, /* unk36 */
		0x64, /* collisionHeight */
		0x14C, /* unk3A */
		0x800, /* maxAimPitch */
		0x40, /* acceleration */
		0x0, /* unk40 */
		0x100, /* unk42 */
		(void *)D_8003B460_3C060, /* skeletonTemplate */
		func_80094BE0_A3B90, /* unk48 */
		(void *)func_800800DC_8F08C, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0x78, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x481A4409, /* unk54 */
		0x0, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_8008BF8C_9AF3C, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x18] */
	{
		0x5037250, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x11251, /* collisionRadiusSquared */
		0x109, /* collisionRadius */
		{ 0x00, 0x32 }, /* frontalArmour */
		0x32, /* sideArmour */
		0x32, /* rearArmour */
		0x7D0, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		D_8014807C_15702C, /* unk18 */
		0x48, /* weapon1 */
		0x0, /* gun1X */
		0x241, /* gun1Y */
		0x0, /* gun1Z */
		0x0, /* unk26 */
		0x0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0x7FFF, /* mass */
		0x2BB, /* unk34 */
		0x2BB, /* unk36 */
		0x2ED, /* collisionHeight */
		0x298, /* unk3A */
		0x800, /* maxAimPitch */
		0x0, /* acceleration */
		0x0, /* unk40 */
		0x0, /* unk42 */
		NULL, /* skeletonTemplate */
		func_80094B4C_A3AFC, /* unk48 */
		(void *)func_800800DC_8F08C, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0x78, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x481A403C, /* unk54 */
		0x0, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_8008BC58_9AC08, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x19] */
	{
		0xB04A5C0, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x57E4, /* collisionRadiusSquared */
		0x96, /* collisionRadius */
		{ 0x00, 0x0A }, /* frontalArmour */
		0x3C, /* sideArmour */
		0x3C, /* rearArmour */
		0x320, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		D_80148010_156FC0, /* unk18 */
		0x47, /* weapon1 */
		0x0, /* gun1X */
		0x3C, /* gun1Y */
		0x87, /* gun1Z */
		0x0, /* unk26 */
		0x59, /* weapon2 */
		0x0, /* gun2X */
		0x32, /* gun2Y */
		0xFFCE, /* gun2Z */
		0xA8C, /* mass */
		0x78, /* unk34 */
		0x11E, /* unk36 */
		0x7D, /* collisionHeight */
		0xCF, /* unk3A */
		0x800, /* maxAimPitch */
		0xC, /* acceleration */
		0x80, /* unk40 */
		0x100, /* unk42 */
		(void *)D_8003A690_3B290, /* skeletonTemplate */
		func_80091220_A01D0, /* unk48 */
		(void *)func_800908C4_9F874, /* unk4C */
		0x02, /* walkerTypeIndex */
		0x78, /* unk51 */
		0x1E, /* unk52 */
		0x00, /* unk53 */
		0x2C003E, /* unk54 */
		0x50, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_8008A3EC_9939C, /* onDeath */
		{ 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x1A] */
	{
		0xB04A9F0, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x15F90, /* collisionRadiusSquared */
		0x12C, /* collisionRadius */
		{ 0x00, 0x32 }, /* frontalArmour */
		0x64, /* sideArmour */
		0x64, /* rearArmour */
		0xBB8, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		D_8014801C_156FCC, /* unk18 */
		0x22, /* weapon1 */
		0x0, /* gun1X */
		0xDC, /* gun1Y */
		0xAA, /* gun1Z */
		0x0, /* unk26 */
		0x0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0x7FFF, /* mass */
		0x1A0, /* unk34 */
		0x29A, /* unk36 */
		0x196, /* collisionHeight */
		0x960, /* unk3A */
		0x3000, /* maxAimPitch */
		0x0, /* acceleration */
		0x0, /* unk40 */
		0x80, /* unk42 */
		(void *)D_8003A9F0_3B5F0, /* skeletonTemplate */
		func_800A4C28_B3BD8, /* unk48 */
		(void *)func_800A41B0_B3160, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0x78, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x807C403C, /* unk54 */
		0x0, /* unk58 */
		0x00, /* armourIndex */
		0x00, /* pad5B */
		OnDeathHandlerProcessor, /* onDeath */
		{ 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x1B] */
	{
		0xE016C70, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x9C40, /* collisionRadiusSquared */
		0xC8, /* collisionRadius */
		{ 0x00, 0x1E }, /* frontalArmour */
		0x32, /* sideArmour */
		0x32, /* rearArmour */
		0x1F40, /* unk14 */
		0x11, /* collisionFlags */
		0x00, /* pad17 */
		D_801482A8_157258, /* unk18 */
		0xD, /* weapon1 */
		0x0, /* gun1X */
		0xFFAB, /* gun1Y */
		0x154, /* gun1Z */
		0x0, /* unk26 */
		0x1F, /* weapon2 */
		0x0, /* gun2X */
		0xE9, /* gun2Y */
		0xDD, /* gun2Z */
		0x4E20, /* mass */
		0xFA, /* unk34 */
		0x96, /* unk36 */
		0xF0, /* collisionHeight */
		0x4E20, /* unk3A */
		0x800, /* maxAimPitch */
		0x3C, /* acceleration */
		0x480, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003A1F0_3ADF0, /* skeletonTemplate */
		func_802DC880_25BFC0, /* unk48 */
		(void *)func_802DC880_25BFC0, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0xC8, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x447A2C08, /* unk54 */
		0x12C, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802DE5E8_25DD28, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x1C] */
	{
		0xE016D60, /* modelDL */
		{ 0x0E, 0x01, 0xFF, 0xB0 }, /* pad4 */
		0x15F90, /* collisionRadiusSquared */
		0x12C, /* collisionRadius */
		{ 0x00, 0x14 }, /* frontalArmour */
		0x14, /* sideArmour */
		0x14, /* rearArmour */
		0x1388, /* unk14 */
		0x10, /* collisionFlags */
		0x00, /* pad17 */
		D_801482B0_157260, /* unk18 */
		0x60, /* weapon1 */
		0x0, /* gun1X */
		0x64, /* gun1Y */
		0x78, /* gun1Z */
		0x0, /* unk26 */
		0x0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0x4E20, /* mass */
		0x190, /* unk34 */
		0x1F4, /* unk36 */
		0x78, /* collisionHeight */
		0x7530, /* unk3A */
		0x7D0, /* maxAimPitch */
		0x20, /* acceleration */
		0x400, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003A270_3AE70, /* skeletonTemplate */
		func_802DD9C8_25D108, /* unk48 */
		(void *)func_802DD9C8_25D108, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0xC8, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x40DA0001, /* unk54 */
		0x0, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802DEC0C_25E34C, /* onDeath */
		{ 0x13, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x1D] */
	{
		0xE016E10, /* modelDL */
		{ 0x0E, 0x02, 0x03, 0xB0 }, /* pad4 */
		0x15F90, /* collisionRadiusSquared */
		0x12C, /* collisionRadius */
		{ 0x00, 0x14 }, /* frontalArmour */
		0x14, /* sideArmour */
		0x14, /* rearArmour */
		0x1388, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		D_801482C0_157270, /* unk18 */
		0x60, /* weapon1 */
		0xC8, /* gun1X */
		0xC8, /* gun1Y */
		0x78, /* gun1Z */
		0x0, /* unk26 */
		0x0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0x4E20, /* mass */
		0x190, /* unk34 */
		0x1F4, /* unk36 */
		0x78, /* collisionHeight */
		0x7530, /* unk3A */
		0x7D0, /* maxAimPitch */
		0x20, /* acceleration */
		0x400, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003A2D0_3AED0, /* skeletonTemplate */
		func_802DDA98_25D1D8, /* unk48 */
		(void *)func_802DDA98_25D1D8, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0xC8, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x40DA0001, /* unk54 */
		0x0, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802DECAC_25E3EC, /* onDeath */
		{ 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x1E] */
	{
		0xE016EC0, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x9C40, /* collisionRadiusSquared */
		0xC8, /* collisionRadius */
		{ 0x00, 0x0A }, /* frontalArmour */
		0xA, /* sideArmour */
		0xA, /* rearArmour */
		0x3E8, /* unk14 */
		0x10, /* collisionFlags */
		0x00, /* pad17 */
		D_801482D0_157280, /* unk18 */
		0x0, /* weapon1 */
		0x0, /* gun1X */
		0x0, /* gun1Y */
		0x0, /* gun1Z */
		0x0, /* unk26 */
		0x0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0x3E8, /* mass */
		0x50, /* unk34 */
		0xFA, /* unk36 */
		0x82, /* collisionHeight */
		0x7530, /* unk3A */
		0x0, /* maxAimPitch */
		0x20, /* acceleration */
		0x400, /* unk40 */
		0x40, /* unk42 */
		(void *)D_8003A330_3AF30, /* skeletonTemplate */
		func_802DDC88_25D3C8, /* unk48 */
		(void *)func_802DDC88_25D3C8, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0xC8, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x409A0001, /* unk54 */
		0x0, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802DED4C_25E48C, /* onDeath */
		{ 0x13, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x1F] */
	{
		0xE015F00, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x1081, /* collisionRadiusSquared */
		0x41, /* collisionRadius */
		{ 0x00, 0x0A }, /* frontalArmour */
		0xA, /* sideArmour */
		0xA, /* rearArmour */
		0xC8, /* unk14 */
		0x10, /* collisionFlags */
		0x00, /* pad17 */
		D_801482D0_157280, /* unk18 */
		0x0, /* weapon1 */
		0x0, /* gun1X */
		0x0, /* gun1Y */
		0x0, /* gun1Z */
		0x0, /* unk26 */
		0x0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0x64, /* mass */
		0x50, /* unk34 */
		0xFA, /* unk36 */
		0x82, /* collisionHeight */
		0x1F4, /* unk3A */
		0x0, /* maxAimPitch */
		0x20, /* acceleration */
		0x600, /* unk40 */
		0x400, /* unk42 */
		NULL, /* skeletonTemplate */
		func_802DDF50_25D690, /* unk48 */
		(void *)func_802DDF50_25D690, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0x02, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x441A0000, /* unk54 */
		0x33, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802DEE40_25E580, /* onDeath */
		{ 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x20] */
	{
		0x503CE20, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x384, /* collisionRadiusSquared */
		0x1E, /* collisionRadius */
		{ 0x00, 0x00 }, /* frontalArmour */
		0x0, /* sideArmour */
		0x0, /* rearArmour */
		0x19, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		D_80147F54_156F04, /* unk18 */
		0x0, /* weapon1 */
		0x0, /* gun1X */
		0x0, /* gun1Y */
		0x0, /* gun1Z */
		0x0, /* unk26 */
		0x0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0x12C, /* mass */
		0x1E, /* unk34 */
		0x28, /* unk36 */
		0x1E, /* collisionHeight */
		0xF, /* unk3A */
		0x800, /* maxAimPitch */
		0x8, /* acceleration */
		0x0, /* unk40 */
		0x800, /* unk42 */
		NULL, /* skeletonTemplate */
		func_8008E23C_9D1EC, /* unk48 */
		(void *)func_800873A8_96358, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0x50, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x19443A, /* unk54 */
		0x0, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_80089C40_98BF0, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x21] */
	/* Mod: "Desert Queen", built from type 0x0B */
	{
		0xB04A728, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0xF42, /* collisionRadiusSquared */
		0x3E, /* collisionRadius */
		{ 0x00, 0x00 }, /* frontalArmour */
		0x0, /* sideArmour */
		0x0, /* rearArmour */
		0x190, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		NULL, /* unk18 */
		0x3D, /* weapon1 */
		0x0, /* gun1X */
		0xFFC2, /* gun1Y */
		0x7A, /* gun1Z */
		0x0, /* unk26 */
		0xD, /* weapon2 */
		0x0, /* gun2X */
		0x2A, /* gun2Y */
		0x69, /* gun2Z */
		0x7D00, /* mass */
		0x3C, /* unk34 */
		0x3C, /* unk36 */
		0x81, /* collisionHeight */
		0x78, /* unk3A */
		0xC00, /* maxAimPitch */
		0x12, /* acceleration */
		0xC0, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003AD80_3B980, /* skeletonTemplate */
		func_802D803C_25777C, /* unk48 */
		(void *)func_800800DC_8F08C, /* unk4C */
		0x1, /* walkerTypeIndex */
		0xC8, /* unk51 */
		0x96, /* unk52 */
		0x00, /* unk53 */
		0x2A043E, /* unk54 */
		0x3C, /* unk58 */
		0x01, /* armourIndex */
		0x00, /* pad5B */
		func_802D86D8_257E18, /* onDeath */
		{ 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x22] */
	{
		0x0, /* modelDL */
		{ 0x00, 0x00, 0x00, 0x00 }, /* pad4 */
		0x0, /* collisionRadiusSquared */
		0x0, /* collisionRadius */
		{ 0x00, 0x00 }, /* frontalArmour */
		0x0, /* sideArmour */
		0x0, /* rearArmour */
		0x0, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		0, /* unk18 */
		0x0, /* weapon1 */
		0x0, /* gun1X */
		0x0, /* gun1Y */
		0x0, /* gun1Z */
		0x0, /* unk26 */
		0x0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0x0, /* mass */
		0x0, /* unk34 */
		0x0, /* unk36 */
		0x0, /* collisionHeight */
		0x0, /* unk3A */
		0x0, /* maxAimPitch */
		0x0, /* acceleration */
		0x0, /* unk40 */
		0x0, /* unk42 */
		NULL, /* skeletonTemplate */
		NULL, /* unk48 */
		NULL, /* unk4C */
		0x00, /* walkerTypeIndex */
		0x00, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x0, /* unk54 */
		0x0, /* unk58 */
		0x00, /* armourIndex */
		0x00, /* pad5B */
		NULL, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x23] */
	/* Mod: "Resonator Brain", the brain of the Doombomb (type 0x24), which is a display list of its own, at twice its size.
	 * Hovers in one place and lets off blasts like the Resonator's when the player is near (ModResonatorBrainUpdate) */
	{
		0xB046388, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x1440, /* collisionRadiusSquared */
		0x48, /* collisionRadius */
		{ 0x00, 0x00 }, /* frontalArmour */
		0x0, /* sideArmour */
		0x0, /* rearArmour */
		0x12C, /* unk14 */
		0x10, /* collisionFlags */
		0x00, /* pad17 */
		NULL, /* unk18 */
		0x0, /* weapon1 */
		0x0, /* gun1X */
		0x0, /* gun1Y */
		0x0, /* gun1Z */
		0x0, /* unk26 */
		0x0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0x7D00, /* mass */
		0x90, /* unk34 */
		0x90, /* unk36 */
		0x40, /* collisionHeight */
		0xC8, /* unk3A */
		0x800, /* maxAimPitch */
		0x0, /* acceleration */
		0x0, /* unk40 */
		0x0, /* unk42 */
		NULL, /* skeletonTemplate */
		ModResonatorBrainUpdate, /* unk48 */
		(void *)func_800800DC_8F08C, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0xC8, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x1A043D, /* unk54 */
		0x82, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_80089FAC_98F5C, /* onDeath */
		{ 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x24] */
	{
		0xB04AC80, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x57E4, /* collisionRadiusSquared */
		0x96, /* collisionRadius */
		{ 0x00, 0x00 }, /* frontalArmour */
		0x0, /* sideArmour */
		0x0, /* rearArmour */
		0xC8, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		D_80148194_157144, /* unk18 */
		0x47, /* weapon1 */
		0x0, /* gun1X */
		0x66, /* gun1Y */
		0x0, /* gun1Z */
		0x0, /* unk26 */
		0x0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0xC8, /* mass */
		0xA0, /* unk34 */
		0x3C, /* unk36 */
		0x7E, /* collisionHeight */
		0x898, /* unk3A */
		0x800, /* maxAimPitch */
		0x0, /* acceleration */
		0x0, /* unk40 */
		0x0, /* unk42 */
		(void *)D_8003AEA0_3BAA0, /* skeletonTemplate */
		func_802DAEDC_25A61C, /* unk48 */
		(void *)func_800800DC_8F08C, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0x00, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x1A400C, /* unk54 */
		0x0, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802DB6B0_25ADF0, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x25] */
	/* Mod: "Blood Brain", the head of the Processor (type 0x1A) with its long brain, which is a display list of its own, at 3/4
	 * of its size on Warrior2's legs. Runs up to the player and pours blood over him from its mouth (ModBloodBrainUpdate).
	 * It hangs below its legs' joints, so collision flag 0x10 has its height count downwards too */
	{
		0xB040408, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x4204, /* collisionRadiusSquared */
		0x82, /* collisionRadius */
		{ 0x00, 0x00 }, /* frontalArmour */
		0x0, /* sideArmour */
		0x0, /* rearArmour */
		0x15E, /* unk14 */
		0x10, /* collisionFlags */
		0x00, /* pad17 */
		NULL, /* unk18 */
		0x0, /* weapon1 */
		0x3, /* gun1X */
		0xFFC8, /* gun1Y */
		0x83, /* gun1Z */
		0x0, /* unk26 */
		0x0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0xA8C, /* mass */
		0x6F, /* unk34 */
		0x142, /* unk36 */
		0x50, /* collisionHeight */
		0x7D, /* unk3A */
		0x1000, /* maxAimPitch */
		0x20, /* acceleration */
		0x200, /* unk40 */
		0x300, /* unk42 */
		NULL, /* skeletonTemplate */
		ModBloodBrainUpdate, /* unk48 */
		(void *)func_8009335C_A230C, /* unk4C */
		0x04, /* walkerTypeIndex */
		0x64, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x18043E, /* unk54 */
		0x8C, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_80089FAC_98F5C, /* onDeath */
		{ 0x09, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x26] */
	{
		0x0, /* modelDL */
		{ 0x00, 0x00, 0x00, 0x00 }, /* pad4 */
		0x0, /* collisionRadiusSquared */
		0x0, /* collisionRadius */
		{ 0x00, 0x00 }, /* frontalArmour */
		0x0, /* sideArmour */
		0x0, /* rearArmour */
		0x0, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		0, /* unk18 */
		0x0, /* weapon1 */
		0x0, /* gun1X */
		0x0, /* gun1Y */
		0x0, /* gun1Z */
		0x0, /* unk26 */
		0x0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0x0, /* mass */
		0x0, /* unk34 */
		0x0, /* unk36 */
		0x0, /* collisionHeight */
		0x0, /* unk3A */
		0x0, /* maxAimPitch */
		0x0, /* acceleration */
		0x0, /* unk40 */
		0x0, /* unk42 */
		NULL, /* skeletonTemplate */
		NULL, /* unk48 */
		NULL, /* unk4C */
		0x00, /* walkerTypeIndex */
		0x00, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x0, /* unk54 */
		0x0, /* unk58 */
		0x00, /* armourIndex */
		0x00, /* pad5B */
		NULL, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x27] */
	/* Mod: "Baby Scorpion", built from type 0x0C. Its laser bolts do about a third of the damage of the base's weapons */
	{
		0xB04A840, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x2584, /* collisionRadiusSquared */
		0x62, /* collisionRadius */
		{ 0x00, 0x00 }, /* frontalArmour */
		0x0, /* sideArmour */
		0x0, /* rearArmour */
		0x96, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		NULL, /* unk18 */
		0x55, /* weapon1 */
		0xAA, /* gun1X */
		0x7, /* gun1Y */
		0x186, /* gun1Z */
		0x0, /* unk26 */
		0x54, /* weapon2 */
		0x0, /* gun2X */
		0x12C, /* gun2Y */
		0xFF9C, /* gun2Z */
		0x7D00, /* mass */
		0x52, /* unk34 */
		0x52, /* unk36 */
		0x161, /* collisionHeight */
		0x50, /* unk3A */
		0x800, /* maxAimPitch */
		0x12, /* acceleration */
		0x200, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003AE30_3BA30, /* skeletonTemplate */
		func_802D83D0_257B10, /* unk48 */
		(void *)func_800800DC_8F08C, /* unk4C */
		0x07, /* walkerTypeIndex */
		0x64, /* unk51 */
		0xFF, /* unk52 */
		0x00, /* unk53 */
		0x32063E, /* unk54 */
		0x5A, /* unk58 */
		0x01, /* armourIndex */
		0x00, /* pad5B */
		func_802D9038_258778, /* onDeath */
		{ 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x28] */
	/* Mod: "Shotgun Walker", the gun emplacement's model (type 0x17) at 7/16 of its size, walking on the smallest legs there
	 * are. Fires the shotgun, one shot at a time */
	{
		0x5037D10, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0xE89, /* collisionRadiusSquared */
		0x3D, /* collisionRadius */
		{ 0x00, 0x0F }, /* frontalArmour */
		0x0, /* sideArmour */
		0x0, /* rearArmour */
		0x12C, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		NULL, /* unk18 */
		0x2, /* weapon1 */
		0x2, /* gun1X */
		0x3B, /* gun1Y */
		0x15, /* gun1Z */
		0x0, /* unk26 */
		0x0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0x3E8, /* mass */
		0x58, /* unk34 */
		0x33, /* unk36 */
		0x47, /* collisionHeight */
		0x50, /* unk3A */
		0x1000, /* maxAimPitch */
		0xC, /* acceleration */
		0xA0, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003B460_3C060, /* skeletonTemplate */
		ModWalkingGunnerUpdate, /* unk48 */
		(void *)func_800873A8_96358, /* unk4C */
		0x00, /* walkerTypeIndex */
		0x64, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x4010043E, /* unk54 */
		0x28, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_80089FAC_98F5C, /* onDeath */
		{ 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x29] */
	/* Mod: "Wasp", built from type 0x15 */
	{
		0xB04AAF8, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x21C9, /* collisionRadiusSquared */
		0x5D, /* collisionRadius */
		{ 0x00, 0x14 }, /* frontalArmour */
		0xA, /* sideArmour */
		0x0, /* rearArmour */
		0x96, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		NULL, /* unk18 */
		0x38, /* weapon1 */
		0x41, /* gun1X */
		0xFFDD, /* gun1Y */
		0x8C, /* gun1Z */
		0x0, /* unk26 */
		0x0, /* weapon2 */
		0x0, /* gun2X */
		0xFF8E, /* gun2Y */
		0x64, /* gun2Z */
		0xFA0, /* mass */
		0x64, /* unk34 */
		0xB5, /* unk36 */
		0x64, /* collisionHeight */
		0x50, /* unk3A */
		0x2000, /* maxAimPitch */
		0x10, /* acceleration */
		0x500, /* unk40 */
		0x2BC, /* unk42 */
		(void *)D_8003B600_3C200, /* skeletonTemplate */
		func_802D9510_258C50, /* unk48 */
		(void *)func_802D998C_2590CC, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0x64, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x401A853D, /* unk54 */
		0x190, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_8008C0F8_9B0A8, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x2A] */
	/* Mod: "Locust Swarmer", built from type 0x06 */
	{
		0xB04AA60, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x15F9, /* collisionRadiusSquared */
		0x4B, /* collisionRadius */
		{ 0x00, 0x14 }, /* frontalArmour */
		0xA, /* sideArmour */
		0x0, /* rearArmour */
		0x96, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		NULL, /* unk18 */
		0x56, /* weapon1 */
		0x0, /* gun1X */
		0xFFCE, /* gun1Y */
		0x64, /* gun1Z */
		0x0, /* unk26 */
		0x0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0xBB8, /* mass */
		0x32, /* unk34 */
		0x70, /* unk36 */
		0x3C, /* collisionHeight */
		0x50, /* unk3A */
		0x2000, /* maxAimPitch */
		0x10, /* acceleration */
		0x300, /* unk40 */
		0x1F4, /* unk42 */
		(void *)D_8003B5E0_3C1E0, /* skeletonTemplate */
		func_802D6684_255DC4, /* unk48 */
		(void *)func_802D6824_255F64, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0x64, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x4018843D, /* unk54 */
		0x1C2, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_8008C0F8_9B0A8, /* onDeath */
		{ 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x2B] */
	/* Mod: "Bloodbug", the Torabug's body (type 0x0A) walking on the smallest legs there are. Sprays blood */
	{
		0xB04A9C8, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x57E4, /* collisionRadiusSquared */
		0x96, /* collisionRadius */
		{ 0x00, 0x14 }, /* frontalArmour */
		0xA, /* sideArmour */
		0x0, /* rearArmour */
		0x3E8, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		NULL, /* unk18 */
		MOD_BLOOD_WEAPON, /* weapon1 */
		0x0, /* gun1X */
		0x8, /* gun1Y */
		0xA0, /* gun1Z */
		0x0, /* unk26 */
		0x0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0x5DC, /* mass */
		0xAC, /* unk34 */
		0x69, /* unk36 */
		0x82, /* collisionHeight */
		0x140, /* unk3A */
		0x800, /* maxAimPitch */
		0xC, /* acceleration */
		0xC0, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003B6A0_3C2A0, /* skeletonTemplate */
		ModWalkingGunnerUpdate, /* unk48 */
		(void *)func_800873A8_96358, /* unk4C */
		0x00, /* walkerTypeIndex */
		0x64, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x10043E, /* unk54 */
		0x32, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_80089FAC_98F5C, /* onDeath */
		{ 0x0D, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x2C] */
	/* Mod: "Spyder Queen", built from type 0x04. Swells up and bursts into Mental HCUs when killed
	 * (ModAmericaQueenDeath) */
	{
		0xB04A6D0, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x6684, /* collisionRadiusSquared */
		0xA2, /* collisionRadius */
		{ 0x00, 0x14 }, /* frontalArmour */
		0x0, /* sideArmour */
		0x0, /* rearArmour */
		0x2BC, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		NULL, /* unk18 */
		0x3B, /* weapon1 */
		0x0, /* gun1X */
		0x0, /* gun1Y */
		0x0, /* gun1Z */
		0x0, /* unk26 */
		0x0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0x5DC, /* mass */
		0x82, /* unk34 */
		0x13C, /* unk36 */
		0x54, /* collisionHeight */
		0xA0, /* unk3A */
		0x800, /* maxAimPitch */
		0xC, /* acceleration */
		0x90, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003A560_3B160, /* skeletonTemplate */
		func_800920C0_A1070, /* unk48 */
		(void *)func_80091E70_A0E20, /* unk4C */
		0x01, /* walkerTypeIndex */
		0x64, /* unk51 */
		0x64, /* unk52 */
		0x00, /* unk53 */
		0x30003E, /* unk54 */
		0x41, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		ModAmericaQueenDeath, /* onDeath */
		{ 0x09, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x2D] */
	/* Mod: "Burrower Spyder", built from type 0x04 with the burrowing Burrower's body (type 0x08), which has no joints */
	{
		0xB04AD60, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x2710, /* collisionRadiusSquared */
		0x64, /* collisionRadius */
		{ 0x00, 0x14 }, /* frontalArmour */
		0x0, /* sideArmour */
		0x0, /* rearArmour */
		0xC8, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		NULL, /* unk18 */
		0x47, /* weapon1 */
		0x0, /* gun1X */
		0x0, /* gun1Y */
		0x0, /* gun1Z */
		0x0, /* unk26 */
		0x0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0x5DC, /* mass */
		0x50, /* unk34 */
		0x104, /* unk36 */
		0x54, /* collisionHeight */
		0x4A, /* unk3A */
		0x800, /* maxAimPitch */
		0xC, /* acceleration */
		0xC0, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003A560_3B160, /* skeletonTemplate */
		func_800920C0_A1070, /* unk48 */
		(void *)func_80091E70_A0E20, /* unk4C */
		0x2, /* walkerTypeIndex */
		0x64, /* unk51 */
		0x46, /* unk52 */
		0x00, /* unk53 */
		0x10003E, /* unk54 */
		0x50, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_8008B190_9A140, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x2E] */
	/* Mod: "Warrior Gunner", Warrior1's body (type 0x07) at about a third of its size, walking on the smallest legs there
	 * are. Fires a machine gun from its two cannons in turn (type flag 0x200) */
	{
		0xB04A8F8, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0xB64, /* collisionRadiusSquared */
		0x36, /* collisionRadius */
		{ 0x00, 0x05 }, /* frontalArmour */
		0x0, /* sideArmour */
		0x0, /* rearArmour */
		0xC8, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		NULL, /* unk18 */
		0x4, /* weapon1 */
		0x21, /* gun1X */
		0x29, /* gun1Y */
		0x38, /* gun1Z */
		0x0, /* unk26 */
		0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0x2BC, /* mass */
		0x3E, /* unk34 */
		0x57, /* unk36 */
		0x56, /* collisionHeight */
		0x38, /* unk3A */
		0x17E8, /* maxAimPitch */
		0xC, /* acceleration */
		0xC0, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003AAA0_3B6A0, /* skeletonTemplate */
		ModWalkingGunnerUpdate, /* unk48 */
		(void *)func_800873A8_96358, /* unk4C */
		0x00, /* walkerTypeIndex */
		0x64, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x30063E, /* unk54 */
		0x28, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_80089FAC_98F5C, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x2F] */
	/* Mod: "Stinger", built from type 0x03 */
	{
		0xB04A618, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0xE10, /* collisionRadiusSquared */
		0x3C, /* collisionRadius */
		{ 0x00, 0x0A }, /* frontalArmour */
		0x0, /* sideArmour */
		0x0, /* rearArmour */
		0xC8, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		NULL, /* unk18 */
		0xD, /* weapon1 */
		0x0, /* gun1X */
		0xFFB5, /* gun1Y */
		0xFFD8, /* gun1Z */
		0x0, /* unk26 */
		0x0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0x578, /* mass */
		0x47, /* unk34 */
		0x9F, /* unk36 */
		0x64, /* collisionHeight */
		0x18, /* unk3A */
		0x2000, /* maxAimPitch */
		0x8, /* acceleration */
		0x700, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003A7E0_3B3E0, /* skeletonTemplate */
		func_8008F9E4_9E994, /* unk48 */
		(void *)func_8008F818_9E7C8, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0x64, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x18803D, /* unk54 */
		0x1F4, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		OnDeathHandlerScout, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
};
