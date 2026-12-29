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
#include "linker/rom_assets.h"

#ifdef SC64_PROFILE
/* In sc64_profile.h, included at the end of this file so that this file's own code stays in place. */
static void sc64PollRetrace(void);
static void sc64RecordFrame(u32 frameStart, u32 cpu, u32 gfx, u32 phase, u32 mode);
#endif
extern void osScNotifyTaskReady(OSSched *sc);

/* Outdoor gameplay with control, including boss fights, which run the same outdoor loop. */
static s32 IsOutdoorGameplayFrame(void) {
	return (D_80052ACA == NORMAL_GAMEPLAY || D_80052ACA == GAME_PHASE_BOSS) && gameplayMode == GAMEPLAY_MODE_NORMAL;
}

/* Menus and standard-resolution interiors use two of the three Expansion Pak framebuffers. */
static void *const expansionFramebuffers[] = {
	(void *)EXPANSION_FRAMEBUFFER_A, (void *)EXPANSION_FRAMEBUFFER_B, (void *)EXPANSION_FRAMEBUFFER_C,
};

static s32 CanUseThirdFramebuffer(void) {
	/* A hi-res interior can miss its two-field deadline if the next draw has to wait for a pending swap. */
	return IsHiresAvailable() &&
		   (IsOutdoorGameplayFrame() || (gameplayMode == GAMEPLAY_MODE_INSIDE && hiresMode != 0));
}

/*
 * A fourth framebuffer for 320x240 outdoor frames, so that the CPU can start one while the others are on screen,
 * waiting to be shown and being drawn. It is a retail framebuffer that nothing else uses with an Expansion Pak.
 */
#define SPARE_FRAMEBUFFER ((void *)FrameBufferB)

static s32 CanUseSpareFramebuffer(void) {
	return CanUseThirdFramebuffer() && hiresMode == 0;
}

static void *FindFreeFramebuffer(s32 taskIndex) {
	void *current = osViGetCurrentFramebuffer();
	void *next = osViGetNextFramebuffer();
	/* The other slot may still be rendering and retains the previous frame for copies. */
	void *other = D_8006A940[taskIndex ^ 1].unk88;
	void *image;
	s32 slot;

	for (slot = 0; slot < ARRAY_COUNT(expansionFramebuffers); slot++) {
		/* The VI shows a hi-res frame's own image rather than the framebuffer that it stands for. */
		image = HiresDisplayImage(expansionFramebuffers[slot]);
		if (image != current && image != next && expansionFramebuffers[slot] != other) {
			return expansionFramebuffers[slot];
		}
	}
	if (CanUseSpareFramebuffer() && SPARE_FRAMEBUFFER != current && SPARE_FRAMEBUFFER != next && SPARE_FRAMEBUFFER != other) {
		return SPARE_FRAMEBUFFER;
	}
	return NULL;
}

#define GAME_STACK_OFFSET 0xB50 /* see osCreateThread for gameThread */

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

#define VIEWPORT_Y_SCALE(y) (-(y))
#define VIEWPORT_Z (G_NEW_MAXZ / 2)

typedef struct LegacyLineFrame {
	BhGfxTask task;
	Vp viewports[3];
	Gfx setup[7][18];
} LegacyLineFrame;

static LegacyLineFrame legacyLineFrames[2];

/* Completion messages for the first task of a split frame. The scheduler sends them with a
 * blocking send, so they go to their own queue, which the scheduler client drains every loop
 * (at most two graphics tasks are pending, so it never fills). */
static OSMesgQueue partialFrameDoneQueue;
static OSMesg partialFrameDoneBuffer[4];
static Gfx *linePassStart;
static Gfx hiresDepthSetup[2][6];
static Vp hiresScreenViewports[HIRES_SIZE_COUNT][2];

typedef struct LegacyLineSetup {
	Gfx *list;
	s32 count;
} LegacyLineSetup;

static const LegacyLineSetup lineSetupLists[] = {
	{ D_800311A8, 5 },
	{ D_800311D0, 6 },
	{ D_80031200, 6 },
	{ D_80031230, 6 },
	{ D_80031260, 17 },
	{ hiresDepthSetup[0], 6 },
	{ hiresDepthSetup[1], 6 },
};

void BeginLegacyLinePass(void) {
	if (linePassStart == NULL) {
		gSPNoOp(displayListCursor++);
		gSPNoOp(displayListCursor++);
		linePassStart = displayListCursor;
	}
}

static s32 HasLegacyLines(const Gfx *list, const Gfx *end) {
	for (; list < end; list++) {
		if (list->words.w0 == (G_BH_LINE3D << 24)) {
			return 1;
		}
	}
	return 0;
}

static s32 IsHiresScreenViewport(const Vp *viewport, s32 index) {
	s32 size;

	for (size = 0; size < HIRES_SIZE_COUNT; size++) {
		if (viewport == &hiresScreenViewports[size][index]) {
			return 1;
		}
	}
	return 0;
}

static u32 LegacyGeometryMode(u32 flags) {
	return (flags & ~(G_CULL_BOTH | G_SHADING_SMOOTH)) |
	       ((flags & G_CULL_BOTH) << 3) | ((flags & G_SHADING_SMOOTH) >> 12);
}

/* The legacy line task keeps the same RDP commands and mesh data. Its RSP
 * commands use F3DEX encoding and its viewport uses the original Z range.
 */
