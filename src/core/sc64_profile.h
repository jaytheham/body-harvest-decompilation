#ifndef SC64_PROFILE_H
#define SC64_PROFILE_H
/*
 * SummerCart64 hardware profiling support. Included only by src/core/FD80.c, and only
 * compiled with -DSC64_PROFILE (tools/make.ps1 -Define SC64_PROFILE).
 *
 * - Frame timings stream to the PC over the SC64 USB link as text lines ("sc64deployer debug").
 * - The game answers the deployer's AUX Ping/Halt/Reboot messages, so
 *   "sc64deployer upload --reboot <rom>" restarts the console into a new build without
 *   pressing reset. The reboot reloads IPL3 from the cart like the SC64 bootloader does.
 *
 * Without an SC64 (emulators, other carts) the identifier check fails and everything is a no-op.
 * See docs/performance/summercart64.md.
 */

#define SC64_PI_REGS        0xBFFF0000 /* KSEG1 of PI 0x1FFF0000 */
#define SC64_SCR            0x00
#define SC64_DATA0          0x04
#define SC64_DATA1          0x08
#define SC64_IDENTIFIER     0x0C
#define SC64_KEY            0x10
#define SC64_IRQ            0x14
#define SC64_AUX            0x18
#define SC64_SCR_CMD_BUSY   0x80000000
#define SC64_SCR_CMD_ERROR  0x40000000
#define SC64_SCR_AUX_PENDING 0x00800000
#define SC64_IRQ_AUX_CLEAR  0x10000000
#define SC64_BUFFER         0x1FFE0000 /* 8 KiB data buffer, PI address */
#define SC64_ID_SCV2        0x53437632 /* "SCv2" */

#define SC64_AUX_PING       0xFF000000
#define SC64_AUX_HALT       0xFF000001
#define SC64_AUX_REBOOT     0xFF000002

#define SC64_REG(off)       (*(vu32 *)(SC64_PI_REGS + (off)))
#define SC64_IO(addr)       (*(vu32 *)((addr) | 0xA0000000)) /* rcp.h registers are physical */

#define SC64_FLUSH_FRAMES   16
#ifdef SC64_TRACE_SIMULATION
#define SC64_PROFILE_VERSION "6"
#define SC64_TEXT_SIZE      3968
#define SC64_FRAME_LINE_SIZE 238
u32 sc64SimulationStages[6];
#elif defined(SC64_TRACE_CPU_SPLIT)
#define SC64_PROFILE_VERSION "4"
#define SC64_TEXT_SIZE      3008
#define SC64_FRAME_LINE_SIZE 175
#else
#define SC64_PROFILE_VERSION "3"
#define SC64_TEXT_SIZE      2560 /* 16 lines of 147 bytes, with room for metadata */
#define SC64_FRAME_LINE_SIZE 147
#endif
#ifdef SC64_TRACE_CPU_SPLIT
u32 sc64TerrainCpuTicks;
u32 sc64SceneCpuTicks;
u32 sc64SimulationCpuTicks;
#endif

extern OSIntMask __osDisableInt(void);
extern void __osRestoreInt(OSIntMask);
extern volatile u32 sc64RspGraphicsTicks;
extern volatile u32 sc64RspAudioTicks;
extern volatile u32 sc64GpuTicks;

static s32 sc64State; /* 0 = not probed, 1 = present, -1 = absent */
static OSMesgQueue sc64DmaQueue;
static OSMesg sc64DmaMesg;
static OSIoMesg sc64IoMesg;
static u64 sc64Text[SC64_TEXT_SIZE / 8]; /* u64 for the 8-byte alignment PI DMA needs */
static u32 sc64TextLen;
static u32 sc64FrameCount;
static u32 sc64FramesBuffered;
static u32 sc64LastFrameStart;
static u32 sc64Dropped;
static void *sc64DisplayedFramebuffer;
static u32 sc64PreviousSwapField;
static volatile u32 sc64ViFields;
static volatile u32 sc64PresentedFrames;
static volatile u32 sc64LateFrames;
#ifdef BOOT_TO_DEMO
/* DEMO_WINDOW markers bracket 600 normal-gameplay frames. With DEMO_ALIEN_STRESS the window starts
 * once the multiplied alien wave has arrived (it lands around gameplay frame 620). */
