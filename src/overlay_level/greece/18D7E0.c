#include <ultra64.h>
#include "common.h"
#include "core/linker_symbols.h"
#include "overlay_gameplay/outside/linker_symbols.h"
#include "core/17EE0.h"
#include "overlay_gameplay/outside/108BF0.h"
#include "overlay_gameplay/outside/1312D0.h"
#include "overlay_gameplay/outside/884C0.h"
#include "overlay_gameplay/outside/AAA70.h"
#include "overlay_gameplay/outside/BF9C0.h"
#include "overlay_gameplay/outside/buildings.h"
#include "overlay_gameplay/outside/CFE30.h"
#include "overlay_gameplay/outside/FEC70.h"
#include "overlay_gameplay/outside/missions.h"
#include "overlay_gameplay/outside/B8290_tail.h"
#include "overlay_gameplay/outside/B8290.h"
#include "overlay_gameplay/outside/B49C0.h"
#include "overlay_gameplay/outside/B2CB0.h"
#include "overlay_gameplay/outside/9BFF0.h"
#include "overlay_gameplay/outside/148000.h"
#include "overlay_gameplay/outside/145D70.h"
#include "overlay_gameplay/outside/1416E0.h"
#include "core/loader.h"
#include "core/53F0.h"
#include "core/12C80.h"
#include "core/1050.h"
#include "overlay_level/greece/18D7E0.h"

// demo's controller playback data
s32 D_802DD170[] = {
	0x00000000,
	0x00FA0C00,
	0x00040000,
	0x00120000,
};

u32 D_802DD180_195C90[] = {
	0x001B0000, 0x00210000, 0x00230000, 0x00060C00,
	0x00270000, 0x00060C00, 0x002B0000, 0x00010C00,
	0x002D0000, 0x002E0000, 0x00020C00, 0x00320000,
	0x00060C00, 0x00330000, 0x00340000, 0x00030C00,
	0x00350000, 0x00360000, 0x00370000, 0x00020C00,
	0x00380000, 0x00020C00, 0x00390000, 0x003A0000,
	0x00020C00, 0x003B0000, 0x00040C00, 0x033B0000,
	0x063B0000, 0x093B0000, 0x0E3B0000, 0x183B0000,
	0x1B3B0000, 0x00020C00, 0x1F3B0000, 0x223B0000,
	0x273B0000, 0x2B3B0000, 0x00010C00, 0x2C390000,
	0x2D390000, 0x00010C00, 0x2F390000, 0x001C0C00,
	0x2E390000, 0x293A0000, 0x243B0000, 0x1F3C0000,
	0x00030C00, 0x183E0000, 0x000B0C00, 0x173E0000,
	0x153E0000, 0x1F480000, 0x153E0000, 0x00020C00,
	0x143E0000, 0x053E0000, 0x003E0000, 0x00020C00,
	0xF83E0000, 0xEE3E0000, 0xDA480000, 0xDB3D0000,
	0xD93C0000, 0xD7380000, 0xD6380000, 0x00050C00,
	0xD7380000, 0xD7390000, 0xDE3B0000, 0xEF3B0000,
	0xFA3E0000, 0xFF3E0000, 0x003E0000, 0x00020C00,
	0x073E0000, 0x123E0000, 0x133E0000, 0x00030C00,
	0x123E0000, 0x0F3E0000, 0x134A0000, 0x06400000,
	0x02400000, 0x00410000, 0x00420000, 0x00070C00,
	0x003B0000, 0x00000010, 0xFF000010, 0x000C0C00,
	0xFF010010, 0xF9180010, 0xEB430010, 0xEB420010,
	0x00010C00, 0xF0230010, 0xFC0F0010, 0xFC0F2010,
	0xFB0F2010, 0xF80E2010, 0xF3052010, 0xED002010,
	0xE1F92010, 0xD9F32010, 0xD9EB2010, 0xE0DF2010,
	0xEAE32010, 0xF4E62010, 0xFEE62010, 0xFEE42010,
	0xFED92010, 0xFDD82010, 0xF8D82010, 0xF9DC2010,
	0x09DD2010, 0x16DD2010, 0x21DC2010, 0x22DC2010,
	0x23E32010, 0x1EFD2010, 0x11052010, 0x0B082010,
	0x0A0B2010, 0x0A102010, 0x0B192010, 0x1D1E2010,
	0x251F2010, 0x00030C00, 0x25232010, 0x23272010,
	0x1E2B2010, 0x022D2010, 0x002B2010, 0xFB1F2010,
	0xF4142010, 0xF40C2010, 0xF4042010, 0xF2012010,
	0xF1012010, 0xF0002010, 0x00010C00, 0xF0FF2010,
	0xF2FB2010, 0xF4F90010, 0xF9FA0010, 0xFDFE0010,
	0xFEFF0010, 0xFF000011, 0xFFFF0011, 0x00020C00,
	0xFFFF0010, 0x00190C00, 0xFFFF0000, 0x00000000,
	0x00020C00, 0x000F0000, 0x002F0000, 0x003C0000,
	0x00050C00, 0x063C0000, 0x00090C00, 0x173C0000,
	0x1F3C0000, 0x1E3C0000, 0x113C0000, 0x073E0000,
	0x053E0000, 0x00020C00, 0x003E0000, 0x003F0000,
	0x000A0C00, 0x003F0004, 0x000C0C00, 0x002E0004,
	0x00000004, 0x00000000, 0x000F0C00, 0x00008000,
	0x000B0C00, 0x01028000, 0x00008000, 0x00010C00,
	0xEC008000, 0xD9008000, 0x00010C00, 0xD3008000,
	0x00090C00, 0xD5008000, 0x00008000, 0x00010C00,
};

u32 D_802DD480_195F90[] = {
	0x22008000,
	0x3B008000,
	0x00040C00,
	0x1E008000,
};

u32 D_802DD490_195FA0[] = {
	0x00008000, 0xFE008000, 0xE5008000, 0xD4008000,
	0xCB008000, 0xCC008000, 0x00010C00, 0xDB028000,
	0x00008000, 0x1F008000, 0x38008000, 0x3A008000,
	0x00040C00, 0x3B008000, 0x3C008000, 0x3E008000,
	0x00020C00, 0x3E00C000, 0x4801C000, 0x3E00C000,
	0x00140C00, 0x3E008000, 0x000D0C00, 0x3E000000,
	0x48010000, 0x00010C00, 0x3E000000, 0x00070C00,
};

u32 D_802DD500_196010[] = {
	0x3E008000,
	0x00040C00,
	0x3E000000,
	0x00040C00,
};

u32 D_802DD510_196020[] = {
	0x38008000,
	0x24008000,
	0x01058000,
	0x00018000,
};

u32 D_802DD520_196030[] = {
	0xF5038000, 0xCF048000, 0xCE048000, 0x00010C00,
	0xCD048000, 0xCC040000, 0xC9000000, 0xC8000000,
	0x00080C00, 0xC8008000, 0x00020C00, 0xC8000000,
	0x00060C00, 0xC8008000, 0x00090C00, 0xC9008000,
	0x00040C00, 0xD6028000, 0x00000000, 0x00020C00,
	0x00008000, 0x12008000, 0x21008000, 0x3A008000,
	0x3A000000, 0x000A0C00, 0x2D010000, 0x00010000,
	0x00000000, 0x00060C00, 0x00008000, 0x00020C00,
	0x06000000, 0x28090000, 0x1E000000, 0x00000000,
	0x00008000, 0x00020C00, 0x00000000, 0x00010C00,
	0x00008000, 0x00030C00, 0x00000000, 0x00030C00,
	0x00008000, 0x00020C00, 0x00000000, 0x00030C00,
	0xF7000000, 0xE6000000, 0xD5000000, 0x00010C00,
	0xF4000000, 0x00000000, 0xE3000000, 0xD3000000,
	0xCB000000, 0xCA000000, 0x00010C00, 0xD8004000,
	0x00004000, 0x00030C00, 0x00000000, 0x00040C00,
	0x00004000, 0x00040C00, 0x00000000, 0x00030C00,
	0x00004000, 0x00020C00, 0x00000000, 0x00030C00,
	0x00000010, 0x00010010, 0x000E0C00, 0x00040010,
	0x000B0010, 0x000A2010, 0x00020C00, 0x05082010,
	0x0E082010, 0x0D082010, 0x14052010, 0x18042010,
	0x00050C00, 0x19032010, 0x00010C00, 0x1F002010,
	0x21002010, 0x21F92010, 0x21F52010, 0x21F42010,
	0x00040C00, 0xFE012010, 0xF7002010, 0xF1002010,
	0xED002010, 0xE6002010, 0x00010C00, 0xFF002010,
	0x01002010, 0x00010C00, 0xFD002010, 0xF5082010,
	0xF5142010, 0xEC1F2010, 0xE1252010, 0x00020C00,
	0xEB212010, 0x020D0010, 0x010D0010, 0x010C0010,
	0x010B0010, 0x00010C00, 0x010A0010, 0x01050000,
	0x00000000, 0x00100C00, 0x00008000, 0x000A0C00,
	0xF5008000, 0xD7018000, 0xCE028000, 0xCD028000,
	0x00020C00, 0xCD018000, 0x00010C00, 0xCC018000,
	0x00010C00, 0xCD018000, 0xCC018000, 0x00030C00,
	0xCC010000, 0x000A0C00, 0xD3010000, 0xE0010000,
	0xFD000000, 0x00000000, 0x00010C00, 0x00004000,
	0x001E0C00, 0xF7004000, 0xEA004000, 0xD7004000,
	0x00050C00, 0xDC004000, 0xF2004000, 0xF9004000,
	0xFE004000, 0x00004000, 0x00030C00, 0x00000000,
	0x00070C00, 0x00008000, 0x000E0C00, 0xFE038000,
	0x00008000, 0x00060C00, 0x00000000, 0x00060C00,
	0x25000000, 0x24000000, 0x00030C00, 0x21000000,
	0x00000000, 0x00060C00, 0xF9000000, 0xE9000000,
	0x00010C00, 0xF4000000, 0x00000000, 0x00010C00,
	0x00002000, 0x00080C00, 0x00000000, 0x00070C00,
	0x00004000, 0x00120C00, 0xEE004000, 0xC9004000,
	0xC8004000, 0x00080C00, 0xC8000000, 0x00010C00,
	0xCA000000, 0xD5000000, 0x00000000, 0x00050C00,
	0x00002000, 0x00030C00, 0xFC002000, 0xEB002000,
	0xE7002000, 0x00090C00, 0xF5002000, 0xFB000000,
	0xFF000000, 0x00040C00, 0xFF002000, 0x00050C00,
	0xFF000000, 0x00000000, 0x00020C00, 0x00008000,
	0x00090C00, 0x00000000, 0x00030C00, 0x00008000,
	0x00020C00, 0xE6008000, 0xD4008000, 0xCE008000,
	0xCA008000, 0xCA000000, 0x00040C00, 0xCB000000,
	0xE4000000, 0x00000000, 0x00060C00, 0x00008000,
	0x00020C00, 0x00000000, 0x00140C00, 0x00008000,
	0x00000000, 0x00040C00, 0x01000000, 0x1D000000,
	0x35000000, 0x3E000000, 0x000A0C00, 0x28000000,
	0x00000000, 0x000B0C00, 0x00008000, 0x00020C00,
	0x00000000, 0x00060C00, 0xE1000000, 0xC6000000,
	0x00050C00, 0xD9000000, 0x00004000, 0x00070C00,
	0x06004000, 0x25004000, 0x37004000, 0x3E004000,
	0x000B0C00, 0x3D004000, 0x24000000, 0x00002000,
	0x00070C00, 0x00006000, 0x08006000, 0x08002000,
	0x00002000, 0x00040C00, 0x00000000, 0x00030C00,
	0x00008000, 0x000B0C00, 0x00000000, 0x00040C00,
	0x00008000, 0x00070C00, 0x06008000, 0x26008000,
	0x00010C00, 0x26000000, 0x000C0C00, 0x2F000000,
	0x3B000000, 0x00060C00, 0x37000000, 0x00050C00,
	0x29000000, 0x01000000, 0x00000000, 0x00020C00,
	0x00008000, 0x00060C00, 0x00000000, 0xEA000000,
	0xD2000000, 0xCD000000, 0xCB000000, 0x00020C00,
	0xD8000000, 0x00000000, 0x00030C00, 0x1A000000,
	0x2F000000, 0x3D000000, 0x00080C00, 0x38000000,
	0x30002000, 0x2B002000, 0x17002000, 0x0F002000,
	0x00002000, 0x00006000, 0x00060C00, 0x00002000,
	0x00090C00, 0x00006000, 0x00020C00, 0x00002000,
	0x00130C00, 0x0000A000, 0x00050C00, 0x00002000,
	0x000E0C00, 0x15002000, 0x1F002000, 0x1D002000,
	0x00002000, 0x00070C00, 0x00002010, 0x00F32010,
	0x00CB2010, 0x00B52010, 0x00020C00, 0x04BB2010,
	0x0ED52010, 0x10E52010, 0x0FF02010, 0x00010C00,
	0x14F72010, 0x26FB2010, 0x25FB2010, 0xFF012010,
	0x00030C00, 0x00012010, 0x00060C00, 0xFF012010,
	0x00050C00, 0xFF010010, 0x00010010, 0x00010000,
	0x00000000, 0x00030C00, 0x00008000, 0x00020C00,
	0xEB008000, 0xCD008000, 0xCB008000, 0xCC008000,
	0x00050C00, 0xC2078000, 0xE1008000, 0x00008000,
	0x00070C00, 0x0E008000, 0x1D008000, 0x24008000,
	0x3D008000, 0x3E008000, 0x3D008000, 0x3E008000,
	0x00040C00, 0x3E00C000, 0x00080C00, 0x4801C000,
	0x3E00C000, 0x000A0C00, 0x3E008000, 0x1F008000,
	0x00008000, 0x00020C00, 0x22008000, 0x3D008000,
	0x00040C00, 0x2D008000, 0x0000A000, 0x00020C00,
	0x00002000, 0x00040C00, 0x00006000, 0x00070C00,
	0x00004000, 0x00050C00, 0x00000000, 0x00040C00,
	0x28000000, 0x3B000000, 0x00030C00, 0x3A000000,
	0x3A002000, 0x00020C00, 0x30002000, 0x00002000,
	0xF5002000, 0xDE000000, 0xD6000000, 0xCBFC0000,
	0x000E0C00, 0xCBFC4000, 0x00090C00, 0xCBFF6000,
	0xCB002000, 0x00020C00, 0xD3002000, 0x00002000,
	0x0000A000, 0x00220C00, 0x00008000, 0x00040C00,
	0x08008000, 0x24008000, 0x00010C00, 0x3E008000,
	0x000B0C00, 0x3E000000, 0x00040C00, 0x3E004000,
	0x00080C00, 0x2B004000, 0x00004000, 0x00080C00,
	0xED004000, 0xCC004000, 0xC7004000, 0x00010C00,
	0xC6004000, 0x000E0C00, 0xC6000000, 0x00050C00,
	0xD2000000, 0xF7000000, 0x00000000, 0x00090C00,
	0x00008000, 0x00040C00, 0x00000000, 0x00280C00,
};

s32 D_802DDBF0_196700 = 0x7FFFFFFF;

void (*greeceMissionEventTable[])(void) = {
	StartParenthosBridgeLoweringCutscene,
	StartPollsturaHouseFires,
	StartAmbulanceOnBridge,
	FailPollsturaHouseFires,
	func_802D56E8_18E1F8,
	StartBlackAdamDestroysBridgeCutscene,
	StartBlackAdamDestroysAirplanesCutscene,
	StartAirportTraining,
	func_802D5434_18DF44,
	EmptyMission,
	EmptyMission,
	EmptyMission,
	EmptyMission,
	EmptyMission,
	EmptyMission,
	EmptyMission,
	EmptyMission,
	EmptyMission,
	func_802D4E28_18D938,
	func_802D4F50_18DA60,
	NULL,
};

Unk8014DD50 D_802DDC48_196758[2] = {
	{ 0x0000, 0x0000, 0xFFD8, 0x0000, 0x0000, 0x0000, 0x01, 0x00, 0x0001 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x01, 0x00, 0x0003 }
};

Unk8014DD50 D_802DDC68_196778[2] = {
	{ 0x0000, 0x0034, 0x0000, 0x0000, 0x0000, 0x0000, 0x01, 0x00, 0x0001 },
	{ 0x0000, 0x0030, 0x0000, 0x0000, 0x0000, 0x0000, 0x01, 0x00, 0x0003 }
};

Unk8014DD50 *D_802DDC88_196798[2] = {
	D_802DDC48_196758, D_802DDC68_196778
};

Unk8014DD50 D_802DDC90_1967A0[2] = {
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0xDCD8, 0x00, 0x01, 0x0002 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00, 0x01, 0x0007 }
};

Unk8014DD50 D_802DDCB0_1967C0[2] = {
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x1F40, 0x00, 0x01, 0x0002 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00, 0x01, 0x0007 }
};

Unk8014DD50 *D_802DDCD0_1967E0[2] = {
	D_802DDC90_1967A0, D_802DDCB0_1967C0
};

s32 D_802DDCD8_1967E8 = 0x00000000;
s32 D_802DDCDC_1967EC = 0x00000000;
s32 D_802DDCE0_1967F0 = 0x0000E890;
s32 D_802DDCE4_1967F4 = 0x00010001;
s32 D_802DDCE8_1967F8 = 0x00000000;
s32 D_802DDCEC_1967FC = 0x00000000;

s32 D_802DDCF0_196800 = 0x00000000;
s32 D_802DDCF4_196804 = 0x00010006;

Unk8014DD50 D_802DDCF8_196808[] = {
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0xF060, 0x00, 0x01, 0x0007 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x2EE0, 0x00, 0x01, 0x0004 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00, 0x01, 0x0006 },
	{ 0x0000, 0x0000, 0x0000, 0x09DB, 0x0000, 0x0378, 0x00, 0x01, 0x0006 },
	{ 0x0000, 0x0000, 0x0000, 0x106D, 0x0000, 0x0654, 0x00, 0x01, 0x0004 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00, 0x01, 0x0008 },
	{ 0x0000, 0x0000, 0x0000, 0x07AE, 0x0000, 0x0000, 0x00, 0x01, 0x0006 },
	{ 0x0000, 0x0000, 0x0000, 0x140D, 0x0000, 0x0000, 0x00, 0x01, 0x0004 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00, 0x01, 0x0008 },
	{ 0x0000, 0x0000, 0x0000, 0x07E4, 0x0000, 0x0000, 0x00, 0x01, 0x0006 },
	{ 0x0000, 0x0000, 0x0000, 0xF889, 0x0000, 0xFD04, 0x00, 0x01, 0x0004 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00, 0x01, 0x0008 },
	{ 0x0000, 0x0000, 0x0000, 0x0407, 0x0000, 0x012F, 0x00, 0x01, 0x0004 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00, 0x01, 0x0006 },
	{ 0x0000, 0x0000, 0x0000, 0x0EB2, 0x0000, 0xE044, 0x00, 0x01, 0x0004 },
};

