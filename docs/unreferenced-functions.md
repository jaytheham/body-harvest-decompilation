# Functions with no known caller or callable reference

The audit found **256 functions in the US ROM and 256 in the EU ROM**. Each row below pairs the same routine across releases and gives its byte offset from the start of each ROM. The core includes linked libultra routines.

## Scope and method

- The inventory covers named MIPS CPU functions in the resident core and all eight code overlays. It combines text symbols from linked input objects and archive members with function labels from disassembly listings whose ROM offset, RAM address and first instruction agree with the baserom. Aliases at one entry address count once per overlay. The libultra parameters block is omitted because its function label covers zero-filled padding.
- Each release was checked independently. The scan decoded direct calls, tail jumps and branches, including transfers into a function body from outside it. It also checked possible fall-through from the preceding code, accounting for MIPS delay slots and alignment padding. Boot and overlay entry points were excluded.
- To catch indirect calls, the scan checked function-address relocations in linked code objects, addresses formed from MIPS immediates, and aligned address words throughout the ROM, including callback and dispatch tables. A potential incoming reference disqualifies a function even when the caller itself may be unused.
- Overlays can occupy the same RAM. The scan used the source segment and named jump relocations to distinguish targets, and treated ambiguous addresses as possible references to each compatible entry.

These are static findings. A target computed at runtime from arbitrary arithmetic, packed data or externally supplied state can escape these checks. Conversely, an address-shaped constant can conservatively keep a function off the list.

The built image and baserom had identical SHA-1 hashes for each release.

| Release | SHA-1 | Named entries checked | Listed |
| --- | --- | ---: | ---: |
| US | `bbb6666f5014a473747ee4145f036d9fb25d7348` | 3,045 | 256 |
| EU | `67750e2e7ab46fedf65a271ab7f4c7aad92ae355` | 3,044 | 256 |

## Function list

Entries are in US ROM order within each segment. The source column links to the US implementation where available. A second symbol on the same row gives the EU name when it differs.

### Core (69)

