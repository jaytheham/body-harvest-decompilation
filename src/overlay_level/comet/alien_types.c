#include <ultra64.h>
#include "common.h"
#include "core/alien_parts.h"
#include "overlay_gameplay/outside/constData2.h"
#include "overlay_gameplay/outside/884C0.h"
#include "overlay_level/comet/318E20.h"
#include "overlay_gameplay/outside/B8290_tail.h"
#include "overlay_gameplay/outside/9BFF0.h"

AlienType D_80328F70_36D0C0[0x30] = {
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
		0x00000000, /* unk54 */
		0xFFFF, /* unk58 */
		0x00, /* armourIndex */
		0x00, /* pad5B */
		NULL, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x01] */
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
		0x00000000, /* unk54 */
		0x0, /* unk58 */
		0x00, /* armourIndex */
		0x00, /* pad5B */
		NULL, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x02] */
	{
		0x503CE20, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x9C4, /* collisionRadiusSquared */
		0x32, /* collisionRadius */
		{ 0x00, 0x50 }, /* frontalArmour */
		0x50, /* sideArmour */
		0x50, /* rearArmour */
		0xA, /* unk14 */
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
		0x64, /* mass */
		0x32, /* unk34 */
		0x32, /* unk36 */
		0xFFF6, /* collisionHeight */
		0xC8, /* unk3A */
		0x800, /* maxAimPitch */
		0x8, /* acceleration */
		0x0, /* unk40 */
		0x800, /* unk42 */
		NULL, /* skeletonTemplate */
		func_8008E16C_9D11C, /* unk48 */
		(void *)func_8008E0D8_9D088, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0x50, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x00000008, /* unk54 */
		0xFFFF, /* unk58 */
		0x00, /* armourIndex */
		0x00, /* pad5B */
		NULL, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x03] */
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
		0x00000000, /* unk54 */
		0x0, /* unk58 */
		0x00, /* armourIndex */
		0x00, /* pad5B */
		NULL, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x04] */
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
		0x00000000, /* unk54 */
		0x0, /* unk58 */
		0x00, /* armourIndex */
		0x00, /* pad5B */
		NULL, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x05] */
	{
		0xD030EF8, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x3840, /* collisionRadiusSquared */
		0x78, /* collisionRadius */
		{ 0x00, 0x00 }, /* frontalArmour */
		0x0, /* sideArmour */
		0x64, /* rearArmour */
		0xFA, /* unk14 */
		0x10, /* collisionFlags */
		0x00, /* pad17 */
		D_80148150_157100, /* unk18 */
		0x48, /* weapon1 */
		0x0, /* gun1X */
		0x78, /* gun1Y */
		0x0, /* gun1Z */
		0x0, /* unk26 */
		0x0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0xBB8, /* mass */
		0x78, /* unk34 */
		0xCF, /* unk36 */
		0xA5, /* collisionHeight */
		0x4B0, /* unk3A */
		0xC00, /* maxAimPitch */
		0x0, /* acceleration */
		0x0, /* unk40 */
		0x320, /* unk42 */
		(void *)D_8003AFF0_3BBF0, /* skeletonTemplate */
		func_802D76B0_31B800, /* unk48 */
		(void *)func_802D7B4C_31BC9C, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0x02, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x001A400C, /* unk54 */
		0x69, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802D7C1C_31BD6C, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x06] */
	{
		0xD030EB8, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x6400, /* collisionRadiusSquared */
		0xA0, /* collisionRadius */
		{ 0x00, 0x00 }, /* frontalArmour */
		0x0, /* sideArmour */
		0x0, /* rearArmour */
		0x12C, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		D_80148128_1570D8, /* unk18 */
		0xE, /* weapon1 */
		0x64, /* gun1X */
		0xFFF4, /* gun1Y */
		0xB4, /* gun1Z */
		0x0, /* unk26 */
		0x20, /* weapon2 */
		0x0, /* gun2X */
		0xFFE7, /* gun2Y */
		0x6E, /* gun2Z */
		0x3E8, /* mass */
		0x5F, /* unk34 */
		0x5F, /* unk36 */
		0x13C, /* collisionHeight */
		0x2EE, /* unk3A */
		0x800, /* maxAimPitch */
		0x3E8, /* acceleration */
		0x600, /* unk40 */
		0x1F4, /* unk42 */
		(void *)D_8003AFD0_3BBD0, /* skeletonTemplate */
		func_802D93D8_31D528, /* unk48 */
		(void *)func_802D95F8_31D748, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0x03, /* unk51 */
		0x14, /* unk52 */
		0x00, /* unk53 */
		0x401AC53D, /* unk54 */
		0x190, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802D9658_31D7A8, /* onDeath */
		{ 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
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
		0x00000000, /* unk54 */
		0x0, /* unk58 */
		0x00, /* armourIndex */
		0x00, /* pad5B */
		NULL, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x08] */
	{
		0xD031378, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x4C90, /* collisionRadiusSquared */
		0x8C, /* collisionRadius */
		{ 0x00, 0x32 }, /* frontalArmour */
		0x0, /* sideArmour */
		0x0, /* rearArmour */
		0xFA, /* unk14 */
		0x10, /* collisionFlags */
		0x00, /* pad17 */
		D_801481D0_157180, /* unk18 */
		0x20, /* weapon1 */
		0x0, /* gun1X */
		0x0, /* gun1Y */
		0x0, /* gun1Z */
		0x0, /* unk26 */
		0x0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0xBB8, /* mass */
		0x10D, /* unk34 */
		0xD7, /* unk36 */
		0x12C, /* collisionHeight */
		0x4B0, /* unk3A */
		0xC00, /* maxAimPitch */
		0x0, /* acceleration */
		0x0, /* unk40 */
		0x320, /* unk42 */
		(void *)D_8003B070_3BC70, /* skeletonTemplate */
		func_802DB9FC_31FB4C, /* unk48 */
		(void *)func_802DBD18_31FE68, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0x02, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x401A400C, /* unk54 */
		0x55, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802DBDD0_31FF20, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x09] */
	{
		0xD0313A0, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x4204, /* collisionRadiusSquared */
		0x82, /* collisionRadius */
		{ 0x00, 0x50 }, /* frontalArmour */
		0x50, /* sideArmour */
		0x50, /* rearArmour */
		0x320, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		D_80148004_156FB4, /* unk18 */
		0x22, /* weapon1 */
		0xFFD5, /* gun1X */
		0x37, /* gun1Y */
		0x69, /* gun1Z */
		0x0, /* unk26 */
		0xD, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x64, /* gun2Z */
		0x9C4, /* mass */
		0xC4, /* unk34 */
		0x103, /* unk36 */
		0x8A, /* collisionHeight */
		0x3E8, /* unk3A */
		0x800, /* maxAimPitch */
		0x20, /* acceleration */
		0x300, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003ABA0_3B7A0, /* skeletonTemplate */
		func_802DBF88_3200D8, /* unk48 */
		(void *)func_802DC2A4_3203F4, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0x04, /* unk51 */
		0x14, /* unk52 */
		0x00, /* unk53 */
		0x603A243F, /* unk54 */
		0x64, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802DC2D4_320424, /* onDeath */
		{ 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x0A] */
	{
		0xD030F60, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x2710, /* collisionRadiusSquared */
		0x64, /* collisionRadius */
		{ 0x00, 0x00 }, /* frontalArmour */
		0x0, /* sideArmour */
		0x0, /* rearArmour */
		0x190, /* unk14 */
		0x10, /* collisionFlags */
		0x00, /* pad17 */
		D_80148130_1570E0, /* unk18 */
		0x5F, /* weapon1 */
		0x0, /* gun1X */
		0xFFD8, /* gun1Y */
		0x50, /* gun1Z */
		0x0, /* unk26 */
		0x0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0x12C, /* mass */
		0xC8, /* unk34 */
		0x64, /* unk36 */
		0x96, /* collisionHeight */
		0x384, /* unk3A */
		0xC00, /* maxAimPitch */
		0x50, /* acceleration */
		0x500, /* unk40 */
		0x3E8, /* unk42 */
		(void *)D_8003B000_3BC00, /* skeletonTemplate */
		func_802D8B18_31CC68, /* unk48 */
		(void *)func_802D9100_31D250, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0xC8, /* unk51 */
		0x02, /* unk52 */
		0x00, /* unk53 */
		0x001A147C, /* unk54 */
		0x12C, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802D9128_31D278, /* onDeath */
		{ 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x0B] */
	{
		0xD031018, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x4C90, /* collisionRadiusSquared */
		0x8C, /* collisionRadius */
		{ 0x00, 0x32 }, /* frontalArmour */
		0x0, /* sideArmour */
		0x0, /* rearArmour */
		0x3E8, /* unk14 */
		0x10, /* collisionFlags */
		0x00, /* pad17 */
		D_801481A0_157150, /* unk18 */
		0x35, /* weapon1 */
		0x98, /* gun1X */
		0x55, /* gun1Y */
		0xBE, /* gun1Z */
		0x0, /* unk26 */
		0x0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0x7D00, /* mass */
		0x118, /* unk34 */
		0x16C, /* unk36 */
		0xDA, /* collisionHeight */
		0x1F40, /* unk3A */
		0xC00, /* maxAimPitch */
		0x30, /* acceleration */
		0x480, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003B850_3C450, /* skeletonTemplate */
		func_802D9F60_31E0B0, /* unk48 */
		(void *)func_802DA6A4_31E7F4, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0x05, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x461A6D3C, /* unk54 */
		0x190, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802DA6D4_31E824, /* onDeath */
		{ 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x0C] */
	{
		0xD0310D0, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x3D09, /* collisionRadiusSquared */
		0x7D, /* collisionRadius */
		{ 0x00, 0x00 }, /* frontalArmour */
		0x0, /* sideArmour */
		0x0, /* rearArmour */
		0x3E8, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		D_801481B4_157164, /* unk18 */
		0xF, /* weapon1 */
		0xAC, /* gun1X */
		0x3C, /* gun1Y */
		0x186, /* gun1Z */
		0x0, /* unk26 */
		0x64, /* weapon2 */
		0x0, /* gun2X */
		0x140, /* gun2Y */
		0x8C, /* gun2Z */
		0x7D00, /* mass */
		0x79, /* unk34 */
		0x79, /* unk36 */
		0x102, /* collisionHeight */
		0x1388, /* unk3A */
		0xC00, /* maxAimPitch */
		0x12, /* acceleration */
		0x100, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003B930_3C530, /* skeletonTemplate */
		func_802DAD78_31EEC8, /* unk48 */
		(void *)func_800873A8_96358, /* unk4C */
		0x06, /* walkerTypeIndex */
		0xC8, /* unk51 */
		0x04, /* unk52 */
		0x00, /* unk53 */
		0x003A063E, /* unk54 */
		0x78, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802DB1D4_31F324, /* onDeath */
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
		0x00000000, /* unk54 */
		0x0, /* unk58 */
		0x00, /* armourIndex */
		0x00, /* pad5B */
		NULL, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x0E] */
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
		0x00000000, /* unk54 */
		0x0, /* unk58 */
		0x00, /* armourIndex */
		0x00, /* pad5B */
		NULL, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x0F] */
	{
		0xD030F20, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x2710, /* collisionRadiusSquared */
		0x64, /* collisionRadius */
		{ 0x00, 0x00 }, /* frontalArmour */
		0x32, /* sideArmour */
		0x32, /* rearArmour */
		0x12C, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		D_8014815C_15710C, /* unk18 */
		0x70, /* weapon1 */
		0x46, /* gun1X */
		0x5A, /* gun1Y */
		0x9B, /* gun1Z */
		0x0, /* unk26 */
		0x0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0x7D0, /* mass */
		0x8C, /* unk34 */
		0xA7, /* unk36 */
		0xD4, /* collisionHeight */
		0x4B0, /* unk3A */
		0xC00, /* maxAimPitch */
		0x80, /* acceleration */
		0x500, /* unk40 */
		0x1F4, /* unk42 */
		(void *)D_8003B080_3BC80, /* skeletonTemplate */
		func_802D7F10_31C060, /* unk48 */
		(void *)func_802D897C_31CACC, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0x03, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x443A053C, /* unk54 */
		0x0, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802D89F0_31CB40, /* onDeath */
		{ 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x10] */
	/* Mod: "Raptor Ace", built from type 0x06 */
	{
		0xD030EB8, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x3840, /* collisionRadiusSquared */
		0x78, /* collisionRadius */
		{ 0x00, 0x00 }, /* frontalArmour */
		0x0, /* sideArmour */
		0x0, /* rearArmour */
		0x12C, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		NULL, /* unk18 */
		0xD, /* weapon1 */
		0x64, /* gun1X */
		0xFFF4, /* gun1Y */
		0xB4, /* gun1Z */
		0x0, /* unk26 */
		0, /* weapon2 */
		0x0, /* gun2X */
		0xFFE7, /* gun2Y */
		0x6E, /* gun2Z */
		0x3E8, /* mass */
		0x47, /* unk34 */
		0x47, /* unk36 */
		0x13C, /* collisionHeight */
		0x1F4, /* unk3A */
		0x800, /* maxAimPitch */
		0x3E8, /* acceleration */
		0x800, /* unk40 */
		0x1F4, /* unk42 */
		(void *)D_8003AFD0_3BBD0, /* skeletonTemplate */
		func_802D93D8_31D528, /* unk48 */
		(void *)func_802D95F8_31D748, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0x03, /* unk51 */
		0x14, /* unk52 */
		0x00, /* unk53 */
		0x401AC53D, /* unk54 */
		0x190, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802D9658_31D7A8, /* onDeath */
		{ 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x11] */
	/* Mod: "Raptor King", built from type 0x06 */
	{
		0xD030EB8, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0xBD10, /* collisionRadiusSquared */
		0xDC, /* collisionRadius */
		{ 0x00, 0x00 }, /* frontalArmour */
		0x0, /* sideArmour */
		0x0, /* rearArmour */
		0x12C, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		NULL, /* unk18 */
		0xF, /* weapon1 */
		0x64, /* gun1X */
		0xFFF4, /* gun1Y */
		0xB4, /* gun1Z */
		0x0, /* unk26 */
		0, /* weapon2 */
		0x0, /* gun2X */
		0xFFE7, /* gun2Y */
		0x6E, /* gun2Z */
		0x3E8, /* mass */
		0x82, /* unk34 */
		0x82, /* unk36 */
		0x13C, /* collisionHeight */
		0x5DC, /* unk3A */
		0x800, /* maxAimPitch */
		0x3E8, /* acceleration */
		0x400, /* unk40 */
		0x1F4, /* unk42 */
		(void *)D_8003AFD0_3BBD0, /* skeletonTemplate */
		func_802D93D8_31D528, /* unk48 */
		(void *)func_802D95F8_31D748, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0x03, /* unk51 */
		0x14, /* unk52 */
		0x00, /* unk53 */
		0x401AC53D, /* unk54 */
		0x190, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802D9658_31D7A8, /* onDeath */
		{ 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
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
		0x0, /* unk14 */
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
		0x1, /* unk3A */
		0x800, /* maxAimPitch */
		0x10, /* acceleration */
		0x180, /* unk40 */
		0x200, /* unk42 */
		NULL, /* skeletonTemplate */
		func_800ADB4C_BCAFC, /* unk48 */
		(void *)func_800ADAF8_BCAA8, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0x64, /* unk51 */
		0x06, /* unk52 */
		0x00, /* unk53 */
		0x8019003C, /* unk54 */
		0x0, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_80089D04_98CB4, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x13] */
	/* Mod: "Sentinel Prime", built from type 0x08 */
	{
		0xD031378, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x9000, /* collisionRadiusSquared */
		0xC0, /* collisionRadius */
		{ 0x00, 0x32 }, /* frontalArmour */
		0x0, /* sideArmour */
		0x0, /* rearArmour */
		0xFA, /* unk14 */
		0x10, /* collisionFlags */
		0x00, /* pad17 */
		NULL, /* unk18 */
		0x22, /* weapon1 */
		0x0, /* gun1X */
		0x0, /* gun1Y */
		0x0, /* gun1Z */
		0x0, /* unk26 */
		0x0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0xBB8, /* mass */
		0x171, /* unk34 */
		0x127, /* unk36 */
		0x12C, /* collisionHeight */
		0x9C4, /* unk3A */
		0xC00, /* maxAimPitch */
		0x0, /* acceleration */
		0x0, /* unk40 */
		0x320, /* unk42 */
		(void *)D_8003B070_3BC70, /* skeletonTemplate */
		func_802DB9FC_31FB4C, /* unk48 */
		(void *)func_802DBD18_31FE68, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0x02, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x401A400C, /* unk54 */
		0x74, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802DBDD0_31FF20, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x14] */
	{
		0xD0311B8, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x24301, /* collisionRadiusSquared */
		0x181, /* collisionRadius */
		{ 0x00, 0x50 }, /* frontalArmour */
		0x32, /* sideArmour */
		0x32, /* rearArmour */
		0x1388, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		D_801481C0_157170, /* unk18 */
		0x48, /* weapon1 */
		0x19, /* gun1X */
		0xFF6A, /* gun1Y */
		0x226, /* gun1Z */
		0x0, /* unk26 */
		0x34, /* weapon2 */
		0x0, /* gun2X */
		0x147, /* gun2Y */
		0xFF88, /* gun2Z */
		0x7D00, /* mass */
		0x226, /* unk34 */
		0xFA, /* unk36 */
		0x302, /* collisionHeight */
		0x61A8, /* unk3A */
		0xC00, /* maxAimPitch */
		0x30, /* acceleration */
		0x480, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003B9C0_3C5C0, /* skeletonTemplate */
		func_802DE0F4_322244, /* unk48 */
		(void *)func_802DE0F4_322244, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0x06, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x063A6D3C, /* unk54 */
		0xC8, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802DE7C4_322914, /* onDeath */
		{ 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x15] */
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
		0x00000000, /* unk54 */
		0x0, /* unk58 */
		0x00, /* armourIndex */
		0x00, /* pad5B */
		NULL, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x16] */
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
		0x00000000, /* unk54 */
		0x0, /* unk58 */
		0x00, /* armourIndex */
		0x00, /* pad5B */
		NULL, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x17] */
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
		0x00000000, /* unk54 */
		0x0, /* unk58 */
		0x00, /* armourIndex */
		0x00, /* pad5B */
		NULL, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x18] */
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
		0x00000000, /* unk54 */
		0x0, /* unk58 */
		0x00, /* armourIndex */
		0x00, /* pad5B */
		NULL, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x19] */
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
		0x00000000, /* unk54 */
		0x0, /* unk58 */
		0x00, /* armourIndex */
		0x00, /* pad5B */
		NULL, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x1A] */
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
		0x00000000, /* unk54 */
		0x0, /* unk58 */
		0x00, /* armourIndex */
		0x00, /* pad5B */
		NULL, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x1B] */
	{
		0xD03E450, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0xF424, /* collisionRadiusSquared */
		0xFA, /* collisionRadius */
		{ 0x00, 0x50 }, /* frontalArmour */
		0x50, /* sideArmour */
		0x50, /* rearArmour */
		0x2328, /* unk14 */
		0x10, /* collisionFlags */
		0x00, /* pad17 */
		D_80148334_1572E4, /* unk18 */
		0x67, /* weapon1 */
		0x0, /* gun1X */
		0x0, /* gun1Y */
		0x0, /* gun1Z */
		0x0, /* unk26 */
		0x67, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0x4E20, /* mass */
		0x140, /* unk34 */
		0x1F4, /* unk36 */
		0x12C, /* collisionHeight */
		0xFA0, /* unk3A */
		0x1F40, /* maxAimPitch */
		0x60, /* acceleration */
		0x300, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003A400_3B000, /* skeletonTemplate */
		func_802E2B78_326CC8, /* unk48 */
		(void *)func_802E2B78_326CC8, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0xC8, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x407A541C, /* unk54 */
		0xBE, /* unk58 */
		0x02, /* armourIndex */
		0x00, /* pad5B */
		func_802E3E64_327FB4, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x1C] */
	{
		0xD03E5A8, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x2710, /* collisionRadiusSquared */
		0x64, /* collisionRadius */
		{ 0x00, 0x32 }, /* frontalArmour */
		0x32, /* sideArmour */
		0x32, /* rearArmour */
		0x1388, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		D_80148344_1572F4, /* unk18 */
		0x10, /* weapon1 */
		0x0, /* gun1X */
		0x64, /* gun1Y */
		0x78, /* gun1Z */
		0x0, /* unk26 */
		0x35, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0x4E20, /* mass */
		0xA0, /* unk34 */
		0x1F4, /* unk36 */
		0x78, /* collisionHeight */
		0x1388, /* unk3A */
		0x1F40, /* maxAimPitch */
		0x20, /* acceleration */
		0x400, /* unk40 */
		0x100, /* unk42 */
		NULL, /* skeletonTemplate */
		func_802E33B0_327500, /* unk48 */
		(void *)func_802E33B0_327500, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0xC8, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x40BA4001, /* unk54 */
		0x0, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802E4214_328364, /* onDeath */
		{ 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x1D] */
	{
		0xD03E5C8, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x9C40, /* collisionRadiusSquared */
		0xC8, /* collisionRadius */
		{ 0x00, 0x32 }, /* frontalArmour */
		0x32, /* sideArmour */
		0x32, /* rearArmour */
		0x1388, /* unk14 */
		0x10, /* collisionFlags */
		0x00, /* pad17 */
		D_80148370_157320, /* unk18 */
		0x4A, /* weapon1 */
		0x0, /* gun1X */
		0xFFB0, /* gun1Y */
		0x6E, /* gun1Z */
		0x0, /* unk26 */
		0x0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0x4E20, /* mass */
		0xC8, /* unk34 */
		0xC8, /* unk36 */
		0xC8, /* collisionHeight */
		0x61A8, /* unk3A */
		0x1F40, /* maxAimPitch */
		0x20, /* acceleration */
		0x400, /* unk40 */
		0x100, /* unk42 */
		NULL, /* skeletonTemplate */
		func_802E3808_327958, /* unk48 */
		(void *)func_802E3808_327958, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0xC8, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x403A0001, /* unk54 */
		0x0, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802E4918_328A68, /* onDeath */
		{ 0x11, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x1E] */
	{
		0xD03E5E8, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x9C40, /* collisionRadiusSquared */
		0xC8, /* collisionRadius */
		{ 0x00, 0x32 }, /* frontalArmour */
		0x32, /* sideArmour */
		0x32, /* rearArmour */
		0x1388, /* unk14 */
		0x10, /* collisionFlags */
		0x00, /* pad17 */
		D_80148358_157308, /* unk18 */
		0xE, /* weapon1 */
		0x9, /* gun1X */
		0xFF91, /* gun1Y */
		0x7F, /* gun1Z */
		0x0, /* unk26 */
		0xE, /* weapon2 */
		0x9, /* gun2X */
		0xFFAA, /* gun2Y */
		0x90, /* gun2Z */
		0x64, /* mass */
		0xC8, /* unk34 */
		0xC8, /* unk36 */
		0xC8, /* collisionHeight */
		0x61A8, /* unk3A */
		0x1F40, /* maxAimPitch */
		0x20, /* acceleration */
		0xC0, /* unk40 */
		0x40, /* unk42 */
		(void *)D_8003A4D0_3B0D0, /* skeletonTemplate */
		func_802E3744_327894, /* unk48 */
		(void *)func_802E3744_327894, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0xC8, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x403A0001, /* unk54 */
		0x0, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802E4774_3288C4, /* onDeath */
		{ 0x12, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x1F] */
	{
		0xD03E620, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x9C40, /* collisionRadiusSquared */
		0xC8, /* collisionRadius */
		{ 0x00, 0x32 }, /* frontalArmour */
		0x32, /* sideArmour */
		0x32, /* rearArmour */
		0x1388, /* unk14 */
		0x10, /* collisionFlags */
		0x00, /* pad17 */
		D_80148370_157320, /* unk18 */
		0x66, /* weapon1 */
		0x0, /* gun1X */
		0xFFE7, /* gun1Y */
		0x133, /* gun1Z */
		0x0, /* unk26 */
		0x0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0x4E20, /* mass */
		0xC8, /* unk34 */
		0xC8, /* unk36 */
		0xC8, /* collisionHeight */
		0x61A8, /* unk3A */
		0x1F40, /* maxAimPitch */
		0x20, /* acceleration */
		0x400, /* unk40 */
		0x100, /* unk42 */
		NULL, /* skeletonTemplate */
		func_802E3A4C_327B9C, /* unk48 */
		(void *)func_802E3A4C_327B9C, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0xC8, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x40BA0001, /* unk54 */
		0x0, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802E4CB4_328E04, /* onDeath */
		{ 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x20] */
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
		0x00000000, /* unk54 */
		0x0, /* unk58 */
		0x00, /* armourIndex */
		0x00, /* pad5B */
		NULL, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x21] */
	/* Mod: "Laser Sentinel", built from type 0x08 */
	{
		0xD031378, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x4C90, /* collisionRadiusSquared */
		0x8C, /* collisionRadius */
		{ 0x00, 0x32 }, /* frontalArmour */
		0x0, /* sideArmour */
		0x0, /* rearArmour */
		0xFA, /* unk14 */
		0x10, /* collisionFlags */
		0x00, /* pad17 */
		NULL, /* unk18 */
		0xF, /* weapon1 */
		0x0, /* gun1X */
		0x0, /* gun1Y */
		0x0, /* gun1Z */
		0x0, /* unk26 */
		0x0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0xBB8, /* mass */
		0x10D, /* unk34 */
		0xD7, /* unk36 */
		0x12C, /* collisionHeight */
		0x4B0, /* unk3A */
		0xC00, /* maxAimPitch */
		0x0, /* acceleration */
		0x0, /* unk40 */
		0x320, /* unk42 */
		(void *)D_8003B070_3BC70, /* skeletonTemplate */
		func_802DB9FC_31FB4C, /* unk48 */
		(void *)func_802DBD18_31FE68, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0x02, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x401A400C, /* unk54 */
		0x55, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802DBDD0_31FF20, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x22] */
	{
		0xD03E640, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x9C40, /* collisionRadiusSquared */
		0xC8, /* collisionRadius */
		{ 0x00, 0x32 }, /* frontalArmour */
		0x32, /* sideArmour */
		0x32, /* rearArmour */
		0x1388, /* unk14 */
		0x10, /* collisionFlags */
		0x00, /* pad17 */
		D_80148358_157308, /* unk18 */
		0x10, /* weapon1 */
		0x0, /* gun1X */
		0xFFCE, /* gun1Y */
		0x12C, /* gun1Z */
		0x0, /* unk26 */
		0x0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0x64, /* mass */
		0xC8, /* unk34 */
		0xC8, /* unk36 */
		0xC8, /* collisionHeight */
		0x61A8, /* unk3A */
		0x1F40, /* maxAimPitch */
		0x20, /* acceleration */
		0xC0, /* unk40 */
		0x40, /* unk42 */
		NULL, /* skeletonTemplate */
		func_802E38D8_327A28, /* unk48 */
		(void *)func_802E38D8_327A28, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0xC8, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x40BA0001, /* unk54 */
		0x0, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802E4ACC_328C1C, /* onDeath */
		{ 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x23] */
	/* Mod: "Hover Brute", built from type 0x09 */
	{
		0xD0313A0, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x70E4, /* collisionRadiusSquared */
		0xAA, /* collisionRadius */
		{ 0x00, 0x50 }, /* frontalArmour */
		0x50, /* sideArmour */
		0x50, /* rearArmour */
		0x320, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		NULL, /* unk18 */
		0x20, /* weapon1 */
		0xFFD5, /* gun1X */
		0x37, /* gun1Y */
		0x69, /* gun1Z */
		0x0, /* unk26 */
		0x35, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x64, /* gun2Z */
		0x9C4, /* mass */
		0x101, /* unk34 */
		0x153, /* unk36 */
		0x8A, /* collisionHeight */
		0x7D0, /* unk3A */
		0x800, /* maxAimPitch */
		0x20, /* acceleration */
		0x300, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003ABA0_3B7A0, /* skeletonTemplate */
		func_802DBF88_3200D8, /* unk48 */
		(void *)func_802DC2A4_3203F4, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0x04, /* unk51 */
		0x14, /* unk52 */
		0x00, /* unk53 */
		0x603A243F, /* unk54 */
		0x83, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802DC2D4_320424, /* onDeath */
		{ 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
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
		0x00000000, /* unk54 */
		0x0, /* unk58 */
		0x00, /* armourIndex */
		0x00, /* pad5B */
		NULL, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x25] */
	/* Mod: "Swift Warrior", built from type 0x09 */
	{
		0xD0313A0, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x2B11, /* collisionRadiusSquared */
		0x69, /* collisionRadius */
		{ 0x00, 0x50 }, /* frontalArmour */
		0x50, /* sideArmour */
		0x50, /* rearArmour */
		0x320, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		NULL, /* unk18 */
		0xE, /* weapon1 */
		0xFFD5, /* gun1X */
		0x37, /* gun1Y */
		0x69, /* gun1Z */
		0x0, /* unk26 */
		0xD, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x64, /* gun2Z */
		0x9C4, /* mass */
		0x9F, /* unk34 */
		0xD2, /* unk36 */
		0x8A, /* collisionHeight */
		0x2EE, /* unk3A */
		0x800, /* maxAimPitch */
		0x20, /* acceleration */
		0x500, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003ABA0_3B7A0, /* skeletonTemplate */
		func_802DBF88_3200D8, /* unk48 */
		(void *)func_802DC2A4_3203F4, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0x04, /* unk51 */
		0x14, /* unk52 */
		0x00, /* unk53 */
		0x603A243F, /* unk54 */
		0x51, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802DC2D4_320424, /* onDeath */
		{ 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x26] */
	{
		0xD0313F8, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x2710, /* collisionRadiusSquared */
		0x64, /* collisionRadius */
		{ 0x00, 0x32 }, /* frontalArmour */
		0x32, /* sideArmour */
		0x32, /* rearArmour */
		0x1388, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		D_801481E8_157198, /* unk18 */
		0x20, /* weapon1 */
		0x0, /* gun1X */
		0x64, /* gun1Y */
		0xFFDE, /* gun1Z */
		0x0, /* unk26 */
		0x48, /* weapon2 */
		0x0, /* gun2X */
		0x86, /* gun2Y */
		0xFFA9, /* gun2Z */
		0xFA0, /* mass */
		0xC8, /* unk34 */
		0xA5, /* unk36 */
		0xD2, /* collisionHeight */
		0x61A8, /* unk3A */
		0x800, /* maxAimPitch */
		0x40, /* acceleration */
		0x400, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003AF30_3BB30, /* skeletonTemplate */
		func_802DC8F4_320A44, /* unk48 */
		(void *)func_802DC8F4_320A44, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0x64, /* unk51 */
		0x06, /* unk52 */
		0x00, /* unk53 */
		0x603A243F, /* unk54 */
		0x5A, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802DD748_321898, /* onDeath */
		{ 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x27] */
	/* Mod: "Rhino Calf", built from type 0x0B */
	{
		0xD031018, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x1D91, /* collisionRadiusSquared */
		0x57, /* collisionRadius */
		{ 0x00, 0x32 }, /* frontalArmour */
		0x0, /* sideArmour */
		0x0, /* rearArmour */
		0x3E8, /* unk14 */
		0x10, /* collisionFlags */
		0x00, /* pad17 */
		NULL, /* unk18 */
		0x35, /* weapon1 */
		0x98, /* gun1X */
		0x55, /* gun1Y */
		0xBE, /* gun1Z */
		0x0, /* unk26 */
		0x0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0x7D00, /* mass */
		0xAF, /* unk34 */
		0xE3, /* unk36 */
		0xDA, /* collisionHeight */
		0x7D0, /* unk3A */
		0xC00, /* maxAimPitch */
		0x30, /* acceleration */
		0x600, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003B850_3C450, /* skeletonTemplate */
		func_802D9F60_31E0B0, /* unk48 */
		(void *)func_802DA6A4_31E7F4, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0x05, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x461A6D3C, /* unk54 */
		0x190, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802DA6D4_31E824, /* onDeath */
		{ 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x28] */
	/* Mod: "Rhino Rocket", built from type 0x0B */
	{
		0xD031018, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x4C90, /* collisionRadiusSquared */
		0x8C, /* collisionRadius */
		{ 0x00, 0x32 }, /* frontalArmour */
		0x0, /* sideArmour */
		0x0, /* rearArmour */
		0x3E8, /* unk14 */
		0x10, /* collisionFlags */
		0x00, /* pad17 */
		NULL, /* unk18 */
		0x22, /* weapon1 */
		0x98, /* gun1X */
		0x55, /* gun1Y */
		0xBE, /* gun1Z */
		0x0, /* unk26 */
		0x0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0x7D00, /* mass */
		0x118, /* unk34 */
		0x16C, /* unk36 */
		0xDA, /* collisionHeight */
		0x1F40, /* unk3A */
		0xC00, /* maxAimPitch */
		0x30, /* acceleration */
		0x480, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003B850_3C450, /* skeletonTemplate */
		func_802D9F60_31E0B0, /* unk48 */
		(void *)func_802DA6A4_31E7F4, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0x05, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x461A6D3C, /* unk54 */
		0x190, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802DA6D4_31E824, /* onDeath */
		{ 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x29] */
	/* Mod: "Manticore Pup", built from type 0x0C */
	{
		0xD0310D0, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x17C4, /* collisionRadiusSquared */
		0x4E, /* collisionRadius */
		{ 0x00, 0x00 }, /* frontalArmour */
		0x0, /* sideArmour */
		0x0, /* rearArmour */
		0x3E8, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		NULL, /* unk18 */
		0xF, /* weapon1 */
		0xAC, /* gun1X */
		0x3C, /* gun1Y */
		0x186, /* gun1Z */
		0x0, /* unk26 */
		0x64, /* weapon2 */
		0x0, /* gun2X */
		0x140, /* gun2Y */
		0x8C, /* gun2Z */
		0x7D00, /* mass */
		0x4B, /* unk34 */
		0x4B, /* unk36 */
		0x102, /* collisionHeight */
		0x7D0, /* unk3A */
		0xC00, /* maxAimPitch */
		0x12, /* acceleration */
		0x200, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003B930_3C530, /* skeletonTemplate */
		func_802DAD78_31EEC8, /* unk48 */
		(void *)func_800873A8_96358, /* unk4C */
		0x06, /* walkerTypeIndex */
		0xC8, /* unk51 */
		0x04, /* unk52 */
		0x00, /* unk53 */
		0x003A063E, /* unk54 */
		0x4B, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802DB1D4_31F324, /* onDeath */
		{ 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x2A] */
	/* Mod: "Manticore Alpha", built from type 0x0C */
	{
		0xD0310D0, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x5F10, /* collisionRadiusSquared */
		0x9C, /* collisionRadius */
		{ 0x00, 0x00 }, /* frontalArmour */
		0x0, /* sideArmour */
		0x0, /* rearArmour */
		0x3E8, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		NULL, /* unk18 */
		0x10, /* weapon1 */
		0xAC, /* gun1X */
		0x3C, /* gun1Y */
		0x186, /* gun1Z */
		0x0, /* unk26 */
		0x64, /* weapon2 */
		0x0, /* gun2X */
		0x140, /* gun2Y */
		0x8C, /* gun2Z */
		0x7D00, /* mass */
		0x97, /* unk34 */
		0x97, /* unk36 */
		0x102, /* collisionHeight */
		0x2710, /* unk3A */
		0xC00, /* maxAimPitch */
		0x12, /* acceleration */
		0x100, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003B930_3C530, /* skeletonTemplate */
		func_802DAD78_31EEC8, /* unk48 */
		(void *)func_800873A8_96358, /* unk4C */
		0x06, /* walkerTypeIndex */
		0xC8, /* unk51 */
		0x04, /* unk52 */
		0x00, /* unk53 */
		0x003A063E, /* unk54 */
		0x96, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802DB1D4_31F324, /* onDeath */
		{ 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x2B] */
	/* Mod: "Laser Manticore", built from type 0x0C */
	{
		0xD0310D0, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x3D09, /* collisionRadiusSquared */
		0x7D, /* collisionRadius */
		{ 0x00, 0x00 }, /* frontalArmour */
		0x0, /* sideArmour */
		0x0, /* rearArmour */
		0x3E8, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		NULL, /* unk18 */
		0xE, /* weapon1 */
		0xAC, /* gun1X */
		0x3C, /* gun1Y */
		0x186, /* gun1Z */
		0x0, /* unk26 */
		0xE, /* weapon2 */
		0x0, /* gun2X */
		0x140, /* gun2Y */
		0x8C, /* gun2Z */
		0x7D00, /* mass */
		0x79, /* unk34 */
		0x79, /* unk36 */
		0x102, /* collisionHeight */
		0x1388, /* unk3A */
		0xC00, /* maxAimPitch */
		0x12, /* acceleration */
		0x100, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003B930_3C530, /* skeletonTemplate */
		func_802DAD78_31EEC8, /* unk48 */
		(void *)func_800873A8_96358, /* unk4C */
		0x06, /* walkerTypeIndex */
		0xC8, /* unk51 */
		0x04, /* unk52 */
		0x00, /* unk53 */
		0x003A063E, /* unk54 */
		0x78, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802DB1D4_31F324, /* onDeath */
		{ 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x2C] */
	/* Mod: "Monopede Giant", built from type 0x0F */
	{
		0xD030F20, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x4951, /* collisionRadiusSquared */
		0x89, /* collisionRadius */
		{ 0x00, 0x00 }, /* frontalArmour */
		0x32, /* sideArmour */
		0x32, /* rearArmour */
		0x12C, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		NULL, /* unk18 */
		0x70, /* weapon1 */
		0x46, /* gun1X */
		0x5A, /* gun1Y */
		0x9B, /* gun1Z */
		0x0, /* unk26 */
		0x0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0x7D0, /* mass */
		0xC0, /* unk34 */
		0xE5, /* unk36 */
		0xD4, /* collisionHeight */
		0x9C4, /* unk3A */
		0xC00, /* maxAimPitch */
		0x80, /* acceleration */
		0x380, /* unk40 */
		0x1F4, /* unk42 */
		(void *)D_8003B080_3BC80, /* skeletonTemplate */
		func_802D7F10_31C060, /* unk48 */
		(void *)func_802D897C_31CACC, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0x03, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x443A053C, /* unk54 */
		0x0, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802D89F0_31CB40, /* onDeath */
		{ 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x2D] */
	/* Mod: "Monopede Gunner", built from type 0x0F */
	{
		0xD030F20, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x2710, /* collisionRadiusSquared */
		0x64, /* collisionRadius */
		{ 0x00, 0x00 }, /* frontalArmour */
		0x32, /* sideArmour */
		0x32, /* rearArmour */
		0x12C, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		NULL, /* unk18 */
		0x20, /* weapon1 */
		0x46, /* gun1X */
		0x5A, /* gun1Y */
		0x9B, /* gun1Z */
		0x0, /* unk26 */
		0x0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0x7D0, /* mass */
		0x8C, /* unk34 */
		0xA7, /* unk36 */
		0xD4, /* collisionHeight */
		0x4B0, /* unk3A */
		0xC00, /* maxAimPitch */
		0x80, /* acceleration */
		0x500, /* unk40 */
		0x1F4, /* unk42 */
		(void *)D_8003B080_3BC80, /* skeletonTemplate */
		func_802D7F10_31C060, /* unk48 */
		(void *)func_802D897C_31CACC, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0x03, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x443A053C, /* unk54 */
		0x0, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802D89F0_31CB40, /* onDeath */
		{ 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x2E] */
	/* Mod: "Sentinel Mine", built from type 0x08 */
	{
		0xD031378, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x1D91, /* collisionRadiusSquared */
		0x57, /* collisionRadius */
		{ 0x00, 0x32 }, /* frontalArmour */
		0x0, /* sideArmour */
		0x0, /* rearArmour */
		0xFA, /* unk14 */
		0x10, /* collisionFlags */
		0x00, /* pad17 */
		NULL, /* unk18 */
		0x48, /* weapon1 */
		0x0, /* gun1X */
		0x0, /* gun1Y */
		0x0, /* gun1Z */
		0x0, /* unk26 */
		0x0, /* weapon2 */
		0x0, /* gun2X */
		0x0, /* gun2Y */
		0x0, /* gun2Z */
		0xBB8, /* mass */
		0xA8, /* unk34 */
		0x86, /* unk36 */
		0x12C, /* collisionHeight */
		0x258, /* unk3A */
		0xC00, /* maxAimPitch */
		0x0, /* acceleration */
		0x0, /* unk40 */
		0x320, /* unk42 */
		(void *)D_8003B070_3BC70, /* skeletonTemplate */
		func_802DB9FC_31FB4C, /* unk48 */
		(void *)func_802DBD18_31FE68, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0x02, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x401A400C, /* unk54 */
		0x35, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802DBDD0_31FF20, /* onDeath */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
	/* [0x2F] */
	/* Mod: "Raptor Bomber", built from type 0x06 */
	{
		0xD030EB8, /* modelDL */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x6400, /* collisionRadiusSquared */
		0xA0, /* collisionRadius */
		{ 0x00, 0x00 }, /* frontalArmour */
		0x0, /* sideArmour */
		0x0, /* rearArmour */
		0x12C, /* unk14 */
		0x00, /* collisionFlags */
		0x00, /* pad17 */
		NULL, /* unk18 */
		0x5F, /* weapon1 */
		0x64, /* gun1X */
		0xFFF4, /* gun1Y */
		0xB4, /* gun1Z */
		0x0, /* unk26 */
		0, /* weapon2 */
		0x0, /* gun2X */
		0xFFE7, /* gun2Y */
		0x6E, /* gun2Z */
		0x3E8, /* mass */
		0x5F, /* unk34 */
		0x5F, /* unk36 */
		0x13C, /* collisionHeight */
		0x2EE, /* unk3A */
		0x800, /* maxAimPitch */
		0x3E8, /* acceleration */
		0x600, /* unk40 */
		0x1F4, /* unk42 */
		(void *)D_8003AFD0_3BBD0, /* skeletonTemplate */
		func_802D93D8_31D528, /* unk48 */
		(void *)func_802D95F8_31D748, /* unk4C */
		0xFF, /* walkerTypeIndex */
		0x03, /* unk51 */
		0x14, /* unk52 */
		0x00, /* unk53 */
		0x401AC53D, /* unk54 */
		0x190, /* unk58 */
		0xFF, /* armourIndex */
		0x00, /* pad5B */
		func_802D9658_31D7A8, /* onDeath */
		{ 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* dropTableIndex and reserved bytes */
	},
};