s32 D_802DDDE8_1968F8 = 0x00000000;
s32 D_802DDDEC_1968FC = 0x00000000;

s32 D_802DDDF0_196900 = 0x00000000;
s32 D_802DDDF4_196904 = 0x00010006;

Unk8014DD50 D_802DDDF8_196908[] = {
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00, 0x01, 0x0004 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00, 0x01, 0x0006 },
};

Unk8014DD50 *D_802DDE18_196928 = &D_802DDCF8_196808[6];
Unk8014DD50 *D_802DDE1C_19692C = &D_802DDCF8_196808[9];
Unk8014DD50 *D_802DDE20_196930 = &D_802DDCF8_196808[3];

Unk8014DD50 *D_802DDE24_196934 = &D_802DDCF8_196808[14];
Unk8014DD50 *D_802DDE28_196938 = D_802DDDF8_196908;
Unk8014DD50 *D_802DDE2C_19693C = &D_802DDCF8_196808[12];

Unk8014DD50 D_802DDE30_196940[] = {
	{ 0x0000, 0x0000, 0x0000, 0xF625, 0x0000, 0x02B0, 0x00, 0x01, 0x0006 },
	{ 0x0000, 0x0000, 0x0000, 0xEF93, 0x0000, 0x047A, 0x00, 0x01, 0x0004 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00, 0x01, 0x0008 },
	{ 0x0000, 0x0000, 0x0000, 0xF852, 0x0000, 0x0000, 0x00, 0x01, 0x0006 },
	{ 0x0000, 0x0000, 0x0000, 0xEBF3, 0x0000, 0x0000, 0x00, 0x01, 0x0004 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00, 0x01, 0x0008 },
	{ 0x0000, 0x0000, 0x0000, 0xF766, 0x0000, 0x0000, 0x00, 0x01, 0x0006 },
	{ 0x0000, 0x0000, 0x0000, 0x048D, 0x0000, 0xFF93, 0x00, 0x01, 0x0004 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00, 0x01, 0x0008 },
	{ 0x0000, 0x0000, 0x0000, 0xFBF9, 0x0000, 0x012F, 0x00, 0x01, 0x0004 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00, 0x01, 0x0006 },
	{ 0x0000, 0x0000, 0x0000, 0xF14E, 0x0000, 0xE044, 0x00, 0x01, 0x0004 },
};

s32 D_802DDEF0_196A00 = 0x00000000;
s32 D_802DDEF4_196A04 = 0x00000000;
s32 D_802DDEF8_196A08 = 0x00000000;
s32 D_802DDEFC_196A0C = 0x00010006;

Unk8014DD50 *D_802DDF00_196A10 = &D_802DDE30_196940[3];
Unk8014DD50 *D_802DDF04_196A14 = &D_802DDE30_196940[6];
Unk8014DD50 *D_802DDF08_196A18 = D_802DDE30_196940;

Unk8014DD50 *D_802DDF0C_196A1C = &D_802DDE30_196940[11];
Unk8014DD50 *D_802DDF10_196A20 = D_802DDDF8_196908;
Unk8014DD50 *D_802DDF14_196A24 = &D_802DDE30_196940[9];

Unk8014DD50 D_802DDF18_196A28[] = {
	{ 0x0000, 0x0000, 0x0000, 0x081B, 0x0000, 0x048D, 0x00, 0x01, 0x0006 },
	{ 0x0000, 0x0000, 0x0000, 0x1024, 0x0000, 0x1320, 0x00, 0x01, 0x0004 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00, 0x01, 0x0008 },
	{ 0x0000, 0x0000, 0x0000, 0x069D, 0x0000, 0x0000, 0x00, 0x01, 0x0006 },
	{ 0x0000, 0x0000, 0x0000, 0x10DA, 0x0000, 0x13A0, 0x00, 0x01, 0x0004 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00, 0x01, 0x0008 },
	{ 0x0000, 0x0000, 0x0000, 0x08D1, 0x0000, 0x0000, 0x00, 0x01, 0x0006 },
	{ 0x0000, 0x0000, 0x0000, 0xFA62, 0x0000, 0x0000, 0x00, 0x01, 0x0004 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00, 0x01, 0x0008 },
	{ 0x0000, 0x0000, 0x0000, 0x06A3, 0x0000, 0x101E, 0x00, 0x01, 0x0004 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00, 0x01, 0x0006 },
	{ 0x0000, 0x0000, 0x0000, 0x118A, 0x0000, 0xDE95, 0x00, 0x01, 0x0006 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00, 0x01, 0x0004 },
	{ 0x0000, 0x0000, 0x0000, 0xF5E7, 0x0000, 0xF136, 0x00, 0x01, 0x000F },
	{ 0x0000, 0x0000, 0x0000, 0x0CBA, 0xF0ED, 0x126A, 0x00, 0x01, 0x0006 },
	{ 0x0000, 0x0000, 0x0000, 0x0CBA, 0xF0ED, 0x126A, 0x00, 0x01, 0x0005 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00, 0x01, 0x000F },
};

Unk8014DD50 D_802DE028_196B38[] = {
	{ 0x0000, 0x0000, 0x0000, 0xF1B5, 0x0000, 0x0000, 0x00, 0x01, 0x000F },
	{ 0x0000, 0x0000, 0x0000, 0xEA2C, 0xB290, 0xECA9, 0x00, 0x01, 0x0006 },
	{ 0x0000, 0x0000, 0x0000, 0xEA2C, 0xB290, 0xECA9, 0x00, 0x01, 0x0005 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00, 0x01, 0x000F },
};

Unk8014DD50 D_802DE068_196B78[] = {
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00, 0x01, 0x000F },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0xF5FA, 0x00, 0x01, 0x0006 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0xF60C, 0x00, 0x01, 0x0005 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00, 0x01, 0x000F },
};

Unk8014DD50 *D_802DE0A8_196BB8 = &D_802DDF18_196A28[3];
Unk8014DD50 *D_802DE0AC_196BBC = &D_802DDF18_196A28[6];
Unk8014DD50 *D_802DE0B0_196BC0 = D_802DDF18_196A28;

Unk8014DD50 *D_802DE0B4_196BC4 = &D_802DDF18_196A28[11];
Unk8014DD50 *D_802DE0B8_196BC8 = D_802DDDF8_196908;
Unk8014DD50 *D_802DE0BC_196BCC = &D_802DDF18_196A28[9];

Unk8014DD50 *D_802DE0C0_196BD0 = D_802DE028_196B38;
Unk8014DD50 *D_802DE0C4_196BD4 = D_802DE068_196B78;
Unk8014DD50 *D_802DE0C8_196BD8 = &D_802DDF18_196A28[13];

Unk8014DD50 D_802DE0CC_196BDC[] = {
	{ 0x0000, 0x0000, 0x0000, 0xF7E5, 0x0000, 0x048D, 0x00, 0x01, 0x0006 },
	{ 0x0000, 0x0000, 0x0000, 0xEFDC, 0x0000, 0x1320, 0x00, 0x01, 0x0004 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00, 0x01, 0x0008 },
	{ 0x0000, 0x0000, 0x0000, 0xF963, 0x0000, 0x0000, 0x00, 0x01, 0x0006 },
	{ 0x0000, 0x0000, 0x0000, 0xEF26, 0x0000, 0x13A0, 0x00, 0x01, 0x0004 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00, 0x01, 0x0008 },
	{ 0x0000, 0x0000, 0x0000, 0xF72F, 0x0000, 0x0000, 0x00, 0x01, 0x0006 },
	{ 0x0000, 0x0000, 0x0000, 0x059E, 0x0000, 0x0000, 0x00, 0x01, 0x0004 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00, 0x01, 0x0008 },
	{ 0x0000, 0x0000, 0x0000, 0xFCAF, 0x0000, 0x080F, 0x00, 0x01, 0x0004 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00, 0x01, 0x0006 },
	{ 0x0000, 0x0000, 0x0000, 0xEE76, 0x0000, 0xDE95, 0x00, 0x01, 0x0004 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00, 0x01, 0x0006 },
	{ 0x0000, 0x0000, 0x0000, 0x08AC, 0x016C, 0xF136, 0x00, 0x01, 0x000F },
	{ 0x0000, 0x0000, 0x0000, 0xF1DA, 0x107F, 0x126A, 0x00, 0x01, 0x0006 },
	{ 0x0000, 0x0000, 0x0000, 0xF1DA, 0x107F, 0x126A, 0x00, 0x01, 0x0005 },
	{ 0x0000, 0x0000, 0x0000, 0xFE94, 0x016C, 0x0000, 0x00, 0x01, 0x000F },
};

Unk8014DD50 D_802DE1DC_196CEC[] = {
	{ 0x0000, 0x0000, 0x0000, 0x0CDF, 0x016C, 0x0000, 0x00, 0x01, 0x000F },
	{ 0x0000, 0x0000, 0x0000, 0x1468, 0x4EDC, 0xECA9, 0x00, 0x01, 0x0006 },
	{ 0x0000, 0x0000, 0x0000, 0x1468, 0x4EDC, 0xECA9, 0x00, 0x01, 0x0005 },
	{ 0x0000, 0x0000, 0x0000, 0xFE94, 0x016C, 0x0000, 0x00, 0x01, 0x000F },
};

Unk8014DD50 D_802DE21C_196D2C[] = {
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00, 0x01, 0x000F },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0xF5FA, 0x00, 0x01, 0x0006 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0xF60C, 0x00, 0x01, 0x0005 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00, 0x01, 0x000F },
};

Unk8014DD50 *D_802DE25C_196D6C = &D_802DE0CC_196BDC[3];
Unk8014DD50 *D_802DE260_196D70 = &D_802DE0CC_196BDC[6];
Unk8014DD50 *D_802DE264_196D74 = D_802DE0CC_196BDC;

Unk8014DD50 *D_802DE268_196D78 = &D_802DE0CC_196BDC[11];
Unk8014DD50 *D_802DE26C_196D7C = D_802DDDF8_196908;
Unk8014DD50 *D_802DE270_196D80 = &D_802DE0CC_196BDC[9];

Unk8014DD50 *D_802DE274_196D84 = D_802DE1DC_196CEC;
Unk8014DD50 *D_802DE278_196D88 = D_802DE21C_196D2C;
Unk8014DD50 *D_802DE27C_196D8C = &D_802DE0CC_196BDC[13];

u8 D_802DE280_196D90[] = {
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x4C,
	0x00, 0xE6, 0x05, 0xEC, 0x00, 0x01, 0x00, 0x06,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x3A,
	0x00, 0x00, 0x04, 0xA5, 0x00, 0x01, 0x00, 0x04,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0xCE,
	0x00, 0x00, 0xFF, 0x43, 0x00, 0x01, 0x00, 0x08,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x07, 0x62,
	0x00, 0x00, 0xFF, 0xA7, 0x00, 0x01, 0x00, 0x05,
};

Unk800311A0 D_802DE2C0_196DD0 = {0, 0x1E, 0x50};

// US func_802D4CD0_18D7E0 (src: GUESS, high)
void RunGreeceMissionFunction(s32 arg0, s32 arg1) {
	arg1 = arg0;

	if (arg0 < 0x14) {
		greeceMissionEventTable[arg0]();
		return;
	}

	switch (arg1) {
	case 0x14:
		PlayCutscene(BossCutsceneSetup, 4, 0); // boss fight cutscene/setup
		break;
	case 0x15:
		PlayCutscene(Alpha1LandingCutscene, 0, 1); // alpha 1 landing start of level cutscene
		break;
	case 0x16:
		PlayCutscene(ExecuteAtlantisRaisingCutscene, 5, 1); // Atlantis raising cutscene
		break;
	case 0x17:
		func_802D6F7C_18FA8C();
		break;
	case 0x18:
		func_802D7334_18FE44();
		break;
	case 0x19:
		func_802D7360_18FE70();
		break;
	case 0x45:
		func_802D6D20_18F830();
		break;
	case 0x44:
		IncrementObjective();
		break;
	default:
		osSyncPrintf("Unwritten Greece Function %d\n", arg0);
		break;
	}
}

// event/mission table offset 0x12
// called thru func "ParseMissionFile" - update level state when level/file loads
void func_802D4E28_18D938(void) {
	if (func_8000726C_7E6C(0x17) != 0) {
		func_800073B8_7FB8(0x17);
	}
	if (func_8000726C_7E6C(0x19) != 0) {
		func_800073B8_7FB8(0x19);
	}
	if (func_8000726C_7E6C(0x1A) != 0) {
		func_800073B8_7FB8(0x1A);
	}
	if (func_8000726C_7E6C(0xF) != 0) {
		buildingInstances[12].door2InteriorId = 0x77; // if airport training complete, the airport interior is a different empty room without Trainer
	}
	if (func_8000726C_7E6C(0xB) == 0) {
		EnqueueCallback(func_802D4ECC_18D9DC);
	}
}

// called by func above this one 
// per frame callback, loaded as soon as greece starts
void func_802D4ECC_18D9DC(void) {
	if (func_8000726C_7E6C(0xB) != 0) {
		DequeueCallback(func_802D4ECC_18D9DC);
	}

	// within 2 tiles of the first Nico truck, play daisy dialogue ("press C-down...") and dequeue this func
	if (IsPlayerWithinXTilesOf(-0x1A, -0x26, 2) != 0) {
		PlayDialogue(0x100);
		DequeueCallback(func_802D4ECC_18D9DC);
	}

	// if player gets in any other vehicle (like Grimly truck) dequeue this func; daisy dialogue will never play
	if (CurrentPlayerVehicle->typeIndex != VEHICLE_ADAM) {
		DequeueCallback(func_802D4ECC_18D9DC);
	}
}

// event/mission table offset 0x13
// called from func_80070440_7F3F0 if showdemotext = 1; leads to the demo's controller playback sequence used by func_80003064_3C64
void func_802D4F50_18DA60(void) {
	osViExtendVStart((s32) &D_802DD170);
}

// US func_802D4F74_18DA84 - airport training per frame callback
void ExecuteAirportTraining(void) {
	if (greeceAirportTrainingTimer < 0x3E8) {
		greeceAirportTrainingTimer += 1;
	}

	if ((D_8004DC58 != 7) && (D_8004DC58 != 6) && (D_8004DC58 != 5)) {
		if (CurrentPlayerVehicle->typeIndex == VEHICLE_GREECE_SAPWORTH_CAMEL) { // if player is in green plane, switch to case 7 - ends training missions immediately
			D_8004DC58 = 7;
			greeceAirportTrainingTimer = 0;
		} else if ((CurrentPlayerVehicle->typeIndex != VEHICLE_GREECE_SAPWORTH_TRAINER) && (greeceAirportTrainingTimer >= 0x1F5)) { // if player exits training plane, switch to case 7 (ends mission)
			D_8004DC58 = 7;
			greeceAirportTrainingTimer = 0;
			vehicleLockCategory[greeceTrainingVehicleIndex] = 2; // lock the training plane
		}
	}

	switch (D_8004DC58) {
	case 0:
		if (greeceAirportTrainingTimer == 1) {
			greeceTrainingVehicleIndex = CurrentPlayerVehicle - vehicleInstances;
		}
		if (greeceAirportTrainingTimer == 0x48) {
			PlayDialogue(0xE8); // "First, the takeoff..."
			buildingInstances[12].door2InteriorId = 0x77; // change hangar building to empty room without trainer
		}
		if (CurrentPlayerVehicle->flags & VEHICLE_FLAG_AIRBORNE) { // advance mission to case 1 when plane lifts off
			D_8004DC58 = 1;
			greeceAirportTrainingTimer = 0;
		}
		break;

	case 1:
		if (greeceAirportTrainingTimer == 0x14) {
			PlayDialogue(0xE9); // trainer dialogue
			D_8004DC58 = 2;
		}
		break;

	case 2:
		greeceAirportTrainingTimer = 0;
		if (!(CurrentPlayerVehicle->flags & VEHICLE_FLAG_AIRBORNE)) {
			D_8004DC58 = 8;
		}
		break;

	case 8:
		if (CurrentPlayerVehicle->flags & VEHICLE_FLAG_AIRBORNE) {
			D_8004DC58 = 2;
		}
		break;

	case 3:
		PlayDialogue(0xEA);
		D_8004DC58 = 2;
		break;

	case 4:
		if (greeceAirportTrainingTimer == 0x14) {
			D_8004DC58 = 7;
			greeceAirportTrainingTimer = 0;
		}
		break;

	case 5: // after targets have been destroyed, waiting for player to land
		if (greeceAirportTrainingTimer == 1) {
			vehicleLockCategory[greeceTrainingVehicleIndex] = 2; // lock the training plane
		}
		if (greeceAirportTrainingTimer == 0x14) {
			PlayDialogue(0xEB);
		}
		if (!(CurrentPlayerVehicle->flags & VEHICLE_FLAG_AIRBORNE)) { // after landing, move to case 6
			D_8004DC58 = 6;
			greeceAirportTrainingTimer = 0;
		}
		break;

	case 6: // move to case 7 (ending mission) after player exits training plane
		if (CurrentPlayerVehicle->typeIndex != VEHICLE_GREECE_SAPWORTH_TRAINER) {
			D_8004DC58 = 7;
			greeceAirportTrainingTimer = 0;
		}
		break;

	case 7:
		if (greeceAirportTrainingTimer == 0x14) {
			PlayDialogue(0xEC);
			DequeueCallback(ExecuteAirportTraining);
			func_800072CC_7ECC(0x1E);
			D_80159320 &= ~0x400000;
			greeceAirportTrainingTimer = 0;
		}
		break;
	}
}

// airport training called thru event/mission table offset 7
// US func_802D5290_18DDA0
void StartAirportTraining(void) {
	D_8004DC58 = 0;
	greeceAirportTrainingTimer = 0;
	EnqueueCallback(ExecuteAirportTraining);
}

// US func_802D52C4_18DDD4
s32 ExecuteParenthosBridgeLoweringCutscene(void) {
	D_80052554 -= 0x55;
	if (D_80052554 < 0x401) {
		D_80052554 = 0x400;
		func_800073B8_7FB8(0x2A);
		return 1;
	}
	return 0;
}

// called thru event/mission table offset 0
// US func_802D531C_18DE2C
void StartParenthosBridgeLoweringCutscene(void) {
	func_800072CC_7ECC(0x2A);
	D_80052554 = 0x38A4;
	PlayCutscene(ExecuteParenthosBridgeLoweringCutscene, 1, 1);
	PlayCutsceneMusic(1);
	D_801493E0 = 0;
}