| Function | US ROM | EU ROM | US source or archive member |
| --- | ---: | ---: | --- |
| `func_8000140C_200C` | `0x00200C` | `0x00200C` | [1050.c](../src.us/core/1050.c) |
| `__osGetActiveQueue` | `0x002018` | `0x002018` | [1050.c](../src.us/core/1050.c) |
| `func_80002C58_3858` | `0x003858` | `0x003858` | [1050.c](../src.us/core/1050.c) |
| `func_80002EB0_3AB0` | `0x003AB0` | `0x003AB0` | [1050.c](../src.us/core/1050.c) |
| `func_8000393C_453C` | `0x00453C` | `0x00453C` | [1050.c](../src.us/core/1050.c) |
| `func_80003DE8_49E8` | `0x0049E8` | `0x0049E8` | [1050.c](../src.us/core/1050.c) |
| `func_800047DC_53DC` | `0x0053DC` | `0x0053DC` | [53D0.c](../src.us/core/53D0.c) |
| `func_800047F0_53F0` | `0x0053F0` | `0x0053F0` | [53F0.c](../src.us/core/53F0.c) |
| `func_800053A0_5FA0` | `0x005FA0` | `0x005FA0` | [53F0.c](../src.us/core/53F0.c) |
| `func_80006654_7254` | `0x007254` | `0x007254` | [53F0.c](../src.us/core/53F0.c) |
| `func_80006710_7310` | `0x007310` | `0x007310` | [53F0.c](../src.us/core/53F0.c) |
| `func_80006C4C_784C` | `0x00784C` | `0x00784C` | [53F0.c](../src.us/core/53F0.c) |
| `func_80007C78_8878` | `0x008878` | `0x0088B0` | [53F0.c](../src.us/core/53F0.c) |
| `func_8000C6D0_D2D0` | `0x00D2D0` | `0x00D300` | [AD60.c](../src.us/core/AD60.c) |
| `func_8000D26C_DE6C` | `0x00DE6C` | `0x00DE9C` | [animation_channels.c](../src.us/core/animation_channels.c) |
| `func_8000DAFC_E6FC` | `0x00E6FC` | `0x00E72C` | [animation_channels.c](../src.us/core/animation_channels.c) |
| `func_8000E52C_F12C` | `0x00F12C` | `0x00F15C` | [E830.c](../src.us/core/E830.c) |
| `func_80010444_11044` | `0x011044` | `0x011074` | [loader.c](../src.us/core/loader.c) |
| `func_80012568_13168` | `0x013168` | `0x013198` | [12C80.c](../src.us/core/12C80.c) |
| `func_800125D8_131D8` | `0x0131D8` | `0x013208` | [12C80.c](../src.us/core/12C80.c) |
| `func_800126B0_132B0` | `0x0132B0` | `0x0132E0` | [12C80.c](../src.us/core/12C80.c) |
| `func_8001286C_1346C` | `0x01346C` | `0x01349C` | [12C80.c](../src.us/core/12C80.c) |
| `func_80013178_13D78` | `0x013D78` | `0x013DA8` | [12C80.c](../src.us/core/12C80.c) |
| `osBbUsbDevGetHandle` | `0x014E00` | `0x014E30` | [12C80.c](../src.us/core/12C80.c) |
| `func_80014278_14E78` | `0x014E78` | `0x014EA8` | [12C80.c](../src.us/core/12C80.c) |
| `func_80015210_15E10` | `0x015E10` | `0x015E40` | [12C80.c](../src.us/core/12C80.c) |
| `func_80015500_16100` | `0x016100` | `0x016130` | [12C80.c](../src.us/core/12C80.c) |
| `func_800155B0_161B0` | `0x0161B0` | `0x0161E0` | [12C80.c](../src.us/core/12C80.c) |
| `func_80015600_16200` | `0x016200` | `0x016230` | [12C80.c](../src.us/core/12C80.c) |
| `func_80015944_16544` | `0x016544` | `0x016574` | [12C80.c](../src.us/core/12C80.c) |
| `func_80015C58_16858` | `0x016858` | `0x016888` | [12C80.c](../src.us/core/12C80.c) |
| `func_80016C8C_1788C` | `0x01788C` | `0x0178BC` | [12C80.c](../src.us/core/12C80.c) |
| `myfree` | `0x01B048` | `0x01B078` | [17EE0.c](../src.us/core/17EE0.c) |
| `func_8001A7A0_1B3A0` | `0x01B3A0` | `0x01B3D0` | [1B100.c](../src.us/core/1B100.c) |
| `osScRemoveClient` | `0x01C468` | `0x01C498` | [sched.c](../src.us/libultra/sched.c) |
| `func_8001BCF0_1C8F0` (EU `func_8001BD20_1C920`) | `0x01C8F0` | `0x01C920` | [synthesizer.c](../src.us/libultra/synthesizer.c) |
| `func_8001BE30_1CA30` (EU `func_8001BE60_1CA60`) | `0x01CA30` | `0x01CA60` | [synthesizer.c](../src.us/libultra/synthesizer.c) |
| `rmonPrintf` | `0x01D850` | `0x01D880` | [syncprintf.c](../src.us/libultra/syncprintf.c) |
| `__ull_rem` | `0x01DDCC` | `0x01DDFC` | [ll.c](../src.us/libultra/ll.c) |
| `__ll_rem` | `0x01DE70` | `0x01DEA0` | [ll.c](../src.us/libultra/ll.c) |
| `__ull_divremi` | `0x01DF38` | `0x01DF68` | [ll.c](../src.us/libultra/ll.c) |
| `__ll_mod` | `0x01DF98` | `0x01DFC8` | [ll.c](../src.us/libultra/ll.c) |
| `__ll_rshift` | `0x01E034` | `0x01E064` | [ll.c](../src.us/libultra/ll.c) |
| `func_8001F8A0_204A0` (EU `func_8001F8D0_204D0`) | `0x0204A0` | `0x0204D0` | [bnkf.c](../src.us/libultra/bnkf.c) |
| `alCSeqGetLoc` | `0x022070` | `0x0220A0` | [cseq.c](../src.us/libultra/cseq.c) |
| `alCSeqSetLoc` | `0x022110` | `0x022140` | [cseq.c](../src.us/libultra/cseq.c) |
| `alCSeqNewMarker` | `0x0226E0` | `0x022710` | [cseq.c](../src.us/libultra/cseq.c) |
| `alCSeqGetTicks` | `0x02284C` | `0x02287C` | [cseq.c](../src.us/libultra/cseq.c) |
| `alCSeqSecToTicks` | `0x022854` | `0x022884` | [cseq.c](../src.us/libultra/cseq.c) |
| `alCSeqTicksToSec` | `0x022950` | `0x022980` | [cseq.c](../src.us/libultra/cseq.c) |
| `guTranslateF` | `0x0236A0` | `0x0236D0` | [translate.c](../src.us/libultra/translate.c) |
| `guTranslate` | `0x0236E8` | `0x023718` | [translate.c](../src.us/libultra/translate.c) |
| `_ldexpf` | `0x026420` | `0x026450` | [env.c](../src.us/libultra/env.c) |
| `osPfsIsPlug` | `0x0273D0` | `0x027400` | [pfsisplug.c](../src.us/libultra/pfsisplug.c) |
| `guMtxIdent` | `0x028C18` | `0x028C48` | [mtxutil.c](../src.us/libultra/mtxutil.c) |
| `func_80028C70_29870` (EU `func_80028CA0_298A0`) | `0x029870` | `0x0298A0` | [29870.s](../asm/29870.s) |
| `func_80028D60_29960` (EU `func_80028D90_29990`) | `0x029960` | `0x029990` | [29960.s](../asm/29960.s) |
| `__osPiGetAccess` | `0x029AB0` | `0x029AE0` | [piacs.c](../src.us/libultra/piacs.c) |
| `__osPiRelAccess` | `0x029AF4` | `0x029B24` | [piacs.c](../src.us/libultra/piacs.c) |
| `func_80029848_2A448` (EU `func_80029878_2A478`) | `0x02A448` | `0x02A478` | [seqplayer.c](../src.us/libultra/seqplayer.c) |
| `alSeqpNew` | `0x02BA74` | `0x02BAA4` | [seqplayer.c](../src.us/libultra/seqplayer.c) |
| `alEvtqFlush` | `0x02BCAC` | `0x02BCDC` | [event.c](../src.us/libultra/event.c) |
| `__osLeoInterrupt` | `0x02C720` | `0x02C750` | [leointerrupt.c](../src.us/libultra/leointerrupt.c) |
| `alSeqGetLoc` | `0x02E3E0` | `0x02E410` | [seq.c](../src.us/libultra/seq.c) |
| `func_8002D820_2E420` (EU `func_8002D850_2E450`) | `0x02E420` | `0x02E450` | [seq.c](../src.us/libultra/seq.c) |
| `alSeqNewMarker` | `0x02E5F8` | `0x02E628` | [seq.c](../src.us/libultra/seq.c) |
| `alSeqSecToTicks` | `0x02E718` | `0x02E748` | [seq.c](../src.us/libultra/seq.c) |
| `alSeqTicksToSec` | `0x02E7FC` | `0x02E82C` | [seq.c](../src.us/libultra/seq.c) |
| `alSeqNew` | `0x02E928` | `0x02E958` | [seq.c](../src.us/libultra/seq.c) |

