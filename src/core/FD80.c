#include <ultra64.h>
#include "common.h"
#include "core/linker_symbols.h"
#include "core/rsp_data.h"
#include "overlay_gameplay/outside/linker_symbols.h"
#include "core/AD60.h"
#include "overlay_gameplay/entry.h"
#include "core/FD80.h"
#include "libultra/include/PRinternal/viint.h"
#include "core/53F0.h"
#include "core/53D0.h"
#include "core/12C80.h"
#include "core/1050.h"
#include "core/loader.h"

/* Defined here for codegen (IDO shares a %hi across a variable's offsets only when it is
 * defined in the same file); commons_2.c holds the variable. Made common symbols before linking
 * (common_symbols.txt), as the original link had them. */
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
	bzero(&audioCmdBuffers, 0x803FFFFF - (s32)(&audioCmdBuffers));
	osInitialize();
	idleThread.next = NULL;
	idleThread.queue = NULL;
	osCreateThread(&idleThread, 1, InitVideoAndStartThreads, NULL, &D_8005C760, 0xA);
	osStartThread(&idleThread);
}

// US func_8000EF98_FB98
void AdjustPalViMode(void) {
	osViModeTable[16].fldRegs[0].vStart = 0x330251;
	osViModeTable[16].fldRegs[0].yScale = 0x36D;
}

// US func_8000EFB8_FBB8
void InitVideoAndStartThreads(void *arg0) {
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
		AdjustPalViMode();
		osViSetMode(&osViModeTable[16]);
	} else if (osTvType == 2) {
		osViSetMode(&osViModeTable[30]);
	} else {
		osViSetMode(&osViModeTable[2]);
	}
	osViSwapBuffer(D_80267080);
	graphicsThread.next = NULL;
	graphicsThread.queue = NULL;
	osCreateThread(&graphicsThread, 6, func_8000F6B0_102B0, arg0, &D_8005CF68, 8);
	gameThread.next = NULL;
	gameThread.queue = NULL;
	osCreateThread(&gameThread, 3, GameThreadMain, arg0, &D_80064F70, 4);
	controllerThread.next = NULL;
	controllerThread.queue = NULL;
	osCreateThread(&controllerThread, 7, func_80002EF8_3AF8, arg0, &D_80066780, 5);
	CreateMessageQueues();
	osCreatePiManager(0x96, &piManagerCommandQueue, piManagerCommandBuffer, 8);
	func_800047D0_53D0(9, 5);
	osStartThread(&graphicsThread);
	osStartThread(&controllerThread);
	osStartThread(&gameThread);
	osSetThreadPri(0, 0);
	for (;;);
}

// US func_8000F190_FD90 (src: GUESS, medium)
// EU func_8000F1C0_FDC0
void StartLoadingThread(void (*arg0)(void *)) {
	loadingThread.next = NULL;
	loadingThread.queue = NULL;
	osCreateThread(&loadingThread, 8, arg0, NULL, &idleThread, 3);
	osStartThread(&loadingThread);
}

// US func_8000F1E8_FDE8 (src: GUESS, medium)
// EU func_8000F218_FE18
void StopLoadingThread(void) {
	osStopThread(&loadingThread);
	osDestroyThread(&loadingThread);
}

// US func_8000F218_FE18 (src: GUESS, high)
// EU func_8000F248_FE48
void CreateMessageQueues(void) {
	osCreateMesgQueue(&audioDmaMesgQueue, audioDmaMesgBuffer, 0x32);
	osCreateMesgQueue(&piDmaMesgQueue, piDmaMesgBuffer, 0x10);
	osCreateMesgQueue(&levelLoadDoneMesgQueue, &levelLoadDoneMesgBuffer, 1);
	osCreateMesgQueue(&spEventMesgQueue, &spEventMesgBuffer, 1);
	osSetEventMesg(4, &spEventMesgQueue, D_80068038);
	osCreateMesgQueue(&viRetraceMesgQueue, &viRetraceMesgBuffer, 1);
	osViSetEvent(&viRetraceMesgQueue, D_80068038, 1);
	osCreateMesgQueue(&frameStartMesgQueue, &frameStartMesgBuffer, 1);
	osCreateMesgQueue(&displayListDoneMesgQueue, &displayListDoneMesgBuffer, 1);
	osCreateMesgQueue(&controllerInitDoneMesgQueue, &controllerInitDoneMesgBuffer, 1);
	osCreateMesgQueue(&gfxSchedulerMesgQueue, gfxSchedulerMesgBuffer, 8);
	osCreateMesgQueue(&audioRomDmaMesgQueue, &audioRomDmaMesgBuffer, 1);
	osCreateMesgQueue(&piManagerCommandQueue, piManagerCommandBuffer, 8);
}