// US func_802D536C_18DE7C
// mission per frame callback
void ExecutePollsturaHouseFires(void) {
	s16 temp_diff;
	s16 status;

	temp_diff = 0xBD - D_8004D1B9; // mission timer 3:09
	status = temp_diff;

	// timer only starts getting drawn at 3:00, technically several seconds after the mission starts
	if ((temp_diff < 0xB5) && (greecePollsturaFireTimer >= 0xA)) {
		func_8009BF64_AAF14((u16) temp_diff);
		status = temp_diff;
	}
	if (greecePollsturaFireTimer < 0xA) {
		greecePollsturaFireTimer += 1;
	}
	if ((status == 0) || (((s8) buildingInstances[55].hitPoints <= 0) && ((s8) buildingInstances[63].hitPoints <= 0) && ((s8) buildingInstances[57].hitPoints <= 0) && ((s8) buildingInstances[62].hitPoints <= 0))) {
		DequeueCallback(ExecutePollsturaHouseFires);
	}
}

// mission table offset 8 - end pollstura fire mission and update objective
void func_802D5434_18DF44(void) {
	DequeueCallback(ExecutePollsturaHouseFires);
	SetObjective(5);
}

// called thru event/mission table offset 1
// US func_802D5460_18DF70
void StartPollsturaHouseFires(void) {
	func_8011BF7C_12AF2C(0x37); // 4 house instances in Pollstura
	func_8011BF7C_12AF2C(0x3F);
	func_8011BF7C_12AF2C(0x39);
	func_8011BF7C_12AF2C(0x3E);
	greecePollsturaFireTimer = 0;
	EnqueueCallback(ExecutePollsturaHouseFires);
}

// called thru event/mission table offset 3
// US func_802D54AC_18DFBC
void FailPollsturaHouseFires(void) {
	if ((buildingInstances[55].packedFlags >> 0xC) & 0x10) {
		DestroyBuilding(0x37);
		AddToHumanKilledCount(3);
	}
	if ((buildingInstances[63].packedFlags >> 0xC) & 0x10) {
		DestroyBuilding(0x3F);
		AddToHumanKilledCount(3);
	}
	if ((buildingInstances[57].packedFlags >> 0xC) & 0x10) {
		DestroyBuilding(0x39);
		AddToHumanKilledCount(3);
	}
	if ((buildingInstances[62].packedFlags >> 0xC) & 0x10) {
		DestroyBuilding(0x3E);
		AddToHumanKilledCount(3);
	}
	DequeueCallback(ExecutePollsturaHouseFires);
	SetObjective(5);
}

// US func_802D5578_18E088
// Ambulance mission per frame callback
void ExecuteAmbulanceOnBridge(void) {
	// if ambulance is destroyed, mission ends immediately
	if (!(vehicleInstances[84].flags & 0x8000)) {
		DequeueCallback(ExecuteAmbulanceOnBridge);
	}
	// if ambulance reaches final goal spot near the artifact church, remove NPC vehicle flag
	if ((vehicleInstances[84].positionX < 0x1000) && (vehicleInstances[84].positionZ < -0x6B00)) {
		vehicleInstances[84].flags = (u16)(vehicleInstances[84].flags & ~VEHICLE_FLAG_PATH_GUIDED);
		DequeueCallback(ExecuteAmbulanceOnBridge);
	}
	greeceAmbulanceBridgeTimer = greeceAmbulanceBridgeTimer + 1;
	if (greeceAmbulanceBridgeTimer == 0x9C4 && currentObjective == 0xF) {
		IncrementObjective();
	}
}

// Mission table offset 2 - Start Ambulance/bridge attack event
// US func_802D562C_18E13C
void StartAmbulanceOnBridge(void) {
	SpawnBridgeDoodlebugs(); // spawns the 5 Doodlebugs that target the bridge
	greeceAmbulanceBridgeTimer = 0;
	EnqueueCallback(ExecuteAmbulanceOnBridge);
}

// ambulance mission failure per frame callback
void func_802D5660_18E170(void) {
	D_8014D182 += 1;
	D_80052554 -= D_8014D182 * 8;
	if (D_8014D182 >= 0x32) {
		func_800072CC_7ECC(0x29);
		func_800073B8_7FB8(0x2A);
		DequeueCallback(func_802D5660_18E170);
		SetObjective(0x10);
		func_80123AC4_132A74(&vehicleInstances[84]); // feed the Ambulance through the vehicle on-death handler
	}
}

//  ambulance mission failure- called thru table D_802DDBF4 offset 4
void func_802D56E8_18E1F8(void) {
	D_8014D182 = 0;
	func_800072CC_7ECC(0x2A);
	EnqueueCallback(func_802D5660_18E170);
}

// called thru table D_802DDBF4 offset 5
// US func_802D5720_18E230
void StartBlackAdamDestroysBridgeCutscene(void) {
	D_80157F94 = 0xFF;
	PlayCutscene(ExecuteBlackAdamDestroysBridgeCutscene, 6, 1);
	PlayCutsceneMusic(2);
}

// called thru table D_802DDBF4 offset 6
// US func_802D5760_18E270
void StartBlackAdamDestroysAirplanesCutscene(void) {
	D_80157F94 = 0xFF;
	PlayCutscene(ExecuteBlackAdamDestroysAirplanesCutscene, 7, 1);
	PlayCutsceneMusic(3);
}

// US func_802D57A0_18E2B0
s32 ExecuteAtlantisRaisingCutscene(void) {
	s32 i;
	u16 x;
	u16 z;
	s32 v;
	s32 row;

	D_80157F96 = 0;

	switch (D_80157F8C) {
	case 0:
		v = FindActiveBuildingAtTile(0x46, -0x25); // find the building at this map coordinate (Atlantis)
		D_80159DDF = v;
		osSyncPrintf("OffsetBuildingNumber %d\n", v & 0xFF);
		D_80159DE0 = 0;
		D_80159DE2 = 0;
		D_80159DE4 = 0;
		D_80157F8E = 0;
		D_80157F8C += 1; // move to case 1
		D_80157F84 = 400.0f;
		D_80157F88 = -2.0f;
		D_80157F78 = 400.0f;
		D_80157F7C = -2.0f;
		D_80157F80 = 300.0f;
		greeceAtlantisOffsetX = 0x4600;
		greeceAtlantisOffsetZ = -0x2500;
		PlayCutsceneMusic(4);
		break;

	case 1: // random water surface splashing
		x = func_800038E0_44E0();
		z = func_800038E0_44E0();
		v = func_800038E0_44E0();
		CreateWaterSplashEffect(((x % 0x4B0) + greeceAtlantisOffsetX - 0x320), ((z % 0x4B0) + greeceAtlantisOffsetZ - 0x320), ((v % 0x14) + 0xA), 0xE1, 0xFF, 0xFF, 0x96);
		x = func_800038E0_44E0();
		z = func_800038E0_44E0();
		v = func_800038E0_44E0();
		CreateWaterSplashEffect(((x % 0x4B0) + greeceAtlantisOffsetX - 0x320), ((z % 0x4B0) + greeceAtlantisOffsetZ - 0x320), ((v % 0x14) + 0xA), 0xE1, 0xFF, 0xFF, 0x96);
		x = func_800038E0_44E0();
		z = func_800038E0_44E0();
		v = func_800038E0_44E0();
		CreateWaterSplashEffect(((x % 0x4B0) + greeceAtlantisOffsetX - 0x320), ((z % 0x4B0) + greeceAtlantisOffsetZ - 0x320), ((v % 0x14) + 0xA), 0xE1, 0xFF, 0xFF, 0x96);
		if (D_80157F8E++ >= 0x1F) {
			D_80157F8E = 0;
			D_80157F8C += 1; // move to case 2
		}
		break;

	case 2: // water splashing + raising the ground tiles
		D_80159DE2 += 1;
		if (D_80157F8E < 0x4B) {
			x = func_800038E0_44E0();
			z = func_800038E0_44E0();
			v = func_800038E0_44E0();
			CreateWaterSplashEffect(((x % 0x640) + greeceAtlantisOffsetX - 0x3E8), ((z % 0x640) + greeceAtlantisOffsetZ - 0x3E8), ((v % 0x1E) + 0x14), 0xE1, 0xFF, 0xFF, 0x96);
			x = func_800038E0_44E0();
			z = func_800038E0_44E0();
			v = func_800038E0_44E0();
			CreateWaterSplashEffect(((x % 0x640) + greeceAtlantisOffsetX - 0x3E8), ((z % 0x640) + greeceAtlantisOffsetZ - 0x3E8), ((v % 0x1E) + 0x14), 0xE1, 0xFF, 0xFF, 0x96);
			x = func_800038E0_44E0();
			z = func_800038E0_44E0();
			v = func_800038E0_44E0();
			CreateWaterSplashEffect(((x % 0x640) + greeceAtlantisOffsetX - 0x3E8), ((z % 0x640) + greeceAtlantisOffsetZ - 0x3E8), ((v % 0x1E) + 0x14), 0xE1, 0xFF, 0xFF, 0x96);
		} else if (D_80157F8E < 0x55) {
			x = func_800038E0_44E0();
			z = func_800038E0_44E0();
			v = func_800038E0_44E0();
			CreateWaterSplashEffect(((x % 0x3E8) + greeceAtlantisOffsetX - 0x2F3), ((z % 0x3E8) + greeceAtlantisOffsetZ - 0x2F3), ((v % 0x1E) + 0xC8), 0x96, 0xC8, 0xFF, 0xC8);
			x = func_800038E0_44E0();
			z = func_800038E0_44E0();
			v = func_800038E0_44E0();
			CreateWaterSplashEffect(((x % 0x3E8) + greeceAtlantisOffsetX - 0x2F3), ((z % 0x3E8) + greeceAtlantisOffsetZ - 0x2F3), ((v % 0x1E) + 0xC8), 0x96, 0xC8, 0xFF, 0xC8);
			x = func_800038E0_44E0();
			z = func_800038E0_44E0();
			v = func_800038E0_44E0();
			CreateWaterSplashEffect(((x % 0x3E8) + greeceAtlantisOffsetX - 0x2F3), ((z % 0x3E8) + greeceAtlantisOffsetZ - 0x2F3), ((v % 0x1E) + 0xC8), 0x96, 0xC8, 0xFF, 0xC8);
			x = func_800038E0_44E0();
			z = func_800038E0_44E0();
			v = func_800038E0_44E0();
			CreateWaterSplashEffect(((x % 0x3E8) + greeceAtlantisOffsetX - 0x2F3), ((z % 0x3E8) + greeceAtlantisOffsetZ - 0x2F3), ((v % 0x1E) + 0xC8), 0x96, 0xC8, 0xFF, 0xC8);
			x = func_800038E0_44E0();
			z = func_800038E0_44E0();
			v = func_800038E0_44E0();
			CreateWaterSplashEffect(((x % 0x3E8) + greeceAtlantisOffsetX - 0x2F3), ((z % 0x3E8) + greeceAtlantisOffsetZ - 0x2F3), ((v % 0x1E) + 0xC8), 0x96, 0xC8, 0xFF, 0xC8);
			x = func_800038E0_44E0();
			z = func_800038E0_44E0();
			v = func_800038E0_44E0();
			CreateWaterSplashEffect(((x % 0x3E8) + greeceAtlantisOffsetX - 0x2F3), ((z % 0x3E8) + greeceAtlantisOffsetZ - 0x2F3), ((v % 0x1E) + 0xC8), 0x96, 0xC8, 0xFF, 0xC8);
		}

		if (D_80157F8E == 0x46) {
			for (i = 0x45; i != 0x48; i++) {
				terrainHeightmap[-41].cells[i].height += 4;
			}
		}

		if ((D_80157F8E & 7) == 7) {
			for (i = 0x43; i != 0x4A; i++) {
				for (row = -40; row < -34; row++) {
					terrainHeightmap[row].cells[i].height++;
				}
			}
		}

		D_8015273E = D_80157F8E & 7;
		if (D_80157F8E++ >= 0x65) {
			D_80157F8E = 0;
			D_80157F8C += 1; // move to case 3
		}
		break;

	case 3: // snap the building instance actual position up to new ground level
		buildingInstances[D_80159DDF].yCoord = GetTerrainHeightFixed(buildingInstances[D_80159DDF].xCoord, buildingInstances[D_80159DDF].zCoord) >> 8;
		D_80159DE2 = 0;
		D_8015273E = 0;
		D_80159DDF = 0xFF;
		return 1;

	default:
		break;
	}

	return 0;
}

// US func_802D64D0_18EFE0
s32 ExecuteBlackAdamDestroysBridgeCutscene(void) {
	u8 typeIndex;
	s32 alienId;

	D_80157F96 = 0;

	if (D_80157F94 != 0xFF) {
		typeIndex = alienInstances[D_80157F94].typeIndex;
		func_800800E4_8F094(D_80157F94);
		func_80080510_8F4C0((u8)D_80157F94);
		alienInstances[D_80157F94].facing = alienInstances[D_80157F94].direction;
		alienTypes[typeIndex].updateCallback(D_80157F94); // Black Adam's unk48 behavior/update function
	}

	switch (D_80157F8C) {
	case 0:
		D_80159DDF = FindActiveBuildingAtTile(0x4A, -7); // the bridge
		D_80159DE0 = 0;
		D_80159DE2 = 0;
		D_80159DE4 = 0;
		D_80157F8E = 0;
		D_80052554 = 0x400;

		// spawn the 2 TNT visuals on the bridge
		greeceTntExplosionA = func_800CDB40_DCAF0(0x4AF0, 0x3B6, -0x664);
		greeceTntExplosionB = func_800CDB40_DCAF0(0x4AFC, 0x3B6, -0x69C);

		D_80157F8C += 1;
		func_800072CC_7ECC(0x2A);

		// spawn Black Adam at coords offset from buildinginstance 0x61 (right half of the bridge)
		alienId = func_8007956C_8851C(0x12);
		alienInstances[alienId].positionX = buildingInstances[0x61].xCoord + 0x80;
		alienInstances[alienId].targetX = buildingInstances[0x61].xCoord + 0x600;
		alienInstances[alienId].flags |= ALIEN_FLAG_TARGET_PT;
		alienInstances[alienId].flags &= ~ALIEN_FLAG_PLAYER;
		alienInstances[alienId].unk24 = 2; // Black Adam running state
		alienInstances[alienId].positionZ = buildingInstances[0x61].zCoord;
		alienInstances[alienId].targetZ = buildingInstances[0x61].zCoord;

		ForceAddActiveObject(alienId);
		D_80157F94 = alienId;
		break;

	case 1:
		if (D_80157F8E++ >= 0xD8) { // timer for Black Adam running
			D_80157F8E = 0;
			D_80157F8C += 1;
		}
		break;

	// cases 2-4 the camera zoom changes before TNT explodes?
	case 2:
		func_800E35E0_F2590(0xA0);
		D_80157F8C += 1;
		break;

	case 3:
		func_800E35E0_F2590(0xFF);
		D_80157F8C += 1;
		break;

	case 4:
		func_800E35E0_F2590(0xA0);
		D_80157F8C += 1;
		break;

	case 5:
		// remove the two tnt graphics, make explosions
		func_800CDD7C_DCD2C(greeceTntExplosionA); 
		func_800CDD7C_DCD2C(greeceTntExplosionB);
		func_800DFBA8_EEB58(0x4AFC, 0x3A2, -0x680, 0xB4, 6);
		CreateBridgeExplosionChunks();

		CreateSpurtEffect(0x4AFC, 0x3A2, -0x680, 0x28, 0x32, 0x28, 0x32, 0xA, 0x19, 0xB4, 0x5A, 0x50, 0x2D, 0xFF);
		CreateSpurtEffect(0x4AFC, 0x3A2, -0x680, -0x28, 0x32, -0x28, 0x32, 0xA, 0x19, 0xB4, 0x5A, 0x50, 0x2D, 0xFF);

		func_800E35E0_F2590(0x50);
		D_80157F8C += 1;
		
	case 6:
		D_80052554 -= D_80157F8E * 8;
		if (D_80157F8E++ >= 0x33) {
			D_80157F8E = 0;
			D_80157F8C += 1;
		}
		break;

	case 7:
		if (D_80157F8E++ >= 2) {
			D_80157F8E = 0;
			D_80157F8C += 1;
		}
		break;

	case 8:
		// update objectives and remove black adam
		func_800072CC_7ECC(0x28);
		func_800073B8_7FB8(0x2A);
		D_80159DDF = 0xFF;
		RemoveAlien(D_80157F94);
		return 1;

	default:
		break;
	}

	return 0;
}