### Gameplay / Frontend (16)

| Function | US ROM | EU ROM | US source or archive member |
| --- | ---: | ---: | --- |
| `func_80077E78_48328` | `0x048328` | `0x0484FC` | [40720.c](../src.us/overlay_gameplay/frontend/40720.c) |
| `func_80079F30_4A3E0` | `0x04A3E0` | `0x04A5D0` | [40720.c](../src.us/overlay_gameplay/frontend/40720.c) |
| `func_8007A754_4AC04` | `0x04AC04` | `0x04ADF4` | [40720.c](../src.us/overlay_gameplay/frontend/40720.c) |
| `func_80080588_50A38` | `0x050A38` | `0x0511F8` | [4DC90.c](../src.us/overlay_gameplay/frontend/4DC90.c) |
| `func_80081058_51508` | `0x051508` | `0x051CC8` | [4DC90.c](../src.us/overlay_gameplay/frontend/4DC90.c) |
| `GetDotProductVec3f` | `0x053CD0` | `0x054490` | [52690.c](../src.us/overlay_gameplay/frontend/52690.c) |
| `func_8008404C_544FC` | `0x0544FC` | `0x054CBC` | [52690.c](../src.us/overlay_gameplay/frontend/52690.c) |
| `func_80085EA8_56358` | `0x056358` | `0x056B18` | [52690.c](../src.us/overlay_gameplay/frontend/52690.c) |
| `func_800885A0_58A50` | `0x058A50` | `0x059210` | [52690.c](../src.us/overlay_gameplay/frontend/52690.c) |
| `func_80088A38_58EE8` | `0x058EE8` | `0x0596A8` | [52690.c](../src.us/overlay_gameplay/frontend/52690.c) |
| `func_80088ACC_58F7C` | `0x058F7C` | `0x05973C` | [52690.c](../src.us/overlay_gameplay/frontend/52690.c) |
| `func_80088B54_59004` | `0x059004` | `0x0597C4` | [52690.c](../src.us/overlay_gameplay/frontend/52690.c) |
| `func_8008B148_5B5F8` | `0x05B5F8` | `0x05BDB8` | [52690.c](../src.us/overlay_gameplay/frontend/52690.c) |
| `func_8008BAD8_5BF88` | `0x05BF88` | `0x05C748` | [52690.c](../src.us/overlay_gameplay/frontend/52690.c) |
| `func_8008ED44_5F1F4` | `0x05F1F4` | `0x05F9B4` | [52690.c](../src.us/overlay_gameplay/frontend/52690.c) |
| `DrawIntroCutsceneDebugBillboard` | `0x060084` | `0x060844` | [52690.c](../src.us/overlay_gameplay/frontend/52690.c) |

### Gameplay / Outside (115)

