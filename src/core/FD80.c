#include <ultra64.h>
#include "common.h"
#include "core/linker_symbols.h"
#include "core/rsp_data.h"
#include "overlay_gameplay/outside/linker_symbols.h"
#include "core/AD60.h"
#include "overlay_gameplay/entry.h"
#include "core/FD80.h"
#include "core/53F0.h"
#include "core/53D0.h"
#include "core/12C80.h"
#include "core/1050.h"
#include "core/loader.h"

u64 D_8005BB50;
u64 D_8005BF58;
u64 D_8005C760;
u64 D_8005CF68;
u64 D_80064F70;
u64 D_80065F78;
u64 D_80066780;
u64 D_80068328;

s16 D_80031B50_32750 = 0;
s32 __osSiAccessQueueEnabled = 0;
#if defined(VERSION_US)
u8 D_80031B58_32758 = 0;
#elif defined(VERSION_EU)
u8 D_80031B58_32758 = 1;
#else
#error "Unknown version: compile with -DVERSION_US or -DVERSION_EU"
#endif

Vp D_80031B60_32760[] = {
	{ {{640, 480, 511, 0}, {640, 480, 511, 0}} },
	{ {{640, 480, 511, 0}, {640, 480, 511, 0}} },
};
s32 D_80031B80_32780 = 0;
s32 D_80031B84_32784 = 0;

void sourceTaggedPrintF(char *arg0, char *arg1, s32 arg2) {
}

// US func_8000EF10_FB10 (src: GUESS, medium)
// EU func_8000EF40_FB40
void BootGame(s32 arg0) {
	D_80068078 = 0;
	bzero(&D_8003FB20, 0x803FFFFF - (s32)(&D_8003FB20));
	osInitialize();
	D_80067388.next = NULL;
	D_80067388.queue = NULL;
	osCreateThread(&D_80067388, 1, func_8000EFB8_FBB8, NULL, &D_8005C760, 0xA);
	osStartThread(&D_80067388);
}

void func_8000EF98_FB98(void) {
	osViModeTable[16].fldRegs[0].vStart = 0x330251;
	osViModeTable[16].fldRegs[0].yScale = 0x36D;
}

void func_8000EFB8_FBB8(void *arg0) {
	s16 *ptr;

	for (ptr = D_80267080;;) {
		ptr += 4;
		ptr[-3] = 0;
		ptr[-2] = 0;
		ptr[-1] = 0;
		ptr[-4] = 0;
		if (ptr == (s16 *)&D_802B2080) {
			break;
		}
	}
	osCreateViManager(OS_PRIORITY_VIMGR);
	if (osTvType == 0) {
		func_8000EF98_FB98();
		osViSetMode(&osViModeTable[16]);
	} else if (osTvType == 2) {
		osViSetMode(&osViModeTable[30]);
	} else {
		osViSetMode(&osViModeTable[2]);
	}
	osViSwapBuffer(D_80267080);
	D_80067538.next = NULL;
	D_80067538.queue = NULL;
	osCreateThread(&D_80067538, 6, func_8000F6B0_102B0, arg0, &D_8005CF68, 8);
	D_800676E8.next = NULL;
	D_800676E8.queue = NULL;
	osCreateThread(&D_800676E8, 3, func_8000FE50_10A50, arg0, &gameplayStackTop, 4);
	D_80067898.next = NULL;
	D_80067898.queue = NULL;
	osCreateThread(&D_80067898, 7, func_80002EF8_3AF8, arg0, &D_80066780, 5);
	func_8000F218_FE18();
	osCreatePiManager(0x96, &D_80068060, D_80068040, 8);
	func_800047D0_53D0(9, 5);
	osStartThread(&D_80067538);
	osStartThread(&D_80067898);
	osStartThread(&D_800676E8);
	osSetThreadPri(0, 0);
	for (;;);
}

// US func_8000F190_FD90 (src: GUESS, medium)
// EU func_8000F1C0_FDC0
void StartLoadingThread(void (*arg0)(void *)) {
	D_80067A48.next = NULL;
	D_80067A48.queue = NULL;
	osCreateThread(&D_80067A48, 8, arg0, NULL, &D_80067388, 3);
	osStartThread(&D_80067A48);
}

// US func_8000F1E8_FDE8 (src: GUESS, medium)
// EU func_8000F218_FE18
void StopLoadingThread(void) {
	osStopThread(&D_80067A48);
	osDestroyThread(&D_80067A48);
}