// US func_802D6904_18F414
// per frame callback
s32 ExecuteBlackAdamDestroysAirplanesCutscene(void) {
	s32 pad[2];
	s32 alienId;
	s16 *idPtr;
	s32 temp;
	
	D_80157F96 = 0;
	D_80157F76 = 0x12C;
	D_80157FAC = 0xE;
	D_80157FAE = 0xB;
	D_80157FB0 = -9;

	osSyncPrintf("(%d,%d)\n", D_80157F8C, D_80157F8E);

	if (D_80157F94 != 0xFF) {
		if (alienInstances[D_80157F94].typeIndex == ALIEN_NULL) {
			D_80157F94 = 0xFF;
		} else {
			func_800800E4_8F094(D_80157F94);
			func_80080510_8F4C0((u8)D_80157F94);
			
			alienInstances[D_80157F94].facing = alienInstances[D_80157F94].direction;
			alienTypes[alienInstances[D_80157F94].typeIndex].updateCallback(D_80157F94);
		}
	}

	idPtr = &D_80157F94;
	switch (D_80157F8C) {
	case 0:
		D_80157F8E = 0;
		D_80157F8C += 1;
		D_80157F84 = 200.0f;
		D_80157F88 = 0.0f;
		D_80157F78 = 400.0f;
		D_80157F7C = -2.0f;
		D_80157F80 = 100.0f;

		alienId = func_8007956C_8851C(0x12); // spawn Black Adam
		if (alienId != 0xFF) {
			alienInstances[alienId].positionX = 0x4C80; // spawn coords and target coords
			alienInstances[alienId].positionZ = -0x6780;
			alienInstances[alienId].targetX = 0x4C80;
			alienInstances[alienId].targetZ = -0x6380;
			alienInstances[alienId].flags &= ~(ALIEN_FLAG_PLAYER | ALIEN_FLAG_TARGET_PT | ALIEN_FLAG_TARGET_VEHICLE | ALIEN_FLAG_TARGET_OBJ);
			alienInstances[alienId].flags |= ALIEN_FLAG_TARGET_PT;
			alienInstances[alienId].unk24 = 2; // running state
			alienInstances[alienId].direction = 0x4000;
			alienInstances[alienId].desiredDirection = 0x4000;
			ForceAddActiveObject(alienId);
			D_80157F94 = alienId;
		}

		greeceTntExplosionA = func_800CDB40_DCAF0(alienInstances[D_80157F94].positionX, alienInstances[D_80157F94].positionY, alienInstances[D_80157F94].positionZ);
		break;

	case 1:
		temp = D_80157F8E++ >= 0x38;
		if (temp) {
			D_80157F8E = 0;
			D_80157F8C += 1;
		}
		break;

	case 2:
		func_800CDD7C_DCD2C(greeceTntExplosionA);
		func_800DFBA8_EEB58(0x4C7C, 0x350, -0x675C, 0xB4, 6);
		D_80157F8C += 1;
		/* Fall through to the timer phase. */
	case 3:
		temp = D_80157F8E++ >= 5;
		if (temp) {
			D_80157F8E = 0;
			D_80157F8C += 1;
		}
		break;

	case 4:
		func_80124B5C_133B0C(0x4C7C, 0x350, -0x675C, 0x2711, 0x300);
		D_80157F8C += 1;
		/* Fall through to the timer phase. */
	case 5:
		temp = D_80157F8E++ >= 0x29;
		if (temp) {
			D_80157F8E = 0;
			D_80157F8C += 1;
		}
		break;

	case 6:
		osSyncPrintf("transport up point %d,%d,%d\n", alienInstances[D_80157F94].positionX + 0x96, alienInstances[D_80157F94].positionY, alienInstances[D_80157F94].positionZ);
		func_80087AAC_96A5C((u8)D_80157F94);
		alienInstances[D_80157F94].unk2C = 0x14;
		D_80157F8C += 1;
	case 7:
		idPtr = &D_80157F94;
		temp = *idPtr;
		if (temp != 0xFF) {
			func_80087AFC_96AAC(temp);
		}

		temp = D_80157F8E++ >= 0x1F;
		if (temp) {
			D_80157F8E = 0;
			D_80157F8C += 1;
		}
		break;

	case 8:
		D_80159DDF = 0xFF;
		return 1;

	default:
		break;
	}

	return 0;
}

// case 0x45 through mission dispatcher.. level objectives ?
void func_802D6D20_18F830(void) {
	switch (currentObjective) {
	case 0:
		if (IsPlayerWithinXTilesOf(-0x25, -0x32, 1) != 0) {
			SetObjective(1);
		}
		break;

	case 1:
		if (func_801393A0_148350(7) != 0) {
			SetObjective(2);
		}
		break;

	case 2:
		if (IsPlayerWithinXTilesOf(-0x3E, -0x5C, 2) != 0) {
			SetObjective(3);
		}
		break;

	case 3:
		if (func_8000726C_7E6C(0xA) != 0) {
			SetObjective(4);
		}
		break;

	case 0x5:
		if (CurrentPlayerVehicle->typeIndex == VEHICLE_GREECE_PANZERKAMPFWAGEN) {
			SetObjective(6);
		}
		break;

	case 0x6:
		if (IsPlayerWithinXTilesOf(-0x61, 3, 3) != 0) {
			SetObjective(7);
		}
		break;

	case 0x7:
		if (IsPlayerWithinXTilesOf(-0x67, 0x10, 0x10) == 0) {
			SetObjective(8);
		}
		break;

	case 0x8:
		if (IsPlayerWithinXTilesOf(-0x21, 0x38, 2) != 0) {
			SetObjective(9);
		}
		break;

	case 0x9:
		if ((func_8000726C_7E6C(0x24) != 0) || (IsPlayerWithinXTilesOf(-0x4E, 0x61, 1) != 0)) {
			SetObjective(0xA);
		}
		break;

	case 0xA:
		if (func_8000726C_7E6C(0x14) != 0) {
			SetObjective(0xB);
		}
		break;

	case 0xB:
		if (IsPlayerWithinXTilesOf(0, 0x55, 2) != 0) {
			SetObjective(0xC);
		}
		break;

	case 0xC:
		if (func_8000726C_7E6C(0x30) != 0) {
			SetObjective(0xD);
		}
		break;

	case 0xD:
		if (func_8000726C_7E6C(0x1C) != 0) {
			SetObjective(0xE);
		}
		break;

	case 0xE:
		if (func_8000726C_7E6C(0x1E) != 0) {
			SetObjective(0xF);
		}
		break;

	case 4:
	case 0xF:
	case 0x10:
	default:
		break;
	}
}

// mission dispatcher case 0x17 - runs per frame thru func_80113CEC_122C9C when in Croc Tank
// vehicle type 0x8 is Croc Tank - visual updates for tank treads 
void func_802D6F7C_18FA8C(void)
{
	f32 sp5C;
	f32 sp58;
	f32 sp54;
	f32 sp50;
	f32 sp4C;
	f32 sp48;
	s32 temp_a1;
	f64 temp_f20;
	s32 i;

	Unk8013FDA8Entry *sp30;
	Unk8013FDA8Entry *sp2C;
	s16 temp_v0;
	sp5C = vehicleTypes[8].width >> 1;
	sp30 = (Unk8013FDA8Entry *)func_80011F90_12B90(D_9052A00);
	sp2C = (Unk8013FDA8Entry *)func_80011F90_12B90(D_9052AC0);

	sp58 = CurrentPlayerVehicle->realXPosition + ((((f32)sins(CurrentPlayerVehicle->facing)) / 32768.0) * sp5C);
	sp54 = CurrentPlayerVehicle->realZPosition - ((((f32)coss(CurrentPlayerVehicle->facing)) / 32768.0) * sp5C);
	sp48 = sqrtf(((D_8004DCAC - sp58) * (D_8004DCAC - sp58)) + ((sp54 - D_8004DCB0) * (sp54 - D_8004DCB0)));
	temp_v0 = Atan2s(sp58 - D_8004DCAC, sp54 - D_8004DCB0) - CurrentPlayerVehicle->facing;
	temp_a1 =
		((f32)(-(
				   (f32)coss((u16)temp_v0) / 32768.0) *
			   -sp48) *
		 21.0f);
	D_8004DCAC = sp58;
	D_8004DCB0 = sp54;
	for (i = 0xC; i--;)
	{
		sp30[i].unk8.unk0 += temp_a1;
	}
	temp_a1 = ((sp30[1].unk8.unk0) >> 0xC) << 0xC;
	for (i = 0xC; i--;)
	{
		sp30[i].unk8.unk0 -= temp_a1;
	}

	sp50 = CurrentPlayerVehicle->realXPosition - ((((f32)sins(CurrentPlayerVehicle->facing)) / 32768.0) * sp5C);
	sp4C = CurrentPlayerVehicle->realZPosition + ((((f32)coss(CurrentPlayerVehicle->facing)) / 32768.0) * sp5C);
	sp48 = sqrtf(((D_8004DCB4 - sp50) * (D_8004DCB4 - sp50)) + ((sp4C - D_8004DCB8) * (sp4C - D_8004DCB8)));
	temp_v0 = Atan2s(sp50 - D_8004DCB4, sp4C - D_8004DCB8) - CurrentPlayerVehicle->facing;
	temp_a1 = (((f32)(-((((f32)
							  coss((u16)temp_v0))) /
						32768.0) *
					  (-sp48))) *
			   21.0f);
	D_8004DCB4 = sp50;
	D_8004DCB8 = sp4C;
	for (i = 0xC; i--;)
	{
		sp2C[i].unk8.unk0 += temp_a1;
	}
	temp_a1 = ((sp2C[1].unk8.unk0) >> 0xC) << 0xC;
	for (i = 0xC; i--;)
	{
		sp2C[i].unk8.unk0 -= temp_a1;
	}
}

// case 0x18 from Greece mission/event dispatcher
// render croc tank vehicle prop type 0xF (left track) thru func_80101EF4_110EA4
void func_802D7334_18FE44(void) {
	gSPDisplayList(displayListCursor++, D_9052C10);
}

// case 0x19 from Greece mission/event dispatcher
// render croc tank vehicle prop type 0xE (right track) thru func_80101EF4_110EA4
void func_802D7360_18FE70(void) {
	gSPDisplayList(displayListCursor++, D_9052C70);
}

// "Sniper" / Turret behavior/updates specs.unk48
void func_802D738C_18FE9C(u8 arg0)
{
	s16 sp5E;
	s16 sp5C;
	s16 sp5A;
	s16 sp58;
	s16 sp56;
	s16 sp50[3];
	s32 sp44[3];
	s32 sp40;
	s16 sp3E;
	s16 sp38[2];
	s16 sp36;
	s16 sp34;
	sp3E = alienInstances[arg0].typeIndex;
	sp5E = alienInstances[arg0].rootJointIndex;
	sp5C = D_8014DD50[sp5E].unkC;
	sp58 = D_8014DD50[sp5C].unkC;
	sp5A = D_8014DD50[sp58].unkD;
	sp56 = D_8014DD50[sp5A].unkD;
	func_800808F0_8F8A0(arg0, &alienInstances[arg0].direction);

	D_8014DD50[sp5E].unk6Unsigned = alienInstances[arg0].facing;
	D_8014DD50[sp5C].unk6 = -D_8014DD50[sp5E].unk6Unsigned;
	func_80086164_95114(arg0, sp5C);
	sp50[0] = 0x3C;
	sp50[1] = -8;
	sp50[2] = 0x70;
	func_800A931C_B82CC(sp5C, sp50, sp44);
	sp50[0] = sp44[0];
	sp50[1] = sp44[1];
	sp50[2] = sp44[2];
	func_800A931C_B82CC(sp5E, sp50, sp44);
	alienTypes[sp3E].gun1X = sp44[0];
	alienTypes[sp3E].gun1Y = sp44[1];
	alienTypes[sp3E].gun1Z = sp44[2];
	sp40 = func_80084E54_93E04(CurrentPlayerVehicle, &alienInstances[arg0]);
	if (currentLevel == LEVEL_GREECE)
	{
		sp34 = 0x3C;
	}
	else
	{
		sp34 = 0x1E;
	}
	if ((func_80084FE8_93F98(arg0, 0x1000) != 0) && (sp40 < 0x7D0))
	{
		alienInstances[arg0].unk26++;
		if (alienInstances[arg0].unk26 > (sp34 + 0x28))
		{
			alienInstances[arg0].unk1E = 0x28;
			alienInstances[arg0].flags &= ~ALIEN_FLAG_UNKE;
			alienInstances[arg0].unk26 = 0;
		}
		if (func_80087188_96138(arg0, 0, 0x28) != 0)
		{
			alienInstances[arg0].animCounter = 0;
			alienInstances[arg0].flags |= ALIEN_FLAG_UNKG | ALIEN_FLAG_UNKE;
			alienInstances[arg0].flags |= ALIEN_FLAG_UNKD;
			alienInstances[arg0].unk1E = 6;
		}
	}
	else
	{
		alienInstances[arg0].unk26 = 0;
		alienInstances[arg0].unk1E = 0;
	}
	if (alienInstances[arg0].flags & (ALIEN_FLAG_UNKG | ALIEN_FLAG_UNKD))
	{
		if (alienInstances[arg0].flags & ALIEN_FLAG_Z)
		{
			sp38[0] = sp58;
		}
		else
		{
			sp38[0] = sp5A;
		}
		sp38[1] = sp56;
		if (func_80081F18_90EC8(arg0, 2, 2, sp38, D_802DDC88_196798) == 2)
		{
			alienInstances[arg0].flags &= ~ALIEN_FLAG_UNKG;
		}
	}
	if (alienInstances[arg0].unk1E != 0)
	{
		alienInstances[arg0].unk1E--;
	}
}

// "Sniper" / turret behavior helper func
void func_802D763C_19014C(u8 arg0) {
	if (alienInstances[arg0].flags & (ALIEN_FLAG_ACTIVATION_PENDING | ALIEN_FLAG_IN_ACTIVE_LIST)) {
		CreateColoredExplosionEffect(alienInstances[arg0].positionX, alienInstances[arg0].positionY + 0x14, alienInstances[arg0].positionZ, alienTypes[alienInstances[arg0].typeIndex].collisionRadius, 0);
		alienInstances[arg0].unk24 = func_800C2274_D1224(alienInstances[arg0].positionX, alienInstances[arg0].positionY + 0x64, alienInstances[arg0].positionZ, 2);
		alienInstances[arg0].unk2C = 0x5A;
		alienInstances[arg0].unk3D = 0;
		StartFireEffect(alienInstances[arg0].positionX, alienInstances[arg0].positionY, alienInstances[arg0].positionZ, alienTypes[alienInstances[arg0].typeIndex].collisionRadius + 0x32, 0x5A, 0xF0, 0x78, 0);
	}
}

// "Sniper" / turret on-death function with child Flea spawn
void func_802D775C_19026C(u8 arg0) {
	u8 rootId;
	u8 bodyId;
	u8 limbId;
	u8 tipId;
	u8 sp73;
	s16 childId;
	s16 childValue;
	s32 sp68;
	s32 sp64;
	s32 sp60;
	s32 randomSize;
	s32 pad1[2];
	u16 randomOffset[3];

	if ((alienInstances[arg0].flags << 11) >= 0) {
		func_802D763C_19014C(arg0);
		return;
	}

	rootId = alienInstances[arg0].rootJointIndexLowByte;
	bodyId = D_8014DD50[rootId].unkC;
	limbId = D_8014DD50[bodyId].unkC;
	tipId = D_8014DD50[limbId].unkD;
	sp73 = D_8014DD50[tipId].unkD;

	if (alienInstances[arg0].unk2C < 0x51) {
		func_80128428_1373D8(&alienInstances[arg0], D_8014DD50[bodyId].unk0 + D_8014DD50[sp73].unk0, D_8014DD50[bodyId].unk2 + D_8014DD50[sp73].unk2, D_8014DD50[bodyId].unk4 + D_8014DD50[sp73].unk4, &sp68, &sp64, &sp60);

		if (alienInstances[arg0].unk2C >= 0x49) {
			D_8014DD50[sp73].unk2 += 0xA;
			if (alienInstances[arg0].unk24 != 0xFC) {
				CreateSmokePuffEffect(sp68, sp64, sp60, alienInstances[arg0].unk3C, 2);
			}
		} else if (alienInstances[arg0].unk2C == 0x48) {
			D_8014DD50[sp73].unk2 += 0xA;
			childId = func_8007956C_8851C(0xD); // spawn type 0xD Flea
			alienInstances[arg0].unk3C = childId;
			alienInstances[arg0].unk26 = 0;
			alienInstances[childId].unk48 = sp64 + 0xA;
			alienInstances[childId].stage = alienInstances[arg0].stage;
			alienInstances[childId].previousX = sp68;
			alienInstances[childId].positionX = sp68;
			alienInstances[childId].previousZ = sp60;
			alienInstances[childId].positionZ = sp60;
			childValue = alienInstances[childId].unk48;
			alienInstances[childId].previousY = childValue;
			alienInstances[childId].positionY = childValue;
			childValue = alienInstances[arg0].facing;
			alienInstances[childId].facing = childValue;
			alienInstances[childId].direction = childValue;
			alienInstances[childId].flags |= ALIEN_FLAG_FALL;
			alienInstances[childId].speed = 0x200;
			AddActiveObject(childId);
		} else if (alienInstances[arg0].unk26 == 0) {
			childId = (s8)alienInstances[arg0].unk3C;

			if (alienInstances[childId].flags & (ALIEN_FLAG_ACTIVATION_PENDING | ALIEN_FLAG_IN_ACTIVE_LIST)) {
				func_80088E10_97DC0(sp73);
				alienInstances[arg0].unk26 = 1;
			} else {
				D_8014DD50[sp73].unk2 += 0xA;
				alienInstances[childId].unk48 = sp64 + 0xA;
				if (alienInstances[arg0].unk24 != 0xFC) {
					CreateSmokePuffEffect(sp68, sp64, sp60, alienInstances[arg0].unk3C, 2);
				}
			}
		}
	}

	if (D_8014DD50[tipId].unkAUnsigned < 0x1000) {
		D_8014DD50[tipId].unkAUnsigned += 0x400;
		D_8014DD50[limbId].unkAUnsigned += 0x400;
	}

	if (alienInstances[arg0].unk2C < 0x48) {
		D_8014DD50[bodyId].unk6Unsigned += 0x96;
		if ((alienInstances[arg0].unk2C % ((func_800038E0_44E0() % 7) + 1)) == 0) {
			randomOffset[0] = func_800038E0_44E0();
			randomOffset[1] = func_800038E0_44E0();
			randomOffset[2] = func_800038E0_44E0();
			randomSize = func_800038E0_44E0();
			func_800DFA34_EE9E4(
					alienInstances[arg0].positionX + randomOffset[0] % 100 - 0x32,
					alienInstances[arg0].positionY + randomOffset[1] % 100 - 0x32,
					alienInstances[arg0].positionZ + randomOffset[2] % 100 - 0x32,
				(randomSize % 20) + 0x14,
				0);
		}
	}

	if (alienInstances[arg0].unk2C == 1) {
		CreateColoredExplosionEffect(alienInstances[arg0].positionX, alienInstances[arg0].positionY, alienInstances[arg0].positionZ, alienTypes[alienInstances[arg0].typeIndex].collisionRadius * 1.5, 6);
	}
}

// Flea behavior helper
s32 func_802D7D08_190818(u8 arg0, s32 arg1, s32 arg2) {
	s32 sp24;
	AlienInstance *alien;

	alien = &alienInstances[arg0];
	sp24 = 0;

	alien->pitch = func_8009395C_A290C(arg0, alien->facing);
	alien->roll = func_8009395C_A290C(arg0, alien->facing + 0x4000);

	if (((GetTerrainHeightFixed(alien->positionX, alien->positionZ) >> 8) + 0x12C) < alien->positionY) {
		func_80088760_97710(alien);
	}

	if (alien->flags & ALIEN_FLAG_FALL) {
		alien->facing = alien->direction;
		if (waterLevel < alien->positionY) {
			alien->velocityY = alien->velocityY + 0x30;
		}
		if (alien->collisionFlags & 4) {
			alien->speed = 0;
		}
		if ((alien->collisionFlags & 2) && ((alien->waitCounter == 0) || (alien->velocityY != 0))) {
			alien->flags = alien->flags | (ALIEN_FLAG_FALL | ALIEN_FLAG_UNKD);
			alien->animCounter = 0;
			alien->velocityY = arg2;
			alien->unk2C = arg1;
			sp24 = 1;
		}
		alien->waitCounter = alien->velocityY;
	} else {
		alien->speed = 0;
		if (alien->unk2C != 0) {
			alien->unk2C = alien->unk2C - 1;
		} else {
			alien->flags = alien->flags | (ALIEN_FLAG_FALL | ALIEN_FLAG_UNKD);
			alien->animCounter = 0;
			alien->velocityY = arg2;
			alien->unk2C = arg1;
			sp24 = 1;
		}
		if (alien->collisionFlags & 1) {
			alien->unk2C = 0;
		}
	}

	return sp24;
}

