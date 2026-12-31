#include <ultra64.h>
#include "common.h"
#include "core/alien_parts.h"
#include "core/camera_curve.h"
#include "core/linker_symbols.h"
#include "linker/segmented_assets.h"
#include "overlay_gameplay/outside/buildingPropertyData.h"
#include "overlay_gameplay/outside/linker_symbols.h"
#include "core/17EE0.h"
#include "core/AD60.h"
#include "core/animation_channels.h"
#include "overlay_gameplay/outside/108BF0.h"
#include "overlay_gameplay/outside/1312D0.h"
#include "overlay_gameplay/outside/884C0.h"
#include "overlay_gameplay/outside/BF9C0.h"
#include "overlay_gameplay/outside/buildings.h"
#include "overlay_gameplay/outside/CFE30.h"
#include "overlay_gameplay/outside/F9230.h"
#include "overlay_gameplay/outside/7F220.h"
#include "overlay_gameplay/outside/145D70.h"
#include "overlay_gameplay/outside/1416E0.h"
#include "core/loader.h"
#include "core/53F0.h"
#include "core/12C80.h"
#include "core/1050.h"

s32 D_8013E450_14D400[3] = {
	0x00000000, 0x00000000, 0x000000FF,
};

// Weapon animation?
Unk8013E45C D_8013E45C_14D40C[10] = {
	// unk00,    unk04,    unk08,    unkC, pad0E,     unk10,           pad14,              unk18, unk1A, unk1C, unk1E
	{    -1,      -1,       -1,       1, {0,0}, 2.0f,              {0x01,0x00,0x1B,0x50},   0,     0,     0,    0   },
	{    61,      63,       60,       1, {0,0}, 1.0f,              {0x01,0x00,0x49,0xF0},  -1,    55,    38,  10400 },
	{    70,      72,       69,       2, {0,0}, 0.0f,              {0x01,0x00,0x4D,0xB0},  -12,   63,    38,  10400 },
	{    75,      76,       74,       1, {0,0}, 1.0f,              {0x01,0x00,0x4D,0xB0},  -6,    58,    38,    0   },
	{    67,      68,       66,      -1, {0,0}, -1.0f,             {0x01,0x00,0x54,0xE0},  -7,    42,    38,    0   },
	{    78,      80,       77,       1, {0,0}, 1.0f,              {0x01,0x00,0x58,0xC8},  -8,    60,    38,  8000 },
	{    35,      65,       65,       8, {0,0}, 1.0f,              {0x01,0x00,0x5C,0xC8},   0,     0,    20,    0   },
	{    83,      84,       82,       0, {0,0}, 1.0f,              {0x01,0x00,0x50,0xA0},   1,     54,    20,    0   },
	{    35,      85,       -1,      11, {0,0}, 1.0f,              {0x01,0x00,0x1B,0x50},  -15,   55,    20,    0   },
	{    70,      72,       69,       2, {0,0}, 1.0f,              {0x01,0x00,0x62,0x98},  -12,   60,    38,  10400 },
};

// death animation ids?
s32 D_8013E59C_14D54C[4] = {
	0x57, 0x58, 0x58, 0x59,
};

Unk8009E8DC D_8013E5AC_14D55C[] = {
	{0x030002F0, 0x00000805, 0x00000004, 0x00000001, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "walking"},
	{0x03000CE0, 0x00000801, 0x00000004, 0x00000000, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "running"},
	{0x0300BBF0, 0x00000005, 0x00000004, 0x00000003, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "swimming"},
	{0x0300B200, 0x00000001, 0x00000004, 0x00000000, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "swimming fast"},
	{0x0300CC50, 0x0000001A, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "swimming standup"},
	{0x0300D100, 0x0000004A, 0x00000002, 0x00000000, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "diving"},
	{0x03035A00, 0x00000005, 0x00000004, 0x00000003, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "swim underwater"},
	{0x03036070, 0x00000001, 0x00000004, 0x00000000, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "swim kick"},
	{0x0300D5B0, 0x00000049, 0x00000003, 0x00000000, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "flailing front"},
	{0x0300DB40, 0x00000049, 0x00000003, 0x00000000, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "flailing back"},
	{0x0300E0D0, 0x0000001A, 0x0000000C, 0x00000000, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "land on front"},
	{0x0300E820, 0x0000001A, 0x0000000D, 0x00000000, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "land on back"},
	{0x0300EE90, 0x0000001A, 0x00000023, 0x00000000, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "on front standup"},
	{0x0300F7A0, 0x0000001A, 0x00000023, 0x00000000, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "on back standup"},
	{0x03014610, 0x0000010A, 0x00000023, 0x00000000, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "turn right"},
	{0x03014160, 0x0000010A, 0x00000023, 0x00000000, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "turn left"},
	{0x030409D0, 0x0000000A, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "run turn left"},
	{0x03040BE0, 0x0000000A, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "run turn right"},
	{0x03012050, 0x00001042, 0x00000023, 0x00000004, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "shot"},
	{0x030127A0, 0x00001042, 0x00000023, 0x00000004, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "shot lefthand"},
	{0x03013800, 0x00001042, 0x00000023, 0x00000004, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "shot back"},
	{0x03012E10, 0x00001042, 0x00000023, 0x00000004, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "shot right hand"},
	{0x030393C0, 0x0000084A, 0x00000023, 0x00000004, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "roll left"},
	{0x03039CD0, 0x0000084A, 0x00000023, 0x00000004, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "roll right"},
	{0x0303AFD0, 0x0000084A, 0x00000023, 0x00000004, 0x000000B4, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "roll forward"},
	{0x0302F0F0, 0x00000842, 0x00000021, 0x00000004, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "blasthit1"},
	{0x0302F760, 0x00000842, 0x00000021, 0x00000004, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "blasthit2"},
	{0x0302FEB0, 0x00000842, 0x00000021, 0x00000004, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "blasthit3"},
	{0x03030600, 0x00000842, 0x00000021, 0x00000004, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "blasthit4"},
	{0x03030C70, 0x00000842, 0x00000021, 0x00000004, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "blasthit5"},
	{0x030312E0, 0x00000842, 0x00000021, 0x00000004, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "blasthit6"},
	{0x03031950, 0x00000842, 0x00000021, 0x00000004, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "blasthit7"},
	{0x030320A0, 0x00000842, 0x00000021, 0x00000004, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "blasthit8"},
	{0x0303A6C0, 0x0000084A, 0x00000023, 0x00000004, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "get up from back"},
	{0x0300C5E0, 0x00000001, 0x00000003, 0x00000000, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "tread water"},
	{0x03000000, 0x00004801, 0x00000004, 0x00000000, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "default"},
	{0x03013E70, 0x00000011, 0x00000008, 0x00000000, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "tired"},
	{0x03035390, 0x00000002, 0x00000024, 0x00000000, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "tired insert"},
	{0x03014AC0, 0x00000002, 0x00000024, 0x00000000, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "wipe visor"},
	{0x030109C0, 0x00000002, 0x00000024, 0x00000000, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "bored"},
	{0x030100B0, 0x0000001A, 0x00000023, 0x00000000, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "back flip"},
	{0x030113C0, 0x00000002, 0x00000023, 0x00000000, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "wasp kak"},
	{0x03002E80, 0x00000002, 0x00000023, 0x00000000, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "cock gun"},
	{0x03028E20, 0x0000001A, 0x00000023, 0x00000000, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "quick draw"},
	{0x030298F0, 0x00000002, 0x00000023, 0x00000000, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "crane kick"},
	{0x0302A2E0, 0x00000002, 0x00000023, 0x00000000, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "karate"},
	{0x0302AA30, 0x00000002, 0x00000023, 0x00000000, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "itch"},
	{0x0302B260, 0x00000002, 0x00000023, 0x00000000, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "scottish"},
	{0x030016D0, 0x00000058, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "use comm-link"},
	{0x0302C190, 0x00000008, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "victory"},
	{0x0302C720, 0x00000008, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "beacon hit"},
	{0x0302CE70, 0x00000008, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "bitten"},
	{0x0302D4E0, 0x00000008, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "crate break"},
	{0x03036CC0, 0x0000004A, 0x00000023, 0x00000000, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "door locked"},
	{0x030368F0, 0x0000084A, 0x00000023, 0x00000000, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "door open"},
	{0x03038430, 0x0000084A, 0x00000023, 0x00000000, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "garage open"},
	{0x03037830, 0x0000004A, 0x00000023, 0x00000000, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "holster obj"},
	{0x0302DC30, 0x00000008, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "dust off"},
	{0x03036360, 0x00000008, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "tremor"},
	{0x03045630, 0x0000004A, 0x00000023, 0x00000000, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "land"},
	{0x030035D0, 0x0000243A, 0x0000003F, 0x00000000, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "drawing gun"},
	{0x03038B80, 0x00000414, 0x00000000, 0x0000003E, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "aiming gun UP"},
	{0x03038CB0, 0x00000410, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "aiming gun D"},
	{0x03038DE0, 0x000000BD, 0x00000000, 0x00000040, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "shootig gun"},
	{0x030390D0, 0x000000B8, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "shooting gun"},
	{0x03009510, 0x000000DA, 0x00000023, 0x00000000, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "laying bomb"},
	{0x030039A0, 0x0000243A, 0x00000044, 0x00000000, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "drawing macgun"},
	{0x030040F0, 0x00000418, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "aiming macgun"},
	{0x030040F0, 0x000000B9, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "shooting macgun"},
	{0x030043E0, 0x0000243A, 0x00000048, 0x00000000, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "drawing shot gun"},
	{0x030047B0, 0x00000414, 0x00000000, 0x00000047, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "aim shotgun"},
	{0x030048E0, 0x00000410, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "aim shotgunD"},
	{0x03004A10, 0x000000BD, 0x00000000, 0x00000049, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "shoot shotgunUp"},
	{0x030054E0, 0x000000B8, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "shoot shotgunD"},
	{0x03005FB0, 0x0000243A, 0x0000004C, 0x00000000, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "drawing rifle"},
	{0x03005FB0, 0x00000438, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "aiming rifle"},
	{0x03006380, 0x000000B9, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "shooting winchester"},
	{0x03006990, 0x0000243A, 0x00000050, 0x00000000, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "drawing rocket"},
	{0x030076A0, 0x00000414, 0x00000000, 0x0000004F, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "aim rocket"},
	{0x030077D0, 0x00000410, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "aim rocketD"},
	{0x03007900, 0x000000AD, 0x00000000, 0x00000051, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "shoot rocketUp"},
	{0x030082F0, 0x000000A8, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "shoot rocketD"},
	{0x03037540, 0x0000243A, 0x00000054, 0x00000000, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "drawing shield"},
	{0x03037410, 0x00000438, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "aiming shield"},
	{0x03037410, 0x000000B9, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "shooting shield"},
	{0x0303B640, 0x000000DA, 0x00000023, 0x00000000, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "throw grenade"},
	{0x03009FE0, 0x000008B9, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "run pistol"},
	{0x03014E10, 0x00000058, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "squashed"},
	{0x03015D30, 0x00000858, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "shot dead"},
	{0x03016870, 0x00000058, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "drowning"},
	{0x0302E540, 0x00000058, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "heart attack"},
	{0x0300A9D0, 0x00004058, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "enter vehicle"},
	{0x03008CE0, 0x00004058, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "exit boat"},
	{0x03047DF0, 0x0000084A, 0x00000023, 0x00000000, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "exit building"},
	{0x03037CE0, 0x00000059, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "jump"},
	{0x03045AE0, 0x00000818, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "black adam powerup"},
	{0x03047160, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00, {0x00, 0x00, 0x00}, 0x00000000, "Start Greece 1"},
	{0x03000000, 0x00000800, 0x00000000, 0x00000000, 0x00000000, 0x00000001, 0x00, {0x00, 0x00, 0x00}, 0x00000061, "Cut default"},
	{0x03014610, 0x0000010A, 0x00000023, 0x00000000, 0x00000000, 0x00000001, 0x00, {0x00, 0x00, 0x00}, 0x00000061, "Cut turn right"},
	{0x03014160, 0x0000010A, 0x00000023, 0x00000000, 0x00000000, 0x00000001, 0x00, {0x00, 0x00, 0x00}, 0x00000061, "Cut turn left"},
	{0x0300C5E0, 0x0000010A, 0x00000023, 0x00000000, 0x00000000, 0x00000001, 0x00, {0x00, 0x00, 0x00}, 0x00000064, "Cut swim turn"},
	{0x03000CE0, 0x00000801, 0x00000004, 0x00000000, 0x00000000, 0x00000001, 0x64, {0x00, 0x00, 0x00}, 0x00000065, "RunToShield"},
	{0x03001B80, 0x00000800, 0x00000000, 0x00000000, 0x00000000, 0x00000001, 0x00, {0x00, 0x00, 0x00}, 0x00000023, "JumpToShield"},
	{0x0300B200, 0x00000001, 0x00000004, 0x00000000, 0x00000000, 0x00000001, 0x64, {0x00, 0x00, 0x00}, 0x00000067, "SwimToShield"},
	{0x03002730, 0x00000800, 0x00000000, 0x00000000, 0x00000000, 0x00000001, 0x00, {0x00, 0x00, 0x00}, 0x00000022, "DiveToShield"},
	{0x030016D0, 0x00000001, 0x00000000, 0x00000000, 0x00000000, 0x00000001, 0x05, {0x00, 0x00, 0x00}, 0x0000006A, "Cut Scene 1 Start"},
	{0x03000CE0, 0x00000801, 0x00000004, 0x00000000, 0x00000000, 0x00000001, 0x02, {0x00, 0x00, 0x00}, 0x0000006B, "Cut Scene 1A"},
	{0x030035D0, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000001, 0x00, {0x00, 0x00, 0x00}, 0x0000006C, "Cut Scene 1B"},
	{0x03002E80, 0x00000001, 0x00000000, 0x00000000, 0x00000000, 0x00000001, 0x05, {0x00, 0x00, 0x00}, 0x0000006D, "Cut Scene 1C"},
	{0x03002E80, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000001, 0x00, {0x00, 0x00, 0x00}, 0x00000023, "Cut Scene 1D"},
};