static void EncodeLegacyLines(Gfx *list, const Gfx *end, LegacyLineFrame *frame) {
	u32 word;
	u32 op;
	u32 bits;
	u32 index;
	u32 count;
	const Vp *viewport;

	for (; list < end; list++) {
		word = list->words.w0;
		op = word >> 24;
		switch (op) {
		case G_BH_LINE3D:
			list->words.w0 = 0xB5000000;
			break;
		case G_VTX:
			count = (word >> 12) & 0xFF;
			index = ((word & 0xFE) >> 1) - count;
			list->words.w0 = 0x04000000 | (index << 17) | (count << 10) | (count * sizeof(Vtx) - 1);
			break;
		case G_TRI1:
			list->words.w0 = 0xBF000000;
			list->words.w1 = word & 0xFFFFFF;
			break;
		case G_TRI2:
			list->words.w0 = 0xB1000000 | (word & 0xFFFFFF);
			break;
		case G_MTX:
			bits = ((word & 4) >> 2) | ((word & 2) ^ 2) | (((word & 1) ^ 1) << 2);
			list->words.w0 = 0x01000000 | (bits << 16) | sizeof(Mtx);
			break;
		case G_POPMTX:
			list->words.w0 = 0xBD000000;
			list->words.w1 = 0;
			break;
		case G_MOVEWORD:
			index = (word >> 16) & 0xFF;
			if (word == 0xDB008006) {
				list->words.w0 = 0xBC00000E;
			} else {
				list->words.w0 = 0xBC000000 | ((word & 0xFFFF) << 8) | index;
			}
			break;
		case G_MOVEMEM:
			if ((word & 0xFF) != G_MV_VIEWPORT) {
				list->words.w0 = 0xC0000000;
				break;
			}
			viewport = OS_PHYSICAL_TO_K0(K0_TO_PHYS(list->words.w1));
			index = 0;
			if (viewport == &D_800314D0_320D0[0] || IsHiresScreenViewport(viewport, 0)) {
				index = 1;
			} else if (viewport == &D_800314D0_320D0[1] || IsHiresScreenViewport(viewport, 1)) {
				index = 2;
			}
			frame->viewports[index] = *viewport;
			frame->viewports[index].vp.vscale[1] = -viewport->vp.vscale[1];
			frame->viewports[index].vp.vscale[2] = frame->viewports[index].vp.vtrans[2] = 511;
			list->words.w0 = 0x03800000 | sizeof(Vp);
			list->words.w1 = K0_TO_PHYS(&frame->viewports[index]);
			break;
		case G_GEOMETRYMODE:
			if (list->words.w1) {
				list->words.w0 = 0xB7000000;
				list->words.w1 = LegacyGeometryMode(list->words.w1);
			} else {
				list->words.w0 = 0xB6000000;
				list->words.w1 = LegacyGeometryMode(~word & 0xFFFFFF);
			}
			break;
		case G_TEXTURE:
			list->words.w0 = 0xBB000000 | (word & 0xFFFF00) | ((word >> 1) & 0x7F);
			break;
		case G_SETOTHERMODE_H:
		case G_SETOTHERMODE_L:
			count = (word & 0xFF) + 1;
			index = 32 - ((word >> 8) & 0xFF) - count;
			list->words.w0 = (op == G_SETOTHERMODE_H ? 0xBA000000 : 0xB9000000) | (index << 8) | count;
			break;
		case G_DL:
			for (index = 0; index < ARRAY_COUNT(lineSetupLists); index++) {
				if (K0_TO_PHYS(list->words.w1) == K0_TO_PHYS(lineSetupLists[index].list)) {
					list->words.w1 = K0_TO_PHYS(frame->setup[index]);
					break;
				}
			}
			list->words.w0 = 0x06000000 | (word & 0x10000);
			break;
		case G_ENDDL:
			list->words.w0 = 0xB8000000;
			break;
		case G_RDPHALF_1:
			list->words.w0 = 0xB4000000;
			break;
		case G_RDPHALF_2:
			list->words.w0 = 0xB3000000;
			break;
		case G_NOOP:
		case G_SPNOOP:
			list->words.w0 = 0xC0000000;
			break;
		}
	}
}

static BhGfxTask *PrepareLegacyLineTask(BhGfxTask *task) {
	LegacyLineFrame *frame;
	Gfx *secondary;
	s32 index;
	s32 count;

	secondary = (Gfx *)&D_8005BB20[0xE380];
	if (linePassStart == NULL ||
	    (!HasLegacyLines(linePassStart, displayListCursor) && !HasLegacyLines(secondary, D_8005BB30))) {
		return NULL;
	}

	frame = &legacyLineFrames[D_80031B84_32784];
	for (index = 0; index < ARRAY_COUNT(lineSetupLists); index++) {
		count = lineSetupLists[index].count;
		bcopy(lineSetupLists[index].list, frame->setup[index], count * sizeof(Gfx));
		EncodeLegacyLines(frame->setup[index], &frame->setup[index][count], frame);
	}

	EncodeLegacyLines(linePassStart, displayListCursor, frame);
	EncodeLegacyLines(secondary, D_8005BB30, frame);
	gDPFullSync(&linePassStart[-2]);
	gSPEndDisplayList(&linePassStart[-1]);

	frame->task = *task;
	frame->task.list.t.data_ptr = (u64 *)linePassStart;
	frame->task.list.t.data_size = (displayListCursor - linePassStart) * sizeof(Gfx);
	frame->task.list.t.ucode = OS_PHYSICAL_TO_K0(&graphicsUcodeTextPhysical);
	frame->task.list.t.ucode_data = OS_PHYSICAL_TO_K0(&graphicsUcodeDataPhysical);

	task->list.t.data_size -= frame->task.list.t.data_size;
	task->flags &= ~(OS_SC_SWAPBUFFER | OS_SC_LAST_TASK);
	/* Only the line task (the last one) reports OS_SC_DONE_MSG to the scheduler client. */
	task->msgQ = &partialFrameDoneQueue;
	return &frame->task;
}

void EmitF3dex3LookAt(Gfx *gfx, const LookAt *lookAt) {
	Vtx *storage = vertexCursor++;
	s8 packed[2][4];
	s32 axis;

	for (axis = 0; axis < 2; axis++) {
		packed[axis][0] = lookAt->l[axis].l.dir[0];
		packed[axis][1] = lookAt->l[axis].l.dir[1];
		packed[axis][2] = lookAt->l[axis].l.dir[2];
		packed[axis][3] = 0;
	}
	bcopy(packed, storage, sizeof(packed));
	gDma2p(gfx, G_MOVEMEM, storage, sizeof(packed), G_MV_LIGHT, 8);
}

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
	{ {{640, VIEWPORT_Y_SCALE(480), VIEWPORT_Z, 0}, {640, 480, VIEWPORT_Z, 0}} },
	{ {{640, VIEWPORT_Y_SCALE(480), VIEWPORT_Z, 0}, {640, 480, VIEWPORT_Z, 0}} },
};
s32 D_80031B80_32780 = 0;
s32 D_80031B84_32784 = 0;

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
#define PAL_Y_SCALE 0x36D

void AdjustPalViMode(void) {
	osViModeTable[16].fldRegs[0].vStart = 0x330251;
	osViModeTable[16].fldRegs[0].yScale = PAL_Y_SCALE;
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
	InitHiresSizes();
	ClearHiresFramebuffers();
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
	/* The stack starts below its end, at a data cache offset where the frames of the outdoor code share the fewest lines
	 * with the variables it uses. The deepest call found uses 6 KB of the 32 KB. */
	osCreateThread(&gameThread, 3, GameThreadMain, arg0, &D_8005CF70[sizeof(D_8005CF70) - GAME_STACK_OFFSET], 4);
	controllerThread.next = NULL;
	controllerThread.queue = NULL;
	osCreateThread(&controllerThread, 7, func_80002EF8_3AF8, arg0, &D_80066780, 5);
	CreateMessageQueues();
	osCreatePiManager(0x96, &piManagerCommandQueue, piManagerCommandBuffer, 8);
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
	osCreateMesgQueue(&partialFrameDoneQueue, partialFrameDoneBuffer, ARRAY_COUNT(partialFrameDoneBuffer));
	osCreateMesgQueue(&audioRomDmaMesgQueue, &audioRomDmaMesgBuffer, 1);
	osCreateMesgQueue(&piManagerCommandQueue, piManagerCommandBuffer, 8);
}