#ifdef DEMO_ALIEN_STRESS
#define SC64_DEMO_WINDOW_START 651
#else
#define SC64_DEMO_WINDOW_START 31
#endif
static s32 sc64DemoSettingsRecorded;
static u32 sc64DemoGameplayFrame;
#endif
#ifdef BOOT_TO_BOSS
/* BOSS_WINDOW markers bracket 600 boss-fight updates, counted from the first normal-mode update in
 * the boss phase. */
#ifndef SC64_BOSS_WINDOW_START
#define SC64_BOSS_WINDOW_START 100
#endif
static u32 sc64BossGameplayFrame;
#endif

/* Wait for the PI to go idle. Called with interrupts disabled. */
static void sc64PiWait(void) {
    while (SC64_IO(PI_STATUS_REG) & (PI_STATUS_DMA_BUSY | PI_STATUS_IO_BUSY)) {
    }
}

static u32 sc64Read(u32 off) {
    OSIntMask mask;
    u32 value;

    mask = __osDisableInt();
    sc64PiWait();
    value = SC64_REG(off);
    __osRestoreInt(mask);
    return value;
}

static void sc64Write(u32 off, u32 value) {
    OSIntMask mask;

    mask = __osDisableInt();
    sc64PiWait();
    SC64_REG(off) = value;
    sc64PiWait();
    __osRestoreInt(mask);
}

static s32 sc64Command(u32 cmd, u32 arg0, u32 arg1, u32 *result0) {
    u32 status;

    sc64Write(SC64_DATA0, arg0);
    sc64Write(SC64_DATA1, arg1);
    sc64Write(SC64_SCR, cmd);
    do {
        status = sc64Read(SC64_SCR);
    } while (status & SC64_SCR_CMD_BUSY);
    if (result0 != NULL) {
        *result0 = sc64Read(SC64_DATA0);
    }
    return (status & SC64_SCR_CMD_ERROR) ? -1 : 0;
}

static void sc64Append(const char *s) {
    char *text = (char *)sc64Text;

    while (*s != '\0') {
        if (sc64TextLen < SC64_TEXT_SIZE) {
            text[sc64TextLen++] = *s;
        }
        s++;
    }
}

static void sc64AppendHex(u32 value) {
    char digits[10];
    s32 i;

    for (i = 7; i >= 0; i--) {
        digits[i] = "0123456789abcdef"[value & 0xF];
        value >>= 4;
    }
    digits[8] = ' ';
    digits[9] = '\0';
    sc64Append(digits);
}

/* Send the buffered text over USB. If the previous transfer is still in flight, keep buffering. */
static void sc64Flush(void) {
    u32 status;
    u32 dmaLen;

    if (sc64State <= 0 || sc64TextLen == 0) {
        return;
    }
    if (sc64Command('U', 0, 0, &status) != 0 || (status & 0x80000000)) {
        return;
    }
    dmaLen = (sc64TextLen + 7) & ~7;
    osWritebackDCache(sc64Text, dmaLen);
    osPiStartDma(&sc64IoMesg, OS_MESG_PRI_NORMAL, OS_WRITE, SC64_BUFFER, sc64Text, dmaLen, &sc64DmaQueue);
    osRecvMesg(&sc64DmaQueue, NULL, OS_MESG_BLOCK);
    sc64Command('M', SC64_BUFFER, (1 << 24) | sc64TextLen, NULL); /* datatype 1 = text */
    sc64TextLen = 0;
}

static void sc64Init(void) {
    sc64Write(SC64_KEY, 0);
    sc64Write(SC64_KEY, 0x5F554E4C); /* "_UNL" */
    sc64Write(SC64_KEY, 0x4F434B5F); /* "OCK_" */
    if (sc64Read(SC64_IDENTIFIER) != SC64_ID_SCV2) {
        sc64State = -1;
        return;
    }
    sc64State = 1;
    osCreateMesgQueue(&sc64DmaQueue, &sc64DmaMesg, 1);
    sc64Append("SC64PROF " SC64_PROFILE_VERSION " ");
    sc64AppendHex(osTvType);
    sc64AppendHex(SC64_IO(DPC_STATUS_REG));
    sc64AppendHex(osMemSize);
    sc64Append("\n");
    sc64Flush();
}

/* IPL3 entry stub, run uncached from RSP IMEM like the SC64 bootloader's reboot code.
 * a0 = tv type, a1 = CIC seed, a2 = os version, a3 = return address IPL3 expects. */