f32 D_8013FC04_14EBB4[2] = {0.0f, 0.0f};

void func_800EA280_F9230(void) { weaponSelect = 0; D_80157E7C = 4; }

void func_800EA298_F9248(s16 arg0) {
	s16 temp = 0xC000 - arg0;
	D_80157A40 = temp;
}

void func_800EA2B0_F9260(s32 arg0) { D_801575DC = arg0; }

// If not in vehicle, play the scottish dance animation.
// US func_800EA2BC_F926C (src: GUESS, high)
// EU func_800EA2EC_F9DCC
void PlayScottishDanceAnimation(void)
{
	if (currentPlayerVehicle->typeIndex == VEHICLE_ADAM)
	{
		func_800EB534_FA4E4(&D_80157600, ANIM_SCOTTISH, 0, 0);
	}
}

void func_800EA2FC_F92AC(s16 arg0)
{
	if (arg0 >= 0x6E)
	{
		func_8000CDFC_D9FC(D_80157600.unk404, D_80157600.channels, 0x10, D_8013E5AC_14D55C[35].unk0, 1);
		return;
	}
	if ((arg0 == D_80157600.unk40C) && (((Unk8007F878_404 *)D_80157600.unk404)->unkE50 != 0))
	{
		return;
	}
	D_80157600.unk40C = arg0;
	func_8000CDFC_D9FC(D_80157600.unk404, D_80157600.channels, 0x10, D_8013E5AC_14D55C[arg0].unk0, 1);
	if (D_8013E5AC_14D55C[arg0].unk4 & 1)
	{
		func_8000D278_DE78(D_80157600.unk404, D_80157600.channels, 0x10, D_8013E5AC_14D55C[arg0].unk8);
	}
}

void *func_800EA3E8_F9398(s16 arg0) {
	if (arg0 >= 0x6E) {
		return "NO ANIM STORED";
	}
	return D_8013E5AC_14D55C[arg0].pad20;
}

// guess_initAnimations
void func_800EA434_F93E4(void)
{
	f32 temp_zero;
	D_8004818C = 0;
	D_80157600.unk404 = func_8000C6F4_D2F4();
	D_80157600.unk408 = func_8000C6F4_D2F4();
	D_80157600.unk410 = 1.0f;
	D_80157A34 = 0;
	func_8000C790_D390(D_80157600.channels, D_8003BAE0_3C6E0, 0x10);
	temp_zero = 0.0f;
	D_80157600.unk40C = 0x27;
	func_800EB534_FA4E4(&D_80157600, ANIM_DEFAULT, 7, temp_zero);
	D_80157600.channels[0].posY = 145.0f;
	D_80157600.channels[0].posX = 0.0f;
	D_80157600.channels[0].posZ = 0.0f;
	D_801575D0 = 0;
	playerStateFlags = PLAYER_STATE_FLAG_MOVING;
	D_801575DC = (s32)weaponSelect;
	D_80157A38 = 2;
	D_80157A3C = 0x40;
	D_80157A48.unk404 = func_8000C6F4_D2F4();
	D_80157A48.unk408 = func_8000C6F4_D2F4();
	D_80157A48.unk410 = 1.0f;
	func_8000C790_D390(D_80157A48.channels, D_8003BAE0_3C6E0, 0x10);
	D_80157E70 = 0;
	D_80157A48.channels[0].posY = 145.0f;
	D_80157A48.channels[0].posX = 0.0f;
	D_80157A48.channels[0].posZ = 0.0f;
	D_80157A48.unk40C = 0x27;
	func_800EB534_FA4E4(&D_80157A48, ANIM_DEFAULT, 7, 0.0f);
	D_801575E0.unk0 = 0;
	D_801575E0.unk2 = 0;
	D_801575E0.unk4 = 0;
	D_801575E0.unk6 = 0;
	D_801575E0.unk8 = 0;
	D_801575E0.unkA = 0;
	D_801575E0.unkC = 0;
	D_801575E0.unkE = 0;
	D_801575E0.unk10 = 0;
	D_801575E0.unk12 = 0;
	D_801575E0.unk14 = 0;
	D_801575E0.unk16 = 0;
}

void func_800EA5B8_F9568(void) {
	func_8000C764_D364(D_80157600.unk404);
	func_8000C764_D364(D_80157600.unk408);
	func_8000C764_D364(D_80157A48.unk404);
	func_8000C764_D364(D_80157A48.unk408);
	D_80048188 = 0;
}

f32 func_800EA604_F95B4(s16 *arg0, Vec3f *arg1) {
	f32 diffX;
	s32 pad0;
	f32 diffY;
	f32 diffZ;
	f32 result;
	s32 angle;

	diffX = arg1->x - arg0[0] / 4;
	diffY = arg1->y - (arg0[1] / 4 + 14);
	diffZ = arg1->z - arg0[2] / 4;
	angle = Atan2s(sqrtf(diffX * diffX + diffZ * diffZ), (diffY >= 0.0f) ? diffY : -diffY);
	if (diffY < 0.0f) {
		result = (f32)((f32)((f32)(((f32)(angle & 0xFFFF) * 180.0) / 32768.0) / 40.0) * 0.5 + 0.5);
	} else {
		result = (f32)(0.5 - (f32)((f32)(((f32)(angle & 0xFFFF) * 180.0) / 32768.0) / 40.0) * 0.5);
	}
	if (result < 0.0f) result = 0.0f;
	if (result > 1.0f) result = 1.0f;
	return result;
}

s32 func_800EA7DC_F978C(s16 arg0, Vec3f *arg1, Vec3f *arg2, s32 arg3, f32 arg4) {
	s32 temp_v1;
	s32 var_a0;
	s32 var_v0;
	s32 var_v0_2;

	temp_v1 = (arg3 & 0xFFFF) - (Atan2s(arg1->z - arg2->z, arg1->x - arg2->x) & 0xFFFF);
	var_a0 = temp_v1;
	if (temp_v1 >= 0) {
		var_v0 = temp_v1;
	} else {
		var_v0 = -temp_v1;
	}
	if (var_v0 >= 0x8001) {
		if (temp_v1 > 0) {
			var_a0 = temp_v1 - 0x10000;
		} else {
			var_a0 = temp_v1 + 0x10000;
		}
	}
	if (var_a0 >= 0) {
		var_v0_2 = var_a0;
	} else {
		var_v0_2 = -var_a0;
	}
	if (var_v0_2 < (s16) (s32) ((f64) ((arg4 / 2) * 32768.0f) / 180.0)) {
		return 0;
	}
	if (var_a0 >= 0) {
		if (arg0 >= -4) {
			return 2;
		}
	} else {
		if ((var_a0 < 0) && (arg0 < 5)) {
			return 1;
		}
	}
	return 0;
}

void func_800EA8F8_F98A8(VehicleInstance *arg0, s16 arg1, f32 arg2) {
	s32 abs_diff;
	s32 v1;
	s32 step;
	s32 neg_step;

	D_8015757C = 0;

	v1 = (s16)(arg0->direction - arg1);

	if (v1 >= 0) {
		abs_diff = v1;
	} else {
		abs_diff = -v1;
	}

	if (abs_diff >= 0xA001) {
		D_8015757C = 1;
		v1 = (s16)(arg0->direction - arg1);
	}

	if ((v1 < -0x4000) && (D_80157600.unk40C != 0xE) && !(playerStateFlags & PLAYER_STATE_FLAG_SWIMMING)) {

		if (D_8013E5AC_14D55C[D_80157600.unk40C].unk4 & 0x20) {
			D_8013E5AC_14D55C[14].unk4 |= 0x20;
		} else {
			D_8013E5AC_14D55C[14].unk4 &= ~0x20;
		}

		if (!(D_8013E5AC_14D55C[D_80157600.unk40C].unk4 & 0x100)) {
			D_8013E5AC_14D55C[14].unk8 = D_80157600.unk40C;
		} else {
			D_8013E5AC_14D55C[14].unk8 = D_8013E5AC_14D55C[D_80157600.unk40C].unk8;
		}

		func_800EB534_FA4E4(&D_80157600, ANIM_TURN_RIGHT, 0, 0);

		D_801575D4 = (s16)(arg1 - arg0->direction) / 7;
		v1 = (s16)(arg0->direction - arg1);
	} else if ((v1 >= 0x4001) && (D_80157600.unk40C != 0xF) && !(playerStateFlags & PLAYER_STATE_FLAG_SWIMMING)) {

		if (D_8013E5AC_14D55C[D_80157600.unk40C].unk4 & 0x20) {
			D_8013E5AC_14D55C[15].unk4 |= 0x20;
		} else {
			D_8013E5AC_14D55C[15].unk4 &= ~0x20;
		}

		if (!(D_8013E5AC_14D55C[D_80157600.unk40C].unk4 & 0x100)) {
			D_8013E5AC_14D55C[15].unk8 = D_80157600.unk40C;
		} else {
			D_8013E5AC_14D55C[15].unk8 = D_8013E5AC_14D55C[D_80157600.unk40C].unk8;
		}

		func_800EB534_FA4E4(&D_80157600, ANIM_TURN_LEFT, 0, 0);

		D_801575D4 = (s16)(arg0->direction - arg1) / 7;
		v1 = (s16)(arg0->direction - arg1);
	} else {

		if (!(D_8013E5AC_14D55C[D_80157600.unk40C].unk4 & 0x100)) {
			D_801575D4 = 0x5DC;
			v1 = (s16)(arg0->direction - arg1);
		}
	}

	step = D_801575D4;
	neg_step = -step;

	if (v1 < neg_step) {
		arg0->direction = arg0->direction + step;
	} else if (step < v1) {
		arg0->direction = arg0->direction - step;
	} else {
		arg0->direction = arg1;
	}
}

void func_800EABE0_F9B90(VehicleInstance *arg0)
{
	Vec3f sp2C;
	s16 sp2A;
	s16 temp_v0;
	f32 temp_f2;
	UnkF9230TypeView *type;

	sp2C.x = D_80159020->positionX / 4;
	sp2C.y = D_80159020->positionY / 4;
	sp2C.z = D_80159020->positionZ / 4;
	temp_f2 = func_800EA604_F95B4(&arg0->positionX, &sp2C);
	temp_v0 = D_8013E45C_14D40C[D_801575DC].unk1E;
	sp2A = (s16)(temp_v0 * (1.0f - temp_f2) + -temp_v0 * temp_f2);
	type = func_800FAFB8_109F68(arg0);
	type->unk20 = D_8013E45C_14D40C[D_801575DC].unk18;
	type->unk22 = ((f32)D_8013E45C_14D40C[D_801575DC].unk1A * 64.0) / (f32)D_80157A3C + ((f32)sins(sp2A) / 32768.0) * D_8013E45C_14D40C[D_801575DC].unk1C;
	type->unk24 = D_8013E45C_14D40C[D_801575DC].unk1C * ((f32)coss(sp2A) / 32768.0);
}