void func_8000F368_FF68(void) {
	D_8005BB20 = (u8 *)&D_801CE710 - D_80031B84_32784 * 0x22B00;
	D_8005BB28 = (s32)D_8005BB20;
	D_8005BB3C = (s32)(D_8005BB20 + 0x180);
	D_8005BB40 = (s32)(D_8005BB20 + 0x200);
	linePassStart = NULL;
	displayListCursor = (Gfx *)(D_8005BB20 + 0x280);
	D_8005BB30 = (Gfx *)(D_8005BB20 + 0xE380);
	vertexCursor = (Vtx *)(D_8005BB20 + 0xF500);
	matrixCursor = (s32)(D_8005BB20 + 0x1E280);

	currentViewport = &D_80031B60_32760[D_80031B84_32784];
	currentViewport->vp.vscale[0] = displayWidth * 2;
	currentViewport->vp.vscale[1] = VIEWPORT_Y_SCALE(screenHeight * 2);
	currentViewport->vp.vtrans[0] = (s16)(displayWidth * 2);
	currentViewport->vp.vtrans[1] = (s16)(screenHeight * 2);
}

/*
 * With an Expansion Pak, F3DEX3 gets a 128 KiB RDP command FIFO in the free range between the first
 * outdoor framebuffer and the expanded terrain. The retail 16 KiB FIFO filled after about a hundred
 * triangles, so the graphics task sat on the RSP waiting for the RDP, and the RDP then ran dry while
 * the audio task had the RSP. A deeper FIFO lets the graphics task finish early and keeps the RDP fed.
 *
 * It is in a 1 MiB RDRAM bank without a framebuffer or the Z-buffer, so that the RDP's command reads
 * do not close the rows that it is drawing to.
 */
#define EXPANSION_RDP_FIFO 0x80500000
#define EXPANSION_RDP_FIFO_SIZE 0x20000
typedef char ExpansionRdpFifoFits[(EXPANSION_FRAMEBUFFER_A + 320 * 240 * sizeof(u16) <= EXPANSION_RDP_FIFO &&
								  EXPANSION_RDP_FIFO + EXPANSION_RDP_FIFO_SIZE <= EXPANSION_GFX_END) ? 1 : -1];

/* The part of a frame that goes to the scheduler before the rest is ready (SubmitSceneTask). */
static BhGfxTask sceneTasks[2];
static Gfx *restOfFrame; /* where the rest starts, or NULL if the frame is still whole */
static s32 frameHasFreeFramebuffer;

/* Fill in a graphics task for the display list from start to displayListCursor. */
static void SetUpGraphicsTask(BhGfxTask *task, Gfx *start) {
	task->list.t.data_ptr = (u64 *)start;
	task->list.t.data_size = (displayListCursor - start) * sizeof(Gfx);
	task->list.t.type = M_GFXTASK;
	task->list.t.flags = OS_TASK_DP_WAIT;
	task->list.t.ucode_boot_size = (u32)((u8 *)rspbootTextEnd - (u8 *)rspbootTextStart);
	task->list.t.ucode = (u64 *)f3dex3Text;
	task->list.t.ucode_data = (u64 *)f3dex3Data;
	task->list.t.ucode_size = 0x1000;
	task->list.t.ucode_data_size = 0x800;
	task->list.t.ucode_boot = (u64 *)rspbootTextStart;
	task->list.t.dram_stack = (u64 *)D_80160300;
	task->list.t.dram_stack_size = 0x400;
	if (osMemSize >= 0x800000) {
		task->list.t.output_buff = (u64 *)EXPANSION_RDP_FIFO;
		task->list.t.output_buff_size = (u64 *)(EXPANSION_RDP_FIFO + EXPANSION_RDP_FIFO_SIZE);
	} else {
		task->list.t.output_buff = (u64 *)D_80161700;
		task->list.t.output_buff_size = (u64 *)D_80165700;
	}
	task->list.t.yield_data_ptr = (u64 *)D_80160B00;
	task->list.t.yield_data_size = 0xC00;
	task->next = NULL;
	if (frameHasFreeFramebuffer) {
		task->flags |= OS_SC_FREE_FRAMEBUFFER;
	}
}

/*
 * Let the graphics task of an outdoor frame start with what has been drawn so far, while the CPU goes on with the
 * simulation. Otherwise the RSP and RDP are idle when they finish a frame before the next one is ready. The caller
 * sets up all RSP state again, because the rest of the frame is a new task. Returns whether the frame was split.
 */
s32 SubmitSceneTask(void) {
	BhGfxTask *task = &sceneTasks[D_80031B84_32784];

	if (!frameHasFreeFramebuffer || hiresMode != 0 || restOfFrame != NULL) {
		return FALSE;
	}
	gDPFullSync(displayListCursor++);
	gSPEndDisplayList(displayListCursor++);
	task->flags = OS_SC_NEEDS_RSP | OS_SC_NEEDS_RDP;
	SetUpGraphicsTask(task, (Gfx *)&D_8005BB20[0x280]);
	task->msgQ = &partialFrameDoneQueue;
	task->msg = &task->unk68;
	task->framebuffer = (void *)D_8005BB48[D_80031B84_32784];
	restOfFrame = displayListCursor;
	osWritebackDCacheAll();
	osSendMesg(osScGetCmdQ(&scheduler), (OSMesg)task, OS_MESG_BLOCK);
	osScNotifyTaskReady(&scheduler);
	return TRUE;
}

