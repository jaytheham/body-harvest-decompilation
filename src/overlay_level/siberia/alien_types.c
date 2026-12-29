#include <ultra64.h>
#include "common.h"
#include "core/alien_parts.h"
#include "overlay_gameplay/outside/constData2.h"
#include "overlay_gameplay/outside/884C0.h"
#include "overlay_gameplay/outside/B8290_tail.h"
#include "overlay_gameplay/outside/B2CB0.h"
#include "overlay_gameplay/outside/9BFF0.h"
#include "overlay_level/siberia/2B7100.h"

AlienType D_8032B7D0_30F720[0x30] = {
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
		0x1000, /* unk42 */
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
		0x8C, /* unk51 */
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
		0xC0438E0, /* modelDL */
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
		0x8F, /* unk34 */
		0x13F, /* unk36 */
		0x64, /* collisionHeight */
		0x3C, /* unk3A */
		0x2000, /* maxAimPitch */
		0x8, /* acceleration */
		0x400, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003A850_3B450, /* skeletonTemplate */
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
		0xC043688, /* modelDL */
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
		0x5A, /* unk3A */
		0x800, /* maxAimPitch */
		0xC, /* acceleration */
		0xC0, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003A590_3B190, /* skeletonTemplate */
		func_800920C0_A1070, /* unk48 */
		(void *)func_80091E70_A0E20, /* unk4C */
		0x01, /* walkerTypeIndex */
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
		0xC043EC8, /* modelDL */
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
		0x0, /* weapon2 */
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
		func_802DB3F0_2BD820, /* unk48 */
		(void *)func_800800DC_8F08C, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0x50, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x184408, /* unk54 */
		0x28, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802DB620_2BDA50, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x06] */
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
	/* [0x07] */
	{
		0xC043ED8, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x2710, /* collisionRadiusSquared */
		0x64, /* collisionRadius */
		{ 0x00, 0x1E }, /* frontalArmour */
		0xF, /* sideArmour */
		0x0, /* rearArmour */
		0xFA, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		D_801480C0_157070, /* unk18 */
		0x5F, /* weapon1 */
		0x0, /* gun1X */
		0xFFE7, /* gun1Y */
		0x6E, /* gun1Z */
		0x0, /* unk26 */
		0x0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0x7D0, /* mass */
		0x5F, /* unk34 */
		0x5F, /* unk36 */
		0x13C, /* collisionHeight */
		0x96, /* unk3A */
		0x800, /* maxAimPitch */
		0x20, /* acceleration */
		0x400, /* unk40 */
		0x1F4, /* unk42 */
		(void *)D_8003B700_3C300, /* skeletonTemplate */
		func_802DAA20_2BCE50, /* unk48 */
		(void *)func_802DACA0_2BD0D0, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0x78, /* unk51 */
		0x14, /* unk52 */
		0x00, /* unk53 */
		0x101A047C, /* unk54 */
		0xC8, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802DAD00_2BD130, /* onDeath */
		{ 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x08] */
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
	/* [0x09] */
	{
		0xC043998, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x4204, /* collisionRadiusSquared */
		0x82, /* collisionRadius */
		{ 0x00, 0x32 }, /* frontalArmour */
		0x1E, /* sideArmour */
		0x0, /* rearArmour */
		0x258, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		D_80148004_156FB4, /* unk18 */
		0x21, /* weapon1 */
		0xFFD5, /* gun1X */
		0x37, /* gun1Y */
		0x69, /* gun1Z */
		0x0, /* unk26 */
		0x62, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x64, /* gun2Z */
		0x9C4, /* mass */
		0xC4, /* unk34 */
		0x103, /* unk36 */
		0x8A, /* collisionHeight */
		0xC8, /* unk3A */
		0x800, /* maxAimPitch */
		0x18, /* acceleration */
		0x200, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003ABA0_3B7A0, /* skeletonTemplate */
		func_802D9BFC_2BC02C, /* unk48 */
		(void *)func_802D9FB4_2BC3E4, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0xC8, /* unk51 */
		0x14, /* unk52 */
		0x00, /* unk53 */
		0x603A243F, /* unk54 */
		0x64, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802D9FE4_2BC414, /* onDeath */
		{ 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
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
		0x0, /* weapon2 */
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
		0x460, /* unk40 */
		0x800, /* unk42 */
		(void *)D_8003AEF0_3BAF0, /* skeletonTemplate */
		func_802DEB5C_2C0F8C, /* unk48 */
		(void *)func_80092DFC_A1DAC, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0xC8, /* unk51 */
		0x50, /* unk52 */
		0x00, /* unk53 */
		0x18843D, /* unk54 */
		0x258, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802E0D48_2C3178, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x0B] */
	{
		0xC0436E0, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x3D09, /* collisionRadiusSquared */
		0x7D, /* collisionRadius */
		{ 0x00, 0x1E }, /* frontalArmour */
		0x32, /* sideArmour */
		0x32, /* rearArmour */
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
		(void *)D_8003ABD0_3B7D0, /* skeletonTemplate */
		func_802D7CD4_2BA104, /* unk48 */
		(void *)func_800873A8_96358, /* unk4C */
		0x06, /* walkerTypeIndex */
		0x64, /* unk51 */
		0x96, /* unk52 */
		0x00, /* unk53 */
		0x32043E, /* unk54 */
		0x78, /* unk58 */
		0x01, /* armourIndex */
		0x00, /* pad5B */
		func_802D8930_2BAD60, /* onDeath */
		{ 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x0C] */
	{
		0xC0437F8, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x6400, /* collisionRadiusSquared */
		0xA0, /* collisionRadius */
		{ 0x00, 0x28 }, /* frontalArmour */
		0x32, /* sideArmour */
		0x32, /* rearArmour */
		0x4B0, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		D_8014805C_15700C, /* unk18 */
		0x35, /* weapon1 */
		0x0, /* gun1X */
		0xB4, /* gun1Y */
		0xA0, /* gun1Z */
		0x0, /* unk26 */
		0x38, /* weapon2 */
		0x8B, /* gun2X */
		0x2, /* gun2Y */
		0x158, /* gun2Z */
		0x7D00, /* mass */
		0x7A, /* unk34 */
		0x7A, /* unk36 */
		0x146, /* collisionHeight */
		0x12C, /* unk3A */
		0x800, /* maxAimPitch */
		0xA, /* acceleration */
		0x80, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003ACF0_3B8F0, /* skeletonTemplate */
		func_802D84B0_2BA8E0, /* unk48 */
		(void *)func_800873A8_96358, /* unk4C */
		0x07, /* walkerTypeIndex */
		0x64, /* unk51 */
		0xFF, /* unk52 */
		0x00, /* unk53 */
		0x3A043E, /* unk54 */
		0x64, /* unk58 */
		0x01, /* armourIndex */
		0x00, /* pad5B */
		func_802D923C_2BB66C, /* onDeath */
		{ 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x0D] */
	{
		0xC0438E0, /* modelDL */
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
		0x8F, /* unk34 */
		0x13F, /* unk36 */
		0x64, /* collisionHeight */
		0x3C, /* unk3A */
		0x2000, /* maxAimPitch */
		0x8, /* acceleration */
		0x400, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003A850_3B450, /* skeletonTemplate */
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
	/* [0x0E] */
	{
		0xC043CA0, /* modelDL */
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
		0x7B, /* gun2Z */
		0x1C2, /* mass */
		0x30, /* unk34 */
		0x6E, /* unk36 */
		0x1E, /* collisionHeight */
		0x14, /* unk3A */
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
		0xC043998, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x4204, /* collisionRadiusSquared */
		0x82, /* collisionRadius */
		{ 0x00, 0x32 }, /* frontalArmour */
		0x1E, /* sideArmour */
		0x0, /* rearArmour */
		0x258, /* unk14 */
		0x01, /* collisionFlags */
		0x00, /* pad17 */
		D_80148004_156FB4, /* unk18 */
		0x21, /* weapon1 */
		0xFFD5, /* gun1X */
		0x37, /* gun1Y */
		0x69, /* gun1Z */
		0x0, /* unk26 */
		0x62, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x64, /* gun2Z */
		0x9C4, /* mass */
		0xC4, /* unk34 */
		0x103, /* unk36 */
		0x8A, /* collisionHeight */
		0xC8, /* unk3A */
		0x800, /* maxAimPitch */
		0x18, /* acceleration */
		0x200, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003ABA0_3B7A0, /* skeletonTemplate */
		func_802D9BFC_2BC02C, /* unk48 */
		(void *)func_800873A8_96358, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0xC8, /* unk51 */
		0xFF, /* unk52 */
		0x00, /* unk53 */
		0x603A243F, /* unk54 */
		0x46, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802D9FE4_2BC414, /* onDeath */
		{ 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x10] */
	/* Mod: "Ice Scout", built from type 0x03 */
	{
		0xC0438E0, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x1FA4, /* collisionRadiusSquared */
		0x5A, /* collisionRadius */
		{ 0x00, 0x0A }, /* frontalArmour */
		0x0, /* sideArmour */
		0x0, /* rearArmour */
		0xC8, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		NULL, /* unk18 */
		0x54, /* weapon1 */
		0x0, /* gun1X */
		0xFFB5, /* gun1Y */
		0xFFD8, /* gun1Z */
		0x0, /* unk26 */
		0x0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0x578, /* mass */
		0x6B, /* unk34 */
		0xEF, /* unk36 */
		0x64, /* collisionHeight */
		0x40, /* unk3A */
		0x2000, /* maxAimPitch */
		0x8, /* acceleration */
		0x400, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003A850_3B450, /* skeletonTemplate */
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
	/* [0x11] */
	/* Mod: "Kamikaze", built from type 0x0E. Fires the wee laser as it closes in (ModKamikazeUpdate) */
	{
		0xC043CA0, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x559, /* collisionRadiusSquared */
		0x25, /* collisionRadius */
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
		0xD, /* weapon2 */
		0x0, /* gun2X */
		0xFFFD, /* gun2Y */
		0x5C, /* gun2Z */
		0x1C2, /* mass */
		0x24, /* unk34 */
		0x52, /* unk36 */
		0x1E, /* collisionHeight */
		0x8, /* unk3A */
		0x800, /* maxAimPitch */
		0x10, /* acceleration */
		0xE0, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003A5F0_3B1F0, /* skeletonTemplate */
		ModKamikazeUpdate, /* unk48 */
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
		0x00, /* collisionFlags */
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
	{
		0xC043CF8, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x57E4, /* collisionRadiusSquared */
		0x96, /* collisionRadius */
		{ 0x00, 0x00 }, /* frontalArmour */
		0x0, /* sideArmour */
		0x0, /* rearArmour */
		0x7D0, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		D_80148068_157018, /* unk18 */
		0x3D, /* weapon1 */
		0x0, /* gun1X */
		0xFFC4, /* gun1Y */
		0xB4, /* gun1Z */
		0x0, /* unk26 */
		0xD, /* weapon2 */
		0x0, /* gun2X */
		0x20, /* gun2Y */
		0xA0, /* gun2Z */
		0x7D00, /* mass */
		0x73, /* unk34 */
		0xC8, /* unk36 */
		0x14F, /* collisionHeight */
		0x5DC, /* unk3A */
		0x800, /* maxAimPitch */
		0x40, /* acceleration */
		0x300, /* unk40 */
		0x320, /* unk42 */
		(void *)D_8003B7A0_3C3A0, /* skeletonTemplate */
		func_802DD668_2BFA98, /* unk48 */
		(void *)func_802DDE3C_2C026C, /* unk4C */
		0x0A, /* walkerTypeIndex */
		0x64, /* unk51 */
		0xFF, /* unk52 */
		0x00, /* unk53 */
		0xA018043E, /* unk54 */
		0x50, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802DDFF0_2C0420, /* onDeath */
		{ 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x14] */
	{
		0xC043AA8, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x2E59, /* collisionRadiusSquared */
		0x6C, /* collisionRadius */
		{ 0x00, 0x14 }, /* frontalArmour */
		0x14, /* sideArmour */
		0x14, /* rearArmour */
		0x96, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		D_80148108_1570B8, /* unk18 */
		0x55, /* weapon1 */
		0x37, /* gun1X */
		0x0, /* gun1Y */
		0x5A, /* gun1Z */
		0x0, /* unk26 */
		0x0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0xBB8, /* mass */
		0x56, /* unk34 */
		0xC0, /* unk36 */
		0x35, /* collisionHeight */
		0x4B, /* unk3A */
		0x800, /* maxAimPitch */
		0x10, /* acceleration */
		0xC0, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003B6B0_3C2B0, /* skeletonTemplate */
		func_802DA4CC_2BC8FC, /* unk48 */
		(void *)func_800873A8_96358, /* unk4C */
		0x09, /* walkerTypeIndex */
		0xC8, /* unk51 */
		0x14, /* unk52 */
		0x00, /* unk53 */
		0x18063C, /* unk54 */
		0x3C, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802DA7CC_2BCBFC, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x15] */
	{
		0xC043B30, /* modelDL */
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
		0x38, /* weapon1 */
		0x46, /* gun1X */
		0x0, /* gun1Y */
		0xB4, /* gun1Z */
		0x0, /* unk26 */
		0x21, /* weapon2 */
		0x3C, /* gun2X */
		0xFFE0, /* gun2Y */
		0x82, /* gun2Z */
		0xFA0, /* mass */
		0x64, /* unk34 */
		0x8C, /* unk36 */
		0x15E, /* collisionHeight */
		0xC8, /* unk3A */
		0x2000, /* maxAimPitch */
		0x10, /* acceleration */
		0x300, /* unk40 */
		0x2BC, /* unk42 */
		(void *)D_8003B630_3C230, /* skeletonTemplate */
		func_802DAEBC_2BD2EC, /* unk48 */
		(void *)func_802DB390_2BD7C0, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0x64, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x411A853D, /* unk54 */
		0x190, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_8008C0F8_9B0A8, /* onDeath */
		{ 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x16] */
	{
		0xC043E10, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x7E90, /* collisionRadiusSquared */
		0xB4, /* collisionRadius */
		{ 0x00, 0x00 }, /* frontalArmour */
		0x32, /* sideArmour */
		0x32, /* rearArmour */
		0xBB8, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		D_80148138_1570E8, /* unk18 */
		0xF, /* weapon1 */
		0x78, /* gun1X */
		0x3C, /* gun1Y */
		0xAC, /* gun1Z */
		0x0, /* unk26 */
		0x22, /* weapon2 */
		0x0, /* gun2X */
		0x3C, /* gun2Y */
		0x64, /* gun2Z */
		0x7D00, /* mass */
		0xF3, /* unk34 */
		0x16C, /* unk36 */
		0xDA, /* collisionHeight */
		0x320, /* unk3A */
		0xC00, /* maxAimPitch */
		0x30, /* acceleration */
		0x300, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003B2E0_3BEE0, /* skeletonTemplate */
		func_802DBF54_2BE384, /* unk48 */
		(void *)func_802DC4A0_2BE8D0, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0xC8, /* unk51 */
		0xFF, /* unk52 */
		0x00, /* unk53 */
		0x621A6E3C, /* unk54 */
		0xC8, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802DC4D0_2BE900, /* onDeath */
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
		0x190, /* unk3A */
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
		0x320, /* unk3A */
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
		0xC043630, /* modelDL */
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
		0xFA, /* unk3A */
		0x800, /* maxAimPitch */
		0xC, /* acceleration */
		0x80, /* unk40 */
		0x100, /* unk42 */
		(void *)D_8003A6C0_3B2C0, /* skeletonTemplate */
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
		0xC0439F0, /* modelDL */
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
		0x2F, /* weapon1 */
		0x87, /* gun1X */
		0x71, /* gun1Y */
		0xD5, /* gun1Z */
		0x0, /* unk26 */
		0x0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0x7FFF, /* mass */
		0x1A0, /* unk34 */
		0x29A, /* unk36 */
		0x196, /* collisionHeight */
		0x7C8, /* unk3A */
		0x800, /* maxAimPitch */
		0x20, /* acceleration */
		0x0, /* unk40 */
		0x80, /* unk42 */
		(void *)D_8003AA30_3B630, /* skeletonTemplate */
		func_800A4C28_B3BD8, /* unk48 */
		(void *)func_800A41B0_B3160, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0x78, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x805C403C, /* unk54 */
		0x0, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		OnDeathHandlerProcessor, /* onDeath */
		{ 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x1B] */
	{
		0xE01DE50, /* modelDL */
		{ 0x0E, 0x02, 0x0B, 0xB0 }, /* pad4 */
		0x17764, /* collisionRadiusSquared */
		0x136, /* collisionRadius */
		{ 0x00, 0x1E }, /* frontalArmour */
		0x1E, /* sideArmour */
		0x14, /* rearArmour */
		0xFA0, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		D_801482E0_157290, /* unk18 */
		0x0, /* weapon1 */
		0x0, /* gun1X */
		0x0, /* gun1Y */
		0x0, /* gun1Z */
		0x0, /* unk26 */
		0x0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0x4E20, /* mass */
		0x28A, /* unk34 */
		0x302, /* unk36 */
		0x266, /* collisionHeight */
		0x2710, /* unk3A */
		0x800, /* maxAimPitch */
		0x10, /* acceleration */
		0x1C0, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003A340_3AF40, /* skeletonTemplate */
		func_802DF4C8_2C18F8, /* unk48 */
		(void *)func_802DF4C8_2C18F8, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0x64, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x1A0440, /* unk54 */
		0x1F4, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802E088C_2C2CBC, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x1C] */
	{
		0xE01DF68, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0xBD10, /* collisionRadiusSquared */
		0xDC, /* collisionRadius */
		{ 0x00, 0x1E }, /* frontalArmour */
		0x1E, /* sideArmour */
		0xA, /* rearArmour */
		0x7D0, /* unk14 */
		0x10, /* collisionFlags */
		0x00, /* pad17 */
		D_801482FC_1572AC, /* unk18 */
		0x0, /* weapon1 */
		0x0, /* gun1X */
		0x0, /* gun1Y */
		0x0, /* gun1Z */
		0x0, /* unk26 */
		0x40, /* weapon2 */
		0x0, /* gun2X */
		0xFE52, /* gun2Y */
		0x21C, /* gun2Z */
		0x4E20, /* mass */
		0xDC, /* unk34 */
		0x133, /* unk36 */
		0x136, /* collisionHeight */
		0x1388, /* unk3A */
		0x800, /* maxAimPitch */
		0x20, /* acceleration */
		0x400, /* unk40 */
		0x80, /* unk42 */
		(void *)D_8003A3F0_3AFF0, /* skeletonTemplate */
		func_802DF98C_2C1DBC, /* unk48 */
		(void *)func_802DF98C_2C1DBC, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0x64, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x9A6001, /* unk54 */
		0xFA, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802E0958_2C2D88, /* onDeath */
		{ 0x14, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x1D] */
	{
		0xE01DF90, /* modelDL */
		{ 0x0E, 0x02, 0x07, 0xB0 }, /* pad4 */
		0x57E4, /* collisionRadiusSquared */
		0x96, /* collisionRadius */
		{ 0x00, 0x0A }, /* frontalArmour */
		0x32, /* sideArmour */
		0x64, /* rearArmour */
		0x3E8, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		D_8014830C_1572BC, /* unk18 */
		0x68, /* weapon1 */
		0x2D, /* gun1X */
		0xFFBA, /* gun1Y */
		0xDC, /* gun1Z */
		0x0, /* unk26 */
		0x0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0x4E20, /* mass */
		0x180, /* unk34 */
		0x190, /* unk36 */
		0x64, /* collisionHeight */
		0x4E20, /* unk3A */
		0x800, /* maxAimPitch */
		0x20, /* acceleration */
		0x400, /* unk40 */
		0x80, /* unk42 */
		NULL, /* skeletonTemplate */
		func_802E07B4_2C2BE4, /* unk48 */
		(void *)func_802E07B4_2C2BE4, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0x64, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x401A2001, /* unk54 */
		0xFA, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802E0CF8_2C3128, /* onDeath */
		{ 0x14, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x1E] */
	{
		0xE01DFA0, /* modelDL */
		{ 0x0E, 0x02, 0x07, 0xB0 }, /* pad4 */
		0x57E4, /* collisionRadiusSquared */
		0x96, /* collisionRadius */
		{ 0x00, 0x0A }, /* frontalArmour */
		0x32, /* sideArmour */
		0x64, /* rearArmour */
		0x3E8, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		D_80148320_1572D0, /* unk18 */
		0x68, /* weapon1 */
		0xFFDD, /* gun1X */
		0xFFBA, /* gun1Y */
		0xDC, /* gun1Z */
		0x0, /* unk26 */
		0x0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0x4E20, /* mass */
		0x180, /* unk34 */
		0x190, /* unk36 */
		0x64, /* collisionHeight */
		0x4E20, /* unk3A */
		0x800, /* maxAimPitch */
		0x20, /* acceleration */
		0x400, /* unk40 */
		0x80, /* unk42 */
		NULL, /* skeletonTemplate */
		func_802E0820_2C2C50, /* unk48 */
		(void *)func_802E0820_2C2C50, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0x64, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x401A2001, /* unk54 */
		0xFA, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802E0D20_2C3150, /* onDeath */
		{ 0x14, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x1F] */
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
	/* [0x20] */
	/* Mod: Mental HCU, copied from America so Superhero Drone Kings can launch them here */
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
	/* Mod: "Frost Warrior", built from type 0x09. No armour. Fires ice comets from far away and frost
	 * spinners up close */
	{
		0xC043998, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x70E4, /* collisionRadiusSquared */
		0xAA, /* collisionRadius */
		{ 0x00, 0x00 }, /* frontalArmour */
		0x0, /* sideArmour */
		0x0, /* rearArmour */
		0x3E8, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		NULL, /* unk18 */
		MOD_FROST_SPINNER_WEAPON, /* weapon1 */
		0xFFD5, /* gun1X */
		0x37, /* gun1Y */
		0x69, /* gun1Z */
		0x0, /* unk26 */
		MOD_ICE_COMET_WEAPON, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x64, /* gun2Z */
		0x9C4, /* mass */
		0x101, /* unk34 */
		0x153, /* unk36 */
		0x8A, /* collisionHeight */
		0xFA, /* unk3A */
		0x800, /* maxAimPitch */
		0x18, /* acceleration */
		0x200, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003ABA0_3B7A0, /* skeletonTemplate */
		func_802D9BFC_2BC02C, /* unk48 */
		(void *)func_802D9FB4_2BC3E4, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0xC8, /* unk51 */
		0x14, /* unk52 */
		0x00, /* unk53 */
		0x603A243F, /* unk54 */
		0x83, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802D9FE4_2BC414, /* onDeath */
		{ 0x0E, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x22] */
	{
		0xC0438E0, /* modelDL */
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
		0x8F, /* unk34 */
		0x13F, /* unk36 */
		0x64, /* collisionHeight */
		0x3C, /* unk3A */
		0x2000, /* maxAimPitch */
		0x8, /* acceleration */
		0x400, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003A850_3B450, /* skeletonTemplate */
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
	/* [0x23] */
	/* Mod: "Swift Warrior", built from type 0x09. Fires a light laser repeater, a shot every 4 frames */
	{
		0xC043998, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x24C1, /* collisionRadiusSquared */
		0x61, /* collisionRadius */
		{ 0x00, 0x32 }, /* frontalArmour */
		0x1E, /* sideArmour */
		0x0, /* rearArmour */
		0x190, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		NULL, /* unk18 */
		0x58, /* weapon1 */
		0xFFD5, /* gun1X */
		0x37, /* gun1Y */
		0x69, /* gun1Z */
		0x0, /* unk26 */
		0x58, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x64, /* gun2Z */
		0x9C4, /* mass */
		0x93, /* unk34 */
		0xC2, /* unk36 */
		0x8A, /* collisionHeight */
		0x80, /* unk3A */
		0x800, /* maxAimPitch */
		0x18, /* acceleration */
		0x300, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003ABA0_3B7A0, /* skeletonTemplate */
		func_802D9BFC_2BC02C, /* unk48 */
		(void *)func_802D9FB4_2BC3E4, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0xC8, /* unk51 */
		0x14, /* unk52 */
		0x00, /* unk53 */
		0x603A243F, /* unk54 */
		0x4B, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802D9FE4_2BC414, /* onDeath */
		{ 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x24] */
	{
		0xC043EC8, /* modelDL */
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
		0x0, /* weapon2 */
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
		func_802DB3F0_2BD820, /* unk48 */
		(void *)func_800800DC_8F08C, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0x50, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x184408, /* unk54 */
		0x28, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802DB620_2BDA50, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x25] */
	/* Mod: "Gun Doodle", built from type 0x0A. Fires light laser bolts */
	{
		0x5038538, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x2710, /* collisionRadiusSquared */
		0x64, /* collisionRadius */
		{ 0x00, 0x00 }, /* frontalArmour */
		0x0, /* sideArmour */
		0x0, /* rearArmour */
		0x15E, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		NULL, /* unk18 */
		0x58, /* weapon1 */
		0x0, /* gun1X */
		0x0, /* gun1Y */
		0x0, /* gun1Z */
		0x0, /* unk26 */
		0x0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0x1F4, /* mass */
		0x2A, /* unk34 */
		0x65, /* unk36 */
		0x39, /* collisionHeight */
		0x14, /* unk3A */
		0x800, /* maxAimPitch */
		0x20, /* acceleration */
		0x460, /* unk40 */
		0x800, /* unk42 */
		(void *)D_8003AEF0_3BAF0, /* skeletonTemplate */
		func_802DEB5C_2C0F8C, /* unk48 */
		(void *)func_80092DFC_A1DAC, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0xC8, /* unk51 */
		0x50, /* unk52 */
		0x00, /* unk53 */
		0x18843D, /* unk54 */
		0x258, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802E0D48_2C3178, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x26] */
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
		0x0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0x1F4, /* mass */
		0x22, /* unk34 */
		0x51, /* unk36 */
		0x39, /* collisionHeight */
		0x1E, /* unk3A */
		0x800, /* maxAimPitch */
		0x20, /* acceleration */
		0x460, /* unk40 */
		0x800, /* unk42 */
		(void *)D_8003AEF0_3BAF0, /* skeletonTemplate */
		func_802DEB5C_2C0F8C, /* unk48 */
		(void *)func_80092DFC_A1DAC, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0xC8, /* unk51 */
		0x50, /* unk52 */
		0x00, /* unk53 */
		0x18843D, /* unk54 */
		0x258, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802E0D48_2C3178, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x27] */
	/* Mod: "Fire Wasp" (it was the Fire Scorpion), the unused flier model 0x0C043BE8 at 0.6x the Wasp's size */
	{
		0xC043BE8, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0xC40, /* collisionRadiusSquared */
		0x38, /* collisionRadius */
		{ 0x00, 0x14 }, /* frontalArmour */
		0xA, /* sideArmour */
		0x0, /* rearArmour */
		0x2BC, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		NULL, /* unk18 */
		0x56, /* weapon1 */
		0x0, /* gun1X */
		0xFFE7, /* gun1Y */
		0x1E, /* gun1Z */
		0x0, /* unk26 */
		0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0xFA0, /* mass */
		0x38, /* unk34 */
		0x35, /* unk36 */
		0x29, /* collisionHeight */
		0x50, /* unk3A */
		0x2000, /* maxAimPitch */
		0x10, /* acceleration */
		0x300, /* unk40 */
		0x2BC, /* unk42 */
		(void *)modFlierParts, /* skeletonTemplate */
		ModFlyingGunnerUpdate, /* unk48 */
		(void *)func_802DB390_2BD7C0, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0x64, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x401A843D, /* unk54 */
		0x190, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		ModFlierDeath, /* onDeath */
		{ 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x28] */
	/* Mod: "Rocket Scorpion", built from type 0x0C. A tiny one, 5/16 of its size, on legs of its own. Fires
	 * fireworks close up and plasma rockets from further away */
	{
		0xC0437F8, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x9C4, /* collisionRadiusSquared */
		0x32, /* collisionRadius */
		{ 0x00, 0x28 }, /* frontalArmour */
		0x32, /* sideArmour */
		0x32, /* rearArmour */
		0xAF, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		NULL, /* unk18 */
		MOD_PLASMA_ROCKET_WEAPON, /* weapon1 */
		0x0, /* gun1X */
		0x38, /* gun1Y */
		0x32, /* gun1Z */
		0x0, /* unk26 */
		MOD_FIREWORK_WEAPON, /* weapon2 */
		0x2B, /* gun2X */
		0x1, /* gun2Y */
		0x6B, /* gun2Z */
		0x7D00, /* mass */
		0x26, /* unk34 */
		0x26, /* unk36 */
		0x146, /* collisionHeight */
		0x4B, /* unk3A */
		0x800, /* maxAimPitch */
		0xA, /* acceleration */
		0x80, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003ACF0_3B8F0, /* skeletonTemplate */
		func_802D84B0_2BA8E0, /* unk48 */
		(void *)func_800873A8_96358, /* unk4C */
		0x0B, /* walkerTypeIndex */
		0x64, /* unk51 */
		0xFF, /* unk52 */
		0x00, /* unk53 */
		0x3A043E, /* unk54 */
		0x1F, /* unk58 */
		0x01, /* armourIndex */
		0x00, /* pad5B */
		func_802D923C_2BB66C, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x29] */
	/* Mod: "Baby Scorpion", built from type 0x0C. A laser bolt replaces the big projectile, and it thumps up close */
	{
		0xC0437F8, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x1FA4, /* collisionRadiusSquared */
		0x5A, /* collisionRadius */
		{ 0x00, 0x00 }, /* frontalArmour */
		0x0, /* sideArmour */
		0x0, /* rearArmour */
		0x96, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		NULL, /* unk18 */
		0x55, /* weapon1 */
		0x0, /* gun1X */
		0xB4, /* gun1Y */
		0xA0, /* gun1Z */
		0x0, /* unk26 */
		0x38, /* weapon2 */
		0x8B, /* gun2X */
		0x2, /* gun2Y */
		0x158, /* gun2Z */
		0x7D00, /* mass */
		0x44, /* unk34 */
		0x44, /* unk36 */
		0x146, /* collisionHeight */
		0x60, /* unk3A */
		0x800, /* maxAimPitch */
		0xA, /* acceleration */
		0x200, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003ACF0_3B8F0, /* skeletonTemplate */
		func_802D84B0_2BA8E0, /* unk48 */
		(void *)func_800873A8_96358, /* unk4C */
		0x07, /* walkerTypeIndex */
		0x64, /* unk51 */
		0xFF, /* unk52 */
		0x00, /* unk53 */
		0x3A043E, /* unk54 */
		0x38, /* unk58 */
		0x01, /* armourIndex */
		0x00, /* pad5B */
		func_802D923C_2BB66C, /* onDeath */
		{ 0x0D, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x2A] */
	/* Mod: "Crab Brute", built from type 0x14. Fires magma balls */
	{
		0xC043AA8, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x6684, /* collisionRadiusSquared */
		0xA2, /* collisionRadius */
		{ 0x00, 0x14 }, /* frontalArmour */
		0x14, /* sideArmour */
		0x14, /* rearArmour */
		0x258, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		NULL, /* unk18 */
		MOD_MAGMA_BALL_WEAPON, /* weapon1 */
		0x37, /* gun1X */
		0x0, /* gun1Y */
		0x5A, /* gun1Z */
		0x0, /* unk26 */
		0x0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0xBB8, /* mass */
		0x81, /* unk34 */
		0x120, /* unk36 */
		0x35, /* collisionHeight */
		0xC8, /* unk3A */
		0x800, /* maxAimPitch */
		0x10, /* acceleration */
		0x90, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003B6B0_3C2B0, /* skeletonTemplate */
		func_802DA4CC_2BC8FC, /* unk48 */
		(void *)func_800873A8_96358, /* unk4C */
		0x09, /* walkerTypeIndex */
		0xC8, /* unk51 */
		0x14, /* unk52 */
		0x00, /* unk53 */
		0x18063C, /* unk54 */
		0x5A, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802DA7CC_2BCBFC, /* onDeath */
		{ 0x09, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x2B] */
	/* Mod: "Crab Gunner", built from type 0x14 */
	{
		0xC043AA8, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x19A1, /* collisionRadiusSquared */
		0x51, /* collisionRadius */
		{ 0x00, 0x14 }, /* frontalArmour */
		0x14, /* sideArmour */
		0x14, /* rearArmour */
		0x96, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		NULL, /* unk18 */
		0x54, /* weapon1 */
		0x37, /* gun1X */
		0x0, /* gun1Y */
		0x5A, /* gun1Z */
		0x0, /* unk26 */
		0x0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0xBB8, /* mass */
		0x40, /* unk34 */
		0x90, /* unk36 */
		0x35, /* collisionHeight */
		0x4B, /* unk3A */
		0x800, /* maxAimPitch */
		0x10, /* acceleration */
		0x140, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003B6B0_3C2B0, /* skeletonTemplate */
		func_802DA4CC_2BC8FC, /* unk48 */
		(void *)func_800873A8_96358, /* unk4C */
		0x09, /* walkerTypeIndex */
		0xC8, /* unk51 */
		0x14, /* unk52 */
		0x00, /* unk53 */
		0x18063C, /* unk54 */
		0x2D, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802DA7CC_2BCBFC, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x2C] */
	/* Mod: "Vampire", the right arm of the level's boss (type 0x1D), blackened. Floats slowly at the player and drains his blood
	 * (ModVampireUpdate) */
	{
		(s32)modVampireNoModel, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x3840, /* collisionRadiusSquared */
		0x78, /* collisionRadius */
		{ 0x00, 0x14 }, /* frontalArmour */
		0xA, /* sideArmour */
		0x0, /* rearArmour */
		0x1F4, /* unk14 */
		0x10, /* collisionFlags */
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
		0x7D0, /* mass */
		0x46, /* unk34 */
		0x78, /* unk36 */
		0x64, /* collisionHeight */
		0xFA, /* unk3A */
		0x800, /* maxAimPitch */
		0x6, /* acceleration */
		0x90, /* unk40 */
		0x200, /* unk42 */
		NULL, /* skeletonTemplate */
		ModVampireUpdate, /* unk48 */
		(void *)func_802DB390_2BD7C0, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0x64, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x1A043D, /* unk54 */
		0x78, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		ModVampireDeath, /* onDeath */
		{ 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x2D] */
	/* Mod: "Wasp", the unused flier model 0x0C043BE8 with a behaviour of its own (ModFlyingGunnerUpdate) */
	{
		0xC043BE8, /* modelDL */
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
		0xD, /* weapon1 */
		0x0, /* gun1X */
		0xFFD7, /* gun1Y */
		0x32, /* gun1Z */
		0x0, /* unk26 */
		0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0xFA0, /* mass */
		0x3E, /* unk34 */
		0x57, /* unk36 */
		0x15E, /* collisionHeight */
		0xC8, /* unk3A */
		0x2000, /* maxAimPitch */
		0x10, /* acceleration */
		0x500, /* unk40 */
		0x2BC, /* unk42 */
		(void *)modFlierParts, /* skeletonTemplate */
		ModFlyingGunnerUpdate, /* unk48 */
		(void *)func_802DB390_2BD7C0, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0x64, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x401A843D, /* unk54 */
		0x190, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		ModFlierDeath, /* onDeath */
		{ 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x2E] */
	/* Mod: "Spyder Queen", built from type 0x04. Swells up and bursts into Mental HCUs when killed
	 * (ModSiberiaQueenDeath) */
	{
		0xC043688, /* modelDL */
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
		0xB4, /* unk3A */
		0x800, /* maxAimPitch */
		0xC, /* acceleration */
		0x90, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003A590_3B190, /* skeletonTemplate */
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
		ModSiberiaQueenDeath, /* onDeath */
		{ 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x2F] */
	/* Mod: "Steel Drone", built from type 0x0E with the DoodleBug's body */
	{
		0x5038538, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x1900, /* collisionRadiusSquared */
		0x50, /* collisionRadius */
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
		0x78, /* gun2Z */
		0x1C2, /* mass */
		0x22, /* unk34 */
		0x51, /* unk36 */
		0x39, /* collisionHeight */
		0x30, /* unk3A */
		0x800, /* maxAimPitch */
		0x10, /* acceleration */
		0x80, /* unk40 */
		0x200, /* unk42 */
		(void *)modDroneDoodleBugParts, /* skeletonTemplate */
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
		{ 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
};