void func_800EADF8_F9DA8(VehicleInstance *arg0, s16 arg1) {
	s32 flags;
	s32 state;
	s16 curDir;
	s16 directionDiff;
	s32 index;

	flags = playerStateFlags & PLAYER_STATE_FLAG_SWIMMING;

	if (flags == PLAYER_STATE_FLAG_SWIMMING) {
		if (D_80157600.unk40C != 0x64) {
			func_800EB534_FA4E4(&D_80157600, ANIM_CUT_SWIM_TURN, 0, 0);
			flags = playerStateFlags & PLAYER_STATE_FLAG_SWIMMING;
		}
	} else {
		state = D_80157600.unk40C;
		if ((state != 0x61) && (state != 0x62) && (state != 0x63)) {
			func_800EB534_FA4E4(&D_80157600, ANIM_CUT_DEFAULT, 0, 0);
			flags = playerStateFlags & PLAYER_STATE_FLAG_SWIMMING;
		}
	}

	if (flags == 4) {
		D_801575D4 = 0x5DC;
		curDir = arg0->direction;
		directionDiff = curDir - arg1;
	} else {
		curDir = arg0->direction;
		state = D_80157600.unk40C;
		directionDiff = curDir - arg1;

		if ((directionDiff < -0x4000) && (state != 0x63) && (flags == 0)) {
			func_800EB534_FA4E4(&D_80157600, ANIM_CUT_TURN_LEFT, 0, 0);
			D_801575D4 = (s16)(arg1 - arg0->direction) / 10;
			curDir = arg0->direction;
			directionDiff = curDir - arg1;
		} else if ((directionDiff >= 0x4001) && (state != 0x62) && (flags == 0)) {
			func_800EB534_FA4E4(&D_80157600, ANIM_CUT_TURN_RIGHT, 0, 0);
			D_801575D4 = (s16)(arg0->direction - arg1) / 10;
			curDir = arg0->direction;
			directionDiff = curDir - arg1;
		} else {
			index = state << 2;
			index = index - state;
			index = (index << 2) + state;
			index <<= 2;

			if (!(D_8013E5AC_14D55C[state].unk4 & 0x100)) {
				D_801575D4 = 0x5DC;
				curDir = arg0->direction;
				directionDiff = curDir - arg1;
			}
		}
	}

	if (directionDiff < -D_801575D4) {
		arg0->direction = curDir + D_801575D4;
	} else if (D_801575D4 < directionDiff) {
		arg0->direction = curDir - D_801575D4;
	} else {
		arg0->direction = arg1;
	}
}

// Set player swimming flag
// US func_800EB05C_FA00C (src: GUESS, high)
void StartPlayerSwimming(void) {
	osSyncPrintf("Player start swimming\n");
	playerStateFlags |= PLAYER_STATE_FLAG_SWIMMING;
}

// Clear player swimming flag
// US func_800EB090_FA040 (src: GUESS, high)
void StopPlayerSwimming(void) {
	osSyncPrintf("Player stops swimming\n");
	playerStateFlags &= ~PLAYER_STATE_FLAG_SWIMMING;
}

void func_800EB0C8_FA078(VehicleInstance *arg0) {
	f32 finalX;
	s32 stateFlags;
	f32 speedScale;
	f32 xDiff;
	f32 zDiff;
	f32 xStep;
	f32 zStep;
	f32 slopeDeg;
	f32 finalZ;

	stateFlags = D_8013E5AC_14D55C[D_80157600.unk40C].unk4;
	speedScale = 1.0f;

	if (stateFlags & 0x10) {
		SetVehicleForwardSpeed(arg0, 0);
		stateFlags = D_8013E5AC_14D55C[D_80157600.unk40C].unk4;
	}

	if (stateFlags & 0x800) {
		f32 temp;
		SetVehicleForwardSpeed(arg0, 0);

		xDiff = D_80157600.channels[0].posX - D_80157600.unk414;
		zDiff = D_80157600.channels[0].posZ - D_80157600.unk418;
		xDiff /= 4;
		zDiff /= 4;

		temp = cosf((f32)(((f32)arg0->direction * 3.141592654) / 32768.0)); xStep = (temp * zDiff) - (sinf((f32)(((f32)arg0->direction * 3.141592654) / 32768.0)) * xDiff);
		temp = sinf((f32)(((f32)arg0->direction * 3.141592654) / 32768.0)); zStep = (cosf((f32)(((f32)arg0->direction * 3.141592654) / 32768.0)) * xDiff) + (temp * zDiff);

		slopeDeg = (f32)(((f32)func_800FA690_109640(arg0->positionX, arg0->positionZ, arg0->direction) * 180.0) /
				 32768.0);
		if (slopeDeg < -10.0f) {
			u16 flags = currentPlayerVehicle->flags;

			if (!(flags & VEHICLE_FLAG_ON_BUILDING) && !(flags & VEHICLE_FLAG_HALF_ON_BUILDING) && !(playerStateFlags & PLAYER_STATE_FLAG_SWIMMING)) {
				if (slopeDeg < -10.0f) {
					speedScale = 0.9f;
				}
				if (slopeDeg < -15.0f) {
					speedScale = 0.8f;
				}
				if (slopeDeg < -20.0f) {
					speedScale = 0.7f;
				}
				/* Keep this condition and assignment on one line for IDO spill scheduling. */
				if (slopeDeg < -25.0f) { speedScale = 0.6f; }
			}
		}

		xStep *= speedScale;
		zStep *= speedScale;

		{
			s16 pathX;
			s16 pathZ;
			s32 delta;
			s32 deltaZ;
			s32 absDelta;

			if ((D_80048188 != 0) && ((pathX = D_801575E0.coordinates[0][D_801575E0.unk4]) != 0x7FFF)) {
				pathZ = D_801575E0.coordinates[2][D_801575E0.unk4];
				delta = (s16)(pathX - arg0->positionX);
				deltaZ = (s16)(pathZ - arg0->positionZ);
				if (delta >= 0) {
					absDelta = delta;
				} else {
					absDelta = -delta;
				}
				if (xStep >= 0) {
					temp = xStep;
				} else {
					temp = -xStep;
				}
				if ((f32)absDelta < temp) {
					finalX = pathX;
				} else {
					finalX = arg0->realXPosition + xStep;
				}
				if (deltaZ >= 0) {
					absDelta = deltaZ;
				} else {
					absDelta = -deltaZ;
				}
				temp = zStep >= 0.0f ? zStep : -zStep;
				if ((f32)absDelta < temp) {
					finalZ = pathZ;
				} else {
					finalZ = arg0->realZPosition + zStep;
				}
			} else {
				finalX = arg0->realXPosition + xStep;
				finalZ = arg0->realZPosition + zStep;
			}
		}
		SetVehiclePositionX(arg0, finalX);
		SetVehiclePositionZ(arg0, finalZ);
	}

	D_80157600.unk414 = D_80157600.channels[0].posX;
	D_80157600.unk418 = D_80157600.channels[0].posZ;
}



// Do (player?) animation
void func_800EB534_FA4E4(Unk80157600 *player, s32 arg1, s32 arg2, f32 arg3) {
	s32 shouldAnimate = 0;
	s32 turnOffset = 0;

	if (player == &D_80157A48) {
		osSyncPrintf("START ANIM %d\n", arg1);
	}

	switch (player->unk40C) {
	case 0x17:
	case 0x18:
	case 0x28:
	case 0x5B:
	case 0x5C:
		shouldAnimate = 1;
		break;
	case 0x1B:
		turnOffset = 0x4000;
		break;
	case 0x1C:
		turnOffset = -0x4000;
		break;
	case 0x1D:
		turnOffset = -0x6000;
		break;
	case 0x1E:
		turnOffset = -0x2000;
		break;
	case 0x1F:
		turnOffset = 0x6000;
		break;
	case 0x20:
		turnOffset = 0x2000;
		break;
	}

	if (turnOffset != 0) {
		currentPlayerVehicle->direction += turnOffset;
		D_80157600.channels[0].unk2 = 0;
		shouldAnimate = 1;
	}

	if (arg2 != 0) {
		shouldAnimate = 1;
	}

	if ((player->unk40C == 0x16) || (player->unk40C == 0x17)) {
		shouldAnimate = 0;
		D_80157600.channels[0].unk0 = 0;
		D_80157600.channels[0].unk2 = 0;
		D_80157600.channels[0].unk4 = 0;
	} else if (player->unk40C == 0x18) {
		currentPlayerVehicle->direction += 0x8000;
		D_80157600.channels[0].unk2 = 0;
	} else if (player->unk40C == 0x10) {
		currentPlayerVehicle->direction = D_8013E5AC_14D55C[player->unk40C].unk10;
		D_80157600.channels[0].unk2 = 0;
	}

	if (arg1 != -1) {
		if ((arg1 == player->unk40C) && (((Unk8007F878_404 *)player->unk404)->unkE50 != 0)) {
			return;
		}

		player->unk40C = arg1;
		if (D_8013E5AC_14D55C[arg1].unk4 & 4) {
			func_8000D71C_E31C(player->unk404, player->unk408, player->channels, 0x10,
				D_8013E5AC_14D55C[arg1].unk0,
				D_8013E5AC_14D55C[D_8013E5AC_14D55C[arg1].unkC].unk0, arg3, shouldAnimate);
		} else {
			func_8000CDFC_D9FC(player->unk404, player->channels, 0x10,
				D_8013E5AC_14D55C[arg1].unk0, shouldAnimate);
		}

		player->unk414 = 0.0f;
		player->unk418 = 0.0f;
		player->channels[0].posX = 0.0f;
		player->channels[0].posZ = 0.0f;
	}
}


void func_800EB7CC_FA77C(Unk80157600 *arg0, s32 arg1, s32 arg2, f32 arg3) {
	s32 animIdx;
	s32 animCheck;
	Unk8009E8DC *anim;

	animIdx = arg0->unk40C;
	animCheck = animIdx;
	anim = &D_8013E5AC_14D55C[animIdx];
	if (anim->unk4 & 8) {
		return;
	}

	if (arg3 > 0.0f) {
		if (arg2 != animCheck) {
			if (animCheck >= 3) {
				func_800EB534_FA4E4(arg0, arg2, 0, arg3);
				return;
			}
		}

		if (((Unk8007F878_404*)arg0->unk404)->unkE50 == 0) {
			func_800EB534_FA4E4(arg0, arg2, D_8013E5AC_14D55C[arg2].unk8, arg3);
		}
	} else {
		if ((animCheck < 0x24) || (animCheck == 0x3B)) {
			func_800EB534_FA4E4(arg0, arg1, 0, 0.0f);
		}
	}
}

void func_800EB8A4_FA854(Unk80157600 *arg0, f32 arg1)
{
	s32 animIdx;
	if (((Unk8007F878_404 *)arg0->unk404)->unkE50 != 0)
	{
		return;
	}
	animIdx = arg0->unk40C;
	if (D_8013E5AC_14D55C[animIdx].unk14 != 0)
	{
		if (D_8013E5AC_14D55C[animIdx].unk4 & 1)
		{
			if (D_8013E5AC_14D55C[animIdx].unk18 == arg0->unk41C)
			{
				func_800EB534_FA4E4(arg0, D_8013E5AC_14D55C[animIdx].unk1C, 0, arg1);
				arg0->unk41C = 0;
			}
			else
			{
				func_800EB534_FA4E4(arg0, animIdx, D_8013E5AC_14D55C[animIdx].unk8, arg1);
				arg0->unk41C++;
			}
		}
		else
		{
			func_800EB534_FA4E4(arg0, D_8013E5AC_14D55C[animIdx].unk1C, 0, arg1);
		}
	}
	else if (D_8013E5AC_14D55C[animIdx].unk4 & 1)
	{
		func_800EB534_FA4E4(arg0, animIdx, D_8013E5AC_14D55C[animIdx].unk8, arg1);
	}
	else if (D_8013E5AC_14D55C[animIdx].unk4 & 2)
	{
		func_800EB534_FA4E4(arg0, D_8013E5AC_14D55C[animIdx].unk8, 0, arg1);
	}
}

s16 func_800EB9B4_FA964(void *arg0) {
	return ((s16 *)arg0)[0xD];
}

f32 func_800EB9BC_FA96C(void *arg0) {
	return ((f32 *)arg0)[0x7];
}

s32 func_800EB9C4_FA974(s32 arg0, Unk80157600 *arg1)
{
	int new_var;
	Unk8013E45C *temp_v0;
	s16 temp_v1;
	temp_v0 = &((Unk8013E45C *)D_8013E45C_14D40C)[arg0];
	temp_v1 = temp_v0->unkC;
	new_var = 0;
	if ((((temp_v0->unkC == arg1->channel10.keyframeIndex) && (temp_v0->unk10 == arg1->channel10.elapsedTime)) || (((-1.0f) == temp_v0->unk10) && (temp_v0->unkC < (*((volatile s32 *)(&arg1->channel10.keyframeIndex)))))) || (((-1.0f) == temp_v0->unk10) && (temp_v0->unkC == (-1))))
	{
		return 1;
	}
	return new_var;
}

