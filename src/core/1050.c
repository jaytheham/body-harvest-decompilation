#include <ultra64.h>
#include "common.h"
#include "core/linker_symbols.h"
#include "core/rsp_data.h"
#include "core/trig_tables.h"
#include "core/world_tables.h"
#include "libultra/vimgr.h"
#include "linker/rom_assets.h"
#include "core/53F0.h"
#include "core/12C80.h"
#include "core/FD80.h"
#include "core/1050.h"

/*
 * The boot entry is handwritten assembly (entry.s) assembled into this unit rather than into an object of its own:
 * IDO's .align 5 padding is object-relative, and the epilogue of func_80000ED4_1AD4 only lands at ROM 0x1C20 when
 * this object starts at 0x1000 (see ExampleFixes/scheduler-stack-guards-and-translation-unit-alignment.md).
 */
#ifndef __clang__
#pragma GLOBAL_ASM("src/core/entry.s")
/* CacheCreateLines (declared in src/core/1050.h). */
#pragma GLOBAL_ASM("src/core/cachelines.s")
#endif

#define AUDIO_CMD_BUFFER_SIZE 0x8000 /* each of audioCmdBuffers, allocated in func_80000450_1050 */
/* End of the command buffer alAudioFrame is filling, NULL otherwise. Initialised, so it is
 * in .data: core .bss before audioCmdBuffers is not cleared at boot. */
void *audioCmdLimit = NULL;

/* Shared graphics state (ROM 0x31D20 - 0x31EF0) */

Mtx D_80031120_31D20 = { {
	{ 0x00010000, 0x00000000, 0x00000001, 0x00000000 },
	{ 0x00000000, 0x00010000, 0x00000000, 0x00000001 },
	{ 0x00000000, 0x00000000, 0x00000000, 0x00000000 },
	{ 0x00000000, 0x00000000, 0x00000000, 0x00000000 },
} };

Mtx D_80031160 = { {
	{ 0x00000000, 0x00000000, 0x00000000, 0x00000000 },
	{ 0x00000000, 0x00000000, 0x00000000, 0x00000001 },
	{ 0x40000000, 0x00000000, 0x00004000, 0x00000000 },
	{ 0x00000000, 0x40000000, 0x00000000, 0x00000000 },
} };

Unk800311A0 D_800311A0 = { 0x40, 0x40, 0x40 };

Gfx D_800311A8[] = {
	gsDPPipeSync(),
	gsSPClearGeometryMode(G_ZBUFFER),
	gsDPSetRenderMode(G_RM_OPA_SURF, G_RM_OPA_SURF2),
	gsDPPipeSync(),
	gsSPEndDisplayList(),
};

Gfx D_800311D0[] = {
	gsDPPipeSync(),
	gsSPSetGeometryMode(G_ZBUFFER),
	gsDPSetRenderMode(G_RM_AA_ZB_OPA_SURF, G_RM_AA_ZB_OPA_SURF2),
	gsDPSetDepthImage(&zBufferPhysical),
	gsDPPipeSync(),
	gsSPEndDisplayList(),
};

Gfx D_80031200[] = {
	gsDPPipeSync(),
	gsDPSetCombineMode(G_CC_MODULATEI, G_CC_PASS2),
	gsSPSetGeometryMode(G_FOG),
	gsDPSetCycleType(G_CYC_2CYCLE),
	gsDPSetRenderMode(G_RM_FOG_SHADE_A, G_RM_AA_ZB_OPA_SURF2),
	gsSPEndDisplayList(),
};

Gfx D_80031230[] = {
	gsDPPipeSync(),
	gsDPSetCombineMode(G_CC_SHADE, G_CC_SHADE),
	gsSPClearGeometryMode(G_FOG),
	gsDPSetCycleType(G_CYC_1CYCLE),
	gsDPSetRenderMode(G_RM_AA_ZB_OPA_SURF, G_RM_AA_ZB_OPA_SURF2),
	gsSPEndDisplayList(),
};

Gfx D_80031260[18] = {
	gsDPPipeSync(),
	gsDPSetCombineMode(G_CC_SHADE, G_CC_SHADE),
	gsDPSetCycleType(G_CYC_1CYCLE),
	gsDPSetTextureLOD(G_TL_TILE),
	gsDPSetTextureLUT(G_TT_NONE),
	gsDPSetTextureDetail(G_TD_CLAMP),
	gsDPSetTexturePersp(G_TP_NONE),
	gsDPSetTextureFilter(G_TF_BILERP),
	gsDPSetTextureConvert(G_TC_FILT),
	gsDPSetCombineKey(G_CK_NONE),
	gsDPSetAlphaCompare(G_AC_NONE),
	gsDPSetRenderMode(G_RM_OPA_SURF, G_RM_OPA_SURF2),
	gsDPNoOp(),
	gsDPSetColorDither(G_CD_DISABLE),
	gsDPPipelineMode(G_PM_NPRIMITIVE),
	gsDPPipeSync(),
	gsSPEndDisplayList(),
};

u32 D_800312F0_31EF0 = 0;
s32 D_800312F4_31EF4 = 0;
u32 D_800312F8_31EF8 = 0;
u32 D_800312FC_31EFC = 0;
u32 D_80031300_31F00 = 0;
s32 D_80031304 = 1;
s32 D_80031308_31F08 = 0;
s32 D_8003130C_31F0C = 0;

SaveSummary D_80031310_31F10[5] = {
	{"JOHN W", 0, 0, 500000, 4, 0, 0},
	{"STACEY", 0, 0, 400000, 8, 0, 0},
	{"ALAN D", 0, 0, 300000, 12, 0, 0},
	{"ADAM F", 0, 0, 200000, 16, 0, 0},
	{"RIK  R", 0, 0, 100000, 20, 0, 0},
};
s32 D_80031374_31F74[20] = {0, 0, 0, 1, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 0}; // Mod: [0x12] flamethrower ammo saved >> 3 (up to 1016)
s32 D_800313C4_31FC4 = 0;
s16 D_800313C8 = 0;
s32 D_800313CC = 0;

#define AUDIO_CHUNK_SAMPLES 160
#define AUDIO_LEAD_SAMPLES 0x120 /* 9 ms */
#define COUNTS_PER_AUDIO_SAMPLE (46875000 / 32000)

extern volatile u32 lastRetraceCount; /* sched.c */

void func_80000450_1050(ALSynConfig *arg0, s32 arg1)
{
	s32 s2;
	f32 var_f0;
	f32 one;
	ALLink *temp;
	D_80042DA8.unk0 = 0;
	arg0->dmaproc = (void *)func_80000CD4_18D4;
	arg0->outputRate = osAiSetFrequency(0x7D00);
	one = 1.0f;
	var_f0 = D_80031B58_32758 == 0
		? (arg0->outputRate * one) / 60.0f
		: (arg0->outputRate * one) / 50.0f;

	audioBufferCursor = var_f0;
	if (((u32)audioBufferCursor) < var_f0)
	{
		audioBufferCursor++;
	}
	/* The shortest and longest buffers (see GetAudioBufferLength). They must be clearly shorter and longer than a field:
	 * on PAL four chunks are as long as one, give or take a sample, and the sound that is ready would slowly pile up. */
	D_800431A4 = 3 * AUDIO_CHUNK_SAMPLES;
	D_800431AC = audioBufferCursor / AUDIO_CHUNK_SAMPLES * AUDIO_CHUNK_SAMPLES + AUDIO_CHUNK_SAMPLES;
	alInit(&D_8003FD58, arg0);
	D_80042DB8[0].unk4 = 0;
	D_80042DB8[0].unk0 = 0;

	for (s2 = 0; s2 < 0x31; s2++)
	{
		temp = (ALLink *)&D_80042DB8[s2];
		alLink((ALLink *)&D_80042DCC[s2], temp);
		D_80042DB8[s2].unk10 = alHeapDBAlloc(0, 0, arg0->heap, 1, 0x400);
	}

	D_80042DB8[s2].unk10 = alHeapDBAlloc(0, 0, arg0->heap, 1, 0x400);

	for (s2 = 0; s2 < 2; s2++)
	{
		audioCmdBuffers[s2] = alHeapDBAlloc(0, 0, arg0->heap, 1, 0x8000);
	}

	for (s2 = 0; s2 < 3; s2++)
	{
		audioCmdBuffers[s2 + 2] = (Acmd *)alHeapDBAlloc(0, 0, arg0->heap, 1, 0x90);
		((BhAudioTask *)audioCmdBuffers[s2 + 2])->unk70 = 2;
		((BhAudioTask *)audioCmdBuffers[s2 + 2])->unk74 = (BhAudioTask *)audioCmdBuffers[s2 + 2];
		((BhAudioTask *)audioCmdBuffers[s2 + 2])->outBuf = alHeapDBAlloc(0, 0, arg0->heap, 1, D_800431AC * 4);
	}

	osCreateMesgQueue(&audioTaskDoneMesgQueue, audioTaskDoneMesgBuffer, 8);
	osCreateMesgQueue(&audioSchedulerMesgQueue, audioSchedulerMesgBuffer, 8);
	osCreateThread(&audioThread, 5, (void (*)(void *))func_80000730_1330, NULL, &D_80042DA8, arg1);
	osStartThread(&audioThread);
}