| Function | US ROM | EU ROM | US source or archive member |
| --- | ---: | ---: | --- |
| `func_80070420_7F3D0` | `0x07F3D0` | `0x07FF30` | [7F220.c](../src.us/overlay_gameplay/outside/7F220.c) |
| `func_800762E0_85290` | `0x085290` | `0x085DF0` | [missions.c](../src.us/overlay_gameplay/outside/missions.c) |
| `func_80076390_85340` | `0x085340` | `0x085EA0` | [missions.c](../src.us/overlay_gameplay/outside/missions.c) |
| `func_80076754_85704` | `0x085704` | `0x086264` | [missions.c](../src.us/overlay_gameplay/outside/missions.c) |
| `func_80078678_87628` | `0x087628` | `0x088188` | [857E0.c](../src.us/overlay_gameplay/outside/857E0.c) |
| `func_80078F5C_87F0C` | `0x087F0C` | `0x088A6C` | [857E0.c](../src.us/overlay_gameplay/outside/857E0.c) |
| `func_8007B2A0_8A250` | `0x08A250` | `0x08ADB0` | [884C0.c](../src.us/overlay_gameplay/outside/884C0.c) |
| `func_8007EE98_8DE48` | `0x08DE48` | `0x08E9A8` | [884C0.c](../src.us/overlay_gameplay/outside/884C0.c) |
| `func_80080BC0_8FB70` | `0x08FB70` | `0x0906D0` | [884C0.c](../src.us/overlay_gameplay/outside/884C0.c) |
| `func_8008153C_904EC` | `0x0904EC` | `0x09104C` | [884C0.c](../src.us/overlay_gameplay/outside/884C0.c) |
| `func_80081C24_90BD4` | `0x090BD4` | `0x091734` | [884C0.c](../src.us/overlay_gameplay/outside/884C0.c) |
| `func_800844D0_93480` | `0x093480` | `0x093FE0` | [884C0.c](../src.us/overlay_gameplay/outside/884C0.c) |
| `func_80084C48_93BF8` | `0x093BF8` | `0x094758` | [884C0.c](../src.us/overlay_gameplay/outside/884C0.c) |
| `func_80084CF8_93CA8` | `0x093CA8` | `0x094808` | [884C0.c](../src.us/overlay_gameplay/outside/884C0.c) |
| `func_80085748_946F8` | `0x0946F8` | `0x095258` | [884C0.c](../src.us/overlay_gameplay/outside/884C0.c) |
| `func_800857D0_94780` | `0x094780` | `0x0952E0` | [884C0.c](../src.us/overlay_gameplay/outside/884C0.c) |
| `func_80087D18_96CC8` | `0x096CC8` | `0x097828` | [884C0.c](../src.us/overlay_gameplay/outside/884C0.c) |
| `func_80088F78_97F28` | `0x097F28` | `0x098A88` | [884C0.c](../src.us/overlay_gameplay/outside/884C0.c) |
| `func_8008CFC8_9BF78` | `0x09BF78` | `0x09CAD8` | [884C0.c](../src.us/overlay_gameplay/outside/884C0.c) |
| `func_8008D004_9BFB4` | `0x09BFB4` | `0x09CB14` | [884C0.c](../src.us/overlay_gameplay/outside/884C0.c) |
| `func_8008D040_9BFF0` | `0x09BFF0` | `0x09CB50` | [9BFF0.c](../src.us/overlay_gameplay/outside/9BFF0.c) |
| `func_8008EF7C_9DF2C` | `0x09DF2C` | `0x09EA8C` | [9BFF0.c](../src.us/overlay_gameplay/outside/9BFF0.c) |
| `func_8008FD0C_9ECBC` | `0x09ECBC` | `0x09F81C` | [9BFF0.c](../src.us/overlay_gameplay/outside/9BFF0.c) |
| `func_800932A8_A2258` | `0x0A2258` | `0x0A2DB8` | [9BFF0.c](../src.us/overlay_gameplay/outside/9BFF0.c) |
| `func_8009377C_A272C` | `0x0A272C` | `0x0A328C` | [9BFF0.c](../src.us/overlay_gameplay/outside/9BFF0.c) |
| `func_8009490C_A38BC` | `0x0A38BC` | `0x0A441C` | [9BFF0.c](../src.us/overlay_gameplay/outside/9BFF0.c) |
| `func_80094DE0_A3D90` | `0x0A3D90` | `0x0A48F0` | [9BFF0.c](../src.us/overlay_gameplay/outside/9BFF0.c) |
| `func_800950A8_A4058` | `0x0A4058` | `0x0A4BB8` | [9BFF0.c](../src.us/overlay_gameplay/outside/9BFF0.c) |
| `func_800950D0_A4080` | `0x0A4080` | `0x0A4BE0` | [9BFF0.c](../src.us/overlay_gameplay/outside/9BFF0.c) |
| `func_80095530_A44E0` | `0x0A44E0` | `0x0A5040` | [A40B0.c](../src.us/overlay_gameplay/outside/A40B0.c) |
| `func_8009594C_A48FC` | `0x0A48FC` | `0x0A545C` | [A40B0.c](../src.us/overlay_gameplay/outside/A40B0.c) |
| `func_8009C4D8_AB488` | `0x0AB488` | `0x0ABFE8` | [AAA70.c](../src.us/overlay_gameplay/outside/AAA70.c) |
| `func_8009C4E8_AB498` | `0x0AB498` | `0x0ABFF8` | [AAA70.c](../src.us/overlay_gameplay/outside/AAA70.c) |
| `func_8009C4F8_AB4A8` | `0x0AB4A8` | `0x0AC008` | [AAA70.c](../src.us/overlay_gameplay/outside/AAA70.c) |
| `func_8009EE30_ADDE0` | `0x0ADDE0` | `0x0AE940` | [AAA70.c](../src.us/overlay_gameplay/outside/AAA70.c) |
| `func_8009FB1C_AEACC` | `0x0AEACC` | `0x0AF62C` | [AE0E0.c](../src.us/overlay_gameplay/outside/AE0E0.c) |
| `func_800A1364_B0314` | `0x0B0314` | `0x0B0E74` | [AE0E0.c](../src.us/overlay_gameplay/outside/AE0E0.c) |
| `func_800A13E8_B0398` | `0x0B0398` | `0x0B0EF8` | [AE0E0.c](../src.us/overlay_gameplay/outside/AE0E0.c) |
| `func_800A1DD8_B0D88` | `0x0B0D88` | `0x0B18E8` | [AE0E0.c](../src.us/overlay_gameplay/outside/AE0E0.c) |
| `func_800A52F8_B42A8` | `0x0B42A8` | `0x0B4E08` | [B2CB0.c](../src.us/overlay_gameplay/outside/B2CB0.c) |
| `func_800A8C44_B7BF4` | `0x0B7BF4` | `0x0B8754` | [B49C0.c](../src.us/overlay_gameplay/outside/B49C0.c) |
| `func_800A9908_B88B8` | `0x0B88B8` | `0x0B9418` | [B8290.c](../src.us/overlay_gameplay/outside/B8290.c) |
| `func_800A9A90_B8A40` | `0x0B8A40` | `0x0B95A0` | [B8290.c](../src.us/overlay_gameplay/outside/B8290.c) |
| `func_800AB250_BA200` | `0x0BA200` | `0x0BAD60` | [B8290_tail.c](../src.us/overlay_gameplay/outside/B8290_tail.c) |
| `func_800AB6D0_BA680` | `0x0BA680` | `0x0BB1E0` | [B8290_tail.c](../src.us/overlay_gameplay/outside/B8290_tail.c) |
| `func_800AB700_BA6B0` | `0x0BA6B0` | `0x0BB210` | [B8290_tail.c](../src.us/overlay_gameplay/outside/B8290_tail.c) |
| `func_800AC0E4_BB094` | `0x0BB094` | `0x0BBBF4` | [B8290_tail.c](../src.us/overlay_gameplay/outside/B8290_tail.c) |
| `func_800AD698_BC648` | `0x0BC648` | `0x0BD1A8` | [B8290_tail.c](../src.us/overlay_gameplay/outside/B8290_tail.c) |
| `func_800ADA70_BCA20` | `0x0BCA20` | `0x0BD580` | [B8290_tail.c](../src.us/overlay_gameplay/outside/B8290_tail.c) |
| `func_800AE010_BCFC0` | `0x0BCFC0` | `0x0BDB20` | [B8290_tail.c](../src.us/overlay_gameplay/outside/B8290_tail.c) |
| `func_800AE300_BD2B0` | `0x0BD2B0` | `0x0BDE10` | [trigger.c](../src.us/overlay_gameplay/outside/trigger.c) |
| `func_800AF2DC_BE28C` | `0x0BE28C` | `0x0BEDEC` | [trigger.c](../src.us/overlay_gameplay/outside/trigger.c) |
| `func_800AF474_BE424` | `0x0BE424` | `0x0BEF84` | [trigger.c](../src.us/overlay_gameplay/outside/trigger.c) |
| `func_800AF47C_BE42C` | `0x0BE42C` | `0x0BEF8C` | [trigger.c](../src.us/overlay_gameplay/outside/trigger.c) |
| `func_800AF484_BE434` | `0x0BE434` | `0x0BEF94` | [trigger.c](../src.us/overlay_gameplay/outside/trigger.c) |
| `func_800AF48C_BE43C` | `0x0BE43C` | `0x0BEF9C` | [trigger.c](../src.us/overlay_gameplay/outside/trigger.c) |
| `func_800AF494_BE444` | `0x0BE444` | `0x0BEFA4` | [trigger.c](../src.us/overlay_gameplay/outside/trigger.c) |
| `func_800AF49C_BE44C` | `0x0BE44C` | `0x0BEFAC` | [trigger.c](../src.us/overlay_gameplay/outside/trigger.c) |
| `func_800AF7D4_BE784` | `0x0BE784` | `0x0BF2E4` | [trigger.c](../src.us/overlay_gameplay/outside/trigger.c) |
| `func_800AF95C_BE90C` | `0x0BE90C` | `0x0BF46C` | [trigger.c](../src.us/overlay_gameplay/outside/trigger.c) |
| `func_800B001C_BEFCC` | `0x0BEFCC` | `0x0BFB2C` | [trigger.c](../src.us/overlay_gameplay/outside/trigger.c) |
| `func_800B0110_BF0C0` | `0x0BF0C0` | `0x0BFC20` | [trigger.c](../src.us/overlay_gameplay/outside/trigger.c) |
| `func_800B0A00_BF9B0` | `0x0BF9B0` | `0x0C0510` | [trigger.c](../src.us/overlay_gameplay/outside/trigger.c) |
| `func_800B31FC_C21AC` | `0x0C21AC` | `0x0C2D0C` | [BF9C0.c](../src.us/overlay_gameplay/outside/BF9C0.c) |
| `func_800B8688_C7638` | `0x0C7638` | `0x0C8198` | [BF9C0.c](../src.us/overlay_gameplay/outside/BF9C0.c) |
| `func_800B9C28_C8BD8` | `0x0C8BD8` | `0x0C9738` | [BF9C0.c](../src.us/overlay_gameplay/outside/BF9C0.c) |
| `func_800BA4DC_C948C` | `0x0C948C` | `0x0C9FEC` | [BF9C0.c](../src.us/overlay_gameplay/outside/BF9C0.c) |
| `func_800BDD24_CCCD4` | `0x0CCCD4` | `0x0CD834` | [BF9C0.c](../src.us/overlay_gameplay/outside/BF9C0.c) |
| `func_800CCAD4_DBA84` | `0x0DBA84` | `0x0DC5E4` | [CFE30.c](../src.us/overlay_gameplay/outside/CFE30.c) |
| `func_800D1A1C_E09CC` | `0x0E09CC` | `0x0E152C` | [CFE30.c](../src.us/overlay_gameplay/outside/CFE30.c) |
| `func_800DDF78_ECF28` | `0x0ECF28` | `0x0EDA88` | [CFE30.c](../src.us/overlay_gameplay/outside/CFE30.c) |
| `func_800E03FC_EF3AC` | `0x0EF3AC` | `0x0EFF0C` | [CFE30.c](../src.us/overlay_gameplay/outside/CFE30.c) |
| `func_800E0C8C_EFC3C` | `0x0EFC3C` | `0x0F079C` | [CFE30.c](../src.us/overlay_gameplay/outside/CFE30.c) |
| `func_800E26FC_F16AC` | `0x0F16AC` | `0x0F220C` | [CFE30.c](../src.us/overlay_gameplay/outside/CFE30.c) |
| `func_800E3738_F26E8` | `0x0F26E8` | `0x0F3248` | [CFE30.c](../src.us/overlay_gameplay/outside/CFE30.c) |
| `func_800E5520_F44D0` | `0x0F44D0` | `0x0F5030` | [CFE30.c](../src.us/overlay_gameplay/outside/CFE30.c) |
| `func_800E6028_F4FD8` | `0x0F4FD8` | `0x0F5B38` | [CFE30.c](../src.us/overlay_gameplay/outside/CFE30.c) |
| `func_800E7338_F62E8` | `0x0F62E8` | `0x0F6E48` | [CFE30.c](../src.us/overlay_gameplay/outside/CFE30.c) |
| `func_800E74DC_F648C` | `0x0F648C` | `0x0F6FEC` | [CFE30.c](../src.us/overlay_gameplay/outside/CFE30.c) |
| `func_800E7894_F6844` | `0x0F6844` | `0x0F73A4` | [CFE30.c](../src.us/overlay_gameplay/outside/CFE30.c) |
| `func_800EA2FC_F92AC` | `0x0F92AC` | `0x0F9E0C` | [F9230.c](../src.us/overlay_gameplay/outside/F9230.c) |
| `func_800EA3E8_F9398` | `0x0F9398` | `0x0F9EF8` | [F9230.c](../src.us/overlay_gameplay/outside/F9230.c) |
| `func_800EFC28_FEBD8` | `0x0FEBD8` | `0x0FF738` | [F9230.c](../src.us/overlay_gameplay/outside/F9230.c) |
| `func_800EFCC0_FEC70` | `0x0FEC70` | `0x0FF7D0` | [FEC70.c](../src.us/overlay_gameplay/outside/FEC70.c) |
| `func_800F026C_FF21C` | `0x0FF21C` | `0x0FFD7C` | [FEC70.c](../src.us/overlay_gameplay/outside/FEC70.c) |
| `func_800F02E4_FF294` | `0x0FF294` | `0x0FFDF4` | [FEC70.c](../src.us/overlay_gameplay/outside/FEC70.c) |
| `func_800F3580_102530` | `0x102530` | `0x103090` | [101840.c](../src.us/overlay_gameplay/outside/101840.c) |
| `func_800F35AC_10255C` | `0x10255C` | `0x1030BC` | [101840.c](../src.us/overlay_gameplay/outside/101840.c) |
| `func_800F4028_102FD8` | `0x102FD8` | `0x103B38` | [101840.c](../src.us/overlay_gameplay/outside/101840.c) |
| `func_800F450C_1034BC` | `0x1034BC` | `0x10401C` | [101840.c](../src.us/overlay_gameplay/outside/101840.c) |
| `func_800F9E0C_108DBC` | `0x108DBC` | `0x10991C` | [108BF0.c](../src.us/overlay_gameplay/outside/108BF0.c) |
| `func_800FAB9C_109B4C` | `0x109B4C` | `0x10A6AC` | [108BF0.c](../src.us/overlay_gameplay/outside/108BF0.c) |
| `func_800FAF74_109F24` | `0x109F24` | `0x10AA84` | [108BF0.c](../src.us/overlay_gameplay/outside/108BF0.c) |
| `func_800FB4A0_10A450` | `0x10A450` | `0x10AFB0` | [108BF0.c](../src.us/overlay_gameplay/outside/108BF0.c) |
| `func_800FC434_10B3E4` | `0x10B3E4` | `0x10BF44` | [108BF0.c](../src.us/overlay_gameplay/outside/108BF0.c) |
| `func_800FD1E4_10C194` | `0x10C194` | `0x10CCF4` | [108BF0.c](../src.us/overlay_gameplay/outside/108BF0.c) |
| `func_800FF1C4_10E174` | `0x10E174` | `0x10ECD4` | [108BF0.c](../src.us/overlay_gameplay/outside/108BF0.c) |
| `func_80102600_1115B0` | `0x1115B0` | `0x112110` | [108BF0.c](../src.us/overlay_gameplay/outside/108BF0.c) |
| `func_80109B34_118AE4` | `0x118AE4` | `0x119644` | [108BF0.c](../src.us/overlay_gameplay/outside/108BF0.c) |
| `func_8010ED84_11DD34` | `0x11DD34` | `0x11E894` | [108BF0.c](../src.us/overlay_gameplay/outside/108BF0.c) |
| `func_8010F5D8_11E588` | `0x11E588` | `0x11F0E8` | [108BF0.c](../src.us/overlay_gameplay/outside/108BF0.c) |
| `func_80115730_1246E0` | `0x1246E0` | `0x125240` | [108BF0.c](../src.us/overlay_gameplay/outside/108BF0.c) |
| `func_80118454_127404` | `0x127404` | `0x127F64` | [buildings.c](../src.us/overlay_gameplay/outside/buildings.c) |
| `func_8011C0CC_12B07C` | `0x12B07C` | `0x12BBDC` | [buildings.c](../src.us/overlay_gameplay/outside/buildings.c) |
| `func_8011C770_12B720` | `0x12B720` | `0x12C280` | [buildings.c](../src.us/overlay_gameplay/outside/buildings.c) |
| `func_8011C8E8_12B898` | `0x12B898` | `0x12C3F8` | [buildings.c](../src.us/overlay_gameplay/outside/buildings.c) |
| `func_8011C9D8_12B988` | `0x12B988` | `0x12C4E8` | [buildings.c](../src.us/overlay_gameplay/outside/buildings.c) |
| `func_801219A4_130954` | `0x130954` | `0x1314B4` | [buildings.c](../src.us/overlay_gameplay/outside/buildings.c) |
| `func_80127F9C_136F4C` | `0x136F4C` | `0x137AAC` | [1312D0.c](../src.us/overlay_gameplay/outside/1312D0.c) |
| `func_8012B194_13A144` | `0x13A144` | `0x13ACA4` | [1312D0.c](../src.us/overlay_gameplay/outside/1312D0.c) |
| `func_8012E03C_13CFEC` | `0x13CFEC` | `0x13DB4C` | [1312D0.c](../src.us/overlay_gameplay/outside/1312D0.c) |
| `func_80139018_147FC8` | `0x147FC8` | `0x148B28` | [145D70.c](../src.us/overlay_gameplay/outside/145D70.c) |
| `func_80139028_147FD8` | `0x147FD8` | `0x148B38` | [145D70.c](../src.us/overlay_gameplay/outside/145D70.c) |
| `func_80139034_147FE4` | `0x147FE4` | `0x148B44` | [145D70.c](../src.us/overlay_gameplay/outside/145D70.c) |
| `func_8013903C_147FEC` | `0x147FEC` | `0x148B4C` | [145D70.c](../src.us/overlay_gameplay/outside/145D70.c) |