void func_8000F368_FF68(void) {
	D_8005BB20 = (u8 *)&D_801CE710 - D_80031B84_32784 * 0x22B00;
	D_8005BB28 = (s32)D_8005BB20;
	D_8005BB3C = (s32)(D_8005BB20 + 0x180);
	D_8005BB40 = (s32)(D_8005BB20 + 0x200);
	displayListCursor = (Gfx *)(D_8005BB20 + 0x280);
	D_8005BB30 = (Gfx *)(D_8005BB20 + 0xE380);
	vertexCursor = (Vtx *)(D_8005BB20 + 0xF500);
	matrixCursor = (s32)(D_8005BB20 + 0x1E280);

	currentViewport = &D_80031B60_32760[D_80031B84_32784];
	currentViewport->vp.vscale[0] = displayWidth * 2;
	currentViewport->vp.vscale[1] = (s16)(screenHeight * 2);
	currentViewport->vp.vtrans[0] = (s16)(displayWidth * 2);
	currentViewport->vp.vtrans[1] = (s16)(screenHeight * 2);
}

void func_8000F478_10078(BhGfxTask *arg0) {
	BhGfxTask *task;

	osWritebackDCacheAll();
	arg0->list.t.data_ptr = (u64 *)&D_8005BB20[0x280];
	task = arg0;
	task->list.t.data_size = (u32)(((s32)displayListCursor - (s32)D_8005BB20 - 0x280) >> 3) * 8;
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
	task->msgQ = &gfxSchedulerMesgQueue;
	task->msg = &task->unk68;
	task->framebuffer = task->unk88;
	osSendMesg(osScGetCmdQ(&scheduler), (OSMesg)task, 1);
}

// US func_8000F5A8_101A8 (src: GUESS, medium)
// EU func_8000F5D8_101D8
void ReadAudioRomData(s32 arg0, void *arg1, s32 arg2) {
	OSIoMesg sp28;

	osWritebackDCacheAll();
	osPiStartDma(&sp28, 0, 0, arg0, arg1, arg2, &audioRomDmaMesgQueue);
	osRecvMesg(&audioRomDmaMesgQueue, &D_80068038, OS_MESG_BLOCK);
}

// US func_8000F618_10218
void InitTextAndViFeatures()
{
	InitTextRenderer();
	osViSetSpecialFeatures(OS_VI_GAMMA_OFF);
	osViSetSpecialFeatures(OS_VI_DITHER_FILTER_ON);
}

void setVideoInterfaceXSize(s32 arg0) {
	displayWidth = arg0;
	videoInterfaceXScale = (f32) arg0 / 320.0f;
	D_8006809C = 2;
}

void setVideoInterfaceYSize(s32 arg0) {
	screenHeight = arg0;
	videoInterfaceYScale = (f32) arg0 / 240.0f;
	D_8006809C = 2;
}