void func_80000730_1330(s32 arg0) {
	BhAudioBuf *lastInfo;
	u32 done;
	OSMesg message;
	u32 dmaCount;
	OSScClient client;
	f32 requestCount;

	done = 0;
	lastInfo = 0;
	osScAddClient(&scheduler, &client, &audioSchedulerMesgQueue);
	while (done == 0) {
		osRecvMesg(&audioSchedulerMesgQueue, &message, OS_MESG_BLOCK);
		switch (((OSScMsg *)message)->type) {
		case OS_SC_RETRACE_MSG:
			if ((u32)&D_800431A0 * 0) {}
			if (func_8000091C_151C(D_8003FB28[D_800431A0 % 3], lastInfo) != 0) {
				osRecvMesg(&audioTaskDoneMesgQueue, &message, OS_MESG_BLOCK);
				func_80000AD4_16D4(((BhAudioMsg *)message)->audioBuf);
				lastInfo = ((BhAudioMsg *)message)->audioBuf;
			}
			dmaCount = D_800312FC_31EFC;
			if (dmaCount == 0) {
				D_800431B4 = 0.0f;
			} else {
				requestCount = (f32)dmaCount;
				D_800431B4 = (f32)(((f64)(requestCount - (f32)D_80031300_31F00) * 100.0) / (f64)requestCount);
			}
			D_800312FC_31EFC = 0;
			D_80031300_31F00 = 0;
			break;
		case OS_SC_PRE_NMI_MSG:
			break;
		case 10:
			done = 1;
			break;
		}
	}
	alClose(&D_8003FD58);
}

/*
 * How many samples to make this field. The synthesizer works in chunks of up to 160 samples (AL_MAX_RSP_SAMPLES), and
 * a chunk of any length costs the CPU about the same. A field is 534 samples on NTSC and 641 on PAL, which left a
 * short chunk at the end of each. Make whole chunks only, as few as keep at least AUDIO_LEAD_SAMPLES ready at the
 * retrace after next, when this buffer is due.
 *
 * ready is the sound left to play, the last field's buffer included. This runs from 0 to several ms after the retrace,
 * depending on when the RSP got to the last audio task, so count from the retrace. Otherwise a late call makes too
 * much sound, and when the next call is early the buffer before is still waiting to play. The AI only holds two, so
 * osAiSetNextBuffer then drops the new one, which sounds like a chirp. Counted from the retrace, 288 to 448 samples
 * are ready, always less than the shortest buffer.
 */
static s32 GetAudioBufferLength(s32 ready) {
	s32 late = (osGetCount() - lastRetraceCount) / COUNTS_PER_AUDIO_SAMPLE;
	s32 samples = AUDIO_LEAD_SAMPLES + 2 * audioBufferCursor - ready - late;

	samples = (samples + AUDIO_CHUNK_SAMPLES - 1) / AUDIO_CHUNK_SAMPLES * AUDIO_CHUNK_SAMPLES;
	if (samples < D_800431A4) {
		return D_800431A4;
	}
	return samples > D_800431AC ? D_800431AC : samples;
}

s32 func_8000091C_151C(BhAudioTask *arg0, BhAudioBuf *arg1) {
	s32 sp3C;
	s32 sp38;
	s32 sp34;
	s32 ready;
	Acmd *temp_v1;

	func_80000D0C_190C();
	sp3C = osVirtualToPhysical(arg0->outBuf);
	/* Read this first: if nothing is playing, the new buffer starts at once and would count twice. */
	ready = osAiGetLength() >> 2;
	if (arg1 != NULL) {
		osAiSetNextBuffer(arg1->buf, arg1->numFrames * 4);
		ready += arg1->numFrames;
	}
	arg0->outLen = GetAudioBufferLength(ready);
	audioCmdLimit = (u8 *)audioCmdBuffers[D_800312F4_31EF4] + AUDIO_CMD_BUFFER_SIZE;
	temp_v1 = alAudioFrame(audioCmdBuffers[D_800312F4_31EF4], &sp34, (s16 *)sp3C, arg0->outLen);
	audioCmdLimit = NULL;
	if (sp34 == 0) {
		return 0;
	}
	arg0->task.next = NULL;
	arg0->task.msgQ = &audioTaskDoneMesgQueue;
	arg0->task.msg = (OSMesg)((u8 *)arg0 + 0x70);
	arg0->task.flags = 2;
	arg0->task.list.t.data_ptr = (u64 *)audioCmdBuffers[D_800312F4_31EF4];
	arg0->task.list.t.data_size = (u32)(((s32)temp_v1 - (s32)audioCmdBuffers[D_800312F4_31EF4]) >> 3) * 8;
	arg0->task.list.t.type = M_AUDTASK;
	arg0->task.list.t.ucode_boot = (u64 *)rspbootTextStart;
	arg0->task.list.t.ucode_boot_size = (u32)((u8 *)D_8002DEE0_2EAE0 - (u8 *)rspbootTextStart);
	arg0->task.list.t.flags = 0;
	arg0->task.list.t.ucode = (u64 *)D_8002F310_2FF10;
	arg0->task.list.t.ucode_data = (u64 *)D_8003F060_3FC60;
	arg0->task.list.t.ucode_data_size = 0x800;
	arg0->task.list.t.yield_data_ptr = NULL;
	arg0->task.list.t.yield_data_size = 0;
	osSendMesg(osScGetCmdQ(&scheduler), (OSMesg)&arg0->task, OS_MESG_BLOCK);
	D_800312F4_31EF4 ^= 1;
	return 1;
}

void func_80000AD4_16D4(BhAudioBuf *arg0)
{
	int new_var;
	u32 ret = osAiGetLength();
	new_var = 0;
	if (((ret >> 2) == 0) && (D_80031304 == 0))
	{
		D_80031304 = new_var;
	}
}

void* (*func_80000CD4_18D4(Unk80042DA8** arg0))(void) {
	if (D_80042DA8.unk0 == 0) {
		D_80042DA8.unk4 = 0;
		D_80042DA8.unk8 = &D_80042DB8;
		D_80042DA8.unk0 = 1U;
	}
	*arg0 = &D_80042DA8;
	return (void* (*)(void))&func_80000B14_1714;
}

void func_80000D0C_190C(void)
{
	u32 var_s0;
	OSMesg sp40;
	Unk80042DB8 *var_s0_2;
	Unk80042DB8 *temp_v0;
	var_s0 = 0;
	if (D_800312F0_31EF0 != 0)
	{
		do
		{
			osRecvMesg(&audioDmaMesgQueue, &sp40, OS_MESG_NOBLOCK);
			var_s0 += 1;
		}
		while (var_s0 < ((u32) D_800312F0_31EF0));
	}
	var_s0_2 = D_80042DA8.unk4;
	if (var_s0_2 != NULL)
	{
		do
		{
			temp_v0 = var_s0_2->unk0;
			if (((u32) (var_s0_2->unkC + 1)) < ((u32) D_800431A0))
			{
				if (var_s0_2 == D_80042DA8.unk4)
				{
					D_80042DA8.unk4 = var_s0_2->unk0;
				}
					alUnlink((ALLink *) var_s0_2);
				if (D_80042DA8.unk8 != NULL)
				{
					alLink((ALLink *) var_s0_2, (ALLink *) D_80042DA8.unk8);
				}
				else
				{
					D_80042DA8.unk8 = var_s0_2;
					var_s0_2->unk0 = NULL;
					var_s0_2->unk4 = NULL;
				}
			}
			var_s0_2 = temp_v0;
		}
		while (temp_v0 != NULL);
	}
	if (((u32) D_800312F8_31EF8) < D_800312F0_31EF0)
	{
		D_800312F8_31EF8 = D_800312F0_31EF0;
	}
	D_800312F0_31EF0 = 0;
	D_800431A0 += 1;
}

void checkForRumblePak(void) {
	if (osMotorInit(&motorMesgQueue, &D_80047610, 0) != 0) {
		return;
	}

	D_80047678 = 1;
	QueueRumbleStop(0);
	D_800313CC = 0;
	D_8004767C = 0;
	D_80047680 = 0;
	D_80047688 = 0;
	D_8004768C = 0;
	D_80047690 = 0;
	D_80047698 = gameplayMode;
}

void func_80000ED4_1AD4(void) {
	s32 pad0;
	Unk80047578 *sp58;
	OSPfs *pfs;
	s16 cmd;
	s32 idx;

	while (1) {
		osRecvMesg(&rumbleCommandMesgQueue, (OSMesg *)&sp58, OS_MESG_BLOCK);
		if (D_80047678 == 1) {
			func_8000FF40_10B40();
			cmd = sp58->unk0;
			idx = sp58->unk4;
			switch (cmd) {
			case 1:
				if (osMotorStart(&(&D_80047610)[idx]) != 0) {
					D_80047678 = 0;
				}
				break;
			case 0:
				if (osMotorStop(&(&D_80047610)[idx]) != 0) {
					D_80047678 = 0;
				}
				break;
			case 2:
				pfs = &(&D_80047610)[idx];
				if (osMotorInit(&motorMesgQueue, pfs, 0) == 0) {
					D_80047678 = 1;
				}
				osMotorStop(pfs);
			}
			func_8000FF88_10B88();
		}
	}
}

void func_80001050_1C50(s32 arg0) {
	D_80047578.unk4 = arg0;
	D_80047578.unk0 = 1;
	osSendMesg(&rumbleCommandMesgQueue, &D_80047578, 1);
}

// US func_8000108C_1C8C (src: GUESS, high)
// EU func_8000108C_1C8C
void QueueRumbleStop(s32 arg0) {
	D_80047578.unk4 = arg0;
	D_80047578.unk0 = 0;
	osSendMesg(&rumbleCommandMesgQueue, &D_80047578, 1);
}

void func_800010C4_1CC4(s32 arg0) {
	D_80047694 = 0;
	D_80047578.unk4 = arg0;
	D_80047578.unk0 = 2;
	osSendMesg(&rumbleCommandMesgQueue, &D_80047578, 1);
}

// US func_80001108_1D08 (src: GUESS, medium)
// EU func_80001108_1D08
void StopRumbleOnReset(void) {
	osMotorInit(&motorMesgQueue, &D_80047610, 0);
	osMotorStop(&D_80047610);
}