### Gameplay / Inside (29)

| Function | US ROM | EU ROM | US source or archive member |
| --- | ---: | ---: | --- |
| `func_800703FC_1584BC` | `0x1584BC` | `0x15901C` | [158330.c](../src.us/overlay_gameplay/inside/158330.c) |
| `func_8007042C_1584EC` | `0x1584EC` | `0x15904C` | [158330.c](../src.us/overlay_gameplay/inside/158330.c) |
| `func_80070448_158508` | `0x158508` | `0x159068` | [158330.c](../src.us/overlay_gameplay/inside/158330.c) |
| `func_80070464_158524` | `0x158524` | `0x159084` | [158330.c](../src.us/overlay_gameplay/inside/158330.c) |
| `func_80073434_stub` | `0x15B4F4` | `0x15C054` | [158330.c](../src.us/overlay_gameplay/inside/158330.c) |
| `func_80073A48_15BB08` | `0x15BB08` | `0x15C668` | [158330.c](../src.us/overlay_gameplay/inside/158330.c) |
| `func_80079310_1613D0` | `0x1613D0` | `0x161F30` | [158330.c](../src.us/overlay_gameplay/inside/158330.c) |
| `func_8007C420_1644E0` | `0x1644E0` | `0x165040` | [158330.c](../src.us/overlay_gameplay/inside/158330.c) |
| `func_8007C96C_164A2C` | `0x164A2C` | `0x16558C` | [1648A0.c](../src.us/overlay_gameplay/inside/1648A0.c) |
| `func_800808AC_16896C` | `0x16896C` | `0x1694CC` | [167C90.c](../src.us/overlay_gameplay/inside/167C90.c) |
| `func_800808BC_16897C` | `0x16897C` | `0x1694DC` | [167C90.c](../src.us/overlay_gameplay/inside/167C90.c) |
| `func_80081F98_16A058` | `0x16A058` | `0x16ABB8` | [167C90.c](../src.us/overlay_gameplay/inside/167C90.c) |
| `func_80083090_16B150` | `0x16B150` | `0x16BCB0` | [16AF30.c](../src.us/overlay_gameplay/inside/16AF30.c) |
| `func_800830C0_16B180` | `0x16B180` | `0x16BCE0` | [16AF30.c](../src.us/overlay_gameplay/inside/16AF30.c) |
| `func_800830F4_16B1B4` | `0x16B1B4` | `0x16BD14` | [16AF30.c](../src.us/overlay_gameplay/inside/16AF30.c) |
| `func_800834CC_16B58C` | `0x16B58C` | `0x16C0EC` | [16AF30.c](../src.us/overlay_gameplay/inside/16AF30.c) |
| `func_80083814_16B8D4` | `0x16B8D4` | `0x16C434` | [16AF30.c](../src.us/overlay_gameplay/inside/16AF30.c) |
| `func_800840F0_16C1B0` | `0x16C1B0` | `0x16CD10` | [16AF30.c](../src.us/overlay_gameplay/inside/16AF30.c) |
| `func_80085CB4_16DD74` | `0x16DD74` | `0x16E8D4` | [16AF30.c](../src.us/overlay_gameplay/inside/16AF30.c) |
| `func_8008972C_1717EC` | `0x1717EC` | `0x17234C` | [16AF30.c](../src.us/overlay_gameplay/inside/16AF30.c) |
| `func_8008AD40_172E00` | `0x172E00` | `0x173960` | [16AF30.c](../src.us/overlay_gameplay/inside/16AF30.c) |
| `func_8008AF08_172FC8` | `0x172FC8` | `0x173B28` | [16AF30.c](../src.us/overlay_gameplay/inside/16AF30.c) |
| `func_8008AF5C_17301C` | `0x17301C` | `0x173B7C` | [16AF30.c](../src.us/overlay_gameplay/inside/16AF30.c) |
| `func_8008AF94_173054` | `0x173054` | `0x173BB4` | [16AF30.c](../src.us/overlay_gameplay/inside/16AF30.c) |
| `func_8008AFD0_173090` | `0x173090` | `0x173BF0` | [16AF30.c](../src.us/overlay_gameplay/inside/16AF30.c) |
| `func_8008B020_1730E0` | `0x1730E0` | `0x173C40` | [16AF30.c](../src.us/overlay_gameplay/inside/16AF30.c) |
| `func_8008BB2C_173BEC` | `0x173BEC` | `0x17474C` | [173B60.c](../src.us/overlay_gameplay/inside/173B60.c) |
| `func_8008BB3C_173BFC` | `0x173BFC` | `0x17475C` | [173B60.c](../src.us/overlay_gameplay/inside/173B60.c) |
| `func_8008BB6C_173C2C` | `0x173C2C` | `0x17478C` | [173B60.c](../src.us/overlay_gameplay/inside/173B60.c) |

