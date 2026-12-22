#include <ultra64.h>
#include "common.h"
#include "core/alien_parts.h"
#include "overlay_gameplay/outside/constData2.h"
#include "overlay_gameplay/outside/884C0.h"
#include "overlay_gameplay/outside/B8290_tail.h"
#include "overlay_gameplay/outside/B2CB0.h"
#include "overlay_gameplay/outside/9BFF0.h"
#include "overlay_level/greece/18D7E0.h"

AlienType D_8032B7D0_1E42E0[0x30] = {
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
		NULL, /* componentTemplate */
		NULL, /* unk48 */
		NULL, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0x00, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0, /* unk54 */
		0xFFFF, /* unk58 */
		0x0, /* armourIndex */
		0x00, /* pad5B */
		NULL, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x01] */
	{
		0x1, /* modelDL */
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
		NULL, /* componentTemplate */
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
		NULL, /* componentTemplate */
		func_8008E16C_9D11C, /* unk48 */
		(void *)func_8008E0D8_9D088, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0x50, /* unk51 */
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
		0x9040E08, /* modelDL */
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
		0x54, /* weapon1 */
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
		0x1E, /* unk3A */
		0x2000, /* maxAimPitch */
		0x8, /* acceleration */
		0x400, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003A700_3B300, /* componentTemplate */
		func_8008F9E4_9E994, /* unk48 */
		(void *)func_8008F818_9E7C8, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0x64, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x18803D, /* unk54 */
		0x190, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		OnDeathHandlerScout, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x04] */
	{
		0x9040C48, /* modelDL */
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
		0x2D, /* unk3A */
		0x800, /* maxAimPitch */
		0xC, /* acceleration */
		0xC0, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003A4E0_3B0E0, /* componentTemplate */
		func_800920C0_A1070, /* unk48 */
		(void *)func_80091E70_A0E20, /* unk4C */
		0x1, /* walkerTypeIndex */
		0x64, /* unk51 */
		0x3C, /* unk52 */
		0x00, /* unk53 */
		0x10003E, /* unk54 */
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
		NULL, /* componentTemplate */
		NULL, /* unk48 */
		NULL, /* unk4C */
		0x0, /* walkerTypeIndex */
		0x00, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0, /* unk54 */
		0x0, /* unk58 */
		0x0, /* armourIndex */
		0x00, /* pad5B */
		NULL, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x06] */
	{
		0x9040D28, /* modelDL */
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
		0x2D, /* unk3A */
		0x800, /* maxAimPitch */
		0x8, /* acceleration */
		0x100, /* unk40 */
		0x258, /* unk42 */
		(void *)D_8003A8C0_3B4C0, /* componentTemplate */
		func_802D8724_191234, /* unk48 */
		(void *)func_802D85F8_191108, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0x64, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x18803D, /* unk54 */
		0x190, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802D8898_1913A8, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x07] */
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
		NULL, /* componentTemplate */
		NULL, /* unk48 */
		NULL, /* unk4C */
		0x0, /* walkerTypeIndex */
		0x00, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0, /* unk54 */
		0x0, /* unk58 */
		0x0, /* armourIndex */
		0x00, /* pad5B */
		NULL, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x08] */
	{
		0x9040CD0, /* modelDL */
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
		0x62, /* weapon1 */
		0x0, /* gun1X */
		0x28, /* gun1Y */
		0x81, /* gun1Z */
		0x0, /* unk26 */
		0x3C, /* weapon2 */
		0x33, /* gun2X */
		0xFFA1, /* gun2Y */
		0x7A, /* gun2Z */
		0x898, /* mass */
		0x91, /* unk34 */
		0x100, /* unk36 */
		0xD7, /* collisionHeight */
		0xC8, /* unk3A */
		0x800, /* maxAimPitch */
		0x20, /* acceleration */
		0x100, /* unk40 */
		0x100, /* unk42 */
		(void *)D_8003AB20_3B720, /* componentTemplate */
		func_802D9964_192474, /* unk48 */
		(void *)func_800873A8_96358, /* unk4C */
		0x4, /* walkerTypeIndex */
		0xC8, /* unk51 */
		0x14, /* unk52 */
		0x00, /* unk53 */
		0x18043E, /* unk54 */
		0x64, /* unk58 */
		0x3, /* armourIndex */
		0x00, /* pad5B */
		OnDeathHandlerWarrior2, /* onDeath */
		{ 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x09] */
	{
		0x9040D98, /* modelDL */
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
		0x54, /* weapon1 */
		0x14, /* gun1X */
		0x2F, /* gun1Y */
		0x78, /* gun1Z */
		0x0, /* unk26 */
		0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0xBB8, /* mass */
		0x8C, /* unk34 */
		0x64, /* unk36 */
		0x7E, /* collisionHeight */
		0x4B, /* unk3A */
		0x1000, /* maxAimPitch */
		0x0, /* acceleration */
		0x0, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003B540_3C140, /* componentTemplate */
		func_802D738C_18FE9C, /* unk48 */
		(void *)func_800800DC_8F08C, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0xC8, /* unk51 */
		0x14, /* unk52 */
		0x00, /* unk53 */
		0x401A460C, /* unk54 */
		0x46, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802D775C_19026C, /* onDeath */
		{ 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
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
		0xA, /* unk3A */
		0x800, /* maxAimPitch */
		0x20, /* acceleration */
		0x400, /* unk40 */
		0x800, /* unk42 */
		(void *)D_8003AEF0_3BAF0, /* componentTemplate */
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
		NULL, /* componentTemplate */
		NULL, /* unk48 */
		NULL, /* unk4C */
		0x0, /* walkerTypeIndex */
		0x00, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0, /* unk54 */
		0x0, /* unk58 */
		0x0, /* armourIndex */
		0x00, /* pad5B */
		NULL, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x0C] */
	{
		0x9040CD0, /* modelDL */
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
		0x62, /* weapon1 */
		0x0, /* gun1X */
		0x28, /* gun1Y */
		0x81, /* gun1Z */
		0x0, /* unk26 */
		0x3C, /* weapon2 */
		0x33, /* gun2X */
		0xFFA1, /* gun2Y */
		0x7A, /* gun2Z */
		0x898, /* mass */
		0x91, /* unk34 */
		0x100, /* unk36 */
		0xD7, /* collisionHeight */
		0xC8, /* unk3A */
		0x800, /* maxAimPitch */
		0x20, /* acceleration */
		0x100, /* unk40 */
		0x100, /* unk42 */
		(void *)D_8003AB20_3B720, /* componentTemplate */
		func_802D9964_192474, /* unk48 */
		(void *)func_800873A8_96358, /* unk4C */
		0x4, /* walkerTypeIndex */
		0xC8, /* unk51 */
		0x14, /* unk52 */
		0x00, /* unk53 */
		0x18043E, /* unk54 */
		0x80, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		OnDeathHandlerWarrior2, /* onDeath */
		{ 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x0D] */
	{
		0x9040A88, /* modelDL */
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
		0xF, /* unk3A */
		0x0, /* maxAimPitch */
		0x80, /* acceleration */
		0x180, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003B470_3C070, /* componentTemplate */
		func_802D7FC0_190AD0, /* unk48 */
		(void *)func_800873A8_96358, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0x64, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x2018443E, /* unk54 */
		0xA, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802D8150_190C60, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x0E] */
	{
		0x9040BF0, /* modelDL */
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
		0x78, /* gun2Z */
		0x1C2, /* mass */
		0x30, /* unk34 */
		0x6E, /* unk36 */
		0x1E, /* collisionHeight */
		0xA, /* unk3A */
		0x800, /* maxAimPitch */
		0x10, /* acceleration */
		0xA0, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003A5C0_3B1C0, /* componentTemplate */
		func_80093438_A23E8, /* unk48 */
		(void *)func_8009335C_A230C, /* unk4C */
		0x0, /* walkerTypeIndex */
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
		NULL, /* componentTemplate */
		NULL, /* unk48 */
		NULL, /* unk4C */
		0x0, /* walkerTypeIndex */
		0x00, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0, /* unk54 */
		0x0, /* unk58 */
		0x0, /* armourIndex */
		0x00, /* pad5B */
		NULL, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x10] */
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
		NULL, /* componentTemplate */
		NULL, /* unk48 */
		NULL, /* unk4C */
		0x0, /* walkerTypeIndex */
		0x00, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0, /* unk54 */
		0x0, /* unk58 */
		0x0, /* armourIndex */
		0x00, /* pad5B */
		NULL, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x11] */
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
		NULL, /* componentTemplate */
		NULL, /* unk48 */
		NULL, /* unk4C */
		0x0, /* walkerTypeIndex */
		0x00, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0, /* unk54 */
		0x0, /* unk58 */
		0x0, /* armourIndex */
		0x00, /* pad5B */
		NULL, /* onDeath */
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
		NULL, /* componentTemplate */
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
		NULL, /* componentTemplate */
		NULL, /* unk48 */
		NULL, /* unk4C */
		0x0, /* walkerTypeIndex */
		0x00, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0, /* unk54 */
		0x0, /* unk58 */
		0x0, /* armourIndex */
		0x00, /* pad5B */
		NULL, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x14] */
	{
		0x9040A08, /* modelDL */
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
		(void *)D_8003AF60_3BB60, /* componentTemplate */
		func_802D911C_191C2C, /* unk48 */
		(void *)func_802D90C8_191BD8, /* unk4C */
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
		0x9040A48, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x2710, /* collisionRadiusSquared */
		0x64, /* collisionRadius */
		{ 0x00, 0x19 }, /* frontalArmour */
		0x0, /* sideArmour */
		0x19, /* rearArmour */
		0xC8, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		D_80147F9C_156F4C, /* unk18 */
		0x55, /* weapon1 */
		0xFFDC, /* gun1X */
		0x3F, /* gun1Y */
		0x5A, /* gun1Z */
		0x0, /* unk26 */
		0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0xC8, /* mass */
		0x14, /* unk34 */
		0x16, /* unk36 */
		0x36, /* collisionHeight */
		0x50, /* unk3A */
		0x0, /* maxAimPitch */
		0x10, /* acceleration */
		0x80, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003B520_3C120, /* componentTemplate */
		func_802D8BAC_1916BC, /* unk48 */
		(void *)func_800873A8_96358, /* unk4C */
		0x3, /* walkerTypeIndex */
		0x64, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x8043E, /* unk54 */
		0x3A, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802D8D84_191894, /* onDeath */
		{ 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x16] */
	{
		0x9040EC0, /* modelDL */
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
		0x55, /* weapon1 */
		0x3E, /* gun1X */
		0x25, /* gun1Y */
		0x1E, /* gun1Z */
		0x0, /* unk26 */
		0x20, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0x7D00, /* mass */
		0x8E, /* unk34 */
		0x6B, /* unk36 */
		0x9C, /* collisionHeight */
		0xC8, /* unk3A */
		0xC00, /* maxAimPitch */
		0x40, /* acceleration */
		0x500, /* unk40 */
		0x1F4, /* unk42 */
		(void *)D_8003B110_3BD10, /* componentTemplate */
		func_80093C7C_A2C2C, /* unk48 */
		(void *)func_800946A4_A3654, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0xC8, /* unk51 */
		0xFF, /* unk52 */
		0x00, /* unk53 */
		0x6018453C, /* unk54 */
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
		0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0x7D0, /* mass */
		0x50, /* unk34 */
		0x50, /* unk36 */
		0x64, /* collisionHeight */
		0xC8, /* unk3A */
		0x800, /* maxAimPitch */
		0x0, /* acceleration */
		0x0, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003B460_3C060, /* componentTemplate */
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
		0x190, /* unk3A */
		0x800, /* maxAimPitch */
		0x0, /* acceleration */
		0x0, /* unk40 */
		0x0, /* unk42 */
		NULL, /* componentTemplate */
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
		0x9040AC8, /* modelDL */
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
		0x7D, /* unk3A */
		0x800, /* maxAimPitch */
		0xC, /* acceleration */
		0x80, /* unk40 */
		0x100, /* unk42 */
		(void *)D_8003A620_3B220, /* componentTemplate */
		func_80091220_A01D0, /* unk48 */
		(void *)func_800908C4_9F874, /* unk4C */
		0x2, /* walkerTypeIndex */
		0x3C, /* unk51 */
		0x1E, /* unk52 */
		0x00, /* unk53 */
		0xC003E, /* unk54 */
		0x50, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_8008A3EC_9939C, /* onDeath */
		{ 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x1A] */
	{
		0x9040B38, /* modelDL */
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
		0x5D, /* weapon1 */
		0x0, /* gun1X */
		0xF6, /* gun1Y */
		0x55, /* gun1Z */
		0x0, /* unk26 */
		0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0x7FFF, /* mass */
		0x1A0, /* unk34 */
		0x29A, /* unk36 */
		0x196, /* collisionHeight */
		0x4B0, /* unk3A */
		0x3000, /* maxAimPitch */
		0x0, /* acceleration */
		0x0, /* unk40 */
		0x80, /* unk42 */
		(void *)D_8003A940_3B540, /* componentTemplate */
		func_800A4C28_B3BD8, /* unk48 */
		(void *)func_800A41B0_B3160, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0x78, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x805C403C, /* unk54 */
		0x0, /* unk58 */
		0x0, /* armourIndex */
		0x00, /* pad5B */
		OnDeathHandlerProcessor, /* onDeath */
		{ 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x1B] */
	{
		0xE006A08, /* modelDL */
		{ 0x0E, 0x01, 0xEF, 0xB0 }, /* pad4 */
		0x1FA40, /* collisionRadiusSquared */
		0x12C, /* collisionRadius */
		{ 0x00, 0x28 }, /* frontalArmour */
		0x46, /* sideArmour */
		0x46, /* rearArmour */
		0x1F40, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		D_80148244_1571F4, /* unk18 */
		0x30, /* weapon1 */
		0x19, /* gun1X */
		0xC3, /* gun1Y */
		0x19, /* gun1Z */
		0x0, /* unk26 */
		0x53, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0xF0, /* gun2Z */
		0x4E20, /* mass */
		0x258, /* unk34 */
		0x2BC, /* unk36 */
		0x78, /* collisionHeight */
		0x2710, /* unk3A */
		0x3E8, /* maxAimPitch */
		0x20, /* acceleration */
		0x200, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003A190_3AD90, /* componentTemplate */
		func_802DA3EC_192EFC, /* unk48 */
		(void *)func_802DA3EC_192EFC, /* unk4C */
		0x8, /* walkerTypeIndex */
		0xC8, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x7A0608, /* unk54 */
		0xAF, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		OnDeathHandlerCrabBoss, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x1C] */
	{
		0xE006988, /* modelDL */
		{ 0x0E, 0x01, 0xDF, 0xB0 }, /* pad4 */
		0x1DE84, /* collisionRadiusSquared */
		0x118, /* collisionRadius */
		{ 0x00, 0x28 }, /* frontalArmour */
		0x46, /* sideArmour */
		0x50, /* rearArmour */
		0x7D0, /* unk14 */
		0x10, /* collisionFlags */
		0x00, /* pad17 */
		D_80148250_157200, /* unk18 */
		0, /* weapon1 */
		0xC5, /* gun1X */
		0xFFAE, /* gun1Y */
		0x109, /* gun1Z */
		0x0, /* unk26 */
		0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0x2710, /* mass */
		0x1F4, /* unk34 */
		0x44C, /* unk36 */
		0xC8, /* collisionHeight */
		0x3A98, /* unk3A */
		0x0, /* maxAimPitch */
		0x20, /* acceleration */
		0x200, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003A150_3AD50, /* componentTemplate */
		func_802DBA00_194510, /* unk48 */
		(void *)func_802DBA00_194510, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0x64, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x40220001, /* unk54 */
		0x32, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		OnDeathHandlerCrabBossLowerLeftArm, /* onDeath */
		{ 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x1D] */
	{
		0xE006908, /* modelDL */
		{ 0x0E, 0x01, 0xE7, 0xB0 }, /* pad4 */
		0x1DE84, /* collisionRadiusSquared */
		0x118, /* collisionRadius */
		{ 0x00, 0x28 }, /* frontalArmour */
		0x46, /* sideArmour */
		0x50, /* rearArmour */
		0x7D0, /* unk14 */
		0x10, /* collisionFlags */
		0x00, /* pad17 */
		D_80148264_157214, /* unk18 */
		0, /* weapon1 */
		0x99, /* gun1X */
		0xFFA3, /* gun1Y */
		0x181, /* gun1Z */
		0x0, /* unk26 */
		0, /* weapon2 */
		0x21, /* gun2X */
		0xFF97, /* gun2Y */
		0x12C, /* gun2Z */
		0x4E20, /* mass */
		0x190, /* unk34 */
		0x3E8, /* unk36 */
		0x12C, /* collisionHeight */
		0x3A98, /* unk3A */
		0x0, /* maxAimPitch */
		0x20, /* acceleration */
		0x200, /* unk40 */
		0x80, /* unk42 */
		(void *)D_8003A110_3AD10, /* componentTemplate */
		func_802DBBBC_1946CC, /* unk48 */
		(void *)func_802DBBBC_1946CC, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0x64, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x40220001, /* unk54 */
		0x32, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802DC98C_19549C, /* onDeath */
		{ 0x13, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x1E] */
	{
		0xE0069C8, /* modelDL */
		{ 0x0E, 0x01, 0xE3, 0xB0 }, /* pad4 */
		0x1DE84, /* collisionRadiusSquared */
		0x118, /* collisionRadius */
		{ 0x00, 0x28 }, /* frontalArmour */
		0x46, /* sideArmour */
		0x50, /* rearArmour */
		0x7D0, /* unk14 */
		0x10, /* collisionFlags */
		0x00, /* pad17 */
		D_80148278_157228, /* unk18 */
		0, /* weapon1 */
		0xFF30, /* gun1X */
		0xFFAF, /* gun1Y */
		0x10C, /* gun1Z */
		0x0, /* unk26 */
		0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0x2710, /* mass */
		0x1F4, /* unk34 */
		0x44C, /* unk36 */
		0xC8, /* collisionHeight */
		0x3A98, /* unk3A */
		0x0, /* maxAimPitch */
		0x20, /* acceleration */
		0x200, /* unk40 */
		0x80, /* unk42 */
		(void *)D_8003A170_3AD70, /* componentTemplate */
		func_802DBDDC_1948EC, /* unk48 */
		(void *)func_802DBDDC_1948EC, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0x96, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x40220001, /* unk54 */
		0x32, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802DC9FC_19550C, /* onDeath */
		{ 0x12, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x1F] */
	{
		0xE006948, /* modelDL */
		{ 0x0E, 0x01, 0xEB, 0xB0 }, /* pad4 */
		0x1DE84, /* collisionRadiusSquared */
		0x118, /* collisionRadius */
		{ 0x00, 0x28 }, /* frontalArmour */
		0x46, /* sideArmour */
		0x50, /* rearArmour */
		0x7D0, /* unk14 */
		0x10, /* collisionFlags */
		0x00, /* pad17 */
		D_80148290_157240, /* unk18 */
		0, /* weapon1 */
		0xFF66, /* gun1X */
		0xFFA3, /* gun1Y */
		0x183, /* gun1Z */
		0x0, /* unk26 */
		0, /* weapon2 */
		0xFFCD, /* gun2X */
		0xFF97, /* gun2Y */
		0x12C, /* gun2Z */
		0x2710, /* mass */
		0x1F4, /* unk34 */
		0x3E8, /* unk36 */
		0x12C, /* collisionHeight */
		0x3A98, /* unk3A */
		0x0, /* maxAimPitch */
		0x20, /* acceleration */
		0x200, /* unk40 */
		0x80, /* unk42 */
		(void *)D_8003A130_3AD30, /* componentTemplate */
		func_802DBF98_194AA8, /* unk48 */
		(void *)func_802DBF98_194AA8, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0x78, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x40220001, /* unk54 */
		0x32, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802DCA6C_19557C, /* onDeath */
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
		NULL, /* componentTemplate */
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
		NULL, /* componentTemplate */
		NULL, /* unk48 */
		NULL, /* unk4C */
		0x0, /* walkerTypeIndex */
		0x00, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0, /* unk54 */
		0x0, /* unk58 */
		0x0, /* armourIndex */
		0x00, /* pad5B */
		NULL, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x22] */
	{
		0x9040A48, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x2710, /* collisionRadiusSquared */
		0x64, /* collisionRadius */
		{ 0x00, 0x19 }, /* frontalArmour */
		0x0, /* sideArmour */
		0x19, /* rearArmour */
		0xC8, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		D_80147F9C_156F4C, /* unk18 */
		0x55, /* weapon1 */
		0xFFDC, /* gun1X */
		0x3F, /* gun1Y */
		0x5A, /* gun1Z */
		0x0, /* unk26 */
		0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0xC8, /* mass */
		0x14, /* unk34 */
		0x16, /* unk36 */
		0x36, /* collisionHeight */
		0x50, /* unk3A */
		0x0, /* maxAimPitch */
		0x10, /* acceleration */
		0x80, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003B520_3C120, /* componentTemplate */
		func_802D8BAC_1916BC, /* unk48 */
		(void *)func_800873A8_96358, /* unk4C */
		0x3, /* walkerTypeIndex */
		0x64, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x8043E, /* unk54 */
		0x3A, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802D8D84_191894, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x23] */
	{
		0x0, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x121, /* collisionRadiusSquared */
		0x11, /* collisionRadius */
		{ 0x00, 0x32 }, /* frontalArmour */
		0x32, /* sideArmour */
		0x32, /* rearArmour */
		0x7D0, /* unk14 */
		0x01, /* collisionFlags */
		0x00, /* pad17 */
		D_8014818C_15713C, /* unk18 */
		0x4, /* weapon1 */
		0x0, /* gun1X */
		0x1E, /* gun1Y */
		0x0, /* gun1Z */
		0x0, /* unk26 */
		0x1, /* weapon2 */
		0x0, /* gun2X */
		0x14, /* gun2Y */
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
		NULL, /* componentTemplate */
		func_800ADFE8_BCF98, /* unk48 */
		(void *)func_800ADFC0_BCF70, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0x64, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x1003C, /* unk54 */
		0x0, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_8008CF8C_9BF3C, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x24] */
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
		NULL, /* componentTemplate */
		NULL, /* unk48 */
		NULL, /* unk4C */
		0x0, /* walkerTypeIndex */
		0x00, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0, /* unk54 */
		0x0, /* unk58 */
		0x0, /* armourIndex */
		0x00, /* pad5B */
		NULL, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x25] */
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
		NULL, /* componentTemplate */
		NULL, /* unk48 */
		NULL, /* unk4C */
		0x0, /* walkerTypeIndex */
		0x00, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0, /* unk54 */
		0x0, /* unk58 */
		0x0, /* armourIndex */
		0x00, /* pad5B */
		NULL, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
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
		NULL, /* componentTemplate */
		NULL, /* unk48 */
		NULL, /* unk4C */
		0x0, /* walkerTypeIndex */
		0x00, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0, /* unk54 */
		0x0, /* unk58 */
		0x0, /* armourIndex */
		0x00, /* pad5B */
		NULL, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x27] */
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
		NULL, /* componentTemplate */
		NULL, /* unk48 */
		NULL, /* unk4C */
		0x0, /* walkerTypeIndex */
		0x00, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0, /* unk54 */
		0x0, /* unk58 */
		0x0, /* armourIndex */
		0x00, /* pad5B */
		NULL, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x28] */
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
		NULL, /* componentTemplate */
		NULL, /* unk48 */
		NULL, /* unk4C */
		0x0, /* walkerTypeIndex */
		0x00, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0, /* unk54 */
		0x0, /* unk58 */
		0x0, /* armourIndex */
		0x00, /* pad5B */
		NULL, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x29] */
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
		NULL, /* componentTemplate */
		NULL, /* unk48 */
		NULL, /* unk4C */
		0x0, /* walkerTypeIndex */
		0x00, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0, /* unk54 */
		0x0, /* unk58 */
		0x0, /* armourIndex */
		0x00, /* pad5B */
		NULL, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x2A] */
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
		NULL, /* componentTemplate */
		NULL, /* unk48 */
		NULL, /* unk4C */
		0x0, /* walkerTypeIndex */
		0x00, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0, /* unk54 */
		0x0, /* unk58 */
		0x0, /* armourIndex */
		0x00, /* pad5B */
		NULL, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x2B] */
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
		NULL, /* componentTemplate */
		NULL, /* unk48 */
		NULL, /* unk4C */
		0x0, /* walkerTypeIndex */
		0x00, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0, /* unk54 */
		0x0, /* unk58 */
		0x0, /* armourIndex */
		0x00, /* pad5B */
		NULL, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x2C] */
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
		NULL, /* componentTemplate */
		NULL, /* unk48 */
		NULL, /* unk4C */
		0x0, /* walkerTypeIndex */
		0x00, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0, /* unk54 */
		0x0, /* unk58 */
		0x0, /* armourIndex */
		0x00, /* pad5B */
		NULL, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x2D] */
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
		NULL, /* componentTemplate */
		NULL, /* unk48 */
		NULL, /* unk4C */
		0x0, /* walkerTypeIndex */
		0x00, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0, /* unk54 */
		0x0, /* unk58 */
		0x0, /* armourIndex */
		0x00, /* pad5B */
		NULL, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x2E] */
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
		NULL, /* componentTemplate */
		NULL, /* unk48 */
		NULL, /* unk4C */
		0x0, /* walkerTypeIndex */
		0x00, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0, /* unk54 */
		0x0, /* unk58 */
		0x0, /* armourIndex */
		0x00, /* pad5B */
		NULL, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x2F] */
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
		NULL, /* componentTemplate */
		NULL, /* unk48 */
		NULL, /* unk4C */
		0x0, /* walkerTypeIndex */
		0x00, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0, /* unk54 */
		0x0, /* unk58 */
		0x0, /* armourIndex */
		0x00, /* pad5B */
		NULL, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	}
};