// Flea behavior helper
void func_802D7EBC_1909CC(u8 arg0) {
	s32 sp24;
	AlienInstance *alien;
	alien = &alienInstances[arg0];
	if ((alien->flags & ALIEN_FLAG_UNKE) && (alien->unk2C >= 0xF)) {
		func_80088760_97710(alien);
	}
	if (alien->unk2C == 0xE) {
		sp24 = func_80084F00_93EB0((EntityInstance *)CurrentPlayerVehicle, (EntityInstance *)alien) - vehicleTypes[CurrentPlayerVehicle->typeIndex].collisionRadius - alienTypes[alien->typeIndex].collisionRadius;
		if ((func_80084FE8_93F98(arg0, 0x800) != 0) && (sp24 < 0x8C)) {
			alien->flags = alien->flags | ALIEN_FLAG_UNKE;
		}
	}
}

// Flea behavior/updates specs.unk48
void func_802D7FC0_190AD0(u8 arg0) {
	s16 sp3C[2];
	AlienInstance *alien;
	s32 sp34;

	alien = &alienInstances[arg0];
	if (alien->unk48 != 0) {
		alien->positionY = alien->unk48;
		alien->unk48 = 0;
	} else {
		sp34 = func_802D7D08_190818(arg0, 0x14, 0x180);
	}

	if (alien->collisionFlags & 8) {
		func_80088760_97710(alien);
	}

	if (alien->flags & ALIEN_FLAG_FALL) {
		if ((sp34 != 0) && !(alien->collisionFlags & 1)) {
			alien->speed = alienTypes[alien->typeIndex].defaultSpeed;
		}
		func_800808F0_8F8A0(arg0, &alien->direction);

		if (alien->flags & ALIEN_FLAG_UNKD) {
			s16 tempc = D_8014DD50[alien->rootJointIndex].unkC;
			sp3C[0] = tempc;
			sp3C[1] = D_8014DD50[tempc].unkD;
			if (func_80081F18_90EC8(arg0, 2, 2, sp3C, D_802DDCD0_1967E0) == 2) {
				alien->flags &= ~ALIEN_FLAG_UNKD;
			}
		}
	} else {
		func_802D7EBC_1909CC(arg0);
	}

	if ((alien->flags & ALIEN_FLAG_UNKE) && (D_80052A8C & 1)) {
		alien->flags |= ALIEN_FLAG_HIT_FLASH;
	}
}

// Flea on-death function
void func_802D8150_190C60(u8 arg0)
{
	u8 alienTypeIndex;
	s32 newv;
	AlienInstance *alien;
	AlienInstance *parentAlien;
	s16 parentAlienIndex;
	alien = &alienInstances[arg0];
	parentAlienIndex = alien->parentIndex;
	alienTypeIndex = alien->typeIndex;
	if (!(alien->flags & ALIEN_FLAG_DEAD))
	{
		// bookkeep against flea parent's "minion" counter unk24 ONLY if parent is a Processor
		// possible bug: only decrements if flea self-exploded, not if killed by player or enemy friendly fire
		// this leads to processor reaching Max minion count (and stopping new flea spawns) earlier than intended
		if (parentAlienIndex != 0xFF)
		{
			parentAlien = &alienInstances[parentAlienIndex];
			if (parentAlien->typeIndex == ALIEN_PROCESSOR)
			{
				parentAlien->unk24 = (u8)(parentAlien->unk24 - 1);
			}
		}

		if (alien->flags & (ALIEN_FLAG_ACTIVATION_PENDING | ALIEN_FLAG_IN_ACTIVE_LIST))
		{
			func_80137468_146418(arg0, 0xD);
			if ((alien->collisionFlags & 8) || (alien->flags & ALIEN_FLAG_UNKE))
			{
				alien->flags = (s32)(alien->flags | ALIEN_FLAG_DEAD);
				func_80124B5C_133B0C(alien->positionX, alien->positionY, alien->positionZ, 0x12C, 0xC8);
				CreateColoredExplosionEffect(alien->positionX, alien->positionY, alien->positionZ, (alienTypes[alienTypeIndex].collisionRadius * 3), 4);
				alien->unk2C = 1;
				return;
			}
			CreateColoredExplosionEffect(alien->positionX, alien->positionY, alien->positionZ, (alienTypes[alienTypeIndex].collisionRadius * 2), 0);
			newv = (func_800038E0_44E0() >> 7);
			alien->velocityY = ((alien->velocityY + newv) + 0x300);
			alien->flags = (alien->flags | ALIEN_FLAG_FALL);
			alien->targetX = (0x1000 - (func_800038E0_44E0() >> 5));
			alien->targetZ = (0x1000 - (func_800038E0_44E0() >> 5));
			alien->unk26 = 1U;
			alien->unk2C = 0x50;
			alien->speed = 0x300;
		}
	}
	if ((alien->velocityY <= 0) && (alien->unk26 != 0))
	{
		newv = (func_800038E0_44E0() >> 7);
		alien->velocityY = ((alien->velocityY + newv) + 0x300);
		alien->unk26 = 0U;
		if (alien->flags & (ALIEN_FLAG_ACTIVATION_PENDING | ALIEN_FLAG_IN_ACTIVE_LIST))
		{
			CreateColoredExplosionEffect(alien->positionX, alien->positionY, alien->positionZ, (alienTypes[alienTypeIndex].collisionRadius * 2), 0);
		}
		alien->unk24 = func_800C2274_D1224(alien->positionX, alien->positionY, alien->positionZ, 2);
	}
	if (((!(alien->flags & 0x40000000)) || (alien->collisionFlags & 1)) && (alien->unk2C > 0))
	{
		if (alien->flags & 0x600)
		{
			CreateColoredExplosionEffect(alien->positionX, alien->positionY, alien->positionZ, (alienTypes[alienTypeIndex].collisionRadius * 2), 2);
		}
		alien->unk2C = 1;
		return;
	}
	alien->roll = (s16)(alien->roll + alien->targetZ);
	alien->pitch = (s16)(alien->pitch + alien->targetX);
	if (alien->unk26 == 0)
	{
		CreateSmokePuffEffect(alien->positionX, alien->positionY, alien->positionZ, alien->unk24, 2);
	}
}

// Behavior helper used by Bomber (type 0x06)
void func_802D84A0_190FB0(u8 arg0) {
	s32 sp18;
	AlienInstance *alien;
	sp18 = 0;
	alien = &alienInstances[arg0];
	if (alien->flags & (ALIEN_FLAG_ACTIVATION_PENDING | ALIEN_FLAG_IN_ACTIVE_LIST)) {
		if ((func_80085448_943F8(arg0) != 0) && (func_80129354_138304((s32) alien, sp18, sp18, sp18, sp18) != 0)) {
			func_80137468_146418(arg0, 0x65);
			alien->unk1E = 0x1E;
		}
	}
}

// Behavior helper used by Bomber (enemy 0x06)
void func_802D852C_19103C(u8 arg0) {
	AlienInstance *alien;
	DroneHunterStopTargetingBuilding(arg0);
	alien = &alienInstances[arg0];
	if (!(alien->flags & ALIEN_FLAG_UNKF)) {
		func_8009170C_A06BC(arg0);
	}
	if ((alien->flags & ALIEN_FLAG_TARGET_PT) && (func_800B325C_C220C((s8)((s16)alien->positionX >> 8), (s8)((s16)alien->positionZ >> 8), 0x800) != 0) && (func_80129354_138304((s32)alien, 0, 0, 0, 0) != 0)) {
		func_80137468_146418(arg0, 0x65);
		alien->unk1E = 0x1E;
	}
}

// Bomber (Greece green glider enemy 0x06) behavior specs.unk4C
void func_802D85F8_191108(u8 arg0)
{
	u8 new_var;
	new_var = arg0;
	if ((!(alienInstances[arg0].flags & ALIEN_FLAG_UNKF)) && ((func_8008E478_9D428(arg0) != 0) || (func_8008E30C_9D2BC(new_var, 0x80000000) != 0)))
	{
		func_802D84A0_190FB0(arg0);
	}
	else
	{
		func_802D852C_19103C(arg0);
		if ((arg0 & 0x3C) == (D_80052A8C & 0x3C))
		{
			if (alienInstances[arg0].flags & ALIEN_FLAG_TARGET_PT)
			{
				new_var = alienInstances[arg0].targetIndex;
				if ((((buildingInstances[new_var].packedFlags >> 0xC) & 1) == 0) || ((buildingInstances[new_var].packedFlags >> 0xc) & 4))
				{
					alienInstances[arg0].flags &= ~ALIEN_FLAG_TARGET_PT;
				}
			}
		}
	}
	func_8008076C_8F71C(arg0);
	if (alienInstances[arg0].unk1E > 0)
	{
		alienInstances[arg0].unk1E -= 4;
	}
	else
	{
		alienInstances[arg0].unk1E = 0;
	}
}

// Bomber (Greece green glider enemy 0x06) behavior specs.unk48
void func_802D8724_191234(u8 arg0)
{
	s16 new_var2;
	u8 new_var;
	if ((!(alienInstances[arg0].flags & ALIEN_FLAG_UNKF)) &&
		((func_8008E478_9D428(arg0) != 0) || (func_8008E30C_9D2BC(arg0, 0x80000000) != 0)))
	{
		func_80085900_948B0(arg0, 0x3E8);
		func_802D84A0_190FB0(arg0);
	}
	else
	{
		func_802D852C_19103C(arg0);
		if ((alienInstances[arg0].flags & ALIEN_FLAG_TARGET_PT) && ((arg0 & 0x3F) == (D_80052A8C & 0x3F)))
		{
			new_var = alienInstances[arg0].targetIndex;
			if ((((buildingInstances[new_var].packedFlags >> 0xC) & 1) == 0) ||
				((buildingInstances[new_var].packedFlags >> 0xC) & 0x10))
			{
				alienInstances[arg0].flags &= ~ALIEN_FLAG_TARGET_PT;
			}
		}
	}
	if (alienInstances[arg0].unk1E != 0)
	{
		alienInstances[arg0].unk1E--;
	}
	func_8008076C_8F71C(arg0);
	func_800A53C0_B4370(arg0, 0x100, 0x1000);
	new_var2 = func_8008E524_9D4D4(arg0, 0x190, 2);
	func_8008E978_9D928(arg0, new_var2);
	func_8008EF1C_9DECC(arg0);
	func_80137468_146418(arg0, 7);
}

// Bomber (Greece green glider enemy 0x06) on-death function
void func_802D8898_1913A8(u8 arg0)
{
	if (alienInstances[arg0].flags & 0x600)
	{
		if (!(alienInstances[arg0].flags & 0x100000))
		{
			alienInstances[arg0].unk2C = 0x7FFF;
			alienInstances[arg0].velocityY = 0;
			alienInstances[arg0].flags |= 0x40000000;
			alienInstances[arg0].targetIndex = 0;
			alienInstances[arg0].targetX = arg0 & 1;
			if (alienInstances[arg0].flags & 0x600)
			{
				CreateColoredExplosionEffect(alienInstances[arg0].positionX, alienInstances[arg0].positionY, alienInstances[arg0].positionZ, (u16)(((f64)alienTypes[alienInstances[arg0].typeIndex].collisionRadius) * 0.75), 0);
				return;
			}
		}
		else
		{
			if (alienInstances[arg0].flags & 0x40000000)
			{
				if (waterLevel < alienInstances[arg0].positionY)
				{
					if (alienInstances[arg0].targetX != 0 && alienInstances[arg0].targetIndex >= (-9))
					{
						alienInstances[arg0].targetIndex = alienInstances[arg0].targetIndex - 1;
					}
					else if (alienInstances[arg0].targetX == 0)
					{
						if (alienInstances[arg0].targetIndex < 0xA)
						{
							alienInstances[arg0].targetIndex = alienInstances[arg0].targetIndex + 1;
						}
					}
					alienInstances[arg0].direction += alienInstances[arg0].targetIndex * 0xC8;
					alienInstances[arg0].facing += alienInstances[arg0].targetIndex * 0xC8;
					alienInstances[arg0].velocityY = alienInstances[arg0].velocityY + 0x60;
					alienInstances[arg0].speed = alienInstances[arg0].speed + 0x10;
				}
				alienInstances[arg0].roll = (s16)(alienInstances[arg0].targetIndex << 8);
				alienInstances[arg0].pitch = (s16)((-alienInstances[arg0].velocityY) * 4);
				if (!(alienInstances[arg0].unk2C & 3))
				{
					func_800DEA08_ED9B8(alienInstances[arg0].positionX, alienInstances[arg0].positionY, alienInstances[arg0].positionZ, 0xFA, 2, 2, 0x1E, 0xC8, 0x82, 0x82, 0x82);
				}
				if ((waterLevel < alienInstances[arg0].previousY) && (alienInstances[arg0].positionY < waterLevel))
				{
					alienInstances[arg0].targetIndex = 0;
					alienInstances[arg0].speed = (s16)(alienInstances[arg0].speed >> 1);
					alienInstances[arg0].velocityY = (s16)(alienInstances[arg0].velocityY >> 1);
				}
				else
				{
					func_80137468_146418(arg0, 0x66);
				}
			}
			func_8008AAFC_99AAC(arg0, alienTypes[alienInstances[arg0].typeIndex].collisionRadius, 3);
		}
	}
}

// "Gun Flea" (mini mantis enemy type 0x15 and 0x22) behavior/updates specs.unk48
void func_802D8BAC_1916BC(u8 arg0)
{
	s8 temp_a1;
	s16 sp3C;
	s32 var_a3;
	s16 sp36;
	s16 temp_v1;
	s16 temp_a0;
	s32 var_t1;
	s32 temp_v0;
	temp_a1 = D_8014DD50[alienInstances[arg0].rootJointIndex].unkC;
	sp3C = D_8014DD50[temp_a1].unkD;
	func_80086230_951E0(arg0, temp_a1, 0x4000);
	temp_v0 = func_800877E8_96798(arg0, 0x12C, 0x190);
	temp_v1 = alienInstances[arg0].positionX - alienInstances[arg0].targetX;
	temp_a0 = alienInstances[arg0].positionZ - alienInstances[arg0].targetZ;
	var_t1 = BH_ABS(temp_v1);
	var_a3 = BH_ABS(temp_a0);
	sp36 = (var_a3 < var_t1) ? BH_ABS(temp_v1) : BH_ABS(temp_a0);

	if (temp_v0 != 0)
	{
		if (((func_80084FE8_93F98(arg0, 0x800) != 0) && (sp36 < 0x3E8)) && (!(alienInstances[arg0].flags & ALIEN_FLAG_UNKG)))
		{
			if (func_800871CC_9617C(arg0, 0, 0x28) != 0)
			{
				alienInstances[arg0].secondaryAnimCounter = 0;
				alienInstances[arg0].flags |= ALIEN_FLAG_UNKG;
				alienInstances[arg0].unk1E = 0x14;
			}
		}
	}
	func_800A3D00_B2CB0(arg0, sp3C, 2, &D_802DDCD8_1967E8);
	if (alienInstances[arg0].unk1E != 0)
	{
		alienInstances[arg0].unk1E--;
	}
}

// "Gun Flea" (mini mantis enemy type 0x15 and 0x22) on-death function
void func_802D8D84_191894(u8 arg0)
{
	s16 nodeId;
	s16 nextNode;
	s32 sp60;
	s32 sp5C;
	s32 sp58;

	nodeId = D_8014DD50[alienInstances[arg0].rootJointIndex].unkC;
	nextNode = D_8014DD50[nodeId].unkD;
	if (!(alienInstances[arg0].flags & ALIEN_FLAG_DEAD))
	{
		func_80137468_146418(arg0, 0xF);
		if (alienInstances[arg0].flags & (ALIEN_FLAG_ACTIVATION_PENDING | ALIEN_FLAG_IN_ACTIVE_LIST))
		{
			alienInstances[arg0].unk2C = 0x32;
			func_80088E40_97DF0(arg0, nodeId, D_8014DD50[nodeId].unk0, D_8014DD50[nodeId].unk2, D_8014DD50[nodeId].unk4, 0, 0xA, 0);
			ResetAlienWaitCounter(arg0);
		}
	}
	else
	{
		func_80087C74_96C24(arg0);
		if ((alienInstances[arg0].unk2C % 6) == 0)
		{
			func_80128428_1373D8(&alienInstances[arg0], D_8014DD50[nodeId].unk0, D_8014DD50[nodeId].unk2 - 0x8000, D_8014DD50[nodeId].unk4, &sp60, &sp5C, &sp58);
			if (gameState & 3)
			{
				CreateSpurtEffect((s16)sp60, (s16)sp5C, (s16)sp58, 0, 1, 0, 0x32, 5, 6, 0x80, 0, 0xB4 - (func_800038E0_44E0() % 0x50), 0, 0xFF);
			}
		}
		if (((func_80084FE8_93F98(arg0, 0x800) == 0) && (!(alienInstances[arg0].flags & ALIEN_FLAG_UNKG))) && (func_80087188_96138(arg0, 0, 0x28) != 0))
		{
			alienInstances[arg0].secondaryAnimCounter = 0;
			alienInstances[arg0].flags |= ALIEN_FLAG_UNKG;
			alienInstances[arg0].unk1E = (func_800038E0_44E0() % 0xA) + 8;
		}
		func_800A3D00_B2CB0(arg0, nextNode, 2, &D_802DDCD8_1967E8);
		if (alienInstances[arg0].unk2C == 1)
		{
			CreateColoredExplosionEffect(alienInstances[arg0].positionX, alienInstances[arg0].positionY, alienInstances[arg0].positionZ, (u16)(((f64)alienTypes[alienInstances[arg0].typeIndex].collisionRadius) * 1.5), 4);
		}
	}
	if (alienInstances[arg0].unk1E != 0)
	{
		alienInstances[arg0].unk1E--;
	}
}

// Piranha (red fish) behavior/updates specs.unk4C
void func_802D90C8_191BD8(u8 arg0) {
	alienInstances[arg0].flags &= ~(ALIEN_FLAG_FALL | ALIEN_FLAG_UNKD);
	func_800873A8_96358(arg0);
}