### Level / Greece (5)

| Function | US ROM | EU ROM | US source or archive member |
| --- | ---: | ---: | --- |
| `func_802DBB88_194698` | `0x194698` | `0x1951F8` | [18D7E0.c](../src.us/overlay_level/greece/18D7E0.c) |
| `func_802DBDA8_1948B8` | `0x1948B8` | `0x195418` | [18D7E0.c](../src.us/overlay_level/greece/18D7E0.c) |
| `func_802DBF64_194A74` | `0x194A74` | `0x1955D4` | [18D7E0.c](../src.us/overlay_level/greece/18D7E0.c) |
| `func_802DC184_194C94` | `0x194C94` | `0x1957F4` | [18D7E0.c](../src.us/overlay_level/greece/18D7E0.c) |
| `func_802DC1B8_194CC8` | `0x194CC8` | `0x195828` | [18D7E0.c](../src.us/overlay_level/greece/18D7E0.c) |

### Level / Java (7)

| Function | US ROM | EU ROM | US source or archive member |
| --- | ---: | ---: | --- |
| `func_802D5DFC_1EEB0C` | `0x1EEB0C` | `0x1EF66C` | [1ED9E0.c](../src.us/overlay_level/java/1ED9E0.c) |
| `func_802D6104_1EEE14` | `0x1EEE14` | `0x1EF974` | [1ED9E0.c](../src.us/overlay_level/java/1ED9E0.c) |
| `func_802D6128_1EEE38` | `0x1EEE38` | `0x1EF998` | [1ED9E0.c](../src.us/overlay_level/java/1ED9E0.c) |
| `func_802DEE18_1F7B28` | `0x1F7B28` | `0x1F8688` | [1ED9E0.c](../src.us/overlay_level/java/1ED9E0.c) |
| `func_802DEF70_1F7C80` | `0x1F7C80` | `0x1F87E0` | [1ED9E0.c](../src.us/overlay_level/java/1ED9E0.c) |
| `func_802DF788_1F8498` | `0x1F8498` | `0x1F8FF8` | [1ED9E0.c](../src.us/overlay_level/java/1ED9E0.c) |
| `func_802DF8A8_1F85B8` | `0x1F85B8` | `0x1F9118` | [1ED9E0.c](../src.us/overlay_level/java/1ED9E0.c) |