void func_8000F218_FE18(void) {
	osCreateMesgQueue(&D_80067F58, D_8006A7E0, 0x32);
	osCreateMesgQueue(&D_80067F70, D_80067FF0, 0x10);
	osCreateMesgQueue(&D_80067F88, &D_80068030, 1);
	osCreateMesgQueue(&D_80067FA0, &D_80067FE8, 1);
	osSetEventMesg(4, &D_80067FA0, D_80068038);
	osCreateMesgQueue(&D_80067FB8, &D_80067FEC, 1);
	osViSetEvent(&D_80067FB8, D_80068038, 1);
	osCreateMesgQueue(&D_8006A8D0, &D_8006A8C8, 1);
	osCreateMesgQueue(&D_8006A8B0, &D_8006A8A8, 1);
	osCreateMesgQueue(&D_8006A8F0, &D_8006A8E8, 1);
	osCreateMesgQueue(&D_8006A908, D_8006A920, 8);
	osCreateMesgQueue(&D_80067FD0, &D_80068034, 1);
	osCreateMesgQueue(&D_80068060, D_80068040, 8);
}

void func_8000F368_FF68(void) {
	D_8005BB20 = (u8 *)&D_801CE710 - D_80031B84_32784 * 0x22B00;
	D_8005BB28 = (s32)D_8005BB20;
	D_8005BB3C = (s32)(D_8005BB20 + 0x180);
	D_8005BB40 = (s32)(D_8005BB20 + 0x200);
	D_8005BB2C = (Gfx *)(D_8005BB20 + 0x280);
	D_8005BB30 = (Gfx *)(D_8005BB20 + 0xE380);
	D_8005BB34 = (Vtx *)(D_8005BB20 + 0xF500);
	D_8005BB38 = (s32)(D_8005BB20 + 0x1E280);

	D_8005BB24 = (s32)&D_80031B60_32760[D_80031B84_32784];
	((Vp *)D_8005BB24)->vp.vscale[0] = D_80068084 * 2;
	((Vp *)D_8005BB24)->vp.vscale[1] = (s16)(D_80068088 * 2);
	((Vp *)D_8005BB24)->vp.vtrans[0] = (s16)(D_80068084 * 2);
	((Vp *)D_8005BB24)->vp.vtrans[1] = (s16)(D_80068088 * 2);
}

void func_8000F478_10078(BhGfxTask *arg0, s32 dispatchNow) {
	BhGfxTask *task;

	osWritebackDCacheAll();
	arg0->list.t.data_ptr = (u64 *)&D_8005BB20[0x280];
	task = arg0;
	task->list.t.data_size = (u32)(((s32)D_8005BB2C - (s32)D_8005BB20 - 0x280) >> 3) * 8;
	task->list.t.type = 1;
	task->list.t.flags = 6;
	task->list.t.ucode_boot_size = (u32)((u8 *)rspbootTextEnd - (u8 *)rspbootTextStart);
	task->list.t.ucode = D_8002DEE0_2EAE0;
	task->list.t.ucode_data = (u64 *)D_8003E860_3F460;
	task->list.t.ucode_size = 0x1000;
	task->list.t.ucode_data_size = 0x800;
	task->list.t.ucode_boot = (u64 *)rspbootTextStart;
	task->list.t.dram_stack = (u64 *)D_80160300;
	task->list.t.dram_stack_size = 0x400;
	task->list.t.output_buff = (u64 *)D_80161700;
	task->list.t.output_buff_size = (u64 *)D_80165700;
	task->list.t.yield_data_ptr = (u64 *)D_80160B00;
	task->list.t.yield_data_size = 0xC00;
	task->next = NULL;
	task->flags = 0x63;
	task->msgQ = &D_8006A908;
	task->msg = &task->unk68;
	task->framebuffer = task->unk88;
	if (dispatchNow) {
		/* The scheduler can start this graphics task before the next VI. */
		osSendMesg(&D_800680A0.interruptQ, (OSMesg)task, OS_MESG_BLOCK);
	} else {
		osSendMesg(osScGetCmdQ(&D_800680A0), (OSMesg)task, OS_MESG_BLOCK);
	}
}

// US func_8000F5A8_101A8 (src: GUESS, medium)
// EU func_8000F5D8_101D8
void ReadAudioRomData(s32 arg0, void *arg1, s32 arg2) {
	OSIoMesg sp28;

	osWritebackDCacheAll();
	osPiStartDma(&sp28, 0, 0, arg0, arg1, arg2, &D_80067FD0);
	osRecvMesg(&D_80067FD0, &D_80068038, OS_MESG_BLOCK);
}

void func_8000F618_10218()
{
	func_8000A160_AD60();
	osViSetSpecialFeatures(OS_VI_GAMMA_OFF);
	osViSetSpecialFeatures(OS_VI_DITHER_FILTER_ON);
}

void setVideoInterfaceXSize(s32 arg0) {
	D_80068084 = arg0;
	videoInterfaceXScale = (f32) arg0 / 320.0f;
	D_8006809C = 2;
}

