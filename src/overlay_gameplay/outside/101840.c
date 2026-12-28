#include <ultra64.h>
#include "common.h"
#include "core/linker_symbols.h"
#include "overlay_gameplay/outside/constData.h"
#include "overlay_gameplay/outside/linker_symbols.h"
#include "overlay_gameplay/outside/101840.h"
#include "overlay_gameplay/outside/108BF0.h"
#include "overlay_gameplay/outside/884C0.h"
#include "overlay_gameplay/outside/BF9C0.h"
#include "overlay_gameplay/outside/buildings.h"
#include "overlay_gameplay/outside/CFE30.h"
#include "overlay_gameplay/outside/missions.h"
#include "overlay_gameplay/outside/F7870.h"
#include "overlay_gameplay/outside/F6A50.h"
#include "overlay_gameplay/outside/B8290_tail.h"
#include "overlay_gameplay/outside/B49C0.h"
#include "overlay_gameplay/outside/7F220.h"
#include "overlay_gameplay/outside/148000.h"
#include "overlay_gameplay/outside/145D70.h"
#include "overlay_gameplay/outside/1416E0.h"
#include "core/53F0.h"
#include "core/1B100.h"
#include "core/12C80.h"
#include "core/1050.h"
#include "overlay_level/greece/18D7E0.h"

/* ====================== .bss ====================== */

s8 D_80157FF0[8];
u8 D_80157FF8;
u8 D_80157FF9;
s16 D_80157FFA;
s32 D_80157FFC;
UnkF9230ShadowWalker D_80158000[8];