void func_80001144_1D44(u8 arg0, u8 arg1, u8 arg2) {
	if (showDemoText != 1) {
		D_80047680 = arg0 * 0x10;
		D_80047684 = arg2;
		D_80047688 = arg1;
	}
}

void func_80001190_1D90(void) {
	f32 temp_f0;
	s32 mode;
	s32 temp_t6;

	if ((mode = gameplayMode) != D_80047698) {
		func_800010C4_1CC4(0);
		D_80047698 = gameplayMode;
	}

	if ((gameplayMode == GAMEPLAY_MODE_NORMAL) || (gameplayMode == GAMEPLAY_MODE_LEVEL_START_CUTSCENE) || (gameplayMode == GAMEPLAY_MODE_UNKB)) {
		if (D_80047678 == 1) {
			D_800313CC = D_8004767C;
			if (D_8004768C >= 0x2711) {
				temp_f0 = 10000.0f / D_8004768C;
				D_800313CC = D_800313CC * (temp_f0 * temp_f0 * temp_f0);
				D_800313CC /= 2;
			}
			if (D_800313CC >= 0x100) {
				func_80001050_1C50(0);
			} else {
				QueueRumbleStop(0);
			}
			if (D_8004767C >= 0x100) {
				D_8004767C -= 0x100;
			} else {
				temp_t6 = D_80047680 >> 4;
				D_8004767C += (temp_t6 * temp_t6 * temp_t6) / 512;
			}
			if (D_80047688 > 0) {
				D_80047688 -= 1;
			} else if (D_80047684 < D_80047680) {
				D_80047680 -= D_80047684;
			} else {
				D_80047680 = D_80047684 = 0;
			}
			D_8004768C += 1;
			if (D_8004767C >= 0x100) {
				D_80047690 = 0;
				return;
			}
			if ((D_80047690 = D_80047690 + 1) >= 0x321) {
				D_8004768C = 0;
			}
		} else {
			D_80047694 = D_80047694 + 1;
			if (D_80047694 == 0x9C4) {
				checkForRumblePak();
				D_80047694 = 0;
			}
		}
	} else {
		QueueRumbleStop(0);
	}
}

void osViExtendVStart(s32 arg0) {
	__additional_scanline = arg0;
}

void func_80001424_2024(void) {
	OSContStatus contStatus[4];
	u8 bitpattern;

	D_800476A2 = 1;
	__osActiveQueue2 = 1;
	D_800475D0.button = 0x9000;
	osCreateMesgQueue(&rumbleCommandMesgQueue, &rumbleCommandMesgBuffer, 1);
	osCreateThread(&rumbleThread, 0xA, (void (*)(void *))func_80000ED4_1AD4, 0, &D_80047578, 0xF);
	osStartThread(&rumbleThread);
	osCreateMesgQueue(&motorMesgQueue, &D_800433A4, 1);
	osSetEventMesg(5, &motorMesgQueue, D_800433A0);
	osContInit(&motorMesgQueue, &bitpattern, contStatus);
	D_80047584 = 1;
#if !defined(SC64_PROFILE) || !defined(SC64_PC_INPUT)
	if (contStatus[0].errno == 8) {
		D_80047584 = 0;
	}
#endif
	D_80047608 = osEepromProbe(&motorMesgQueue);
	D_800476A0 = 0;
	osContSetCh(2);
	guess_restoreSavedData();
	osSendMesg(&controllerInitDoneMesgQueue, 0, 0);
	D_800475E8 = 0;
	D_800475EC = 1;
	D_800475F0 = 0;
	D_800475F4 = 0;
	D_80047694 = 0;
	D_80047678 = 0;
	if ((bitpattern & 1) && (contStatus[0].type & 4) && (contStatus[0].status & 1)) {
		checkForRumblePak();
	}
}

void func_800015B4_21B4(s32 arg0, s32 arg1) {
	s32 temp_at;
	s32 temp_t3;
	u16 var_a3;
	u16 var_v1;
	u8 temp_t1;
	u16 var_a2;
	u8* temp_v0;

	saveFileBuffer[arg0] = 0x1C;
	var_v1 = (arg0 + 4);
	var_a2 = 0;
	for (var_a3 = 0; var_a3 < arg1; var_a3++) {
		var_a2 += saveFileBuffer[var_v1++];
	}
	saveFileBuffer[arg0 + 2] = var_a2 & 0xFFFF;
	saveFileBuffer[arg0 + 3] = (var_a2) >> 8;
}

s32 validateSaveVersionAndChecksum(s32 arg0, s32 arg1)
{
	u16 stored_checksum;
	u16 computed_checksum;
	u16 i;

	if (saveFileBuffer[arg0] != 0x1C)
	{
		return 0;
	}
	stored_checksum = saveFileBuffer[arg0 + 2] + (saveFileBuffer[arg0 + 3] << 8);
	arg0 += 4;
	computed_checksum = 0;
	for (i = 0; i < arg1; i++)
	{
		computed_checksum += saveFileBuffer[arg0];
		arg0++;
	}
	if (stored_checksum != computed_checksum)
	{
		return 0;
	}
	return 1;
}

// US func_800016D8_22D8 (src: GUESS, medium)
// EU func_800016D8_22D8
void WriteHighScoresToSaveBuffer(void) {
	u16 i;
	u16 j, writeIdx;

	D_800431C8 = languageIndex;
	writeIdx = 9;
	for (i = 0; i < 5; i++) {
		for (j = 0; j < 6; j++) {
			saveFileBuffer[writeIdx++] = D_80047FB8[i].name[j];
		}

		saveFileBuffer[writeIdx++] = (D_80047FB8[i].score) & 0xFF;
		saveFileBuffer[writeIdx++] = (D_80047FB8[i].score >> 8) & 0xFF;
		saveFileBuffer[writeIdx++] = (D_80047FB8[i].score >> 16) & 0xFF;
		saveFileBuffer[writeIdx++] = (D_80047FB8[i].score >> 24) & 0xFF;
		saveFileBuffer[writeIdx++] = (D_80047FB8[i].humansKilled) & 0xFF;
		saveFileBuffer[writeIdx++] = (D_80047FB8[i].secondsTaken) & 0xFF;
		saveFileBuffer[writeIdx++] = (D_80047FB8[i].secondsTaken >> 8) & 0xFF;
		saveFileBuffer[writeIdx++] = (D_80047FB8[i].secondsTaken >> 16) & 0xFF;
		
	}
	func_800015B4_21B4(4, 0x47);
}

// US func_80001830_2430 (src: GUESS, medium)
// EU func_80001830_2430
void WriteDefaultHighScoresToSaveBuffer(void) {
	u16 i;
	u16 j, writeIdx;

	D_800431C8 = (u8)-1;
	writeIdx = 9;
	for (i = 0; i < 5; i++) {
		for (j = 0; j < 6; j++) {
			saveFileBuffer[writeIdx++] = D_80031310_31F10[i].name[j];
		}

		saveFileBuffer[writeIdx++] = (D_80031310_31F10[i].score) & 0xFF;
		saveFileBuffer[writeIdx++] = (D_80031310_31F10[i].score >> 8) & 0xFF;
		saveFileBuffer[writeIdx++] = (D_80031310_31F10[i].score >> 16) & 0xFF;
		saveFileBuffer[writeIdx++] = (D_80031310_31F10[i].score >> 24) & 0xFF;
		saveFileBuffer[writeIdx++] = (D_80031310_31F10[i].humansKilled) & 0xFF;
		saveFileBuffer[writeIdx++] = (D_80031310_31F10[i].secondsTaken) & 0xFF;
		saveFileBuffer[writeIdx++] = (D_80031310_31F10[i].secondsTaken >> 8) & 0xFF;
		saveFileBuffer[writeIdx++] = (D_80031310_31F10[i].secondsTaken >> 16) & 0xFF;
	}
	func_800015B4_21B4(4, 0x47);
}

void func_80001984_2584(void) {
    s32 i;
    s32 j;
    s32 offset;

    while (1) {
    if (validateSaveVersionAndChecksum(4, 0x47) != 0) {
    languageIndex = D_800431C8;
    offset = 9;
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 6; j++) {
            D_80047FB8[i].name[j] = saveFileBuffer[offset++];
        }
        D_80047FB8[i].score = saveFileBuffer[offset++];
        D_80047FB8[i].score += saveFileBuffer[offset++] << 8;
        D_80047FB8[i].score += saveFileBuffer[offset++] << 16;
        D_80047FB8[i].score += saveFileBuffer[offset++] << 24;
        D_80047FB8[i].humansKilled = saveFileBuffer[offset++];
        D_80047FB8[i].secondsTaken = saveFileBuffer[offset++];
        D_80047FB8[i].secondsTaken += saveFileBuffer[offset++] << 8;
        D_80047FB8[i].pad[0] = 0;
        D_80047FB8[i].secondsTaken += saveFileBuffer[offset++] << 16;
    }
    return;
    } else {
        WriteDefaultHighScoresToSaveBuffer();
    }
    }
}