void func_800EBA54_FAA04(Unk80052B40 *arg0, s32 arg1, AnimChannelState *arg2)
{
	if (arg1 == 5)
	{
		if ((arg2->keyframeIndex == 3) && (arg2->elapsedTime == 1.0f))
		{
			func_800E0E9C_EFE4C(arg0->unk0, arg0->unk4, 0x32);
		}
	}
	else if (arg1 == 0x30)
	{
		if ((arg2->keyframeIndex == 1) && (arg2->elapsedTime == 1.0f))
		{
			func_801371B8_146168(currentPlayerVehicle, 0x8D, currentPlayerVehicle->positionX, currentPlayerVehicle->positionY, currentPlayerVehicle->positionZ, -1.0f);
		}
	}
	else if (arg1 == 0x2A)
	{
		if ((arg2->keyframeIndex == 2) && (arg2->elapsedTime == 1.0f))
		{
			func_801371B8_146168(currentPlayerVehicle, 0x8D, currentPlayerVehicle->positionX, currentPlayerVehicle->positionY, currentPlayerVehicle->positionZ, -1.0f);
		}
	}
	else if (arg1 == 0 && (arg2->keyframeIndex == 3 || arg2->keyframeIndex == 8) && arg2->elapsedTime == 1.0f)
	{
		if (currentPlayerVehicle->positionY < waterLevel)
		{
			func_801371B8_146168(currentPlayerVehicle, (func_800038E0_44E0() & 1) + 0xA0, currentPlayerVehicle->positionX, currentPlayerVehicle->positionY, currentPlayerVehicle->positionZ, -1.0f);
			func_800DEF2C_EDEDC(currentPlayerVehicle->positionX, waterLevel + 3, currentPlayerVehicle->positionZ, 0x3C, 1);
		}
		else
		{
			func_801371B8_146168(currentPlayerVehicle, 0x3E7, currentPlayerVehicle->positionX, currentPlayerVehicle->positionY, currentPlayerVehicle->positionZ, -1.0f);
		}
	}
}

void func_800EBC94_FAC44(VehicleInstance *arg0, OSContPad *arg1) {
	s32 var_v1;
	s8 var_v0;

	arg0->yawVelocity = 0;
	SetVehicleForwardSpeed(arg0, 0);
	var_v0 = arg1->stick_x;
	if (var_v0 >= 0x3E) {
		var_v0 = 0x3D;
	}
	if (var_v0 < -0x3D) {
		var_v0 = -0x3D;
	}
	if (currentControllerStates[0].button & BUTTON_R) {
		var_v1 = (s16)((s32)(var_v0 * var_v0 * var_v0) >> 8);
	} else {
		var_v1 = (s16)((s32)(var_v0 * var_v0 * var_v0) >> 8);
		var_v1 *= 2;
	}
	arg0->direction += var_v1;
}

void func_800EBD5C_FAD0C(s32 arg0) {
	playerStateFlags |= PLAYER_STATE_FLAG_WALL_COLLISION;
	func_80001144_1D44(0x46, 0xA, 0xA);
}

// Exit vehicle to point x,y,z
void func_800EBD9C_FAD4C(s16 arg0, s16 arg1, s16 arg2) {
	if (D_80048188 == 0) {
		D_80048188 = 1;
		D_801575E0.unk0 = 1;
		D_801575E0.unk4 = 0;
		D_801575E0.unkE = arg2;
		D_801575E0.unk6 = arg0;
		D_80157600.channels[0].posX = 0.0f;
		D_80157600.channels[0].posZ = 0.0f;
		D_801575E0.unkA = arg1;
		osSyncPrintf("attempt to exit to point %d,%d,%d\n", arg0, arg1, arg2);
		D_80157600.channels[0].posY = 145.0f;
		if ((waterLevel - 0x24) >= arg1) {
			StartPlayerSwimming();
			return;
		}
		StopPlayerSwimming();
	}
}

void func_800EBE74_FAE24(s16 arg0, s16 arg1, s16 arg2, VehicleInstance *arg3) {
	s32 x;
	s16 y;
	s16 xOff;
	s16 yOff;
	s16 zOff;
	s16 rotatedX;
	s16 z;
	s16 deltaX;
	s16 deltaZ;
	f32 cosYaw;
	f32 trigValue;

	D_80048188 = 1;
	D_8004818C = 1;

	D_801575E0.unk0 = 0;
	D_801575E0.unk4 = 0;

	xOff = vehicleTypes[vehicleInstances[arg1].typeIndex].driverOffsetX;
	yOff = vehicleTypes[vehicleInstances[arg1].typeIndex].driverOffsetY;
	zOff = vehicleTypes[vehicleInstances[arg1].typeIndex].driverOffsetZ;

	trigValue = cosf((f32) (( (f32) vehicleInstances[arg1].facing * 3.141592654) / 32768.0));

	rotatedX = (s32) ((xOff * trigValue) - (sinf((f32) (( (f32) vehicleInstances[arg1].facing * 3.141592654) / 32768.0)) * zOff));

	trigValue = sinf((f32) (( (f32) vehicleInstances[arg1].facing * 3.141592654) / 32768.0));
	if (D_801575E0.unk12) {}
	cosYaw = cosf((f32)(((f32)vehicleInstances[arg1].facing * 3.141592654) / 32768.0));

	x = (s16)(vehicleInstances[arg1].positionX + rotatedX);
	D_801575E0.unk6 = x;
	y = vehicleInstances[arg1].positionY + yOff;
	D_801575E0.unkA = y;
	z = vehicleInstances[arg1].positionZ + (s16)((cosYaw * zOff) + (xOff * trigValue));
	D_801575E0.unkE = z;
	deltaX = arg3->positionX - x;
	deltaZ = arg3->positionZ - z;
	D_801575E0.unk12 = (u16)Atan2s(deltaX, deltaZ) + 0x8000;

	D_80157E80 = arg0;
	D_80157E82 = arg1;
	D_80157E84 = arg2;
}

void func_800EC0D0_FB080(s32 arg0) {
	s32 pad0[2];
	s16 sp46;
	s16 sp44;
	s16 sp42;
	s16 sp40;
	f32 sp3C;
	s16 sp3A;
	UnkBuildingProp_80118774 *temp_v1;
	s32 temp_f6;
	f32 sp2C;
	f32 sp28;

	D_80048188 = 1;
	D_801575E0.unk0 = 2;
	D_801575E0.unk4 = 0;
	D_801575E0.unk2 = 2;
	if (D_80157F68 <= 0) {
		temp_v1 = &D_80148390_157340[func_801164C4_125474((s16)D_80052540, (s16)D_80052544)->propIndex];
		if (temp_v1->unk0 == 0) {
			if (D_80157F68 <= 0) {
				gameplayMode = GAMEPLAY_MODE_INSIDE;
				D_80048188 = 0;
			}
		} else {
			if (temp_v1->unk12 == 3) {
				D_801575E0.unk16 = 0x37;
			} else {
				D_801575E0.unk16 = 0x36;
			}
			func_801165FC_1255AC((u8)D_80052540, (u8)D_80052544, &sp46, &sp44, &sp42, &sp40);
			temp_f6 = (s32)(((f64)(f32)sp40 * 180.0) / 32768.0);
			switch ((s32)(((f64)(f32)sp40 * 180.0) / 32768.0)) {
				case 0:
				case 0x168:
					sp3A = 0x4000;
					sp2C = 0.0f;
					sp28 = -75.0f;
					break;

				case -0x5A:
				case 0x10E:
					sp3A = -0x8000;
					sp2C = 75.0f;
					sp28 = 0.0f;
					break;

				case -0x10E:
				case 0x5A:
					sp3A = 0;
					sp2C = -75.0f;
					sp28 = 0.0f;
					break;


				case -0xB4:
				case 0xB4:
					sp3A = -0x4000;
					sp2C = 0.0f;
					sp28 = 75.0f;
					break;

				default:
					osSyncPrintf("UNKNOWN DOOR YAW! = %3.2f\n", temp_f6);
					break;
			}
			temp_f6 = sp44;
			D_801575E0.unk6 = sp46 + (s32)sp2C;
			D_801575E0.unkA = temp_f6;
			D_801575E0.unkE = sp42 + (s32)sp28;
			D_801575E0.unk8 = 0x7FFF;
			D_801575E0.unkC = 0x7FFF;
			D_801575E0.unk10 = 0x7FFF;
			D_801575E0.unk12 = sp3A;
		}
	}
	(void)arg0;
}

void func_800EC330_FB2E0(void) {
	Unk800522C0 *temp_v0;

	temp_v0 = func_801164C4_125474((s16)D_80052540, (s16)D_80052544);
	D_8016018C = 1;
	if (D_80148390_157340[((u8 *)temp_v0)[8]].unk0 != 0) {
		D_80048188 = 1;
		D_801575E0.unk0 = 3;
	}
}

void func_800EC3A0_FB350(s16 arg0) {
	switch (arg0) {
		case 4:
			if ((D_80048188 == 0) && (arg0 != D_801575E0.unk0)) {
				D_80048188 = 1;
				D_801575E0.unk0 = arg0;
				D_80157600.unk420 = D_8013E450_14D400;
				D_80157600.unk424 = 0;
				D_801575E0.unk6 = 0x7FFF;
				D_801575E0.unkA = 0x7FFF;
				D_801575E0.unkE = 0x7FFF;
			}
			return;

		case 5:
			D_80048188 = 1;
			D_801575E0.unk0 = arg0;
			return;
	}
}

static void func_800EC448_stub(void) {
}

void func_800EC450_FB400(void) { playerStateFlags |= PLAYER_STATE_FLAG_WARPING; }

void func_800EC468_FB418(void) { playerStateFlags &= ~PLAYER_STATE_FLAG_WARPING; }

/* ====================== .bss ====================== */

s16 D_801575C0;
s16 D_801575C2;
/* D_801575C8 and D_801575CC follow interactionProgress, a static in func_800ED78C_FC73C, and IDO
 * lays out BSS in order of first use, so they are defined after that function.
 * func_800EC484_FB434 comes first and reaches D_801575CC as D_801575CC_Turn (undefined_syms). */
extern s32 D_801575CC_Turn;

