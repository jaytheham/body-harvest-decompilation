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
		0x0, /* unk0 */
		{ 0x00, 0x00, 0x00, 0x00 }, /* pad4 */
		0x0, /* unk8 */
		0x0, /* unkC */
		{ 0x00, 0x00 }, /* padE */
		0x0, /* unk10 */
		0x0, /* unk12 */
		0x0, /* unk14 */
		0x00, /* unk16 */
		0x00, /* pad17 */
		D_80147F40_156EF0, /* unk18 */
		0x0, /* unk1C */
		0x0, /* unk20 */
		0x0, /* unk22 */
		0x0, /* unk24 */
		0x0, /* unk26 */
		0x0, /* unk28 */
		0x0, /* unk2C */
		0x0, /* unk2E */
		0x0, /* unk30 */
		0x0, /* unk32 */
		0x0, /* unk34 */
		0x0, /* unk36 */
		0x0, /* unk38 */
		0x0, /* unk3A */
		0x0, /* unk3C */
		0x0, /* unk3E */
		0x0, /* unk40 */
		0x0, /* unk42 */
		NULL, /* unk44 */
		NULL, /* unk48 */
		NULL, /* unk4C */
		0xFF, /* unk50 */
		0x00, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x0, /* unk54 */
		0x0, /* unk58 */
		0xFF, /* unk5A */
		0x00, /* pad5B */
		NULL, /* unk5C */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* pad60 */
	},
	/* [0x01] */
	{
		0x0, /* unk0 */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0xE1, /* unk8 */
		0xF, /* unkC */
		{ 0x00, 0x00 }, /* padE */
		0x0, /* unk10 */
		0x0, /* unk12 */
		0x0, /* unk14 */
		0x01, /* unk16 */
		0x00, /* pad17 */
		D_80147F48_156EF8, /* unk18 */
		0x46, /* unk1C */
		0x0, /* unk20 */
		0x28, /* unk22 */
		0x0, /* unk24 */
		0x0, /* unk26 */
		0x1, /* unk28 */
		0x0, /* unk2C */
		0x28, /* unk2E */
		0x0, /* unk30 */
		0x96, /* unk32 */
		0x1E, /* unk34 */
		0x1E, /* unk36 */
		0x32, /* unk38 */
		0x1E, /* unk3A */
		0x800, /* unk3C */
		0x8, /* unk3E */
		0x0, /* unk40 */
		0x800, /* unk42 */
		NULL, /* unk44 */
		func_800ACE40_BBDF0, /* unk48 */
		(void *)func_800ACC5C_BBC0C, /* unk4C */
		0xFF, /* unk50 */
		0x64, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x8011403A, /* unk54 */
		0x0, /* unk58 */
		0xFF, /* unk5A */
		0x00, /* pad5B */
		OnDeathHandlerHuman, /* unk5C */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* pad60 */
	},
	/* [0x02] */
	{
		0x503CE20, /* unk0 */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x384, /* unk8 */
		0x1E, /* unkC */
		{ 0x00, 0x00 }, /* padE */
		0x0, /* unk10 */
		0x0, /* unk12 */
		0x19, /* unk14 */
		0x00, /* unk16 */
		0x00, /* pad17 */
		D_80147F50_156F00, /* unk18 */
		0x0, /* unk1C */
		0x0, /* unk20 */
		0x0, /* unk22 */
		0x0, /* unk24 */
		0x0, /* unk26 */
		0x0, /* unk28 */
		0x0, /* unk2C */
		0x0, /* unk2E */
		0x0, /* unk30 */
		0x12C, /* unk32 */
		0x1E, /* unk34 */
		0x28, /* unk36 */
		0x1E, /* unk38 */
		0xF, /* unk3A */
		0x800, /* unk3C */
		0x8, /* unk3E */
		0x0, /* unk40 */
		0x800, /* unk42 */
		NULL, /* unk44 */
		func_8008E16C_9D11C, /* unk48 */
		(void *)func_8008E0D8_9D088, /* unk4C */
		0xFF, /* unk50 */
		0x78, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x19403A, /* unk54 */
		0x0, /* unk58 */
		0xFF, /* unk5A */
		0x00, /* pad5B */
		func_80089A2C_989DC, /* unk5C */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* pad60 */
	},
	/* [0x03] */
	{
		0xB04A618, /* unk0 */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x3840, /* unk8 */
		0x78, /* unkC */
		{ 0x00, 0x0A }, /* padE */
		0x0, /* unk10 */
		0x0, /* unk12 */
		0xC8, /* unk14 */
		0x00, /* unk16 */
		0x00, /* pad17 */
		D_80147F6C_156F1C, /* unk18 */
		0x56, /* unk1C */
		0x0, /* unk20 */
		0xFFB5, /* unk22 */
		0xFFD8, /* unk24 */
		0x0, /* unk26 */
		0x0, /* unk28 */
		0x0, /* unk2C */
		0x0, /* unk2E */
		0x0, /* unk30 */
		0x578, /* unk32 */
		0x8F, /* unk34 */
		0x13F, /* unk36 */
		0x64, /* unk38 */
		0x31, /* unk3A */
		0x2000, /* unk3C */
		0x8, /* unk3E */
		0x400, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003A7E0_3B3E0, /* unk44 */
		func_8008F9E4_9E994, /* unk48 */
		(void *)func_8008F818_9E7C8, /* unk4C */
		0xFF, /* unk50 */
		0x64, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x18803D, /* unk54 */
		0x1F4, /* unk58 */
		0xFF, /* unk5A */
		0x00, /* pad5B */
		OnDeathHandlerScout, /* unk5C */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* pad60 */
	},
	/* [0x04] */
	{
		0xB04A6D0, /* unk0 */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x2710, /* unk8 */
		0x64, /* unkC */
		{ 0x00, 0x14 }, /* padE */
		0x0, /* unk10 */
		0x0, /* unk12 */
		0x96, /* unk14 */
		0x00, /* unk16 */
		0x00, /* pad17 */
		D_80147FC8_156F78, /* unk18 */
		0x3B, /* unk1C */
		0x0, /* unk20 */
		0x0, /* unk22 */
		0x0, /* unk24 */
		0x0, /* unk26 */
		0x0, /* unk28 */
		0x0, /* unk2C */
		0x0, /* unk2E */
		0x0, /* unk30 */
		0x5DC, /* unk32 */
		0x50, /* unk34 */
		0xC3, /* unk36 */
		0x54, /* unk38 */
		0x4A, /* unk3A */
		0x800, /* unk3C */
		0xC, /* unk3E */
		0xC0, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003A560_3B160, /* unk44 */
		func_800920C0_A1070, /* unk48 */
		(void *)func_80091E70_A0E20, /* unk4C */
		0x01, /* unk50 */
		0x64, /* unk51 */
		0x46, /* unk52 */
		0x00, /* unk53 */
		0x30003E, /* unk54 */
		0x28, /* unk58 */
		0xFF, /* unk5A */
		0x00, /* pad5B */
		func_8008B190_9A140, /* unk5C */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* pad60 */
	},
	/* [0x05] */
	{
		0x0, /* unk0 */
		{ 0x00, 0x00, 0x00, 0x00 }, /* pad4 */
		0x0, /* unk8 */
		0x0, /* unkC */
		{ 0x00, 0x00 }, /* padE */
		0x0, /* unk10 */
		0x0, /* unk12 */
		0x0, /* unk14 */
		0x00, /* unk16 */
		0x00, /* pad17 */
		0, /* unk18 */
		0x0, /* unk1C */
		0x0, /* unk20 */
		0x0, /* unk22 */
		0x0, /* unk24 */
		0x0, /* unk26 */
		0x0, /* unk28 */
		0x0, /* unk2C */
		0x0, /* unk2E */
		0x0, /* unk30 */
		0x0, /* unk32 */
		0x0, /* unk34 */
		0x0, /* unk36 */
		0x0, /* unk38 */
		0x0, /* unk3A */
		0x0, /* unk3C */
		0x0, /* unk3E */
		0x0, /* unk40 */
		0x0, /* unk42 */
		NULL, /* unk44 */
		NULL, /* unk48 */
		NULL, /* unk4C */
		0x00, /* unk50 */
		0x00, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x0, /* unk54 */
		0x0, /* unk58 */
		0x00, /* unk5A */
		0x00, /* pad5B */
		NULL, /* unk5C */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* pad60 */
	},
	/* [0x06] */
	{
		0xB04AA60, /* unk0 */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x3840, /* unk8 */
		0x78, /* unkC */
		{ 0x00, 0x14 }, /* padE */
		0xA, /* unk10 */
		0x0, /* unk12 */
		0x96, /* unk14 */
		0x00, /* unk16 */
		0x00, /* pad17 */
		D_801480F0_1570A0, /* unk18 */
		0x5D, /* unk1C */
		0x0, /* unk20 */
		0xFFCE, /* unk22 */
		0x64, /* unk24 */
		0x0, /* unk26 */
		0x0, /* unk28 */
		0x0, /* unk2C */
		0x0, /* unk2E */
		0x0, /* unk30 */
		0xBB8, /* unk32 */
		0x50, /* unk34 */
		0xB4, /* unk36 */
		0x3C, /* unk38 */
		0xA0, /* unk3A */
		0x2000, /* unk3C */
		0x10, /* unk3E */
		0x200, /* unk40 */
		0x1F4, /* unk42 */
		(void *)D_8003B5E0_3C1E0, /* unk44 */
		func_802D6684_255DC4, /* unk48 */
		(void *)func_802D6824_255F64, /* unk4C */
		0xFF, /* unk50 */
		0x64, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x4018843D, /* unk54 */
		0x1C2, /* unk58 */
		0xFF, /* unk5A */
		0x00, /* pad5B */
		func_8008C0F8_9B0A8, /* unk5C */
		{ 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* pad60 */
	},
	/* [0x07] */
	{
		0xB04A8F8, /* unk0 */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x7390, /* unk8 */
		0xAC, /* unkC */
		{ 0x00, 0x19 }, /* padE */
		0x19, /* unk10 */
		0x0, /* unk12 */
		0x1F4, /* unk14 */
		0x00, /* unk16 */
		0x00, /* pad17 */
		D_80147FEC_156F9C, /* unk18 */
		0xD, /* unk1C */
		0x69, /* unk20 */
		0x84, /* unk22 */
		0xB4, /* unk24 */
		0x0, /* unk26 */
		0x38, /* unk28 */
		0x82, /* unk2C */
		0x46, /* unk2E */
		0xB3, /* unk30 */
		0x898, /* unk32 */
		0xC8, /* unk34 */
		0x118, /* unk36 */
		0x112, /* unk38 */
		0xC8, /* unk3A */
		0x17E8, /* unk3C */
		0x0, /* unk3E */
		0x0, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003AAA0_3B6A0, /* unk44 */
		func_802D6890_255FD0, /* unk48 */
		(void *)func_800800DC_8F08C, /* unk4C */
		0xFF, /* unk50 */
		0x78, /* unk51 */
		0x14, /* unk52 */
		0x00, /* unk53 */
		0xC038423E, /* unk54 */
		0x0, /* unk58 */
		0xFF, /* unk5A */
		0x00, /* pad5B */
		func_802D736C_256AAC, /* unk5C */
		{ 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* pad60 */
	},
	/* [0x08] */
	{
		0xB04AD60, /* unk0 */
		{ 0x00, 0x00, 0x00, 0x00 }, /* pad4 */
		0x9C4, /* unk8 */
		0x32, /* unkC */
		{ 0x00, 0x32 }, /* padE */
		0x0, /* unk10 */
		0x0, /* unk12 */
		0x2EE, /* unk14 */
		0x10, /* unk16 */
		0x00, /* pad17 */
		D_801481DC_15718C, /* unk18 */
		0x65, /* unk1C */
		0xC, /* unk20 */
		0x3A, /* unk22 */
		0xAA, /* unk24 */
		0x0, /* unk26 */
		0x0, /* unk28 */
		0x0, /* unk2C */
		0x0, /* unk2E */
		0x0, /* unk30 */
		0x7D00, /* unk32 */
		0x64, /* unk34 */
		0x64, /* unk36 */
		0x32, /* unk38 */
		0x96, /* unk3A */
		0x800, /* unk3C */
		0x20, /* unk3E */
		0x300, /* unk40 */
		0x400, /* unk42 */
		NULL, /* unk44 */
		func_802DA878_259FB8, /* unk48 */
		(void *)func_802DA878_259FB8, /* unk4C */
		0xFF, /* unk50 */
		0xC8, /* unk51 */
		0xFF, /* unk52 */
		0x00, /* unk53 */
		0x420047E, /* unk54 */
		0x0, /* unk58 */
		0xFF, /* unk5A */
		0x00, /* pad5B */
		func_802DAAF0_25A230, /* unk5C */
		{ 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* pad60 */
	},
	/* [0x09] */
	{
		0xB04ACA8, /* unk0 */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x57E4, /* unk8 */
		0x96, /* unkC */
		{ 0x00, 0x32 }, /* padE */
		0x0, /* unk10 */
		0x0, /* unk12 */
		0x2EE, /* unk14 */
		0x10, /* unk16 */
		0x00, /* pad17 */
		D_801481DC_15718C, /* unk18 */
		0x65, /* unk1C */
		0xC, /* unk20 */
		0x3A, /* unk22 */
		0xAA, /* unk24 */
		0x0, /* unk26 */
		0x0, /* unk28 */
		0x0, /* unk2C */
		0x0, /* unk2E */
		0x0, /* unk30 */
		0x7D00, /* unk32 */
		0xC8, /* unk34 */
		0xC8, /* unk36 */
		0x12C, /* unk38 */
		0x96, /* unk3A */
		0x800, /* unk3C */
		0x20, /* unk3E */
		0x300, /* unk40 */
		0x400, /* unk42 */
		(void *)D_8003B0A0_3BCA0, /* unk44 */
		func_802DA878_259FB8, /* unk48 */
		(void *)func_802DA878_259FB8, /* unk4C */
		0xFF, /* unk50 */
		0xC8, /* unk51 */
		0xFF, /* unk52 */
		0x00, /* unk53 */
		0x420047E, /* unk54 */
		0x0, /* unk58 */
		0xFF, /* unk5A */
		0x00, /* pad5B */
		func_802DAAF0_25A230, /* unk5C */
		{ 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* pad60 */
	},
	/* [0x0A] */
	{
		0xB04A9C8, /* unk0 */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x1900, /* unk8 */
		0x50, /* unkC */
		{ 0x00, 0x0F }, /* padE */
		0xF, /* unk10 */
		0xF, /* unk12 */
		0xFA, /* unk14 */
		0x00, /* unk16 */
		0x00, /* pad17 */
		D_80148100_1570B0, /* unk18 */
		0x38, /* unk1C */
		0x28, /* unk20 */
		0xA, /* unk22 */
		0x0, /* unk24 */
		0x0, /* unk26 */
		0x0, /* unk28 */
		0x0, /* unk2C */
		0x0, /* unk2E */
		0x0, /* unk30 */
		0x1F4, /* unk32 */
		0x5C, /* unk34 */
		0x38, /* unk36 */
		0x78, /* unk38 */
		0x23, /* unk3A */
		0x800, /* unk3C */
		0x20, /* unk3E */
		0x320, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003B6A0_3C2A0, /* unk44 */
		func_802D5D08_255448, /* unk48 */
		(void *)func_802D5CA8_2553E8, /* unk4C */
		0xFF, /* unk50 */
		0xC8, /* unk51 */
		0x50, /* unk52 */
		0x00, /* unk53 */
		0x401AC53F, /* unk54 */
		0x258, /* unk58 */
		0xFF, /* unk5A */
		0x00, /* pad5B */
		func_802D6138_255878, /* unk5C */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* pad60 */
	},
	/* [0x0B] */
	{
		0xB04A728, /* unk0 */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x3D09, /* unk8 */
		0x7D, /* unkC */
		{ 0x00, 0x32 }, /* padE */
		0x0, /* unk10 */
		0xA, /* unk12 */
		0x2EE, /* unk14 */
		0x00, /* unk16 */
		0x00, /* pad17 */
		D_80148044_156FF4, /* unk18 */
		0x3D, /* unk1C */
		0x0, /* unk20 */
		0xFF83, /* unk22 */
		0xF5, /* unk24 */
		0x0, /* unk26 */
		0x10, /* unk28 */
		0x0, /* unk2C */
		0x55, /* unk2E */
		0xD2, /* unk30 */
		0x7D00, /* unk32 */
		0x79, /* unk34 */
		0x79, /* unk36 */
		0x102, /* unk38 */
		0xC8, /* unk3A */
		0xC00, /* unk3C */
		0x12, /* unk3E */
		0x100, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003AD80_3B980, /* unk44 */
		func_802D803C_25777C, /* unk48 */
		(void *)func_800800DC_8F08C, /* unk4C */
		0x06, /* unk50 */
		0xC8, /* unk51 */
		0x96, /* unk52 */
		0x00, /* unk53 */
		0x2A043E, /* unk54 */
		0x78, /* unk58 */
		0x01, /* unk5A */
		0x00, /* pad5B */
		func_802D86D8_257E18, /* unk5C */
		{ 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* pad60 */
	},
	/* [0x0C] */
	{
		0xB04A840, /* unk0 */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x77A1, /* unk8 */
		0xAF, /* unkC */
		{ 0x00, 0x32 }, /* padE */
		0x1E, /* unk10 */
		0xA, /* unk12 */
		0x3E8, /* unk14 */
		0x00, /* unk16 */
		0x00, /* pad17 */
		D_80148050_157000, /* unk18 */
		0x2F, /* unk1C */
		0xAA, /* unk20 */
		0x7, /* unk22 */
		0x186, /* unk24 */
		0x0, /* unk26 */
		0x48, /* unk28 */
		0x0, /* unk2C */
		0x12C, /* unk2E */
		0xFF9C, /* unk30 */
		0x7D00, /* unk32 */
		0x93, /* unk34 */
		0x93, /* unk36 */
		0x161, /* unk38 */
		0xFA, /* unk3A */
		0x800, /* unk3C */
		0x12, /* unk3E */
		0x100, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003AE30_3BA30, /* unk44 */
		func_802D83D0_257B10, /* unk48 */
		(void *)func_800800DC_8F08C, /* unk4C */
		0x07, /* unk50 */
		0x64, /* unk51 */
		0xFF, /* unk52 */
		0x00, /* unk53 */
		0x32063E, /* unk54 */
		0xA0, /* unk58 */
		0x01, /* unk5A */
		0x00, /* pad5B */
		func_802D9038_258778, /* unk5C */
		{ 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* pad60 */
	},
	/* [0x0D] */
	{
		0x0, /* unk0 */
		{ 0x00, 0x00, 0x00, 0x00 }, /* pad4 */
		0x0, /* unk8 */
		0x0, /* unkC */
		{ 0x00, 0x00 }, /* padE */
		0x0, /* unk10 */
		0x0, /* unk12 */
		0x0, /* unk14 */
		0x00, /* unk16 */
		0x00, /* pad17 */
		0, /* unk18 */
		0x0, /* unk1C */
		0x0, /* unk20 */
		0x0, /* unk22 */
		0x0, /* unk24 */
		0x0, /* unk26 */
		0x0, /* unk28 */
		0x0, /* unk2C */
		0x0, /* unk2E */
		0x0, /* unk30 */
		0x0, /* unk32 */
		0x0, /* unk34 */
		0x0, /* unk36 */
		0x0, /* unk38 */
		0x0, /* unk3A */
		0x0, /* unk3C */
		0x0, /* unk3E */
		0x0, /* unk40 */
		0x0, /* unk42 */
		NULL, /* unk44 */
		NULL, /* unk48 */
		NULL, /* unk4C */
		0x00, /* unk50 */
		0x00, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x0, /* unk54 */
		0x0, /* unk58 */
		0x00, /* unk5A */
		0x00, /* pad5B */
		NULL, /* unk5C */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* pad60 */
	},
	/* [0x0E] */
	{
		0xB04AAA0, /* unk0 */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x9C4, /* unk8 */
		0x32, /* unkC */
		{ 0x00, 0x0A }, /* padE */
		0xA, /* unk10 */
		0xA, /* unk12 */
		0x64, /* unk14 */
		0x00, /* unk16 */
		0x00, /* pad17 */
		D_80147FD0_156F80, /* unk18 */
		0x3A, /* unk1C */
		0x0, /* unk20 */
		0x0, /* unk22 */
		0x0, /* unk24 */
		0x0, /* unk26 */
		0x54, /* unk28 */
		0x0, /* unk2C */
		0xFFFC, /* unk2E */
		0x7A, /* unk30 */
		0x1C2, /* unk32 */
		0x30, /* unk34 */
		0x6E, /* unk36 */
		0x1E, /* unk38 */
		0x10, /* unk3A */
		0x800, /* unk3C */
		0x10, /* unk3E */
		0xA0, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003A5F0_3B1F0, /* unk44 */
		func_80093438_A23E8, /* unk48 */
		(void *)func_8009335C_A230C, /* unk4C */
		0x00, /* unk50 */
		0x64, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x10043E, /* unk54 */
		0x28, /* unk58 */
		0xFF, /* unk5A */
		0x00, /* pad5B */
		func_80089FAC_98F5C, /* unk5C */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* pad60 */
	},
	/* [0x0F] */
	{
		0x0, /* unk0 */
		{ 0x00, 0x00, 0x00, 0x00 }, /* pad4 */
		0x0, /* unk8 */
		0x0, /* unkC */
		{ 0x00, 0x00 }, /* padE */
		0x0, /* unk10 */
		0x0, /* unk12 */
		0x0, /* unk14 */
		0x00, /* unk16 */
		0x00, /* pad17 */
		0, /* unk18 */
		0x0, /* unk1C */
		0x0, /* unk20 */
		0x0, /* unk22 */
		0x0, /* unk24 */
		0x0, /* unk26 */
		0x0, /* unk28 */
		0x0, /* unk2C */
		0x0, /* unk2E */
		0x0, /* unk30 */
		0x0, /* unk32 */
		0x0, /* unk34 */
		0x0, /* unk36 */
		0x0, /* unk38 */
		0x0, /* unk3A */
		0x0, /* unk3C */
		0x0, /* unk3E */
		0x0, /* unk40 */
		0x0, /* unk42 */
		NULL, /* unk44 */
		NULL, /* unk48 */
		NULL, /* unk4C */
		0x00, /* unk50 */
		0x00, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x0, /* unk54 */
		0x0, /* unk58 */
		0x00, /* unk5A */
		0x00, /* pad5B */
		NULL, /* unk5C */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* pad60 */
	},
	/* [0x10] */
	/* Mod: "Photon Scout", built from type 0x03 */
	{
		0xB04A618, /* unk0 */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x2B11, /* unk8 */
		0x69, /* unkC */
		{ 0x00, 0x0A }, /* padE */
		0x0, /* unk10 */
		0x0, /* unk12 */
		0xC8, /* unk14 */
		0x00, /* unk16 */
		0x00, /* pad17 */
		NULL, /* unk18 */
		0x21, /* unk1C */
		0x0, /* unk20 */
		0xFFB5, /* unk22 */
		0xFFD8, /* unk24 */
		0x0, /* unk26 */
		0x0, /* unk28 */
		0x0, /* unk2C */
		0x0, /* unk2E */
		0x0, /* unk30 */
		0x578, /* unk32 */
		0x7D, /* unk34 */
		0x117, /* unk36 */
		0x64, /* unk38 */
		0x40, /* unk3A */
		0x2000, /* unk3C */
		0x8, /* unk3E */
		0x400, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003A7E0_3B3E0, /* unk44 */
		func_8008F9E4_9E994, /* unk48 */
		(void *)func_8008F818_9E7C8, /* unk4C */
		0xFF, /* unk50 */
		0x64, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x18803D, /* unk54 */
		0x1F4, /* unk58 */
		0xFF, /* unk5A */
		0x00, /* pad5B */
		OnDeathHandlerScout, /* unk5C */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* pad60 */
	},
	/* [0x11] */
	/* Mod: "Kamikaze", built from type 0x0E with the Torabug's body */
	{
		0xB04A9C8, /* unk0 */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0xE10, /* unk8 */
		0x3C, /* unkC */
		{ 0x00, 0x0A }, /* padE */
		0xA, /* unk10 */
		0xA, /* unk12 */
		0x96, /* unk14 */
		0x00, /* unk16 */
		0x00, /* pad17 */
		NULL, /* unk18 */
		0x47, /* unk1C */
		0x0, /* unk20 */
		0x0, /* unk22 */
		0x0, /* unk24 */
		0x0, /* unk26 */
		0x0, /* unk28 */
		0x0, /* unk2C */
		0xFFFC, /* unk2E */
		0x7A, /* unk30 */
		0x1C2, /* unk32 */
		0x45, /* unk34 */
		0x2A, /* unk36 */
		0x3C, /* unk38 */
		0x8, /* unk3A */
		0x800, /* unk3C */
		0x10, /* unk3E */
		0xE0, /* unk40 */
		0x200, /* unk42 */
		(void *)modDroneTorabugParts, /* unk44 */
		func_80093438_A23E8, /* unk48 */
		(void *)func_8009335C_A230C, /* unk4C */
		0x00, /* unk50 */
		0x64, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x10043E, /* unk54 */
		0x32, /* unk58 */
		0xFF, /* unk5A */
		0x00, /* pad5B */
		func_80089FAC_98F5C, /* unk5C */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* pad60 */
	},
	/* [0x12] */
	{
		0x5040770, /* unk0 */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x144, /* unk8 */
		0x12, /* unkC */
		{ 0x00, 0x50 }, /* padE */
		0x50, /* unk10 */
		0x50, /* unk12 */
		0x7D0, /* unk14 */
		0x01, /* unk16 */
		0x00, /* pad17 */
		D_80148180_157130, /* unk18 */
		0x5, /* unk1C */
		0x0, /* unk20 */
		0x46, /* unk22 */
		0x0, /* unk24 */
		0x0, /* unk26 */
		0x1, /* unk28 */
		0x0, /* unk2C */
		0x46, /* unk2E */
		0x0, /* unk30 */
		0xC8, /* unk32 */
		0x28, /* unk34 */
		0x28, /* unk36 */
		0x46, /* unk38 */
		0x64, /* unk3A */
		0x17E8, /* unk3C */
		0x10, /* unk3E */
		0x180, /* unk40 */
		0x200, /* unk42 */
		NULL, /* unk44 */
		func_800ADB4C_BCAFC, /* unk48 */
		(void *)func_800ADAF8_BCAA8, /* unk4C */
		0xFF, /* unk50 */
		0x64, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x8019003C, /* unk54 */
		0x0, /* unk58 */
		0xFF, /* unk5A */
		0x00, /* pad5B */
		func_80089D04_98CB4, /* unk5C */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* pad60 */
	},
	/* [0x13] */
	/* Mod: "Steel Drone", built from type 0x0E */
	{
		0xB04AAA0, /* unk0 */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x1210, /* unk8 */
		0x44, /* unkC */
		{ 0x00, 0x0A }, /* padE */
		0xA, /* unk10 */
		0xA, /* unk12 */
		0xFA, /* unk14 */
		0x00, /* unk16 */
		0x00, /* pad17 */
		NULL, /* unk18 */
		0x3B, /* unk1C */
		0x0, /* unk20 */
		0x0, /* unk22 */
		0x0, /* unk24 */
		0x0, /* unk26 */
		0x54, /* unk28 */
		0x0, /* unk2C */
		0xFFFC, /* unk2E */
		0x7A, /* unk30 */
		0x1C2, /* unk32 */
		0x42, /* unk34 */
		0x97, /* unk36 */
		0x1E, /* unk38 */
		0x30, /* unk3A */
		0x800, /* unk3C */
		0x10, /* unk3E */
		0x80, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003A5F0_3B1F0, /* unk44 */
		func_80093438_A23E8, /* unk48 */
		(void *)func_8009335C_A230C, /* unk4C */
		0x00, /* unk50 */
		0x64, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x10043E, /* unk54 */
		0x28, /* unk58 */
		0xFF, /* unk5A */
		0x00, /* pad5B */
		func_80089FAC_98F5C, /* unk5C */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* pad60 */
	},
	/* [0x14] */
	{
		0x0, /* unk0 */
		{ 0x00, 0x00, 0x00, 0x00 }, /* pad4 */
		0x0, /* unk8 */
		0x0, /* unkC */
		{ 0x00, 0x00 }, /* padE */
		0x0, /* unk10 */
		0x0, /* unk12 */
		0x0, /* unk14 */
		0x00, /* unk16 */
		0x00, /* pad17 */
		0, /* unk18 */
		0x0, /* unk1C */
		0x0, /* unk20 */
		0x0, /* unk22 */
		0x0, /* unk24 */
		0x0, /* unk26 */
		0x0, /* unk28 */
		0x0, /* unk2C */
		0x0, /* unk2E */
		0x0, /* unk30 */
		0x0, /* unk32 */
		0x0, /* unk34 */
		0x0, /* unk36 */
		0x0, /* unk38 */
		0x0, /* unk3A */
		0x0, /* unk3C */
		0x0, /* unk3E */
		0x0, /* unk40 */
		0x0, /* unk42 */
		NULL, /* unk44 */
		NULL, /* unk48 */
		NULL, /* unk4C */
		0x00, /* unk50 */
		0x00, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x0, /* unk54 */
		0x0, /* unk58 */
		0x00, /* unk5A */
		0x00, /* pad5B */
		NULL, /* unk5C */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* pad60 */
	},
	/* [0x15] */
	{
		0xB04AAF8, /* unk0 */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x57E4, /* unk8 */
		0x96, /* unkC */
		{ 0x00, 0x14 }, /* padE */
		0xA, /* unk10 */
		0x0, /* unk12 */
		0x12C, /* unk14 */
		0x00, /* unk16 */
		0x00, /* pad17 */
		D_801480F8_1570A8, /* unk18 */
		0x54, /* unk1C */
		0x41, /* unk20 */
		0xFFDD, /* unk22 */
		0x8C, /* unk24 */
		0x0, /* unk26 */
		0x5D, /* unk28 */
		0x0, /* unk2C */
		0xFF8E, /* unk2E */
		0x64, /* unk30 */
		0xFA0, /* unk32 */
		0xA0, /* unk34 */
		0x122, /* unk36 */
		0x64, /* unk38 */
		0xC8, /* unk3A */
		0x2000, /* unk3C */
		0x10, /* unk3E */
		0x300, /* unk40 */
		0x2BC, /* unk42 */
		(void *)D_8003B600_3C200, /* unk44 */
		func_802D9510_258C50, /* unk48 */
		(void *)func_802D998C_2590CC, /* unk4C */
		0xFF, /* unk50 */
		0x64, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x401A853D, /* unk54 */
		0x190, /* unk58 */
		0xFF, /* unk5A */
		0x00, /* pad5B */
		func_8008C0F8_9B0A8, /* unk5C */
		{ 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* pad60 */
	},
	/* [0x16] */
	{
		0xB04AB50, /* unk0 */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x1324, /* unk8 */
		0x46, /* unkC */
		{ 0x00, 0x00 }, /* padE */
		0x32, /* unk10 */
		0x32, /* unk12 */
		0xBB8, /* unk14 */
		0x00, /* unk16 */
		0x00, /* pad17 */
		D_80148138_1570E8, /* unk18 */
		0xD, /* unk1C */
		0x46, /* unk20 */
		0x41, /* unk22 */
		0x32, /* unk24 */
		0x0, /* unk26 */
		0x20, /* unk28 */
		0x0, /* unk2C */
		0x0, /* unk2E */
		0x0, /* unk30 */
		0x7D00, /* unk32 */
		0x50, /* unk34 */
		0x8C, /* unk36 */
		0x4E, /* unk38 */
		0x1F4, /* unk3A */
		0xC00, /* unk3C */
		0x40, /* unk3E */
		0x800, /* unk40 */
		0x3E8, /* unk42 */
		(void *)D_8003B220_3BE20, /* unk44 */
		func_80093C7C_A2C2C, /* unk48 */
		(void *)func_8008735C_9630C, /* unk4C */
		0xFF, /* unk50 */
		0xC8, /* unk51 */
		0xFF, /* unk52 */
		0x00, /* unk53 */
		0x6018463C, /* unk54 */
		0x23, /* unk58 */
		0xFF, /* unk5A */
		0x00, /* pad5B */
		func_8008C8B8_9B868, /* unk5C */
		{ 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* pad60 */
	},
	/* [0x17] */
	{
		0x5037D10, /* unk0 */
		{ 0x00, 0x00, 0x00, 0x00 }, /* pad4 */
		0x4C90, /* unk8 */
		0x8C, /* unkC */
		{ 0x00, 0x14 }, /* padE */
		0x14, /* unk10 */
		0x14, /* unk12 */
		0xFA, /* unk14 */
		0x00, /* unk16 */
		0x00, /* pad17 */
		D_80148090_157040, /* unk18 */
		0x2F, /* unk1C */
		0x0, /* unk20 */
		0x78, /* unk22 */
		0x32, /* unk24 */
		0x0, /* unk26 */
		0x0, /* unk28 */
		0x0, /* unk2C */
		0x0, /* unk2E */
		0x0, /* unk30 */
		0x7D0, /* unk32 */
		0x50, /* unk34 */
		0x50, /* unk36 */
		0x64, /* unk38 */
		0x14C, /* unk3A */
		0x800, /* unk3C */
		0x40, /* unk3E */
		0x0, /* unk40 */
		0x100, /* unk42 */
		(void *)D_8003B460_3C060, /* unk44 */
		func_80094BE0_A3B90, /* unk48 */
		(void *)func_800800DC_8F08C, /* unk4C */
		0xFF, /* unk50 */
		0x78, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x481A4409, /* unk54 */
		0x0, /* unk58 */
		0xFF, /* unk5A */
		0x00, /* pad5B */
		func_8008BF8C_9AF3C, /* unk5C */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* pad60 */
	},
	/* [0x18] */
	{
		0x5037250, /* unk0 */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x11251, /* unk8 */
		0x109, /* unkC */
		{ 0x00, 0x32 }, /* padE */
		0x32, /* unk10 */
		0x32, /* unk12 */
		0x7D0, /* unk14 */
		0x00, /* unk16 */
		0x00, /* pad17 */
		D_8014807C_15702C, /* unk18 */
		0x48, /* unk1C */
		0x0, /* unk20 */
		0x241, /* unk22 */
		0x0, /* unk24 */
		0x0, /* unk26 */
		0x0, /* unk28 */
		0x0, /* unk2C */
		0x0, /* unk2E */
		0x0, /* unk30 */
		0x7FFF, /* unk32 */
		0x2BB, /* unk34 */
		0x2BB, /* unk36 */
		0x2ED, /* unk38 */
		0x298, /* unk3A */
		0x800, /* unk3C */
		0x0, /* unk3E */
		0x0, /* unk40 */
		0x0, /* unk42 */
		NULL, /* unk44 */
		func_80094B4C_A3AFC, /* unk48 */
		(void *)func_800800DC_8F08C, /* unk4C */
		0xFF, /* unk50 */
		0x78, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x481A403C, /* unk54 */
		0x0, /* unk58 */
		0xFF, /* unk5A */
		0x00, /* pad5B */
		func_8008BC58_9AC08, /* unk5C */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* pad60 */
	},
	/* [0x19] */
	{
		0xB04A5C0, /* unk0 */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x57E4, /* unk8 */
		0x96, /* unkC */
		{ 0x00, 0x0A }, /* padE */
		0x3C, /* unk10 */
		0x3C, /* unk12 */
		0x320, /* unk14 */
		0x00, /* unk16 */
		0x00, /* pad17 */
		D_80148010_156FC0, /* unk18 */
		0x47, /* unk1C */
		0x0, /* unk20 */
		0x3C, /* unk22 */
		0x87, /* unk24 */
		0x0, /* unk26 */
		0x59, /* unk28 */
		0x0, /* unk2C */
		0x32, /* unk2E */
		0xFFCE, /* unk30 */
		0xA8C, /* unk32 */
		0x78, /* unk34 */
		0x11E, /* unk36 */
		0x7D, /* unk38 */
		0xCF, /* unk3A */
		0x800, /* unk3C */
		0xC, /* unk3E */
		0x80, /* unk40 */
		0x100, /* unk42 */
		(void *)D_8003A690_3B290, /* unk44 */
		func_80091220_A01D0, /* unk48 */
		(void *)func_800908C4_9F874, /* unk4C */
		0x02, /* unk50 */
		0x78, /* unk51 */
		0x1E, /* unk52 */
		0x00, /* unk53 */
		0x2C003E, /* unk54 */
		0x50, /* unk58 */
		0xFF, /* unk5A */
		0x00, /* pad5B */
		func_8008A3EC_9939C, /* unk5C */
		{ 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* pad60 */
	},
	/* [0x1A] */
	{
		0xB04A9F0, /* unk0 */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x15F90, /* unk8 */
		0x12C, /* unkC */
		{ 0x00, 0x32 }, /* padE */
		0x64, /* unk10 */
		0x64, /* unk12 */
		0xBB8, /* unk14 */
		0x00, /* unk16 */
		0x00, /* pad17 */
		D_8014801C_156FCC, /* unk18 */
		0x22, /* unk1C */
		0x0, /* unk20 */
		0xDC, /* unk22 */
		0xAA, /* unk24 */
		0x0, /* unk26 */
		0x0, /* unk28 */
		0x0, /* unk2C */
		0x0, /* unk2E */
		0x0, /* unk30 */
		0x7FFF, /* unk32 */
		0x1A0, /* unk34 */
		0x29A, /* unk36 */
		0x196, /* unk38 */
		0x960, /* unk3A */
		0x3000, /* unk3C */
		0x0, /* unk3E */
		0x0, /* unk40 */
		0x80, /* unk42 */
		(void *)D_8003A9F0_3B5F0, /* unk44 */
		func_800A4C28_B3BD8, /* unk48 */
		(void *)func_800A41B0_B3160, /* unk4C */
		0xFF, /* unk50 */
		0x78, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x807C403C, /* unk54 */
		0x0, /* unk58 */
		0x00, /* unk5A */
		0x00, /* pad5B */
		OnDeathHandlerProcessor, /* unk5C */
		{ 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* pad60 */
	},
	/* [0x1B] */
	{
		0xE016C70, /* unk0 */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x9C40, /* unk8 */
		0xC8, /* unkC */
		{ 0x00, 0x1E }, /* padE */
		0x32, /* unk10 */
		0x32, /* unk12 */
		0x1F40, /* unk14 */
		0x11, /* unk16 */
		0x00, /* pad17 */
		D_801482A8_157258, /* unk18 */
		0xD, /* unk1C */
		0x0, /* unk20 */
		0xFFAB, /* unk22 */
		0x154, /* unk24 */
		0x0, /* unk26 */
		0x1F, /* unk28 */
		0x0, /* unk2C */
		0xE9, /* unk2E */
		0xDD, /* unk30 */
		0x4E20, /* unk32 */
		0xFA, /* unk34 */
		0x96, /* unk36 */
		0xF0, /* unk38 */
		0x4E20, /* unk3A */
		0x800, /* unk3C */
		0x3C, /* unk3E */
		0x480, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003A1F0_3ADF0, /* unk44 */
		func_802DC880_25BFC0, /* unk48 */
		(void *)func_802DC880_25BFC0, /* unk4C */
		0xFF, /* unk50 */
		0xC8, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x447A2C08, /* unk54 */
		0x12C, /* unk58 */
		0xFF, /* unk5A */
		0x00, /* pad5B */
		func_802DE5E8_25DD28, /* unk5C */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* pad60 */
	},
	/* [0x1C] */
	{
		0xE016D60, /* unk0 */
		{ 0x0E, 0x01, 0xFF, 0xB0 }, /* pad4 */
		0x15F90, /* unk8 */
		0x12C, /* unkC */
		{ 0x00, 0x14 }, /* padE */
		0x14, /* unk10 */
		0x14, /* unk12 */
		0x1388, /* unk14 */
		0x10, /* unk16 */
		0x00, /* pad17 */
		D_801482B0_157260, /* unk18 */
		0x60, /* unk1C */
		0x0, /* unk20 */
		0x64, /* unk22 */
		0x78, /* unk24 */
		0x0, /* unk26 */
		0x0, /* unk28 */
		0x0, /* unk2C */
		0x0, /* unk2E */
		0x0, /* unk30 */
		0x4E20, /* unk32 */
		0x190, /* unk34 */
		0x1F4, /* unk36 */
		0x78, /* unk38 */
		0x7530, /* unk3A */
		0x7D0, /* unk3C */
		0x20, /* unk3E */
		0x400, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003A270_3AE70, /* unk44 */
		func_802DD9C8_25D108, /* unk48 */
		(void *)func_802DD9C8_25D108, /* unk4C */
		0xFF, /* unk50 */
		0xC8, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x40DA0001, /* unk54 */
		0x0, /* unk58 */
		0xFF, /* unk5A */
		0x00, /* pad5B */
		func_802DEC0C_25E34C, /* unk5C */
		{ 0x13, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* pad60 */
	},
	/* [0x1D] */
	{
		0xE016E10, /* unk0 */
		{ 0x0E, 0x02, 0x03, 0xB0 }, /* pad4 */
		0x15F90, /* unk8 */
		0x12C, /* unkC */
		{ 0x00, 0x14 }, /* padE */
		0x14, /* unk10 */
		0x14, /* unk12 */
		0x1388, /* unk14 */
		0x00, /* unk16 */
		0x00, /* pad17 */
		D_801482C0_157270, /* unk18 */
		0x60, /* unk1C */
		0xC8, /* unk20 */
		0xC8, /* unk22 */
		0x78, /* unk24 */
		0x0, /* unk26 */
		0x0, /* unk28 */
		0x0, /* unk2C */
		0x0, /* unk2E */
		0x0, /* unk30 */
		0x4E20, /* unk32 */
		0x190, /* unk34 */
		0x1F4, /* unk36 */
		0x78, /* unk38 */
		0x7530, /* unk3A */
		0x7D0, /* unk3C */
		0x20, /* unk3E */
		0x400, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003A2D0_3AED0, /* unk44 */
		func_802DDA98_25D1D8, /* unk48 */
		(void *)func_802DDA98_25D1D8, /* unk4C */
		0xFF, /* unk50 */
		0xC8, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x40DA0001, /* unk54 */
		0x0, /* unk58 */
		0xFF, /* unk5A */
		0x00, /* pad5B */
		func_802DECAC_25E3EC, /* unk5C */
		{ 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* pad60 */
	},
	/* [0x1E] */
	{
		0xE016EC0, /* unk0 */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x9C40, /* unk8 */
		0xC8, /* unkC */
		{ 0x00, 0x0A }, /* padE */
		0xA, /* unk10 */
		0xA, /* unk12 */
		0x3E8, /* unk14 */
		0x10, /* unk16 */
		0x00, /* pad17 */
		D_801482D0_157280, /* unk18 */
		0x0, /* unk1C */
		0x0, /* unk20 */
		0x0, /* unk22 */
		0x0, /* unk24 */
		0x0, /* unk26 */
		0x0, /* unk28 */
		0x0, /* unk2C */
		0x0, /* unk2E */
		0x0, /* unk30 */
		0x3E8, /* unk32 */
		0x50, /* unk34 */
		0xFA, /* unk36 */
		0x82, /* unk38 */
		0x7530, /* unk3A */
		0x0, /* unk3C */
		0x20, /* unk3E */
		0x400, /* unk40 */
		0x40, /* unk42 */
		(void *)D_8003A330_3AF30, /* unk44 */
		func_802DDC88_25D3C8, /* unk48 */
		(void *)func_802DDC88_25D3C8, /* unk4C */
		0xFF, /* unk50 */
		0xC8, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x409A0001, /* unk54 */
		0x0, /* unk58 */
		0xFF, /* unk5A */
		0x00, /* pad5B */
		func_802DED4C_25E48C, /* unk5C */
		{ 0x13, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* pad60 */
	},
	/* [0x1F] */
	{
		0xE015F00, /* unk0 */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x1081, /* unk8 */
		0x41, /* unkC */
		{ 0x00, 0x0A }, /* padE */
		0xA, /* unk10 */
		0xA, /* unk12 */
		0xC8, /* unk14 */
		0x10, /* unk16 */
		0x00, /* pad17 */
		D_801482D0_157280, /* unk18 */
		0x0, /* unk1C */
		0x0, /* unk20 */
		0x0, /* unk22 */
		0x0, /* unk24 */
		0x0, /* unk26 */
		0x0, /* unk28 */
		0x0, /* unk2C */
		0x0, /* unk2E */
		0x0, /* unk30 */
		0x64, /* unk32 */
		0x50, /* unk34 */
		0xFA, /* unk36 */
		0x82, /* unk38 */
		0x1F4, /* unk3A */
		0x0, /* unk3C */
		0x20, /* unk3E */
		0x600, /* unk40 */
		0x400, /* unk42 */
		NULL, /* unk44 */
		func_802DDF50_25D690, /* unk48 */
		(void *)func_802DDF50_25D690, /* unk4C */
		0xFF, /* unk50 */
		0x02, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x441A0000, /* unk54 */
		0x33, /* unk58 */
		0xFF, /* unk5A */
		0x00, /* pad5B */
		func_802DEE40_25E580, /* unk5C */
		{ 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* pad60 */
	},
	/* [0x20] */
	{
		0x503CE20, /* unk0 */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x384, /* unk8 */
		0x1E, /* unkC */
		{ 0x00, 0x00 }, /* padE */
		0x0, /* unk10 */
		0x0, /* unk12 */
		0x19, /* unk14 */
		0x00, /* unk16 */
		0x00, /* pad17 */
		D_80147F54_156F04, /* unk18 */
		0x0, /* unk1C */
		0x0, /* unk20 */
		0x0, /* unk22 */
		0x0, /* unk24 */
		0x0, /* unk26 */
		0x0, /* unk28 */
		0x0, /* unk2C */
		0x0, /* unk2E */
		0x0, /* unk30 */
		0x12C, /* unk32 */
		0x1E, /* unk34 */
		0x28, /* unk36 */
		0x1E, /* unk38 */
		0xF, /* unk3A */
		0x800, /* unk3C */
		0x8, /* unk3E */
		0x0, /* unk40 */
		0x800, /* unk42 */
		NULL, /* unk44 */
		func_8008E23C_9D1EC, /* unk48 */
		(void *)func_800873A8_96358, /* unk4C */
		0xFF, /* unk50 */
		0x50, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x19443A, /* unk54 */
		0x0, /* unk58 */
		0xFF, /* unk5A */
		0x00, /* pad5B */
		func_80089C40_98BF0, /* unk5C */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* pad60 */
	},
	/* [0x21] */
	/* Mod: "Desert Queen", built from type 0x0B */
	{
		0xB04A728, /* unk0 */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0xF42, /* unk8 */
		0x3E, /* unkC */
		{ 0x00, 0x32 }, /* padE */
		0x0, /* unk10 */
		0xA, /* unk12 */
		0x3E8, /* unk14 */
		0x00, /* unk16 */
		0x00, /* pad17 */
		NULL, /* unk18 */
		0x3D, /* unk1C */
		0x0, /* unk20 */
		0xFFC2, /* unk22 */
		0x7A, /* unk24 */
		0x0, /* unk26 */
		0xD, /* unk28 */
		0x0, /* unk2C */
		0x2A, /* unk2E */
		0x69, /* unk30 */
		0x7D00, /* unk32 */
		0x3C, /* unk34 */
		0x3C, /* unk36 */
		0x81, /* unk38 */
		0x190, /* unk3A */
		0xC00, /* unk3C */
		0x12, /* unk3E */
		0xC0, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003AD80_3B980, /* unk44 */
		func_802D803C_25777C, /* unk48 */
		(void *)func_800800DC_8F08C, /* unk4C */
		0x1, /* unk50 */
		0xC8, /* unk51 */
		0x96, /* unk52 */
		0x00, /* unk53 */
		0x2A043E, /* unk54 */
		0x3C, /* unk58 */
		0x01, /* unk5A */
		0x00, /* pad5B */
		func_802D86D8_257E18, /* unk5C */
		{ 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* pad60 */
	},
	/* [0x22] */
	{
		0x0, /* unk0 */
		{ 0x00, 0x00, 0x00, 0x00 }, /* pad4 */
		0x0, /* unk8 */
		0x0, /* unkC */
		{ 0x00, 0x00 }, /* padE */
		0x0, /* unk10 */
		0x0, /* unk12 */
		0x0, /* unk14 */
		0x00, /* unk16 */
		0x00, /* pad17 */
		0, /* unk18 */
		0x0, /* unk1C */
		0x0, /* unk20 */
		0x0, /* unk22 */
		0x0, /* unk24 */
		0x0, /* unk26 */
		0x0, /* unk28 */
		0x0, /* unk2C */
		0x0, /* unk2E */
		0x0, /* unk30 */
		0x0, /* unk32 */
		0x0, /* unk34 */
		0x0, /* unk36 */
		0x0, /* unk38 */
		0x0, /* unk3A */
		0x0, /* unk3C */
		0x0, /* unk3E */
		0x0, /* unk40 */
		0x0, /* unk42 */
		NULL, /* unk44 */
		NULL, /* unk48 */
		NULL, /* unk4C */
		0x00, /* unk50 */
		0x00, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x0, /* unk54 */
		0x0, /* unk58 */
		0x00, /* unk5A */
		0x00, /* pad5B */
		NULL, /* unk5C */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* pad60 */
	},
	/* [0x23] */
	/* Mod: "Rocket Scorpion", built from type 0x0B */
	{
		0xB04A728, /* unk0 */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x3D09, /* unk8 */
		0x7D, /* unkC */
		{ 0x00, 0x32 }, /* padE */
		0x0, /* unk10 */
		0xA, /* unk12 */
		0x2BC, /* unk14 */
		0x00, /* unk16 */
		0x00, /* pad17 */
		NULL, /* unk18 */
		0x2F, /* unk1C */
		0x0, /* unk20 */
		0xFF83, /* unk22 */
		0xF5, /* unk24 */
		0x0, /* unk26 */
		0x48, /* unk28 */
		0x0, /* unk2C */
		0x55, /* unk2E */
		0xD2, /* unk30 */
		0x7D00, /* unk32 */
		0x79, /* unk34 */
		0x79, /* unk36 */
		0x102, /* unk38 */
		0xC8, /* unk3A */
		0xC00, /* unk3C */
		0x12, /* unk3E */
		0x100, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003AD80_3B980, /* unk44 */
		func_802D803C_25777C, /* unk48 */
		(void *)func_800800DC_8F08C, /* unk4C */
		0x06, /* unk50 */
		0xC8, /* unk51 */
		0x96, /* unk52 */
		0x00, /* unk53 */
		0x2A043E, /* unk54 */
		0x78, /* unk58 */
		0x01, /* unk5A */
		0x00, /* pad5B */
		func_802D86D8_257E18, /* unk5C */
		{ 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* pad60 */
	},
	/* [0x24] */
	{
		0xB04AC80, /* unk0 */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x57E4, /* unk8 */
		0x96, /* unkC */
		{ 0x00, 0x00 }, /* padE */
		0x0, /* unk10 */
		0x0, /* unk12 */
		0xC8, /* unk14 */
		0x00, /* unk16 */
		0x00, /* pad17 */
		D_80148194_157144, /* unk18 */
		0x47, /* unk1C */
		0x0, /* unk20 */
		0x66, /* unk22 */
		0x0, /* unk24 */
		0x0, /* unk26 */
		0x0, /* unk28 */
		0x0, /* unk2C */
		0x0, /* unk2E */
		0x0, /* unk30 */
		0xC8, /* unk32 */
		0xA0, /* unk34 */
		0x3C, /* unk36 */
		0x7E, /* unk38 */
		0x898, /* unk3A */
		0x800, /* unk3C */
		0x0, /* unk3E */
		0x0, /* unk40 */
		0x0, /* unk42 */
		(void *)D_8003AEA0_3BAA0, /* unk44 */
		func_802DAEDC_25A61C, /* unk48 */
		(void *)func_800800DC_8F08C, /* unk4C */
		0xFF, /* unk50 */
		0x00, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x1A400C, /* unk54 */
		0x0, /* unk58 */
		0xFF, /* unk5A */
		0x00, /* pad5B */
		func_802DB6B0_25ADF0, /* unk5C */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* pad60 */
	},
	/* [0x25] */
	/* Mod: "Flame Scorpion", built from type 0x0C. Its behaviour fires slot 0 as a projectile, so slot 0 keeps the base
	 * rocket: fire breath (0x3D, range 1) aims a zero-length shot there and crashes. The huge laser starts fires. */
	{
		0xB04A840, /* unk0 */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x77A1, /* unk8 */
		0xAF, /* unkC */
		{ 0x00, 0x32 }, /* padE */
		0x1E, /* unk10 */
		0xA, /* unk12 */
		0x2BC, /* unk14 */
		0x00, /* unk16 */
		0x00, /* pad17 */
		NULL, /* unk18 */
		0x2F, /* unk1C */
		0xAA, /* unk20 */
		0x7, /* unk22 */
		0x186, /* unk24 */
		0x0, /* unk26 */
		0x10, /* unk28 */
		0x0, /* unk2C */
		0x12C, /* unk2E */
		0xFF9C, /* unk30 */
		0x7D00, /* unk32 */
		0x93, /* unk34 */
		0x93, /* unk36 */
		0x161, /* unk38 */
		0xFA, /* unk3A */
		0x800, /* unk3C */
		0x12, /* unk3E */
		0x100, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003AE30_3BA30, /* unk44 */
		func_802D83D0_257B10, /* unk48 */
		(void *)func_800800DC_8F08C, /* unk4C */
		0x07, /* unk50 */
		0x64, /* unk51 */
		0xFF, /* unk52 */
		0x00, /* unk53 */
		0x32063E, /* unk54 */
		0xA0, /* unk58 */
		0x01, /* unk5A */
		0x00, /* pad5B */
		func_802D9038_258778, /* unk5C */
		{ 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* pad60 */
	},
	/* [0x26] */
	{
		0x0, /* unk0 */
		{ 0x00, 0x00, 0x00, 0x00 }, /* pad4 */
		0x0, /* unk8 */
		0x0, /* unkC */
		{ 0x00, 0x00 }, /* padE */
		0x0, /* unk10 */
		0x0, /* unk12 */
		0x0, /* unk14 */
		0x00, /* unk16 */
		0x00, /* pad17 */
		0, /* unk18 */
		0x0, /* unk1C */
		0x0, /* unk20 */
		0x0, /* unk22 */
		0x0, /* unk24 */
		0x0, /* unk26 */
		0x0, /* unk28 */
		0x0, /* unk2C */
		0x0, /* unk2E */
		0x0, /* unk30 */
		0x0, /* unk32 */
		0x0, /* unk34 */
		0x0, /* unk36 */
		0x0, /* unk38 */
		0x0, /* unk3A */
		0x0, /* unk3C */
		0x0, /* unk3E */
		0x0, /* unk40 */
		0x0, /* unk42 */
		NULL, /* unk44 */
		NULL, /* unk48 */
		NULL, /* unk4C */
		0x00, /* unk50 */
		0x00, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x0, /* unk54 */
		0x0, /* unk58 */
		0x00, /* unk5A */
		0x00, /* pad5B */
		NULL, /* unk5C */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* pad60 */
	},
	/* [0x27] */
	/* Mod: "Baby Scorpion", built from type 0x0C */
	{
		0xB04A840, /* unk0 */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x2584, /* unk8 */
		0x62, /* unkC */
		{ 0x00, 0x32 }, /* padE */
		0x1E, /* unk10 */
		0xA, /* unk12 */
		0x96, /* unk14 */
		0x00, /* unk16 */
		0x00, /* pad17 */
		NULL, /* unk18 */
		0x2F, /* unk1C */
		0xAA, /* unk20 */
		0x7, /* unk22 */
		0x186, /* unk24 */
		0x0, /* unk26 */
		0x48, /* unk28 */
		0x0, /* unk2C */
		0x12C, /* unk2E */
		0xFF9C, /* unk30 */
		0x7D00, /* unk32 */
		0x52, /* unk34 */
		0x52, /* unk36 */
		0x161, /* unk38 */
		0x50, /* unk3A */
		0x800, /* unk3C */
		0x12, /* unk3E */
		0x200, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003AE30_3BA30, /* unk44 */
		func_802D83D0_257B10, /* unk48 */
		(void *)func_800800DC_8F08C, /* unk4C */
		0x07, /* unk50 */
		0x64, /* unk51 */
		0xFF, /* unk52 */
		0x00, /* unk53 */
		0x32063E, /* unk54 */
		0x5A, /* unk58 */
		0x01, /* unk5A */
		0x00, /* pad5B */
		func_802D9038_258778, /* unk5C */
		{ 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* pad60 */
	},
	/* [0x28] */
	/* Mod: "Hornet Queen", built from type 0x15 */
	{
		0xB04AAF8, /* unk0 */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0xC5C1, /* unk8 */
		0xE1, /* unkC */
		{ 0x00, 0x14 }, /* padE */
		0xA, /* unk10 */
		0x0, /* unk12 */
		0x3E8, /* unk14 */
		0x00, /* unk16 */
		0x00, /* pad17 */
		NULL, /* unk18 */
		0x54, /* unk1C */
		0x41, /* unk20 */
		0xFFDD, /* unk22 */
		0x8C, /* unk24 */
		0x0, /* unk26 */
		0x5D, /* unk28 */
		0x0, /* unk2C */
		0xFF8E, /* unk2E */
		0x64, /* unk30 */
		0xFA0, /* unk32 */
		0xF0, /* unk34 */
		0x1B3, /* unk36 */
		0x64, /* unk38 */
		0x190, /* unk3A */
		0x2000, /* unk3C */
		0x10, /* unk3E */
		0x200, /* unk40 */
		0x2BC, /* unk42 */
		(void *)D_8003B600_3C200, /* unk44 */
		func_802D9510_258C50, /* unk48 */
		(void *)func_802D998C_2590CC, /* unk4C */
		0xFF, /* unk50 */
		0x64, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x401A853D, /* unk54 */
		0x190, /* unk58 */
		0xFF, /* unk5A */
		0x00, /* pad5B */
		func_8008C0F8_9B0A8, /* unk5C */
		{ 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* pad60 */
	},
	/* [0x29] */
	/* Mod: "Wasp", built from type 0x15 */
	{
		0xB04AAF8, /* unk0 */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x21C9, /* unk8 */
		0x5D, /* unkC */
		{ 0x00, 0x14 }, /* padE */
		0xA, /* unk10 */
		0x0, /* unk12 */
		0x96, /* unk14 */
		0x00, /* unk16 */
		0x00, /* pad17 */
		NULL, /* unk18 */
		0x38, /* unk1C */
		0x41, /* unk20 */
		0xFFDD, /* unk22 */
		0x8C, /* unk24 */
		0x0, /* unk26 */
		0x0, /* unk28 */
		0x0, /* unk2C */
		0xFF8E, /* unk2E */
		0x64, /* unk30 */
		0xFA0, /* unk32 */
		0x64, /* unk34 */
		0xB5, /* unk36 */
		0x64, /* unk38 */
		0x50, /* unk3A */
		0x2000, /* unk3C */
		0x10, /* unk3E */
		0x500, /* unk40 */
		0x2BC, /* unk42 */
		(void *)D_8003B600_3C200, /* unk44 */
		func_802D9510_258C50, /* unk48 */
		(void *)func_802D998C_2590CC, /* unk4C */
		0xFF, /* unk50 */
		0x64, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x401A853D, /* unk54 */
		0x190, /* unk58 */
		0xFF, /* unk5A */
		0x00, /* pad5B */
		func_8008C0F8_9B0A8, /* unk5C */
		{ 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* pad60 */
	},
	/* [0x2A] */
	/* Mod: "Locust Swarmer", built from type 0x06 */
	{
		0xB04AA60, /* unk0 */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x15F9, /* unk8 */
		0x4B, /* unkC */
		{ 0x00, 0x14 }, /* padE */
		0xA, /* unk10 */
		0x0, /* unk12 */
		0x96, /* unk14 */
		0x00, /* unk16 */
		0x00, /* pad17 */
		NULL, /* unk18 */
		0x56, /* unk1C */
		0x0, /* unk20 */
		0xFFCE, /* unk22 */
		0x64, /* unk24 */
		0x0, /* unk26 */
		0x0, /* unk28 */
		0x0, /* unk2C */
		0x0, /* unk2E */
		0x0, /* unk30 */
		0xBB8, /* unk32 */
		0x32, /* unk34 */
		0x70, /* unk36 */
		0x3C, /* unk38 */
		0x50, /* unk3A */
		0x2000, /* unk3C */
		0x10, /* unk3E */
		0x300, /* unk40 */
		0x1F4, /* unk42 */
		(void *)D_8003B5E0_3C1E0, /* unk44 */
		func_802D6684_255DC4, /* unk48 */
		(void *)func_802D6824_255F64, /* unk4C */
		0xFF, /* unk50 */
		0x64, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x4018843D, /* unk54 */
		0x1C2, /* unk58 */
		0xFF, /* unk5A */
		0x00, /* pad5B */
		func_8008C0F8_9B0A8, /* unk5C */
		{ 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* pad60 */
	},
	/* [0x2B] */
	/* Mod: "Locust Brute", built from type 0x06 */
	{
		0xB04AA60, /* unk0 */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x57E4, /* unk8 */
		0x96, /* unkC */
		{ 0x00, 0x14 }, /* padE */
		0xA, /* unk10 */
		0x0, /* unk12 */
		0x3E8, /* unk14 */
		0x00, /* unk16 */
		0x00, /* pad17 */
		NULL, /* unk18 */
		0x22, /* unk1C */
		0x0, /* unk20 */
		0xFFCE, /* unk22 */
		0x64, /* unk24 */
		0x0, /* unk26 */
		0x0, /* unk28 */
		0x0, /* unk2C */
		0x0, /* unk2E */
		0x0, /* unk30 */
		0xBB8, /* unk32 */
		0x64, /* unk34 */
		0xE1, /* unk36 */
		0x3C, /* unk38 */
		0x140, /* unk3A */
		0x2000, /* unk3C */
		0x10, /* unk3E */
		0x200, /* unk40 */
		0x1F4, /* unk42 */
		(void *)D_8003B5E0_3C1E0, /* unk44 */
		func_802D6684_255DC4, /* unk48 */
		(void *)func_802D6824_255F64, /* unk4C */
		0xFF, /* unk50 */
		0x64, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x4018843D, /* unk54 */
		0x1C2, /* unk58 */
		0xFF, /* unk5A */
		0x00, /* pad5B */
		func_8008C0F8_9B0A8, /* unk5C */
		{ 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* pad60 */
	},
	/* [0x2C] */
	/* Mod: "Spyder Queen", built from type 0x04 */
	{
		0xB04A6D0, /* unk0 */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x6684, /* unk8 */
		0xA2, /* unkC */
		{ 0x00, 0x14 }, /* padE */
		0x0, /* unk10 */
		0x0, /* unk12 */
		0x2BC, /* unk14 */
		0x00, /* unk16 */
		0x00, /* pad17 */
		NULL, /* unk18 */
		0x3B, /* unk1C */
		0x0, /* unk20 */
		0x0, /* unk22 */
		0x0, /* unk24 */
		0x0, /* unk26 */
		0x0, /* unk28 */
		0x0, /* unk2C */
		0x0, /* unk2E */
		0x0, /* unk30 */
		0x5DC, /* unk32 */
		0x82, /* unk34 */
		0x13C, /* unk36 */
		0x54, /* unk38 */
		0xA0, /* unk3A */
		0x800, /* unk3C */
		0xC, /* unk3E */
		0x90, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003A560_3B160, /* unk44 */
		func_800920C0_A1070, /* unk48 */
		(void *)func_80091E70_A0E20, /* unk4C */
		0x01, /* unk50 */
		0x64, /* unk51 */
		0x64, /* unk52 */
		0x00, /* unk53 */
		0x30003E, /* unk54 */
		0x41, /* unk58 */
		0xFF, /* unk5A */
		0x00, /* pad5B */
		func_8008B190_9A140, /* unk5C */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* pad60 */
	},
	/* [0x2D] */
	/* Mod: "Bomb Spyder", built from type 0x04 with the burrowing Burrower's body (type 0x08), which has no joints */
	{
		0xB04AD60, /* unk0 */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x2710, /* unk8 */
		0x64, /* unkC */
		{ 0x00, 0x14 }, /* padE */
		0x0, /* unk10 */
		0x0, /* unk12 */
		0xC8, /* unk14 */
		0x00, /* unk16 */
		0x00, /* pad17 */
		NULL, /* unk18 */
		0x47, /* unk1C */
		0x0, /* unk20 */
		0x0, /* unk22 */
		0x0, /* unk24 */
		0x0, /* unk26 */
		0x0, /* unk28 */
		0x0, /* unk2C */
		0x0, /* unk2E */
		0x0, /* unk30 */
		0x5DC, /* unk32 */
		0x50, /* unk34 */
		0x104, /* unk36 */
		0x54, /* unk38 */
		0x4A, /* unk3A */
		0x800, /* unk3C */
		0xC, /* unk3E */
		0xC0, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003A560_3B160, /* unk44 */
		func_800920C0_A1070, /* unk48 */
		(void *)func_80091E70_A0E20, /* unk4C */
		0x2, /* unk50 */
		0x64, /* unk51 */
		0x46, /* unk52 */
		0x00, /* unk53 */
		0x10003E, /* unk54 */
		0x50, /* unk58 */
		0xFF, /* unk5A */
		0x00, /* pad5B */
		func_8008B190_9A140, /* unk5C */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* pad60 */
	},
	/* [0x2E] */
	/* Mod: "Scout Captain", built from type 0x03 */
	{
		0xB04A618, /* unk0 */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x7E90, /* unk8 */
		0xB4, /* unkC */
		{ 0x00, 0x0A }, /* padE */
		0x0, /* unk10 */
		0x0, /* unk12 */
		0x258, /* unk14 */
		0x00, /* unk16 */
		0x00, /* pad17 */
		NULL, /* unk18 */
		0x5D, /* unk1C */
		0x0, /* unk20 */
		0xFFB5, /* unk22 */
		0xFFD8, /* unk24 */
		0x0, /* unk26 */
		0, /* unk28 */
		0x0, /* unk2C */
		0x0, /* unk2E */
		0x0, /* unk30 */
		0x578, /* unk32 */
		0xD6, /* unk34 */
		0x1DE, /* unk36 */
		0x64, /* unk38 */
		0x70, /* unk3A */
		0x2000, /* unk3C */
		0x8, /* unk3E */
		0x280, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003A7E0_3B3E0, /* unk44 */
		func_8008F9E4_9E994, /* unk48 */
		(void *)func_8008F818_9E7C8, /* unk4C */
		0xFF, /* unk50 */
		0x64, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x18803D, /* unk54 */
		0x1F4, /* unk58 */
		0xFF, /* unk5A */
		0x00, /* pad5B */
		OnDeathHandlerScout, /* unk5C */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* pad60 */
	},
	/* [0x2F] */
	/* Mod: "Stinger", built from type 0x03 */
	{
		0xB04A618, /* unk0 */
		{ 0x05, 0x00, 0x00, 0x00 }, /* pad4 */
		0x15F9, /* unk8 */
		0x4B, /* unkC */
		{ 0x00, 0x0A }, /* padE */
		0x0, /* unk10 */
		0x0, /* unk12 */
		0xC8, /* unk14 */
		0x00, /* unk16 */
		0x00, /* pad17 */
		NULL, /* unk18 */
		0xD, /* unk1C */
		0x0, /* unk20 */
		0xFFB5, /* unk22 */
		0xFFD8, /* unk24 */
		0x0, /* unk26 */
		0x0, /* unk28 */
		0x0, /* unk2C */
		0x0, /* unk2E */
		0x0, /* unk30 */
		0x578, /* unk32 */
		0x59, /* unk34 */
		0xC7, /* unk36 */
		0x64, /* unk38 */
		0x18, /* unk3A */
		0x2000, /* unk3C */
		0x8, /* unk3E */
		0x700, /* unk40 */
		0x200, /* unk42 */
		(void *)D_8003A7E0_3B3E0, /* unk44 */
		func_8008F9E4_9E994, /* unk48 */
		(void *)func_8008F818_9E7C8, /* unk4C */
		0xFF, /* unk50 */
		0x64, /* unk51 */
		0x00, /* unk52 */
		0x00, /* unk53 */
		0x18803D, /* unk54 */
		0x1F4, /* unk58 */
		0xFF, /* unk5A */
		0x00, /* pad5B */
		OnDeathHandlerScout, /* unk5C */
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, /* pad60 */
	},
};