void guess_prepareToSaveGame(s32 arg0) {
	s32 offset;
	u32 i;
	s32 stride;

	stride = arg0 * 0x7A;
	offset = stride + 0x53;
	for (i = 0; i < 6U; i++) {
		saveFileBuffer[offset++] = D_80052A98[i].score & 0xFF;
		saveFileBuffer[offset++] = (D_80052A98[i].score >> 8) & 0xFF;
		saveFileBuffer[offset++] = (D_80052A98[i].score >> 16) & 0xFF;
		saveFileBuffer[offset++] = (D_80052A98[i].score >> 24) & 0xFF;
		offset += 1;
		saveFileBuffer[offset - 1] = D_80052A98[i].humansKilled;
		saveFileBuffer[offset++] = D_80052A98[i].secondsElapsed & 0xFF;
		saveFileBuffer[offset++] = (D_80052A98[i].secondsElapsed >> 8) & 0xFF;
		saveFileBuffer[offset++] = (D_80052A98[i].secondsElapsed >> 16) & 0xFF;
	}
	saveFileBuffer[offset++] = (u8)((levelsCompleted * 0x10) | currentLevel);
	saveFileBuffer[offset++] = warpPointNumber & 0xFF;
	saveFileBuffer[offset] = gameState;
	saveFileBuffer[offset + 1] = ((u32)gameState >> 8) & 0xFF;
	saveFileBuffer[offset + 2] = ((u32)gameState >> 0x10) & 0xFF;
	saveFileBuffer[offset + 3] = ((u32)gameState >> 0x18) & 0xFF;
	offset += 4;
	for (i = 0; i < 6; i++) {
		saveFileBuffer[offset++] = D_80047FA8[i];
	}
	for (i = 0; (s32)i < 7; i++) {
		saveFileBuffer[offset++] = weaponSlots[i];
	}
	{
		u64 flags1;
		flags1 = D_8004DC48.unk0;
		saveFileBuffer[offset++] = flags1 & 0xFF;
		saveFileBuffer[offset++] = (flags1 >> 8) & 0xFF;
		saveFileBuffer[offset++] = (flags1 >> 0x10) & 0xFF;
		saveFileBuffer[offset++] = (flags1 >> 0x18) & 0xFF;
		saveFileBuffer[offset++] = (flags1 >> 0x20) & 0xFF;
		saveFileBuffer[offset++] = (flags1 >> 0x28) & 0xFF;
		saveFileBuffer[offset++] = (flags1 >> 0x30) & 0xFF;
		saveFileBuffer[offset++] = (flags1 >> 0x38) & 0xFF;
	}
	saveFileBuffer[offset++] = (((D_8004DC5C << 4) & 0xFF) + D_8004DC5E);
	saveFileBuffer[offset++] = alienArtefacts & 0xFF;
	saveFileBuffer[offset++] = (alienArtefacts >> 8) & 0xFF;
	saveFileBuffer[offset++] = D_80048028 & 0xFF;
	saveFileBuffer[offset++] = (D_80048028 >> 8) & 0xFF;
	saveFileBuffer[offset++] = D_8004DC50.flags & 0xFF;
	saveFileBuffer[offset++] = (D_8004DC50.flags >> 8) & 0xFF;
	saveFileBuffer[offset++] = (D_8004DC50.flags >> 0x10) & 0xFF;
	saveFileBuffer[offset++] = (D_8004DC50.flags >> 0x18) & 0xFF;
	saveFileBuffer[offset++] = (D_8004DC50.flags >> 0x20) & 0xFF;
	saveFileBuffer[offset++] = (D_8004DC50.flags >> 0x28) & 0xFF;
	saveFileBuffer[offset++] = (D_8004DC50.flags >> 0x30) & 0xFF;
	saveFileBuffer[offset++] = (D_8004DC50.flags >> 0x38) & 0xFF;
	if (D_80052A90 == 0) {
		D_80052A90 = 1;
	}
	saveFileBuffer[offset] = D_80052A90 & 0xFF;
	saveFileBuffer[offset + 1] = (D_80052A90 >> 8) & 0xFF;
	saveFileBuffer[offset + 2] = (D_80052A90 >> 0x10) & 0xFF;
	saveFileBuffer[offset + 3] = (D_80052A90 >> 0x18) & 0xFF;
	saveFileBuffer[offset + 4] = (s8)beaconsDeployed;
	offset += 5;
	offset += 4;
	saveFileBuffer[offset - 4] = missionCompleteSet & 0xFF;
	saveFileBuffer[offset - 3] = ((u32)missionCompleteSet >> 8) & 0xFF;
	saveFileBuffer[offset - 2] = ((u32)missionCompleteSet >> 0x10) & 0xFF;
	saveFileBuffer[offset - 1] = ((u32)missionCompleteSet >> 0x18) & 0xFF;
	offset += 4;
	saveFileBuffer[offset - 4] = missionFailSet & 0xFF;
	saveFileBuffer[offset - 3] = ((u32)missionFailSet >> 8) & 0xFF;
	saveFileBuffer[offset - 2] = ((u32)missionFailSet >> 0x10) & 0xFF;
	saveFileBuffer[offset - 1] = ((u32)missionFailSet >> 0x18) & 0xFF;
	for (i = 0; (s32)i < 7; i++) {
		saveFileBuffer[offset++] = (s8)(aAmmunition[weaponSlots[i]] >> D_80031374_31F74[weaponSlots[i]]);
	}
	saveFileBuffer[offset++] = currentObjective;
	saveFileBuffer[offset++] = gameInfoFlags;
	saveFileBuffer[offset++] = aAmmunition[14];
	saveFileBuffer[offset++] = aAmmunition[16];
	saveFileBuffer[offset++] = aAmmunition[17];
	saveFileBuffer[offset++] = aAmmunition[15];
	// Mod: the last weapon slot and its ammo, in bytes that the original leaves unused
	saveFileBuffer[offset++] = weaponSlots[SAVED_WEAPON_SLOT_COUNT];
	saveFileBuffer[offset] = aAmmunition[weaponSlots[SAVED_WEAPON_SLOT_COUNT]] >> D_80031374_31F74[weaponSlots[SAVED_WEAPON_SLOT_COUNT]];
	func_800015B4_21B4(stride + 0x4F, 0x76);
}

void func_800020E0_2CE0(s32 arg0, s32 arg1) {
    s32 src;
    s32 dst;
    s32 i;

    src = arg0 * 0x7A + 0x53;
    dst = arg1 * 0x7A + 0x53;
    for (i = 0; i < 0x76; i++) {
        saveFileBuffer[dst++] = saveFileBuffer[src++];
    }
    func_800015B4_21B4(arg1 * 0x7A + 0x4F, 0x76);
    func_800015B4_21B4(0, 0x1B9);
    if (D_80047608 != 0) {
        osEepromLongWrite(&motorMesgQueue, 0, saveFileBuffer, 0x1BD);
    }
}

// Initialize an empty save slot and update its checksum.
void func_800021CC_2DCC(s32 arg0)
{
	s32 offset;
	s32 stride;
	s32 i;
	stride = arg0 * 0x7A;
	offset = stride + 0x53;
	for (i = 0; i < 6; i++)
	{
		saveFileBuffer[offset + 0] = 0;
		saveFileBuffer[offset + 1] = 0;
		saveFileBuffer[offset + 2] = 0;
		saveFileBuffer[offset + 3] = 0;
		saveFileBuffer[offset + 4] = 0;
		saveFileBuffer[offset + 5] = 0;
		saveFileBuffer[offset + 6] = 0;
		saveFileBuffer[offset + 7] = 0;
		offset += 8;
	}

	saveFileBuffer[offset + 0] = 1;
	saveFileBuffer[offset + 1] = 0;
	saveFileBuffer[offset + 2] = 0x7B;
	saveFileBuffer[offset + 3] = 0;
	saveFileBuffer[offset + 4] = 0;
	saveFileBuffer[offset + 5] = 0;
	saveFileBuffer[offset + 6] = 0x45;
	saveFileBuffer[offset + 7] = 0x6D;
	saveFileBuffer[offset + 8] = 0x70;
	saveFileBuffer[offset + 9] = 0x74;
	saveFileBuffer[offset + 10] = 0x79;
	saveFileBuffer[offset + 11] = 0;
	saveFileBuffer[offset + 12] = 2;
	offset += 0xD;
	for (i = 1; i < 7; i++)
	{
		saveFileBuffer[offset] = 0;
		offset++;
	}

	saveFileBuffer[offset] = 1;
	offset++;
	for (i = 1; i < 8; i++)
	{
		saveFileBuffer[offset] = 0;
		offset++;
	}

	saveFileBuffer[offset + 0] = 0;
	saveFileBuffer[offset + 1] = 0;
	saveFileBuffer[offset + 2] = 0;
	saveFileBuffer[offset + 3] = 0;
	saveFileBuffer[offset + 4] = 0;
	offset += 5;
	for (i = 0; i < 8; i++)
	{
		saveFileBuffer[offset] = 0;
		offset++;
	}

	for (i = 0; i < 4; i++)
	{
		saveFileBuffer[offset] = 0;
		offset++;
	}

	saveFileBuffer[offset] = 0;
	offset++;
	for (i = 0; i < 8; i++)
	{
		saveFileBuffer[offset] = 0;
		offset++;
		continue;
	}

	saveFileBuffer[offset + 0] = 0;
	saveFileBuffer[offset + 1] = 0;
	saveFileBuffer[offset + 2] = 0;
	saveFileBuffer[offset + 4] = 0;
	saveFileBuffer[offset + 5] = 0;
	saveFileBuffer[offset + 6] = 0;
	saveFileBuffer[offset + 3] = 0;
	saveFileBuffer[offset + 7] = 0;
	saveFileBuffer[offset + 8] = 0;
	saveFileBuffer[offset + 9] = 0;
	saveFileBuffer[offset + 10] = 0;
	saveFileBuffer[offset + 11] = 0;
	offset += 0xC;
	saveFileBuffer[offset] = 0;
	saveFileBuffer[offset + 1] = 0; // Mod: the last weapon slot and its ammo
	saveFileBuffer[offset + 2] = 0;
	i = stride;
	func_800015B4_21B4(i + 0x4F, 0x76);
}