// "Piranha" (red fish) behavior/updates specs.unk48
void func_802D911C_191C2C(u8 arg0)
{
	s32 temp_v0;
	s32 temp_v1;
	s32 distSq;
	s8 sp43;
	s8 sp42;
	s16 pad;
	s8 sp33;
	s8 sp2F;

	if (alienInstances[arg0].collisionFlags & 1)
	{
		func_8008064C_8F5FC(arg0);
	}
	else
	{
		func_8008076C_8F71C(arg0);
	}
	distSq = ((alienInstances[arg0].positionZ - alienInstances[arg0].targetZ) *
			  (alienInstances[arg0].positionZ - alienInstances[arg0].targetZ)) +
			 ((alienInstances[arg0].positionX - alienInstances[arg0].targetX) *
			  (alienInstances[arg0].positionX - alienInstances[arg0].targetX));
	if ((distSq >= 0x225511) || (alienInstances[arg0].collisionFlags & 1))
	{
		alienInstances[arg0].flags |= ALIEN_FLAG_TARGET_PT;
		alienInstances[arg0].flags &= ~(ALIEN_FLAG_CIRCLING | ALIEN_FLAG_AWAY);
	}
	else if (distSq >= 0xF4241)
	{
		alienInstances[arg0].flags |= ALIEN_FLAG_CIRCLING;
		alienInstances[arg0].flags &= ~(ALIEN_FLAG_TARGET_PT | ALIEN_FLAG_AWAY);
	}
	else
	{
		alienInstances[arg0].flags |= ALIEN_FLAG_TARGET_PT | ALIEN_FLAG_AWAY;
		alienInstances[arg0].flags &= ~ALIEN_FLAG_CIRCLING;
	}
	if (alienInstances[arg0].flags & ALIEN_FLAG_UNKD)
	{
		if (alienInstances[arg0].unk2C != 0)
		{
			alienInstances[arg0].unk2C--;
		}
		else
		{
			alienInstances[arg0].velocityY = alienInstances[arg0].velocityY + 0x40;
		}
		if ((alienInstances[arg0].velocityY < 0) && (waterLevel < alienInstances[arg0].positionY))
		{
			alienInstances[arg0].unk1E = 0;
			if (alienInstances[arg0].flags & ALIEN_FLAG_PLAYER)
			{
				func_800871CC_9617C(arg0, 0, 0x18);
			}
			else
			{
				func_80129354_138304(&alienInstances[arg0], 0, alienInstances[arg0].targetX, alienInstances[arg0].targetY, alienInstances[arg0].targetZ);
			}
			alienInstances[arg0].flags &= ~ALIEN_FLAG_UNKD;
		}
		if (!(alienInstances[arg0].flags & ALIEN_FLAG_FALL))
		{
			alienInstances[arg0].flags |= ALIEN_FLAG_FALL;
			alienInstances[arg0].unk2C = 0;
		}
	}
	else if (alienInstances[arg0].flags & ALIEN_FLAG_FALL)
	{
		if (alienInstances[arg0].positionY < waterLevel)
		{
			if (alienInstances[arg0].velocityY < (-0x60))
			{
				alienInstances[arg0].velocityY += 0x40;
			}
		}
		if (alienInstances[arg0].positionY < (waterLevel - 0x14))
		{
			alienInstances[arg0].flags &= ~ALIEN_FLAG_FALL;
		}
	}
	else if (((func_800038E0_44E0() % 100) == 0) && (alienInstances[arg0].unk1E == 0))
	{
		sp43 = alienInstances[arg0].positionX >> 8;
		sp42 = alienInstances[arg0].positionZ >> 8;
		temp_v0 = sp43 - 1;
		sp33 = sp42 - 1;
		sp2F = sp42 + 1;
		if ((func_800B325C_C220C(temp_v0, sp33, 0x1000) != 0) &&
			(func_800B325C_C220C(temp_v0, sp42, 0x1000) != 0))
		{
			if (func_800B325C_C220C(temp_v0, sp42 + 1, 0x1000) != 0)
			{
				temp_v0 = sp43 + 1;
				if (func_800B325C_C220C(temp_v0, sp33, 0x1000) &&
					func_800B325C_C220C(temp_v0, sp42, 0x1000) &&
					func_800B325C_C220C(temp_v0, sp2F, 0x1000) &&
					func_800B325C_C220C(sp43, sp33, 0x1000) &&
					func_800B325C_C220C(sp43, sp2F, 0x1000))
				{
					alienInstances[arg0].flags |= ALIEN_FLAG_FALL | ALIEN_FLAG_UNKD;
					alienInstances[arg0].unk2C = 6;
					alienInstances[arg0].velocityY = 0;
				}
			}
		}
	}
	else
	{
		alienInstances[arg0].velocityY = 0;
	}
	if (alienInstances[arg0].positionY < (waterLevel + 5))
	{
		func_800E24B8_F1468(arg0);
	}
	temp_v0 = D_8014DD50[alienInstances[arg0].rootJointIndex].unkC;
	temp_v1 = D_8014DD50[temp_v0].unkD;
	alienInstances[arg0].pitch = -alienInstances[arg0].velocityY * 8;

	D_8014DD50[temp_v1].unkA = alienInstances[arg0].pitch;
	D_8014DD50[temp_v0].unk6 = (4000.0 * ((((f32)sins((arg0 + D_80052A8C) * 0x7D0))) / 32768.0));
	D_8014DD50[temp_v1].unk6 = D_8014DD50[temp_v0].unk6Unsigned;
	if (alienInstances[arg0].unk1E != 0)
	{
		alienInstances[arg0].unk1E--;
	}
}

// Attack behavior/logic used by Mantosaur
void func_802D95A8_1920B8(u8 arg0, s16 arg1, s16 arg2) {
	alienInstances[arg0].flags |= ALIEN_FLAG_UNKD;
	if ((func_800038E0_44E0() & 1) && arg2 != -1) {
		alienInstances[arg0].unk26 = arg2;
	} else {
		alienInstances[arg0].unk26 = arg1;
	}
	alienInstances[arg0].animCounter = 0;
}

// Attack behavior/logic used by Mantosaur
void func_802D962C_19213C(u8 arg0, s16 arg1, s16 arg2)
{
	u8 currentNode;
	u8 typeIndex;
	s16 state;
	s32 turnSpeed;
	s32 pad0;
	s32 pad1;
	AlienInstance *alienInst;
	alienInst = &alienInstances[arg0];
	currentNode = alienInst->unk26;
	typeIndex = alienInst->typeIndex;
	if (alienInst->flags & ALIEN_FLAG_UNKD)
	{
		if (arg1 == alienInst->unk26)
		{
			alienInst->desiredDirection = (s16)(alienInst->desiredDirection + 0x1000);
		}
		else
		{
			alienInst->desiredDirection = (s16)(alienInst->desiredDirection - 0x1000);
		}
		func_80081E5C_90E0C(currentNode);
		if (D_8014DD50[currentNode].unkE == 0)
		{
			s32 hit;
			state = alienInst->animCounter;
			if (state == 3)
			{
				alienInst->flags = (s32)(alienInst->flags & (~ALIEN_FLAG_UNKD));
				return;
			}
			func_80081C84_90C34(currentNode, &D_802DDCF8_196808[state]);
			alienInst->animCounter++;
			state = alienInst->animCounter;
			if (state == 3)
			{
				s32 sp5C;
				s32 sp58;
				s32 sp54;
				AlienType *type;
				func_80137468_146418(arg0, 0x64);
				if (arg1 == alienInst->unk26)
				{
					hit = func_800879A4_96954(arg0, 0, 1);
				}
				if (arg2 == alienInst->unk26)
				{
					type = &alienTypes[typeIndex];
					type->gun2X = (-type->gun2X);
					hit = func_800879A4_96954(arg0, 0x96, 1);
					type->gun2X = (-type->gun2X);
				}
				type = &alienTypes[typeIndex];
				if (hit != 0)
				{
					func_80122524_1314D4(CurrentPlayerVehicle, 0x190, alienInst->positionX, alienInst->positionZ);
				}
				if (arg2 == alienInst->unk26)
				{
					turnSpeed = -type->gun2X;
				}
				else
				{
					turnSpeed = type->gun2X;
				}
				func_80128428_1373D8(alienInst, turnSpeed, type->gun2Y, type->gun2Z, &sp5C, &sp58, &sp54);
				func_800DEE5C_EDE0C(sp5C, (sp58 + 5), sp54, 0x50, 0x14);
				CreateDirectionalSparksEffect(sp5C, sp58, sp54, 0, -1, 0, 0x64, 0xFF, 0x28, 0x14, 0xFF, 0xFF, 0x80);
				func_800DEA08_ED9B8(sp5C, sp58, sp54, 0x96, 8, 6, 0x28, 0xC8, 0xA6, 0x85, 0x2F);
				func_80135D44_144CF4(sp5C, sp58, sp54, 3.0f);
				state = alienInst->animCounter;
			}
			if (state == 4)
			{
				alienInst->flags = (alienInst->flags & (~ALIEN_FLAG_UNKD));
			}
		}
	}
}

// Mantosaur (enemy 0x7 and 0xC) behavior/updates specs.unk48
void func_802D9964_192474(u8 arg0)
{
	s16 sp4E;
	s16 sp4C;
	s16 sp4A;
	s16 pad48;
	s16 sp46;
	s16 sp44;
	AlienInstance *alien;
	s32 var_v1;
	s32 var_v0;
	s32 pad0;
	s32 pad1;
	s32 pad2;
	s32 pad3;
	s32 pad4;

	alien = &alienInstances[arg0];
	sp4E = D_8014DD50[alien->rootJointIndex].unkC;
	sp4A = D_8014DD50[sp4E].unkD;
	sp4C = D_8014DD50[sp4A].unkD;
	func_802D962C_19213C(arg0, sp4A, sp4C);
	if (CurrentPlayerVehicle->typeIndex == VEHICLE_ADAM) // if player is not in a vehicle
	{
		func_800877E8_96798(arg0, 0x73, 0x78);
	}
	else
	{
		func_800877E8_96798(arg0, 0x2BC, 0x320);
	}
	if (!(alien->flags & ALIEN_FLAG_UNKD) && !(alien->collisionFlags & 1))
	{
		sp46 = alien->positionX - CurrentPlayerVehicle->positionX;
		sp44 = alien->positionZ - CurrentPlayerVehicle->positionZ;
		if (func_80086230_951E0(arg0, sp4E, 0x2000) == 0)
		{
			var_v1 = BH_ABS(sp46);
			var_v0 = BH_ABS(sp44);
			var_v1 = (var_v0 < var_v1) ? BH_ABS(sp46) : BH_ABS(sp44);

			if ((var_v1 >= 0x79) && (alien->hasClearShot != 0) && (func_80087188_96138(arg0, 0, 0x20) != 0))
			{
				alien->unk1E = 8;
			}
		}
		var_v1 = BH_ABS(sp46);
		var_v0 = BH_ABS(sp44);
		var_v1 = (var_v0 < var_v1) ? BH_ABS(sp46) : BH_ABS(sp44);

		if (var_v1 < 0x79)
		{
			var_v1 = BH_ABS(sp46);
			var_v0 = BH_ABS(sp44);
			var_v1 = (var_v0 < var_v1) ? BH_ABS(sp46) : BH_ABS(sp44);

			if (var_v1 >= 0x73)
			{
				func_802D95A8_1920B8(arg0, sp4A, sp4C);
			}
		}
		func_80090A6C_9FA1C(arg0, sp4C, 0xBB8);
		func_80090A6C_9FA1C(arg0, sp4A, 0xBB8);
	}
	if (alien->unk1E != 0)
	{
		alien->unk1E--;
	}
}

// called thru Mantosaur on-death function - animation/joint handling?
void func_802D9C60_192770(u8 arg0) {
	s32 sp6C;
	s32 sp68;
	s32 sp64;
	s32 sp60;
	s32 sp5C;
	s16 sp5A;
	s16 sp58;
	s16 sp56;
	s16 sp54;
	s16 sp52;
	s32 s0;
	s16 jointId;

	if (alienInstances[arg0].flags & (ALIEN_FLAG_ACTIVATION_PENDING | ALIEN_FLAG_IN_ACTIVE_LIST)) {
				sp5A = D_8014DD50[alienInstances[arg0].rootJointIndex].unkC;
				sp58 = D_8014DD50[sp5A].unkD;
				sp56 = D_8014DD50[sp58].unkD;
				sp54 = D_8014DD50[sp58].unkC;
				sp52 = D_8014DD50[sp56].unkC;
				s0 = func_8008916C_9811C(arg0, sp5A);
				func_80128428_1373D8(&alienInstances[arg0], D_8014DD50[sp5A].unk0, D_8014DD50[sp5A].unk2, D_8014DD50[sp5A].unk4, &sp6C, &sp68, &sp64);
				func_800C80F0_D70A0((-(u16) D_8014DD50[sp5A].unk6 - alienInstances[arg0].facing) + 0x4000, 0, 0,
						CreateExplosionChunk(sp6C, sp68, sp64, 0x40, -8, alienTypes[alienInstances[arg0].typeIndex].collisionRadius, s0, 1));
		func_800E093C_EF8EC(sp6C, sp68, sp64, 0);
		func_800E093C_EF8EC(sp6C, sp68, sp64, 0x1E);
				alienInstances[arg0].targetX = sp6C;
				alienInstances[arg0].targetY = sp68;
				alienInstances[arg0].targetZ = sp64;
				sp5C = alienInstances[arg0].facing;
				sp60 = (((f32) coss(sp5C) / 32768.0) * 6.0);
				sp5C = (((f32) sins(sp5C) / 32768.0) * 6.0);
				s0 = func_8008916C_9811C(arg0, sp58);
				func_80128428_1373D8(&alienInstances[arg0], D_8014DD50[sp58].unk0, D_8014DD50[sp58].unk2, D_8014DD50[sp58].unk4, &sp6C, &sp68, &sp64);
				jointId = CreateExplosionChunk(sp6C, sp68, sp64, 0x40, -8, alienTypes[alienInstances[arg0].typeIndex].collisionRadius, s0, 1);

		func_800C80F0_D70A0(0x4000 - alienInstances[arg0].facing, 0, 0, jointId);
				func_800C820C_D71BC(0, 0, 0, jointId);
				func_800C8184_D7134((s8)sp5C, 3, -sp60, jointId);
				if (sp54 != -1) {
			s0 = func_8008916C_9811C(arg0, sp54);
						func_80128428_1373D8(&alienInstances[arg0], D_8014DD50[sp58].unk0 + D_8014DD50[sp54].unk0, D_8014DD50[sp58].unk2 + D_8014DD50[sp54].unk2, D_8014DD50[sp58].unk4 + D_8014DD50[sp54].unk4, &sp6C, &sp68, &sp64);
						jointId = CreateExplosionChunk(sp6C, sp68, sp64, 0x40, -8, alienTypes[alienInstances[arg0].typeIndex].collisionRadius, s0, 1);

			func_800C80F0_D70A0(0x4000 - alienInstances[arg0].facing, 0, 0, jointId);
			func_800C820C_D71BC(0, 0, 0, jointId);
			
						func_800C8184_D7134((s8)sp5C, 3, (s8)(-sp60), jointId);
		}
		s0 = func_8008916C_9811C(arg0, sp56);
				func_80128428_1373D8(&alienInstances[arg0], D_8014DD50[sp56].unk0, D_8014DD50[sp56].unk2, D_8014DD50[sp56].unk4, &sp6C, &sp68, &sp64);
				jointId = CreateExplosionChunk(sp6C, sp68, sp64, 0x40, -8, alienTypes[alienInstances[arg0].typeIndex].collisionRadius, s0, 1);

		func_800C80F0_D70A0(0x4000 - alienInstances[arg0].facing, 0, 0, jointId);
		func_800C820C_D71BC(0, 0, 0, jointId);

				func_800C8184_D7134((s8)(-sp5C), 3, (s8)sp60, jointId);
				if (sp52 != -1) {
			s0 = func_8008916C_9811C(arg0, sp52);
						func_80128428_1373D8(&alienInstances[arg0], D_8014DD50[sp56].unk0 + D_8014DD50[sp52].unk0, D_8014DD50[sp56].unk2 + D_8014DD50[sp52].unk2, D_8014DD50[sp56].unk4 + D_8014DD50[sp52].unk4, &sp6C, &sp68, &sp64);
						jointId = CreateExplosionChunk(sp6C, sp68, sp64, 0x40, -8, alienTypes[alienInstances[arg0].typeIndex].collisionRadius, s0, 1);
			func_800C80F0_D70A0(0x4000 - alienInstances[arg0].facing, 0, 0, jointId);
						func_800C820C_D71BC(0, 0, 0, jointId);
						func_800C8184_D7134((s8)(-sp5C), 3, (s8)sp60, jointId);
		}
		func_80088E10_97DC0(sp5A);
		func_80088E10_97DC0(sp58);
		func_80088E10_97DC0(sp56);
	}
}

// US func_802DA378_192E88
// Mantosaur (enemy 0x7 and 0xC) on-death function
void OnDeathHandlerWarrior2(u8 arg0) {
	if (!(alienInstances[arg0].flags & ALIEN_FLAG_DEAD)) {
		func_80137468_146418(arg0, 0xF);
		func_802D9C60_192770(arg0);
	}
	func_80089EB4_98E64(arg0, 0x3C, 0, 6, 3);
}