static const u32 sc64RebootStub[] = {
    0x3C093400, /* lui   $t1, 0x3400        */
    0x40896000, /* mtc0  $t1, Status        (CU1|CU0|FR, interrupts off) */
    0x00000000, /* nop                      */
    0x00000000, /* nop                      */
    0x00009825, /* move  $s3, $zero         boot device: cart ROM */
    0x0080A025, /* move  $s4, $a0           tv type */
    0x24150001, /* li    $s5, 1             reset type: NMI (RDRAM kept) */
    0x00A0B025, /* move  $s6, $a1           CIC seed */
    0x00C0B825, /* move  $s7, $a2           version */
    0x00E0F825, /* move  $ra, $a3           */
    0x3C1DA400, /* lui   $sp, 0xA400        */
    0x37BD1FF0, /* ori   $sp, $sp, 0x1FF0   */
    0x00000825, 0x00001025, 0x00001825, 0x00002025, 0x00002825, 0x00003025, 0x00003825,
    0x00004025, 0x00004825, /* clear at, v0-v1, a0-a3, t0-t1 */
    0x240A0040, /* li    $t2, 0x40          */
    0x00006025, 0x00006825, 0x00007025, 0x00007825, 0x00008025, 0x00008825, 0x00009025,
    0x0000C025, 0x0000C825, 0x0000D025, 0x0000D825, 0x0000E025, 0x0000F025, /* clear the rest */
    0x3C0BA400, /* lui   $t3, 0xA400        */
    0x356B0040, /* ori   $t3, $t3, 0x40     */
    0x01600008, /* jr    $t3                IPL3 entry in DMEM */
    0x00000000, /* nop                      */
};

/* Stop the RCP and restart the cartridge's boot code (IPL3), which reloads the ROM. Never returns. */
static void sc64Reboot(void) {
    u32 i;
    u32 version;
    u32 returnAddr;
    void (*stub)(u32, u32, u32, u32);

    __osDisableInt();
    osWritebackDCacheAll();

    SC64_IO(SP_STATUS_REG) = SP_SET_HALT;
    while (!(SC64_IO(SP_STATUS_REG) & SP_STATUS_HALT)) {
    }
    SC64_IO(SP_STATUS_REG) = SP_CLR_SIG7 | SP_CLR_SIG6 | SP_CLR_SIG5 | SP_CLR_SIG4 | SP_CLR_SIG3 | SP_CLR_SIG2 |
                             SP_CLR_SIG1 | SP_CLR_SIG0 | SP_CLR_INTR_BREAK | SP_CLR_SSTEP | SP_CLR_INTR |
                             SP_CLR_BROKE | SP_SET_HALT;
    SC64_IO(SP_SEMAPHORE_REG) = 0;
    SC64_IO(SP_PC_REG) = 0;
    while (SC64_IO(SP_DMA_BUSY_REG)) {
    }

    sc64PiWait();
    SC64_IO(PI_STATUS_REG) = PI_STATUS_RESET | PI_STATUS_CLR_INTR;
    while ((SC64_IO(VI_CURRENT_REG) & ~1) != 0) {
    }
    SC64_IO(VI_INTR_REG) = 0x3FF;
    SC64_IO(VI_H_START_REG) = 0;
    SC64_IO(VI_CURRENT_REG) = 0;
    SC64_IO(AI_DRAM_ADDR_REG) = 0;
    SC64_IO(AI_LEN_REG) = 0;
    SC64_IO(MI_INTR_MASK_REG) = MI_INTR_MASK_CLR_SP | MI_INTR_MASK_CLR_SI | MI_INTR_MASK_CLR_AI |
                                MI_INTR_MASK_CLR_VI | MI_INTR_MASK_CLR_PI | MI_INTR_MASK_CLR_DP;
    while (SC64_IO(SP_STATUS_REG) & SP_STATUS_DMA_BUSY) {
    }
    if (SC64_IO(DPC_STATUS_REG) & DPC_STATUS_XBUS_DMEM_DMA) {
        while (SC64_IO(DPC_STATUS_REG) & DPC_STATUS_PIPE_BUSY) {
        }
    }

    for (i = 0; i < sizeof(sc64RebootStub) / sizeof(u32); i++) {
        SC64_IO(0xA4001000 + i * 4) = sc64RebootStub[i];
    }
    /* IPL3 lives at cart ROM 0x40..0xFFF and runs from DMEM 0x40. */
    for (i = 16; i < 1024; i++) {
        sc64PiWait();
        SC64_IO(0xA4000000 + i * 4) = SC64_IO(0xB0000000 + i * 4);
    }

    version = (osTvType == OS_TV_PAL) ? 6 : (osTvType == OS_TV_NTSC) ? 1 : 4;
    returnAddr = (osTvType == OS_TV_NTSC) ? 0xA4001550 : 0xA4001554;
    stub = (void (*)(u32, u32, u32, u32))0xA4001000;
    stub(osTvType, 0x3F /* CIC 6102/7101 seed */, version, returnAddr);
    for (;;) {
    }
}