void guess_loadSavedGame(s32 arg0) {
	s32 pad[4];
	u64 flags;
	s32 saveSlot;
	s32 src;
	u32 i;
	s32 j;
	u32 k;
	u8 *weapon;

	saveSlot = arg0 * 0x7A + 0x4F;
	if (validateSaveVersionAndChecksum(saveSlot, 0x76) != 0) {
		src = saveSlot + 4;
		j = 0;
		do {
			D_80052A98[j].score = saveFileBuffer[src++];
			D_80052A98[j].score += saveFileBuffer[src++] << 8;
			D_80052A98[j].score += saveFileBuffer[src++] << 16;
			D_80052A98[j].score += saveFileBuffer[src++] << 24;
			D_80052A98[j].humansKilled = saveFileBuffer[src++];
			D_80052A98[j].secondsElapsed = saveFileBuffer[src++];
			D_80052A98[j].secondsElapsed += saveFileBuffer[src++] << 8;
			D_80052A98[j].secondsElapsed += saveFileBuffer[src++] << 16;
			j++;
		} while (&D_80052A98[j] < &D_80052A98[6]);
		{
			s32 b;

			b = saveFileBuffer[src];
			currentLevel = b & 0xF;
			levelsCompleted = (s32)b >> 4;
			src++;
		}
		warpPointNumber = saveFileBuffer[src++] & 0xF;
		gameState = 0;
		i = 0;
		do {
			gameState += saveFileBuffer[src++] << (s32)i;
			i += 8;
			continue;
		} while ((s32)i < 0x20);
		if (languageIndex == 2) {
			gameState &= ~2;
		}
		SetSfxVolumeLevel((s16)(((u32)gameState & 0x60) >> 5));
		SetMusicVolumeLevel((s16)(((u32)gameState & 0x18) >> 3));
		for (i = 0; &D_80047FA8[i] < &D_80047FA8[6]; i++) {
			D_80047FA8[i] = saveFileBuffer[src++];
		}
		D_80047FAE = 0;
		for (weapon = weaponSlots; weapon < &weaponSlots[7]; weapon++) {
			*weapon = saveFileBuffer[src++];
		}
		flags = 0;
		i = 0;
		do {
			flags += (u64)saveFileBuffer[src++] << (s32)i;
			i += 8;
		} while ((s32)i < 64);
		D_8004DC48.unk0 = flags;
		if ((u32)&D_8004DC48 * 0) {}
		{
			s32 b;

			b = saveFileBuffer[src];
			D_8004DC5C = (s8)((s32)b >> 4);
			D_8004DC5E = b & 0xF;
		}
		alienArtefacts = saveFileBuffer[src + (1)];
		alienArtefacts += (u16)(saveFileBuffer[src + (2)] << 8);
		src += 3;
		D_80048028 = saveFileBuffer[src + (0)];
		D_80048028 += (u16)(saveFileBuffer[src + (1)] << 8);
		src += 2;
		D_8004DC50.flags = 0;
		for (i = 0; (s32)i < 64; i += 8) {
			D_8004DC50.flags += (u64)saveFileBuffer[src++] << (s32)i;
		}
		D_80052A90 = 0;
		i = 0;
		do {
			D_80052A90 += saveFileBuffer[src++] << (s32)i;
			i += 8;
		} while ((s32)i < 0x20);
		beaconsDeployed = saveFileBuffer[src++];
		if (beaconsDeployed < warpPointNumber) {
			beaconsDeployed = warpPointNumber;
		}
		currentShieldWallIndex = D_8003E000_3EC00[currentLevel-1][beaconsDeployed].unk4;
		missionCompleteSet = 0;
		i = 0;
		do {
			missionCompleteSet += saveFileBuffer[src++] << (s32)i;
			i += 8;
		} while ((s32)i < 0x20);
		D_8004D150 = 0;
		missionFailSet = 0;
		i = 0;
		do {
			missionFailSet += saveFileBuffer[src++] << (s32)i;
			i += 8;
			continue;
		} while ((s32)i < 0x20);
		/* Keep this setup on one line for IDO instruction scheduling. */
        weapon = weaponSlots; k = 0; if ((u32)weapon * 0) {} if ((u32)weapon * 0) {} i = 0; j = 0; for (; k != 7; k++, i++, j++) {
			aAmmunition[weaponSlots[i]] = saveFileBuffer[src++] << D_80031374_31F74[weaponSlots[i]];
		}
		currentObjective = saveFileBuffer[src++];
		gameInfoFlags = saveFileBuffer[src++];
		aAmmunition[14] = saveFileBuffer[src++];
		aAmmunition[16] = saveFileBuffer[src++];
		aAmmunition[17] = saveFileBuffer[src++];
		aAmmunition[15] = saveFileBuffer[src++];
		// Mod: the last weapon slot and its ammo; an empty slot in saves made before it was added
		weaponSlots[SAVED_WEAPON_SLOT_COUNT] = saveFileBuffer[src++];
		if (weaponSlots[SAVED_WEAPON_SLOT_COUNT] > MOD_FLAMETHROWER_ITEM) {
			weaponSlots[SAVED_WEAPON_SLOT_COUNT] = 0;
		}
		aAmmunition[weaponSlots[SAVED_WEAPON_SLOT_COUNT]] = saveFileBuffer[src] << D_80031374_31F74[weaponSlots[SAVED_WEAPON_SLOT_COUNT]];
	} else {
		func_800021CC_2DCC(arg0);
		guess_loadSavedGame(arg0);
		D_80052A90 = 0;
	}
	currentSaveFileIndex = arg0;
}

// US func_80002A88_3688 (src: GUESS, high)
// EU func_80002A88_3688
s32 GetSaveFileLevel(s32 arg0) {
	return *(&D_80043243 + (arg0 * 0x7A)) & 0xF;
}

void getSaveFileName(s32 arg0, u8 *arg1)
{
	u8* sd = (u8*)&saveFileBuffer;
	s32 index;
	s32 temp_v0 = (arg0 * 0x7A) + 0x89;
	for (index =  0; index < 6; index++){
	  arg1[index] = temp_v0[sd + index];
	}
	arg1[6] = 0;
}

// AI - Sum the six area scores stored as little-endian bytes in a save slot.
// US func_80002B20_3720 (src: GUESS, high)
// EU func_80002B20_3720
s32 GetSaveFileTotalScore(s32 arg0) {
	s32 idx;
	s32 total;
	s32 stride;
	s32 offset;
	u8 *base;

	idx = 0;
	total = 0;
	stride = arg0 * 0x7A;
	base = saveFileBuffer;
	for (; idx < 6; idx++) {
		offset = stride;
		offset += idx * 8;
		total += base[offset + 0x53];
		total += base[offset + 0x54] << 8;
		total += base[offset + 0x55] << 16;
		total += base[offset + 0x56] << 24;
	}
	return total;
}

void func_80002CA4_38A4(void) {
	WriteHighScoresToSaveBuffer();
	guess_prepareToSaveGame(currentSaveFileIndex);
	func_800015B4_21B4(0, 0x1B9);
	if (D_80047608 != 0) {
		osEepromLongWrite(&motorMesgQueue, 0, &saveFileBuffer, 0x1BD);
	}
}

void guess_saveHighScores(void) {
	WriteHighScoresToSaveBuffer();
	func_800015B4_21B4(0, 0x1B9);
	if (D_80047608 != 0) {
		osEepromLongWrite(&motorMesgQueue, 0, &saveFileBuffer, 0x1BD);
	}
}

void func_80002D58_3958(void) {
	func_800021CC_2DCC(currentSaveFileIndex);
	func_800015B4_21B4(0, 0x1B9);
	if (D_80047608 != 0) {
		osEepromLongWrite(&motorMesgQueue, 0, &saveFileBuffer, 0x1BD);
	}
}

/*
 * Global pause-menu display and controller options, shared by all save slots.
 * The original settings fit in EEPROM byte 0x005. The 3x and adaptive modifiers
 * and the hi-res size use byte 0x001, which is outside the global checksum (see docs/save-format.md).
 */
#define SAVE_EXTRA_DISPLAY_SETTINGS_OFFSET 0x001

u16 displaySettings = 0;
s32 displaySettingsSavePending = 0;

// Game thread: flip a DISPLAY_SETTING_* bit, apply it and queue the EEPROM write on the controller thread.
void ToggleDisplaySetting(s32 bit) {
	displaySettings ^= bit;
	ApplyDisplaySettings();
	displaySettingsSavePending = 1;
}

// 1x, 2x, 3x, then adaptive, which starts from the 3x that was set before it.
void CycleTerrainDistance(void) {
	static const u16 settings[TERRAIN_DISTANCE_SETTING_COUNT] = {
		0,
		DISPLAY_SETTING_TERRAIN_2X,
		DISPLAY_SETTING_TERRAIN_2X | DISPLAY_SETTING_TERRAIN_3X,
		DISPLAY_SETTING_TERRAIN_2X | DISPLAY_SETTING_TERRAIN_ADAPTIVE,
	};

	displaySettings = (displaySettings & ~(DISPLAY_SETTING_TERRAIN_2X | DISPLAY_SETTING_TERRAIN_3X |
	                                       DISPLAY_SETTING_TERRAIN_ADAPTIVE)) |
	                  settings[(GetTerrainDistanceSetting() + 1) % TERRAIN_DISTANCE_SETTING_COUNT];
	ApplyDisplaySettings();
	displaySettingsSavePending = 1;
}

// Curve codes 1-3 are above linear; codes 4-6 are below linear. Zero is the default straight line.
void SetStickInputCurve(s32 adjustment) {
	u8 curveCode;

	if (adjustment > 3) {
		adjustment = 3;
	} else if (adjustment < -3) {
		adjustment = -3;
	}

	if (adjustment > 0) {
		curveCode = adjustment;
	} else if (adjustment < 0) {
		curveCode = -adjustment + 3;
	} else {
		curveCode = 0;
	}

	displaySettings = (displaySettings & ~DISPLAY_SETTING_STICK_CURVE_MASK) | (curveCode << 5);
	displaySettingsSavePending = 1;
}