void func_800EC484_FB434(VehicleInstance *arg0, OSContPad *arg1) {
	static s16 D_8013FC0C_14EBBC = 0;
	static f32 D_8013FC10_14EBC0 = 0.0f;
	f32 animationRate;
	s16 spBA;
	s32 padBC;
	f32 spB0;
	f32 temp_f0;
	s32 spA8;
	f32 temp_f16;
	f32 var_f2;
	f32 var_f12;
	s32 temp_t6;
	s16 stickX[2];
	f32 sp90;
	f32 sp8C;
	Vec3f sp80;
	Vec3f sp74;
	s32 var_a2;
	s32 *flags;
	f32 sp68;
	s16 headingPadding;
	s16 var_t0;
	s32 headingWordPadding;
	s16 var_v1;
	s32 temp_v1_2;
	s8 var_a0;
	s8 var_v0;

	GetTerrainSurfaceType(arg0->positionX, arg0->positionZ);
	func_800FA690_109640(arg0->positionX, arg0->positionZ, arg0->direction);
	D_80157600.unk410 = 1.0f;

	if ((D_80048188 != 0) || (D_8013E5AC_14D55C[D_80157600.unk40C].unk4 & 0x40)) {
		func_800137F0_143F0(playerStateFlags);
		if ((D_80157600.unk40C == 0x12) || (D_80157600.unk40C == 0x15) || (D_80157600.unk40C == 0x14) || (D_80157600.unk40C == 0x13)) {
			if ((f32)((f64)sqrtf((f32)((arg1->stick_x * arg1->stick_x) + (arg1->stick_y * arg1->stick_y))) / 70.0) > 0.0f) {
				func_800EB534_FA4E4(&D_80157600, ANIM_WALKING, 0, 0.0f);
			}
		}
		func_800ED78C_FC73C(arg0, arg1);
	} else {
		var_a2 = playerStateFlags;

		if (var_a2 & 0x200) {
			if (D_80157600.unk40C != 0x23) {
				func_800EB534_FA4E4(&D_80157600, ANIM_DEFAULT, 0, 0.0f);
				var_a2 = playerStateFlags;
			}
			func_800137F0_143F0(var_a2);
			if (D_80157600.unk40C == 0x38) {
				animationRate = D_80157600.unk410 * 2;
			} else {
				animationRate = D_80157600.unk410;
			}
			func_8000CF4C_DB4C(D_80157600.unk404, D_80157600.channels, 0x10, animationRate);
		} else {
			playerStateFlags = var_a2 |= PLAYER_STATE_FLAG_MOVING;
			playerStateFlags &= ~PLAYER_STATE_FLAG_AIMING;

			SetVehicleForwardSpeed(arg0, 0.0f);
			func_8000345C_405C(0x20);

			if (!(playerStateFlags & PLAYER_STATE_FLAG_SWIMMING) && ((arg0->positionY < (waterLevel - 0x24)) || (D_80159320 & 0x1000))) {
				D_801575C0 = (s16)((s32)((((f64)(f32)coss((u16)arg0->direction) / 32768.0) * 16.0) + (f64)arg0->positionX));
				var_v1 = (s16)((s32)((((f64)(f32)sins((u16)arg0->direction) / 32768.0) * 16.0) + (f64)arg0->positionZ));
				D_801575C2 = var_v1;
				spBA = (s16)(GetTerrainHeightFixed(D_801575C0, var_v1) >> 8);
				if ((((waterLevel - 0x24) >= spBA) && (spBA < (GetTerrainHeightFixed(arg0->positionX, arg0->positionZ) >> 8))) || (D_80159320 & 0x1000)) {
					StartPlayerSwimming();
					func_800EB534_FA4E4(&D_80157600, ANIM_DIVING, 0, 0.0f);
				}
			}

			flags = &playerStateFlags;
			var_a2 = *flags;

			if ((arg1->button & 0x20) && ((var_a2 & PLAYER_STATE_FLAG_SWIMMING) == 0)) {
				playerStateFlags = var_a2 | PLAYER_STATE_FLAG_COMM_LINK;
				var_a2 = playerStateFlags;
			} else if ((arg1->button & 0x10) && ((var_a2 & PLAYER_STATE_FLAG_SWIMMING) == 0)) {
				playerStateFlags = var_a2 | PLAYER_STATE_FLAG_AIMING;
				func_800EABE0_F9B90(arg0);

				var_a0 = arg1->stick_x;
				var_v0 = arg1->stick_y;

				if ((var_a0 >= -4) && (var_a0 < 5)) {
					var_a0 = 0;
				}
				if ((var_v0 >= -4) && (var_v0 < 5)) {
					var_v0 = 0;
				}
				if (var_a0 >= 0x3E) {
					var_a0 = 0x3D;
				}
				if (var_a0 < -0x3D) {
					var_a0 = -0x3D;
				}
				if (var_v0 >= 0x40) {
					var_v0 = 0x3F;
				}
				if (var_v0 >= 0x40) {
				}

				sp80.x = (f32)(D_80159020->positionX / 4);
				sp80.y = (f32)(D_80159020->positionY / 4);
				sp80.z = (f32)(D_80159020->positionZ / 4);
				stickX[1] = (s16)var_a0;
				sp74.x = D_80047954;
				sp74.y = D_80047958;
				sp74.z = D_8004795C;

				D_80157570 = func_800EA7DC_F978C((s16)var_a0, &sp80, &sp74, 0x4000 - D_80157578, 40.0f);

				if (stickX[1] >= 0) {
					temp_v1_2 = stickX[1];
				} else {
					temp_v1_2 = -stickX[1];
				}

				sp90 = (f32)D_8003E820_3F420[temp_v1_2] / 61.0f;
				var_a2 = D_8013FC0C_14EBBC - stickX[1];
				if (var_a2 >= 0) {
					var_f2 = (f32)var_a2;
				} else {
					var_f2 = (f32)-var_a2;
				}

				if (var_f2 < D_8013FC10_14EBC0) {
					var_f2 = D_8013FC10_14EBC0 - 1.0f;
					if (D_8013FC10_14EBC0 < 1.0f) {
						var_f2 = 0.0f;
					}
				}

				var_f12 = (f32)(((f64)var_f2 / 40.0) + 1.0);
				if (var_f12 > 2) {
					var_f12 = 2;
				}

				D_8013FC0C_14EBBC = stickX[1];
				D_8013FC10_14EBC0 = var_f2;

				if (stickX[1] < 0) {
					D_801575CC_Turn = (s32)((f32)(s16)(s32)(((f64)sp90 * -2.5 * 32768.0) / 180.0) * var_f12);
				} else {
					D_801575CC_Turn = (s32)((f32)(s16)(s32)(((f64)sp90 * 2.5 * 32768.0) / 180.0) * var_f12);
				}

				if (currentControllerStates[0].button & BUTTON_A) {
					D_801575CC_Turn *= 2;
				}

				arg0->direction += D_801575CC_Turn;

				if (arg1->button & 2) {
					func_800EB534_FA4E4(&D_80157600, ANIM_ROLL_LEFT, 0, sp68);
				} else if (arg1->button & 1) {
					func_800EB534_FA4E4(&D_80157600, ANIM_ROLL_RIGHT, 0, sp68);
				} else if (arg1->button & 4) {
					func_800EB534_FA4E4(&D_80157600, ANIM_ROLL_FORWARD, 0, sp68);
				} else if ((D_80157600.unk40C != 0x16) && (D_80157600.unk40C != 0x17) && (D_80157600.unk40C != 0x18)) {
					if (arg1->button & 0x2000) {
						spA8 = D_8013E45C_14D40C[D_801575DC].unk04;
						playerStateFlags &= ~PLAYER_STATE_FLAG_AIMING;
						temp_f0 = func_800EA604_F95B4(&arg0->positionX, &sp80);
						/* Keep the animation ID load ahead of the player address setup. */
						if (spA8) {}
						func_800EB534_FA4E4(&D_80157600, spA8, 0, temp_f0);
						playerStateFlags &= ~PLAYER_STATE_FLAG_MOVING;
					} else {
						playerStateFlags = *flags | PLAYER_STATE_FLAG_MOVING;
						if ((D_8013E5AC_14D55C[D_80157600.unk40C].unk4 & 8) == 0) {
							func_800EB534_FA4E4(&D_80157600, D_8013E45C_14D40C[D_801575DC].unk00, 0,
												func_800EA604_F95B4(&arg0->positionX, &sp80));
						}
					}
				}
				var_a2 = playerStateFlags;
			} else if ((arg1->button & 0x2000) && ((var_a2 & PLAYER_STATE_FLAG_SWIMMING) == 0)) {
				sp80.x = (f32)(D_80159020->positionX / 4);
				sp80.y = (f32)(D_80159020->positionY / 4);
				sp80.z = (f32)(D_80159020->positionZ / 4);

				sp68 = func_800EA604_F95B4(&arg0->positionX, &sp80);

				if (arg1->button & 2) {
					func_800EB534_FA4E4(&D_80157600, ANIM_ROLL_LEFT, 0, sp68);
				} else if (arg1->button & 1) {
					func_800EB534_FA4E4(&D_80157600, ANIM_ROLL_RIGHT, 0, sp68);
				} else if (arg1->button & 4) {
					func_800EB534_FA4E4(&D_80157600, ANIM_ROLL_FORWARD, 0, sp68);
				} else if ((D_80157600.unk40C != 0x16) && (D_80157600.unk40C != 0x17) && (D_80157600.unk40C != 0x18)) {
					func_800EBC94_FAC44(arg0, arg1);
					if ((D_8013E5AC_14D55C[D_80157600.unk40C].unk4 & 0x480) == 0) {
						func_800EB534_FA4E4(&D_80157600, D_8013E45C_14D40C[D_801575DC].unk04, 0, sp68);
					}
					playerStateFlags &= ~PLAYER_STATE_FLAG_MOVING;
				}
				var_a2 = playerStateFlags;
			} else {
				playerStateFlags = var_a2 | PLAYER_STATE_FLAG_MOVING;
				arg0->yawVelocity = 0;

				temp_f0 = sqrtf((f32)((arg1->stick_x * arg1->stick_x) + (arg1->stick_y * arg1->stick_y)));
				sp8C = temp_f0;
				sp90 = (f32)((f64)temp_f0 / 70.0);
				spB0 = sp90 * 15.0f;

				var_t0 = (s16)(Atan2s((f32)arg1->stick_x, (f32)-arg1->stick_y) - D_80157A40);
				D_8013E5AC_14D55C[16].unk10 = (s32)var_t0;

				if (D_8013E5AC_14D55C[D_80157600.unk40C].unk4 & 0x480) {
					func_800EB534_FA4E4(&D_80157600, ANIM_DEFAULT, 0, 0.0f);
				}

				if (((f64)sp8C > 10.0) && (D_80157600.unk40C != 0x10)) {
					s16 angleDiff;
					if ((D_80157600.unk40C == 0) && (0.8 <= (f64)D_8013FC04_14EBB4[0]) && !(D_80159320 & 0x800000) && (((angleDiff = (s16)(arg0->direction - var_t0)) >= 0x4000) || (angleDiff < -0x3FFF))) {
						func_800EB534_FA4E4(&D_80157600, ANIM_RUN_TURN_LEFT, 0, 0.0f);
						D_8013E5AC_14D55C[16].unk10 = var_t0;
					} else {
						func_800EA8F8_F98A8(arg0, (s16)(Atan2s((f32)arg1->stick_x, (f32)-arg1->stick_y) - D_80157A40), sp90);
					}
				}
				if (D_80157600.unk40C == 0x10) {
					func_800DEA08_ED9B8((s16)(s32)arg0->realXPosition, (s16)(s32)arg0->realYPosition, (s16)(s32)arg0->realZPosition, 0xA, 2, 1, 0x1E, 0xC1, 0xB4, 0x96,
										0x64);
				}

				if (D_80157600.unk40C == 0x10) {
					s32 var_a0_2 = var_t0 - arg0->direction;
					if (var_a0_2 < 0) {
						temp_f0 = func_800EB9B4_FA964(&D_80157600);
						arg0->direction = (s16)(s32)((f64)arg0->direction + ((f64)(var_t0 - arg0->direction) * ((f64)temp_f0 / 7.0)));
						var_a0_2 = var_t0 - arg0->direction;
					}
					if (var_a0_2 > 0) {
						temp_f0 = func_800EB9B4_FA964(&D_80157600);
						arg0->direction = (s16)(s32)((f64)arg0->direction - ((f64)(var_t0 - arg0->direction) * ((f64)temp_f0 / 7.0)));
					}
				}

				temp_t6 = D_8013E5AC_14D55C[D_80157600.unk40C].unk4;
				if (temp_t6 & 0x100) {
					spB0 = 0.0f;
				}
				if (!(temp_t6 & 0x800)) {
					SetVehicleForwardSpeed(arg0, spB0);
				}

				if ((playerStateFlags & PLAYER_STATE_FLAG_SWIMMING) && ((!(arg0->flags & VEHICLE_FLAG_AIRBORNE) && ((waterLevel - 0x24) < arg0->positionY)) || (waterLevel < arg0->positionY))) {
					D_801575C0 = (s16)(s32)((f64)arg0->positionX - (((f64)(f32)coss((u16)arg0->direction) / 32768.0) * 16.0));
					var_v1 = (s16)(s32)((f64)arg0->positionZ - (((f64)(f32)sins((u16)arg0->direction) / 32768.0) * 16.0));
					D_801575C2 = var_v1;

					if ((waterLevel - 0x24) < (s16)(GetTerrainHeightFixed(D_801575C0, var_v1) >> 8)) {
						StopPlayerSwimming();
						if (!(arg0->flags & VEHICLE_FLAG_AIRBORNE)) {
							func_800EB534_FA4E4(&D_80157600, ANIM_SWIMMING_STANDUP, 0, 0.0f);
							osSyncPrintf("Animate player stop swimming\n");
						}
					}
				}

				if ((D_80157600.unk40C == 5) && ((arg0->speed >> 5) < 0xA)) {
					SetVehicleForwardSpeed(arg0, 20.0f);
				}

				var_a2 = playerStateFlags;
				if (((var_a2 & 4) == 4) && (D_80157600.unk40C != 5)) {
					if (D_80157600.unk40C == 2) {
						SetVehicleForwardSpeed(arg0, 5.0f);
						func_80137130_1460E0(arg0, (s16)((D_80052A8C & 1) + 0xA0), arg0->positionX, arg0->positionY, arg0->positionZ);
						var_a2 = playerStateFlags;
					} else {
						SetVehicleForwardSpeed(arg0, 0.0f);
						var_a2 = playerStateFlags;
					}
				}
			}

			func_800137F0_143F0(var_a2);
			func_800ED78C_FC73C(arg0, arg1);
		}
	}

	arg0->facing = arg0->direction;
}

s32 D_8013FC14_14EBC4[9] = {0x640, 0x1F40, 0, 0xDAC0, 0xBB80, 0x9C40, 0x7D00, 0x5DC0, 0xFA00};
s32 D_8013FC38_14EBE8[9] = {0x1A, 0x1F, 0x1B, 0x20, 0x19, 0x1E, 0x1C, 0x1D, 0x1B};
s32 D_8013FC5C_14EC0C[9] = {0x12, 0x12, 0x15, 0x14, 0x14, 0x14, 0x13, 0x12, 0x15};