#ifdef SC64_PC_INPUT
static volatile u32 sc64PadState;
static volatile u32 sc64PadTime;

s32 sc64ReadPcPad(OSContPad *pad) {
    u32 state;
    u32 mask;

    mask = __osDisableInt();
    state = sc64PadState;
    if (osGetCount() - sc64PadTime > (u32)OS_USEC_TO_CYCLES(250000)) {
        sc64PadState = state = 0;
    }
    __osRestoreInt(mask);
    if (state == 0) {
        return 0;
    }
    pad->button = state & 0xFF3F;
    pad->stick_x = ((state >> 16) & 0xFF) - 80;
    pad->stick_y = (state >> 24) - 80;
    pad->errno = 0;
    return 1;
}
#endif

/* Read and answer one pending AUX message. Returns the message, or 0 if none. */
static u32 sc64HandleAux(void) {
    u32 msg;

    if (!(sc64Read(SC64_SCR) & SC64_SCR_AUX_PENDING)) {
        return 0;
    }
    msg = sc64Read(SC64_AUX);
    sc64Write(SC64_IRQ, SC64_IRQ_AUX_CLEAR);
#ifdef SC64_PC_INPUT
    if ((msg & 0xC0) == 0xC0 && (msg >> 24) <= 160 &&
        ((msg >> 16) & 0xFF) <= 160) {
        sc64PadState = msg;
        sc64PadTime = osGetCount();
        sc64Write(SC64_AUX, msg);
    }
#endif
    if (msg == SC64_AUX_PING || msg == SC64_AUX_HALT || msg == SC64_AUX_REBOOT) {
        sc64Write(SC64_AUX, msg); /* acknowledge with the same value */
    }
    if (msg == SC64_AUX_REBOOT) {
        sc64Reboot();
    }
    return msg;
}

/* Called on every VI retrace by the graphics thread (func_8000F6B0_102B0). */
static void sc64PollRetrace(void) {
    if (sc64State == 0) {
        sc64Init();
    }
    if (sc64State <= 0) {
        return;
    }
    if (sc64HandleAux() == SC64_AUX_HALT) {
        /* Freeze the game (no thread switches) while the deployer replaces the ROM. */
        __osDisableInt();
        for (;;) {
            sc64HandleAux();
        }
    }
}

/* Called by the VI manager after applying its context, even while the game
 * scheduler is waiting for CPU preparation or a graphics task. */
void sc64ProfileViRetrace(void) {
    void *framebuffer = osViGetCurrentFramebuffer();

    sc64ViFields++;
    if (framebuffer != sc64DisplayedFramebuffer) {
        sc64PresentedFrames++;
        if (sc64PreviousSwapField && sc64ViFields - sc64PreviousSwapField > 2) {
            sc64LateFrames++;
        }
        sc64PreviousSwapField = sc64ViFields;
        sc64DisplayedFramebuffer = framebuffer;
    }
}

#ifdef SC64_TRACE_PC
/*
 * Statistical profile of the CPU on the console (tools/sc64_pc_report.py). A timer wakes the highest-priority thread
 * of the game about 2000 times per second during the benchmark window, and it counts the address that the thread it
 * interrupted was at, in 16-byte steps. The counts are then sent as "P <address> <count>" lines, "I <count>" for the
 * idle thread. They need the Expansion Pak memory of the hi-res modes.
 */
#define SC64_PC_COUNTS ((volatile u16 *)0xA0730000) /* HIRES_COLOR_B, uncached */
#define SC64_PC_START 0x80000000
#define SC64_PC_BUCKETS (0x150000 / 16)
#define SC64_PC_INTERVAL 23431 /* osGetCount ticks: 0.5 ms, and not in step with the frames */

extern OSThread *__osRunQueue;
static OSThread sc64PcThread;
static u64 sc64PcStack[64];
static OSMesgQueue sc64PcQueue;
static OSMesg sc64PcMesg;
static OSTimer sc64PcTimer;
static u32 sc64PcOther, sc64PcIdle, sc64PcSent;
static s32 sc64PcState; /* 0 = not started, 1 = counting, 2 = sending */