s32 GetStickInputCurve(void) {
	u8 curveCode = (displaySettings & DISPLAY_SETTING_STICK_CURVE_MASK) >> 5;

	if (curveCode == 0) {
		return 0;
	}
	if (curveCode <= 3) {
		return curveCode;
	}
	if (curveCode > 6) {
		return 0;
	}
	return -(curveCode - 3);
}

/*
 * Original N64 sticks top out around +/-80, so the curve only bends magnitudes inside that radius and
 * leaves anything further out unchanged. 0 and the original full deflection map to themselves, so the
 * usable range stays the same; sticks that reach further keep their extra travel as a straight line.
 * Within the radius the output is m + m(R - m)k / 3R: k = +3 is 2m - m^2/R, k = -3 is m^2/R.
 */
#define STICK_CURVE_RADIUS 80.0f

static f32 CurveStickMagnitude(f32 magnitude, s32 adjustment) {
	if (magnitude >= STICK_CURVE_RADIUS) {
		return magnitude;
	}
	return magnitude + magnitude * (STICK_CURVE_RADIUS - magnitude) * adjustment / (3.0f * STICK_CURVE_RADIUS);
}

static s8 RoundStickAxis(f32 value) {
	return (value < 0.0f) ? (s32)(value - 0.5f) : (s32)(value + 0.5f);
}

/* One axis on its own: what the curve does to a stick pushed straight along an axis (the menu graph). */
s16 ApplyStickInputCurve(s16 value) {
	s32 adjustment = GetStickInputCurve();
	s32 magnitude;

	if (adjustment == 0 || value == 0) {
		return value;
	}
	magnitude = (value < 0) ? -value : value;
	magnitude = (s32)(CurveStickMagnitude(magnitude, adjustment) + 0.5f);
	return (value < 0) ? -magnitude : magnitude;
}

/* Curves the stick's distance from center and keeps its direction, so diagonals aren't pulled toward the axes. */
void ApplyStickInputCurveToPad(OSContPad *pad) {
	s32 adjustment = GetStickInputCurve();
	f32 x = pad->stick_x;
	f32 y = pad->stick_y;
	f32 magnitude;
	f32 scale;

	if (adjustment == 0) {
		return;
	}
	magnitude = sqrtf(x * x + y * y);
	if (magnitude == 0.0f || magnitude >= STICK_CURVE_RADIUS) {
		return;
	}
	scale = CurveStickMagnitude(magnitude, adjustment) / magnitude;
	pad->stick_x = RoundStickAxis(x * scale);
	pad->stick_y = RoundStickAxis(y * scale);
}

// Game thread, after guess_restoreSavedData has validated (or wiped) the buffer.
void LoadDisplaySettings(void) {
	displaySettings = saveFileBuffer[SAVE_DISPLAY_SETTINGS_OFFSET] & DISPLAY_SETTINGS_MASK;
	displaySettings |= UnpackExtraDisplaySettings(saveFileBuffer[SAVE_EXTRA_DISPLAY_SETTINGS_OFFSET]);
	ApplyDisplaySettings();
}

// Controller thread: both settings bytes and the checksum are in EEPROM block 0.
static void SaveDisplaySettings(void) {
	u16 settings = displaySettings; /* Take one snapshot of both settings bytes. */
	u16 checksum = saveFileBuffer[2] + (saveFileBuffer[3] << 8);

	checksum += (u8)settings - saveFileBuffer[SAVE_DISPLAY_SETTINGS_OFFSET];
	saveFileBuffer[SAVE_DISPLAY_SETTINGS_OFFSET] = (u8)settings;
	saveFileBuffer[SAVE_EXTRA_DISPLAY_SETTINGS_OFFSET] = PackExtraDisplaySettings(settings);
	saveFileBuffer[2] = checksum & 0xFF;
	saveFileBuffer[3] = checksum >> 8;
	if (D_80047608 != 0) {
		osEepromLongWrite(&motorMesgQueue, 0, saveFileBuffer, EEPROM_BLOCK_SIZE);
	}
}

void guess_deleteSavedData(void)
{
	u8 *var_v0;
	short new_var;
	u8 *var_v1;
	do {
		var_v0 = &saveFileBuffer; new_var = 0; var_v1 = &D_8004337D;
		do { var_v0++; *(var_v0 - 1) = new_var; } while (((u32) var_v0) < ((u32) var_v1));
		/* Display options survive a wipe. */
		saveFileBuffer[SAVE_DISPLAY_SETTINGS_OFFSET] = (u8)displaySettings;
		saveFileBuffer[SAVE_EXTRA_DISPLAY_SETTINGS_OFFSET] = PackExtraDisplaySettings(displaySettings);
		WriteDefaultHighScoresToSaveBuffer();
		func_800021CC_2DCC(new_var);
		func_800021CC_2DCC(1);
		func_800021CC_2DCC(2);
	} while (0);
	func_800015B4_21B4(new_var, 0x1B9);
	if (D_80047608 != new_var) {
		osEepromLongWrite(&motorMesgQueue, new_var, &saveFileBuffer, 0x1BD);
	}
}

void guess_restoreSavedData(void) {
	if (D_80047608 != 0) {
		osEepromLongRead(&motorMesgQueue, 0, &saveFileBuffer, 0x1BD);
	}
	if (validateSaveVersionAndChecksum(0, 0x1B9) == 0) {
		guess_deleteSavedData();
	}
}

#if defined(SC64_PROFILE) && defined(SC64_PC_INPUT)
extern s32 sc64ReadPcPad(OSContPad *pad);

void func_80002ED4_3AD4(void) {
	osContGetReadData(&D_800475B8);
	sc64ReadPcPad(&D_800475B8[0]);
}
#else
void func_80002ED4_3AD4(void) { osContGetReadData(&D_800475B8); }
#endif

#define CONTROLLER_READ_TICKS ((u32)OS_USEC_TO_CYCLES(5000))
#define CONTROLLER_RUMBLE_TICKS ((u32)OS_USEC_TO_CYCLES(1300))

// Background controller/EEPROM thread: polls input and services pending requests.
void func_80002EF8_3AF8(void *arg0)
{
  OSMesg message;
  OSMesgQueue pollQueue;
  OSMesg pollMessage;
  OSTimer pollTimer;
  u32 lastReadStart;
  u32 lastRumbleStep;
  u32 now;
  u32 elapsed;
  s32 paced = 0;

  osCreateMesgQueue(&pollQueue, &pollMessage, 1);
  func_80001424_2024();
  func_8000FF40_10B40();
  lastReadStart = lastRumbleStep = osGetCount();
  osContStartReadData(&motorMesgQueue);
  while (1)
  {
	osRecvMesg(&motorMesgQueue, &message, OS_MESG_BLOCK);
	func_80002ED4_3AD4();
	func_8000FF88_10B88();
	now = osGetCount();
	if (paced && D_80047678 != 1) {
		/* Keep accessory detection close to the original polling cadence. */
		if (now - lastRumbleStep > CONTROLLER_RUMBLE_TICKS * 16) {
			lastRumbleStep = now - CONTROLLER_RUMBLE_TICKS * 16;
		}
		while (now - lastRumbleStep >= CONTROLLER_RUMBLE_TICKS) {
			lastRumbleStep += CONTROLLER_RUMBLE_TICKS;
			func_80001190_1D90();
			if (D_80047678 == 1) {
				break;
			}
		}
	} else {
		lastRumbleStep = now;
		func_80001190_1D90();
	}
	func_800035D8_41D8(0xA);
	switch (D_800476A0)
	{
	  case 1:
		if (__osActiveQueue2)
		  {
			func_80002CA4_38A4();
		  }
		D_800476A0 = 0;
		break;

	  case 6:
		if (__osActiveQueue2)
		  {
			guess_saveHighScores();
		  }
		D_800476A0 = 0;
		break;

	  case 3:
		func_80002D58_3958();
		D_800476A0 = 0;
		break;

	  case 4:
		guess_deleteSavedData();
		func_80001984_2584();
		D_800476A0 = 0;
		break;

	  case 5:
		func_800020E0_2CE0(D_80047F88, D_80047F8C);
		D_800476A0 = 0;
		break;
	}

	if (displaySettingsSavePending) {
		displaySettingsSavePending = 0;
		SaveDisplaySettings();
	}

	/* Use the fast poll loop with a Rumble Pak and during other gameplay modes. */
	paced = D_80047678 != 1 && D_80052ACA == NORMAL_GAMEPLAY &&
		gameplayMode == GAMEPLAY_MODE_NORMAL;
	elapsed = osGetCount() - lastReadStart;
	if (paced && elapsed < CONTROLLER_READ_TICKS) {
		osSetTimer(&pollTimer, CONTROLLER_READ_TICKS - elapsed, 0, &pollQueue, NULL);
		osRecvMesg(&pollQueue, NULL, OS_MESG_BLOCK);
	}
	func_8000FF40_10B40();
	lastReadStart = osGetCount();
	osContStartReadData(&motorMesgQueue);
  }
}