s32 func_800ED55C_FC50C(VehicleInstance *arg0, s32 arg1) {
	s32 compareAngle;
	s32 bestDiff;
	s32 bestResult;
	s32 angleDiff;
	s32 i;
	s32 localThresholds[9];
	s32 localHighResults[9];
	s32 localLowResults[9];
	s32 pad0;
	s32 playerAngle;

	*(AnimationDirectionTable *)localThresholds = *(AnimationDirectionTable *)D_8013FC14_14EBC4;
	*(AnimationDirectionTable *)localHighResults = *(AnimationDirectionTable *)D_8013FC38_14EBE8;
	*(AnimationDirectionTable *)localLowResults = *(AnimationDirectionTable *)D_8013FC5C_14EC0C;

	playerAngle = (arg0->direction + 0x10000) % 0x10000;
	bestDiff = 0xFA00;
	bestResult = 0x1A;
	compareAngle = ((arg1 + 0x18000) % 0x10000) - playerAngle;
	compareAngle = (compareAngle + 0x14000) % 0x10000;
	for (i = 0; i < 9; i++) {
		if (localThresholds[i] - compareAngle >= 0) {
			angleDiff = localThresholds[i] - compareAngle;
		} else {
			angleDiff = -(localThresholds[i] - compareAngle);
		}
		if (angleDiff < bestDiff) {
			bestDiff = angleDiff;
			if (D_80157A3E >= 0x46) {
				bestResult = localHighResults[i];
			} else {
				bestResult = localLowResults[i];
			}
		}
	}
	return bestResult;
}