s32 D_8013FCD0_14EC80 = 0;
/* Five level palettes per effect variant, three RGB colors per level. */
EffectRgb D_8013FCD4_14EC84[3][5][3] = {
	{
		{{0x8C, 0x00, 0x00}, {0x46, 0xFF, 0x28}, {0xFF, 0xFF, 0x00}},
		{{0xD2, 0x23, 0x00}, {0xFF, 0x62, 0x00}, {0xFA, 0x78, 0x00}},
		{{0xC3, 0x96, 0x00}, {0x82, 0x5A, 0xD7}, {0x14, 0x14, 0x5A}},
		{{0xAF, 0x8C, 0x05}, {0x50, 0xA0, 0x82}, {0x50, 0xDC, 0xE6}},
		{{0x00, 0x00, 0x00}, {0x00, 0x00, 0x00}, {0x00, 0x00, 0x00}},
	},
	{
		{{0xC8, 0x00, 0x00}, {0x46, 0xFF, 0x28}, {0xFF, 0x6E, 0x00}},
		{{0xFF, 0x55, 0x7D}, {0xFF, 0xC3, 0x00}, {0xFF, 0xFF, 0x00}},
		{{0xF0, 0xB4, 0x00}, {0x78, 0xFA, 0xD2}, {0xFF, 0xD2, 0xFF}},
		{{0x00, 0xA0, 0xAA}, {0x1E, 0x6E, 0x3C}, {0xA5, 0xFF, 0x82}},
		{{0x00, 0x00, 0x00}, {0x00, 0x00, 0x00}, {0x00, 0x00, 0x00}},
	},
	{
		{{0xC8, 0x00, 0x00}, {0x3C, 0x96, 0x14}, {0xFF, 0xFF, 0x00}},
		{{0xEB, 0x6E, 0x00}, {0xFF, 0xA0, 0x37}, {0xFF, 0xFF, 0x00}},
		{{0xA0, 0x00, 0x78}, {0x5A, 0x41, 0x85}, {0xC3, 0xE6, 0x78}},
		{{0x41, 0x55, 0x69}, {0x28, 0x69, 0x5F}, {0x73, 0xE1, 0x78}},
		{{0x37, 0x37, 0x37}, {0x6E, 0x4B, 0x69}, {0xA0, 0x82, 0x7D}},
	},
};
s32 D_8013FD5C_14ED0C[5] = {220, 255, 180, 100, 0};
s32 D_8013FD70_14ED20 = 0x20;
s32 D_8013FD74_14ED24 = 0xAF;
VehicleInstance *D_8013FD78_14ED28 = &vehicleInstances[114];
s32 D_8013FD7C_14ED2C = 0;
s32 D_8013FD80_14ED30 = 0x00FB0000;
s16 D_8013FD84_14ED34 = 0;
s32 D_8013FD88_14ED38 = 0;
s32 D_8013FD8C_14ED3C = 0;
s32 D_8013FD90_14ED40[5] = {-256, -256, -256, -256, -256};
s32 D_8013FDA4_14ED54 = 0;
Unk8013FDA8Entry D_8013FDA8_14ED58[156] = {
	{0x00000000, 0x00000000, {0, 0, 0}, 0x0000},
	{0x09043D50, (u32)func_800FEB04_10DAB4, {0, 0, -12}, 0x0007},
	{0x05030F18, (u32)func_800FF334_10E2E4, {0, 9, 59}, 0x000B},
	{0x050312E8, (u32)func_800FF258_10E208, {-55, 1, 32}, 0x0007},
	{0x050312E8, (u32)func_800FF258_10E208, {-15, 23, -15}, 0x0007},
	{0x050312E8, (u32)func_800FF258_10E208, {0, 41, 63}, 0x0007},
	{0x0904FC88, (u32)func_800FF794_10E744, {0, 62, 0}, 0x0005},
	{0x050445A0, (u32)func_800FEB04_10DAB4, {3, 16, -1}, 0x000B},
	{0x0904F7E0, (u32)func_800FF90C_10E8BC, {0, 8, 28}, 0x0005},
	{0x050312E8, (u32)func_800FF258_10E208, {9, 2, 28}, 0x0017},
	{0x090517D0, (u32)func_800FF80C_10E7BC, {55, 31, 35}, 0x0005},
	{0x050312E8, (u32)func_800FF258_10E208, {2, 0, 30}, 0x0006},
	{0x090517D0, (u32)func_800FF88C_10E83C, {-55, 31, 35}, 0x0005},
	{0x050312E8, (u32)func_800FF258_10E208, {2, 0, 30}, 0x0006},
	{0x090528E8, (u32)func_800FE910_10D8C0, {0, 0, 0}, 0x0007},
	{0x090528E8, (u32)func_800FE910_10D8C0, {-75, 0, 0}, 0x0007},
	{0x050312E8, (u32)func_800FF258_10E208, {-32, 62, 26}, 0x0007},
	{0x050312E8, (u32)func_800FF258_10E208, {-30, 53, 10}, 0x0007},
	{0x050312E8, (u32)func_800FF258_10E208, {0, 227, 302}, 0x0007},
	{0x050312E8, (u32)func_800FF258_10E208, {-23, 36, 0}, 0x0007},
	{0x050312E8, (u32)func_800FF258_10E208, {-32, 58, 33}, 0x0007},
	{0x05030F18, (u32)func_800FF334_10E2E4, {0, 13, 69}, 0x000B},
	{0x050312E8, (u32)func_800FF258_10E208, {-57, 15, 41}, 0x0007},
	{0x050312E8, (u32)func_800FF258_10E208, {-23, 36, 0}, 0x0007},
	{0x0905FBB0, (u32)func_800FF794_10E744, {0, 0, -36}, 0x0005},
	{0x0905FD78, (u32)func_800FF90C_10E8BC, {0, 93, 12}, 0x0005},
	{0x050312E8, (u32)func_800FF258_10E208, {0, 3, 26}, 0x0006},
	{0x0A04EB10, (u32)func_800FF794_10E744, {0, 0, 0}, 0x0005},
	{0x0A04F1D8, (u32)func_800FF90C_10E8BC, {0, 121, 80}, 0x0005},
	{0x0A04F580, (u32)func_800FE910_10D8C0, {0, 0, 0}, 0x0007},
	{0x0A04F898, (u32)func_800FE910_10D8C0, {0, 0, 0}, 0x0007},
	{0x050312E8, (u32)func_800FF258_10E208, {-22, 0, 150}, 0x0017},
	{0x05030BA0, (u32)func_800FF334_10E2E4, {0, 73, -80}, 0x000B},
	{0x050312E8, (u32)func_800FF258_10E208, {0, 87, 39}, 0x0007},
	{0x0A0520C0, (u32)func_800FF794_10E744, {0, 82, 0}, 0x0005},
	{0x0A0523C8, (u32)func_800FF90C_10E8BC, {0, 7, 0}, 0x0005},
	{0x050312E8, (u32)func_800FF258_10E208, {7, 3, 44}, 0x0017},
	{0x05030E30, (u32)func_800FF334_10E2E4, {-90, -15, 146}, 0x000B},
	{0x05030E30, (u32)func_800FF334_10E2E4, {95, -15, 146}, 0x000B},
	{0x050312E8, (u32)func_800FF258_10E208, {6, -3, 269}, 0x0017},
	{0x0A057FF8, (u32)func_800FED60_10DD10, {0, 0, 0}, 0x0007},
	{0x0A057DB0, (u32)func_800FE910_10D8C0, {-11, -424, 46}, 0x0007},
	{0x0A057DB0, (u32)func_800FE954_10D904, {-11, -424, -46}, 0x0007},
	{0x05030FF8, (u32)func_800FF334_10E2E4, {0, 0, 80}, 0x000B},
	{0x05032038, (u32)func_800FF5A8_10E558, {-2, 52, 47}, 0x000B},
	{0x050312E8, (u32)func_800FF258_10E208, {0, 23, 52}, 0x0007},
	{0x0A05D690, (u32)func_800FF984_10E934, {0, 81, 0}, 0x0005},
	{0x0A05D8A0, (u32)func_800FE910_10D8C0, {0, 0, 0}, 0x0005},
	{0x050312E8, (u32)func_800FF258_10E208, {0, 9, 206}, 0x0006},
	{0x0A05C9B0, (u32)func_800FF90C_10E8BC, {0, 63, 77}, 0x0005},
	{0x050312E8, (u32)func_800FF258_10E208, {0, 0, 191}, 0x0006},
	{0x050312E8, (u32)func_800FF258_10E208, {27, 42, 10}, 0x0007},
	{0x00000000, (u32)func_800FE910_10D8C0, {0, 59, -45}, 0x0007},
	{0x050312E8, (u32)func_800FF258_10E208, {-15, 75, -17}, 0x0017},
	{0x05030BA0, (u32)func_800FF334_10E2E4, {-83, 9, 112}, 0x000B},
	{0x05030BA0, (u32)func_800FF334_10E2E4, {81, 9, 112}, 0x000B},
	{0x050312E8, (u32)func_800FF258_10E208, {146, 14, 65}, 0x0017},
	{0x0A06A430, (u32)func_800FF794_10E744, {0, 0, -13}, 0x0005},
	{0x050445A0, (u32)func_800FEB04_10DAB4, {11, 94, 0}, 0x000B},
	{0x0A06A938, (u32)func_800FF90C_10E8BC, {0, 68, 51}, 0x0005},
	{0x050312E8, (u32)func_800FF258_10E208, {0, 2, 115}, 0x0006},
	{0x050312E8, (u32)func_800FF258_10E208, {38, 83, 49}, 0x0007},
	{0x0A06E760, (u32)func_800FF794_10E744, {0, 87, 295}, 0x0005},
	{0x0A06E520, (u32)func_800FF90C_10E8BC, {-2, 40, 9}, 0x0005},
	{0x050312E8, (u32)func_800FF258_10E208, {-12, 2, 44}, 0x0017},
	{0x05030E30, (u32)func_800FF334_10E2E4, {0, 16, 136}, 0x000B},
	{0x050312E8, (u32)func_800FF258_10E208, {-82, 9, 74}, 0x0017},
	{0x050312E8, (u32)func_800FF258_10E208, {0, 0, 0}, 0x0017},
	{0x050312E8, (u32)func_800FF258_10E208, {30, 47, 16}, 0x0007},
	{0x0B04F860, (u32)func_800FEB5C_10DB0C, {0, 0, 0}, 0x0005},
	{0x0B04FAE8, (u32)func_800FECD4_10DC84, {-32, 0, 51}, 0x0027},
	{0x0B04FAE8, (u32)func_800FEC78_10DC28, {-32, 0, -47}, 0x0027},
	{0x0B04FAE8, (u32)func_800FECD4_10DC84, {34, 0, 51}, 0x0007},
	{0x0B04FAE8, (u32)func_800FEC78_10DC28, {34, 0, -47}, 0x0006},
	{0x050312E8, (u32)func_800FF258_10E208, {22, 38, 9}, 0x0007},
	{0x050312E8, (u32)func_800FF258_10E208, {22, 38, 9}, 0x0007},
	{0x050312E8, (u32)func_800FF258_10E208, {30, 56, 3}, 0x0007},
	{0x050312E8, (u32)func_800FF258_10E208, {48, 47, 21}, 0x0007},
	{0x050312E8, (u32)func_800FF258_10E208, {36, 52, 12}, 0x0007},
	{0x05031F30, (u32)func_800FF5A8_10E558, {0, 74, 86}, 0x000B},
	{0x050312E8, (u32)func_800FF258_10E208, {23, -28, 217}, 0x0007},
	{0x05031DB0, (u32)func_800FF5A8_10E558, {0, 38, 44}, 0x000B},
	{0x050312E8, (u32)func_800FF258_10E208, {46, -54, 119}, 0x0007},
	{0x050312E8, (u32)func_800FF258_10E208, {47, 95, 74}, 0x0007},
	{0x0B05EF00, (u32)func_800FF794_10E744, {0, 77, 0}, 0x0005},
	{0x0B05F778, (u32)func_800FF90C_10E8BC, {0, 10, 0}, 0x0005},
	{0x050312E8, (u32)func_800FF258_10E208, {11, 0, 45}, 0x0007},
	{0x050312E8, (u32)func_800FF258_10E208, {38, 64, 20}, 0x0007},
	{0x0B0659E8, (u32)func_800FF794_10E744, {0, 95, -35}, 0x0005},
	{0x0B065600, (u32)func_800FF90C_10E8BC, {0, 18, 0}, 0x0005},
	{0x050312E8, (u32)func_800FF258_10E208, {22, 38, 9}, 0x0007},
	{0x0B04B808, (u32)func_800FE9AC_10D95C, {0, 1, -6}, 0x0007},
	{0x0B04B490, (u32)func_800FEA2C_10D9DC, {49, 122, -56}, 0x0007},
	{0x050312E8, (u32)func_800FEAA0_10DA50, {22, 38, 9}, 0x0007},
	{0x0B0694D0, (u32)func_800FF794_10E744, {0, 59, -12}, 0x0005},
	{0x050445A0, (u32)func_800FEB04_10DAB4, {-14, 41, 39}, 0x000B},
	{0x0B069960, (u32)func_800FF90C_10E8BC, {0, 31, 75}, 0x0005},
	{0x050312E8, (u32)func_800FF258_10E208, {0, -6, 136}, 0x0007},
	{0x050312E8, (u32)func_800FF258_10E208, {38, 55, 24}, 0x0007},
	{0x050312E8, (u32)func_800FF258_10E208, {37, 95, 86}, 0x0007},
	{0x050312E8, (u32)func_800FF258_10E208, {22, 38, 9}, 0x0007},
	{0x050523D0, (u32)func_800FE9AC_10D95C, {79, 88, 0}, 0x0007},
	{0x050523D0, (u32)func_800FE9AC_10D95C, {-79, 88, 0}, 0x0007},
	{0x05052028, (u32)func_800FFA00_10E9B0, {0, 74, -74}, 0x0007},
	{0x05051650, (u32)func_800FF90C_10E8BC, {-37, 71, -57}, 0x0025},
	{0x05051B48, (u32)func_800FFCB8_10EC68, {0, 0, 0}, 0x0005},
	{0x050312E8, (u32)func_800FF2BC_10E26C, {0, 31, 67}, 0x0007},
	{0x05051650, (u32)func_800FF90C_10E8BC, {38, 71, -57}, 0x0045},
	{0x05051B48, (u32)func_800FFCB8_10EC68, {0, 0, 0}, 0x0005},
	{0x050312E8, (u32)func_800FF2BC_10E26C, {0, 31, 67}, 0x0007},
	{0x00000000, (u32)func_800FE910_10D8C0, {32, 31, 8}, 0x0007},
	{0x00000000, (u32)func_800FFCB8_10EC68, {0, 0, 71}, 0x0005},
	{0x00000000, (u32)func_800FE910_10D8C0, {0, 0, 45}, 0x0005},
	{0x00000000, (u32)func_800FFC3C_10EBEC, {8, 0, 36}, 0x0005},
	{0x00000000, (u32)func_800FF2BC_10E26C, {0, 0, 25}, 0x0007},
	{0x00000000, (u32)func_800FF90C_10E8BC, {-75, 30, 0}, 0x0085},
	{0x00000000, (u32)func_800FE910_10D8C0, {-4, 11, 32}, 0x0007},
	{0x00000000, (u32)func_800FE910_10D8C0, {-32, -5, 39}, 0x0027},
	{0x00000000, (u32)func_800FE910_10D8C0, {-33, 6, 8}, 0x0007},
	{0x00000000, (u32)func_800FE910_10D8C0, {-33, 31, 8}, 0x0007},
	{0x00000000, (u32)func_800FFCB8_10EC68, {0, 0, 71}, 0x0005},
	{0x00000000, (u32)func_800FE910_10D8C0, {0, 0, 45}, 0x0005},
	{0x00000000, (u32)func_800FFC3C_10EBEC, {8, 0, 36}, 0x0005},
	{0x00000000, (u32)func_800FF2BC_10E26C, {0, 0, 25}, 0x0007},
	{0x00000000, (u32)func_800FE910_10D8C0, {-8, 76, -125}, 0x0087},
	{0x00000000, (u32)func_800FE910_10D8C0, {0, 0, 0}, 0x0007},
	{0x00000000, (u32)func_800FE910_10D8C0, {0, 0, 0}, 0x0007},
	{0x0C04E5F8, (u32)func_800FF794_10E744, {0, 72, -15}, 0x0005},
	{0x0C04E230, (u32)func_800FF90C_10E8BC, {5, 7, -8}, 0x0005},
	{0x050312E8, (u32)func_800FF258_10E208, {-4, 0, 66}, 0x0006},
	{0x0C052F70, (u32)func_800FF794_10E744, {0, 48, 14}, 0x0005},
	{0x0C052888, (u32)func_800FF90C_10E8BC, {0, 78, 25}, 0x0005},
	{0x050312E8, (u32)func_800FF258_10E208, {0, -30, 154}, 0x0006},
	{0x05031BC0, (u32)func_800FF5A8_10E558, {0, 67, 148}, 0x000B},
	{0x05031BC0, (u32)func_800FF5A8_10E558, {0, 97, -157}, 0x000B},
	{0x0C057DB0, (u32)func_800FEDBC_10DD6C, {0, 32, 163}, 0x0007},
	{0x050312E8, (u32)func_800FF258_10E208, {-54, 158, 103}, 0x0007},
	{0x0C05A0D8, (u32)func_800FF794_10E744, {0, 45, 135}, 0x0005},
	{0x0C059F30, (u32)func_800FF90C_10E8BC, {0, 25, 0}, 0x0005},
	{0x050312E8, (u32)func_800FF258_10E208, {19, 2, 30}, 0x0017},
	{0x050312E8, (u32)func_800FF258_10E208, {74, 0, 8}, 0x0017},
	{0x05031F30, (u32)func_800FF5A8_10E558, {0, 92, 48}, 0x000B},
	{0x05031F30, (u32)func_800FF5A8_10E558, {0, 55, 48}, 0x000B},
	{0x050312E8, (u32)func_800FF258_10E208, {0, -50, 143}, 0x0007},
	{0x05030E30, (u32)func_800FF334_10E2E4, {0, 96, -45}, 0x000B},
	{0x0C05ED20, (u32)func_800FE910_10D8C0, {0, 120, 45}, 0x000B},
	{0x050312E8, (u32)func_800FF258_10E208, {0, 99, 89}, 0x0007},
	{0x050312E8, (u32)func_800FF258_10E208, {31, 52, 17}, 0x0007},
	{0x0C067C68, (u32)func_800FF720_10E6D0, {0, 87, -219}, 0x0005},
	{0x0C0679D0, (u32)func_800FF390_10E340, {0, 25, 223}, 0x000A},
	{0x0C06A120, (u32)func_800FF794_10E744, {4, 94, -82}, 0x0007},
	{0x0C064CB8, (u32)func_800FF794_10E744, {0, 44, -71}, 0x0005},
	{0x0C064850, (u32)func_800FF90C_10E8BC, {0, 14, -20}, 0x0005},
	{0x050312E8, (u32)func_800FF258_10E208, {0, 0, 0}, 0x0006},
	{0x0C04F5B0, (u32)func_800FF164_10E114, {3, 45, 63}, 0x0007},
	{0x050312E8, (u32)func_800FF258_10E208, {39, 82, -8}, 0x0007}
};
VehicleFlightSpec D_80140768_14F718[14] = {
	{0, 0, 0, 20, 0},
	{35, 30, 33, 20, 6000},
	{44, 30, 34, 20, 6000},
	{48, 15, 4, 20, 8000},
	{71, 34, 35, 20, 5000},
	{100, 32, 36, 20, 5000},
	{56, 31, 36, 20, 5000},
	{71, 0, 2, 8, 8000},
	{0, 0, 2, 5, 6000},
	{64, 0, 2, 5, 9000},
	{87, 0, 250, 7, 5000},
	{52, 0, 2, 10, 8000},
	{93, 0, 2, 5, 8000},
	{8, 25, 18, 20, 5750}
};
RoadTileInfo D_801407F4_14F7A4[] = {
	{0xE0, 0xE0, 0x10, 0x5B, 0x0A, 0x00},
	{0x80, 0x80, 0x0A, 0xAA, 0x0C, 0x00},
	{0xE0, 0xE0, 0x20, 0x00, 0x0A, 0x00},
	{0x80, 0x80, 0x0A, 0xAA, 0x0C, 0x00},
	{0x40, 0x40, 0x00, 0x00, 0x05, 0x00},
	{0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
	{0x80, 0x80, 0x0A, 0xAA, 0x03, 0x00},
	{0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
	{0xE0, 0xE0, 0x10, 0x5B, 0x0A, 0x00},
	{0x40, 0x40, 0x00, 0x00, 0x05, 0x00},
	{0x80, 0x80, 0x00, 0x00, 0x03, 0x00},
	{0x80, 0x80, 0x00, 0x00, 0x0C, 0x00},
	{0x80, 0x80, 0x0A, 0xAA, 0x03, 0x00},
	{0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
	{0xC0, 0xC0, 0x00, 0x00, 0x0A, 0x00},
	{0x80, 0x80, 0x00, 0x00, 0x0F, 0x00},
	{0x40, 0x80, 0x00, 0x00, 0x04, 0x00},
	{0x80, 0xC4, 0x00, 0x00, 0x02, 0x00},
	{0x80, 0x80, 0x00, 0x00, 0x0E, 0x00},
	{0x80, 0x80, 0x00, 0x00, 0x07, 0x00},
	{0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
	{0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
	{0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
	{0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
	{0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
	{0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
	{0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
	{0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
	{0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
	{0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
	{0x80, 0x80, 0x00, 0x00, 0x0C, 0x00},
	{0x80, 0x80, 0x00, 0x00, 0x03, 0x00}
};
f32 D_801408B4_14F864[7][11] = {
	{70.0f, 120.0f, 180.0f, 240.0f, 260.0f, 300.0f, 400.0f, 500.0f, 2.0f, 0.8f, 0.5f},
	{90.0f, 170.0f, 250.0f, 400.0f, 500.0f, 700.0f, 900.0f, 1100.0f, 2.0f, 0.8f, 0.7f},
	{90.0f, 140.0f, 200.0f, 300.0f, 400.0f, 500.0f, 600.0f, 700.0f, 2.0f, 0.8f, 0.7f},
	{700.0f, 9999.0f, 9999.0f, 9999.0f, 9999.0f, 9999.0f, 9999.0f, 9999.0f, 2.0f, 0.8f, 0.5f},
	{4600.0f, 9999.0f, 9999.0f, 9999.0f, 9999.0f, 9999.0f, 9999.0f, 9999.0f, 2.0f, 0.8f, 0.4f},
	{1000.0f, 9999.0f, 9999.0f, 9999.0f, 9999.0f, 9999.0f, 9999.0f, 9999.0f, 2.0f, 0.8f, 0.7f},
	{1000.0f, 9999.0f, 9999.0f, 9999.0f, 9999.0f, 9999.0f, 9999.0f, 9999.0f, 2.0f, 0.8f, 0.7f}
};
s32 D_801409E8_14F998 = 0;
s16 D_801409EC_14F99C = 0;

// US func_800F2890_101840 (src: GUESS, high)
void GetWalkerInfo(u8 arg0, s32 *arg1, s32 *arg2, u8 *arg3) {
	s32 sp1C;
	UnkF9230ShadowWalker *walker;

	if (arg0 >= 9) {
		osSyncPrintf("Error in walker index");
	}

	if (D_80157FF0[arg0] != -1) {
		osSyncPrintf("Attempt to get info on unallocated walker ID");
	}

	if (arg0 < 8 && D_80157FF0[arg0] == -1) {
		walker = &D_80158000[arg0];
		*arg1 = *(s32*)&walker->limbs[0].unk10;
		*arg2 = *(s32*)&walker->limbs[0].unk14;
		*arg3 = walker->limbs[0].unk22;
	} else {
		*arg3 = 0xFF;
	}
}

void func_800F2980_101930(UnkF9230ShadowWalker *walker) {
	s32 sp7C;
	s32 sp78;
	s32 pad1;
	s32 pad2;
	s16 sp6E;
	s16 sp6C;
	s16 sp6A;
	s16 sp68;
	s16 var_s4;
	s16 var_v0;
	s32 var_s3;
	u8 temp_s0;
	Unk801601F0 *temp_v0;

	var_s4 = walker->limbs[0].unk23;
	temp_v0 = &D_801601F0[(u8)var_s4];
	sp6E = temp_v0->unk10;
	sp6C = temp_v0->unk6;
	sp6A = temp_v0->unk4;
	temp_s0 = temp_v0->unkC;
	var_s4 = temp_v0->unkE;
	if (walker->limbs[0].unk22 & 0x80) {
		sp68 = walker->limbs[0].unk1A;
		var_v0 = walker->limbs[0].unk18;
	} else {
		var_v0 = walker->limbs[0].unk18;
		sp68 = var_v0;
	}
	if (walker->limbs[0].unk22 == 0x10) {
		sp68 = 0;
	}
	sp7C = (s32)(walker->limbs[0].position.x + (walker->limbs[0].unk1C * ((f32)coss(var_v0) / 32768.0)));
	sp78 = (s32)(walker->limbs[0].position.z + (walker->limbs[0].unk1C * ((f32)sins(walker->limbs[0].unk18) / 32768.0)));
	walker->limbs[0].position.anchorX = sp7C;
	walker->limbs[0].position.anchorZ = sp78;
	var_s3 = 0;
	if (temp_s0 / 2 > 0) {
		do {
			s32 pre_angle = sp68 - var_s4;
			if (walker->limbs[var_s3 + 1].unk23 == 0) {
				var_v0 = pre_angle - 0x4000;
				walker->limbs[var_s3 + 1].unk6 = (s32) ((((f32) coss(var_v0) / 32768.0) * sp6C) + sp7C);
				walker->limbs[var_s3 + 1].unk8 = (s32) ((((f32) sins(var_v0) / 32768.0) * sp6C) + sp78);
				walker->limbs[var_s3 + 1].unk1A = (s32) ((((f32) coss(var_v0) / 32768.0) * sp6A) + sp7C);
				walker->limbs[var_s3 + 1].unk1C = (s32) ((((f32) sins(var_v0) / 32768.0) * sp6A) + sp78);
				var_v0 = sp68 + var_s4 + 0x4000;
				walker->limbs[var_s3 + (temp_s0 / 2) + 1].unk6 = (s32) ((((f32) coss(var_v0) / 32768.0) * sp6C) + sp7C);
				walker->limbs[var_s3 + (temp_s0 / 2) + 1].unk8 = (s32) ((((f32) sins(var_v0) / 32768.0) * sp6C) + sp78);
				walker->limbs[var_s3 + (temp_s0 / 2) + 1].unk1A = (s32) ((((f32) coss(var_v0) / 32768.0) * sp6A) + sp7C);
				walker->limbs[var_s3 + (temp_s0 / 2) + 1].unk1C = (s32) ((((f32) sins(var_v0) / 32768.0) * sp6A) + sp78);
				var_s4 += sp6E;
			}
			var_s3 += 1;
		} while (var_s3 != (temp_s0 / 2));
	}
}

// US func_800F2D48_101CF8 (src: GUESS, medium)
void ForceWalker(u8 arg0, s16 arg1, s16 arg2) {
	UnkF9230ShadowWalker *walker;
	u8 count;
	s16 i;
	s16 temp;

	if ((s32)arg0 >= 9) {
		osSyncPrintf("Error in walker index");
	}

	if (D_80157FF0[arg0] != -1) {
		osSyncPrintf("Attempt to force unallocated walker ID");
	}

	walker = &D_80158000[arg0];
	if (walker->limbs[0].unk22 == 2) {
		return;
	}

	walker->limbs[0].words[0] = arg1;
	walker->limbs[0].words[1] = arg2;
	walker->limbs[0].words[4] = arg1;
	walker->limbs[0].words[5] = arg2;
	walker->limbs[0].words[2] = arg1;
	walker->limbs[0].words[3] = arg2;
	walker->limbs[0].unk1C = 0;

	func_800F2980_101930(walker);

	count = D_801601F0[walker->limbs[0].unk23].unkC;
	if (count > 0) {
		i = 0;
		do {
			if (walker->limbs[i + 1].unk23 == 0) {
				temp = walker->limbs[i + 1].unk1A;
				walker->limbs[i + 1].unk1E = temp;
				walker->limbs[i + 1].unk14 = temp;

				temp = walker->limbs[i + 1].unk1C;
				walker->limbs[i + 1].unk20 = temp;
				walker->limbs[i + 1].unk18 = temp;

				temp = walker->limbs[i + 1].unk6;
				walker->limbs[i + 1].unkA = temp;
				walker->limbs[i + 1].unk0 = temp;

				temp = walker->limbs[i + 1].unk8;
				walker->limbs[i + 1].unkC = temp;
				walker->limbs[i + 1].unk4 = temp;
			}
			i += 1;
		} while (i < count);
	}

	walker->limbs[0].unk1E = 0;
	func_800F49A4_103954(walker);
}

// US func_800F2ED8_101E88 (src: GUESS, medium)
void MoveWalker(u8 arg0, s16 arg1, s16 arg2, s16 arg3, u8 arg4)
{
	UnkF9230ShadowWalker *new_var;
	if (((s32)arg0) >= 9)
	{
		osSyncPrintf("Error in walker index");
	}
	new_var = &D_80158000[arg0];
	if (D_80157FF0[arg0] != (-1))
	{
		osSyncPrintf("Attempt to move unallocated walker ID");
	}
	{
		s32 negArg1;
		u8 state;
		UnkF9230ShadowWalker *walker;
		walker = new_var;
		state = walker->limbs[0].unk22;
		negArg1 = -arg1;
		if (state != 0x10)
		{
			s32 temp_v0;
			temp_v0 = (negArg1 < arg1) ? (arg1) : (negArg1);
			if (((temp_v0 >= 0xD) || (arg2 != walker->limbs[0].unk18)) && (state != 4))
			{
				walker->limbs[0].unk22 = (arg4 & 0x80) | 1;
				state = walker->limbs[0].unk22;
			}
			walker->limbs[0].unk1C = (s16)((D_801601F0[walker->limbs[0].unk23].unk12 * arg1) / 8);
			walker->limbs[0].unk18 = arg2;
			if (state & 0x80)
			{
				walker->limbs[0].unk1A = arg3;
			}
			if (negArg1 == 0)
			{
				*((s32 *)(&walker->limbs[0].unk0)) = *((s32 *)(&walker->limbs[0].unk10));
				*((s32 *)(&walker->limbs[0].unk4)) = *((s32 *)(&walker->limbs[0].unk14));
			}
			func_800F2980_101930(walker);
		}
	}
}

void func_800F3038_101FE8(u8 arg0)
{
	UnkF9230ShadowWalker *walker;
	u8 count;
	u8 i;
	if (arg0 >= 9)
	{
		osSyncPrintf("Error in walker index");
	}
	if (D_80157FF0[arg0] != (-1))
	{
		osSyncPrintf("Attempt to move unallocated walker ID");
	}
	walker = &D_80158000[arg0];
	count = D_801601F0[walker->limbs[0].unk23].unkC;
	walker->limbs[0].unk22 = 2;
	if (count > 0)
	{
		i = 0;
		do
		{
			UnkF9230ShadowLimb *limb = &walker->limbs[i];
			UnkF9230ShadowLimb *next = limb + 1;
			if (next->unk23 == 1)
			{
				next->unk23 = 2;
			}
			if (next->unk23 == 0)
			{
				next->unk23 = 1;
			}
			i++;
		} while (i < count);
	}
	walker->unk168 = 0;
	walker->unk16A = 0;
	if (D_801601F0[walker->limbs[0].unk23].unkA >= 0x64)
	{
		walker->unk16C = 0x1E;
	}
	else
	{
		walker->unk16C = 0x3C;
	}
}

void func_800F3190_102140(u8 arg0)
{
	UnkF9230ShadowWalker *walker;
	u8 count;
	u8 i;
	if (arg0 >= 9)
	{
		osSyncPrintf("Error in walker index");
	}
	if (D_80157FF0[arg0] != (-1))
	{
		osSyncPrintf("Attempt to move unallocated walker ID");
	}
	walker = &D_80158000[arg0];
	walker->limbs[0].unk22 = 8;
	count = D_801601F0[walker->limbs[0].unk23].unkC;

	for (i = 0; i < count; i++)
	{
		UnkF9230ShadowLimb *limb = &walker->limbs[i];
		UnkF9230ShadowLimb *next = limb + 1;
		if (next->unk23 == 1)
		{
			next->unk23 = 2;
		}
		if (next->unk23 == 0)
		{
			next->unk23 = 1;
		}
	}
	walker->unk168 = 0;
	walker->unk16A = 0;
	if (D_801601F0[walker->limbs[0].unk23].unkA >= 0x64)
	{
		walker->unk16C = 0x1E;
	}
	else
	{
		walker->unk16C = 0x3C;
	}
}

void func_800F32EC_10229C(u8 arg0, u8 arg1)
{
	UnkF9230ShadowWalker *walker;
	u8 i;
	u8 count;

	if (arg0 >= 9)
	{
		osSyncPrintf("Error in walker index");
	}
	if (D_80157FF0[arg0] != -1)
	{
		osSyncPrintf("Attempt to move unallocated walker ID");
	}
	walker = &D_80158000[arg0];
	walker->limbs[0].unk22 = 4;
	count = D_801601F0[walker->limbs[0].unk23].unkC;

	for (i = 0; i < count; i++)
	{
		UnkF9230ShadowLimb *limb = &walker->limbs[i];
		UnkF9230ShadowLimb *next = &limb[1];

		if (next->unk23 == 1)
		{
			next->unk23 = 2;
		}
		if (arg1 & (1 << i))
		{
			next->unk23 = 1;
			next->unk22 = func_800C2274_D1224(limb[1].unk14, limb[1].unk16, limb[1].unk18, 0);
		}
	}
	walker->unk168 = 0;
	walker->unk16A = 0;
	if (D_801601F0[walker->limbs[0].unk23].unkA >= 0x64)
	{
		walker->unk16C = 0x1E;
	}
	else
	{
		walker->unk16C = 0x3C;
	}
}

void func_800F34AC_10245C(u8 arg0) {
	UnkF9230ShadowWalker *walker;
	
	if (arg0 >= 9) {
		osSyncPrintf("Error in walker index");
	}
	if (D_80157FF0[arg0] != -1) {
		osSyncPrintf("Attempt to move unallocated walker ID");
	}
	walker = &D_80158000[arg0];
	walker->limbs[0].unk22 = 0x10;
	walker->limbs[0].words[0] = walker->limbs[0].words[4];
	walker->limbs[0].words[1] = walker->limbs[0].words[5];
	walker->unk16A = alienInstances[walker->alienIdx].positionY + D_8014DD50[alienInstances[walker->alienIdx].rootJointIndex].unk2;
}

void func_800F3580_102530(u8 arg0) {
	UnkF9230ShadowWalker *walker = &D_80158000[arg0];
	walker->limbs[0].unk22 = 0;
}

void func_800F35AC_10255C(u8 arg0, s16 arg1) {
	s32 temp_v1;
	
	temp_v1 = arg0;
	
	if (arg0 >= 9) {
		osSyncPrintf("Error in walker index");
	}
	
	if (D_80157FF0[arg0] != -1) {
		osSyncPrintf("Attempt to move unallocated walker ID");
	}
	
	if (temp_v1 < 8 && D_80157FF0[arg0] == -1) {
		D_80158000[arg0].limbs[0].unk20 = arg1;
	}
}

// called during level initialization; uses some likely shield-wall related data
void func_800F3670_102620(void) {
	u8 i;
	s32 j;

	D_80157FF8 = 0;
	for (i = 0; i < 8; i++) {
		D_80157FF0[i] = i;
	}
	for (j = 0; j < 12; j = (u8)(j + 1)) {
		D_801601F0[j] = D_801470C0_156070[currentLevel - 1][j];
	}
}

// Free walker
// US func_800F375C_10270C (src: GUESS, high)
void FreeWalker(s8 arg0) {
	osSyncPrintf("FREE WALKER %d: %d walkers allocated\n", arg0, D_80157FF8);
	if (arg0 >= 8 || arg0 < -1) {
		osSyncPrintf("Error in walker index", arg0);
		return;
	}
	if (D_80157FF0[arg0] != -1 && arg0 != -1) {
		osSyncPrintf("Attempt to free unallocated walker ID %d\n", arg0);
		return;
	}
	if (arg0 == -1) {
		for (arg0 = 0; arg0 < 8; arg0++) {
			D_80157FF0[arg0] = arg0;
		}
		D_80157FF8 = 0;
		return;
	}
	D_80157FF0[arg0] = arg0;
	D_80157FF8--;
}

s32 func_800F384C_1027FC(UnkF9230Arg0 *arg0, s16 arg1, volatile s16 arg2, s16 arg3) {
	volatile s16 sp36;
	f32 var_f2;
	s32 sp36_s32;
	s32 height;

	func_8011E6FC_12D6AC(arg2, arg3, (s16 *)&sp36);
	sp36_s32 = alienInstances[arg0->unk144].typeIndex;
	height = alienTypes[sp36_s32].bodyHeight;

	if (height < 0x33) {
		var_f2 = 3.0f;
	} else {
		var_f2 = 2.0f;
	}

	sp36_s32 = sp36;
	if ((f32)sp36_s32 < (f32)arg1 - (f32)height * var_f2) {
		sp36_s32 = (s16)((f32)arg1 - (f32)height * var_f2);
	} else if ((f32)arg1 - (f32)height * var_f2 < (f32)sp36_s32) {
		sp36_s32 = (s16)((f32)arg1 + (f32)height * var_f2);
	}

	if (arg1 < sp36_s32) {
		sp36 = (s16)sp36_s32;
		sp36_s32 = (s16)(GetTerrainHeightFixed(arg2, arg3) >> 8);
	}

	return sp36_s32;
}

// US func_800F3990_102940 (src: GUESS, high)
s16 AllocateWalker(u8 arg0, u8 arg1) {
	UnkF9230ShadowWalker *walker;
	s16 angleStep;
	u8 slot;
	s16 alienZ;
	s16 alienY;
	u8 alienIdx;
	s16 innerRadius;
	s16 outerRadius;
	s32 i;
	s32 index;
	s32 activeCount;
	s16 baseAngle;
	s16 alienX;
	s32 halfCount;
	ShadowWalkerSlotResult resultSlot;
	AlienInstance *inst;
	s32 padResult0;
	s32 padResult1;

	alienIdx = arg0;
	inst = &alienInstances[alienIdx];
	alienX = inst->positionX;
	alienZ = inst->positionZ;
	alienY = inst->direction;
	if (D_80157FF8 >= 8) {
		osSyncPrintf("CANNOT ALLOCATE NEW WALKER!!!\n");
		return -1;
	}

	for (slot = 0; ; ) {
		if (D_80157FF0[slot] != -1) {
			D_80157FF0[slot] = -1;
			resultSlot.words[0] = slot;
			break;
		}
		slot++;
		if (slot >= 8) {
			resultSlot.words[0] = slot;
			break;
		}
	}
	((u8 *)((s32)&D_80157FF8 ^ 0))[0] = D_80157FF8 + 1;
	if (arg1)
	{
	}
	if (arg0)
	{
	}
	if (alienY) {}
	if (inst) {}
	activeCount = D_80157FF8; osSyncPrintf("ALLOCATE WALKER %d: %d walkers allocated\n", resultSlot.words[0], activeCount);

	walker = &D_80158000[slot];

	walker->limbs[0].words[0] = alienX;
	walker->limbs[0].words[1] = alienZ;
	walker->limbs[0].words[4] = alienX;
	walker->limbs[0].words[5] = alienZ;
	walker->limbs[0].unk18 = alienY;
	walker->limbs[0].unk1A = alienY;
	walker->limbs[0].unk1C = 0;
	walker->limbs[0].unk22 = 0;
	walker->limbs[0].unk20 = 0;
	walker->alienIdx = alienIdx;
	baseAngle = D_801601F0[arg1].unkE;
	walker->limbs[0].words[2] = alienX;
	walker->limbs[0].words[3] = alienZ;
	walker->limbs[0].unk1E = 0;
	walker->limbs[0].unk23 = arg1;

	angleStep = D_801601F0[arg1].unk10;
	outerRadius = D_801601F0[arg1].unk6;
	innerRadius = D_801601F0[arg1].unk4;
	index = 0;
	halfCount = D_801601F0[arg1].unkC / 2;
	if (D_801601F0[arg1].unkC) {}

	if (halfCount > 0) {
		i = 0;
		do {
			UnkF9230ShadowLimb *a;
			UnkF9230ShadowLimb *an;
			UnkF9230ShadowLimb *b;
			UnkF9230ShadowLimb *bn;
			s16 y;

			a = &walker->limbs[index + 1];
			a->unk23 = 0;
			an = &walker->limbs[index + 1];

			an->unk14 = (s32)((((f32)coss((u16)((walker->limbs[0].unk18 - baseAngle) - 0x4000)) / 32768.0) * (f64)innerRadius) + (f64)alienX);
			an->unk18 = (s32)((((f32)sins((u16)((walker->limbs[0].unk18 - baseAngle) - 0x4000)) / 32768.0) * (f64)innerRadius) + (f64)alienZ);
			an->unk16 = D_8014DD50[inst->rootJointIndex].unk2 + inst->positionY;
			an->unk0 = (s32)((((f32)coss((u16)((walker->limbs[0].unk18 - baseAngle) - 0x4000)) / 32768.0) * (f64)outerRadius) + (f64)alienX);
			an->unk4 = (s32)((((f32)sins((u16)((walker->limbs[0].unk18 - baseAngle) - 0x4000)) / 32768.0) * (f64)outerRadius) + (f64)alienZ);
			an->unk2 = func_800F384C_1027FC((UnkF9230Arg0 *)walker, an->unk16, an->unk0, an->unk4);
			an->unkA = an->unk0;
			an->unkC = an->unk4;

			b = &walker->limbs[i + 1 + halfCount];
			b->unk23 = 0;
			bn = &walker->limbs[i + 1 + halfCount];

			bn->unk14 = (s32)((((f32)coss((u16)((walker->limbs[0].unk18 + baseAngle) + 0x4000)) / 32768.0) * (f64)innerRadius) + (f64)alienX);
			bn->unk18 = (s32)((((f32)sins((u16)((walker->limbs[0].unk18 + baseAngle) + 0x4000)) / 32768.0) * (f64)innerRadius) + (f64)alienZ);
			bn->unk16 = D_8014DD50[inst->rootJointIndex].unk2 + inst->positionY;
			bn->unk0 = (s32)((((f32)coss((u16)((walker->limbs[0].unk18 + baseAngle) + 0x4000)) / 32768.0) * (f64)outerRadius) + (f64)alienX);
			bn->unk4 = (s32)((((f32)sins((u16)((walker->limbs[0].unk18 + baseAngle) + 0x4000)) / 32768.0) * (f64)outerRadius) + (f64)alienZ);
			bn->unk2 = func_800F384C_1027FC((UnkF9230Arg0 *)walker, bn->unk16, bn->unk0, bn->unk4);
			bn->unkA = bn->unk0;
			bn->unkC = bn->unk4;

			index++;
			i = index & 0xFF;
			index = i;
			if (i)
			{
			}
			baseAngle += angleStep;
		} while ((s32)(s64)i < halfCount);
	}

	func_800F2980_101930(walker);
	func_800F49A4_103954(walker);
	return resultSlot.halves[1];
}

s16 func_800F3EE4_102E94(u8 arg0, s16 arg1, s16 arg2, s16 arg3, s32 arg4, u8 arg5)
{
	float new_var;
	f64 ratio;
	ratio = arg0 / (f32)arg5;
	if (ratio < 0.5)
	{
		return arg1 + ((s16)(arg3 - arg1) * (f32)(ratio / 0.5));
	}
	new_var = (s16)(arg3 - arg2) * ((f32)(1.0 - ((f32)(ratio - 0.5) / (0.5 * 1.0))));
	return (s32)(new_var + arg2) ^ 0;
}

s16 func_800F4028_102FD8(u8 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, u8 arg5) {
	f32 temp_f0;
	f32 var_f2;
	s16 temp_a1;
	s16 temp_a2;
	s32 temp_t0;
	s32 temp_t6;

	temp_t6 = arg0;
	temp_a2 = arg2;
	temp_a1 = arg1;
	temp_t0 = temp_t6;
	if ((s32)arg5 >= temp_t0) {
		temp_f0 = (f32)((s32)(arg4 * (arg5 - temp_t0)) / (s32)arg5);
		var_f2 = (f32)temp_a1;
		var_f2 += (((f32)(arg3 - temp_a1) * sqrtf((f32)(arg4 * arg4) - (temp_f0 * temp_f0))) / (f32)arg4);
	} else {
		temp_f0 = (f32)((s32)(arg4 * ((temp_t0 - arg5) + 1)) / (s32)arg5);
		var_f2 = (f32)temp_a2;
		var_f2 += (((f32)(arg3 - temp_a2) * sqrtf((f32)(arg4 * arg4) - (temp_f0 * temp_f0))) / (f32)arg4);
	}
	return (s16)(s32)var_f2;
}

s32 func_800F41E0_103190(s32 arg0, s32 arg1, s16 arg2, s16 arg3) {
	return (s32) (((arg3 - arg2) * arg0) + (arg1 * arg2)) / arg3;
}

void func_800F4258_103208(UnkF9230ShadowWalker *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 *arg5, s16 *arg6)
{
	s16 angle[2];
	f32 angleOffset;
	s32 dx;
	s32 dz;
	f32 dist;
	f32 distSq;
	s16 baseX;
	s16 baseR;

	dx = arg3 - arg1;
	dz = arg4 - arg2;
	baseX = D_801601F0[arg0->limbs[0].unk23].unk0;
	baseR = D_801601F0[arg0->limbs[0].unk23].unk2;
	distSq = (f32)((dx * dx) + (dz * dz));
	if (distSq <= 0.0f)
	{
		dist = 0.0f;
	}
	else
	{
		dist = sqrtf(distSq);
	}
	distSq = (-(((baseR * baseR) - (dist * dist)) - (baseX * baseX))) / ((2 * dist) * baseX);
	if (distSq > D_801449E0_153990.value)
	{
		distSq = D_801449E8_153998[0];
	}
	angleOffset = (((f32)((s16)(0x4000 - func_80003680_4280(distSq)))) * D_801449F0_1539A0.value) / 32768.0;
	dx = ((((((f32)Atan2s(dx, dz))) * D_801449F8_1539A8.value) / 32768.0));
	angle[1] = dx;
	*arg5 = (cosf(((((f32)(s16)dx) + angleOffset) * 3.14) / 180.0) * baseX) + arg1;
	*arg6 = (sinf(((((f32)angle[1]) + angleOffset) * 3.14) / 180.0) * baseX) + arg2;
}

s32 func_800F450C_1034BC(u8 arg0, u8 arg1) {
	u32 angle;

	osSyncPrintf("-----------------------------\n");
	osSyncPrintf("\t%d,%d\n", arg0, arg1);
	angle = ((u32)arg0 << 0xF) / arg1;
	angle = (u16)angle;
	osSyncPrintf("\t%d\n", (s32)angle, angle);
	{
		f32 cos_val;
	cos_val = (f32)coss(angle) / 32768.0;
	osSyncPrintf("\t%f\n", cos_val);

	if ((s32)arg0 < (s32)arg1 / 2) {
		cos_val = 1.0 - cos_val;
	} else {
		cos_val = (cos_val >= 0.0f ? cos_val : -cos_val) + 1.0;
	}

	cos_val /= 2;
	osSyncPrintf("\t%f\n", cos_val);
	angle = (u32)((f32)(u32)arg1 * cos_val);
	angle = (u8)angle;
	osSyncPrintf("\t%d\n", (s32)angle);
	}
	return angle;
}

void func_800F4748_1036F8(UnkF9230ShadowWalker *arg0, u8 arg1, u8 arg2)
{
	UnkF9230ShadowLimb *entry;
	s32 tempA;
	UnkF9230ShadowLimb *next;
	u8 animLerp;
	u8 pad_42;
	s16 sp40;
	s16 sp3E;
	s16 sp3A_pad;
	s16 sp3A;
	entry = &arg0->limbs[arg2];
	next = &entry[1];
	animLerp = D_801601F0[arg0->limbs[0].unk23].unk12;
	if (entry[1].unk23 == 0)
	{
		if (arg0->limbs[0].unk22 == 0x10)
		{
			next->unkA = (func_800038E0_44E0() % 10) + next->unk0;
			next->unkC = (func_800038E0_44E0() % 10) + next->unk4;
			return;
		}
		tempA = func_800F41E0_103190(next->unk0, next->unk6, arg1, animLerp);
		next->unkC = func_800F41E0_103190(next->unk4, next->unk8, arg1, animLerp);
		next->unkA = tempA;
		sp40 = func_800F384C_1027FC((UnkF9230Arg0 *)arg0, next->unk16, next->unk0, next->unk4);
		sp3E = func_800F384C_1027FC((UnkF9230Arg0 *)arg0, next->unk16, next->unk6, next->unk8);
		sp3A = next->unk2;
		next->unk2 = func_800F3EE4_102E94(arg1, sp40, sp3E, (sp40 + D_801601F0[arg0->limbs[0].unk23].unk13), 0x20, animLerp);
		if ((D_801601F0[arg0->limbs[0].unk23].unk14 == 2) || ((D_801601F0[arg0->limbs[0].unk23].unk14 == 1) && (D_801601F0[arg0->limbs[0].unk23].unk8 >= 0x10)))
		{
			if ((sp3E == next->unk2) && (next->unk2 < sp3A))
			{
				func_80137468_146418(arg0->alienIdx, 6);
			}
		}
	}
}

void func_800F49A4_103954(UnkF9230ShadowWalker *walker) {
	UnkF9230ShadowLimb *entry;
	s16 spB2;
	s16 animFrame;
	s16 footX;
	s16 footZ;
	s16 rootY;
	s16 spA8;
	s16 spA6;
	s16 currX;
	s16 currZ;
	s16 yawDeg;
	s16 posX;
	s16 posZ;
	s16 distA;
	u8 limbCount;
	u8 animLerp;
	s16 distB;
	s16 legRadius;
	u8 parentAlien;
	s32 i;

	parentAlien = walker->alienIdx;
	posX = (s16)walker->limbs[0].words[4];
	posZ = (s16)walker->limbs[0].words[5];

	limbCount = D_801601F0[walker->limbs[0].unk23].unkC;
	animLerp = D_801601F0[walker->limbs[0].unk23].unk12;

	for (i = 0; i < limbCount; i = (i + 1) & 0xFF) {
		entry = &walker->limbs[i + 1];
		if (entry->unk23 != 0) {
			continue;
		}

		animFrame = (s16)(animLerp * 2);
		footX = func_800F41E0_103190(entry->unk14, entry->unk1A, walker->limbs[0].unk1E, animFrame);
		footZ = func_800F41E0_103190(entry->unk18, entry->unk1C, walker->limbs[0].unk1E, animFrame);
		entry->unk1E = footX;
		entry->unk20 = footZ;

		if (walker->limbs[0].unk22 == 0x10) {
			entry->unk16 = walker->unk16A;
		} else {
			entry->unk16 = alienInstances[parentAlien].positionY + D_8014DD50[alienInstances[parentAlien].rootJointIndex].unk2;
		}

		spB2 = entry->unk16;
		animFrame = walker->limbs[0].unk1E;

		if (!(animLerp < animFrame)) {
			if (!(i & 1)) {
				func_800F4748_1036F8(walker, (u8)animFrame, (u8)i);
				animFrame = walker->limbs[0].unk1E;
			}
		}

		if (!(animFrame < animLerp)) {
			if ((i % 2) == 1) {
				func_800F4748_1036F8(walker, (u8)(animFrame - animLerp), (u8)i);
			}
		}

		currX = entry->unkA;
		currZ = entry->unkC;
		rootY = entry->unk2;

		yawDeg = (s16)(((f64)(f32)Atan2s((f32)(currX - footX), (f32)(currZ - footZ)) * 180.0) / 32768.0);

		distA = (s16)sqrtf((f32)(((currX - posX) * (currX - posX)) + ((currZ - posZ) * (currZ - posZ))));
		distB = (s16)sqrtf((f32)(((footX - posX) * (footX - posX)) + ((footZ - posZ) * (footZ - posZ))));

		func_800F4258_103208(walker, distB, spB2, distA, rootY, &spA8, &spA6);

		legRadius = (s16)(sinf((f32)(((f64)yawDeg * 3.141592654) / 180.0f)) * (f32)spA8);
		spA8 = (s16)(cosf((f32)(((f64)yawDeg * 3.141592654) / 180.0f)) * (f32)spA8);

		entry->unkE = posX + spA8;
		entry->unk10 = spA6;
		entry->unk12 = posZ + legRadius;
	}
}

void func_800F4DB0_103D60(void) {
	s32 var_fp;
	UnkF9230ShadowWalker *walker;
	s32 limb;
	u8 i;
	u8 lerp;
	s32 pad;

	var_fp = 1;
	for (i = 0; i < 8; i++) {
		if (D_80157FF0[i] == -1) {

			walker = &D_80158000[i];
			if (((i + (u32)D_80052A8C) & 0xF) == 0) {
				if ((((walker->limbs[0].unk22 == 2) || (walker->limbs[0].unk22 == 4) || (walker->limbs[0].unk22 == 8)) ? 1 : 0) == 0 && walker->limbs[0].unk22 != 0x10) {
					if ((alienInstances[walker->alienIdx].typeIndex == ALIEN_NULL) || !(alienInstances[walker->alienIdx].flags & 0x80000) || ((alienInstances[walker->alienIdx].flags & 0x80000) && (i != (u32)(alienInstances[walker->alienIdx].flags & 7)))) {
						if (alienInstances[walker->alienIdx].typeIndex != ALIEN_NULL) {
							if (alienInstances[walker->alienIdx].flags & 0x600) {
								FreeActiveObject(walker->alienIdx);
								CreateColoredExplosionEffect(alienInstances[walker->alienIdx].positionX, alienInstances[walker->alienIdx].positionY, alienInstances[walker->alienIdx].positionZ, alienTypes[alienInstances[walker->alienIdx].typeIndex].collisionRadius, 0);
								func_800F3038_101FE8(i);
							} else {
								RemoveAlien(walker->alienIdx);
								FreeWalker(i);
							}
						}
						osSyncPrintf("AARRGGH!! Alien buggered off leaving it's legs behind!\n");
						continue;
					}
				}
			}
			if ((alienInstances[walker->alienIdx].stage != 0xFF) && (currentShieldWallIndex != alienInstances[walker->alienIdx].stage)) {
				walker->limbs[0].unk22 = 0;
			}
			if ((walker->limbs[0].unk22 == 0) || (walker->limbs[0].unk22 == 4)) {
				for (limb = 0; limb < D_801601F0[walker->limbs[0].unk23].unkC; limb = (limb + 1) & 0xFF) {
					if (walker->limbs[limb + 1].unk23 == 0) {
						walker->limbs[limb + 1].unk16 = alienInstances[walker->alienIdx].positionY + D_8014DD50[alienInstances[walker->alienIdx].rootJointIndex].unk2;
					}
				}
				if (walker->limbs[0].unk22 == 0) {
					continue;
				}
			}

			if (((walker->limbs[0].unk22 == 2) || (walker->limbs[0].unk22 == 4) || (walker->limbs[0].unk22 == 8)) ? 1 : 0) {

				walker->unk168 = walker->unk168 + 1;
				walker->unk16C = walker->unk16C - ((walker->unk16C >> 3) >= 0 ? (walker->unk16C >> 3) : -(walker->unk16C >> 3)) - 2;

				switch (walker->limbs[0].unk22) {
				case 2:
					if (walker->unk168 == 0x28) {
						FreeWalker(i);
					}
					break;
				case 8:
					if (walker->unk16C < 0) {
						walker->unk16C = walker->unk16C / 2;
					}
					if (walker->unk168 == 0x78) {
						FreeWalker(i);
					}
					break;
				case 4:
					for (limb = 0; limb < D_801601F0[walker->limbs[0].unk23].unkC; limb = (limb + 1) & 0xFF) {
						if (walker->limbs[limb + 1].unk23 != 2) {
							var_fp = 0;
						}
					}
					if (var_fp != 0) {
						FreeWalker(i);
					}
					break;
				}

				walker->unk16A = walker->unk16A + walker->unk16C;
				continue;
			} else {
				lerp = D_801601F0[walker->limbs[0].unk23].unk12;

				if (walker->limbs[0].unk1E == 0) {

					walker->limbs[0].words[0] = walker->limbs[0].words[2];
					walker->limbs[0].words[4] = walker->limbs[0].words[2];
					walker->limbs[0].words[1] = walker->limbs[0].words[3];
					walker->limbs[0].words[5] = walker->limbs[0].words[3];
					for (limb = 0; limb < D_801601F0[walker->limbs[0].unk23].unkC; limb = (limb + 1) & 0xFF) {
						if (walker->limbs[limb + 1].unk23 == 0) {
							walker->limbs[limb + 1].unk14 = walker->limbs[limb + 1].unk1A;
							walker->limbs[limb + 1].unk18 = walker->limbs[limb + 1].unk1C;
						}
					}

					func_800F2980_101930(walker);
					if (walker->limbs[0].unk18 == walker->limbs[0].unk1A) {

						if ((BH_ABS(walker->limbs[0].unk1C) < 0xC) && (walker->limbs[0].unk22 != 0x10)) {
							walker->limbs[0].unk22 = 0;
						}
					}
				}

				if (((lerp * 2) == walker->limbs[0].unk1E) || (lerp == walker->limbs[0].unk1E)) {
					for (limb = 0; limb < D_801601F0[walker->limbs[0].unk23].unkC; limb = (limb + 1) & 0xFF) {
						if (walker->limbs[limb + 1].unk23 == 0) {
							if (((lerp * 2) == walker->limbs[0].unk1E) && ((limb % 2) == 1)) {
								walker->limbs[limb + 1].unk0 = walker->limbs[limb + 1].unk6;
								walker->limbs[limb + 1].unk4 = walker->limbs[limb + 1].unk8;
							}
							if ((lerp == walker->limbs[0].unk1E) && !(limb & 1)) {
								walker->limbs[limb + 1].unk0 = walker->limbs[limb + 1].unk6;
								walker->limbs[limb + 1].unk4 = walker->limbs[limb + 1].unk8;
							}
						}
					}
				}

				walker->limbs[0].words[4] = func_800F41E0_103190(walker->limbs[0].words[0], walker->limbs[0].words[2], walker->limbs[0].unk1E, (lerp * 2));
				walker->limbs[0].words[5] = func_800F41E0_103190(walker->limbs[0].words[1], walker->limbs[0].words[3], walker->limbs[0].unk1E, (lerp * 2));
				func_800F49A4_103954(walker);

				walker->limbs[0].unk1E = (walker->limbs[0].unk1E + 1) % ((lerp * 2) + 1);
				if (!(walker->limbs[0].unk22 & 0x80)) {
					walker->limbs[0].unk1A = walker->limbs[0].unk18;
				}
			}
		}
	}
}

void func_800F54AC_10445C(Vec3f *arg0, Vec3f *arg1) {
	f32 x = arg0->x;
	f32 lenSq = (arg0->z * arg0->z) + (x * x + arg0->y * arg0->y);

	if (lenSq == 0.0f) {
		arg1->x = x;
		arg1->y = arg0->y;
		arg1->z = arg0->z;
	} else {
		f32 len = sqrtf(lenSq);
		arg1->x = arg0->x / len;
		arg1->y = arg0->y / len;
		arg1->z = arg0->z / len;
	}
}

void func_800F554C_1044FC(s32 *arg0, s32 *arg1, s32 *arg2, u8 arg3)
{
  f32 sinA;
  f32 cosA;
  f32 sinB;
  union
  {
    s32 *end;
  } work;
  f32 rawCosine;
  s32 angleA;
  s16 cosAComp;
  f32 radiusThird;
  s16 sideX;
  s16 sideZ;
  s16 forwardX;
  s16 forwardZ;
  f32 radius;
  s16 sinAOffset;
  s16 pad;
  s16 colorA;
  s16 colorB;
  s16 colorC;
  s16 colorAClamped;
  s16 colorBClamped;
  s16 colorCClamped;
  u16 textureS;
  u16 textureT;
  s16 cR;
  s16 cG;
  u16 savedRed;
  u16 savedGreen;
  s16 colorTopA;
  s16 colorTopB;
  s16 colorTopC;
  s16 cB;
  u16 savedBlue;
  radius = D_801601F0[arg3].unk8;
  if (D_8013FCD0_14EC80 != 0)
  {
    radius *= 2;
  }
  angleA = Atan2s(arg0[2] - arg2[2], arg0[0] - arg2[0]);
  sinA = ((f32) sins(angleA + 0x4000)) / 32768.0;
  cosA = ((f32) coss(angleA + 0x4000)) / 32768.0;
  sinB = ((f32) sins(angleA)) / 32768.0;
  rawCosine = (f32) coss(angleA);
  colorA = D_8013FCD4_14EC84[1][currentLevel - 1][0].r;
  colorB = D_8013FCD4_14EC84[1][currentLevel - 1][0].g;
  colorC = D_8013FCD4_14EC84[1][currentLevel - 1][0].b;
  colorAClamped = ((colorA - 0xB4) < 0) ? (0) : (colorA - 0xB4);
  colorBClamped = ((colorB - 0xB4) < 0) ? (0) : (colorB - 0xB4);
  colorCClamped = ((colorC - 0xB4) < 0) ? (0) : (colorC - 0xB4);
  cR = D_8013FCD4_14EC84[1][currentLevel - 1][1].r;
  cG = D_8013FCD4_14EC84[1][currentLevel - 1][1].g;
  cB = D_8013FCD4_14EC84[1][currentLevel - 1][1].b;
  colorTopA = D_8013FCD4_14EC84[1][currentLevel - 1][2].r;
  colorTopB = D_8013FCD4_14EC84[1][currentLevel - 1][2].g;
  colorTopC = D_8013FCD4_14EC84[1][currentLevel - 1][2].b;
  textureS = 0x400;
  textureT = 0x80;
  radiusThird = radius / 3.0f;
  vertexCursor->v.ob[0] = arg0[0];
  vertexCursor->v.ob[1] = arg0[1];
  vertexCursor->v.ob[2] = arg0[2];
  vertexCursor->v.flag = 0;
  vertexCursor->v.tc[0] = textureS;
  vertexCursor->v.tc[1] = 0;
  vertexCursor->v.cn[0] = 0;
  vertexCursor->v.cn[1] = 0;
  vertexCursor->v.cn[2] = 0;
  savedRed = (u8) cR;
  savedBlue = (u8) cB;
  vertexCursor->v.cn[3] = 0xFF;
  vertexCursor++;
  sideX = radiusThird * sinA;
  forwardX = radiusThird * sinB;
  sideZ = radiusThird * cosA;
  forwardZ = ((f32) radiusThird) * ((f32) (rawCosine / 32768.0));
  vertexCursor->v.ob[0] = (sideX + arg0[0]) - forwardX;
  vertexCursor->v.ob[1] = arg0[1];
  vertexCursor->v.ob[2] = (sideZ + arg0[2]) - forwardZ;
  vertexCursor->v.flag = 0;
  vertexCursor->v.tc[0] = textureS;
  vertexCursor->v.tc[1] = textureT;
  vertexCursor->v.cn[0] = 0;
  vertexCursor->v.cn[1] = 0;
  vertexCursor->v.cn[2] = 0;
  vertexCursor->v.cn[3] = 0xFF;
  vertexCursor++;
  vertexCursor->v.ob[0] = (arg0[0] - sideX) - forwardX;
  vertexCursor->v.ob[1] = arg0[1];
  vertexCursor->v.ob[2] = (arg0[2] - sideZ) - forwardZ;
  savedGreen = (u8) cG;
  vertexCursor->v.flag = 0;
  vertexCursor->v.tc[0] = textureS;
  vertexCursor->v.tc[1] = textureT;
  vertexCursor->v.cn[0] = 0;
  vertexCursor->v.cn[1] = 0;
  vertexCursor->v.cn[2] = 0;
  vertexCursor->v.cn[3] = 0xFF;
  vertexCursor++;
  vertexCursor->v.ob[0] = arg1[0];
  vertexCursor->v.ob[1] = arg1[1];
  vertexCursor->v.ob[2] = arg1[2];
  vertexCursor->v.flag = 0;
  vertexCursor->v.tc[0] = 0;
  vertexCursor->v.tc[1] = 0;
  vertexCursor->v.cn[0] = (s8) cR;
  vertexCursor->v.cn[1] = cG;
  vertexCursor->v.cn[2] = cB;
  vertexCursor->v.cn[3] = 0xFF;
  vertexCursor++;
  cosAComp = (s32) (radius * cosA);
  forwardZ = (2 * radiusThird) * ((f32) (rawCosine / 32768.0));
  forwardX = (2 * radiusThird) * sinB;
  sinAOffset = radius * sinA;
  vertexCursor->v.ob[0] = (arg1[0] + sinAOffset) - forwardX;
  vertexCursor->v.ob[1] = arg1[1] - ((2 * radiusThird) / 2);
  vertexCursor->v.ob[2] = (arg1[2] + cosAComp) - forwardZ;
  vertexCursor->v.flag = 0;
  vertexCursor->v.tc[0] = 0;
  vertexCursor->v.tc[1] = textureT;
  vertexCursor->v.cn[0] = cR;
  vertexCursor->v.cn[1] = 0;
  vertexCursor->v.cn[2] = (s8) cB;
  vertexCursor->v.cn[3] = 0xFF;
  vertexCursor++;
  vertexCursor->v.ob[0] = (arg1[0] - sinAOffset) - forwardX;
  vertexCursor->v.ob[1] = arg1[1] - ((2 * radiusThird) / 2);
  vertexCursor->v.ob[2] = (arg1[2] - cosAComp) - forwardZ;
  vertexCursor->v.flag = 0;
  vertexCursor->v.tc[0] = 0;
  vertexCursor->v.tc[1] = textureT;
  vertexCursor->v.cn[0] = cR;
  vertexCursor->v.cn[1] = 0;
  vertexCursor->v.cn[2] = cB;
  vertexCursor->v.cn[3] = 0xFF;
  vertexCursor++;
  vertexCursor->v.ob[0] = (sinAOffset + arg1[0]) - forwardX;
  vertexCursor->v.ob[1] = arg1[1] - ((2 * radiusThird) / 2);
  vertexCursor->v.ob[2] = (cosAComp + arg1[2]) - forwardZ;
  vertexCursor->v.flag = 0;
  vertexCursor->v.tc[0] = 0;
  vertexCursor->v.tc[1] = textureT;
  vertexCursor->v.cn[0] = colorAClamped;
  vertexCursor->v.cn[1] = colorBClamped;
  vertexCursor->v.cn[2] = colorCClamped;
  vertexCursor->v.cn[3] = 0xFF;
  vertexCursor++;
  vertexCursor->v.ob[0] = (arg1[0] - sinAOffset) - forwardX;
  vertexCursor->v.ob[1] = arg1[1] - ((2 * radiusThird) / 2);
  vertexCursor->v.ob[2] = (arg1[2] - cosAComp) - forwardZ;
  vertexCursor->v.flag = 0;
  vertexCursor->v.tc[0] = 0;
  vertexCursor->v.tc[1] = textureT;
  vertexCursor->v.cn[0] = colorAClamped;
  vertexCursor->v.cn[1] = colorBClamped;
  vertexCursor->v.cn[2] = colorCClamped;
  vertexCursor->v.cn[3] = 0xFF;
  vertexCursor++;
  vertexCursor->v.ob[0] = arg1[0] - (forwardX / 2);
  vertexCursor->v.ob[1] = arg1[1] + (radius * 2);
  vertexCursor->v.ob[2] = arg1[2] - (forwardZ / 2);
  vertexCursor->v.flag = 0;
  vertexCursor->v.tc[0] = textureS;
  vertexCursor->v.tc[1] = 0;
  vertexCursor->v.cn[0] = colorTopA;
  vertexCursor->v.cn[1] = colorTopB;
  vertexCursor->v.cn[2] = colorTopC;
  vertexCursor->v.cn[3] = 0xFF;
  vertexCursor++;
  vertexCursor->v.ob[0] = arg1[0] - forwardX;
  vertexCursor->v.ob[1] = arg1[1] + (radius / 2);
  vertexCursor->v.ob[2] = arg1[2] - forwardZ;
  vertexCursor->v.flag = 0;
  vertexCursor->v.tc[0] = textureS;
  vertexCursor->v.tc[1] = 0;
  vertexCursor->v.cn[0] = savedRed;
  vertexCursor->v.cn[1] = savedGreen;
  vertexCursor->v.cn[2] = savedBlue;
  vertexCursor->v.cn[3] = 0xFF;
  vertexCursor++;

  vertexCursor->v.ob[0] = arg1[0] - forwardX;
  /* Keep IDO's block split before the final Z use. */
  textureS = textureS;
  textureS = textureS;
  textureS = textureS;
  textureS = textureS;
  textureS = textureS;
  textureS = textureS;
  textureS = textureS;
  textureS = textureS;
  textureS = textureS;
  textureS = textureS;
  vertexCursor->v.ob[1] = arg1[1] + (radius / 2);
  vertexCursor->v.ob[2] = arg1[2] - forwardZ;
  vertexCursor->v.flag = 0;
  vertexCursor->v.tc[0] = textureS;
  vertexCursor->v.tc[1] = 0;
  vertexCursor->v.cn[0] = colorAClamped;
  vertexCursor->v.cn[1] = colorBClamped;
  vertexCursor->v.cn[2] = colorCClamped;
  vertexCursor->v.cn[3] = 0xFF;
  vertexCursor++;
  work.end = arg2;
  vertexCursor->v.ob[0] = work.end[0];
  vertexCursor->v.ob[1] = work.end[1];
  vertexCursor->v.ob[2] = work.end[2];
  vertexCursor->v.flag = 0;
  vertexCursor->v.tc[0] = 0x280;
  vertexCursor->v.tc[1] = textureS;
  vertexCursor->v.cn[0] = colorA;
  vertexCursor->v.cn[1] = colorB;
  vertexCursor->v.cn[2] = colorC;
  vertexCursor->v.cn[3] = 0xFF;
  vertexCursor++;
  vertexCursor->v.ob[0] = work.end[0] + (sinAOffset / 2);
  /* Expand this occurrence to preserve IDO's spill allocation order. */
  vertexCursor->v.ob[1] = work.end[1] - (2 * (radius / 3.0f));
  vertexCursor->v.ob[2] = work.end[2] + (cosAComp / 2);
  /* Keep the display-list address at the endpoint block boundary. */
  if (((&pad) != NULL) & ((&displayListCursor) != NULL))
  {
  }
  vertexCursor->v.flag = 0;
  vertexCursor->v.tc[0] = 0;
  vertexCursor->v.tc[1] = textureS;
  vertexCursor->v.cn[0] = colorA;
  vertexCursor->v.cn[1] = colorB;
  vertexCursor->v.cn[2] = colorC;
  vertexCursor->v.cn[3] = 0xFF;
  vertexCursor++;
  vertexCursor->v.ob[0] = work.end[0] - (sinAOffset / 2);
  vertexCursor->v.ob[1] = work.end[1] - (2 * radiusThird);
  vertexCursor->v.ob[2] = work.end[2] - (cosAComp / 2);
  vertexCursor->v.flag = 0;
  vertexCursor->v.tc[0] = 0;
  vertexCursor->v.tc[1] = textureS;
  vertexCursor->v.cn[0] = colorA;
  vertexCursor->v.cn[1] = colorB;
  vertexCursor->v.cn[2] = colorC;
  vertexCursor->v.cn[3] = 0xFF;
  vertexCursor++;

  gDPPipeSync(displayListCursor++);
  gSPSetGeometryMode(displayListCursor++, 0x00010000);
  gSPClearGeometryMode(displayListCursor++, 0x00020000);
  gSPTexture(displayListCursor++, 0x8000, 0x8000, 0, 0, 1);
  gDPSetCombineMode(displayListCursor++, G_CC_MODULATEIA, G_CC_PASS2);
  gDPPipeSync(displayListCursor++);
  gSPVertex(displayListCursor++, ((u32) (&vertexCursor[-14])) & 0x1FFFFFFF, 14, 0);
  gDPLoadTextureBlock(displayListCursor++, D_1014080, 0, G_IM_SIZ_16b, 32, 32, 0, 0 | 0x2, 0 | 0x2, 0, 0, 0, 0);
  gDPPipeSync(displayListCursor++);
  gSP1Triangle(displayListCursor++, 3, 8, 5, 0);
  gSP1Triangle(displayListCursor++, 4, 8, 3, 0);
  gSP1Triangle(displayListCursor++, 8, 9, 5, 0);
  gSP1Triangle(displayListCursor++, 4, 9, 8, 0);
  gSP1Triangle(displayListCursor++, 0, 1, 4, 0);
  gSP1Triangle(displayListCursor++, 0, 4, 3, 0);
  gSP1Triangle(displayListCursor++, 0, 5, 2, 0);
  gSP1Triangle(displayListCursor++, 0, 3, 5, 0);
  gDPLoadTextureBlock(displayListCursor++, D_1013E80, 0, G_IM_SIZ_16b, 16, 16, 0, 0 | 0x2, 0 | 0x2, 0, 0, 0, 0);
  gDPPipeSync(displayListCursor++);
  gSP1Triangle(displayListCursor++, 11, 10, 6, 0);
  gSP1Triangle(displayListCursor++, 11, 6, 12, 0);
  gSP1Triangle(displayListCursor++, 11, 10, 7, 0);
  gSP1Triangle(displayListCursor++, 11, 10, 13, 0);
}

/*
 * IDO uses the redundant color and coordinate reads below to choose register
 * lifetimes while emitting the 19 vertices. In particular, vertices 1 and 2
 * share a register for texture coordinate 0x180, and vertex 3 reloads it.
 */
void func_800F63D0_105380(s32 *start, s32 *joint, s32 *end, u8 effectType) {
	Vec3fComponents direction;
	f32 sinAngle;
	s32 x;
	s32 phase;
	s16 widthX;
	s16 texU;
	f32 projectionScale;
	s32 stepX;
	s16 stepY;
	s16 widthZ;
	f32 wideWidth;
	s16 stepZ;
	f32 width;
	f32 radius;
	f32 rawCosine;
	s32 midpoint[3];
	s32 delta;
	s16 endR;
	s16 endG;
	s16 endB;
	s16 darkColorR;
	s16 darkColorG;
	s16 darkColorB;
	s16 baseR;
	s16 baseG;
	s16 baseB;
	s16 tipR;
	s16 tipG;
	s16 tipB;
	s16 wideZ;
	s16 texV;

	radius = D_801601F0[effectType].unk8;
	width = (radius * 3) / 4;
	if (D_8013FCD0_14EC80 != 0) {
		projectionScale = width * 1.2;
		width *= 2;
		radius *= 2;
	}

	wideWidth = width * 1.2;
	direction.vector.x = joint[0] - start[0];
	direction.vector.y = joint[1] - start[1];
	direction.vector.z = joint[2] - start[2];
	func_800F54AC_10445C(&direction.vector, &direction.vector);
	phase = Atan2s(start[2] - end[2], start[0] - end[0]);
	sinAngle = (f32)sins(phase + 0x4000) / 32768.0;
	rawCosine = coss(phase + 0x4000);
	gDPPipeSync(displayListCursor++);

	projectionScale = radius * 2;
	stepX = (s16)(direction.vector.x * projectionScale);
	stepY = direction.vector.y * projectionScale;
	stepZ = direction.vector.z * projectionScale;

	endR = D_8013FCD4_14EC84[2][currentLevel - 1][0].r;
	endG = D_8013FCD4_14EC84[2][currentLevel - 1][0].g;
	endB = D_8013FCD4_14EC84[2][currentLevel - 1][0].b;
	x = endR - 0x82;
	darkColorR = x < 0 ? x * 0 : x + 0 * (x + x);
	darkColorG = ((endG - 0x82 < 0) + 0 * (radius <= 4.0f)) ? 0 : endG - 0x82;
	darkColorB = (endB - 0x82) < 0 ? 0 : endB - 0x82;
	baseR = D_8013FCD4_14EC84[2][currentLevel - 1][1].r;
	baseG = D_8013FCD4_14EC84[2][currentLevel - 1][1].g;
	baseB = D_8013FCD4_14EC84[2][currentLevel - 1][1].b;
	tipR = D_8013FCD4_14EC84[2][currentLevel - 1][2].r;
	tipG = D_8013FCD4_14EC84[2][currentLevel - 1][2].g;
	tipB = D_8013FCD4_14EC84[2][currentLevel - 1][2].b;

	vertexCursor->v.ob[0] = start[0] - direction.vector.x * 4.0f;
	vertexCursor->v.ob[1] = start[1];
	vertexCursor->v.ob[2] = start[2] - direction.vector.z * 4.0f;
	if (endR + endR + 0 * (stepY & 3)) {
		widthX = (u16)baseR;
		phase = (u8)baseG;
	}

	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = 0;
	vertexCursor->v.tc[1] = 0;
	vertexCursor->v.cn[0] = 0;
	vertexCursor->v.cn[1] = 0;
	vertexCursor->v.cn[2] = 0;
	vertexCursor->v.cn[3] = 0xFF;
	vertexCursor++;

	vertexCursor->v.ob[0] = (x = (s16)(wideWidth * sinAngle)) + start[0] + stepX;
	vertexCursor->v.ob[1] = start[1];
	vertexCursor->v.ob[2] = (wideZ = (f32)(width * 1.2) * (f32)(rawCosine / 32768.0)) + start[2] + stepZ;
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = 0x180;
	vertexCursor->v.tc[1] = 0;
	vertexCursor->v.cn[0] = 0;
	vertexCursor->v.cn[1] = 0;
	vertexCursor->v.cn[2] = 0;
	vertexCursor->v.cn[3] = 0xFF;
	vertexCursor++;

	vertexCursor->v.ob[0] = start[0] - x + stepX;
	vertexCursor->v.ob[1] = start[1];
	vertexCursor->v.ob[2] = start[2] - wideZ + stepZ;
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = 0x180;
	vertexCursor->v.tc[1] = 0;
	vertexCursor->v.cn[0] = 0;
	vertexCursor->v.cn[1] = 0;
	vertexCursor->v.cn[2] = 0;
	vertexCursor->v.cn[3] = 0xFF;
	vertexCursor++;

	vertexCursor->v.ob[0] = joint[0] - stepX / 3;
	vertexCursor->v.ob[1] = joint[1] + stepY / 3;

	if ((x ^ stepX) + (x ^ stepX)) {
		texU = (u32)(s16)(width * sinAngle);
		phase = stepX * 3;
		widthX = stepZ * 3;
	}
	vertexCursor->v.ob[2] = joint[2] - stepZ;
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = 0x180;
	vertexCursor->v.tc[1] = 0x480;
	vertexCursor->v.cn[0] = tipR;
	vertexCursor->v.cn[1] = tipG;
	vertexCursor->v.cn[2] = tipB;
	vertexCursor->v.cn[3] = 0xFF;
	vertexCursor++;

	vertexCursor->v.ob[0] = joint[0] + x + stepX;
	vertexCursor->v.ob[1] = joint[1];
	vertexCursor->v.ob[2] = joint[2] + wideZ + stepZ + 0 * stepY;
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = 0;
	vertexCursor->v.tc[1] = 0x480;
	vertexCursor->v.cn[0] = baseR;
	vertexCursor->v.cn[1] = baseG;
	vertexCursor->v.cn[2] = baseB;
	vertexCursor->v.cn[3] = 0xFF;
	vertexCursor++;

	vertexCursor->v.ob[0] = joint[0] - x + stepX;
	if (stepX != 0) {
		/* Preserve the IDO block boundary before the remaining vertex writes. */
	}
	vertexCursor->v.ob[1] = joint[1];
	vertexCursor->v.ob[2] = joint[2] - (s16)(wideWidth * (f32)(rawCosine / 32768.0)) + stepZ;
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = 0;
	vertexCursor->v.tc[1] = 0x480;
	vertexCursor->v.cn[0] = baseR;
	vertexCursor->v.cn[1] = baseG;
	vertexCursor->v.cn[2] = baseB;
	vertexCursor->v.cn[3] = 0xFF;
	vertexCursor++;

	texU = 0x240;
	texV = 0x258;
	widthX = width * sinAngle;
	stepX = (s16)(direction.components[0] * radius);
	stepY = direction.components[1] * width;
	stepZ = direction.components[2] * radius;
	vertexCursor->v.ob[0] = joint[0] + widthX + stepX * 3;
	vertexCursor->v.ob[1] = joint[1] + stepY;
	vertexCursor->v.ob[2] = (widthZ = (f32)width * (f32)(rawCosine / 32768.0)) + joint[2] + stepZ * 3;
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = texU;
	vertexCursor->v.tc[1] = texV;
	vertexCursor->v.cn[0] = darkColorR;
	vertexCursor->v.cn[1] = darkColorG;
	vertexCursor->v.cn[2] = darkColorB;
	vertexCursor->v.cn[3] = 0xFF;
	vertexCursor++;

	vertexCursor->v.ob[0] = joint[0] - widthX + stepX * 3;
	vertexCursor->v.ob[1] = joint[1] + stepY;
	vertexCursor->v.ob[2] = joint[2] - widthZ + stepZ * 3;
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = 0;
	vertexCursor->v.tc[1] = texV;
	vertexCursor->v.cn[0] = darkColorR;
	vertexCursor->v.cn[1] = darkColorG;
	vertexCursor->v.cn[2] = darkColorB;
	vertexCursor->v.cn[3] = 0xFF;
	vertexCursor++;

	vertexCursor->v.ob[0] = joint[0] + stepX * 4;
	vertexCursor->v.ob[1] = joint[1] + stepY * 4 + 5 + 0 * (u8)baseB;
	vertexCursor->v.ob[2] = joint[2] + (stepZ + 0 * (stepZ + stepZ)) * 4;
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = texU;
	vertexCursor->v.tc[1] = 0;
	vertexCursor->v.cn[0] = endR;
	vertexCursor->v.cn[1] = endG;
	vertexCursor->v.cn[2] = endB;
	vertexCursor->v.cn[3] = 0xFF;
	vertexCursor++;

	delta = joint[0] - end[0];
	x = -delta < delta ? delta : -delta;
	stepX = (s16)(direction.vector.x * (x * 0.5));
	delta = joint[2] - end[2];
	x = -delta < delta ? delta : -delta;
	stepZ = direction.components[2] * (x * 0.5);
	stepY = direction.components[1] * (width * 3.0f);
	midpoint[0] = joint[0] + stepX;
	midpoint[1] = joint[1] - stepY;
	midpoint[2] = joint[2] + stepZ;
	widthX /= 2;
	widthZ /= 2;

	vertexCursor->v.ob[0] = joint[0];
	vertexCursor->v.ob[1] = joint[1];
	vertexCursor->v.ob[2] = joint[2];
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = texU;
	vertexCursor->v.tc[1] = 0;
	vertexCursor->v.cn[0] = darkColorR;
	vertexCursor->v.cn[1] = darkColorG;
	vertexCursor->v.cn[2] = darkColorB;
	vertexCursor->v.cn[3] = 0xFF;
	vertexCursor++;

	vertexCursor->v.ob[0] = joint[0] + widthX;
	vertexCursor->v.ob[1] = joint[1] - projectionScale;
	vertexCursor->v.ob[2] = joint[2] + widthZ;
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = 0;
	vertexCursor->v.tc[1] = 0;
	vertexCursor->v.cn[0] = darkColorR;
	vertexCursor->v.cn[1] = darkColorG;
	vertexCursor->v.cn[2] = darkColorB;
	vertexCursor->v.cn[3] = 0xFF;
	vertexCursor++;

	vertexCursor->v.ob[0] = joint[0] - widthX;
	vertexCursor->v.ob[1] = joint[1] - projectionScale;
	vertexCursor->v.ob[2] = joint[2] - widthZ;
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = 0;
	vertexCursor->v.tc[1] = 0;
	vertexCursor->v.cn[0] = darkColorR;
	vertexCursor->v.cn[1] = darkColorG;
	vertexCursor->v.cn[2] = darkColorB;
	vertexCursor->v.cn[3] = 0xFF;
	vertexCursor++;

	vertexCursor->v.ob[0] = midpoint[0];
	vertexCursor->v.ob[1] = midpoint[1];
	vertexCursor->v.ob[2] = midpoint[2];
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = texU;
	texU = texU;
	texU = texU;
	vertexCursor->v.tc[1] = texV;
	vertexCursor->v.cn[0] = darkColorR;
	vertexCursor->v.cn[1] = darkColorG;
	vertexCursor->v.cn[2] = darkColorB;
	vertexCursor->v.cn[3] = 0xFF;
	vertexCursor++;

	vertexCursor->v.ob[0] = midpoint[0] + widthX;
	vertexCursor->v.ob[1] = midpoint[1] - radius;
	vertexCursor->v.ob[2] = midpoint[2] + widthZ;
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = 0;
	vertexCursor->v.tc[1] = texV;
	vertexCursor->v.cn[0] = darkColorR;
	vertexCursor->v.cn[1] = darkColorG;
	vertexCursor->v.cn[2] = darkColorB;
	vertexCursor->v.cn[3] = 0xFF;
	vertexCursor++;

	vertexCursor->v.ob[0] = midpoint[0] - widthX;
	vertexCursor->v.ob[1] = midpoint[1] - radius;
	vertexCursor->v.ob[2] = midpoint[2] - widthZ;
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = 0;
	vertexCursor->v.tc[1] = texV;
	vertexCursor->v.cn[0] = darkColorR;
	vertexCursor->v.cn[1] = darkColorG;
	vertexCursor->v.cn[2] = darkColorB;
	vertexCursor->v.cn[3] = 0xFF;
	vertexCursor++;

	vertexCursor->v.ob[0] = end[0];
	vertexCursor->v.ob[1] = end[1];
	vertexCursor->v.ob[2] = end[2];
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = texU;
	vertexCursor->v.tc[1] = 0;
	vertexCursor->v.cn[0] = endR,
	vertexCursor->v.cn[1] = endG;
	vertexCursor->v.cn[2] = endB;
	vertexCursor->v.cn[3] = 0xFF;
	vertexCursor++;

	vertexCursor->v.ob[0] = end[0] + widthX;
	vertexCursor->v.ob[1] = end[1] - radius;
	vertexCursor->v.ob[2] = end[2] + widthZ;
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = 0;
	vertexCursor->v.tc[1] = 0;
	vertexCursor->v.cn[0] = endR;
	vertexCursor->v.cn[1] = endG;
	vertexCursor->v.cn[2] = endB;
	vertexCursor->v.cn[3] = 0xFF;
	vertexCursor++;

	vertexCursor->v.ob[0] = end[0] - widthX;
	vertexCursor->v.ob[1] = end[1] - radius;
	vertexCursor->v.ob[2] = end[2] - widthZ;
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = 0;
	vertexCursor->v.tc[1] = 0;
	vertexCursor->v.cn[0] = endR;
	vertexCursor->v.cn[1] = endG;
	vertexCursor->v.cn[2] = endB;
	vertexCursor->v.cn[3] = 0xFF;
	vertexCursor++;

	vertexCursor->v.ob[0] = start[0] + 4.0f * direction.components[0];
	vertexCursor->v.ob[1] = start[1];
	vertexCursor->v.ob[2] = start[2] + 4.0f * direction.components[2];
	vertexCursor->v.flag = 0;
	vertexCursor->v.tc[0] = 0;
	vertexCursor->v.tc[1] = 0;
	vertexCursor->v.cn[0] = 0;
	vertexCursor->v.cn[1] = 0;
	vertexCursor->v.cn[2] = 0;
	vertexCursor->v.cn[3] = 0xFF;
	vertexCursor++;

	gDPPipeSync(displayListCursor++);
	gSPSetGeometryMode(displayListCursor++, G_FOG);
	gSPClearGeometryMode(displayListCursor++, G_LIGHTING);
	gSPTexture(displayListCursor++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
	gDPSetCombineMode(displayListCursor++, G_CC_MODULATEIA, G_CC_PASS2);
	gDPPipeSync(displayListCursor++);
	gSPVertex(displayListCursor++, K0_TO_PHYS(&vertexCursor[-19]), 19, 0);
	gDPPipeSync(displayListCursor++);
	gDPLoadTextureBlock(displayListCursor++, D_1014880, G_IM_FMT_RGBA, G_IM_SIZ_16b, 16, 16, 0, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, 4, 4, G_TX_NOLOD, G_TX_NOLOD);
	gSP1Triangle(displayListCursor++, 0, 1, 4, 0);
	gSP1Triangle(displayListCursor++, 0, 4, 3, 0);
	gSP1Triangle(displayListCursor++, 0, 3, 5, 0);
	gSP1Triangle(displayListCursor++, 0, 5, 2, 0);
	gDPLoadTextureBlock(displayListCursor++, D_1014080, G_IM_FMT_RGBA, G_IM_SIZ_16b, 16, 16,
		0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
	gDPPipeSync(displayListCursor++);
	gSP1Triangle(displayListCursor++, 18, 6, 8, 0);
	gSP1Triangle(displayListCursor++, 18, 8, 7, 0);
	gSP1Triangle(displayListCursor++, 18, 7, 6, 0);
	gSP1Triangle(displayListCursor++, 6, 7, 8, 0);
	gSP1Triangle(displayListCursor++, 11, 14, 12, 0);
	gSP1Triangle(displayListCursor++, 11, 12, 9, 0);
	gSP1Triangle(displayListCursor++, 9, 12, 13, 0);
	gSP1Triangle(displayListCursor++, 9, 13, 10, 0);
	gSP1Triangle(displayListCursor++, 14, 15, 12, 0);
	gSP1Triangle(displayListCursor++, 13, 12, 15, 0);
	gSP1Triangle(displayListCursor++, 14, 17, 15, 0);
	gSP1Triangle(displayListCursor++, 13, 15, 16, 0);
}

void func_800F7790_106740(s32 *arg0, u32 arg1, s32 *arg2, u8 arg3)
{
  Vec3fComponents direction;
  f32 scaledDirection[3];
  f32 sinAngle;
  s32 trigResult;
  s32 phase;
  s32 xTri;
  s32 angle;
  s32 cosTerm;
  s16 integerWidth;
  s16 xStep;
  s16 zStep;
  s16 yStep;
  f32 sinTerm;
  f32 width;
  f32 radius;
  s16 sideX;
  f32 rawCosine;
  s16 endR;
  s16 endG;
  s16 endB;
  s16 darkR;
  s16 darkG;
  s16 darkB;
  s32 zTri;
  s16 sideZ;
  s16 baseR;
  s16 baseG;
  u8 savedG;
  s16 tipR;
  s16 tipG;
  s16 tipB;
  union {
    s32 index;
    Gfx *packet;
  } work;
  s16 baseB;

  radius = D_801601F0[arg3].unk8;
  width = (radius * 3.0f) / 4;
  if (D_8013FCD0_14EC80 != 0)
  {
    width *= 4;
    radius *= 2;
  }
  direction.vector.x = ((s32 *)arg1)[0] - arg0[0];
  direction.vector.y = ((s32 *)arg1)[1] - arg0[1];
  direction.vector.z = ((s32 *)arg1)[2] - arg0[2];
  func_800F54AC_10445C(&direction.vector, &direction.vector);
  trigResult = Atan2s(arg0[2] - arg2[2], arg0[0] - arg2[0]);
  angle = trigResult;
  phase = trigResult + 0x4000;
  sinAngle = (f32) sins(phase) / 32768.0;
  rawCosine = coss(angle + 0x4000);
  gDPPipeSync(displayListCursor++);
  for (work.index = 0; work.index != 3; work.index++)
  {
    scaledDirection[work.index] = direction.components[work.index] * 127.0f;
  }
  cosTerm = (f32) width * (f32) (rawCosine / 32768.0);
  endR = D_8013FCD4_14EC84[0][currentLevel - 1][0].r;
  endG = D_8013FCD4_14EC84[0][currentLevel - 1][0].g;
  endB = D_8013FCD4_14EC84[0][currentLevel - 1][0].b;
  darkR = ((endR - 0xB4) < 0) ? 0 : (endR - 0xB4);
  darkG = ((endG - 0xB4) < 0) ? 0 : (endG - 0xB4);
  darkB = ((endB - 0xB4) < 0) ? 0 : (endB - 0xB4);
  sinTerm = width * sinAngle;
  integerWidth = (s32) sinTerm;
  tipR = D_8013FCD4_14EC84[0][currentLevel - 1][2].r;
  tipG = D_8013FCD4_14EC84[0][currentLevel - 1][2].g;
  tipB = D_8013FCD4_14EC84[0][currentLevel - 1][2].b;
  baseR = D_8013FCD4_14EC84[0][currentLevel - 1][1].r;
  baseG = D_8013FCD4_14EC84[0][currentLevel - 1][1].g;
  baseB = D_8013FCD4_14EC84[0][currentLevel - 1][1].b;

  vertexCursor->v.ob[0] = arg0[0];
  vertexCursor->v.ob[1] = arg0[1];
  vertexCursor->v.ob[2] = arg0[2];
  vertexCursor->v.flag = 0; vertexCursor->v.tc[0] = 0; vertexCursor->v.tc[1] = 0;
  vertexCursor->v.cn[0] = baseR;
  vertexCursor->v.cn[1] = baseG;
  vertexCursor->v.cn[2] = baseB;
  vertexCursor->v.cn[3] = 0xFF;
  vertexCursor++;

  sideX = integerWidth;
  sideZ = cosTerm;
  xStep = (s32) (direction.components[0] * radius);
  yStep = (s32) (direction.vector.y * radius);
  zStep = (s32) (direction.components[2] * radius);

  vertexCursor->v.ob[0] = (((s32 *)arg1)[0] + sideX) + (xStep * 3);
  vertexCursor->v.ob[1] = ((s32 *)arg1)[1] + yStep;
  zTri = zStep * 3;
  vertexCursor->v.ob[2] = (((s32 *)arg1)[2] + sideZ) + zTri;
  vertexCursor->v.flag = 0;
  vertexCursor->v.tc[0] = 0x400;
  vertexCursor->v.tc[1] = 0x200;
  vertexCursor->v.cn[0] = baseR, vertexCursor->v.cn[1] = baseG;
  if (arg2[0]) {}
  vertexCursor->v.cn[2] = baseB;
  vertexCursor->v.cn[3] = 0xFF;
  vertexCursor++;

  vertexCursor->v.ob[0] = (((s32 *)arg1)[0] - sideX) + (xStep * 3);
  vertexCursor->v.ob[1] = ((s32 *)arg1)[1] + yStep;
  vertexCursor->v.ob[2] = (((s32 *)arg1)[2] - sideZ) + zTri;
  vertexCursor->v.flag = 0;
  vertexCursor->v.tc[0] = 0x400;
  vertexCursor->v.tc[1] = 0x200;
  vertexCursor->v.cn[0] = baseR;
  if (arg2[0]) {}
  vertexCursor->v.cn[1] = baseG;
  vertexCursor->v.cn[2] = baseB;
  if (arg2[0]) {}
  vertexCursor->v.cn[3] = 0xFF;
  vertexCursor++;

  vertexCursor->v.ob[0] = ((s32 *)arg1)[0] + (xStep * 4);
  vertexCursor->v.ob[1] = (((s32 *)arg1)[1] + (yStep * 4)) + 5;
  vertexCursor->v.ob[2] = ((s32 *)arg1)[2] + (zStep * 4);
  vertexCursor->v.flag = 0;
  vertexCursor->v.tc[0] = 0x400;
  vertexCursor->v.tc[1] = 0;
  vertexCursor->v.cn[0] = tipR;
  vertexCursor->v.cn[1] = tipG;
  vertexCursor->v.cn[2] = tipB;
  vertexCursor->v.cn[3] = 0xFF;
  vertexCursor++;

  xTri = ((s32 *)arg1)[0];
  phase = xTri - arg2[0];
  trigResult = -phase; if (trigResult < 0 || trigResult > 0) {}
  phase = ((s32 *)arg1)[2] - arg2[2]; if (phase) {}

  sideX /= 2;
  sideZ /= 2;

  vertexCursor->v.ob[0] = xTri;
  vertexCursor->v.ob[1] = ((s32 *)arg1)[1];
  vertexCursor->v.ob[2] = ((s32 *)arg1)[2];
  vertexCursor->v.flag = 0;
  vertexCursor->v.tc[0] = 0x400;
  vertexCursor->v.tc[1] = 0;
  vertexCursor->v.cn[0] = darkR;
  vertexCursor->v.cn[1] = darkG;
  vertexCursor->v.cn[2] = darkB;
  vertexCursor->v.cn[3] = 0xFF;
  vertexCursor++;

  vertexCursor->v.ob[0] = ((s32 *)arg1)[0] + sideX;
  vertexCursor->v.ob[1] = (s32) (((s32 *)arg1)[1] - radius);
  vertexCursor->v.ob[2] = ((s32 *)arg1)[2] + sideZ;
  vertexCursor->v.flag = 0;
  vertexCursor->v.tc[0] = 0x400;
  vertexCursor->v.tc[1] = 0x200;
  vertexCursor->v.cn[0] = darkR;
  vertexCursor->v.cn[1] = darkG;
  vertexCursor->v.cn[2] = darkB;
  vertexCursor->v.cn[3] = 0xFF;
  vertexCursor++;

  vertexCursor->v.ob[0] = ((s32 *)arg1)[0] - sideX;
  vertexCursor->v.ob[1] = (s32) (((s32 *)arg1)[1] - radius);
  vertexCursor->v.ob[2] = ((s32 *)arg1)[2] - sideZ;
  vertexCursor->v.flag = 0;
  vertexCursor->v.tc[0] = 0x400;
  vertexCursor->v.tc[1] = 0x200;
  vertexCursor->v.cn[0] = darkR;
  vertexCursor->v.cn[1] = darkG;
  vertexCursor->v.cn[2] = darkB;
  vertexCursor->v.cn[3] = 0xFF;
  vertexCursor++;

  vertexCursor->v.ob[0] = arg2[0];
  vertexCursor->v.ob[1] = arg2[1];
  vertexCursor->v.ob[2] = arg2[2];
  vertexCursor->v.flag = 0;
  vertexCursor->v.tc[0] = 0;
  vertexCursor->v.tc[1] = 0;
  darkR = endR;
  vertexCursor->v.cn[0] = darkR;
  vertexCursor->v.cn[1] = endG;
  do {
    arg1 = endB;
    vertexCursor->v.cn[2] =
      arg1;
    vertexCursor->v.cn[3] = 0xFF;
    vertexCursor++;

    vertexCursor->v.ob[0] = arg2[0] + sideX;
    vertexCursor->v.ob[1] = arg2[1] - radius;
    vertexCursor->v.ob[2] = arg2[2] + sideZ;
    vertexCursor->v.flag = 0;
    vertexCursor->v.tc[0] = 0;
    vertexCursor->v.tc[1] = 0x200;
    vertexCursor->v.cn[0] = endR;
    vertexCursor->v.cn[1] = endG;
    vertexCursor->v.cn[2] = arg1;
    vertexCursor->v.cn[3] = 0xFF;
    vertexCursor++;

    vertexCursor->v.ob[0] = arg2[0] - sideX;
    vertexCursor->v.ob[1] = arg2[1] - radius;
    vertexCursor->v.ob[2] = arg2[2] - sideZ;
    vertexCursor->v.flag = 0;
    vertexCursor->v.tc[0] = 0;
    vertexCursor->v.tc[1] = 0x200;
    vertexCursor->v.cn[0] = endR;
    vertexCursor->v.cn[1] = endG;
    vertexCursor->v.cn[2] = arg1;
    vertexCursor->v.cn[3] = 0xFF;

  } while (0);
  if (sideX) {}
  vertexCursor++;
  gDPPipeSync(displayListCursor++);
  gSPSetGeometryMode(displayListCursor++, G_FOG);
  gSPClearGeometryMode(displayListCursor++, G_LIGHTING);
  gSPTexture(displayListCursor++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
  gDPSetCombineMode(displayListCursor++, G_CC_MODULATEIA, G_CC_PASS2);
  gDPPipeSync(displayListCursor++);
  gDPLoadTextureBlock(displayListCursor++, D_1014480, G_IM_FMT_RGBA, G_IM_SIZ_16b, 16, 16, 0,
                      G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
  gSPVertex(displayListCursor++, K0_TO_PHYS(&vertexCursor[-10]), 10, 0);
  gSP1Triangle(displayListCursor++, 0, 1, 3, 0);
  gSP1Triangle(displayListCursor++, 0, 3, 2, 0);
  gSP1Triangle(displayListCursor++, 0, 2, 1, 0);
  gSP1Triangle(displayListCursor++, 1, 2, 3, 0);
  if (arg2) {}
  gDPLoadTextureBlock(displayListCursor++, D_1014680, G_IM_FMT_RGBA, G_IM_SIZ_16b, 16, 16, 0,
                      G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
  gDPPipeSync(displayListCursor++);
  gSP1Triangle(displayListCursor++, 6, 9, 7, 0);
  gSP1Triangle(displayListCursor++, 6, 7, 4, 0);
  gSP1Triangle(displayListCursor++, 4, 7, 8, 0);
  work.packet = displayListCursor++; gSP1Triangle(work.packet, 4, 8, 5, 0);
  work.packet = displayListCursor++; gDPPipeSync(work.packet);
  work.packet = displayListCursor++; gSPTexture(work.packet, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_OFF);
  if (arg1) {}
}

// AI - Renders six limbs of D_80158000[arg0] when D_80157FF0[arg0] is -1
void func_800F842C_1073DC(s32 arg0) {
	UnkF9230ShadowWalker *walker;
	s16 spD2;
	s16 spD0;
	s32 spC4[3];
	union {
		s32 coordinates[3];
		Vec3i position;
	} spB8;
	s32 spAC[3];
	s32 heading;
	s32 reach;
	s32 phase;
	f32 trig;
	s32 i;
	UnkF9230ShadowLimb *nextEntry;
	Unk80052B40 sp8C;
	Unk80052B40 sp84;
	s16 sp82;
	s16 sp80;

	if (D_80157FF0[arg0] != -1) {
		return;
	}

	walker = &D_80158000[arg0];
	/* Keep the table address live through the loop cursor spill. */
	sp82 = (s16)((D_801601F0[walker->limbs[0].unk23].unkA / 20) +
				 (reach = (s32)&D_801601F0[walker->limbs[0].unk23]) * 0);

	for (i = 0; i < 6; i++) {
		if (walker->limbs[i + 1].unk23 == 1) {

			gDPPipeSync(displayListCursor++);

			if (i < 3) {
				phase = (s16)(0x4000 - (u32)(D_801601F0[walker->limbs[0].unk23].unkE + D_801601F0[walker->limbs[0].unk23].unk10 * i));
			} else {
				phase = (s16)((D_801601F0[walker->limbs[0].unk23].unkE + (D_801601F0[walker->limbs[0].unk23].unk10 * (i - 3))) - 0x4000);
			}

			sp84.unk0 = walker->limbs[0].unk18 + 0x4000;
			if ((i % 2) == 1) {
				sp84.unk2 = (s16)(walker->unk168 * 0x2BC);
			} else {
				sp84.unk2 = -walker->unk168 * 0x190;
			}
			sp84.unk4 = (s16)(walker->unk168 * 0x12C * (i % 3));

			/* IDO assigns temporary registers before folding the repeated masks. */
			heading = phase & 0xFFFF & 0xFFFF & 0xFFFF & 0xFFFF & 0xFFFF &
					  0xFFFF & 0xFFFF & 0xFFFF & 0xFFFF;
			trig = coss(heading & 0xFFFF);
			reach = (i % 3) * sp82;
			sp8C.unk0 = (s16)(s32)((f64)walker->limbs[0].words[4] - (((f64)trig) / 32768.0) * (f64)(walker->unk168 * (reach + 10)));
			func_8011E6FC_12D6AC(walker->limbs[0].unk12, walker->limbs[0].unk16, &sp80);
			sp8C.unk2 = sp80 + walker->unk16A;
			sp8C.unk4 = (s16)(s32)((f64)walker->limbs[0].words[5] - (((f64)(f32)sins(heading & 0xFFFF)) / 32768.0) * (f64)(walker->unk168 * (reach + 10)));

			if (walker->limbs[0].unk22 == 8) {

				if (sp8C.unk2 > waterLevel - 0x64) {
					sp8C.unk2 = waterLevel - 0x64;
				}
			}

			matrixCursor++;
			func_800039D0_45D0(&sp8C, &sp84, NULL, matrixCursor);
			gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor++), G_MTX_PUSH | G_MTX_MUL | G_MTX_MODELVIEW);

			spAC[0] = (s32) (((f64) D_801601F0[walker->limbs[0].unk23].unk4) * (((f64) ((f32) coss(heading & 0xFFFF))) / 32768.0));
			spAC[2] = (s32) (((f64) D_801601F0[walker->limbs[0].unk23].unk4) * (((f64) ((f32) sins(heading & 0xFFFF))) / 32768.0));
			spAC[1] = D_801601F0[walker->limbs[0].unk23].unkA;
			spB8.coordinates[0] = (s32) (((f64) D_801601F0[walker->limbs[0].unk23].unk6) * (((f64) ((f32) coss(heading & 0xFFFF))) / 32768.0));
			spB8.coordinates[2] = (s32)((f64)D_801601F0[walker->limbs[0].unk23].unk6 * (((f64)(f32)sins(heading & 0xFFFF)) / 32768.0));
			spB8.coordinates[1] = 0;
			func_800F4258_103208(walker, D_801601F0[walker->limbs[0].unk23].unk4, spAC[1], D_801601F0[walker->limbs[0].unk23].unk6, 0, &spD2, &spD0);
			spC4[2] = (s32)((((f64)(f32)sins(heading & 0xFFFF)) / 32768.0) * (f64)spD2);
			spC4[0] = (s32)((((f64)(f32)coss(heading & 0xFFFF)) / 32768.0) * (f64)spD2);
			spC4[1] = spD0;

			switch (D_801601F0[walker->limbs[0].unk23].unk14) {
				case 0:
					func_800F7790_106740(spB8.coordinates, (u32)spC4, spAC, walker->limbs[0].unk23);
					break;
				case 1:
					func_800F554C_1044FC(spB8.coordinates, spC4, spAC, walker->limbs[0].unk23);
					break;
				case 2:
					func_800F63D0_105380(&spB8.position, spC4, spAC, walker->limbs[0].unk23);
					break;
			}

			if (walker->limbs[0].unk22 == 4) {
				nextEntry = &walker->limbs[i + 1];

				if (walker->unk168 == 1) {
					func_800DF038_EDFE8((s16)(spAC[0] + sp8C.unk0), (s16)(spAC[1] + sp8C.unk2), (s16)(spAC[2] + sp8C.unk4), 0x46, 0, 0);
				}

				CreateSmokePuffEffect((s16)(spAC[0] + sp8C.unk0), (s16)(spAC[1] + sp8C.unk2), (s16)(spAC[2] + sp8C.unk4), nextEntry->unk22, 0);
				func_8011E6FC_12D6AC(sp8C.unk0, sp8C.unk4, &sp80);
				if (sp80 >= sp8C.unk2) {
					nextEntry->unk23 = 2;
					func_800DF038_EDFE8(sp8C.unk0, sp80, sp8C.unk4, 0x46, 0, 0);
				}
			}

			gSPPopMatrix(displayListCursor++, G_MTX_MODELVIEW);
		}
	}
}

void func_800F8B24_107AD4(s32 arg0) {
	Unk80052B40 sp140;
	Unk80052B40 sp138;
	UnkF9230ShadowWalker *walker;
	union { s32 coord; Gfx *gfx; } work;
	s32 x0, y0, z0, z1, x2, y2, z2;
	u8 count;
	u8 renderType;
	s16 y1;
	int i;
	union {
		s32 coordinates[3];
		Vec3i position;
	} sp100;
	s32 spF4[3];
	s32 spE8[3];
	Mtx spA8;

	if (D_80157FF0[arg0] != -1) {
		return;
	}

	{
		UnkF9230ShadowWalker *cullWalker = &D_80158000[arg0];

		i = cullWalker->alienIdx;
		if (func_800B93AC_C835C(cullWalker->limbs[0].unk12, cullWalker->limbs[0].unk16,
			(u16)D_801601F0[cullWalker->limbs[0].unk23].unk6, (s16)D_80052B2C->unk0,
			(s32)D_80052B2C->unk8, 0x4000 - cameraViewYaw) == 0 && cullWalker->limbs[0].unk22 != 8) {
			return;
		}
		walker = (UnkF9230ShadowWalker *)(u32)cullWalker;
	}

	if (D_801601F0[walker->limbs[0].unk23].unk14 != 0) {
		work.gfx = displayListCursor++;
		work.gfx->words.w1 = 0;
		work.gfx->words.w0 = _SHIFTL(G_RDPPIPESYNC, 24, 8);
		guLookAtReflect(&spA8, &walker->lookAt, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 50.0f, 0.0f, 1.0f, 0.0f);
		gSPLookAt(displayListCursor++, &walker->lookAt);
		gDPPipeSync(displayListCursor++);
	}

	gSPLightColor(displayListCursor++, LIGHT_1, 0xFFFFFFFF);
	gSPLightColor(displayListCursor++, LIGHT_2, 0x808080FF);

	if (((walker->limbs[0].unk22 == 2) || (walker->limbs[0].unk22 == 4) || (walker->limbs[0].unk22 == 8)) ? 1 : 0) {
		func_800F842C_1073DC(arg0);
	}

	if (walker->limbs[0].unk22 == 0x10) {
		AlienInstance *alien;

		alien = &alienInstances[i];
		sp140.unk0 = alien->positionX;
		sp140.unk2 = D_8014DD50[alien->rootJointIndex].unk2 + alien->positionY;
		sp140.unk4 = alien->positionZ;
		func_800039D0_45D0(&sp140, NULL, NULL, matrixCursor);
		gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor), G_MTX_PUSH | G_MTX_MUL | G_MTX_MODELVIEW);
		matrixCursor++;

		sp138.unk0 = -walker->limbs[0].unk18;
		sp138.unk2 = -(u16)D_8014DD50[alien->rootJointIndex].unkA;
		sp138.unk4 = 0;
		func_800039D0_45D0(NULL, &sp138, NULL, matrixCursor);
		gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor), G_MTX_NOPUSH | G_MTX_MUL | G_MTX_MODELVIEW);
		matrixCursor++;

		sp140.unk2 = walker->unk16A;
		for (i = 0; i < 3; i++) {
			sp140.components[i] = -sp140.components[i];
		}
		func_800039D0_45D0(&sp140, NULL, NULL, matrixCursor);
		gSPMatrix(displayListCursor++, K0_TO_PHYS(matrixCursor), G_MTX_NOPUSH | G_MTX_MUL | G_MTX_MODELVIEW);
		matrixCursor++;

	}

	count = D_801601F0[walker->limbs[0].unk23].unkC;
	i = 0;
	if (count > 0) {
		UnkF9230ShadowLimb *cursor = &walker->limbs[0];
		do {
			UnkF9230ShadowLimb *entry;

			entry = &cursor[1];
			if (cursor[1].unk23 == 0) {

				x0 = entry->unkA;
				y0 = entry->unk2;
				z0 = entry->unkC;
				work.coord = entry->unk1E;
				if (walker->limbs[0].unk22 == 0x10) {
					y1 = walker->unk16A;
				} else {
					y1 = entry->unk16;
				}

				z1 = entry->unk20;
				x2 = entry->unkE;
				y2 = entry->unk10;
				z2 = entry->unk12;
				sp100.coordinates[0] = x0;
				sp100.coordinates[1] = y0;
				sp100.coordinates[2] = z0;
				spF4[0] = work.coord;
				spF4[1] = y1;
				spF4[2] = z1;
				spE8[0] = x2;
				spE8[1] = y2;
				spE8[2] = z2;

				if (walker->limbs[0].unk22 == 4) {
					spE8[0] += func_800038E0_44E0() % 16 - 8;
					spE8[2] += func_800038E0_44E0() % 16 - 8;
				}

				renderType = walker->limbs[0].unk23;
				switch (D_801601F0[renderType].unk14) {
				case 0:
					func_800F7790_106740(sp100.coordinates, (u32)spE8, spF4, renderType);
					break;
				case 1:
					func_800F554C_1044FC(sp100.coordinates, spE8, spF4, renderType);
					break;
				case 2:
					func_800F63D0_105380(&sp100.position, spE8, spF4, renderType);
					break;
				}
			}
			i++;
			cursor++;
		} while (i != count);
	}

	if (walker->limbs[0].unk22 & 0x10) {
		work.gfx = displayListCursor++;
		work.gfx->words.w1 = G_MTX_MODELVIEW;
		work.gfx->words.w0 = _SHIFTL(G_POPMTX, 24, 8);
	}
}

void func_800F9118_1080C8(s32 arg0) {
	union { Unk801601F0 *descriptor; s32 index; } setup;
	s16 oldX;
	s16 rearY;
	UnkF9230ShadowWalker *walker;
	s32 centerX;
	s16 oldZ;
	s16 centerY;
	s16 cosOffset;
	s16 rearX;
	s32 sinOffset;
	s32 minusX;
	s16 heading;
	u8 count;
	union { s32 value; Gfx *gfx; } terrain;
	s16 radius;
	s16 centerZ;
	s16 groundY;
	s16 rearZ;

	if (D_80157FF0[arg0] == -1) {
		walker = &D_80158000[arg0];
		if ((func_8011E6FC_12D6AC(walker->limbs[0].unk12, walker->limbs[0].unk16, &groundY) == -1) &&
			(walker->limbs[0].unk22 != 0x10)) {
			setup.descriptor = &D_801601F0[walker->limbs[0].unk23];
			count = setup.descriptor->unkC;
			radius = setup.descriptor->unk8;
			if (D_8013FCD0_14EC80 != 0) {
				radius *= 2;
			}
			if (func_800B93AC_C835C(walker->limbs[0].unk12, walker->limbs[0].unk16,
					(u16)D_801601F0[walker->limbs[0].unk23].unk6, (s16)D_80052B2C->unk0,
					(s32)D_80052B2C->unk8, 0x4000 - cameraViewYaw) != 0) {
				if (func_800E95BC_F856C(walker->limbs[0].words[4],
						GetTerrainHeightFixed(walker->limbs[0].unk12, walker->limbs[0].unk16) >> 8,
						walker->limbs[0].words[5]) == 0) {
					
					for (setup.index = 0; setup.index < count; setup.index++) {
							UnkF9230ShadowLimb *limb = &walker->limbs[setup.index + 1];

							if (limb->unk23 == 0) {
								terrain.value = count / 2;
								if (walker->limbs[0].unk22 & 0x80) {
									heading = walker->limbs[0].unk1A;
								} else {
									heading = walker->limbs[0].unk18;
								}
								if (setup.index >= terrain.value) {
									heading += 0x8000;
								}
								terrain.value = heading & 0xFFFF;
								cosOffset = (s16)(s32)((((f64)(f32)coss(terrain.value)) / 32768.0) * (f64)radius);
								sinOffset = (s16)(s32)((((f64)(f32)sins(terrain.value)) / 32768.0) * (f64)radius);
								oldX = limb->unkA;
								oldZ = limb->unkC;
								centerX = GetTerrainHeightFixed(oldX, oldZ) >> 8;
								terrain.value = 3;
								

								vertexCursor->v.ob[0] = oldX + (cosOffset / terrain.value);
								vertexCursor->v.ob[1] = centerX;
								vertexCursor->v.ob[2] = oldZ + (sinOffset / terrain.value);
								vertexCursor->v.flag = 0;
								vertexCursor->v.tc[0] = 0x100;
								vertexCursor->v.tc[1] = 0;
								vertexCursor->v.cn[0] = 0;
								vertexCursor->v.cn[1] = 0;
								vertexCursor->v.cn[2] = 0;
								vertexCursor->v.cn[3] = 0;
								vertexCursor++;

								vertexCursor->v.ob[0] = oldX - (cosOffset / terrain.value);
								vertexCursor->v.ob[1] = centerX;
								vertexCursor->v.ob[2] = oldZ - (sinOffset / terrain.value);
								vertexCursor->v.flag = 0;
								vertexCursor->v.tc[0] = 0x200;
								vertexCursor->v.tc[1] = 0;
								vertexCursor->v.cn[0] = 0;
								vertexCursor->v.cn[1] = 0;
								vertexCursor->v.cn[2] = 0;
								vertexCursor->v.cn[3] = 0;
								vertexCursor++;

								centerX = limb->unk1E;
								centerZ = limb->unk20;
								func_8011E6FC_12D6AC(centerX, centerZ, &centerY);
								vertexCursor->v.ob[0] = centerX;
								vertexCursor->v.ob[1] = centerY;
								vertexCursor->v.ob[2] = centerZ;
								vertexCursor->v.flag = 0;
								vertexCursor->v.tc[0] = 0x80;
								vertexCursor->v.tc[1] = 0;
								vertexCursor->v.cn[0] = 0;
								vertexCursor->v.cn[1] = 0;
								vertexCursor->v.cn[2] = 0;
								vertexCursor->v.cn[3] = 0x80;
								vertexCursor++;

								rearX = limb->unkE;
								rearZ = limb->unk12;
								centerX = rearX + cosOffset;
								terrain.value = rearZ + sinOffset;
								func_8011E6FC_12D6AC(centerX, terrain.value, &rearY);
								vertexCursor->v.ob[0] = centerX;
								minusX = rearX - cosOffset;
								centerX = rearZ - sinOffset;
								vertexCursor->v.ob[1] = rearY;
								vertexCursor->v.ob[2] = terrain.value;
								vertexCursor->v.flag = 0;
								vertexCursor->v.tc[0] = 0;
								vertexCursor->v.tc[1] = 0x180;
								vertexCursor->v.cn[0] = 0;
								vertexCursor->v.cn[1] = 0;
								vertexCursor->v.cn[2] = 0;
								vertexCursor->v.cn[3] = 0x80;
								vertexCursor++;

								func_8011E6FC_12D6AC(minusX, centerX, &rearY);
								vertexCursor->v.ob[0] = minusX;
								vertexCursor->v.ob[1] = rearY;
								vertexCursor->v.ob[2] = centerX;
								vertexCursor->v.flag = 0;
								vertexCursor->v.tc[0] = 0x100;
								vertexCursor->v.tc[1] = 0x180;
								vertexCursor->v.cn[0] = 0;
								vertexCursor->v.cn[1] = 0;
								vertexCursor->v.cn[2] = 0;
								terrain.value = heading - 0x4000;
								vertexCursor->v.cn[3] = 0x80;
								vertexCursor++;
								terrain.value = (u16)terrain.value;
								if (setup.index >= ((s32)D_801601F0[walker->limbs[0].unk23].unkC / 2)) {
									terrain.value = heading + 0x4000; if (terrain.value) {}
									terrain.value &= 0xFFFF;
									coss(terrain.value & 0xFFFF);
									sins(terrain.value & 0xFFFF);
								} else {
									coss(terrain.value);
									sins(terrain.value);
								}

								terrain.value = 8; if (terrain.value == count) {}
								if (terrain.value != count) {
									gSPVertex(displayListCursor++, K0_TO_PHYS(&vertexCursor[-5]), 5, 0);
									terrain.gfx = displayListCursor++; terrain.gfx->words.w0 = _SHIFTL(G_TRI1, 24, 8); terrain.gfx->words.w1 = __gsSP1Triangle_w1f(0, 1, 3, 0);
									gSP1Triangle(displayListCursor++, 1, 4, 3, 0);
									gSP1Triangle(displayListCursor++, 2, 3, 4, 0);
								}
							}
						}
				}
			}
		}
	}
}

// US func_800F97FC_1087AC
void DrawLegsShadows(void) {
	s32 i;

	gDPPipeSync(displayListCursor++);
	gDPSetCombineMode(displayListCursor++, G_CC_PRIMITIVE, G_CC_PASS2);
	gSPTexture(displayListCursor++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_OFF);

	for (i = 0; i < 8; i++) {
		func_800F9118_1080C8(i);
	}

	gDPPipeSync(displayListCursor++);
}

// US func_800F98C0_108870
void DrawLegs(void) {
	s32 i;
	u32 textureAddr;

	gDPPipeSync(displayListCursor++);
	gSPClearGeometryMode(displayListCursor++, G_ZBUFFER | G_TEXTURE_ENABLE | G_SHADE | G_CULL_BOTH | G_SHADING_SMOOTH | 0x0000CDF8);
	gDPSetTexturePersp(displayListCursor++, G_TP_PERSP);
	gDPPipeSync(displayListCursor++);
	gDPSetCycleType(displayListCursor++, G_CYC_2CYCLE);
	gSPClearGeometryMode(displayListCursor++, G_CULL_BOTH);
	gSPSetGeometryMode(displayListCursor++, G_ZBUFFER | G_SHADE | G_FOG | G_LIGHTING | G_SHADING_SMOOTH);
	gDPSetRenderMode(displayListCursor++, G_RM_FOG_SHADE_A, G_RM_AA_ZB_OPA_SURF2);
	gDPSetColorDither(displayListCursor++, G_CD_BAYER);
	gDPSetTexturePersp(displayListCursor++, G_TP_PERSP);
	gDPSetTextureLOD(displayListCursor++, G_TL_TILE);
	gDPSetTextureFilter(displayListCursor++, G_TF_BILERP);
	gDPSetCombineLERP(displayListCursor++, TEXEL0, 0, SHADE, 0, 0, TEXEL0, SHADE, TEXEL0, 0, 0, 0, COMBINED, 0, 0, 0, COMBINED);
	gDPSetTileSize(displayListCursor++, G_TX_RENDERTILE, 0, 0, 0x7C0, 0x7C0);
	gSPTexture(displayListCursor++, 0x07C0, 0, 0, G_TX_RENDERTILE, G_ON);
	textureAddr = K0_TO_PHYS(D_5047470);
	gDPLoadTextureBlock(displayListCursor++, textureAddr, G_IM_FMT_RGBA, G_IM_SIZ_16b, 32, 1, 0, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, 5, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
	gDPPipeSync(displayListCursor++);
	gDPTileSync(displayListCursor++);

	i = 0;
	do {
		func_800F8B24_107AD4(i);
		i++;
	} while (i != 8);

	gDPPipeSync(displayListCursor++);
	gSPClearGeometryMode(displayListCursor++, G_TEXTURE_GEN);
	gSPSetGeometryMode(displayListCursor++, G_CULL_BACK | G_LIGHTING);
	gDPSetCycleType(displayListCursor++, G_CYC_2CYCLE);
}

const ShadowGeometryConstant D_801449E0_153990 = {0.99};
const f32 D_801449E8_153998[1] = {0.99};

const ShadowGeometryConstant D_801449F0_1539A0 = {180};

const ShadowGeometryConstant D_801449F8_1539A8 = {180};