void func_8000F6B0_102B0(void *arg0) {
	s32 unused9C[4];
	s32 taskIndex;
	s32 pendingTasks;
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
	retraceCount = 0;

	if (osTvType == 0) {
		osCreateScheduler(&scheduler, &D_8006A330, 0xC, 0x10, 1);
	} else if (osTvType == 2) {
		osCreateScheduler(&scheduler, &D_8006A330, 0xC, 0x1E, 1);
	} else {
		osCreateScheduler(&scheduler, &D_8006A330, 0xC, 2, 1);
	}

	D_8006A940[0].unk68 = 2;
	D_8006A940[1].unk68 = 2;
	D_8006A940[0].unk88 = D_80267080;
	D_8006A940[1].unk88 = FrameBufferB;
	D_8005BB48[0] = (s32)D_80267080;
	D_8005BB48[1] = (s32)FrameBufferB;
	D_80031B84_32784 = 0;
	osScAddClient(&scheduler, &client, &gfxSchedulerMesgQueue);

	func_80012A74_13674();

	osSendMesg(&frameStartMesgQueue, D_80068038, 1);

	D_80068328 = 0xCEC;
	D_8005BB50 = 0xCEC;
	D_8005BF58 = 0xCEC;
	D_8005C760 = 0xCEC;
	D_8005CF68 = 0xCEC;
	D_80064F70 = 0xCEC;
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
		if (D_80064F70 != 0xCEC) {
			osSyncPrintf("Rmon Stack Overflow\n");
		}
		if (D_80065F78 != 0xCEC) {
			osSyncPrintf("Controller Stack Overflow\n");
		}
		if (D_80066780 != 0xCEC) {
			osSyncPrintf("Load Level Stack Overflow\n");
		}

		osRecvMesg(&gfxSchedulerMesgQueue, (OSMesg *)&message, OS_MESG_BLOCK);

		switch (message->type) {
		case OS_SC_RETRACE_MSG:
			// Vertical retrace occurred
			// Try process a new frame if there are less than 2 pending graphics tasks, otherwise count a hang.
			viRetraceCount++;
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
			if (gameplayMode == GAMEPLAY_MODE_LEVEL_MAP || gameplayMode == GAMEPLAY_MODE_UNKE || gameplayMode == GAMEPLAY_MODE_LOADING_LEVEL || gameplayMode == GAMEPLAY_MODE_SAVE_BEACON || gameplayMode == GAMEPLAY_MODE_INVENTORY) {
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
				osSendMesg(&frameStartMesgQueue, D_80068038, 1);
				if (D_8006809C == 2) {
					D_8006809C--;
				}
				osRecvMesg(&displayListDoneMesgQueue, &D_80068038, OS_MESG_BLOCK);
				cpuFramePrepTime = osGetCount() - frameStartCount;
				gSPEndDisplayList(&((BhGfxBuffer *)D_8005BB20)->displayList[0x1C1F]);
				func_8000F478_10078(&D_8006A940[taskIndex]);
				taskStartCounts[taskIndex] = osGetCount();
				D_80031B84_32784 = 1U - D_80031B84_32784;
				taskIndex ^= 1;
				pendingTasks++;
			}
			break;

		case OS_SC_DONE_MSG:
			hangCount = 0;
			gfxTaskLatency = osGetCount() - taskStartCounts[completedTaskIndex];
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
			osDestroyThread(&controllerThread);
			osDestroyThread(&gameThread);
			for (;;);
			break;
		}
	}
}

// US func_8000FE50_10A50
void GameThreadMain(void *arg0) {
	osRecvMesg(&frameStartMesgQueue, &D_80068038, OS_MESG_BLOCK);
	osViSetSpecialFeatures(OS_VI_DITHER_FILTER_ON);
	InitTextAndViFeatures();
	D_80052ACA = GAME_PHASE_FRONTEND;
	func_800056A8_62A8();
	func_800056A8_62A8();
	osRecvMesg(&controllerInitDoneMesgQueue, &D_80068038, OS_MESG_BLOCK);
	func_80001984_2584();
	LoadDisplaySettings();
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

// Widescreen (anamorphic 16:9) projection for outside gameplay, toggled from the pause menu and saved with the
// other display options (displaySettings in 1050.c). Starts off.
// Lives in core so the setting survives gameplay overlay reloads.
s32 widescreenEnabled = 0;

#ifndef VI_CTRL_ANTIALIAS_MODE_2
#define VI_CTRL_ANTIALIAS_MODE_2 0x00200 /* AA disabled, resampling enabled */
#endif

// Push displaySettings (1050.c) to the VI and widescreenEnabled. The VI change takes effect on the next VI
// context swap, like osViSetSpecialFeatures; mode 0 AA + dither filter on is the game's default.
void ApplyDisplaySettings(void) {
	u32 saveMask = __osDisableInt();

	__osViNext->control &= ~(VI_CTRL_ANTIALIAS_MASK | VI_CTRL_DITHER_FILTER_ON);
	if (displaySettings & DISPLAY_SETTING_ANTIALIAS_OFF) {
		__osViNext->control |= VI_CTRL_ANTIALIAS_MODE_2; /* AA disabled, resampling enabled */
	}
	if (!(displaySettings & DISPLAY_SETTING_DITHER_OFF)) {
		__osViNext->control |= VI_CTRL_DITHER_FILTER_ON;
	}
	__osViNext->state |= VI_STATE_CTRL_UPDATED;
	__osRestoreInt(saveMask);
	widescreenEnabled = (displaySettings & DISPLAY_SETTING_WIDESCREEN) != 0;
}