void func_800ED78C_FC73C(VehicleInstance *arg0, OSContPad *arg1) {
	/* Local-static storage preserves the original progress register lifetime. */
	static f32 interactionProgress;
	f32 spAC;
	f32 normalSpeed;
	s32 spA4;
	s32 spA0;
	Vec3f sp94;
	s16 sp92;
	s16 sp90;
	f64 temp_f0;
	f32 scratchFloat;
	f32 temp_f12;
	Vec2_S16 effectPosition;
	u8 effectColor[4];
	f32 magnitude;
	s32 aiming;
	f32 xDelta;
	s32 temp_v1_6;
	VehicleInstance *temp_v0_3;
	f32 resultY;
	f32 resultZ;
	s32 temp_v1;
	u16 scripted;
	s8 temp_v0_6;
	s8 temp_v1_5;
	f32 resultX;

	if (D_8013E5AC_14D55C[D_80157600.unk40C].unk4 & 0x4000) {
		func_80133E94_142E44((s32) (D_80157600.channels[0].posY / 4));
	}
	if (D_80048188 != 0) {
		scripted = D_801575E0.unk0;
		switch (scripted & 0xFFFF) {
		case 5:
			if (D_80157600.unk40C != 0) {
				func_800EB534_FA4E4(&D_80157600, ANIM_WALKING, 0, 0);
			}
		case 4:
			spAC = 1.0f;
			if (D_80157600.unk424 == 0) {
				if (D_80157600.unk40C != D_80157600.unk420[0]) {
					func_800EB534_FA4E4(&D_80157600, D_80157600.unk420[0], 0, 0);
				}
			}
			if (((Unk8007F878_404 *)D_80157600.unk404)->unkE50 == 0) {
				D_80157600.unk424 = (u8) (D_80157600.unk424 + 1);
				D_80157600.unk420++;
				temp_v1_6 = D_80157600.unk420[0];
				if (temp_v1_6 == 0xFF) {
					D_80048188 = 0;
					func_800EB534_FA4E4(&D_80157600, ANIM_DEFAULT, 0, 0);
				} else if (D_80157600.unk40C != D_80157600.unk420[0]) {
					func_800EB534_FA4E4(&D_80157600, D_80157600.unk420[0], 0, 0);
				}
			}
			break;
		case 3:
			func_80136198_145148(1);
			D_80048188 = 0;
			func_800EB534_FA4E4(&D_80157600, ANIM_DEFAULT, 0, 0);
			break;
		case 2:
			if ((D_801575E0.unk12 & 0xFFFF) != (arg0->direction & 0xFFFF)) {
				func_800EADF8_F9DA8(arg0, D_801575E0.coordinates[3][D_801575E0.unk4]);
			} else if (D_80157600.unk40C != D_801575E0.unk16) {
				func_800EB534_FA4E4(&D_80157600, (s32) D_801575E0.unk16, 0, 0);
			} else if ((func_80118114_1270C4((s16)D_80052540) != 0) && (D_80052544 == 0)) {
				if (D_8015EA30 == 0.0) {
					if ((((Unk8007F878_404 *)D_80157600.unk404)->unkE50 == 0) || (func_800EB9B4_FA964(&D_80157600) == 3)) {
						PlaySound2D(0x33);
						D_8015EA30 = 0.03f;
					}
				} else {
					if (((Unk8007F878_404 *)D_80157600.unk404)->unkE50 == 0) {
						func_800EB534_FA4E4(&D_80157600, ANIM_DEFAULT, 0, 0);
					}
					if ((f64) D_8015EA2C >= 1.0) {
						D_80048188 = 0;
						func_800EB534_FA4E4(&D_80157600, ANIM_DEFAULT, 0, 0);
					}
				}
			} else if (((Unk8007F878_404 *)D_80157600.unk404)->unkE50 == 0) {
				if (D_80157F68 <= 0) {
					gameplayMode = GAMEPLAY_MODE_INSIDE;
					D_80048188 = 0;
				} else {
					func_800EB534_FA4E4(&D_80157600, ANIM_DEFAULT, 0, 0);
				}
			}
			if (arg0->flags & 0x1000) {
				D_80048188 = 0;
			}
			if ((buildingInstances[D_80052540].packedFlags >> 0xC) & 4) {
				D_80048188 = 0;
			}
			if (D_80048188 == 0 && 0 >= arg0->hitPoints) {
				arg0->hitPoints = 1;
			}
			break;
		case 0: {
			s16 targetHeading;
			if (vehicleInstances[D_80157E82].hitPoints <= 0) {
				D_80048188 = 0;
			}
			targetHeading = D_801575E0.coordinateValues[D_801575E0.unk4 + 6];
			if (((u32)targetHeading & 0xFFFF) != ((u32)arg0->direction & 0xFFFF)) {
				func_800EADF8_F9DA8(arg0, targetHeading);
				D_801575C8 = 0;
				interactionProgress = 0.0f;
			} else {
				if (D_80157600.unk40C != 0x5B) {
					func_800EB534_FA4E4(&D_80157600, ANIM_ENTER_VEHICLE, 0, 0);
				}
				if ((D_801575C8 == 0) && (func_800EB9B4_FA964(&D_80157600) == 5)) {
					PlaySound2D(0xF6);
					D_801575C8 = 1;
				}
				if (func_800EB9B4_FA964(&D_80157600) >= 5) {

					interactionProgress += 1.0f;
					xDelta = ((D_801575E0.coordinates[0][D_801575E0.unk4] - arg0->positionX) * interactionProgress) / 6.0;
					normalSpeed = ((D_801575E0.coordinates[1][D_801575E0.unk4] - arg0->positionY) * interactionProgress) / 6.0;
					temp_f12 = ((D_801575E0.coordinates[2][D_801575E0.unk4] - arg0->positionZ) * interactionProgress) / 6.0;
					resultX = arg0->positionX + xDelta;
					resultY = arg0->positionY + normalSpeed;
					resultZ = arg0->positionZ + temp_f12;

					SetVehiclePositionX(arg0, resultX);
					SetVehiclePositionY(arg0, resultY);
					SetVehiclePositionZ(arg0, resultZ);
					temp_v0_3 = &vehicleInstances[D_80157E82];
					sp92 = temp_v0_3->positionY + 6 * vehicleTypes[temp_v0_3->typeIndex].height;
					sp90 = (s16)D_80157600.channels[0].posY + arg0->positionY;
					if (((sp92 - 0xC8) < sp90) && (sp90 < (sp92 + 0x32))) {
						func_800E35E0_F2590(0xAA);
						func_80001144_1D44(0x32, 0xF, 5);
					}
				}

				if ((f64) interactionProgress == 6.0) {
					SetVehiclePositionX(arg0, (f32) D_801575E0.coordinates[0][D_801575E0.unk4]);
					SetVehiclePositionZ(arg0, (f32) D_801575E0.coordinates[2][D_801575E0.unk4]);
					D_80048188 = 0;
					D_8004818C = 0;
					func_800EB534_FA4E4(&D_80157600, ANIM_DEFAULT, 0, 0);
					func_800FD510_10C4C0(D_80157E80, D_80157E82);
					func_800FDC30_10CBE0(D_80157E84);
					effectPosition.x = arg0->positionX;
					effectPosition.z = arg0->positionZ;
					effectColor[0] = 0xC8;
					effectColor[1] = 0xC8;
					effectColor[2] = 0xC8;
					CreateLandRingEffect(&effectPosition, 0x25, 0xD3, 0x84, effectColor, 0x34, 7, 0);
				}
				arg0->incrementX = 0.0f;
				arg0->incrementY = 0.0f;
				arg0->incrementZ = 0.0f;
			}

			break;
		}
		case 1:

			/* Preserve the original IDO control-flow region. */
			if (D_80048188 == 0) {}
			if (((temp_v1 = D_80157600.unk40C) != 0x5B) && (temp_v1 != 0x5C)) {
				D_801575C8 = 0;
				interactionProgress = 0.0f;
				if (playerStateFlags & PLAYER_STATE_FLAG_SWIMMING) {
					func_800EB534_FA4E4(&D_80157600, ANIM_EXIT_BOAT, 8, 0);
				} else {
					func_800EB534_FA4E4(&D_80157600, ANIM_ENTER_VEHICLE, 8, 0);
				}
			}
			if ((D_801575C8 == 0) && (func_800EB9B4_FA964(&D_80157600) == 5)) {
				PlaySound2D(0xF6);
				D_801575C8 = 1;
			}
			if (func_800EB9B4_FA964(&D_80157600) >= 5) {
				xDelta = ((D_801575E0.coordinates[0][D_801575E0.unk4] - arg0->positionX) * interactionProgress) / 24.0;
				normalSpeed = ((D_801575E0.coordinates[1][D_801575E0.unk4] - arg0->positionY) * interactionProgress) / 24.0;
				temp_f12 = ((D_801575E0.coordinates[2][D_801575E0.unk4] - arg0->positionZ) * interactionProgress) / 24.0;
				resultX = arg0->positionX + xDelta;
				resultY = arg0->positionY + normalSpeed;
				resultZ = arg0->positionZ + temp_f12;
				SetVehiclePositionX(arg0, resultX);
				SetVehiclePositionY(arg0, resultY);
				SetVehiclePositionZ(arg0, resultZ);
			} else {
				temp_v0_3 = &vehicleInstances[D_80052AE8.vehicleIndex];
				/* Retain X and the heights in their original temporary evaluation order. */
				SetVehiclePositionX(arg0, (f32)(temp_v0_3->positionX +
					(sp92 = temp_v0_3->positionY + 6 * vehicleTypes[temp_v0_3->typeIndex].height,
					 sp90 = (s16)D_80157600.channels[0].posY + arg0->positionY, 0)));
				SetVehiclePositionZ(arg0, (f32) vehicleInstances[D_80052AE8.vehicleIndex].positionZ);
				if (((sp92 - 0x64) < sp90) && (sp90 < (sp92 + 0x5A))) {
					func_800E35E0_F2590(0xAA);
					func_80001144_1D44(0x32, 0xF, 5);
				}
			}

			temp_f0 = (f64) interactionProgress;
			if ((temp_f0 == 24.0) || ((waterLevel >= arg0->positionY) && (temp_f0 > 19.0))) {
				SetVehiclePositionX(arg0, (f32) D_801575E0.coordinates[0][D_801575E0.unk4]);
				/* Keep the shared route address as an IDO register candidate. */
				if (&D_801575E0 && (s32)&D_801575E0) {}
				SetVehiclePositionY(arg0, (f32) D_801575E0.coordinates[1][((volatile Unk801575E0 *)&D_801575E0)->unk4]);
				SetVehiclePositionZ(arg0, (f32) D_801575E0.coordinates[2][D_801575E0.unk4]);
				if ((waterLevel - 0x24) >= arg0->positionY) {
					StartPlayerSwimming();
					interactionProgress = 24.0f;
					func_800EB534_FA4E4(&D_80157600, ANIM_TREAD_WATER, 4, 0);
				} else {
					StopPlayerSwimming();
					func_800EB534_FA4E4(&D_80157600, ANIM_DEFAULT, 0, 0);
				}
				D_80048188 = 0;
				effectPosition.x = arg0->positionX;
				effectPosition.z = arg0->positionZ;
				effectColor[0] = 0xC8;
				effectColor[1] = 0xC8;
				effectColor[2] = 0xC8;
				CreateLandRingEffect(&effectPosition, 0x25, 0xD3, 0x84, effectColor, 0x34, 7, 0);

			}
			arg0->incrementX = 0.0f;
			arg0->incrementY = 0.0f;
			arg0->incrementZ = 0.0f;
			interactionProgress += 1.0f;

			break;
		}
	}
	if (D_80048188 == 0) {
		func_80136198_145148(0);
		temp_v1 = playerStateFlags & PLAYER_STATE_FLAG_DYING;
		if ((temp_v1 != PLAYER_STATE_FLAG_DYING) && (currentPlayerVehicle->hitPoints <= 0)) {
			if (playerStateFlags & PLAYER_STATE_FLAG_SWIMMING) {
				D_80157A38 = 3;
			}
			func_800EB534_FA4E4(&D_80157600, D_8013E59C_14D54C[D_80157A38], 0, 0);
			playerStateFlags |= PLAYER_STATE_FLAG_DYING;
			osSyncPrintf("PLAYER IS DYING\n");
			temp_v1 = playerStateFlags & PLAYER_STATE_FLAG_DYING;
		}
		if (temp_v1 == PLAYER_STATE_FLAG_DYING) {
			func_8000CF4C_DB4C(D_80157600.unk404, D_80157600.channels, 0x10, D_80157600.unk410);
			return;
		}
		xDelta = (f32)arg0->hitPoints / (f32)vehicleTypes[arg0->typeIndex].hitPoints;
		if ((f64)xDelta < 0.25) {
			playerStateFlags = playerStateFlags | PLAYER_STATE_FLAG_LOW_HEALTH;
			if (D_80157600.unk40C == 0x24) {
				arg0->hitPoints = (s16) (arg0->hitPoints + 1);
			}
		} else if ((playerStateFlags & PLAYER_STATE_FLAG_LOW_HEALTH) == PLAYER_STATE_FLAG_LOW_HEALTH) {
			playerStateFlags = playerStateFlags & ~PLAYER_STATE_FLAG_LOW_HEALTH;
			if (D_80157600.unk40C == 0x24) {
				func_800EB534_FA4E4(&D_80157600, ANIM_DEFAULT, 0, 0);
			}
		}
		if ((playerStateFlags & PLAYER_STATE_FLAG_SWIMMING) == PLAYER_STATE_FLAG_SWIMMING) {
			spA4 = ANIM_SWIMMING;
			spA0 = ANIM_TREAD_WATER;
			if (D_80157600.unk40C != 0) {
				arg0->positionY = (s16) (arg0->positionY - 5);
			}
		} else {
			spA4 = ANIM_WALKING;
			if ((waterLevel - 0x24) >= arg0->positionY) {
				StartPlayerSwimming();
			}
			if ((playerStateFlags & PLAYER_STATE_FLAG_LOW_HEALTH) == PLAYER_STATE_FLAG_LOW_HEALTH) {
				spA0 = ANIM_TIRED;
			} else {
				spA0 = ANIM_DEFAULT;
			}
		}
		temp_v0_6 = arg1->stick_x;
		temp_v1_5 = arg1->stick_y;
		scratchFloat = sqrtf((f32) ((temp_v0_6 * temp_v0_6) + (temp_v1_5 * temp_v1_5)));
		magnitude = scratchFloat;
		if (70.0 < (f64) scratchFloat) {
			magnitude = 70.0f;
		}

		if ((playerStateFlags & PLAYER_STATE_FLAG_SWIMMING) != PLAYER_STATE_FLAG_SWIMMING) {
			temp_f0 = (f64) magnitude;
			if (temp_f0 <= 10.0) {
				D_8013FC04_14EBB4[0] -= 0.1;
				normalSpeed = D_8013FC04_14EBB4[0];
				if (normalSpeed < 0.0f) {
					normalSpeed = D_8013FC04_14EBB4[0] = 0.0f;
				}
				spAC = normalSpeed;
			} else if (temp_f0 <= 30.0) {
				normalSpeed = D_8013FC04_14EBB4[0];
				if (0.01 < (f64)normalSpeed) {
					normalSpeed = (f32) ((f64)normalSpeed - 0.1);
					D_8013FC04_14EBB4[0] = normalSpeed;
				}
				if ((f64)normalSpeed < 0.01) {
					normalSpeed = 0.01f;
					D_8013FC04_14EBB4[0] = normalSpeed;
				}
				/* Preserve IDO temporary-FP order across the following speed branches. */
				if ((f32)playerStateFlags < magnitude || (f32)playerStateFlags > magnitude) {}
				if ((f32)(playerStateFlags & PLAYER_STATE_FLAG_SWIMMING) < magnitude || (f32)(playerStateFlags & PLAYER_STATE_FLAG_SWIMMING) > magnitude) {}
				spAC = normalSpeed;
			} else {
				normalSpeed = D_8013FC04_14EBB4[0];
				temp_f12 = (f32) ((temp_f0 - 30.0) / 40.0);
				if (temp_f12 <= normalSpeed) {
					scratchFloat = normalSpeed - temp_f12;
				} else {
					scratchFloat = -(normalSpeed - temp_f12);
				}
				if ((f64) scratchFloat < 0.1) {
					D_8013FC04_14EBB4[0] = temp_f12;
					normalSpeed = D_8013FC04_14EBB4[0];
				} else {
					if (temp_f12 < normalSpeed) {
						normalSpeed = (f32) ((f64) normalSpeed - 0.1);
						if ((f32)playerStateFlags < magnitude || (f32)playerStateFlags > magnitude) {}
						D_8013FC04_14EBB4[0] = normalSpeed;
					} else if (normalSpeed < temp_f12) {
						normalSpeed = (f32) ((f64) normalSpeed + 0.1);
						D_8013FC04_14EBB4[0] = normalSpeed;
					}
				}
				if ((f32)playerStateFlags < magnitude || (f32)playerStateFlags > magnitude) {}
				spAC = normalSpeed;
			}
		} else {
			spAC = (f32) ((f64) magnitude / 70.0);
		}

		if ((arg0->flags & VEHICLE_FLAG_AIRBORNE) && !(arg0->flags & VEHICLE_FLAG_ON_BUILDING) && ((playerStateFlags & PLAYER_STATE_FLAG_SWIMMING) == 0)) {
			D_801575F8 += 1;
			if ((++D_801575D8 == 4) && (arg0->incrementY > 0.0f)) {
				if (BH_ABS((s16)(arg0->direction - D_80157A2C)) < 0x4000) {
					func_800EB534_FA4E4(&D_80157600, ANIM_FLAILING_FRONT, 0, 0);
				} else {
					func_800EB534_FA4E4(&D_80157600, ANIM_FLAILING_BACK, 0, 0);
				}
			}
		} else if (arg0->flags & VEHICLE_FLAG_CAPTURED_BY_ALIEN) {
			if (D_80157600.unk40C != 9) {
				func_800EB534_FA4E4(&D_80157600, ANIM_FLAILING_BACK, 0, 0);
			}
		} else if (D_80157600.unk40C == 8) {
			func_800EB534_FA4E4(&D_80157600, ANIM_ON_FRONT_STANDUP, 0, 0);
		} else if (D_80157600.unk40C == 9) {
			func_800EB534_FA4E4(&D_80157600, ANIM_ON_BACK_STANDUP, 0, 0);
		} else {
			D_801575D8 = 0;
		}
		if (((playerStateFlags & PLAYER_STATE_FLAG_HURT) == PLAYER_STATE_FLAG_HURT) && (D_80157A34 == 0)) {
			func_80001144_1D44(0x46, 0xA, 0xA);
			if (!(arg0->flags & VEHICLE_FLAG_AIRBORNE) && ((playerStateFlags & PLAYER_STATE_FLAG_SWIMMING) != PLAYER_STATE_FLAG_SWIMMING)) {
				func_800EB534_FA4E4(&D_80157600, func_800ED55C_FC50C(arg0, D_80157A2C), 0, 0);
			}
			playerStateFlags &= ~PLAYER_STATE_FLAG_HURT;
			D_80157A34 = 5;
			func_80071148_800F8(1, 2);
		}
		if (D_80157E78 != 0) {
			D_80157E78 -= 1;
		}
		if (D_80157A34 != 0) {
			if (magnitude == 0.0f) {
				D_80157A34 = 0;
			} else {
				D_80157A34 -= 1;
			}
		}
		if ((playerStateFlags & PLAYER_STATE_FLAG_WALL_COLLISION) == PLAYER_STATE_FLAG_WALL_COLLISION) {
			playerStateFlags = playerStateFlags & ~PLAYER_STATE_FLAG_WALL_COLLISION;
		}
		if ((playerStateFlags & PLAYER_STATE_FLAG_JUST_LANDED) == PLAYER_STATE_FLAG_JUST_LANDED) {
			playerStateFlags = playerStateFlags & ~PLAYER_STATE_FLAG_JUST_LANDED;
			if (!(arg0->flags & VEHICLE_FLAG_AIRBORNE) && ((playerStateFlags & PLAYER_STATE_FLAG_SWIMMING) != PLAYER_STATE_FLAG_SWIMMING) && (D_801575F8 >= 0xB)) {
				func_800EB534_FA4E4(&D_80157600, ANIM_LAND, 7, 0);
			}
			D_801575F8 = 0;
		}
		if ((playerStateFlags & PLAYER_STATE_FLAG_COMM_LINK) == PLAYER_STATE_FLAG_COMM_LINK) {
			if (D_80157600.unk40C != 0x30) {
				func_800EB534_FA4E4(&D_80157600, ANIM_USE_COMM_LINK, 0, 0);
			}
			if (((Unk8007F878_404 *) D_80157600.unk404)->unkE50 == 0) {
				func_800EB534_FA4E4(&D_80157600, ANIM_DEFAULT, 0, 0);
				func_8001A068_1AC68(); // leads to comms comms msgs being called
				playerStateFlags &= ~PLAYER_STATE_FLAG_COMM_LINK;
			}
		} else if (D_801575DC != weaponSelect) {
			if ((playerStateFlags & 4) != 4) {
				func_800EB534_FA4E4(&D_80157600, ANIM_HOLSTER_OBJ, 0, 0);
			}
			if ((func_800EB9B4_FA964(&D_80157600) >= 2) && ((s32) func_800EB9BC_FA96C(&D_80157600) == 6)) {
				osSyncPrintf("Selecting weapon:%d\n", weaponSelect);
				if ((weaponSelect >= 0xA) || (weaponSelect < 0)) {
					weaponSelect = 1;
				}
				if ((weaponSelect == 1) && (func_800EF0B0_FE060(D_8013E45C_14D40C[1].modelDisplayList) == 0)) {
					weaponSelect = 0;
				}
				D_801575DC = (s32) weaponSelect;
			}
		}
		if (D_8013E5AC_14D55C[D_80157600.unk40C].unk4 & 0x80) {
			D_801575D0 = 0;
			if (func_800EB9C4_FA974(D_801575DC, &D_80157600) != 0) {
				D_80159236 = vehicleTypes[arg0->typeIndex].weapon1;
				func_800EABE0_F9B90(arg0);
				func_8012B150_13A100((s32)arg0, 0, (Vec3s *)D_80158FF4,
					D_80158FEC != NULL ? (s32)D_80158FEC : (s32)D_80158FF4);
			}
			if ((((Unk8007F878_404 *) D_80157600.unk404)->unkE50 == 0) && ((playerStateFlags & PLAYER_STATE_FLAG_MOVING) == PLAYER_STATE_FLAG_MOVING)) {
				if ((playerStateFlags & PLAYER_STATE_FLAG_AIMING) == PLAYER_STATE_FLAG_AIMING) {
					D_80157600.unk40C = D_8013E45C_14D40C[D_801575DC].unk00;
				} else {
					func_800EB534_FA4E4(&D_80157600, ANIM_DEFAULT, 0, 0);
				}
			}
		}
		if (((playerStateFlags & PLAYER_STATE_FLAG_AIMING) != PLAYER_STATE_FLAG_AIMING) && (D_80157600.unk40C == D_8013E45C_14D40C[D_801575DC].unk00)) {
			func_800EB534_FA4E4(&D_80157600, ANIM_DEFAULT, 0, 0);
		}
		if (D_8013E5AC_14D55C[D_80157600.unk40C].unk4 & 0x480) {
			sp94.x = D_80159020->positionX / 4;
			sp94.y = D_80159020->positionY / 4;
			sp94.z = D_80159020->positionZ / 4;
			spAC = func_800EA604_F95B4(&arg0->positionX, &sp94);
		}
		aiming = playerStateFlags & PLAYER_STATE_FLAG_AIMING;
		/* Keep the aiming value in its original IDO live range. */
		if ((f32)aiming < magnitude || aiming == 0) {}
		if ((D_80157600.unk40C == 0x23) || (D_80157600.unk40C == 0x24)) {
			D_801575D0 += 1;
		} else if (D_801575D0 >= 0x65) {
			D_801575D0 = 0x64;
		}
		if (aiming == PLAYER_STATE_FLAG_AIMING) {
			D_801575D0 = 0;
		}
		if ((D_801575D0 == 0x63) && (D_801575DC == 0)) {
			func_800EB534_FA4E4(&D_80157600, ANIM_COCK_GUN, 0, 0);
			/* One source line preserves the original MOVE/store scheduling. */
			D_801575D0 = 0x64; aiming = playerStateFlags & PLAYER_STATE_FLAG_AIMING;
		}
		if (aiming != PLAYER_STATE_FLAG_AIMING) {
			func_800EB7CC_FA77C(&D_80157600, spA0, spA4, spAC);
		}
	}
	func_800EB8A4_FA854(&D_80157600, spAC);
	if (D_8013E5AC_14D55C[D_80157600.unk40C].unk4 & 4) {
		func_8000D8DC_E4DC((Unk8007F878_404 *) D_80157600.unk404, (Unk8007F878_404 *) D_80157600.unk408,
			   D_80157600.channels, 0x10, spAC, D_80157600.unk410);
	} else {
		if (D_80157600.unk40C == 0x38) {
			func_8000CF4C_DB4C(D_80157600.unk404, D_80157600.channels, 0x10, D_80157600.unk410);
		}
		func_8000CF4C_DB4C(D_80157600.unk404, D_80157600.channels, 0x10, D_80157600.unk410);
	}
	if ((arg0->flags & 0x1000) && (playerStateFlags & PLAYER_STATE_FLAG_STRUGGLING)) {
		func_8000CF4C_DB4C(D_80157600.unk404, D_80157600.channels, 0x10, D_80157600.unk410);
	}
	func_800EBA54_FAA04((Unk80052B40 *) arg0, D_80157600.unk40C, D_80157600.channels);
	if (D_80157600.unk40C != 0) {
		D_8013FC04_14EBB4[0] = 0.0f;
	}
}