// Leviathan/"Crab Boss" behavior.updates specs.unk48 and unk4C both
void func_802DA3EC_192EFC(u8 arg0)
{
	AlienInstance *parent;
	s16 pathPad;
	s16 pathA;
	s16 pathB;
	s16 pathNode1;
	s16 pathNode2;
	s16 pathNode3;
	s16 path4;
	s32 dist;
	s32 phase;
	s32 inv;
	u8 neigh0;
	u8 neigh1;
	u8 neigh2;
	u8 neigh3;
	s32 out[3];
	s32 yaw;
	s32 dx;
	s32 highAlert = 0;
	parent = &alienInstances[alienInstances[arg0].parentIndex];
	if (parent->flags & ALIEN_FLAG_UNKH)
	{
		return;
	}
	if (alienInstances[arg0].speed != 0)
	{
		func_80137468_146418(arg0, 0x25E);
	}
	else
	{
		func_80137468_146418(arg0, 0x25D);
	}
	dx = alienInstances[arg0].positionX - CurrentPlayerVehicle->positionX;
	inv = alienInstances[arg0].positionZ - CurrentPlayerVehicle->positionZ;
	dist = sqrtf((dx * dx) + (inv * inv));
	neigh0 = parent->alienIds[0];
	neigh1 = parent->alienIds[1];
	neigh2 = parent->alienIds[2];
	neigh3 = parent->alienIds[3];
	if ((alienInstances[arg0].flags & (((ALIEN_FLAG_UNKG | ALIEN_FLAG_UNKF) | ALIEN_FLAG_UNKE) | ALIEN_FLAG_UNKD)) == (((ALIEN_FLAG_UNKG | ALIEN_FLAG_UNKF) | ALIEN_FLAG_UNKE) | ALIEN_FLAG_UNKD))
	{
		highAlert = 1;
	}
	if (dist < 0x212)
	{
		if (((alienInstances[neigh0].flags & (ALIEN_FLAG_DEAD | ALIEN_FLAG_UNKD)) == ALIEN_FLAG_UNKD) || ((alienInstances[neigh1].flags & (ALIEN_FLAG_DEAD | ALIEN_FLAG_UNKD)) == ALIEN_FLAG_UNKD))
		{
			alienInstances[arg0].desiredDirection -= 0x400;
		}
		else if (((alienInstances[neigh2].flags & (ALIEN_FLAG_DEAD | ALIEN_FLAG_UNKD)) == ALIEN_FLAG_UNKD) || ((alienInstances[neigh3].flags & (ALIEN_FLAG_DEAD | ALIEN_FLAG_UNKD)) == ALIEN_FLAG_UNKD))
		{
			alienInstances[arg0].desiredDirection += 0x400;
		}
	}
	pathA = D_8014DD50[alienInstances[arg0].rootJointIndex].unkC;
	func_80090948_9F8F8(pathA, 0x7D0);
	pathB = D_8014DD50[pathA].unkD;
	func_80090948_9F8F8(pathB, 0x7D0);
	pathNode1 = D_8014DD50[pathB].unkD;
	pathNode2 = D_8014DD50[pathNode1].unkD;
	pathNode3 = D_8014DD50[pathNode2].unkD;
	path4 = D_8014DD50[pathNode3].unkD;
	if ((alienInstances[arg0].unk2C < 2) || (parent->flags & ALIEN_FLAG_UNKG))
	{
		if (alienInstances[arg0].unk2C <= 0)
		{
			if (highAlert != 0)
			{
				alienInstances[arg0].unk2C = (func_800038E0_44E0() % 10) + 3;
			}
			else
			{
				alienInstances[arg0].unk2C = (func_800038E0_44E0() % 30) + 0x32;
			}
			if (parent->flags & ALIEN_FLAG_UNKG)
			{
				D_8014DD50[pathNode1].unk6 = 0;
				D_8014DD50[pathNode2].unk6 = 0;
			}
			parent->flags &= ~ALIEN_FLAG_UNKG;
			func_800A9820_B87D0(arg0, 0x400000);
			func_80137468_146418(arg0, 0x17);
		}
		D_8014DD50[pathNode3].unk2 = 0;
		D_8014DD50[path4].unk2 = 0;
	}
	else
	{
		D_8014DD50[pathNode3].unk2 = 0x7D00;
		D_8014DD50[path4].unk2 = 0x7D00;
	}
	alienInstances[arg0].unk2C = alienInstances[arg0].unk2C - 1;
	if (dist < 0x258)
	{
		if (func_80084FE8_93F98(arg0, 0x3E8) != 0)
		{
			if (((alienInstances[arg0].unk26 == 0) && (alienInstances[arg0].unk1E == 0)) && (!(parent->flags & ALIEN_FLAG_UNKG)))
			{
				alienInstances[arg0].unk26 = 0x19;
				alienInstances[arg0].pitch = 0;
				D_8014DD50[pathNode1].unk6 = 0;
				D_8014DD50[pathNode2].unk6 = 0;
			}
		}
	}
	if (alienInstances[arg0].unk26 != 0)
	{
		if ((alienInstances[arg0].speed - alienTypes[27].acceleration) < 0)
		{
			alienInstances[arg0].speed = 0;
		}
		else
		{
			alienInstances[arg0].speed = alienInstances[arg0].speed - alienTypes[27].acceleration;
		}
		D_8014DD50[pathNode3].unk2 = 0;
		D_8014DD50[path4].unk2 = 0;
		if (alienInstances[arg0].unk26 >= 0x10)
		{
			phase = alienInstances[arg0].unk26 - 0x10;
			if (phase >= 4)
			{
				inv = 9 - phase;
				alienInstances[arg0].pitch = (-inv) * 500;
				D_8014DD50[pathNode1].unk6 = (-inv) * 1000;
				D_8014DD50[pathNode2].unk6 = inv * 1000;
			}
			else
			{
				alienInstances[arg0].pitch = (-phase) * 1000;
			}
			if (phase == 1)
			{
				func_80128504_1374B4(&alienInstances[arg0], 1, &out[2], &out[1], &out[0]);
				yaw = alienInstances[arg0].facing;
				if (func_800868A4_95854(arg0, 1, 0, 0) != 0)
				{
					func_80137468_146418(arg0, 0x273);
					func_800DEA08_ED9B8(out[2], out[1], out[0], 0xB4, 0xA, 0, 0x1E, 0xC8, 0xA0, 0x96, 0);
					CreateSpurtEffect(out[2], out[1], out[0], (s8)((((f32)coss(yaw)) / 32768.0) * 100.0), -0x14, (((f32)sins(yaw)) / 32768.0) * 100.0, 0xB4, 0x19, 0x1E, 0x14, 0xA0, 0x96, 0, 0xC8);
					alienInstances[arg0].unk1E = 0x28;
				}
			}
		}
		else
		{
			alienInstances[arg0].pitch = 500.0 * ((((f32)coss(65535.0f * (((f32)(alienInstances[arg0].unk26 % 4)) / 4))) / 32768.0) + 1.0);
			D_8014DD50[pathNode1].unk6 = (-alienInstances[arg0].unk26) * 0x177;
			D_8014DD50[pathNode2].unk6 = alienInstances[arg0].unk26 * 0x177;
		}
		alienInstances[arg0].unk26--;
	}
	else
	{
		if (((alienInstances[arg0].unk3C == 0) && ((func_800038E0_44E0() % 0x96) == 0)) && (dist < 0xBB8))
		{
			alienInstances[arg0].unk3C = (s8)((func_800038E0_44E0() % 0x32) + 0x32);
		}
		if (alienInstances[arg0].unk3C != 0)
		{
			if ((alienInstances[arg0].speed - alienTypes[27].acceleration) < 0)
			{
				alienInstances[arg0].speed = 0;
			}
			else
			{
				alienInstances[arg0].speed = alienInstances[arg0].speed - alienTypes[27].acceleration;
			}
			func_800808F0_8F8A0(arg0, &alienInstances[arg0].direction);
		}
		else if ((alienInstances[arg0].flags & (ALIEN_FLAG_UNKF | ALIEN_FLAG_UNKD)) == (ALIEN_FLAG_UNKF | ALIEN_FLAG_UNKD))
		{
			func_8008751C_964CC(arg0, 0x28A, 0x2EE);
		}
		else
		{
			func_8008751C_964CC(arg0, 0x1F4, 0x212);
		}
		if (alienInstances[arg0].unk3C != 0)
		{
			alienInstances[arg0].unk3C -= 1;
		}
	}
	if (alienInstances[arg0].unk1E != 0)
	{
		alienInstances[arg0].unk1E -= 1;
	}
	else if ((alienInstances[arg0].unk26 == 0) && (((dist >= 0x321) || (highAlert != 0)) || (parent->flags & ALIEN_FLAG_UNKG)))
	{
		if (func_80084FE8_93F98(arg0, 0x400) != 0)
		{
			func_800871CC_9617C(arg0, 0, 0x1E);
		}
		else
		{
			dx = func_800038E0_44E0() % 100;
			func_80087188_96138(arg0, 0, dx);
		}
		if ((highAlert != 0) || (parent->flags & ALIEN_FLAG_UNKG))
		{
			alienInstances[arg0].unk1E = 5;
		}
		else
		{
			alienInstances[arg0].unk1E = (func_800038E0_44E0() % 0xF) + 0xF;
		}
	}
	if ((highAlert != 0) || (parent->flags & ALIEN_FLAG_UNKG))
	{
		if (alienInstances[arg0].unk26 == 0)
		{
			alienInstances[arg0].pitch = 300.0 * (((f32)coss(D_80052A8C * 0x5CC60)) / 32768.0);
			D_8014DD50[pathNode1].unk6 = (u16)(65535.0 - (2000.0 * ((((f32)coss(D_80052A8C * 0x3A98)) / 32768.0) + 1.0)));
			D_8014DD50[pathNode2].unk6 = (u16)(2000.0 * ((((f32)coss(D_80052A8C * 0x3A98)) / 32768.0) + 1.0));
		}
		if (parent->flags & ALIEN_FLAG_UNKG)
		{
			if ((alienInstances[arg0].speed - alienTypes[27].acceleration) < 0)
			{
				alienInstances[arg0].speed = 0;
			}
			else
			{
				alienInstances[arg0].speed = alienInstances[arg0].speed - alienTypes[27].acceleration;
			}
		}
		else
		{
			alienTypes[27].defaultSpeed = 0x280;
			alienTypes[27].sideArmour = 0;
			alienTypes[27].rearArmour = 0;
		}
		{
			if ((((highAlert != 0) && (alienInstances[arg0].hitPoints < (alienTypes[27].healthMeterSize >> 1))) && (!(D_80052A8C & 1))) && (gameState & 3))
			{
				CreateSpurtEffect(alienInstances[arg0].positionX, alienInstances[arg0].positionY, alienInstances[arg0].positionZ, 0, -0x7F, 0, 0x14, 0xC, 8, 0xFF, D_8013E3C0_14D370[currentLevel - 1].r, D_8013E3C0_14D370[currentLevel - 1].g, D_8013E3C0_14D370[currentLevel - 1].b, 0xFF);
			}
			if ((alienInstances[arg0].flags & 0x80000000) && (gameState & 3))
			{
				CreateSpurtEffect(alienInstances[arg0].positionX, alienInstances[arg0].positionY, alienInstances[arg0].positionZ, 0, 0x7F, 0, 0x78, 0xA, 0xA, 0xFF, D_8013E3C0_14D370[currentLevel - 1].r, D_8013E3C0_14D370[currentLevel - 1].g, D_8013E3C0_14D370[currentLevel - 1].b, 0xFF);
			}
		}
	}
	if ((parent->flags & ALIEN_FLAG_UNKG) && ((alienInstances[arg0].unk2C % 3) == 0))
	{
		func_800A9738_B86E8(arg0, 0x80000000);
	}
	func_800A92E0_B8290(arg0, 0xF000);
	func_800A9F34_B8EE4(arg0);
}

// Attack logic/behavior? used by all 4 Crab arms
s32 func_802DB16C_193C7C(u8 arg0, Unk8014DD50 **arg1, Unk8014DD50 **arg2)
{
	u8 sp9F;
	s32 sp98;
	s32 sp94;
	s32 sp90;
	s32 sp8C;
	s32 sp88;
	s32 sp84;
	s32 sp80;
	u8 result;
	s16 nodes[3];
	f32 randomBase;
	f32 sp70;
	s32 nodeIndex;
	s32 new_var;
	s16 pad0;
	sp9F = alienInstances[arg0].typeIndex;
	nodeIndex = alienInstances[arg0].rootJointIndex;
	sp8C = nodeIndex;
	nodes[2] = nodeIndex;
	nodes[0] = D_8014DD50[sp8C].unkC;
	nodes[1] = D_8014DD50[nodes[0]].unkC;
	if (alienInstances[arg0].flags & ALIEN_FLAG_UNKF)
	{
		result = func_80081F18_90EC8(arg0, 3, 4, &nodes[0], arg1);
		if (result == 4)
		{
			alienInstances[arg0].flags &= ~ALIEN_FLAG_UNKF;
		}
		if ((alienInstances[arg0].animCounter == 2) && (D_8014DD50[nodes[0]].unkE == 0))
		{
			func_80128504_1374B4(&alienInstances[arg0], 1, &sp88, &sp84, &sp80);
			func_800DEE5C_EDE0C(sp88, sp84 + 5, sp80, 0x50, 0xA);
			func_800DEA08_ED9B8(sp88, sp84, sp80, 0x1C2, 8, 6, 0x28, 0xDC, 0xA6, 0x85, 0x2F);
			CreateDirectionalSparksEffect(sp88, sp84, sp80, 0, 0x7F, 0, 0x78, 0xFF, 0x3C, 0x14, 0x6A, 0x53, 0);
			func_80137468_146418(arg0, 0x259);
			func_80135D44_144CF4(sp88, sp84, sp80, 5.0f);
			if (func_800879A4_96954(arg0, 0x50, 1))
			{
				func_80122524_1314D4(CurrentPlayerVehicle, 0x7D0, alienInstances[arg0].positionX, alienInstances[arg0].positionZ);
				if (CurrentPlayerVehicle->typeIndex)
				{
					func_80137468_146418(arg0, 0x258);
					sp70 = ((f32)sins(alienInstances[arg0].facing + 0x4000)) / 32768.0;
					randomBase = -(((f32)coss(alienInstances[arg0].facing + 0x4000)) / 32768.0);
					CreateDirectionalSparksEffect(CurrentPlayerVehicle->positionX, CurrentPlayerVehicle->positionY, CurrentPlayerVehicle->positionZ, sp70 * 127.0f, -0x50, randomBase * 127.0f, 0xB4, 0xFF, 0x28, 0x14, 0xFF, 0xFF, 0xC8);
					return 1;
				}
			}
			else
			{
				sp94 = CurrentPlayerVehicle->positionX - sp88;
				sp90 = CurrentPlayerVehicle->positionZ - sp80;
				sp8C = 0x127690;
				nodeIndex = SQ(sp94) + SQ(sp90);
				if (sp8C > nodeIndex)
				{
					sp8C -= nodeIndex;
					if (!(CurrentPlayerVehicle->flags & VEHICLE_FLAG_AIRBORNE))
					{
						sp94 = alienInstances[alienInstances[arg0].parentIndex].positionX - CurrentPlayerVehicle->positionX;
						sp90 = alienInstances[alienInstances[arg0].parentIndex].positionZ - CurrentPlayerVehicle->positionZ;
						func_80102DDC_111D8C(
							CurrentPlayerVehicle,
							Atan2s(-sp94, -sp90),
							(sp8C / 295.41015625f) + 8192.0f,
							(sp8C * 0x32) / 1210000.0f);
						CurrentPlayerVehicle->yawVelocity = 1000 - (func_800038E0_44E0() % 2000);
						CurrentPlayerVehicle->rollVelocity = 1000 - (func_800038E0_44E0() % 2000);
						CurrentPlayerVehicle->pitchVelocity = 1000 - (func_800038E0_44E0() % 2000);
					}
				}
			}
		}
		return 1;
	}
	if (alienInstances[arg0].flags & ALIEN_FLAG_UNKD)
	{
		result = func_80081F18_90EC8(arg0, 3, 3, &nodes[0], arg1);
		if (result == 3)
		{
			alienInstances[arg0].flags &= ~ALIEN_FLAG_UNKD;
		}
		if (result == 2)
		{
			func_80137468_146418(arg0, 0x131);
			if ((!(CurrentPlayerVehicle->flags & VEHICLE_FLAG_AIRBORNE)) && func_800879A4_96954(arg0, 0x50, 0))
			{
				sp94 = CurrentPlayerVehicle->positionX - alienInstances[arg0].positionX;
				sp90 = CurrentPlayerVehicle->positionZ - alienInstances[arg0].positionZ;
				if ((sp9F == ALIEN_GREECE_CRAB_UPPER_LEFT_ARM) || (sp9F == ALIEN_GREECE_CRAB_UPPER_RIGHT_ARM))
				{
					sp98 = 0x3C;
				}
				else
				{
					sp98 = 0x2A;
				}
				if (CurrentPlayerVehicle->typeIndex == VEHICLE_ADAM)
				{
					func_80123AC4_132A74(CurrentPlayerVehicle);
				}
				else
				{
					func_80122524_1314D4(CurrentPlayerVehicle, 0x3E8, alienInstances[arg0].positionX, alienInstances[arg0].positionZ);
				}
				func_80137468_146418(arg0, 0x258);
				func_80102D00_111CB0(CurrentPlayerVehicle, sp94 / 20.0f, sp98, sp90 / 20.0f);
				sp70 = ((f32)sins(alienInstances[arg0].facing + 0x4000)) / 32768.0;
				randomBase = -(((f32)coss(alienInstances[arg0].facing + 0x4000)) / 32768.0);
				CreateDirectionalSparksEffect(CurrentPlayerVehicle->positionX, CurrentPlayerVehicle->positionY, CurrentPlayerVehicle->positionZ, sp70 * 127.0f, -0x50, randomBase * 127.0f, 0xB4, 0xFF, 0x28, 0x14, 0xFF, 0xFF, 0xC8);
				CurrentPlayerVehicle->yawVelocity = 1000 - ((func_800038E0_44E0() * 2000) / 0x10000);
				CurrentPlayerVehicle->rollVelocity = 1000 - ((func_800038E0_44E0() * 2000) / 0x10000);
				CurrentPlayerVehicle->pitchVelocity = 1000 - ((func_800038E0_44E0() * 2000) / 0x10000);
				alienInstances[arg0].animCounter = 0;
				alienInstances[arg0].flags &= ~ALIEN_FLAG_UNKD;
				alienInstances[arg0].flags |= ALIEN_FLAG_UNKE;
				D_8014DD50[nodes[0]].unkE = 0;
			}
		}
		return 1;
	}
	if (alienInstances[arg0].flags & ALIEN_FLAG_UNKE)
	{
		result = func_80081F18_90EC8(arg0, 3, 2, &nodes[0], arg2);
		if (result == 2)
		{
			alienInstances[arg0].flags &= ~ALIEN_FLAG_UNKE;
		}
		return 1;
	}
	return 0;
}

// Crab Lower Left Arm (type 0x1C) behavior/updates specs.unk48 and unk4C both
void func_802DBA00_194510(u8 arg0) {
	s32 pad0;
	u8 otherIndex;
	s32 pad1;
	s32 pad2;
	s32 pad3;

	otherIndex = alienInstances[arg0].parentIndex;
	func_800A93A4_B8354(arg0, -0xBB, 0x22, 0x147);
	D_8014DD50[alienInstances[arg0].rootJointIndex].unk4 = -0x96;
	if (func_802DB16C_193C7C(arg0, &D_802DDE18_196928, &D_802DDE24_196934) == 0) {
		if ((func_800038E0_44E0() % 100) == 0) {
			if (((BH_ABS(CurrentPlayerVehicle->positionX - alienInstances[arg0].positionX) >
				 BH_ABS(CurrentPlayerVehicle->positionZ - alienInstances[arg0].positionZ))
				? BH_ABS(CurrentPlayerVehicle->positionX - alienInstances[arg0].positionX)
				: BH_ABS(CurrentPlayerVehicle->positionZ - alienInstances[arg0].positionZ)) < 0x320 &&
				!(*(s32 *) ((u8 *) &alienInstances[otherIndex] + 0x45) & 0x8000)) {
				alienInstances[arg0].animCounter = 0;
				alienInstances[arg0].flags |= ALIEN_FLAG_UNKD;
			}
		}
	}
}