void func_8000F478_10078(BhGfxTask *arg0) {
	BhGfxTask *lineTask;

	PrepareFrameForSubmit(arg0->unk88);
	arg0->flags = 0x63;
	SetUpGraphicsTask(arg0, (restOfFrame != NULL) ? restOfFrame : (Gfx *)&D_8005BB20[0x280]);
	restOfFrame = NULL;
	arg0->msgQ = &gfxSchedulerMesgQueue;
	arg0->msg = &arg0->unk68;
	arg0->framebuffer = HiresDisplayImage(arg0->unk88);
	lineTask = PrepareLegacyLineTask(arg0);
	osWritebackDCacheAll();
	osSendMesg(osScGetCmdQ(&scheduler), (OSMesg)arg0, 1);
	if (lineTask != NULL) {
		osSendMesg(osScGetCmdQ(&scheduler), (OSMesg)lineTask, 1);
	}
	if (frameHasFreeFramebuffer || IsOutdoorGameplayFrame()) {
		osScNotifyTaskReady(&scheduler);
	}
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
	if (IsHiresAvailable()) {
		/* Put VI reads, RDP color writes and depth writes in separate RDRAM banks. */
		D_8006A940[0].unk88 = (void *)EXPANSION_FRAMEBUFFER_A;
		D_8006A940[1].unk88 = (void *)EXPANSION_FRAMEBUFFER_B;
	}
	D_8005BB48[0] = (s32)D_8006A940[0].unk88;
	D_8005BB48[1] = (s32)D_8006A940[1].unk88;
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
		while (osRecvMesg(&partialFrameDoneQueue, NULL, OS_MESG_NOBLOCK) == 0) {
		}
		osRecvMesg(&gfxSchedulerMesgQueue, (OSMesg *)&message, OS_MESG_BLOCK);

		switch (message->type) {
		case OS_SC_RETRACE_MSG:
			// Vertical retrace occurred
			// Try process a new frame if there are less than 2 pending graphics tasks, otherwise count a hang.
			viRetraceCount++;
#ifdef SC64_PROFILE
			sc64PollRetrace();
#endif
			retraceCount++;
			if (pendingTasks >= 2) {
				hangCount++;
			}
			if (hangCount >= 0xB) {
				hangCount = 0;
			}
			func_80013818_14418();
			func_80004C34_5834();
			if (D_80052ACA == NORMAL_GAMEPLAY || D_80052ACA == GAME_PHASE_BOSS || D_80052ACA == GAME_PHASE_LEVEL_LOADING || D_80052ACA == GAME_PHASE_BETWEEN_LEVELS) {
				if (gameplayMode == GAMEPLAY_MODE_INSIDE) {
					retraceInterval = 2;
				} else {
					retraceInterval = OUTDOOR_FRAME_INTERVAL;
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
		startFrame:
			if (pendingTasks < 2 && retraceCount >= retraceInterval) {
				s32 useThirdFramebuffer = CanUseThirdFramebuffer();

				if (useThirdFramebuffer || (D_8006A940[taskIndex].unk88 == SPARE_FRAMEBUFFER && IsHiresAvailable())) {
					void *buffer = FindFreeFramebuffer(taskIndex);
					if (buffer == NULL) {
						break;
					}
					if (!useThirdFramebuffer) {
						/* Leaving outdoor gameplay, where menus and transitions copy the last frames. */
						osInvalDCache(SPARE_FRAMEBUFFER, 320 * 240 * sizeof(u16));
						bcopy(SPARE_FRAMEBUFFER, buffer, 320 * 240 * sizeof(u16));
						osWritebackDCacheAll();
					}
					D_8006A940[taskIndex].unk88 = buffer;
					D_8005BB48[taskIndex] = (s32)buffer;
				}
				frameHasFreeFramebuffer = useThirdFramebuffer;
				/* A buffered frame that starts a retrace late makes the next one due that much earlier, so that the
				 * average stays at the cap when long and short frames take turns. */
				retraceCount = (useThirdFramebuffer && retraceCount > retraceInterval) ? 1 : 0;
				func_8000F368_FF68();
				func_80003064_3C64();
				frameStartCount = osGetCount();
				if (D_80068080 != 0) {
					D_8006807C = 1;
					D_80068080--;
				}
				if (D_8006807C != 0) {
					if (D_80068080 == 0) {
						osViBlack(0);
						osViModeTable[16].fldRegs[0].yScale = PAL_Y_SCALE;
						osViSetYScale(videoInterfaceYScale);
						D_8006807C = 0;
					} else {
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
#ifdef SC64_PROFILE
				sc64RecordFrame(frameStartCount, cpuFramePrepTime, gfxTaskLatency, D_80052ACA, gameplayMode);
#endif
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
			/* A buffered frame that is due may have been waiting for this task. Start it now rather than at the
			 * next retrace. */
			if (CanUseThirdFramebuffer()) {
				goto startFrame;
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
// other display options (displaySettings in 1050.c). Starts off. Hi-res mode forces it on (ApplyDisplaySettings).
// Lives in core so the setting survives gameplay overlay reloads.
s32 widescreenEnabled = 0;

// Show FPS counter (outside gameplay), toggled from the pause menu. Not saved: starts off each boot.
// Lives in core so the setting survives gameplay overlay reloads.
s32 showFpsEnabled = 0;

// Outside terrain distance, applied from the saved display settings. With the adaptive setting it starts at the furthest
// and UpdateAdaptiveDisplaySettings (CFE30.c) changes it.
s32 terrainDistanceMultiplier = TERRAIN_DISTANCE_MAX;

// The pause menu's choice: 0 to 2 for 1x to 3x, or TERRAIN_DISTANCE_ADAPTIVE.
s32 GetTerrainDistanceSetting(void) {
	if (!(displaySettings & DISPLAY_SETTING_TERRAIN_2X) || osMemSize < 0x800000) {
		return 0;
	}
	if (displaySettings & DISPLAY_SETTING_TERRAIN_ADAPTIVE) {
		return TERRAIN_DISTANCE_ADAPTIVE;
	}
	return (displaySettings & DISPLAY_SETTING_TERRAIN_3X) ? 2 : 1;
}

/* The resolution that frames are submitted in: 0 is the retail 320x240, and mode n is hiresSizes[n - 1].
 * Set by ApplyDisplaySettings (game thread), read by the graphics thread. */
s32 hiresMode = 0;

#ifndef VI_CTRL_ANTIALIAS_MODE_2
#define VI_CTRL_ANTIALIAS_MODE_2 0x00200 /* AA disabled, resampling enabled */
#endif

// Apply displaySettings (1050.c). The VI change takes effect on the next VI
// context swap, like osViSetSpecialFeatures; mode 0 AA + dither filter on is the game's default.
void ApplyDisplaySettings(void) {
	static s32 previousResolution;
	s32 resolution = GetHiresSetting();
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
	// The hi-res modes are always 16:9, so they force widescreen on; the saved widescreen choice applies again
	// when hi-res is off.
	widescreenEnabled = ((displaySettings & DISPLAY_SETTING_WIDESCREEN) != 0) || resolution;
	if (GetTerrainDistanceSetting() != TERRAIN_DISTANCE_ADAPTIVE) {
		terrainDistanceMultiplier = GetTerrainDistanceSetting() + 1;
	}
	if (resolution != previousResolution) {
		/* Enter adaptive at full width. Keep its current width when other options change. */
		static const s32 modes[] = { 0, 3, 5, HIRES_SIZE_COUNT };

		hiresMode = modes[resolution];
		previousResolution = resolution;
	}
}

/*
 * Hi-res modes: 480, 640 or adaptive width (Expansion Pak only), chosen in the pause menu and saved with the other
 * display options (DISPLAY_SETTING_HIRES and DISPLAY_SETTING_HIRES_SIZE_MASK).
 *
 * The VI shows 640 dots across, so 640 is the sharpest width. The height gives one image row for each TV line, which
 * is as much as a picture that isn't interlaced can show: 240 on NTSC and MPAL, and 280 on PAL, where the game shows
 * 271 lines instead of 237. More rows would be blended together, and fewer would be stretched.
 *
 * The game keeps building its display lists for a 320x240 logical screen in the retail framebuffers. When a
 * frame is submitted in a hi-res mode its lists are rewritten to draw into larger color and depth images in the
 * Expansion Pak: the viewports, scissors and screen rectangles are scaled up, and the retail framebuffer and
 * Z-buffer addresses are mapped onto the new images. The UI sprites keep their source detail; geometry gains
 * resolution. The VI shows the larger image over the same screen area as the retail low-resolution mode (a copy of
 * that mode with the image's width and its pixel and line steps stretched to match), so the picture keeps its shape
 * and is not interlaced. The VI switches mode when a buffer rendered in another mode is swapped in, so a change
 * takes effect on the next frame.
 *
 * The scheduler swaps to each frame's task->framebuffer, so a hi-res frame's task names its large image
 * (HiresDisplayImage), and the VI mode changes together with the swap (SwapToRenderedImage).
 */
typedef struct HiresSize {
	s32 width;
	s32 height;
} HiresSize;

/* Even at 320, adaptive keeps the same framebuffer layout and PAL height across width changes. */
static HiresSize hiresSizes[HIRES_SIZE_COUNT] = {
	{ 320, 240 }, { 400, 240 }, { 480, 240 }, { 560, 240 }, { 640, 240 },
};
#define PAL_HIRES_HEIGHT 280

#define HIRES_X(value, width) ((value) * (width) / 320) /* retail screen x (any unit) to hi-res */
#define HIRES_Y(value, height) ((value) * (height) / 240)

/*
 * One color image for each of expansionFramebuffers, and the depth image. Each has a 1 MiB RDRAM bank without the
 * others, so that VI reads, color writes and depth traffic do not close each other's rows. They have room for the
 * largest size and are 64-byte aligned for the RDP.
 *
 * The depth image shares memory with EXPANSION_FRAMEBUFFER_C: see hiresDepthSetup.
 */
#define HIRES_MAX_BYTES (640 * PAL_HIRES_HEIGHT * sizeof(u16))
#define HIRES_COLOR_A 0x80400000
#define HIRES_COLOR_B 0x80730000
#define HIRES_COLOR_C 0x80520000
#define HIRES_DEPTH 0x80680000
typedef char HiresColorAFits[(HIRES_COLOR_A + HIRES_MAX_BYTES <= EXPANSION_FRAMEBUFFER_A) ? 1 : -1];
typedef char HiresColorBFits[(EXPANSION_FRAMEBUFFER_B + 320 * 240 * sizeof(u16) <= HIRES_COLOR_B &&
							  HIRES_COLOR_B + HIRES_MAX_BYTES <= 0x80800000) ? 1 : -1];
typedef char HiresColorCFits[(EXPANSION_RDP_FIFO + EXPANSION_RDP_FIFO_SIZE <= HIRES_COLOR_C &&
							  HIRES_COLOR_C + HIRES_MAX_BYTES <= EXPANSION_GFX_END) ? 1 : -1];
typedef char HiresDepthFits[(EXPANSION_FRAMEBUFFER_C <= HIRES_DEPTH &&
							 HIRES_DEPTH + HIRES_MAX_BYTES <= EXPANSION_FRAMEBUFFER_B) ? 1 : -1];

static u16 *const hiresColorImages[ARRAY_COUNT(expansionFramebuffers)] = {
	(u16 *)HIRES_COLOR_A, (u16 *)HIRES_COLOR_B, (u16 *)HIRES_COLOR_C,
};

#define UNCACHED_IMAGE(image) ((u16 *)OS_PHYSICAL_TO_K1(OS_K0_TO_PHYSICAL(image)))

static u8 framebufferModes[ARRAY_COUNT(expansionFramebuffers)]; // Mode of each framebuffer's last submitted frame.
static s32 viMode = 0; // Mode the VI is set to.
static OSViMode hiresViMode; // The VI mode for hi-res images, built from the retail one (SetViResolution).

static Vp hiresScreenViewports[HIRES_SIZE_COUNT][2]; // Hi-res copies of the static viewports (D_800314D0_320D0).

static void ScaleViewportToHires(Vp *viewport, const HiresSize *size) {
	viewport->vp.vscale[0] = HIRES_X(viewport->vp.vscale[0], size->width);
	viewport->vp.vscale[1] = HIRES_Y(viewport->vp.vscale[1], size->height);
	viewport->vp.vtrans[0] = HIRES_X(viewport->vp.vtrans[0], size->width);
	viewport->vp.vtrans[1] = HIRES_Y(viewport->vp.vtrans[1], size->height);
}

// Boot: choose the image height for the console's TV type.
void InitHiresSizes(void) {
	s32 size;
	s32 i;

	for (size = 0; size < HIRES_SIZE_COUNT; size++) {
		if (osTvType == OS_TV_PAL) {
			hiresSizes[size].height = PAL_HIRES_HEIGHT;
		}
		for (i = 0; i < 2; i++) {
			hiresScreenViewports[size][i] = D_800314D0_320D0[i];
			ScaleViewportToHires(&hiresScreenViewports[size][i], &hiresSizes[size]);
		}
	}
	osWritebackDCache(hiresScreenViewports, sizeof(hiresScreenViewports));
}

/*
 * Hi-res copies of the Z-buffer setup list (D_800311D0). The second is for the first frames after a switch from
 * 320x240, while EXPANSION_FRAMEBUFFER_C is still on screen or waiting to be shown: clearing the usual depth image
 * would draw over it. Its hi-res image is unused until then, so it holds the depth instead.
 */
#define HIRES_DEPTH_SETUP(image) \
	{ \
		gsDPPipeSync(), \
		gsSPSetGeometryMode(G_ZBUFFER), \
		gsDPSetRenderMode(G_RM_AA_ZB_OPA_SURF, G_RM_AA_ZB_OPA_SURF2), \
		gsDPSetDepthImage((image) & 0x0FFFFFFF), \
		gsDPPipeSync(), \
		gsSPEndDisplayList(), \
	}
static Gfx hiresDepthSetup[2][6] = { HIRES_DEPTH_SETUP(HIRES_DEPTH), HIRES_DEPTH_SETUP(HIRES_COLOR_C) };

s32 IsHiresAvailable(void) {
	return osMemSize >= 0x800000;
}

// The selected mode, or 0 when hi-res can't be used.
s32 GetHiresSetting(void) {
	s32 mode;

	if (!(displaySettings & DISPLAY_SETTING_HIRES) || !IsHiresAvailable()) {
		return 0;
	}
	mode = ((displaySettings & DISPLAY_SETTING_HIRES_SIZE_MASK) >> DISPLAY_SETTING_HIRES_SIZE_SHIFT) + 1;
	return mode <= RESOLUTION_ADAPTIVE ? mode : 1;
}

// Game thread, from the pause menu: 320x240, 480, 640, adaptive.
void CycleResolution(void) {
	s32 mode = (GetHiresSetting() + 1) % (RESOLUTION_ADAPTIVE + 1);

	displaySettings &= ~(DISPLAY_SETTING_HIRES | DISPLAY_SETTING_HIRES_SIZE_MASK);
	if (mode != 0) {
		displaySettings |= DISPLAY_SETTING_HIRES | ((mode - 1) << DISPLAY_SETTING_HIRES_SIZE_SHIFT);
	}
	ApplyDisplaySettings();
	displaySettingsSavePending = 1;
}

const char *GetResolutionLabel(void) {
	switch (GetHiresSetting()) {
	case 1:
		return osTvType == OS_TV_PAL ? "Resolution 480x280" : "Resolution 480x240";
	case 2:
		return osTvType == OS_TV_PAL ? "Resolution 640x280" : "Resolution 640x240";
	case RESOLUTION_ADAPTIVE:
		return "Adaptive Resolution";
	default:
		return "Resolution 320x240";
	}
}

/*
 * The settings that don't fit in the first EEPROM byte: 0xA in the high nibble, the hi-res size in bits 2-3, and
 * the terrain distance in bits 0-1: 3 for 3x, 2 for adaptive. 0xA3 is what older builds write for 3x, and 0 means none
 * of these. Older builds read adaptive as 2x.
 */
#define EXTRA_SETTINGS_MARKER 0xA0
#define EXTRA_SETTINGS_TERRAIN_3X 0x03
#define EXTRA_SETTINGS_TERRAIN_ADAPTIVE 0x02
#define EXTRA_SETTINGS_TERRAIN_MASK 0x03

u8 PackExtraDisplaySettings(u16 settings) {
	u8 packed = ((settings & DISPLAY_SETTING_HIRES_SIZE_MASK) >> DISPLAY_SETTING_HIRES_SIZE_SHIFT) << 2;

	if (settings & DISPLAY_SETTING_TERRAIN_3X) {
		packed |= EXTRA_SETTINGS_TERRAIN_3X;
	} else if (settings & DISPLAY_SETTING_TERRAIN_ADAPTIVE) {
		packed |= EXTRA_SETTINGS_TERRAIN_ADAPTIVE;
	}
	return packed != 0 ? (packed | EXTRA_SETTINGS_MARKER) : 0;
}

u16 UnpackExtraDisplaySettings(u8 packed) {
	u16 settings = 0;
	s32 size = (packed >> 2) & 3;

	if ((packed & 0xF0) != EXTRA_SETTINGS_MARKER) {
		return 0;
	}
	if (displaySettings & DISPLAY_SETTING_TERRAIN_2X) {
		if ((packed & EXTRA_SETTINGS_TERRAIN_MASK) == EXTRA_SETTINGS_TERRAIN_3X) {
			settings = DISPLAY_SETTING_TERRAIN_3X;
		} else if ((packed & EXTRA_SETTINGS_TERRAIN_MASK) == EXTRA_SETTINGS_TERRAIN_ADAPTIVE) {
			settings = DISPLAY_SETTING_TERRAIN_ADAPTIVE;
		}
	}
	if ((displaySettings & DISPLAY_SETTING_HIRES) && size < RESOLUTION_ADAPTIVE) {
		settings |= size << DISPLAY_SETTING_HIRES_SIZE_SHIFT;
	}
	return settings;
}

// Index in expansionFramebuffers, or -1 for any other address.
static s32 FramebufferSlot(void *framebuffer) {
	s32 slot;

	for (slot = 0; slot < ARRAY_COUNT(expansionFramebuffers); slot++) {
		if (framebuffer == expansionFramebuffers[slot]) {
			return slot;
		}
	}
	return -1;
}

// The mode that a retail framebuffer's current contents were rendered in.
static s32 FramebufferMode(void *framebuffer) {
	s32 slot = FramebufferSlot(framebuffer);

	return slot < 0 ? 0 : framebufferModes[slot];
}

// Scheduler thread (SwapToRenderedImage). Set the VI for images of the given mode, keeping the game's
// special features, scale and blanking.
static void SetViResolution(s32 newMode) {
	u32 keepControl = VI_CTRL_GAMMA_DITHER_ON | VI_CTRL_GAMMA_ON | VI_CTRL_DIVOT_ON | VI_CTRL_DITHER_FILTER_ON |
					  VI_CTRL_ANTIALIAS_MASK;
	u32 keepState = VI_STATE_BLACK | VI_STATE_REPEATLINE | VI_STATE_FADE;
	u32 saveMask = __osDisableInt();
	u32 control = __osViNext->control;
	u32 state = __osViNext->state;
	const HiresSize *size;
	s32 mode;
	s32 field;
	u32 lineStep;

	if (osTvType == OS_TV_PAL) {
		mode = OS_VI_PAL_LAN1;
	} else if (osTvType == OS_TV_MPAL) {
		mode = OS_VI_MPAL_LAN1;
	} else {
		mode = OS_VI_NTSC_LAN1;
	}
	if (newMode != 0) {
		// The retail low-resolution mode as it stands (PAL's is adjusted by AdjustPalViMode), widened to the hi-res
		// image: the same screen area, with the pixel and line steps scaled to the larger image.
		size = &hiresSizes[newMode - 1];
		hiresViMode = osViModeTable[mode];
		if (osTvType == OS_TV_PAL) {
			// The table holds another scale while the screen is black between scenes. Don't keep that one.
			hiresViMode.fldRegs[0].yScale = PAL_Y_SCALE;
		}
		hiresViMode.comRegs.width = size->width;
		hiresViMode.comRegs.xScale = (hiresViMode.comRegs.xScale & ~0xFFF) |
									 HIRES_X(hiresViMode.comRegs.xScale & 0xFFF, size->width);
		for (field = 0; field < 2; field++) {
			hiresViMode.fldRegs[field].origin = size->width * sizeof(u16);
			// Rounded up, because PAL's comes to just under one row per line (0x400), which would blur the picture.
			lineStep = ((hiresViMode.fldRegs[field].yScale & 0xFFF) * size->height + 239) / 240;
			hiresViMode.fldRegs[field].yScale = (hiresViMode.fldRegs[field].yScale & ~0xFFF) |
												lineStep;
		}
		osViSetMode(&hiresViMode);
	} else {
		osViSetMode(&osViModeTable[mode]);
	}
	// The scale registers are relative to the mode's own scale, so recompute them.
	osViSetXScale(videoInterfaceXScale);
	osViSetYScale(videoInterfaceYScale);
	__osViNext->control = (__osViNext->control & ~keepControl) | (control & keepControl);
	__osViNext->state |= (state & keepState) | VI_STATE_CTRL_UPDATED;
	viMode = newMode;
	__osRestoreInt(saveMask);
}

// Graphics thread: the image that the scheduler swaps to for this retail framebuffer's last submitted frame, its
// hi-res image when the frame was rendered in a hi-res mode.
void *HiresDisplayImage(void *framebuffer) {
	return FramebufferMode(framebuffer) != 0 ? hiresColorImages[FramebufferSlot(framebuffer)] : framebuffer;
}

// Scheduler thread, when a frame has been rendered (__scTaskComplete): show its image from the next retrace. The VI
// mode changes in the same step, so no retrace can show an image in another resolution's mode.
void SwapToRenderedImage(void *image) {
	u32 saveMask = __osDisableInt();
	s32 mode = 0;
	s32 slot;

	for (slot = 0; slot < ARRAY_COUNT(hiresColorImages); slot++) {
		if (image == hiresColorImages[slot]) {
			mode = framebufferModes[slot];
		}
	}
	if (mode != viMode) {
		SetViResolution(mode);
	}
	osViSwapBuffer(image);
	__osRestoreInt(saveMask);
}

/* Rectangle coordinates are unsigned 12-bit fields in quarter pixels. HUD panels sliding off the left
 * edge encode negative positions near 0xFFF. Saturate after scaling so they can't wrap back on screen. */
static u32 ScaleRectWord(u32 word, const HiresSize *size) {
	u32 x = HIRES_X((word >> 12) & 0xFFF, size->width);
	u32 y = HIRES_Y(word & 0xFFF, size->height);

	return (word & 0xFF000000) | (MIN(x, 0xFFF) << 12) | MIN(y, 0xFFF);
}

// Fill mode includes the far corner's pixel: keep the far edge after the last covered pixel.
static u32 ScaleFillCornerWord(u32 word, const HiresSize *size) {
	u32 x = ((word >> 12) & 0xFFF) >> 2;
	u32 y = (word & 0xFFF) >> 2;

	x = HIRES_X(x + 1, size->width) - 1;
	y = HIRES_Y(y + 1, size->height) - 1;
	return (word & 0xFF000000) | (MIN(x, 0x3FF) << 14) | (MIN(y, 0x3FF) << 2);
}

static void ScaleDisplayListToHires(Gfx *gfx, Gfx *end, s32 mode, u32 depthImage) {
	const HiresSize *size = &hiresSizes[mode - 1];
	Vp *viewports = hiresScreenViewports[mode - 1];
	s32 toScreen = 1; // The current color image is a framebuffer or the depth image, not an offscreen texture.
	u32 address;
	u32 steps;

	for (; gfx < end; gfx++) {
		switch (gfx->words.w0 >> 24) {
		case G_DL:
			address = gfx->words.w1 & 0x0FFFFFFF;
			if (address == K0_TO_PHYS(D_800311D0)) {
				gfx->words.w1 = K0_TO_PHYS(hiresDepthSetup[depthImage != HIRES_DEPTH]);
			} else if ((gfx->words.w0 == ((G_DL << 24) | (G_DL_NOPUSH << 16))) && ((gfx->words.w1 >> 24) == 7)) {
				// The inside overlay branches over segment 7 matrices stored inline in the list. Their values can
				// look like RDP commands.
				steps = (gfx->words.w1 & 0x00FFFFFF) / sizeof(Gfx);
				if (steps < (u32)(end - gfx)) {
					gfx += steps;
				}
			}
			break;
		case G_MOVEMEM:
			if ((gfx->words.w0 & 0xFF) == G_MV_VIEWPORT) {
				address = gfx->words.w1 & 0x0FFFFFFF;
				if (address == K0_TO_PHYS(&D_800314D0_320D0[0])) {
					gfx->words.w1 = K0_TO_PHYS(&viewports[0]);
				} else if (address == K0_TO_PHYS(&D_800314D0_320D0[1])) {
					gfx->words.w1 = K0_TO_PHYS(&viewports[1]);
				}
			}
			break;
		case G_SETCIMG:
			address = gfx->words.w1 & 0x1FFFFFFF;
			toScreen = 1;
			if (address == K0_TO_PHYS(expansionFramebuffers[0])) {
				address = K0_TO_PHYS(hiresColorImages[0]);
			} else if (address == K0_TO_PHYS(expansionFramebuffers[1])) {
				address = K0_TO_PHYS(hiresColorImages[1]);
			} else if (address == K0_TO_PHYS(expansionFramebuffers[2])) {
				address = K0_TO_PHYS(hiresColorImages[2]);
			} else if (address == (u32)&zBufferPhysical) {
				address = K0_TO_PHYS(depthImage);
			} else {
				toScreen = 0;
				break;
			}
			gDPSetColorImage(gfx, G_IM_FMT_RGBA, G_IM_SIZ_16b, size->width, address);
			break;
		case G_SETZIMG:
			if (gfx->words.w1 == (u32)&zBufferPhysical) {
				gDPSetDepthImage(gfx, K0_TO_PHYS(depthImage));
			}
			break;
		case G_SETSCISSOR:
			// The shadow (32x32) and building heightmap (64x64) passes set their scissor before their color image.
			if ((gfx->words.w1 == ((32 * 4 << 12) | (32 * 4))) || (gfx->words.w1 == ((64 * 4 << 12) | (64 * 4)))) {
				break;
			}
			gfx->words.w0 = ScaleRectWord(gfx->words.w0, size);
			gfx->words.w1 = ScaleRectWord(gfx->words.w1, size);
			break;
		case G_FILLRECT:
			if (toScreen) {
				gfx->words.w0 = ScaleFillCornerWord(gfx->words.w0, size);
				gfx->words.w1 = ScaleRectWord(gfx->words.w1, size);
			}
			break;
		case G_TEXRECT:
		case G_TEXRECTFLIP:
			if (toScreen && ((end - gfx) >= 3)) {
				gfx->words.w0 = ScaleRectWord(gfx->words.w0, size);
				gfx->words.w1 = ScaleRectWord(gfx->words.w1, size);
				// Scale the texture steps down so the texture keeps its size on screen.
				steps = gfx[2].words.w1;
				gfx[2].words.w1 = ((u32)(u16)((s16)(steps >> 16) * 320 / size->width) << 16) |
								  (u16)((s16)steps * 240 / size->height);
				gfx += 2;
			}
			break;
		}
	}
}

// Whether a 320x240 frame in EXPANSION_FRAMEBUFFER_C is on screen or on its way there.
static s32 IsThirdFramebufferShown(void) {
	void *third = (void *)EXPANSION_FRAMEBUFFER_C;

	return FramebufferMode(third) == 0 &&
		   (osViGetCurrentFramebuffer() == third || osViGetNextFramebuffer() == third ||
			D_8006A940[0].unk88 == third || D_8006A940[1].unk88 == third);
}

// Graphics thread, before a frame's task is submitted: record the mode it renders in and, in a hi-res mode, rewrite
// its lists for the larger images.
void PrepareFrameForSubmit(void *framebuffer) {
	s32 mode = hiresMode;
	s32 slot = FramebufferSlot(framebuffer);
	u32 depthImage;

	if (slot < 0) {
		return;
	}
	framebufferModes[slot] = mode;
	if (mode != 0) {
		depthImage = IsThirdFramebufferShown() ? HIRES_COLOR_C : HIRES_DEPTH;
		ScaleViewportToHires(currentViewport, &hiresSizes[mode - 1]);
		ScaleDisplayListToHires(((BhGfxBuffer *)D_8005BB20)->displayList, displayListCursor, mode, depthImage);
		ScaleDisplayListToHires((Gfx *)(D_8005BB20 + 0xE380), D_8005BB30, mode, depthImage);
	}
}

// CPU copies of a framebuffer (CopyFramebuffer). A copy to another framebuffer copies the whole hi-res image;
// a copy anywhere else (the Z-buffer, for transitions) is sampled down to 320x240. Returns 0 when the source is
// a retail 320x240 frame.
s32 CopyHiresFramebuffer(void *from, void *to) {
	const HiresSize *size;
	u16 *src;
	u16 (*dst)[320];
	s32 x;
	s32 y;

	if (FramebufferMode(from) == 0) {
		return 0;
	}
	size = &hiresSizes[FramebufferMode(from) - 1];
	// The RDP wrote these pixels: read them uncached so stale cache lines can't hide them.
	src = UNCACHED_IMAGE(hiresColorImages[FramebufferSlot(from)]);
	if (FramebufferSlot(to) >= 0) {
		bcopy(src, hiresColorImages[FramebufferSlot(to)], size->width * size->height * sizeof(u16));
	} else {
		dst = to;
		for (y = 0; y < 240; y++) {
			for (x = 0; x < 320; x++) {
				dst[y][x] = src[HIRES_Y(y, size->height) * size->width + HIRES_X(x, size->width)];
			}
		}
	}
	osWritebackDCacheAll();
	return 1;
}

// Cut a hi-res framebuffer into rows of ten 32x32 tiles, sampled down to the retail layout (title logo and
// menu backgrounds). Returns 0 when the source is a retail 320x240 frame.
s32 TileHiresFramebuffer(void *from, u16 (*tiles)[32][32], s32 rows) {
	const HiresSize *size;
	u16 *src;
	s32 tileX;
	s32 tileY;
	s32 x;
	s32 y;
	s32 srcY;

	if (FramebufferMode(from) == 0) {
		return 0;
	}
	size = &hiresSizes[FramebufferMode(from) - 1];
	src = UNCACHED_IMAGE(hiresColorImages[FramebufferSlot(from)]);
	for (tileY = 0; tileY < rows; tileY++) {
		for (tileX = 0; tileX < 10; tileX++) {
			for (y = 0; y < 32; y++) {
				srcY = HIRES_Y(tileY * 32 + y, size->height);
				for (x = 0; x < 32; x++) {
					tiles[tileY * 10 + tileX][y][x] = (srcY < size->height) ?
						src[srcY * size->width + HIRES_X(tileX * 32 + x, size->width)] : 0;
				}
			}
		}
	}
	return 1;
}

/*
 * What the VI shows while the screen is blanked (__osViSwapContext). It repeats one line, but its filters also read
 * the lines around that one. The hi-res modes have a wider picture, after the second hi-res color image.
 */
#define BLACK_PICTURE_LINES 5
#define HIRES_BLACK_PICTURE 0x807B0000
#define HIRES_BLACK_PICTURE_BYTES (BLACK_PICTURE_LINES * 640 * sizeof(u16))
typedef char HiresBlackPictureFits[(HIRES_COLOR_B + HIRES_MAX_BYTES <= HIRES_BLACK_PICTURE &&
									HIRES_BLACK_PICTURE + HIRES_BLACK_PICTURE_BYTES <= 0x80800000) ? 1 : -1];
static u64 blackPicture[BLACK_PICTURE_LINES][320 / 4]; /* u64 for the alignment that VI_ORIGIN_REG needs */

u32 GetBlackPictureOrigin(u32 width) {
	return width > 320 ? K0_TO_PHYS(HIRES_BLACK_PICTURE) + 640 * sizeof(u16) : K0_TO_PHYS(blackPicture[1]);
}

// Boot: the Expansion Pak isn't cleared by BootGame, so blank the framebuffers there before first use.
void ClearHiresFramebuffers(void) {
	s32 slot;

	bzero(UNCACHED_IMAGE(blackPicture), sizeof(blackPicture));
	if (IsHiresAvailable()) {
		bzero(UNCACHED_IMAGE(HIRES_BLACK_PICTURE), HIRES_BLACK_PICTURE_BYTES);
		for (slot = 0; slot < ARRAY_COUNT(expansionFramebuffers); slot++) {
			bzero(UNCACHED_IMAGE(hiresColorImages[slot]), HIRES_MAX_BYTES);
			bzero(UNCACHED_IMAGE(expansionFramebuffers[slot]), 320 * 240 * sizeof(u16));
		}
	}
}

#ifdef SC64_PROFILE
#include "core/sc64_profile.h"
#endif