### Level / America (5)

| Function | US ROM | EU ROM | US source or archive member |
| --- | ---: | ---: | --- |
| `func_802DAA98_25A1D8` | `0x25A1D8` | `0x25AD38` | [254410.c](../src.us/overlay_level/america/254410.c) |
| `func_802DB644_25AD84` | `0x25AD84` | `0x25B8E4` | [254410.c](../src.us/overlay_level/america/254410.c) |
| `func_802DDA64_25D1A4` | `0x25D1A4` | `0x25DD04` | [254410.c](../src.us/overlay_level/america/254410.c) |
| `func_802DDB34_25D274` | `0x25D274` | `0x25DDD4` | [254410.c](../src.us/overlay_level/america/254410.c) |
| `func_802DDF04_25D644` | `0x25D644` | `0x25E1A4` | [254410.c](../src.us/overlay_level/america/254410.c) |

### Level / Siberia (3)

| Function | US ROM | EU ROM | US source or archive member |
| --- | ---: | ---: | --- |
| `func_802E0298_2C26C8` | `0x2C26C8` | `0x2C3228` | [2B7100.c](../src.us/overlay_level/siberia/2B7100.c) |
| `func_802E07EC_2C2C1C` | `0x2C2C1C` | `0x2C377C` | [2B7100.c](../src.us/overlay_level/siberia/2B7100.c) |
| `func_802E0858_2C2C88` | `0x2C2C88` | `0x2C37E8` | [2B7100.c](../src.us/overlay_level/siberia/2B7100.c) |

### Level / Comet (7)

| Function | US ROM | EU ROM | US source or archive member |
| --- | ---: | ---: | --- |
| `func_802DD554_3216A4` | `0x3216A4` | `0x322204` | [318E20.c](../src.us/overlay_level/comet/318E20.c) |
| `func_802DE7BC_32290C` | `0x32290C` | `0x32346C` | [318E20.c](../src.us/overlay_level/comet/318E20.c) |
| `func_802E3550_3276A0` | `0x3276A0` | `0x328200` | [318E20.c](../src.us/overlay_level/comet/318E20.c) |
| `func_802E37D4_327924` | `0x327924` | `0x328484` | [318E20.c](../src.us/overlay_level/comet/318E20.c) |
| `func_802E38A4_3279F4` | `0x3279F4` | `0x328554` | [318E20.c](../src.us/overlay_level/comet/318E20.c) |
| `func_802E3A18_327B68` | `0x327B68` | `0x3286C8` | [318E20.c](../src.us/overlay_level/comet/318E20.c) |
| `func_802E3E30_327F80` | `0x327F80` | `0x328AE0` | [318E20.c](../src.us/overlay_level/comet/318E20.c) |