static void sc64PcMain(void *arg) {
    u32 bucket;

    for (;;) {
        osSetTimer(&sc64PcTimer, SC64_PC_INTERVAL, 0, &sc64PcQueue, NULL);
        osRecvMesg(&sc64PcQueue, NULL, OS_MESG_BLOCK);
        if (sc64PcState != 1) {
            osStopThread(NULL);
        }
        /* This thread preempted the one that is now first in line. */
        if (osGetThreadPri(__osRunQueue) == 0) {
            sc64PcIdle++;
            continue;
        }
        bucket = (__osRunQueue->context.pc - SC64_PC_START) / 16;
        if (bucket < SC64_PC_BUCKETS) {
            SC64_PC_COUNTS[bucket]++;
        } else {
            sc64PcOther++;
        }
    }
}

static void sc64StartPcTrace(void) {
    u32 i;

    for (i = 0; i < SC64_PC_BUCKETS; i++) {
        SC64_PC_COUNTS[i] = 0;
    }
    osCreateMesgQueue(&sc64PcQueue, &sc64PcMesg, 1);
    osCreateThread(&sc64PcThread, 20, sc64PcMain, NULL, &sc64PcStack[ARRAY_COUNT(sc64PcStack)], 140);
    sc64PcState = 1;
    osStartThread(&sc64PcThread);
}

static void sc64SendPcTrace(void) {
    if (sc64PcState == 1) {
        sc64PcState = 2;
        sc64Append("I ");
        sc64AppendHex(sc64PcIdle);
        sc64AppendHex(sc64PcOther);
        sc64Append("\n");
    }
    while (sc64PcSent < SC64_PC_BUCKETS && sc64TextLen < SC64_TEXT_SIZE - 24) {
        if (SC64_PC_COUNTS[sc64PcSent] != 0) {
            sc64Append("P ");
            sc64AppendHex(SC64_PC_START + sc64PcSent * 16);
            sc64AppendHex(SC64_PC_COUNTS[sc64PcSent]);
            sc64Append("\n");
        }
        sc64PcSent++;
    }
    sc64Flush();
}
#endif

/* Called once per game frame, after the CPU frame preparation time is known.
 * CPU timings are in osGetCount ticks. RDP counters are 62.5 MHz cycles since
 * the previous sample, taken before the next graphics task is submitted. */