// demo controller playback system
void func_80003064_3C64(void)
{
	s32 direction;
	s32 controller;
	s32 playbackWord;

	if (D_800313C8 == 1)
	{
		D_800313C8 = 0;
	}
	if (D_800313C8 == 2)
	{
		D_800313C8 &= 0xFFFD;
		D_800313C8 |= 0xC;
		D_800313C4_31FC4 = 0;
		D_800476B0 = 0;
		D_800476A8 = 0;
		D_800476AC = 0;
		D_800476A4 = 0;
		D_800475F8 = D_800475FC = D_80047600 = D_80047604 = 0;
	}
	controller = 4;
	if (controller)
	{
		while (controller--)
		{
			D_800475A0[controller] = currentControllerStates[controller];
			if (!(D_800313C8 & 8))
			{
				if (D_800476A2)
				{
					currentControllerStates[controller] = D_800475B8[controller];
					ApplyStickInputCurveToPad(&currentControllerStates[controller]);
				}
				else
				{
					currentControllerStates[controller].button = 0;
					currentControllerStates[controller].stick_x = 0;
					currentControllerStates[controller].stick_y = 0;
				}
			}
			previousControllerButtonStates[controller] = controllerButtonStates[controller];
			controllerButtonStates[controller] = currentControllerStates[controller].button;
		}
	}
	if (D_800475F0)
	{
		if (D_800475F4)
		{
			D_800475F4--;
		}
		else
		{
			D_800475F0 = 0;
		}
	}
	direction = (currentControllerStates[0].stick_x < 0) ? -1 : 1;
	if (((D_800475A0[0].stick_x < 0) ? -1 : 1) != direction)
	{
		D_800475F0 = (D_800475F0 + D_800475F4) + 1;
		D_800475F4 = 8;
	}
	if (D_800313C8)
	{
		if (D_800313C8 & 8)
		{
			if ((D_800475B8[0].button & (BUTTON_A | BUTTON_START)) && (!(D_800475D0.button & (BUTTON_A | BUTTON_START))))
			{
				func_80006DAC_79AC(0, 1);
				D_800313C8 = 0;
			}
			D_800475D0.button = D_800475B8[0].button;
		}
		if (D_800313C8 & 8)
		{
			currentControllerStates[0].stick_x = ((D_800475F8 & 0xFF000000) >> 24);
			currentControllerStates[0].stick_y = ((D_800475F8 & 0xFF0000) >> 16);
			currentControllerStates[0].button = D_800475F8 & 0xFFFF;
			ApplyStickInputCurveToPad(&currentControllerStates[0]);

			previousControllerButtonStates[0] = controllerButtonStates[0];
			controllerButtonStates[0] = currentControllerStates[0].button;
			if (D_800475FC)
			{
				D_800475FC--;
				return;
			}
			playbackWord = ((s32 *)__additional_scanline)[D_800313C4_31FC4];
			D_800313C4_31FC4++;
			if (playbackWord == 0x7FFFFFFF)
			{
				func_80006DAC_79AC(0, 1);
				D_800313C8 = 0;
			}
			else if ((playbackWord & 0xFFFF) == 0xC00)
			{
				D_800475FC = ((playbackWord & 0xFFFF0000)) >> 16;
				D_800475FC = D_800475FC - 1;
			}
			else
			{
				D_800475F8 = playbackWord;
			}
		}
	}
}

// US func_800033D4_3FD4 (src: GUESS, medium)
// EU func_800033D4_3FD4
void ClearHeldButtons(u16 arg0, s32 controllerNum)
{
	int new_var2;
	int new_var;
	u16 *previousButtons;
	if (arg0 & controllerButtonStates[controllerNum])
	{
		previousButtons = &previousControllerButtonStates[controllerNum];
		new_var = previousButtons != previousControllerButtonStates;
		if ((*previousButtons) & arg0)
		{
			new_var = controllerNum;
			currentControllerStates[new_var].button &= ~arg0;
			new_var2 = new_var;
			if (new_var2)
			{
				return;
			}
			D_800475F8 &= ~arg0;
		}
	}
}

void func_8000345C_405C(u16 buttonMask) {
	s32 i;

	if (!(D_800313C8 & 8)) {
		for (i = 0; i < 4; i++) {
			if ((controllerButtonStates[i] & buttonMask) && (previousControllerButtonStates[i] & buttonMask)) {
				currentControllerStates[i].button &= ~buttonMask;
			}
		}
		D_800475F8 &= ~buttonMask;
	}
}

s32 isButtonNewlyPressed(s32 controllerNum, u16 buttonMask)
{
	s32 result = (currentControllerStates[controllerNum].button & buttonMask) != 0;
	if (result)
	{
		return (previousControllerButtonStates[controllerNum] & buttonMask) == 0;
	}
}

void func_800035D8_41D8(s16 arg0)
{
	s32 i;

	if (currentControllerStates[0].button & BUTTON_R) {
		return;
	}

	for (i = 0; i < ARRAY_COUNT(D_800475B8); i++) {
		if (arg0 < D_800475B8[i].stick_x) {
			D_800475B8[i].stick_x -= arg0;
		} else if (D_800475B8[i].stick_x < (-arg0)) {
			D_800475B8[i].stick_x += arg0;
		} else {
			D_800475B8[i].stick_x = 0;
		}

		if (arg0 < D_800475B8[i].stick_y) {
			D_800475B8[i].stick_y -= arg0;
		} else if (D_800475B8[i].stick_y < (-arg0)) {
			D_800475B8[i].stick_y += arg0;
		} else {
			D_800475B8[i].stick_y = 0;
		}
	}
}

s16 func_80003680_4280(f32 arg0) {
	f32 absval;

	if (-arg0 < arg0) {
		absval = arg0;
	} else {
		absval = -arg0;
	}
	if (absval > 1.0) {
		return 0;
	}
	if (arg0 < 0.0f) {
		return (s16)(-D_8003D000_3DC00[(s32)(-arg0 * 1024.0f)]);
	}
	return D_8003D000_3DC00[(s32)(arg0 * 1024.0f)];
}

s16 func_80003740_4340(f32 arg0) {
	s32 var_v1;

	var_v1 = 1;
	if (arg0 < 0.0f) {
		arg0 = -arg0;
		var_v1 = -1;
	}
	if (arg0 > 1.0f) {
		arg0 = 1.0f / arg0;
		return (s16) ((0x4000 - D_8003D800_3E400[(s32) (arg0 * 1024.0f)]) * var_v1);
	}
	if (arg0 == 1.0f) {
		return (s16) (var_v1 << 0xD);
	}
	return (s16) (D_8003D800_3E400[(s32) (arg0 * 1024.0f)] * var_v1);
}

// US func_80003824_4424
s16 Atan2s(f32 arg0, f32 arg1) {
	s32 sign;

	if (arg0 == 0.0f) {
		sign = (arg1 < 0.0f) ? -1 : 1;
		return (s16) (sign << 0xE);
	}
	sign = (arg0 < 0.0f) ? -1 : 1;
	if (sign == 1) {
		return func_80003740_4340(arg1 / arg0);
	}
	return (s16) (func_80003740_4340(arg1 / arg0) + 0x8000);
}

void setRandomSeed(s32 arg0) {
	D_800476C0 = arg0;
}

// getRandomNumber
s32 func_800038E0_44E0(void)
{
	s64 new_var;
	D_800476C0 = (D_800476C0 * 0x41C64E6D) + 0x3039;
	new_var = 0xFFFF;
	return (((u32) D_800476C0) >> 16) & new_var;
}

/* The RNG always returns 0..0xFFFF. This view keeps sample temporaries halfword-sized. */
#pragma weak func_800038E0_44E0_U16 = func_800038E0_44E0

void ZeroLargeBuffer(void *start, s32 bytes) {
	s32 head = -(s32)start & 15;
	s32 tail;

	if (head != 0) {
		bzero(start, head);
	}
	bytes -= head;
	tail = bytes & 15;
	start = (u8 *)start + head;
	CacheZeroLines(start, bytes - tail);
	if (tail != 0) {
		bzero((u8 *)start + bytes - tail, tail);
	}
}