void setVideoInterfaceYSize(s32 arg0) {
	D_80068088 = arg0;
	videoInterfaceYScale = (f32) arg0 / 240.0f;
	D_8006809C = 2;
}

void func_8000F6B0_102B0(void *arg0) {
	s32 unused9C[4];
	s32 taskIndex;
	s32 pendingTasks;
	s32 previousDispatched;
	OSScClient client;
	s32 completedTaskIndex;
	s32 unused78;
	s32 unused74;
	OSScMsg *message;
	s32 unused6C;
	s32 hangCount;
	s32 unused64;
	s32 taskStartCounts[2];
	s32 frameStartCount;
	s16 retraceCount;
	s16 retraceInterval;

	completedTaskIndex = 0;
	taskIndex = 0;
	pendingTasks = 0;
	previousDispatched = 0;
	retraceCount = 0;

	if (osTvType == 0) {
		osCreateScheduler(&D_800680A0, &D_8006A330, 0xC, 0x10, 1);
	} else if (osTvType == 2) {
		osCreateScheduler(&D_800680A0, &D_8006A330, 0xC, 0x1E, 1);
	} else {
		osCreateScheduler(&D_800680A0, &D_8006A330, 0xC, 2, 1);
	}

	D_8006A940[0].unk68 = 2;
	D_8006A940[1].unk68 = 2;
	D_8006A940[0].unk88 = D_80267080;
	D_8006A940[1].unk88 = FrameBufferB;
	D_8005BB48[0] = (s32)D_80267080;
	D_8005BB48[1] = (s32)FrameBufferB;
	D_80031B84_32784 = 0;
	osScAddClient(&D_800680A0, &client, &D_8006A908);

	func_80012A74_13674();

	osSendMesg(&D_8006A8D0, D_80068038, 1);

	D_80068328 = 0xCEC;
	D_8005BB50 = 0xCEC;
	D_8005BF58 = 0xCEC;
	D_8005C760 = 0xCEC;
	D_8005CF68 = 0xCEC;
	/* The unused monitor reserve starts at the gameplay stack top. Keep
	 * its boundary marker at the same address passed to osCreateThread. */
	gameplayStackTop = 0xCEC;
	D_80065F78 = 0xCEC;
	D_80066780 = 0xCEC;
	D_80068080 = 0;
	D_8006807C = 0;
	D_8006809C = 0;
	D_80068094 = 1.0f;
	D_80068098 = 1.0f;
	setVideoInterfaceXSize(0x140);
	setVideoInterfaceYSize(0xF0);
	osViModeTable[16].fldRegs[0].yScale = 0x400;
	osViBlack(1);
	D_80068080 = 4;

	for (;;) {
		if (D_80068328 != 0xCEC) {
			osSyncPrintf("Schedule Stack Overflow\n");
		}
		if (D_8005BB50 != 0xCEC) {
			osSyncPrintf("Boot Stack Overflow\n");
		}
		if (D_8005BF58 != 0xCEC) {
			osSyncPrintf("Idle Stack Overflow\n");
		}
		if (D_8005C760 != 0xCEC) {
			osSyncPrintf("IO Stack Overflow\n");
		}
		if (D_8005CF68 != 0xCEC) {
			osSyncPrintf("Main Stack Overflow\n");
		}
		if (gameplayStackTop != 0xCEC) {
			osSyncPrintf("Rmon Stack Overflow\n");
		}
		if (D_80065F78 != 0xCEC) {
			osSyncPrintf("Controller Stack Overflow\n");
		}
		if (D_80066780 != 0xCEC) {
			osSyncPrintf("Load Level Stack Overflow\n");
		}

		osRecvMesg(&D_8006A908, (OSMesg *)&message, OS_MESG_BLOCK);

		switch (message->type) {
		case OS_SC_RETRACE_MSG:
			// Vertical retrace occurred
			// Try process a new frame if there are less than 2 pending graphics tasks, otherwise count a hang.
			D_800313D4_31FD4++;
			retraceCount++;
			if (pendingTasks >= 2) {
				hangCount++;
			}
			if (hangCount >= 0xB) {
				osSyncPrintf("RCP hang detected\n");
				hangCount = 0;
			}
			func_80013818_14418();
			func_80004C34_5834();
			if (D_80052ACA == NORMAL_GAMEPLAY || D_80052ACA == GAME_PHASE_BOSS || D_80052ACA == GAME_PHASE_LEVEL_LOADING || D_80052ACA == GAME_PHASE_BETWEEN_LEVELS) {
				if (gameplayMode == GAMEPLAY_MODE_INSIDE) {
					retraceInterval = 2;
				} else {
					retraceInterval = 3;
				}
			} else {
				retraceInterval = 1;
			}
			if (gameplayMode == GAMEPLAY_MODE_LEVEL_MAP || gameplayMode == GAMEPLAY_MODE_UNKE || gameplayMode == GAMEPLAY_MODE_LOADING_LEVEL || gameplayMode == GAMEPLAY_MODE_UNK4 || gameplayMode == GAMEPLAY_MODE_INVENTORY) {
				retraceInterval = 1;
			}
			if (D_80052ACC != 0) {
				retraceInterval = 2;
			}
			if (pendingTasks < 2 && retraceCount >= retraceInterval) {
				retraceCount = 0;
				func_8000F368_FF68();
				func_80003064_3C64();
				frameStartCount = osGetCount();
				if (D_80068080 != 0) {
					D_8006807C = 1;
					D_80068080--;
				}
				if (D_8006807C != 0) {
					if (D_80068080 == 0) {
						osSyncPrintf("black screen off\n");
						osViBlack(0);
						osViModeTable[16].fldRegs[0].yScale = 0x36D;
						osViSetYScale(videoInterfaceYScale);
						D_8006807C = 0;
					} else {
						osSyncPrintf("black screen on\n");
						osViModeTable[16].fldRegs[0].yScale = 0x400;
						osViSetYScale(1.0f);
						osViBlack(1);
					}
				}
				osSendMesg(&D_8006A8D0, D_80068038, 1);
				if (D_8006809C == 2) {
					D_8006809C--;
				}
				osRecvMesg(&D_8006A8B0, &D_80068038, OS_MESG_BLOCK);
				D_80052B38 = osGetCount() - frameStartCount;
				gSPEndDisplayList(&((BhGfxBuffer *)D_8005BB20)->displayList[0x1C1F]);
				/* The new task may follow another immediate task in the same
				 * scheduler FIFO. Drain any older retrace-queued graphics first. */
				previousDispatched = (pendingTasks == 0 || previousDispatched) &&
				    D_80052ACA == NORMAL_GAMEPLAY && gameplayMode == GAMEPLAY_MODE_NORMAL;
				func_8000F478_10078(&D_8006A940[taskIndex], previousDispatched);
				taskStartCounts[taskIndex] = osGetCount();
				D_80031B84_32784 = 1U - D_80031B84_32784;
				taskIndex ^= 1;
				pendingTasks++;
			}
			break;

		case OS_SC_DONE_MSG:
			hangCount = 0;
			D_80052B3C = osGetCount() - taskStartCounts[completedTaskIndex];
			pendingTasks--;
			completedTaskIndex ^= 1;
			if (D_8006809C == 1 && D_8006807C == 0) {
				osViSetXScale(videoInterfaceXScale);
				osViSetYScale(videoInterfaceYScale);
				D_8006809C--;
			}
			break;

		case OS_SC_PRE_NMI_MSG: // Pre-reset?
			D_80068078 = 1;
			taskIndex = 0;
			pendingTasks = 0;
			retraceCount = 0;
			hangCount = 0;
			func_8001599C_1659C();
			StopRumbleOnReset();
			osViModeTable[16].fldRegs[0].yScale = 0x400;
			osViModeTable[16].fldRegs[0].vStart = 0x5F0239;
			osViSetXScale(1.0f);
			osViSetYScale(1.0f);
			osViBlack(1);
			osDestroyThread(&D_80067DA8);
			osDestroyThread(&D_80067898);
			osDestroyThread(&D_800676E8);
			for (;;);
			break;
		}
	}
}