static void sc64RecordFrame(u32 frameStart, u32 cpu, u32 gfx, u32 phase, u32 mode) {
    u32 rdpClock;
    u32 rdpBuffer;
    u32 rdpPipe;
    u32 rdpTmem;
    u32 viFields;
    u32 presentedFrames;
    u32 lateFrames;
    u32 rspGraphicsTicks;
    u32 rspAudioTicks;
    OSIntMask mask;
#ifdef SC64_TRACE_SIMULATION
    s32 stage;
#endif

    if (sc64State <= 0) {
        return;
    }
    rdpClock = SC64_IO(DPC_CLOCK_REG);
    rdpBuffer = SC64_IO(DPC_BUFBUSY_REG);
    rdpPipe = SC64_IO(DPC_PIPEBUSY_REG);
    rdpTmem = SC64_IO(DPC_TMEM_REG);
    SC64_IO(DPC_STATUS_REG) = DPC_CLR_CLOCK_CTR | DPC_CLR_CMD_CTR | DPC_CLR_PIPE_CTR | DPC_CLR_TMEM_CTR;
    mask = __osDisableInt();
    viFields = sc64ViFields;
    presentedFrames = sc64PresentedFrames;
    lateFrames = sc64LateFrames;
    rspGraphicsTicks = sc64RspGraphicsTicks;
    rspAudioTicks = sc64RspAudioTicks;
    __osRestoreInt(mask);

#ifdef BOOT_TO_DEMO
    if (showDemoText && (D_800313C8 & 8) && phase == NORMAL_GAMEPLAY && mode == GAMEPLAY_MODE_NORMAL) {
        sc64DemoGameplayFrame++;
    }
    if (showDemoText && (D_800313C8 & 8) && phase == NORMAL_GAMEPLAY && mode == GAMEPLAY_MODE_NORMAL &&
        (sc64DemoGameplayFrame == SC64_DEMO_WINDOW_START || sc64DemoGameplayFrame == SC64_DEMO_WINDOW_START + 600) && sc64TextLen <= SC64_TEXT_SIZE - 96) {
        sc64Append("DEMO_WINDOW ");
        sc64AppendHex(sc64DemoGameplayFrame);
        sc64AppendHex(sc64FrameCount);
        sc64AppendHex(widescreenEnabled);
        sc64AppendHex(terrainDistanceMultiplier);
        sc64AppendHex(GetHiresSetting());
        sc64AppendHex(showDemoText);
        sc64AppendHex(D_800313C8 & 8);
        sc64Append("\n");
#ifdef SC64_TRACE_PC
        if (sc64DemoGameplayFrame == SC64_DEMO_WINDOW_START) {
            sc64StartPcTrace();
        }
#endif
    }
    if (!sc64DemoSettingsRecorded && showDemoText && phase == NORMAL_GAMEPLAY &&
        mode == GAMEPLAY_MODE_NORMAL && sc64TextLen <= SC64_TEXT_SIZE - 40) {
        sc64Append("DEMO ");
        sc64AppendHex(widescreenEnabled);
        sc64AppendHex(terrainDistanceMultiplier);
        sc64AppendHex(GetHiresSetting());
        sc64Append("\n");
        sc64DemoSettingsRecorded = 1;
    }
#endif
#ifdef BOOT_TO_BOSS
    if (phase == GAME_PHASE_BOSS && mode == GAMEPLAY_MODE_NORMAL) {
        sc64BossGameplayFrame++;
        if ((sc64BossGameplayFrame == SC64_BOSS_WINDOW_START || sc64BossGameplayFrame == SC64_BOSS_WINDOW_START + 600) &&
            sc64TextLen <= SC64_TEXT_SIZE - 96) {
            sc64Append("BOSS_WINDOW ");
            sc64AppendHex(sc64BossGameplayFrame);
            sc64AppendHex(sc64FrameCount);
            sc64AppendHex(widescreenEnabled);
            sc64AppendHex(terrainDistanceMultiplier);
            sc64AppendHex(GetHiresSetting());
            sc64AppendHex(currentLevel);
            sc64Append("\n");
        }
    }
#endif
#if defined(SC64_TRACE_PC) && defined(BOOT_TO_DEMO)
    if (sc64PcState != 0 && sc64DemoGameplayFrame >= SC64_DEMO_WINDOW_START + 600) {
        sc64SendPcTrace();
        return;
    }
#endif
    if (sc64TextLen > SC64_TEXT_SIZE - SC64_FRAME_LINE_SIZE) {
        sc64Dropped++;
    } else {
        sc64Append("F ");
        sc64AppendHex(sc64FrameCount);
        sc64AppendHex(frameStart - sc64LastFrameStart);
        sc64AppendHex(cpu);
        sc64AppendHex(gfx);
        sc64AppendHex(phase);
        sc64AppendHex(mode);
        sc64AppendHex(sc64Dropped);
        sc64AppendHex(rdpClock);
        sc64AppendHex(rdpBuffer);
        sc64AppendHex(rdpPipe);
        sc64AppendHex(rdpTmem);
        sc64AppendHex(viFields);
        sc64AppendHex(presentedFrames);
        sc64AppendHex(lateFrames);
        sc64AppendHex(rspGraphicsTicks);
        sc64AppendHex(rspAudioTicks);
#ifdef SC64_TRACE_CPU_SPLIT
        sc64AppendHex(sc64TerrainCpuTicks);
        sc64AppendHex(sc64SceneCpuTicks);
        sc64AppendHex(sc64SimulationCpuTicks);
#endif
#ifdef SC64_TRACE_SIMULATION
        for (stage = 0; stage < 6; stage++) {
            sc64AppendHex(sc64SimulationStages[stage]);
        }
        sc64AppendHex(sc64GpuTicks);
#endif
#ifdef SC64_TRACE_F3DEX3
        /* F3DEX3's default counters, from the footer it writes at the end of the yield buffer when
         * a graphics task ends: vertices << 16 | triangles drawn, triangles started << 14 | rects,
         * and RSP cycles stalled on a full RDP FIFO. */
        {
            u32 *footer = (u32 *)((u8 *)D_80160B00 + OS_YIELD_DATA_SIZE - 0x18);

            osInvalDCache(footer, 16);
            sc64AppendHex(footer[0]);
            sc64AppendHex(footer[1]);
            sc64AppendHex(footer[2]);
        }
#endif
        sc64Append("\n");
    }
    sc64LastFrameStart = frameStart;
    sc64FrameCount++;
    if (++sc64FramesBuffered >= SC64_FLUSH_FRAMES) {
        sc64FramesBuffered = 0;
        sc64Flush();
    }
}

#endif