void func_800039D0_45D0(Unk80052B40 *arg0, Unk80052B40 *arg1, Unk80052B40 *arg2, Mtx *arg3) {
	s32 cosX;
	s32 sinX;
	s32 cosZ;
	s32 sinZ;
	s32 cosY;
	s32 sinY;
	s32 sinZSinX;
	s32 cosXCosZ;
	s32 sinXCosZ;
	s32 cosXSinZ;
	s32 xx, xy, xz, yx, yy, yz, zx, zy, zz;
	s32 pair, scale, translateXY, translateZ;

	/* A zero angle uses the sine table's rounded cosine. NULL rotation
	 * uses exact identity, so it has a different fixed-point diagonal. */
	if (arg1 == NULL || (arg1->unk0 == 0 && arg1->unk2 == 0 && arg1->unk4 == 0)) {
		s32 diagonal = arg1 == NULL ? 0x10000 : 0xFFFC;
		s32 x = diagonal;
		s32 y = diagonal;
		s32 z = diagonal;
		u32 tx = 0, ty = 0, tz = 0;

		if (arg2 != NULL) {
			x = (diagonal * arg2->unk0) >> 8;
			y = (diagonal * arg2->unk2) >> 8;
			z = (diagonal * arg2->unk4) >> 8;
		}
		if (arg0 != NULL) {
			tx = (u16)arg0->unk0;
			ty = (u16)arg0->unk2;
			tz = (u16)arg0->unk4;
		}
		/* All 64 bytes of the matrix are written below; the inputs have been read. */
		CacheCreateLines(arg3, sizeof(Mtx));
		arg3->m[0][0] = x & 0xFFFF0000;
		arg3->m[0][1] = 0;
		arg3->m[0][2] = (u16)(y >> 16);
		arg3->m[0][3] = 0;
		arg3->m[1][0] = 0;
		arg3->m[1][1] = z & 0xFFFF0000;
		arg3->m[1][2] = tx << 16 | ty;
		arg3->m[1][3] = tz << 16 | 1;
		arg3->m[2][0] = (u32)x << 16;
		arg3->m[2][1] = 0;
		arg3->m[2][2] = (u16)y;
		arg3->m[2][3] = 0;
		arg3->m[3][0] = 0;
		arg3->m[3][1] = (u32)z << 16;
		arg3->m[3][2] = 0;
		arg3->m[3][3] = 0;
		return;
	}

	pair = sinsCoss(arg1->unk0);
	sinX = SINCOS_SIN(pair);
	cosX = SINCOS_COS(pair);
	pair = sinsCoss(arg1->unk4);
	sinZ = SINCOS_SIN(pair);
	cosZ = SINCOS_COS(pair);
	pair = sinsCoss(arg1->unk2);
	sinY = SINCOS_SIN(pair);
	cosY = SINCOS_COS(pair);

	sinZSinX = (sinZ * sinX) >> 15;
	cosXCosZ = (cosX * cosZ) >> 15;
	sinXCosZ = (sinX * cosZ) >> 15;
	cosXSinZ = (cosX * sinZ) >> 15;
	xx = ((cosX * cosY) >> 15) * 2;
	xy = sinY * 2;
	xz = ((-sinX * cosY) >> 15) * 2;
	yx = (sinZSinX - ((cosXCosZ * sinY) >> 15)) * 2;
	yy = ((cosZ * cosY) >> 15) * 2;
	yz = (cosXSinZ + ((sinXCosZ * sinY) >> 15)) * 2;
	zx = (sinXCosZ + ((cosXSinZ * sinY) >> 15)) * 2;
	zy = ((-sinZ * cosY) >> 15) * 2;
	zz = (cosXCosZ - ((sinZSinX * sinY) >> 15)) * 2;

	if (arg2 != NULL) {
		scale = arg2->unk0;
		xx = (xx * scale) >> 8;
		xy = (xy * scale) >> 8;
		xz = (xz * scale) >> 8;
		scale = arg2->unk2;
		yx = (yx * scale) >> 8;
		yy = (yy * scale) >> 8;
		yz = (yz * scale) >> 8;
		scale = arg2->unk4;
		zx = (zx * scale) >> 8;
		zy = (zy * scale) >> 8;
		zz = (zz * scale) >> 8;
	}
	translateXY = 0;
	translateZ = 0;
	if (arg0 != NULL) {
		translateXY = (arg0->unk0 << 16) | (u16)arg0->unk2;
		translateZ = arg0->unk4 << 16;
	}

	/* All 64 bytes of the matrix are written below; the inputs have been read. Whole parts first, then fractions. */
	CacheCreateLines(arg3, sizeof(Mtx));
	arg3->m[0][0] = (xx & 0xFFFF0000) | ((u32)xy >> 16);
	arg3->m[0][1] = xz & 0xFFFF0000;
	arg3->m[0][2] = (yx & 0xFFFF0000) | ((u32)yy >> 16);
	arg3->m[0][3] = yz & 0xFFFF0000;
	arg3->m[1][0] = (zx & 0xFFFF0000) | ((u32)zy >> 16);
	arg3->m[1][1] = zz & 0xFFFF0000;
	arg3->m[1][2] = translateXY;
	arg3->m[1][3] = translateZ | 1;
	arg3->m[2][0] = (xx << 16) | (xy & 0xFFFF);
	arg3->m[2][1] = xz << 16;
	arg3->m[2][2] = (yx << 16) | (yy & 0xFFFF);
	arg3->m[2][3] = yz << 16;
	arg3->m[3][0] = (zx << 16) | (zy & 0xFFFF);
	arg3->m[3][1] = zz << 16;
	arg3->m[3][2] = 0;
	arg3->m[3][3] = 0;
}

void func_80004214_4E14(s16 arg0, s32 arg1) {
	Unk80052B40 v;
	v.unk0 = arg0;
	v.unk2 = arg0;
	v.unk4 = arg0;
	func_800039D0_45D0(0, 0, &v, arg1);
}

s32 func_80004254_4E54(f32 arg0, s32 arg1, s32 *arg2, s32 *arg3) {
	s32 exponent;
	s32 mantissa;
	u32 frac;
	s32 temp;
	s32 i;

	exponent = ((u32)(*(s32 *)&arg0 << 1) >> 24) - 0x7F;
	mantissa = *(s32 *)&arg0 & 0x7FFFFF;
	*arg3 = 0;

	if (exponent == 0x80) {
		if (mantissa == 0) {
			return 0;
		}
	} else if (exponent == -0x7F) {
		if (mantissa == 0) {
			frac = 0;
		} else {
			frac = (s32)mantissa >> 30;
		}
		*arg2 = 0;
	} else {
		temp = mantissa + 0x800000;
		*arg2 = temp >> (0x17 - exponent);
		if (exponent > 0) {
			frac = (u32)mantissa << exponent;
		} else {
			frac = (u32)(temp >> -exponent);
		}
	}

    for (i = 0; i < arg1; i++) {
        frac &= 0x7FFFFF;
        frac *= 10;
        *arg3 *= 10U;
        *arg3 += (frac >> 23) % 10;
    }
    return 1;
}

s32 func_80004498_5098(f32 arg0)
{
	int new_var;
	new_var = (((*((u32 *)(&arg0))) << 1) >> 0x18) - 0x7F;
	if (new_var == 0x80)
	{
		if (((*((u32 *)(&arg0))) << 9) == 0)
		{
			return 0;
		}
	}
	return 1;
}

/* osVirtualToPhysical() without the call: the sample buffers are in KSEG0, where it
 * returns K0_TO_PHYS(). Any other address still goes through it. */
#define AUDIO_DMA_PHYSICAL(ptr) (IS_KSEG0(ptr) ? (u32)K0_TO_PHYS(ptr) : osVirtualToPhysical(ptr))

/* The ADPCM loader in load.c calls this for every voice chunk. It sits here so that the two do not
 * share instruction cache indexes; check that again if the code before either of them changes size. */
s32 func_80000B14_1714(s32 addr, s32 len, void *state) {
	u8 *buffer;
	Unk80042DB8 *dmaBuffer;
	Unk80042DB8 *firstBuffer;
	u32 offset;
	s32 bufferEnd;
	Unk80042DB8 *previous;

	previous = NULL;
	firstBuffer = D_80042DA8.unk4;
	D_800312FC_31EFC += 1;
	dmaBuffer = firstBuffer;
	if (dmaBuffer != NULL) {
		do {
			bufferEnd = dmaBuffer->unk8 + 0x400;
			if (addr < dmaBuffer->unk8) {
				break;
			}
			previous = dmaBuffer;
			if (bufferEnd >= addr + len) {
				dmaBuffer->unkC = D_800431A0;
				return AUDIO_DMA_PHYSICAL(&dmaBuffer->unk10[addr - dmaBuffer->unk8]);
			}
			dmaBuffer = dmaBuffer->unk0;
		} while (dmaBuffer != NULL);
	}
	dmaBuffer = D_80042DA8.unk8;
	if (dmaBuffer == NULL) {
		return osVirtualToPhysical(firstBuffer);
	}
	D_80042DA8.unk8 = dmaBuffer->unk0;
	alUnlink((ALLink *)dmaBuffer);
	if (previous != NULL) {
		alLink((ALLink *)dmaBuffer, (ALLink *)previous);
	} else {
		firstBuffer = D_80042DA8.unk4;
		if (firstBuffer != NULL) {
			D_80042DA8.unk4 = dmaBuffer;
			dmaBuffer->unk0 = firstBuffer;
			dmaBuffer->unk4 = NULL;
			firstBuffer->unk4 = dmaBuffer;
		} else {
			D_80042DA8.unk4 = dmaBuffer;
			dmaBuffer->unk0 = NULL;
			dmaBuffer->unk4 = NULL;
		}
	}
	offset = addr & 1;
	addr = addr - offset;
	dmaBuffer->unk8 = addr;
	dmaBuffer->unkC = D_800431A0;
	osPiStartDma(&D_8006A330[D_800312F0_31EF0++], 0, 0, addr, buffer = dmaBuffer->unk10, 0x400, &audioDmaMesgQueue);
	D_80031300_31F00 += 1;
	addr = AUDIO_DMA_PHYSICAL(buffer);
	if (offset * 0) {}
	return addr + offset;
}

void func_800044D4_50D4(s16 *arg0, s32 *arg1, s16 *arg2)
{
	s32 sp64;
	s32 x;
	s32 sp5C;
	f32 sp58;
	f32 sp54;
	f32 sp50;
	f32 sp4C;
	f32 sp48;
	s16 temp_s0;
	s16 temp_s2;
	sp64 = arg2[0];
	sp5C = -arg2[1];
	temp_s2 = arg2[2];
	sp58 = arg0[0];
	temp_s0 = coss(temp_s2);
	sp54 = (-(((f32)sins(temp_s2) * (1.0 / 32768.0)) * arg0[2])) + (arg0[1] * ((f32)temp_s0 * (1.0 / 32768.0)));
	temp_s0 = sins(temp_s2);
	sp50 = (arg0[1] * ((f32)temp_s0 * (1.0 / 32768.0))) + (arg0[2] * ((f32)coss(temp_s2) * (1.0 / 32768.0)));
	temp_s0 = coss(sp5C);
	sp4C = (((f32)sins(sp5C) * (1.0 / 32768.0)) * sp54) + (sp58 * ((f32)temp_s0 * (1.0 / 32768.0)));
	temp_s0 = sins(sp5C);
	sp48 = (((f32)coss(sp5C) * (1.0 / 32768.0)) * sp54) + (-sp58 * ((f32)temp_s0 * (1.0 / 32768.0)));
	temp_s0 = coss(sp64);
	arg1[0] = (((f32)sins(sp64) * (1.0 / 32768.0)) * sp50) + (sp4C * ((f32)temp_s0 * (1.0 / 32768.0)));
	arg1[1] = sp48;
	temp_s0 = sins(sp64);
	arg1[2] = (((f32)coss(sp64) * (1.0 / 32768.0)) * sp50) + (-sp4C * ((f32)temp_s0 * (1.0 / 32768.0)));
}
