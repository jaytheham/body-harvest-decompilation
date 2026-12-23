#include <ultra64.h>
#include "common.h"
#include "core/alien_parts.h"
#include "overlay_gameplay/outside/constData2.h"
#include "overlay_gameplay/outside/884C0.h"
#include "overlay_level/java/1ED9E0.h"
#include "overlay_gameplay/outside/B8290_tail.h"
#include "overlay_gameplay/outside/B2CB0.h"
#include "overlay_gameplay/outside/9BFF0.h"

AlienType D_80332000_24AD10[0x30] = {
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
		0, /* weapon1 */
		0x0, /* gun1X */
		0x0, /* gun1Y */
		0x0, /* gun1Z */
		0x0, /* unk26 */
		0, /* weapon2 */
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
		0xFFFF, /* unk58 */
		0x0, /* armourIndex */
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
		0, /* weapon1 */
		0x0, /* gun1X */
		0x0, /* gun1Y */
		0x0, /* gun1Z */
		0x0, /* unk26 */
		0, /* weapon2 */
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
		0x64, /* unk51 */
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
		0xA04D928, /* modelDL */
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
		0x55, /* weapon1 */
		0x0, /* gun1X */
		0xFFB5, /* gun1Y */
		0xFFD8, /* gun1Z */
		0x0, /* unk26 */
		0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0x578, /* mass */
		0x8F, /* unk34 */
		0x13F, /* unk36 */
		0x64, /* collisionHeight */
		0x27, /* unk3A */
		0x2000, /* maxAimPitch */
		0x8, /* acceleration */
		0x400, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003A770_3B370, /* skeletonTemplate */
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
	/* [0x04] */
	{
		0xA04D438, /* modelDL */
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
		0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0x5DC, /* mass */
		0x50, /* unk34 */
		0xC3, /* unk36 */
		0x54, /* collisionHeight */
		0x3B, /* unk3A */
		0x800, /* maxAimPitch */
		0xC, /* acceleration */
		0xC0, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003A530_3B130, /* skeletonTemplate */
		func_800920C0_A1070, /* unk48 */
		(void *)func_80091E70_A0E20, /* unk4C */
		0x1, /* walkerTypeIndex */
		0x64, /* unk51 */
		0x3C, /* unk52 */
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
		0, /* weapon1 */
		0x0, /* gun1X */
		0x0, /* gun1Y */
		0x0, /* gun1Z */
		0x0, /* unk26 */
		0, /* weapon2 */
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
		0x0, /* walkerTypeIndex */
		0x00, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x0, /* unk54 */
		0x0, /* unk58 */
		0x0, /* armourIndex */
		0x00, /* pad5B */
		NULL, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x06] */
	{
		0xA04D5F8, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x3C8C, /* collisionRadiusSquared */
		0x7C, /* collisionRadius */
		{ 0x00, 0x1E }, /* frontalArmour */
		0xA, /* sideArmour */
		0x0, /* rearArmour */
		0x12C, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		D_80147FE4_156F94, /* unk18 */
		0x2B, /* weapon1 */
		0x0, /* gun1X */
		0xFFDD, /* gun1Y */
		0xF, /* gun1Z */
		0x0, /* unk26 */
		0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0x6A4, /* mass */
		0xA1, /* unk34 */
		0xF9, /* unk36 */
		0x32, /* collisionHeight */
		0x3B, /* unk3A */
		0x800, /* maxAimPitch */
		0x8, /* acceleration */
		0x100, /* unk40 */
		0x258, /* unk42 */
		(void *)D_8003A900_3B500, /* skeletonTemplate */
		func_802DBDDC_1F4AEC, /* unk48 */
		(void *)func_802DBCB0_1F49C0, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0x64, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x18803D, /* unk54 */
		0x190, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802DBF34_1F4C44, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x07] */
	{
		0xA04D490, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x7390, /* collisionRadiusSquared */
		0xAC, /* collisionRadius */
		{ 0x00, 0x32 }, /* frontalArmour */
		0xA, /* sideArmour */
		0x0, /* rearArmour */
		0x1F4, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		D_80147FEC_156F9C, /* unk18 */
		0x38, /* weapon1 */
		0x69, /* gun1X */
		0x8C, /* gun1Y */
		0xBE, /* gun1Z */
		0x0, /* unk26 */
		0x38, /* weapon2 */
		0x82, /* gun2X */
		0x46, /* gun2Y */
		0xB3, /* gun2Z */
		0x898, /* mass */
		0xC8, /* unk34 */
		0x118, /* unk36 */
		0x112, /* collisionHeight */
		0x190, /* unk3A */
		0x17E8, /* maxAimPitch */
		0x0, /* acceleration */
		0x0, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003AAA0_3B6A0, /* skeletonTemplate */
		func_802D91F8_1F1F08, /* unk48 */
		(void *)func_800800DC_8F08C, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0x78, /* unk51 */
		0x14, /* unk52 */
		0x00, /* unk53 */
		0xC038423E, /* unk54 */
		0x0, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802D9CB8_1F29C8, /* onDeath */
		{ 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x08] */
	{
		0xA04D560, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x2710, /* collisionRadiusSquared */
		0x64, /* collisionRadius */
		{ 0x00, 0x00 }, /* frontalArmour */
		0x1E, /* sideArmour */
		0x3C, /* rearArmour */
		0x1F4, /* unk14 */
		0x01, /* collisionFlags */
		0x00, /* pad17 */
		D_80147FF8_156FA8, /* unk18 */
		0xD, /* weapon1 */
		0x0, /* gun1X */
		0x1E, /* gun1Y */
		0x8C, /* gun1Z */
		0x0, /* unk26 */
		0x3C, /* weapon2 */
		0x33, /* gun2X */
		0xFFA1, /* gun2Y */
		0x7A, /* gun2Z */
		0x898, /* mass */
		0x91, /* unk34 */
		0x100, /* unk36 */
		0xD7, /* collisionHeight */
		0x96, /* unk3A */
		0x800, /* maxAimPitch */
		0x20, /* acceleration */
		0x100, /* unk40 */
		0x100, /* unk42 */
		(void *)D_8003AB50_3B750, /* skeletonTemplate */
		func_802DA548_1F3258, /* unk48 */
		(void *)func_800873A8_96358, /* unk4C */
		0x4, /* walkerTypeIndex */
		0xC8, /* unk51 */
		0x14, /* unk52 */
		0x00, /* unk53 */
		0x18043E, /* unk54 */
		0x64, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802DAF5C_1F3C6C, /* onDeath */
		{ 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x09] */
	{
		0xA04D878, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x1900, /* collisionRadiusSquared */
		0x50, /* collisionRadius */
		{ 0x00, 0x00 }, /* frontalArmour */
		0x0, /* sideArmour */
		0x0, /* rearArmour */
		0x96, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		D_80147FB4_156F64, /* unk18 */
		0x51, /* weapon1 */
		0x0, /* gun1X */
		0xFFD8, /* gun1Y */
		0x78, /* gun1Z */
		0x0, /* unk26 */
		0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0xC8, /* mass */
		0x96, /* unk34 */
		0x64, /* unk36 */
		0x64, /* collisionHeight */
		0x96, /* unk3A */
		0x0, /* maxAimPitch */
		0x84, /* acceleration */
		0x180, /* unk40 */
		0x15E, /* unk42 */
		(void *)D_8003B5A0_3C1A0, /* skeletonTemplate */
		func_802DB468_1F4178, /* unk48 */
		(void *)func_802DB428_1F4138, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0x64, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x1A843D, /* unk54 */
		0x190, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802DB7A4_1F44B4, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x0A] */
	{
		0x5038538, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x1900, /* collisionRadiusSquared */
		0x50, /* collisionRadius */
		{ 0x00, 0x00 }, /* frontalArmour */
		0x0, /* sideArmour */
		0x0, /* rearArmour */
		0xFA, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		D_80148038_156FE8, /* unk18 */
		0x62, /* weapon1 */
		0x0, /* gun1X */
		0x0, /* gun1Y */
		0x0, /* gun1Z */
		0x0, /* unk26 */
		0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0x1F4, /* mass */
		0x22, /* unk34 */
		0x51, /* unk36 */
		0x39, /* collisionHeight */
		0xD, /* unk3A */
		0x800, /* maxAimPitch */
		0x20, /* acceleration */
		0x400, /* unk40 */
		0x800, /* unk42 */
		(void *)D_8003AEF0_3BAF0, /* skeletonTemplate */
		func_80092EF4_A1EA4, /* unk48 */
		(void *)func_80092DFC_A1DAC, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0xC8, /* unk51 */
		0x50, /* unk52 */
		0x00, /* unk53 */
		0x18843D, /* unk54 */
		0x258, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_8008B108_9A0B8, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x0B] */
	{
		0xA04D668, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x5F7E, /* collisionRadiusSquared */
		0x9C, /* collisionRadius */
		{ 0x00, 0x1E }, /* frontalArmour */
		0x28, /* sideArmour */
		0x28, /* rearArmour */
		0x1F4, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		D_801480C8_157078, /* unk18 */
		0x55, /* weapon1 */
		0x46, /* gun1X */
		0x54, /* gun1Y */
		0xB4, /* gun1Z */
		0x0, /* unk26 */
		0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0x7D0, /* mass */
		0xA1, /* unk34 */
		0xE4, /* unk36 */
		0x8D, /* collisionHeight */
		0x96, /* unk3A */
		0x1000, /* maxAimPitch */
		0x10, /* acceleration */
		0x200, /* unk40 */
		0x80, /* unk42 */
		(void *)D_8003AEB0_3BAB0, /* skeletonTemplate */
		func_802DD5CC_1F62DC, /* unk48 */
		(void *)func_800873A8_96358, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0xC8, /* unk51 */
		0x14, /* unk52 */
		0x00, /* unk53 */
		0x4038449C, /* unk54 */
		0x0, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802DD8E8_1F65F8, /* onDeath */
		{ 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x0C] */
	{
		0xA04D560, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x2710, /* collisionRadiusSquared */
		0x64, /* collisionRadius */
		{ 0x00, 0x00 }, /* frontalArmour */
		0x1E, /* sideArmour */
		0x3C, /* rearArmour */
		0x1F4, /* unk14 */
		0x01, /* collisionFlags */
		0x00, /* pad17 */
		D_80147FF8_156FA8, /* unk18 */
		0xD, /* weapon1 */
		0x0, /* gun1X */
		0x1E, /* gun1Y */
		0x8C, /* gun1Z */
		0x0, /* unk26 */
		0x3C, /* weapon2 */
		0x33, /* gun2X */
		0xFFA1, /* gun2Y */
		0x7A, /* gun2Z */
		0x898, /* mass */
		0x91, /* unk34 */
		0x100, /* unk36 */
		0xD7, /* collisionHeight */
		0x96, /* unk3A */
		0x800, /* maxAimPitch */
		0x20, /* acceleration */
		0x100, /* unk40 */
		0x100, /* unk42 */
		(void *)D_8003AB50_3B750, /* skeletonTemplate */
		func_802DA548_1F3258, /* unk48 */
		(void *)func_800873A8_96358, /* unk4C */
		0x4, /* walkerTypeIndex */
		0xC8, /* unk51 */
		0x14, /* unk52 */
		0x00, /* unk53 */
		0x18043E, /* unk54 */
		0x64, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802DAF5C_1F3C6C, /* onDeath */
		{ 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x0D] */
	{
		0xA04D7B0, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x9C4, /* collisionRadiusSquared */
		0x32, /* collisionRadius */
		{ 0x00, 0x00 }, /* frontalArmour */
		0x0, /* sideArmour */
		0x0, /* rearArmour */
		0x19, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		D_80147F7C_156F2C, /* unk18 */
		0, /* weapon1 */
		0x0, /* gun1X */
		0x0, /* gun1Y */
		0x0, /* gun1Z */
		0x0, /* unk26 */
		0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0xC8, /* mass */
		0x14, /* unk34 */
		0x16, /* unk36 */
		0x36, /* collisionHeight */
		0x13, /* unk3A */
		0x0, /* maxAimPitch */
		0x80, /* acceleration */
		0x180, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003B490_3C090, /* skeletonTemplate */
		func_802D8830_1F1540, /* unk48 */
		(void *)func_800873A8_96358, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0x64, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x2018443E, /* unk54 */
		0xA, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802D89C4_1F16D4, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x0E] */
	{
		0xA04D7F0, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x1324, /* collisionRadiusSquared */
		0x46, /* collisionRadius */
		{ 0x00, 0x00 }, /* frontalArmour */
		0x0, /* sideArmour */
		0x0, /* rearArmour */
		0x4B, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		D_80147FA8_156F58, /* unk18 */
		0, /* weapon1 */
		0x0, /* gun1X */
		0x0, /* gun1Y */
		0x0, /* gun1Z */
		0x0, /* unk26 */
		0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0xC8, /* mass */
		0x2D, /* unk34 */
		0x2C, /* unk36 */
		0x6E, /* collisionHeight */
		0x2D, /* unk3A */
		0x0, /* maxAimPitch */
		0xA0, /* acceleration */
		0x200, /* unk40 */
		0x320, /* unk42 */
		(void *)D_8003B4B0_3C0B0, /* skeletonTemplate */
		func_802DB14C_1F3E5C, /* unk48 */
		(void *)func_800873A8_96358, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0x64, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x2018443E, /* unk54 */
		0xA, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802D89C4_1F16D4, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x0F] */
	{
		0xA04D6D8, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x3D09, /* collisionRadiusSquared */
		0x7D, /* collisionRadius */
		{ 0x00, 0x0F }, /* frontalArmour */
		0x14, /* sideArmour */
		0x14, /* rearArmour */
		0xC8, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		D_801480D0_157080, /* unk18 */
		0x31, /* weapon1 */
		0x0, /* gun1X */
		0xFFF9, /* gun1Y */
		0x2D, /* gun1Z */
		0x0, /* unk26 */
		0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0x3E8, /* mass */
		0xC5, /* unk34 */
		0x10F, /* unk36 */
		0x61, /* collisionHeight */
		0x19, /* unk3A */
		0x800, /* maxAimPitch */
		0x20, /* acceleration */
		0x2C0, /* unk40 */
		0x258, /* unk42 */
		(void *)D_8003AF50_3BB50, /* skeletonTemplate */
		func_802DD294_1F5FA4, /* unk48 */
		(void *)func_802DD244_1F5F54, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0xC8, /* unk51 */
		0x14, /* unk52 */
		0x00, /* unk53 */
		0x18149C, /* unk54 */
		0xFFE2, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802DD5A0_1F62B0, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x10] */
	/* Mod: "Lava Scout", the Brain blob's body (type 0x24) walking on the Drone King's legs */
	{
		0xA04D5E8, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x2710, /* collisionRadiusSquared */
		0x64, /* collisionRadius */
		{ 0x00, 0x0A }, /* frontalArmour */
		0x0, /* sideArmour */
		0x0, /* rearArmour */
		0xC8, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		NULL, /* unk18 */
		MOD_WEAK_LIGHTNING_WEAPON, /* weapon1 */
		0x0, /* gun1X */
		0x41, /* gun1Y */
		0x0, /* gun1Z */
		0x0, /* unk26 */
		0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0x578, /* mass */
		0xFA, /* unk34 */
		0x91, /* unk36 */
		0x7D, /* collisionHeight */
		0x30, /* unk3A */
		0x800, /* maxAimPitch */
		0x10, /* acceleration */
		0x100, /* unk40 */
		0x200, /* unk42 */
		NULL, /* skeletonTemplate */
		ModWalkingGunnerUpdate, /* unk48 */
		(void *)func_800873A8_96358, /* unk4C */
		0x2, /* walkerTypeIndex */
		0x64, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x10043E, /* unk54 */
		0x3C, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_80089FAC_98F5C, /* onDeath */
		{ 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x11] */
	/* Mod: "Swamp Giant", built from type 0x0E */
	{
		0xA04D7F0, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x3A24, /* collisionRadiusSquared */
		0x7A, /* collisionRadius */
		{ 0x00, 0x00 }, /* frontalArmour */
		0x0, /* sideArmour */
		0x0, /* rearArmour */
		0x12C, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		NULL, /* unk18 */
		0, /* weapon1 */
		0x0, /* gun1X */
		0x0, /* gun1Y */
		0x0, /* gun1Z */
		0x0, /* unk26 */
		0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0xC8, /* mass */
		0x4E, /* unk34 */
		0x4D, /* unk36 */
		0x6E, /* collisionHeight */
		0x78, /* unk3A */
		0x0, /* maxAimPitch */
		0xA0, /* acceleration */
		0x140, /* unk40 */
		0x320, /* unk42 */
		(void *)D_8003B4B0_3C0B0, /* skeletonTemplate */
		func_802DB14C_1F3E5C, /* unk48 */
		(void *)func_800873A8_96358, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0x64, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x2018443E, /* unk54 */
		0x11, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802D89C4_1F16D4, /* onDeath */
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
		0x800, /* maxAimPitch */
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
	/* Mod: "Ash Queen", the Lava Queen's body (type 0x09) at half her size, walking on legs. Slams the ground (ModGroundSlammerUpdate) */
	{
		0xA04D878, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x15F9, /* collisionRadiusSquared */
		0x4B, /* collisionRadius */
		{ 0x00, 0x14 }, /* frontalArmour */
		0x0, /* sideArmour */
		0x0, /* rearArmour */
		0x96, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		NULL, /* unk18 */
		0, /* weapon1 */
		0x0, /* gun1X */
		0x0, /* gun1Y */
		0x0, /* gun1Z */
		0x0, /* unk26 */
		0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0x578, /* mass */
		0x70, /* unk34 */
		0x60, /* unk36 */
		0x3C, /* collisionHeight */
		0x50, /* unk3A */
		0x800, /* maxAimPitch */
		0x10, /* acceleration */
		0x100, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003B5A0_3C1A0, /* skeletonTemplate */
		ModGroundSlammerUpdate, /* unk48 */
		(void *)func_800873A8_96358, /* unk4C */
		0x0, /* walkerTypeIndex */
		0x64, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x10043E, /* unk54 */
		0x30, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_80089FAC_98F5C, /* onDeath */
		{ 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x14] */
	{
		0xA04D700, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x4C90, /* collisionRadiusSquared */
		0x8C, /* collisionRadius */
		{ 0x00, 0x14 }, /* frontalArmour */
		0x0, /* sideArmour */
		0x0, /* rearArmour */
		0x96, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		D_801480E0_157090, /* unk18 */
		0x2A, /* weapon1 */
		0x0, /* gun1X */
		0x0, /* gun1Y */
		0x0, /* gun1Z */
		0x0, /* unk26 */
		0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0x3E8, /* mass */
		0x56, /* unk34 */
		0xC0, /* unk36 */
		0x35, /* collisionHeight */
		0x28, /* unk3A */
		0x800, /* maxAimPitch */
		0x10, /* acceleration */
		0xC0, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003AF80_3BB80, /* skeletonTemplate */
		func_802D8D68_1F1A78, /* unk48 */
		(void *)func_802D8D14_1F1A24, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0xC8, /* unk51 */
		0x14, /* unk52 */
		0x00, /* unk53 */
		0x41804BC, /* unk54 */
		0xFFEC, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_8008CF50_9BF00, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x15] */
	{
		0xA04D8E8, /* modelDL */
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
		0, /* weapon2 */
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
		func_802DCA54_1F5764, /* unk48 */
		(void *)func_802DCDD4_1F5AE4, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0x64, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x4018843D, /* unk54 */
		0x1C2, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_8008C0F8_9B0A8, /* onDeath */
		{ 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x16] */
	{
		0xA04DA50, /* modelDL */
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
		0x62, /* weapon1 */
		0x40, /* gun1X */
		0x3F, /* gun1Y */
		0x4D, /* gun1Z */
		0x0, /* unk26 */
		0x20, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0x7D00, /* mass */
		0xAC, /* unk34 */
		0x5C, /* unk36 */
		0x84, /* collisionHeight */
		0x1F4, /* unk3A */
		0xC00, /* maxAimPitch */
		0x40, /* acceleration */
		0x600, /* unk40 */
		0x2EE, /* unk42 */
		(void *)D_8003B160_3BD60, /* skeletonTemplate */
		func_80093C7C_A2C2C, /* unk48 */
		(void *)func_8008735C_9630C, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0xC8, /* unk51 */
		0xFF, /* unk52 */
		0x00, /* unk53 */
		0x6018463C, /* unk54 */
		0x28, /* unk58 */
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
		0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0x7D0, /* mass */
		0x50, /* unk34 */
		0x50, /* unk36 */
		0x64, /* collisionHeight */
		0x10A, /* unk3A */
		0x800, /* maxAimPitch */
		0x0, /* acceleration */
		0x0, /* unk40 */
		0x200, /* unk42 */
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
		0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0x7FFF, /* mass */
		0x2BB, /* unk34 */
		0x2BB, /* unk36 */
		0x2ED, /* collisionHeight */
		0x214, /* unk3A */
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
		0xA04D3E0, /* modelDL */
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
		0xA6, /* unk3A */
		0x800, /* maxAimPitch */
		0xC, /* acceleration */
		0x80, /* unk40 */
		0x100, /* unk42 */
		(void *)D_8003A660_3B260, /* skeletonTemplate */
		func_80091220_A01D0, /* unk48 */
		(void *)func_800908C4_9F874, /* unk4C */
		0x2, /* walkerTypeIndex */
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
		0xA04D9E0, /* modelDL */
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
		0x21, /* weapon1 */
		0x0, /* gun1X */
		0x104, /* gun1Y */
		0x78, /* gun1Z */
		0x0, /* unk26 */
		0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0x7FFF, /* mass */
		0x1A0, /* unk34 */
		0x29A, /* unk36 */
		0x196, /* collisionHeight */
		0x63C, /* unk3A */
		0x3000, /* maxAimPitch */
		0x0, /* acceleration */
		0x0, /* unk40 */
		0x80, /* unk42 */
		(void *)D_8003A9B0_3B5B0, /* skeletonTemplate */
		func_800A4C28_B3BD8, /* unk48 */
		(void *)func_800A41B0_B3160, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0x78, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x807C403C, /* unk54 */
		0x0, /* unk58 */
		0x0, /* armourIndex */
		0x00, /* pad5B */
		OnDeathHandlerProcessor, /* onDeath */
		{ 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x1B] */
	{
		0xE00D6D8, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0xF424, /* collisionRadiusSquared */
		0xFA, /* collisionRadius */
		{ 0x00, 0x00 }, /* frontalArmour */
		0x0, /* sideArmour */
		0x0, /* rearArmour */
		0x1388, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		D_801481EC_15719C, /* unk18 */
		0x4A, /* weapon1 */
		0xFFFA, /* gun1X */
		0x12B, /* gun1Y */
		0x1E0, /* gun1Z */
		0x0, /* unk26 */
		0x47, /* weapon2 */
		0xFFFA, /* gun2X */
		0xFF67, /* gun2Y */
		0xFDAF, /* gun2Z */
		0x4E20, /* mass */
		0xA0, /* unk34 */
		0x1F4, /* unk36 */
		0xDA, /* collisionHeight */
		0x4E20, /* unk3A */
		0x800, /* maxAimPitch */
		0x20, /* acceleration */
		0x280, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003A040_3AC40, /* skeletonTemplate */
		func_802DE594_1F72A4, /* unk48 */
		(void *)func_802DE594_1F72A4, /* unk4C */
		0x8, /* walkerTypeIndex */
		0xC8, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0xDA0400, /* unk54 */
		0xC8, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802DFB94_1F88A4, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x1C] */
	{
		0xE00D7F8, /* modelDL */
		{ 0x0E, 0x01, 0xF3, 0xB0 }, /* pad4 */
		0xF424, /* collisionRadiusSquared */
		0xFA, /* collisionRadius */
		{ 0x00, 0x28 }, /* frontalArmour */
		0x28, /* sideArmour */
		0x28, /* rearArmour */
		0xBB8, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		D_8014821C_1571CC, /* unk18 */
		0x62, /* weapon1 */
		0x0, /* gun1X */
		0x0, /* gun1Y */
		0x0, /* gun1Z */
		0x0, /* unk26 */
		0x62, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0xFDE8, /* mass */
		0xA0, /* unk34 */
		0x1F4, /* unk36 */
		0x190, /* collisionHeight */
		0x4E20, /* unk3A */
		0x1000, /* maxAimPitch */
		0x0, /* acceleration */
		0x0, /* unk40 */
		0x100, /* unk42 */
		(void *)D_8003A0E0_3ACE0, /* skeletonTemplate */
		func_802DE9B8_1F76C8, /* unk48 */
		(void *)func_802DE9B8_1F76C8, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0x64, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0xDA0001, /* unk54 */
		0x190, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802DFCA8_1F89B8, /* onDeath */
		{ 0x12, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x1D] */
	{
		0xE00D778, /* modelDL */
		{ 0x0E, 0x01, 0xF7, 0xB0 }, /* pad4 */
		0x9C40, /* collisionRadiusSquared */
		0xC8, /* collisionRadius */
		{ 0x00, 0x00 }, /* frontalArmour */
		0x28, /* sideArmour */
		0x28, /* rearArmour */
		0x7D0, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		D_80148208_1571B8, /* unk18 */
		0x56, /* weapon1 */
		0xFF6A, /* gun1X */
		0x87, /* gun1Y */
		0xFA, /* gun1Z */
		0x0, /* unk26 */
		0x56, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0xFDE8, /* mass */
		0x1B1, /* unk34 */
		0x190, /* unk36 */
		0xFA, /* collisionHeight */
		0x4E20, /* unk3A */
		0x2000, /* maxAimPitch */
		0x8, /* acceleration */
		0x1C0, /* unk40 */
		0x100, /* unk42 */
		(void *)D_8003A0A0_3ACA0, /* skeletonTemplate */
		func_802DF69C_1F83AC, /* unk48 */
		(void *)func_802DF69C_1F83AC, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0x64, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0xDA0001, /* unk54 */
		0x12C, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802DFD80_1F8A90, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x1E] */
	{
		0xE00D7B8, /* modelDL */
		{ 0x0E, 0x01, 0xFB, 0xB0 }, /* pad4 */
		0x9C40, /* collisionRadiusSquared */
		0xC8, /* collisionRadius */
		{ 0x00, 0x00 }, /* frontalArmour */
		0x28, /* sideArmour */
		0x28, /* rearArmour */
		0xBB8, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		D_80148230_1571E0, /* unk18 */
		0x56, /* weapon1 */
		0x0, /* gun1X */
		0x148, /* gun1Y */
		0x50, /* gun1Z */
		0x0, /* unk26 */
		0x56, /* weapon2 */
		0x0, /* gun2X */
		0x148, /* gun2Y */
		0x50, /* gun2Z */
		0xFDE8, /* mass */
		0x1B1, /* unk34 */
		0x190, /* unk36 */
		0x190, /* collisionHeight */
		0x4E20, /* unk3A */
		0x2000, /* maxAimPitch */
		0x8, /* acceleration */
		0x1C0, /* unk40 */
		0x100, /* unk42 */
		(void *)D_8003A0C0_3ACC0, /* skeletonTemplate */
		func_802DF7BC_1F84CC, /* unk48 */
		(void *)func_802DF7BC_1F84CC, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0x96, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0xDA0001, /* unk54 */
		0x12C, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802DFF90_1F8CA0, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x1F] */
	{
		0xE00D6C8, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x9C4, /* collisionRadiusSquared */
		0x32, /* collisionRadius */
		{ 0x00, 0x00 }, /* frontalArmour */
		0x0, /* sideArmour */
		0x0, /* rearArmour */
		0x3E8, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		D_801481F8_1571A8, /* unk18 */
		0x48, /* weapon1 */
		0x0, /* gun1X */
		0x0, /* gun1Y */
		0x0, /* gun1Z */
		0x0, /* unk26 */
		0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0xBB8, /* mass */
		0x64, /* unk34 */
		0x64, /* unk36 */
		0x64, /* collisionHeight */
		0xFA0, /* unk3A */
		0x3000, /* maxAimPitch */
		0x8, /* acceleration */
		0x1C0, /* unk40 */
		0x100, /* unk42 */
		NULL, /* skeletonTemplate */
		func_802DEE4C_1F7B5C, /* unk48 */
		(void *)func_802DEE4C_1F7B5C, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0x78, /* unk51 */
		0x05, /* unk52 */
		0x00, /* unk53 */
		0x40180001, /* unk54 */
		0x12C, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802E01A0_1F8EB0, /* onDeath */
		{ 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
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
		0, /* weapon1 */
		0x0, /* gun1X */
		0x0, /* gun1Y */
		0x0, /* gun1Z */
		0x0, /* unk26 */
		0, /* weapon2 */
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
	/* Mod: "Lightning Bomber", built from type 0x06 */
	{
		0xA04D5F8, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x5DD9, /* collisionRadiusSquared */
		0x9B, /* collisionRadius */
		{ 0x00, 0x1E }, /* frontalArmour */
		0xA, /* sideArmour */
		0x0, /* rearArmour */
		0x1F4, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		NULL, /* unk18 */
		0x47, /* weapon1 */
		0x0, /* gun1X */
		0xFFDD, /* gun1Y */
		0xF, /* gun1Z */
		0x0, /* unk26 */
		0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0x6A4, /* mass */
		0xC9, /* unk34 */
		0x137, /* unk36 */
		0x32, /* collisionHeight */
		0x50, /* unk3A */
		0x800, /* maxAimPitch */
		0x8, /* acceleration */
		0x180, /* unk40 */
		0x258, /* unk42 */
		(void *)D_8003A900_3B500, /* skeletonTemplate */
		func_802DBDDC_1F4AEC, /* unk48 */
		(void *)func_802DBCB0_1F49C0, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0x64, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x18803D, /* unk54 */
		0x190, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802DBF34_1F4C44, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x22] */
	{
		0xA04D7F0, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x1324, /* collisionRadiusSquared */
		0x46, /* collisionRadius */
		{ 0x00, 0x00 }, /* frontalArmour */
		0x0, /* sideArmour */
		0x0, /* rearArmour */
		0x4B, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		D_80147FA8_156F58, /* unk18 */
		0, /* weapon1 */
		0x0, /* gun1X */
		0x0, /* gun1Y */
		0x0, /* gun1Z */
		0x0, /* unk26 */
		0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0xC8, /* mass */
		0x2D, /* unk34 */
		0x2C, /* unk36 */
		0x6E, /* collisionHeight */
		0x2D, /* unk3A */
		0x0, /* maxAimPitch */
		0xA0, /* acceleration */
		0x200, /* unk40 */
		0x320, /* unk42 */
		(void *)D_8003B4B0_3C0B0, /* skeletonTemplate */
		func_802DB14C_1F3E5C, /* unk48 */
		(void *)func_800873A8_96358, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0x64, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x2018443E, /* unk54 */
		0xA, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802D89C4_1F16D4, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x23] */
	/* Mod: "Warrior Captain", built from type 0x08 */
	{
		0xA04D560, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x4309, /* collisionRadiusSquared */
		0x83, /* collisionRadius */
		{ 0x00, 0x00 }, /* frontalArmour */
		0x1E, /* sideArmour */
		0x3C, /* rearArmour */
		0x3E8, /* unk14 */
		0x01, /* collisionFlags */
		0x00, /* pad17 */
		NULL, /* unk18 */
		0x2E, /* weapon1 */
		0x0, /* gun1X */
		0x1E, /* gun1Y */
		0x8C, /* gun1Z */
		0x0, /* unk26 */
		0, /* weapon2 */
		0x33, /* gun2X */
		0xFFA1, /* gun2Y */
		0x7A, /* gun2Z */
		0x898, /* mass */
		0xBE, /* unk34 */
		0x150, /* unk36 */
		0xD7, /* collisionHeight */
		0x12C, /* unk3A */
		0x800, /* maxAimPitch */
		0x20, /* acceleration */
		0x100, /* unk40 */
		0x100, /* unk42 */
		(void *)D_8003AB50_3B750, /* skeletonTemplate */
		func_802DA548_1F3258, /* unk48 */
		(void *)func_800873A8_96358, /* unk4C */
		0x4, /* walkerTypeIndex */
		0xC8, /* unk51 */
		0x14, /* unk52 */
		0x00, /* unk53 */
		0x18043E, /* unk54 */
		0x83, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802DAF5C_1F3C6C, /* onDeath */
		{ 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x24] */
	{
		0xA04D5E8, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x9C40, /* collisionRadiusSquared */
		0xC8, /* collisionRadius */
		{ 0x00, 0x00 }, /* frontalArmour */
		0x0, /* sideArmour */
		0x0, /* rearArmour */
		0x12C, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		D_80147F60_156F10, /* unk18 */
		0x47, /* weapon1 */
		0x0, /* gun1X */
		0x82, /* gun1Y */
		0x0, /* gun1Z */
		0x0, /* unk26 */
		0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0x578, /* mass */
		0x1F4, /* unk34 */
		0x122, /* unk36 */
		0x1F4, /* collisionHeight */
		0x1F4, /* unk3A */
		0x800, /* maxAimPitch */
		0x0, /* acceleration */
		0x0, /* unk40 */
		0x0, /* unk42 */
		NULL, /* skeletonTemplate */
		func_802DC230_1F4F40, /* unk48 */
		(void *)func_800800DC_8F08C, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0x50, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x184408, /* unk54 */
		0x28, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802DC4A8_1F51B8, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x25] */
	{
		0xA04D560, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x2710, /* collisionRadiusSquared */
		0x64, /* collisionRadius */
		{ 0x00, 0x00 }, /* frontalArmour */
		0x1E, /* sideArmour */
		0x3C, /* rearArmour */
		0x1F4, /* unk14 */
		0x01, /* collisionFlags */
		0x00, /* pad17 */
		D_80147FF8_156FA8, /* unk18 */
		0xD, /* weapon1 */
		0x0, /* gun1X */
		0x1E, /* gun1Y */
		0x8C, /* gun1Z */
		0x0, /* unk26 */
		0x3C, /* weapon2 */
		0x33, /* gun2X */
		0xFFA1, /* gun2Y */
		0x7A, /* gun2Z */
		0x898, /* mass */
		0x91, /* unk34 */
		0x100, /* unk36 */
		0xD7, /* collisionHeight */
		0x96, /* unk3A */
		0x800, /* maxAimPitch */
		0x10, /* acceleration */
		0x0, /* unk40 */
		0x100, /* unk42 */
		(void *)D_8003AB50_3B750, /* skeletonTemplate */
		func_800800DC_8F08C, /* unk48 */
		(void *)func_800800DC_8F08C, /* unk4C */
		0x4, /* walkerTypeIndex */
		0xC8, /* unk51 */
		0x14, /* unk52 */
		0x00, /* unk53 */
		0x80180000, /* unk54 */
		0x64, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802DAF5C_1F3C6C, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x26] */
	{
		0xA04D740, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x1900, /* collisionRadiusSquared */
		0x50, /* collisionRadius */
		{ 0x00, 0x19 }, /* frontalArmour */
		0x0, /* sideArmour */
		0x19, /* rearArmour */
		0x64, /* unk14 */
		0x10, /* collisionFlags */
		0x00, /* pad17 */
		D_80147FC0_156F70, /* unk18 */
		0xD, /* weapon1 */
		0x0, /* gun1X */
		0x3C, /* gun1Y */
		0x50, /* gun1Z */
		0x0, /* unk26 */
		0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0xBB8, /* mass */
		0x8C, /* unk34 */
		0x64, /* unk36 */
		0x7E, /* collisionHeight */
		0x63, /* unk3A */
		0x1000, /* maxAimPitch */
		0x0, /* acceleration */
		0x0, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003B540_3C140, /* skeletonTemplate */
		func_802D7B68_1F0878, /* unk48 */
		(void *)func_800800DC_8F08C, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0xC8, /* unk51 */
		0x14, /* unk52 */
		0x00, /* unk53 */
		0xC01A460C, /* unk54 */
		0x46, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802D7FCC_1F0CDC, /* onDeath */
		{ 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x27] */
	/* Mod: "Machine Gun Sniper", built from type 0x26 */
	{
		0xA04D740, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x3840, /* collisionRadiusSquared */
		0x78, /* collisionRadius */
		{ 0x00, 0x19 }, /* frontalArmour */
		0x0, /* sideArmour */
		0x19, /* rearArmour */
		0x12C, /* unk14 */
		0x10, /* collisionFlags */
		0x00, /* pad17 */
		NULL, /* unk18 */
		0x4, /* weapon1 */
		0x0, /* gun1X */
		0x3C, /* gun1Y */
		0x50, /* gun1Z */
		0x0, /* unk26 */
		0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0xBB8, /* mass */
		0xD2, /* unk34 */
		0x96, /* unk36 */
		0x7E, /* collisionHeight */
		0x80, /* unk3A */
		0x1000, /* maxAimPitch */
		0x0, /* acceleration */
		0x0, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003B540_3C140, /* skeletonTemplate */
		func_802D7B68_1F0878, /* unk48 */
		(void *)func_800800DC_8F08C, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0xC8, /* unk51 */
		0x14, /* unk52 */
		0x00, /* unk53 */
		0xC01A460C, /* unk54 */
		0x69, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802D7FCC_1F0CDC, /* onDeath */
		{ 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x28] */
	/* Mod: "Mite", built from type 0x0D */
	{
		0xA04D7B0, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x310, /* collisionRadiusSquared */
		0x1C, /* collisionRadius */
		{ 0x00, 0x00 }, /* frontalArmour */
		0x0, /* sideArmour */
		0x0, /* rearArmour */
		0xA, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		NULL, /* unk18 */
		0, /* weapon1 */
		0x0, /* gun1X */
		0x0, /* gun1Y */
		0x0, /* gun1Z */
		0x0, /* unk26 */
		0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0xC8, /* mass */
		0xB, /* unk34 */
		0xC, /* unk36 */
		0x36, /* collisionHeight */
		0x8, /* unk3A */
		0x0, /* maxAimPitch */
		0x80, /* acceleration */
		0x260, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003B490_3C090, /* skeletonTemplate */
		func_802D8830_1F1540, /* unk48 */
		(void *)func_800873A8_96358, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0x64, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x2018443E, /* unk54 */
		0x5, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802D89C4_1F16D4, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x29] */
	/* Mod: "Lava Queen", built from type 0x09 */
	{
		0xA04D878, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x3840, /* collisionRadiusSquared */
		0x78, /* collisionRadius */
		{ 0x00, 0x00 }, /* frontalArmour */
		0x0, /* sideArmour */
		0x0, /* rearArmour */
		0x2BC, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		NULL, /* unk18 */
		0x47, /* weapon1 */
		0x0, /* gun1X */
		0xFFD8, /* gun1Y */
		0x78, /* gun1Z */
		0x0, /* unk26 */
		0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0xC8, /* mass */
		0xE1, /* unk34 */
		0x96, /* unk36 */
		0x64, /* collisionHeight */
		0x12C, /* unk3A */
		0x0, /* maxAimPitch */
		0x84, /* acceleration */
		0x100, /* unk40 */
		0x15E, /* unk42 */
		(void *)D_8003B5A0_3C1A0, /* skeletonTemplate */
		func_802DB468_1F4178, /* unk48 */
		(void *)func_802DB428_1F4138, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0x64, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x1A843D, /* unk54 */
		0x190, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802DB7A4_1F44B4, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x2A] */
	/* Mod: "Doodle Bomb", built from type 0x0A */
	{
		0x5038538, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x1900, /* collisionRadiusSquared */
		0x50, /* collisionRadius */
		{ 0x00, 0x00 }, /* frontalArmour */
		0x0, /* sideArmour */
		0x0, /* rearArmour */
		0x15E, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		NULL, /* unk18 */
		0x2B, /* weapon1 */
		0x0, /* gun1X */
		0x0, /* gun1Y */
		0x0, /* gun1Z */
		0x0, /* unk26 */
		0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0x1F4, /* mass */
		0x22, /* unk34 */
		0x51, /* unk36 */
		0x39, /* collisionHeight */
		0x14, /* unk3A */
		0x800, /* maxAimPitch */
		0x20, /* acceleration */
		0x400, /* unk40 */
		0x800, /* unk42 */
		(void *)D_8003AEF0_3BAF0, /* skeletonTemplate */
		func_80092EF4_A1EA4, /* unk48 */
		(void *)func_80092DFC_A1DAC, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0xC8, /* unk51 */
		0x50, /* unk52 */
		0x00, /* unk53 */
		0x18843D, /* unk54 */
		0x258, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_8008B108_9A0B8, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x2B] */
	/* Mod: "Cruiser Walker", the Drone Cruiser's body (type 0x0F) walking on Warrior2's legs */
	{
		0xA04D6D8, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x2284, /* collisionRadiusSquared */
		0x5E, /* collisionRadius */
		{ 0x00, 0x14 }, /* frontalArmour */
		0x0, /* sideArmour */
		0x0, /* rearArmour */
		0xC8, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		NULL, /* unk18 */
		0x56, /* weapon1 */
		0x0, /* gun1X */
		0x28, /* gun1Y */
		0x6E, /* gun1Z */
		0x0, /* unk26 */
		0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0x5DC, /* mass */
		0x94, /* unk34 */
		0xCB, /* unk36 */
		0x49, /* collisionHeight */
		0x3B, /* unk3A */
		0x800, /* maxAimPitch */
		0xC, /* acceleration */
		0xC0, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003AF50_3BB50, /* skeletonTemplate */
		ModWalkingGunnerUpdate, /* unk48 */
		(void *)func_800873A8_96358, /* unk4C */
		0x4, /* walkerTypeIndex */
		0x64, /* unk51 */
		0x3C, /* unk52 */
		0x00, /* unk53 */
		0x10043E, /* unk54 */
		0x3C, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_8008B190_9A140, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x2C] */
	/* Mod: "Spyder Queen", built from type 0x04. Swells up and bursts into Mites when killed (ModJavaQueenDeath) */
	{
		0xA04D438, /* modelDL */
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
		0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0x5DC, /* mass */
		0x82, /* unk34 */
		0x13C, /* unk36 */
		0x54, /* collisionHeight */
		0x96, /* unk3A */
		0x800, /* maxAimPitch */
		0xC, /* acceleration */
		0x90, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003A530_3B130, /* skeletonTemplate */
		func_800920C0_A1070, /* unk48 */
		(void *)func_80091E70_A0E20, /* unk4C */
		0x1, /* walkerTypeIndex */
		0x64, /* unk51 */
		0x64, /* unk52 */
		0x00, /* unk53 */
		0x30003E, /* unk54 */
		0x41, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		ModJavaQueenDeath, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x2D] */
	/* Mod: "Scout Captain", built from type 0x03 */
	{
		0xA04D928, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x7E90, /* collisionRadiusSquared */
		0xB4, /* collisionRadius */
		{ 0x00, 0x0A }, /* frontalArmour */
		0x0, /* sideArmour */
		0x0, /* rearArmour */
		0x258, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		NULL, /* unk18 */
		0x5D, /* weapon1 */
		0x0, /* gun1X */
		0xFFB5, /* gun1Y */
		0xFFD8, /* gun1Z */
		0x0, /* unk26 */
		0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0x578, /* mass */
		0xD6, /* unk34 */
		0x1DE, /* unk36 */
		0x64, /* collisionHeight */
		0x60, /* unk3A */
		0x2000, /* maxAimPitch */
		0x8, /* acceleration */
		0x280, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003A770_3B370, /* skeletonTemplate */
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
	/* [0x2E] */
	/* Mod: "Gun Doodle", the unused model 0x0A04E398 with the Brain blob's behaviour (type 0x24): it stays where it spawned */
	{
		0xA04E398, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x5290, /* collisionRadiusSquared */
		0x91, /* collisionRadius */
		{ 0x00, 0x00 }, /* frontalArmour */
		0x0, /* sideArmour */
		0x0, /* rearArmour */
		0x15E, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		NULL, /* unk18 */
		MOD_WEAK_DISRUPTOR_WEAPON, /* weapon1 */
		0x0, /* gun1X */
		0x8C, /* gun1Y */
		0x0, /* gun1Z */
		0x0, /* unk26 */
		0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0x578, /* mass */
		0x10E, /* unk34 */
		0xD0, /* unk36 */
		0x10E, /* collisionHeight */
		0x5A, /* unk3A */
		0x800, /* maxAimPitch */
		0x0, /* acceleration */
		0x0, /* unk40 */
		0x0, /* unk42 */
		NULL, /* skeletonTemplate */
		func_802DC230_1F4F40, /* unk48 */
		(void *)func_800800DC_8F08C, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0x50, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x184408, /* unk54 */
		0xFFF2, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802DC4A8_1F51B8, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x2F] */
	/* Mod: "Stinger", built from type 0x03 */
	{
		0xA04D928, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x15F9, /* collisionRadiusSquared */
		0x4B, /* collisionRadius */
		{ 0x00, 0x0A }, /* frontalArmour */
		0x0, /* sideArmour */
		0x0, /* rearArmour */
		0xC8, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		NULL, /* unk18 */
		0x62, /* weapon1 */
		0x0, /* gun1X */
		0xFFB5, /* gun1Y */
		0xFFD8, /* gun1Z */
		0x0, /* unk26 */
		0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0x578, /* mass */
		0x59, /* unk34 */
		0xC7, /* unk36 */
		0x64, /* collisionHeight */
		0x14, /* unk3A */
		0x2000, /* maxAimPitch */
		0x8, /* acceleration */
		0x700, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003A770_3B370, /* skeletonTemplate */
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
	}
};