// Crab Lower Left Arm (type 0x1C) attachment to main body?
void func_802DBB88_194698(u8 arg0) {
	func_800A93A4_B8354(arg0, -0xBB, 0x22, 0x147);
}

// Crab Upper Left Arm (type 0x1D) behavior/updates specs.unk48 and unk4C both
void func_802DBBBC_1946CC(u8 arg0) {
	s32 pad0;
	u8 otherIndex;
	u8 pad1;
	s32 var_v0;
	s32 flagValue;
	s32 distanceThreshold;

	otherIndex = alienInstances[arg0].parentIndex;
	pad1 = otherIndex;
	func_800A93A4_B8354(arg0, -0x88, 0x32, 0xD4);
	D_8014DD50[alienInstances[arg0].rootJointIndex].unk4 = -0x96;
	if ((alienInstances[otherIndex].flags & ALIEN_FLAG_UNKD) != ALIEN_FLAG_UNKD) {
		var_v0 = func_802DB16C_193C7C(arg0, &D_802DE0A8_196BB8, &D_802DE0B4_196BC4);
		flagValue = 0x1000;
		distanceThreshold = 0x320;
	} else {
		var_v0 = func_802DB16C_193C7C(arg0, &D_802DE0C0_196BD0, &D_802DE0B4_196BC4);
		flagValue = 0x4000;
		distanceThreshold = 0x7D0;
	}

	if (var_v0 != 0) {
		return;
	}

	if ((func_800038E0_44E0() % 100) == 0) {
		if (((BH_ABS(CurrentPlayerVehicle->positionX - alienInstances[arg0].positionX)) >
				(BH_ABS(CurrentPlayerVehicle->positionZ - alienInstances[arg0].positionZ))
				? (BH_ABS(CurrentPlayerVehicle->positionX - alienInstances[arg0].positionX))
				: (BH_ABS(CurrentPlayerVehicle->positionZ - alienInstances[arg0].positionZ))) < distanceThreshold &&
			!(*(s32 *) ((u8 *) &alienInstances[pad1] + 0x45) & 0x8000)) {
			alienInstances[arg0].animCounter = 0;
			alienInstances[arg0].flags |= flagValue;
		}
	}
}

// Crab Upper Left Arm (type 0x1D) attachment to main body?
void func_802DBDA8_1948B8(u8 arg0) {
	func_800A93A4_B8354(arg0, -0x88, 0x32, 0xD4);
}

// Crab Lower Right Arm (type 0x1E) behavior/updates specs.unk48 and unk4C both
void func_802DBDDC_1948EC(u8 arg0) {
	u8 otherIndex;
	AlienInstance *alien;

	alien = &alienInstances[arg0];
	otherIndex = alien->parentIndex;
	func_800A93A4_B8354(arg0, 0xBB, 0x24, 0x145);
	D_8014DD50[alien->rootJointIndex].unk4 = -0x96;
	if (func_802DB16C_193C7C(arg0, &D_802DDF00_196A10, &D_802DDF0C_196A1C) == 0) {
		if ((func_800038E0_44E0() % 100) == 0) {
			if (((BH_ABS(CurrentPlayerVehicle->positionX - alien->positionX)) >
				 (BH_ABS(CurrentPlayerVehicle->positionZ - alien->positionZ))
				 ? (BH_ABS(CurrentPlayerVehicle->positionX - alien->positionX))
				 : (BH_ABS(CurrentPlayerVehicle->positionZ - alien->positionZ))) < 0x320 &&
				!(*(s32 *) ((u8 *) &alienInstances[otherIndex] + 0x45) & 0x8000)) {
				alien->animCounter = 0;
				alien->flags |= ALIEN_FLAG_UNKD;
			}
		}
	}
}

// Crab Lower Right Arm (0x1E) attachment to main body?
void func_802DBF64_194A74(u8 arg0) {
	func_800A93A4_B8354(arg0, 0xBB, 0x24, 0x145);
}

// Crab Upper Right Arm (type 0x1F) behavior/updates specs.unk48 and unk4C both
void func_802DBF98_194AA8(u8 arg0)
{
	s32 pad0;
	u8 otherIndex;
	u8 pad1;
	s32 var_v0;
	s32 flagValue;
	s32 distanceThreshold;

	otherIndex = alienInstances[arg0].parentIndex;
	pad1 = otherIndex;
	func_800A93A4_B8354(arg0, 0x99, 0x32, 0xD4);
	D_8014DD50[alienInstances[arg0].rootJointIndex].unk4 = -0x96;
	if ((alienInstances[otherIndex].flags & ALIEN_FLAG_UNKF) != ALIEN_FLAG_UNKF)
	{
		var_v0 = func_802DB16C_193C7C(arg0, &D_802DE25C_196D6C, &D_802DE268_196D78);
		flagValue = 0x1000;
		distanceThreshold = 0x320;
	}
	else
	{
		var_v0 = func_802DB16C_193C7C(arg0, &D_802DE274_196D84, &D_802DE268_196D78);
		flagValue = 0x4000;
		distanceThreshold = 0x7D0;
	}

	if (var_v0 == 0)
	{
		if ((func_800038E0_44E0() % 100) == 0)
		{
			if (((BH_ABS(CurrentPlayerVehicle->positionX - alienInstances[arg0].positionX)) >
						 (BH_ABS(CurrentPlayerVehicle->positionZ - alienInstances[arg0].positionZ))
					 ? (BH_ABS(CurrentPlayerVehicle->positionX - alienInstances[arg0].positionX))
					 : (BH_ABS(CurrentPlayerVehicle->positionZ - alienInstances[arg0].positionZ))) < distanceThreshold &&
				!(*(s32 *)((u8 *)&alienInstances[pad1] + 0x45) & 0x8000))
			{
				alienInstances[arg0].animCounter = 0;
				alienInstances[arg0].flags |= flagValue;
			}
		}
	}
}

// Crab Upper Right Arm (type 0x1F) attachment to main body?
void func_802DC184_194C94(u8 arg0) {
	func_800A93A4_B8354(arg0, 0x99, 0x32, 0xD4);
}

// AI - Alien death explosion effect
// unreferenced?
void func_802DC1B8_194CC8(u8 arg0, s32 arg1) {
	s32 nodeId;
	s32 sp40;
	s32 sp3C;
	s32 sp38;

	if (alienInstances[arg0].flags & (ALIEN_FLAG_ACTIVATION_PENDING | ALIEN_FLAG_IN_ACTIVE_LIST)) {
		nodeId = D_8014DD50[alienInstances[arg0].rootJointIndex].unkC;
		func_80128428_1373D8(&alienInstances[arg0],
			D_8014DD50[nodeId].unk0 / 2,
			D_8014DD50[nodeId].unk2 / 2,
			D_8014DD50[nodeId].unk4 / 2,
			&sp40, &sp3C, &sp38);
		func_800DF038_EDFE8((s16)sp40, (s16)sp3C, (s16)sp38,
			alienTypes[alienInstances[arg0].typeIndex].collisionRadius, arg1, 0);
	}
}

// Death effects for all 4 Crab arms
void func_802DC2E4_194DF4(u8 arg0)
{
	s16 unkC;
	s16 sp5C;
	s32 sp50[3];
	s16 sp48[3];
	s32 padMid; // unused - reserves the 4-byte gap at sp+0x44 (must stay non-last)
	s32 sp40;
	s32 temp;

	unkC = alienInstances[arg0].rootJointIndex;
	sp5C = D_8014DD50[unkC].unkC;
	sp40 = func_8008916C_9811C(arg0, sp5C);
	sp48[0] = (((u16)D_8014DD50[unkC].unk6) - alienInstances[arg0].facing) + 0x4000;
	sp48[1] = 0;
	sp48[2] = *(u16 *)&D_8014DD50[unkC].unkA;
	func_800044D4_50D4(&D_8014DD50[sp5C], sp50, sp48);
	sp50[0] += alienInstances[arg0].positionX;
	sp50[1] += alienInstances[arg0].positionY;
	sp50[2] += alienInstances[arg0].positionZ;
	temp = func_800DF038_EDFE8((s16)sp50[0], (s16)sp50[1], (s16)sp50[2], alienTypes[alienInstances[arg0].typeIndex].collisionRadius, 0, 0);
	CreateExplosionChunk((s16)sp50[0], (s16)sp50[1], (s16)sp50[2], 0x40, temp, 0xC8, sp40, 1);

	func_80088E10_97DC0(sp5C);
	alienInstances[alienInstances[alienInstances[arg0].parentIndex].parentIndex].flags |= ALIEN_FLAG_UNKG;
	alienInstances[alienInstances[arg0].parentIndex].unk2C = 0x3C;
	alienInstances[alienInstances[arg0].parentIndex].unk1E = 6;
	func_800A9738_B86E8(alienInstances[arg0].parentIndex, 0x400000);
	alienInstances[arg0].unk2C = 0x32;
	func_80137468_146418(arg0, 0x11);
}

// Crab Arm death effects - called by all 4 arms on-death funcs
void func_802DC500_195010(u8 arg0)
{
	s16 sp9E;
	s32 new_var;
	s32 sp8C[3];
	s32 sp80[3];
	Unk800311A0 sp78;
	s16 sp70[3];
	s32 sp6C;
	s32 sp68;
	s32 sp64;
	s32 rnd6;
	u16 pad;
	u16 rnd5;
	u16 rnd4;
	u16 rnd3;
	u16 rnd2;
	u16 rnd1;

	sp78 = D_802DE2C0_196DD0;
	sp9E = alienInstances[arg0].rootJointIndex;
	if (!(alienInstances[arg0].flags & ALIEN_FLAG_DEAD))
	{
		func_802DC2E4_194DF4(arg0);
	}
	if (((arg0 + D_80052A8C) % 12U) == 0)
	{
		sp70[0] = (((u16)D_8014DD50[sp9E].unk6) - alienInstances[arg0].facing) + 0x4000;
		sp70[1] = 0;
		sp70[2] = *((u16 *)(&D_8014DD50[sp9E].unkA));
		func_800044D4_50D4(&alienInstances[arg0].targetX, sp8C, sp70);
		func_800044D4_50D4(&sp78.unk0, sp80, sp70);
		sp8C[0] += alienInstances[arg0].positionX;
		sp8C[1] += alienInstances[arg0].positionY;
		sp8C[2] += alienInstances[arg0].positionZ;
		if (gameState & 3)
		{
			rnd1 = func_800038E0_44E0();
			rnd2 = func_800038E0_44E0();
			rnd3 = func_800038E0_44E0();
			rnd4 = func_800038E0_44E0();
			rnd5 = func_800038E0_44E0();
			rnd6 = func_800038E0_44E0();
			CreateSpurtEffect(sp8C[0], sp8C[1], sp8C[2],
								(sp80[0] - (rnd1 % 20)) + 10,
								(sp80[1] - (rnd2 % 20)) + 10,
								(sp80[2] - (rnd3 % 20)) + 10,
								(rnd4 % 30) + 0x50, 8,
								(rnd5 % 10) + 10,
								(rnd6 % 55) + 35,
								D_8013E3C0_14D370[currentLevel - 1].r,
								D_8013E3C0_14D370[currentLevel - 1].g,
								D_8013E3C0_14D370[currentLevel - 1].b,
								0xFF);
		}
	}
	func_800821F0_911A0(arg0, sp9E, 4, D_802DE280_196D90);
	new_var = 2;
	if ((((D_8014F828 >= 3) && (alienInstances[arg0].unk2C < 0xFA)) || (alienInstances[alienInstances[arg0].parentIndex].flags & ALIEN_FLAG_DEAD)) && (alienInstances[arg0].unk2C >= 3))
	{
		alienInstances[arg0].unk2C = new_var;
	}
	if (alienInstances[arg0].unk2C == 2)
	{
		func_80128428_1373D8(&alienInstances[arg0], alienInstances[arg0].targetX / new_var, alienInstances[arg0].targetY / new_var, alienInstances[arg0].targetZ / 2, &sp6C, &sp68, &sp64);
		func_800DF038_EDFE8(sp6C, sp68, sp64, alienTypes[alienInstances[arg0].typeIndex].collisionRadius, 6, 0);
		D_8014F828 -= 1;
	}
}

// US func_802DC91C_19542C
// Crab Lower Left Arm (enemy type 0x1C) on-death function
void OnDeathHandlerCrabBossLowerLeftArm(u8 arg0) {
	alienInstances[arg0].targetX = -0x8D;
	alienInstances[arg0].targetY = -0x7;
	alienInstances[arg0].targetZ = 0x26;
	func_802DC500_195010(arg0);
	func_800A93A4_B8354(arg0, -0xBB, 0x22, 0x147);
}

// Crab Upper Left Arm (type 0x1D) on-death function
void func_802DC98C_19549C(u8 arg0) {
	alienInstances[arg0].targetX = -0xA8;
	alienInstances[arg0].targetY = 0xB6;
	alienInstances[arg0].targetZ = 0x39;
	func_802DC500_195010(arg0);
	func_800A93A4_B8354(arg0, -0x88, 0x32, 0xD4);
}

// Crab Lower Right Arm (type 0x1E) on-death function
void func_802DC9FC_19550C(u8 arg0) {
	alienInstances[arg0].targetX = 0x9B;
	alienInstances[arg0].targetY = -0x11;
	alienInstances[arg0].targetZ = 0x25;
	func_802DC500_195010(arg0);
	func_800A93A4_B8354(arg0, 0xBB, 0x24, 0x145);
}

// Crab Upper Right Arm (type 0x1F) on-death function
void func_802DCA6C_19557C(u8 arg0) {
	alienInstances[arg0].targetX = 0x9C;
	alienInstances[arg0].targetY = 0xCA;
	alienInstances[arg0].targetZ = 0x58;
	func_802DC500_195010(arg0);
	func_800A93A4_B8354(arg0, 0x99, 0x32, 0xD4);
}

// US func_802DCADC_1955EC
// Leviathan/"Crab Boss" on-death function
void OnDeathHandlerCrabBoss(u8 arg0)
{
	s16 tmpB;
	s16 tmpA;
	s8 obj2;
	s8 obj3;
	s8 obj4;
	s8 obj5;

	tmpB = D_8014DD50[alienInstances[arg0].rootJointIndex].unkC;
	tmpA = D_8014DD50[tmpB].unkD;
	obj2 = D_8014DD50[tmpA].unkD;
	obj3 = D_8014DD50[obj2].unkD;
	obj4 = D_8014DD50[obj3].unkD;
	obj5 = D_8014DD50[obj4].unkD;

	if (alienInstances[arg0].unk2C >= 0x51)
	{
		D_8014DD50[obj4].unk2 = 0;
		D_8014DD50[obj5].unk2 = 0;

		D_8014DD50[obj2].unk6 = (u16)(65535.0 - (((((f32)coss((u16)(D_80052A8C * 0x4E20)) / 32768.0) + 1.0) * 2000.0)));
		D_8014DD50[obj3].unk6 = (u16)(((((f32)coss((u16)(D_80052A8C * 0x4E20)) / 32768.0) + 1.0) * 2000.0));

		func_80090948_9F8F8(tmpB, 0x7D0);
		func_80090948_9F8F8(tmpA, 0x7D0);
	}
	else
	{
		D_8014DD50[obj4].unk2 = 0x7D00;
		D_8014DD50[obj5].unk2 = 0x7D00;

		if ((u16)D_8014DD50[tmpB].unkA < 0x2710)
		{
			D_8014DD50[tmpB].unkA = (u16)((u16)D_8014DD50[tmpB].unkA + 0x3E8);
		}

		if ((u16)D_8014DD50[tmpA].unkA < 0x2710)
		{
			D_8014DD50[tmpA].unkA = (u16)((u16)D_8014DD50[tmpA].unkA + 0x3E8);
		}
	}

	{
		s32 sp74;
		u16 angle;
		s32 sp6C;
		s32 sp68;
		s32 sp64;

		if (!(alienInstances[arg0].flags & ALIEN_FLAG_DEAD))
		{
			func_8012B21C_13A1CC();
			func_800A92B0_B8260();
			alienInstances[arg0].unk2C = 0x10E;
			CreateColoredExplosionEffect(alienInstances[arg0].positionX, alienInstances[arg0].positionY, alienInstances[arg0].positionZ, alienTypes[27].collisionRadius, 8);
			func_80137468_146418(arg0, 0x11);
			return;
		}

		if (alienInstances[arg0].unk2C < 0xAB)
		{
			func_800AA340_B92F0(arg0);

			if ((alienInstances[arg0].unk2C < 0x51) && (alienInstances[arg0].unk2C >= 0x29) && !(D_80052A8C & 7))
			{
				func_80128504_1374B4(&alienInstances[arg0], 1, &sp6C, &sp68, &sp64);
				angle = alienInstances[arg0].facing;

				if (gameState & 3)
				{
					CreateSpurtEffect(
						(s16)sp6C,
						(s16)sp68,
						(s16)sp64,
						(s8)(s32)((((f32)coss(angle) / 32768.0) * 100.0)),
						-0x14,
						(s32)((((f32)sins(angle) / 32768.0) * 100.0)),
						0x64,
						0xA,
						0x1E,
						0x64,
						D_8013E3C0_14D370[currentLevel - 1].r,
						D_8013E3C0_14D370[currentLevel - 1].g,
						D_8013E3C0_14D370[currentLevel - 1].b,
						0xFF);
				}
			}
		}
		else
		{
			D_80031414 = 1;

			if (alienInstances[arg0].unk2C >= 0xFA)
			{
				alienInstances[arg0].pitch -= 0xC8;
				return;
			}

			if (alienInstances[arg0].unk2C < 0xBF)
			{
				alienInstances[arg0].pitch += 0xC8;
				return;
			}

			if (((alienInstances[arg0].unk2C + 1) % 10) == 0)
			{
				func_80128504_1374B4(&alienInstances[arg0], 1, &sp6C, &sp68, &sp64);
				angle = alienInstances[arg0].facing;

				func_800DEA08_ED9B8((s16)sp6C, (s16)(sp68 + 0x32), (s16)sp64, 0xB4, 0xA, 0, 0x1E, 0xB4, 0xA0, 0x96, 0);
				CreateSpurtEffect(
					(s16)sp6C,
					(s16)(sp68 + 0x32),
					(s16)sp64,
					(s8)(s32)((((f32)coss(angle) / 32768.0) * 100.0)),
					0x50,
					(s32)((((f32)sins(angle) / 32768.0) * 100.0)),
					0x64,
					0xA,
					0x1E,
					0x64,
					0xA0,
					0x96,
					0,
					0xC8);
			}
		}
	}
}