s32 D_801575C8;
s32 D_801575CC;


// Is first weapon model valid
s32 func_800EF0B0_FE060(s32 arg0)
{
	ShadowModelCommand buf;
	ShadowModelCommand *ptr;
	s32 count;
	s32 sum;
	ptr = (ShadowModelCommand *)func_80012000_12C00(arg0);
	count = 0;
	sum = 0;
	do
	{
		buf = *ptr++;
		count++;
		sum += buf.command.opcode;
	} while (buf.command.opcode != -0x48 || count >= 0x39);

	if (currentControllerStates[1].button & BUTTON_Z)
	{
		return 0;
	}
	if (sum == -0x88E && count == 0x38)
	{
		return 1;
	}
	return 0;
}

// This checks the player modifier and writes values that cause either
// normal or black adam to be rendered
void func_800EF14C_FE0FC(VehicleInstance *arg0) {
	Vec3i spAC;
	Unk80052B40 spA8;
	s16 sp9C[3];
	Unk80052B40 spA4;
	f32 sp6C[10] = {0.8f, 0.7f, 0.6f, 0.5f, 0.4f, 0.0f, 0.4f, 0.5f, 0.6f, 0.7f};
	PlayerRenderSettings sp60 = {{0, 75, 0x96FF, 0xFF96, 0x6400}};
	static u16 powerupTimer = 0;

	if (D_80157A3C != 0) {
		if (1) {
			gSPTexture(displayListCursor++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
			gDPSetTextureLUT(displayListCursor++, G_TT_RGBA16);

			func_800039D0_45D0(NULL, NULL, &D_800311A0, matrixCursor);
			gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);

			spA8.unk0 = arg0->positionX;
			spA8.unk2 = arg0->positionY;
			spA8.unk4 = arg0->positionZ;
			spA4.unk0 = 0x4000 - arg0->direction;
			spA4.unk2 = 0;
			spA4.unk4 = 0;
			sp9C[0] = D_80157A3C;
			sp9C[1] = 0x1000 / (D_80157A3C + 1);
			sp9C[2] = D_80157A3C;

			func_800039D0_45D0(&spA8, &spA4, (Unk80052B40 *)sp9C, matrixCursor);
			gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_NOPUSH | G_MTX_MUL | G_MTX_MODELVIEW);

			spAC.x = 0;
			spAC.z = 0;
			spAC.y = D_80157600.channels[0].posY * 65536.0f;
			spA4.unk0 = D_80157600.channels[0].unk2 * 8;
			spA4.unk2 = D_80157600.channels[0].unk4 * 8;
			spA4.unk4 = D_80157600.channels[0].unk0 * 8;

			func_8000C81C_D41C(&spAC.x, (s16 *)&spA4, NULL, matrixCursor);
			gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_NOPUSH | G_MTX_MUL | G_MTX_MODELVIEW);

			gSPSegment(displayListCursor++, 0x07, K0_TO_PHYS(matrixCursor));
			gSPSegment(displayListCursor++, 0x06, func_80011FAC_12BAC(D_8013E45C_14D40C[D_801575DC].modelDisplayList));

			func_8000CC3C_D83C(D_80157600.channels, 0x10);
		}
		if (1) {
			sp9C[2] = 0x100;
			sp9C[0] = sp9C[1] = sp9C[2];
			if ((D_80157600.unk40C == 0x38) && (func_800EB9B4_FA964(&D_80157600) == 3)) {
				if (powerupTimer == 0) {
					func_800D0614_DF5C4(currentPlayerVehicle->positionX, currentPlayerVehicle->positionY + 0x36, currentPlayerVehicle->positionZ, 0x55, 0xFA, 0xA0, 0x50,
						0);
					func_80001144_1D44(0x14, 0, 5);
					func_801371B8_146168(0, 0x16A, currentPlayerVehicle->positionX, currentPlayerVehicle->positionY, currentPlayerVehicle->positionZ, 1.0f);
					powerupTimer = 5;
				}

				sp9C[2] = sp6C[(s32)func_800EB9BC_FA96C(&D_80157600)] * 256.0f;
				sp9C[0] = sp9C[1] = sp9C[2];
			}

			func_800039D0_45D0(NULL, NULL, (Unk80052B40 *)sp9C, matrixCursor++);

			if (powerupTimer > 0) {
				powerupTimer = powerupTimer;
				if (gameplayMode == GAMEPLAY_MODE_NORMAL) {
					powerupTimer--;
				}
			}
			if (powerupTimer >= 6) {
				powerupTimer = 5;
			}
		}
		if (gameInfoFlags & D_80052ACD_FLAG_USE_BLACK_ADAM_MODEL) {
			gSPDisplayList(displayListCursor++, K0_TO_PHYS(&D_50408F0));
			return;
		}

		gSPDisplayList(displayListCursor++, K0_TO_PHYS(&D_10031E0));
	}
}

// Black Adam animations controller? called by his behavior and on-death functions
s32 func_800EF650_FE600(AlienInstance *arg0) {
	s32 pad3[2];
	s32 sp34;
	f32 sp2C;

	sp34 = arg0->speed >> 5;
	if (sp34 < 2) {
		sp34 = 2;
	}
	if (sp34 >= 0xF) {
		sp34 = 0xE;
	}

	func_800EBA54_FAA04((Unk80052B40 *) arg0, D_80157A48.unk40C, D_80157A48.channels);

	if ((arg0->flags & 0x80000000) && (D_80157E78 == 0)) {
			if (((arg0->flags & 0x40000000) == 0) && (D_80157E70 == 0)) {
				osSyncPrintf("play shot anim\n");
				func_800EB534_FA4E4(&D_80157A48, (D_80157E74 >> 0xE) + 0x14, 0, 0);
			}
			D_80157E78 = 0x1E;
	}

	if (D_80157E78 != 0) {
		D_80157E78--;
	}

	if ((arg0->flags & ALIEN_FLAG_UNKD) && ((D_8013E5AC_14D55C[D_80157A48.unk40C].unk4 & 0x480) == 0)) {
		arg0->speed = 0;
		func_800EB534_FA4E4(&D_80157A48, D_8013E45C_14D40C[D_80157E7C].unk08, 0, 0);
	}

	if (D_8013E5AC_14D55C[D_80157A48.unk40C].unk4 & 0x80) {
		if (func_800EB9C4_FA974(D_80157E7C, &D_80157A48) != 0) {
			func_80087188_96138((u8)(arg0 - alienInstances), 0, 0x18);
		}

		if ((((Unk8007F878_404 *) D_80157A48.unk404)->unkE50 == 0) && ((arg0->flags & ALIEN_FLAG_UNKD) == 0)) {
			func_800EB534_FA4E4(&D_80157A48, ANIM_DEFAULT, 0, 0);
		}
	}

	if (((arg0->unk24 == 3) || (arg0->unk24 == 5)) && (D_80157A48.unk40C != ANIM_BLACK_ADAM_POWERUP)) {
		func_800EB534_FA4E4(&D_80157A48, ANIM_BLACK_ADAM_POWERUP, 0, 0);
	}

	if ((arg0->unk24 == 6) && (D_80157A48.unk40C != ANIM_TIRED)) {
		func_800EB534_FA4E4(&D_80157A48, ANIM_TIRED, 0, 0);
	}

	if ((arg0->unk24 == 7) && (D_80157A48.unk40C != ANIM_SHOT_DEAD)) {
		func_800EB534_FA4E4(&D_80157A48, ANIM_SHOT_DEAD, 0, 0);
	}

	sp2C = (f32) ((f64) (sp34 - 2) / 12.0);
	func_800EB7CC_FA77C(&D_80157A48, ANIM_DEFAULT, ANIM_WALKING, sp2C);
	func_800EB8A4_FA854(&D_80157A48, sp2C);

	if (D_8013E5AC_14D55C[D_80157A48.unk40C].unk4 & 4) {
		func_8000D8DC_E4DC(
			D_80157A48.unk404,
			D_80157A48.unk408,
			&D_80157A48,
			0x10,
			sp2C,
			D_80157A48.unk410
		);
	} else {
		func_8000CF4C_DB4C(D_80157A48.unk404, D_80157A48.channels, 0x10, D_80157A48.unk410);
	}

	if (D_8013E5AC_14D55C[D_80157A48.unk40C].unk4 & 0x480) {
		return 1;
	}
	if (D_8013E5AC_14D55C[D_80157A48.unk40C].unk4 & 0x50) {
		return 2;
	}
	return 0;
}

// AI - Builds the model-view matrix stack for an alien and draws its animated model
// one call, thru func DrawComplexObjects
void func_800EF9F0_FE9A0(s16 arg0)
{
	s32 modelDisplayList;
	Unk80052B40 sp5C;
	AlienInstance *alien;
	s32 spPad[2];
	Unk80052B40 sp48;
	s32 spBot;
	alien = &alienInstances[arg0];
	modelDisplayList = alienTypes[alien->typeIndex].modelDL;
	func_800039D0_45D0(NULL, NULL, &D_800311A0, matrixCursor);
	gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), (G_MTX_NOPUSH | G_MTX_LOAD) | G_MTX_MODELVIEW);
	sp5C.unk0 = alien->positionX;
	sp5C.unk2 = alien->positionY;
	sp5C.unk4 = alien->positionZ;
	sp48.unk0 = 0x4000 - alien->facing;
	sp48.unk2 = 0;
	sp48.unk4 = 0;
	func_800039D0_45D0(&sp5C, &sp48, &D_800311A0, matrixCursor);
	gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), (G_MTX_NOPUSH | G_MTX_MUL) | G_MTX_MODELVIEW);
	sp5C.unk0 = (sp5C.unk4 = 0);
	sp5C.unk2 = (s16)D_80157A48.channels[0].posY;
	sp48.unk0 = D_80157A48.channels[0].unk2 << 3;
	sp48.unk2 = D_80157A48.channels[0].unk4 << 3;
	sp48.unk4 = D_80157A48.channels[0].unk0 << 3;
	func_800039D0_45D0(&sp5C, &sp48, NULL, matrixCursor);
	gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), (G_MTX_NOPUSH | G_MTX_MUL) | G_MTX_MODELVIEW);
	gSPSegment(displayListCursor++, 0x07, K0_TO_PHYS(matrixCursor));
	func_8000CC3C_D83C(D_80157A48.channels, 0x10);
	gSPDisplayList(displayListCursor++, modelDisplayList);
}

void func_800EFC28_FEBD8(u8 arg0) {
	s16 idx;
	AlienInstance *alien;

	idx = func_8007956C_8851C(0x12);
	alien = &alienInstances[idx];
	alien->positionX = currentPlayerVehicle->positionX;
	alien->positionZ = currentPlayerVehicle->positionZ + 0x50;
	if (arg0 == 0) {
		alienTypes[arg0].modelDL = (s32)&D_5040770;
		alien->unk24 = 0x10;
	}
}