void func_8000FE50_10A50(void *arg0) {
	osRecvMesg(&D_8006A8D0, &D_80068038, OS_MESG_BLOCK);
	osViSetSpecialFeatures(OS_VI_DITHER_FILTER_ON);
	func_8000F618_10218();
	D_80052ACA = 3;
	func_800056A8_62A8();
	func_800056A8_62A8();
	osRecvMesg(&D_8006A8F0, &D_80068038, OS_MESG_BLOCK);
	func_80001984_2584();
	osSyncPrintf("level data %x\n", 0x28928);
	loadFrontendData();
	func_80070270(1);
}

// __osSiCreateAccessQueue duplicate ?
void func_8000FEF0_10AF0(void) {
	__osSiAccessQueueEnabled = 1;
	osCreateMesgQueue(&__osSiAccessQueue, &siacs_bss_0000, 1);
	osSendMesg(&__osSiAccessQueue, 0, 0);
}

void func_8000FF40_10B40(void) {
	if (__osSiAccessQueueEnabled == 0) {
		func_8000FEF0_10AF0();
	}
	osRecvMesg(&__osSiAccessQueue, &D_80068038, OS_MESG_BLOCK);
}

// __osSiRelAccess duplicate ?
void func_8000FF88_10B88(void) {
	osSendMesg(&__osSiAccessQueue, 0, 0);
}