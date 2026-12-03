# Called functions with bodies of four lines or fewer

**437 US and 378 EU functions** have a C body of at most four code lines and a direct caller in the ROM. Another **145 in each release** have a callback or function-address reference. The tables give the body size, definition, ROM offset, and one caller or reference for each entry.

| Evidence | US | EU |
| --- | ---: | ---: |
| [C bodies with direct calls](#c-bodies-with-direct-calls) | 437 | 378 |
| [C bodies with indirect-call evidence](#c-bodies-with-indirect-call-evidence) | 145 | 145 |
| [C calls visible only in source](#c-calls-visible-only-in-source) | 5 | 0 |
| [Assembly bodies with direct calls](#assembly-bodies-with-direct-calls) | 7 | 16 |
| [Assembly bodies with indirect entry points](#assembly-bodies-with-indirect-entry-points) | 2 | 2 |

## How to read the tables

- **Body size** counts physical lines inside the active C definition that contain code. Declarations, control statements and continuation lines count. Blank lines, comments, preprocessor directives and brace-only lines contribute zero. A one-line definition counts only its body, and an empty stub has size zero.
- **Direct calls** come from decoded MIPS control transfers into function entries. Linker maps, input-object symbols, compiler procedure records and named relocations identify the caller and distinguish overlays that share a RAM address. A caller qualifies even if it is itself unused.
- **Indirect-call evidence** identifies functions whose addresses are installed, passed to another routine or stored in data. The example identifies the registration, reference-bearing object section or ROM word. Runtime dispatch depends on game state. A statically computed address with no recoverable target can escape the audit.
- **Source-only calls** have a call expression in the active C source and no recovered transfer to the standalone body. This accounts for helpers whose calls can be inlined by IDO.
- **Assembly bodies** use one instruction per line, including the delay slot and excluding trailing alignment padding. This covers linked assembly and archive code. EU links much of libultra from assembly, so a US C entry may qualify under a different measure in EU.

Both built ROMs matched their respective baseroms byte for byte. A dash means the entry did not qualify for that table in that release. ROM offsets are hexadecimal file positions.

## C bodies with direct calls

### Core

| Function | C lines | US ROM | EU ROM | Example caller |
| --- | ---: | ---: | ---: | --- |
| [`func_80001050_1C50`](../src.us/core/1050.c#L439) | 3 | `0x001C50` | `0x001C50` | `func_80001190_1D90` |
| [`func_8000108C_1C8C`](../src.us/core/1050.c#L445) | 3 | `0x001C8C` | `0x001C8C` | `checkForRumblePak` |
| [`func_800010C4_1CC4`](../src.us/core/1050.c#L451) | 4 | `0x001CC4` | `0x001CC4` | `func_80001190_1D90` |
| [`func_80001108_1D08`](../src.us/core/1050.c#L458) | 2 | `0x001D08` | `0x001D08` | `func_8000F6B0_102B0` |
| [`func_80001144_1D44`](../src.us/core/1050.c#L463) | 4 | `0x001D44` | `0x001D44` | `func_800EBD5C_FAD0C` |
| [`osViExtendVStart`](../src.us/core/1050.c#L527) | 1 | `0x002000` | `0x002000` | `func_802D4F50_18DA60` |
| [`func_80002A88_3688`](../src.us/core/1050.c#L1067) | 1 | `0x003688` | `0x003688` | `ShowSelectSlotScreen` |
| [`guess_saveHighScores`](../src.us/core/1050.c#L1123) | 4 | `0x003904` | `0x003904` | `func_80002EF8_3AF8` |
| [`func_80002D58_3958`](../src.us/core/1050.c#L1131) | 4 | `0x003958` | `0x003958` | `func_80002EF8_3AF8` |
| [`func_80002ED4_3AD4`](../src.us/core/1050.c#L1173) | 1 | `0x003AD4` | `0x003AD4` | `func_80002EF8_3AF8` |
| [`isButtonNewlyPressed`](../src.us/core/1050.c#L1370) | 3 | `0x004184` | `0x004184` | `func_80017CA4_188A4` |
| [`setRandomSeed`](../src.us/core/1050.c#L1455) | 1 | `0x0044D4` | `0x0044D4` | `doOutsideGameplayLoop` |
| [`func_800038E0_44E0`](../src.us/core/1050.c#L1460) | 4 | `0x0044E0` | `0x0044E0` | `func_80013B48_14748` |
| [`func_800047D0_53D0`](../src.us/core/53D0.c#L6) | 0 | `0x0053D0` | `0x0053D0` | `func_8000EFB8_FBB8` |
| [`func_800047FC_53FC`](../src.us/core/53F0.c#L44) | 1 | `0x0053FC` | `0x0053FC` | `func_800A3490_B2440` |
| [`func_800048B8_54B8`](../src.us/core/53F0.c#L74) | 3 | `0x0054B8` | `0x0054B8` | `func_80070440_7F3F0` |
| [`func_800048E8_54E8`](../src.us/core/53F0.c#L82) | 3 | `0x0054E8` | `0x0054E8` | `func_80070440_7F3F0` |
| [`func_80004918_5518`](../src.us/core/53F0.c#L91) | 3 | `0x005518` | `0x005518` | `func_80070440_7F3F0` |
| [`leoInitUnit_atten`](../src.us/core/53F0.c#L166) | 1 | `0x005824` | `0x005824` | `func_80004AEC_56EC` |
| [`func_80004C8C_588C`](../src.us/core/53F0.c#L181) | 1 | `0x00588C` | `0x00588C` | `func_80011E14_12A14` |
| [`func_80004CC8_58C8`](../src.us/core/53F0.c#L185) | 3 | `0x0058C8` | `0x0058C8` | `func_800050C4_5CC4` |
| [`func_80004D38_5938`](../src.us/core/53F0.c#L191) | 2 | `0x005938` | `0x005938` | `func_800050C4_5CC4` |
| [`func_8000505C_5C5C`](../src.us/core/53F0.c#L224) | 3 | `0x005C5C` | `0x005C5C` | `func_80005654_6254` |
| [`func_800050C4_5CC4`](../src.us/core/53F0.c#L230) | 4 | `0x005CC4` | `0x005CC4` | `func_80005654_6254` |
| [`func_80005654_6254`](../src.us/core/53F0.c#L310) | 3 | `0x006254` | `0x006254` | `func_800056A8_62A8` |
| [`func_800056A8_62A8`](../src.us/core/53F0.c#L316) | 1 | `0x0062A8` | `0x0062A8` | `func_80006DDC_79DC` |
| [`func_800056D0_62D0`](../src.us/core/53F0.c#L320) | 3 | `0x0062D0` | `0x0062D0` | `func_80013818_14418` |
| [`func_80006520_7120`](../src.us/core/53F0.c#L591) | 3 | `0x007120` | `0x007120` | `func_8013001C_13EFCC` |
| [`func_800065A4_71A4`](../src.us/core/53F0.c#L598) | 2 | `0x0071A4` | `0x0071A4` | `func_800FD218_10C1C8` |
| [`setFullResolution`](../src.us/core/53F0.c#L684) | 2 | `0x00795C` | `0x00795C` | `func_80006DDC_79DC` |
| [`setGameplayResolution`](../src.us/core/53F0.c#L689) | 2 | `0x007984` | `0x007984` | `func_80006DDC_79DC` |
| [`func_80006DAC_79AC`](../src.us/core/53F0.c#L695) | 4 | `0x0079AC` | `0x0079AC` | `func_80003064_3C64` |
| [`func_8000726C_7E6C`](../src.us/core/53F0.c#L851) | 1 | `0x007E6C` | `0x007EA4` | `func_80004A38_5638` |
| [`func_800073B8_7FB8`](../src.us/core/53F0.c#L871) | 3 | `0x007FB8` | `0x007FF0` | `func_80017CA4_188A4` |
| [`func_800074F4_80F4`](../src.us/core/53F0.c#L922) | 4 | `0x0080F4` | `0x00812C` | `func_80071F28_80ED8` |
| [`func_80007548_8148`](../src.us/core/53F0.c#L931) | 3 | `0x008148` | `0x008180` | `func_80070440_7F3F0` |
| [`func_80007690_8290`](../src.us/core/53F0.c#L981) | 3 | `0x008290` | `0x0082C8` | `func_802D4CD0_318E20` |
| [`SetObjective`](../src.us/core/53F0.c#L988) | 4 | `0x0082D4` | `0x00830C` | `func_802D4DCC_2B71FC` |
| [`func_800078B8_84B8`](../src.us/core/53F0.c#L1036) | 1 | `0x0084B8` | `0x0084F0` | `func_800081D4_8DD4` |
| [`func_800078CC_84CC`](../src.us/core/53F0.c#L1040) | 1 | `0x0084CC` | `0x008504` | `func_800756DC_8468C` |
| [`func_800078E4_84E4`](../src.us/core/53F0.c#L1044) | 1 | `0x0084E4` | `0x00851C` | `func_80074970_83920` |
| [`func_80008C18_9818`](../src.us/core/53F0.c#L1489) | 3 | `0x009818` | `0x009850` | `doOutsideGameplayLoop` |
| [`func_8000C6B8_D2B8`](../src.us/core/AD60.c#L797) | 1 | `0x00D2B8` | `0x00D2E8` | `func_80017B08_18708` |
| [`func_8000C6C4_D2C4`](../src.us/core/AD60.c#L801) | 1 | `0x00D2C4` | `0x00D2F4` | `func_80017CA4_188A4` |
| [`func_8000C764_D364`](../src.us/core/AD60.c#L831) | 1 | `0x00D364` | `0x00D394` | `func_8007C8BC_16497C` |
| [`setProjectionDimensions`](../src.us/core/E830.c#L188) | 2 | `0x00F0B0` | `0x00F0E0` | `func_80009F18_AB18` |
| [`sourceTaggedPrintF`](../src.us/core/FD80.c#L42) | 0 | `0x00FB00` | `0x00FB30` | `debug_printModelSegmentEnd` |
| [`func_8000EF98_FB98`](../src.us/core/FD80.c#L55) | 2 | `0x00FB98` | `0x00FBC8` | `func_8000EFB8_FBB8` |
| [`func_8000F190_FD90`](../src.us/core/FD80.c#L100) | 4 | `0x00FD90` | `0x00FDC0` | `func_80006DDC_79DC` |
| [`func_8000F1E8_FDE8`](../src.us/core/FD80.c#L107) | 2 | `0x00FDE8` | `0x00FE18` | `destroyThreadIfMessageInQueue` |
| [`func_8000F5A8_101A8`](../src.us/core/FD80.c#L174) | 4 | `0x0101A8` | `0x0101D8` | `func_800129FC_135FC` |
| [`func_8000F618_10218`](../src.us/core/FD80.c#L182) | 3 | `0x010218` | `0x010248` | `func_8000FE50_10A50` |
| [`setVideoInterfaceXSize`](../src.us/core/FD80.c#L189) | 3 | `0x010248` | `0x010278` | `setFullResolution` |
| [`setVideoInterfaceYSize`](../src.us/core/FD80.c#L195) | 3 | `0x01027C` | `0x0102AC` | `setFullResolution` |
| [`func_8000FEF0_10AF0`](../src.us/core/FD80.c#L408) | 3 | `0x010AF0` | `0x010B20` | `func_8000FF40_10B40` |
| [`func_8000FF40_10B40`](../src.us/core/FD80.c#L414) | 3 | `0x010B40` | `0x010B70` | `func_80000ED4_1AD4` |
| [`func_8000FF88_10B88`](../src.us/core/FD80.c#L422) | 1 | `0x010B88` | `0x010BB8` | `func_80000ED4_1AD4` |
| [`func_800101F0_10DF0`](../src.us/core/loader.c#L178) | 1 | `0x010DF0` | `0x010E20` | `func_8000CDFC_D9FC` |
| [`func_80010228_10E28`](../src.us/core/loader.c#L182) | 4 | `0x010E28` | `0x010E58` | `func_80010290_10E90` |
| [`func_80010420_11020`](../src.us/core/loader.c#L251) | 1 | `0x011020` | `0x011050` | `func_80010444_11044` |
| [`func_80010490_11090`](../src.us/core/loader.c#L265) | 1 | `0x011090` | `0x0110C0` | `loadLevelData` |
| [`loadFrontendData`](../src.us/core/loader.c#L621) | 4 | `0x0121F4` | `0x012224` | `func_80006DDC_79DC` |
| [`func_80011674_12274`](../src.us/core/loader.c#L628) | 3 | `0x012274` | `0x0122A4` | `func_800071D8_7DD8` |
| [`func_800117D8_123D8`](../src.us/core/loader.c#L649) | 4 | `0x0123D8` | `0x012408` | `func_800071D8_7DD8` |
| [`__osInitialize_emu`](../src.us/core/loader.c#L668) | 1 | `0x0124E4` | `0x012514` | `func_80006DDC_79DC` |
| [`func_800119A8_125A8`](../src.us/core/loader.c#L697) | 4 | `0x0125A8` | `0x0125D8` | `func_80011D24_12924` |
| [`func_800119F4_125F4`](../src.us/core/loader.c#L705) | 3 | `0x0125F4` | `0x012624` | `func_80011D6C_1296C` |
| [`func_80011A40_12640`](../src.us/core/loader.c#L712) | 3 | `0x012640` | `0x012670` | `func_80011D6C_1296C` |
| [`func_80011AC8_126C8`](../src.us/core/loader.c#L718) | 3 | `0x0126C8` | `0x0126F8` | `func_80011D24_12924` |
| [`func_80011B14_12714`](../src.us/core/loader.c#L724) | 3 | `0x012714` | `0x012744` | `func_80011DBC_129BC` |
| [`func_80011B60_12760`](../src.us/core/loader.c#L730) | 3 | `0x012760` | `0x012790` | `func_80011DBC_129BC` |
| [`func_80011BE8_127E8`](../src.us/core/loader.c#L736) | 3 | `0x0127E8` | `0x012818` | `func_80011D24_12924` |
| [`debug_printModelSegmentStart`](../src.us/core/loader.c#L742) | 2 | `0x012834` | `0x012864` | `func_80011D24_12924` |
| [`func_80011F90_12B90`](../src.us/core/loader.c#L829) | 1 | `0x012B90` | `0x012BC0` | `func_80012000_12C00` |
| [`func_80011FAC_12BAC`](../src.us/core/loader.c#L833) | 1 | `0x012BAC` | `0x012BDC` | `func_80012000_12C00` |
| [`func_80011FC8_12BC8`](../src.us/core/loader.c#L837) | 1 | `0x012BC8` | `0x012BF8` | `func_80012000_12C00` |
| [`func_80011FE4_12BE4`](../src.us/core/loader.c#L841) | 1 | `0x012BE4` | `0x012C14` | `func_80012000_12C00` |
| [`func_80012E88_13A88`](../src.us/core/12C80.c#L921) | 3 | `0x013A88` | `0x013AB8` | `func_80012EC4_13AC4` |
| [`func_800132CC_13ECC`](../src.us/core/12C80.c#L997) | 4 | `0x013ECC` | `0x013EFC` | `func_80075D58_46208` |
| [`func_80013314_13F14`](../src.us/core/12C80.c#L1005) | 1 | `0x013F14` | `0x013F44` | `func_800A6FD4_B5F84` |
| [`func_80013410_14010`](../src.us/core/12C80.c#L1041) | 4 | `0x014010` | `0x014040` | `func_80015BCC_167CC` |
| [`__dummy`](../src.us/core/12C80.c#L1049) | 0 | `0x014058` | `0x014088` | `func_80075AA4_84A54` |
| [`func_80013460`](../src.us/core/12C80.c#L1052) | 0 | `0x014060` | `0x014090` | `func_80076390_85340` |
| [`func_80013468_14068`](../src.us/core/12C80.c#L1055) | 4 | `0x014068` | `0x014098` | `func_800F1134_1000E4` |
| [`func_800134CC_140CC`](../src.us/core/12C80.c#L1063) | 4 | `0x0140CC` | `0x0140FC` | `ShowHighScores` |
| [`func_80013514_14114`](../src.us/core/12C80.c#L1071) | 4 | `0x014114` | `0x014144` | `ShowIntroTextCrawl` |
| [`func_8001355C_1415C`](../src.us/core/12C80.c#L1079) | 4 | `0x01415C` | `0x01418C` | `ShowDmaLogoScreen` |
| [`playMapMusic`](../src.us/core/12C80.c#L1090) | 4 | `0x0141AC` | `0x0141DC` | `doOutsideGameplayLoop` |
| [`playInventoryMusic`](../src.us/core/12C80.c#L1098) | 4 | `0x0141F4` | `0x014224` | `doOutsideGameplayLoop` |
| [`func_8001363C_1423C`](../src.us/core/12C80.c#L1106) | 4 | `0x01423C` | `0x01426C` | `ShowTransitionToNextLevel` |
| [`func_80013684_14284`](../src.us/core/12C80.c#L1114) | 4 | `0x014284` | `0x0142B4` | `DoGameCompletedSequence` |
| [`func_800136CC_142CC`](../src.us/core/12C80.c#L1122) | 1 | `0x0142CC` | `0x0142FC` | `func_800AEC34_BDBE4` |
| [`func_800136F0_142F0`](../src.us/core/12C80.c#L1126) | 2 | `0x0142F0` | `0x014320` | `func_8007290C_15A9CC` |
| [`func_800137AC_143AC`](../src.us/core/12C80.c#L1152) | 1 | `0x0143AC` | `0x0143DC` | `ShowGameOverScreen` |
| [`func_800137D8`](../src.us/core/12C80.c#L1159) | 0 | `0x0143D8` | `0x014408` | `func_80078D68_160E28` |
| [`func_800137E0`](../src.us/core/12C80.c#L1162) | 0 | `0x0143E0` | `0x014410` | `func_80078D68_160E28` |
| [`n_alSynFreeFX`](../src.us/core/12C80.c#L1165) | 0 | `0x0143E8` | `0x014418` | `DrawVtxBufferWater` |
| [`func_800137F0_143F0`](../src.us/core/12C80.c#L1168) | 2 | `0x0143F0` | `0x014420` | `func_800EC484_FB434` |
| [`func_80013810_14410`](../src.us/core/12C80.c#L1174) | 0 | `0x014410` | `0x014440` | `func_8008CF2C_174FEC` |
| [`func_80013E44_14A44`](../src.us/core/12C80.c#L1342) | 2 | `0x014A44` | `0x014A74` | `func_80013FC4_14BC4` |
| [`func_80014180_14D80`](../src.us/core/12C80.c#L1441) | 3 | `0x014D80` | `0x014DB0` | `func_8010B804_11A7B4` |
| [`func_80015380_15F80`](../src.us/core/12C80.c#L1854) | 0 | `0x015F80` | `0x015FB0` | `func_80018D7C_1997C` |
| [`func_80015388_15F88`](../src.us/core/12C80.c#L1857) | 3 | `0x015F88` | `0x015FB8` | `func_80077B94_15FC54` |
| [`func_80015674_16274`](../src.us/core/12C80.c#L1918) | 2 | `0x016274` | `0x0162A4` | `func_80113CEC_122C9C` |
| [`func_8001593C_1653C`](../src.us/core/12C80.c#L1995) | 0 | `0x01653C` | `0x01656C` | `func_80005B84_6784` |
| [`func_80016B38_17738`](../src.us/core/12C80.c#L2444) | 2 | `0x017738` | `0x017768` | `func_80015C94_16894` |
| [`func_80016B74_17774`](../src.us/core/12C80.c#L2449) | 4 | `0x017774` | `0x0177A4` | `func_80015C94_16894` |
| [`func_80017AE0_186E0`](../src.us/core/17EE0.c#L290) | 4 | `0x0186E0` | `0x018710` | `func_80070440_7F3F0` |
| [`func_80017BF8_187F8`](../src.us/core/17EE0.c#L319) | 3 | `0x0187F8` | `0x018828` | `DrawDialoguePortrait` |
| [`func_80018A58_19658`](../src.us/core/17EE0.c#L539) | 3 | `0x019658` | `0x019688` | `func_8007CAA8_164B68` |
| [`func_80018AA0_196A0`](../src.us/core/17EE0.c#L546) | 3 | `0x0196A0` | `0x0196D0` | `func_80082B50_16AC10` |
| [`func_80018AC8_196C8`](../src.us/core/17EE0.c#L553) | 3 | `0x0196C8` | `0x0196F8` | `func_8001A828_1B428` |
| [`func_80018D58_19958`](../src.us/core/17EE0.c#L612) | 2 | `0x019958` | `0x019988` | `func_8009811C_A70CC` |
| [`func_8001A024_1AC24`](../src.us/core/17EE0.c#L836) | 4 | `0x01AC24` | `0x01AC54` | `func_80017CA4_188A4` |
| [`func_8001A114_1AD14`](../src.us/core/17EE0.c#L858) | 1 | `0x01AD14` | `0x01AD44` | `func_8007FC74_167D34` |
| [`func_8001A130_1AD30`](../src.us/core/17EE0.c#L862) | 2 | `0x01AD30` | `0x01AD60` | `func_8008D900_1759C0` |
| [`func_8001A500_1B100`](../src.us/core/1B100.c#L314) | 4 | `0x01B100` | `0x01B130` | `func_80070440_7F3F0` |
| [`alUnlink`](../src.us/libultra/sl.c#L7) | 4 | `0x01B940` | `0x01B970` | `func_80000B14_1714` |
| [`alClose`](../src.us/libultra/sl.c#L27) | 3 | `0x01B994` | `0x01B9C4` | `func_80000730_1330` |
| [`alInit`](../src.us/libultra/sl.c#L35) | 3 | `0x01B9CC` | `0x01B9FC` | `func_80000450_1050` |
| [`osScGetCmdQ`](../src.us/libultra/sched.c#L162) | 1 | `0x01C460` | — | `func_8000091C_151C` |
| [`osAiGetLength`](../src.us/libultra/aigetlen.c#L16) | 1 | `0x01C8E0` | — | `func_8000091C_151C` |
| [`_timeToSamples`](../src.us/libultra/synthesizer.c#L300) | 1 | `0x01C8F8` | — | `alSynSetVol` |
| [`_freePVoice`](../src.us/libultra/synthesizer.c#L279) | 2 | `0x01C950` | — | `alEnvmixerPull` |
| [`__freeParam`](../src.us/libultra/synthesizer.c#L257) | 3 | `0x01C9E8` | — | `alEnvmixerPull` |
| [`osSyncPrintf`](../src.us/libultra/syncprintf.c#L93) | 2 | `0x01D86C` | — | `checkForRumblePak` |
| [`__ull_rshift`](../src.us/libultra/ll.c#L5) | 1 | `0x01DDA0` | — | `guess_prepareToSaveGame` |
| [`__ull_div`](../src.us/libultra/ll.c#L13) | 1 | `0x01DE08` | — | `debug_drawTimingGraphBars` |
| [`__ll_lshift`](../src.us/libultra/ll.c#L17) | 1 | `0x01DE44` | — | `guess_loadSavedGame` |
| [`__ll_div`](../src.us/libultra/ll.c#L25) | 1 | `0x01DEAC` | — | `func_801269BC_13596C` |
| [`__ll_mul`](../src.us/libultra/ll.c#L29) | 1 | `0x01DF08` | — | `debug_drawTimingGraphBars` |
| [`coss`](../src.us/libultra/coss.c#L44) | 1 | `0x01E550` | — | `func_800039D0_45D0` |
| [`guOrtho`](../src.us/libultra/ortho.c#L38) | 3 | `0x01E744` | — | `func_800053A0_5FA0` |
| [`guLookAt`](../src.us/libultra/lookat.c#L78) | 3 | `0x01EA68` | — | `func_80005844_6444` |
| [`guRotate`](../src.us/libultra/rotate.c#L69) | 3 | `0x01EC74` | — | `func_80005C5C_685C` |
| [`guPerspective`](../src.us/libultra/perspective.c#L53) | 3 | `0x01F190` | — | `func_8000E53C_F13C` |
| [`osPiGetStatus`](../src.us/libultra/pigetstat.c#L11) | 1 | `0x0202E0` | — | `func_8000FFC0_10BC0` |
| [`alSndpSetSound`](../src.us/libultra/sndpsetsound.c#L29) | 1 | `0x020420` | — | `func_8001286C_1346C` |
| [`alSndpGetState`](../src.us/libultra/sndpgetstate.c#L27) | 2 | `0x020440` | — | `func_8001286C_1346C` |
| [`alSeqFileNew`](../src.us/libultra/bnkf.c#L38) | 4 | `0x0206A8` | — | `func_80012A74_13674` |
| [`__setUsptFromTempo`](../src.us/libultra/csplayer.c#L879) | 4 | `0x020760` | — | `__CSPHandleMetaMsg` |
| [`alSeqpSetBank`](../src.us/libultra/seqpsetbank.c#L27) | 4 | `0x022030` | — | `func_80012EC4_13AC4` |
| [`alSeqpSetSeq`](../src.us/libultra/seqpsetseq.c#L29) | 4 | `0x022B30` | — | `func_80012EC4_13AC4` |
| [`alSeqpSetVol`](../src.us/libultra/seqpsetvol.c#L27) | 4 | `0x022B70` | — | `func_80012EC4_13AC4` |
| [`alSeqpPlay`](../src.us/libultra/seqpplay.c#L30) | 3 | `0x022BB0` | — | `func_80012EC4_13AC4` |
| [`alSndpSetPriority`](../src.us/libultra/sndpsetpriority.c#L29) | 2 | `0x022C80` | — | `func_80013B48_14748` |
| [`alSeqpStop`](../src.us/libultra/seqpstop.c#L29) | 3 | `0x022EA0` | — | `func_80013E64_14A64` |
| [`guLookAtReflect`](../src.us/libultra/lookatref.c#L105) | 4 | `0x023410` | — | `func_80075D58_46208` |
| [`guAlign`](../src.us/libultra/align.c#L72) | 3 | `0x023650` | — | `func_80121EB4_130E64` |
| [`guScale`](../src.us/libultra/scale.c#L29) | 3 | `0x023794` | — | `func_800770D8_86088` |
| [`guRotateRPY`](../src.us/libultra/rotateRPY.c#L55) | 3 | `0x02392C` | — | `func_80131858_140808` |
| [`guMtxXFMF`](../src.us/libultra/mtxcatf.c#L61) | 3 | `0x023980` | — | `guMtxXFML` |
| [`guMtxXFML`](../src.us/libultra/mtxcatl.c#L53) | 3 | `0x023B90` | — | `func_800FEDBC_10DD6C` |
| [`alSynDelete`](../src.us/libultra/syndelete.c#L27) | 1 | `0x023C50` | — | `alClose` |
| [`osSpTaskStartGo`](../src.us/libultra/sptask.c#L82) | 2 | `0x024A3C` | — | `__scExec` |
| [`osSpTaskYield`](../src.us/libultra/sptaskyield.c#L8) | 1 | `0x024B30` | — | `__scHandleRetrace` |
| [`alSaveNew`](../src.us/libultra/drvrNew.c#L291) | 3 | `0x024C40` | — | `alSynNew` |
| [`alMainBusNew`](../src.us/libultra/drvrNew.c#L283) | 4 | `0x024C84` | — | `alSynNew` |
| [`alAuxBusNew`](../src.us/libultra/drvrNew.c#L275) | 4 | `0x024CD8` | — | `alSynNew` |
| [`osPiGetCmdQueue`](../src.us/libultra/pigetcmdq.c#L8) | 4 | `0x0273A0` | — | `osPiStartDma` |
| [`__osSiCreateAccessQueue`](../src.us/libultra/siacs.c#L13) | 3 | `0x027740` | — | `osContInit` |
| [`__osSiGetAccess`](../src.us/libultra/siacs.c#L19) | 4 | `0x027790` | — | `osMotorStop` |
| [`__osSiRelAccess`](../src.us/libultra/siacs.c#L27) | 1 | `0x0277D4` | — | `osMotorStop` |
| [`osGetThreadPri`](../src.us/libultra/getthreadpri.c#L8) | 3 | `0x0293A0` | — | `osCreateViManager` |
| [`__osViGetCurrentContext`](../src.us/libultra/vigetcurrcontext.c#L11) | 1 | `0x029500` | — | `viMgrMain` |
| [`__osPiCreateAccessQueue`](../src.us/libultra/piacs.c#L13) | 3 | `0x029A60` | — | `osCreatePiManager` |
| [`__initChanState`](../src.us/libultra/seqplayer.c#L1174) | 4 | `0x02BA04` | — | `alCSPNew` |
| [`__osSpGetStatus`](../src.us/libultra/spgetstat.c#L11) | 1 | `0x02CFA0` | — | `osSpTaskYielded` |
| [`__osSpSetStatus`](../src.us/libultra/spsetstat.c#L11) | 1 | `0x02D2C0` | — | `osSpTaskLoad` |
| [`alFxParam`](../src.us/libultra/reverb.c#L156) | 4 | `0x02DD14` | — | `alSynAllocFX` |
| [`__osResetGlobalIntMask`](../src.us/libultra/resetglobalintmask.c#L7) | 3 | `0x02E240` | — | `__osDevMgrMain` |
| [`osEPiRawWriteIo`](../src.us/libultra/epirawwrite.c#L11) | 4 | `0x02E2A0` | — | `__osDevMgrMain` |
| [`__osSetGlobalIntMask`](../src.us/libultra/setglobalintmask.c#L7) | 3 | `0x02E340` | — | `__osDevMgrMain` |
| [`osYieldThread`](../src.us/libultra/yieldthread.c#L8) | 4 | `0x02E390` | — | `__osDevMgrMain` |
| [`alSeqSetLoc`](../src.us/libultra/seq.c#L280) | 3 | `0x02E3FC` | — | `__postNextSeqEvent` |
| [`alSeqGetTicks`](../src.us/libultra/seq.c#L275) | 1 | `0x02E418` | — | `__postNextSeqEvent` |
| [`read16`](../src.us/libultra/seq.c#L300) | 4 | `0x02E8F8` | — | `alSeqNew` |
| [`alSynSetPriority`](../src.us/libultra/synsetpriority.c#L27) | 1 | `0x02EA00` | — | `__seqpReleaseVoice` |

### Gameplay / Frontend

| Function | C lines | US ROM | EU ROM | Example caller |
| --- | ---: | ---: | ---: | --- |
| [`func_80071738_41BE8`](../src.us/overlay_gameplay/frontend/40720.c#L845) | 4 | `0x041BE8` | `0x041C18` | `DoBootToStartMenuSequence` |
| [`func_80076FD8_47488`](../src.us/overlay_gameplay/frontend/40720.c#L2831) | 1 | `0x047488` | — | `DoBootToStartMenuSequence` |
| [`func_8007EB98_4F048`](../src.us/overlay_gameplay/frontend/4DC90.c#L470) | 1 | `0x04F048` | `0x04F808` | `func_8007D91C_4DDCC` |
| [`func_8007EBB0_4F060`](../src.us/overlay_gameplay/frontend/4DC90.c#L474) | 0 | `0x04F060` | `0x04F820` | `func_8007EA0C_4EEBC` |
| [`func_8007F3EC_4F89C`](../src.us/overlay_gameplay/frontend/4DC90.c#L659) | 2 | `0x04F89C` | `0x05005C` | `func_8007D7E0_4DC90` |
| [`func_8007FBC8_50078`](../src.us/overlay_gameplay/frontend/4DC90.c#L839) | 4 | `0x050078` | `0x050838` | `func_8007E12C_4E5DC` |
| [`func_8008098C_50E3C`](../src.us/overlay_gameplay/frontend/4DC90.c#L1158) | 4 | `0x050E3C` | `0x0515FC` | `func_8007E12C_4E5DC` |
| [`func_800823C0_52870`](../src.us/overlay_gameplay/frontend/52690.c#L64) | 0 | `0x052870` | `0x053030` | `ShowTransitionToNextLevel` |
| [`func_800823C8_52878`](../src.us/overlay_gameplay/frontend/52690.c#L69) | 0 | `0x052878` | `0x053038` | `ShowTransitionToNextLevel` |
| [`MultiplyMatrixWithVec3f`](../src.us/overlay_gameplay/frontend/52690.c#L397) | 3 | `0x053AC0` | `0x054280` | `func_800838E0_53D90` |
| [`GetVec3fCrossProduct`](../src.us/overlay_gameplay/frontend/52690.c#L404) | 3 | `0x053B54` | `0x054314` | `func_800838E0_53D90` |
| [`DivideVec3fByScalar`](../src.us/overlay_gameplay/frontend/52690.c#L411) | 3 | `0x053BC4` | `0x054384` | `NormalizeVec3f` |
| [`GetSquaredMagnitude`](../src.us/overlay_gameplay/frontend/52690.c#L418) | 4 | `0x053BEC` | `0x0543AC` | `GetMagnitude` |
| [`GetMagnitude`](../src.us/overlay_gameplay/frontend/52690.c#L426) | 4 | `0x053C14` | `0x0543D4` | `NormalizeVec3f` |
| [`SubtractVec3f`](../src.us/overlay_gameplay/frontend/52690.c#L452) | 3 | `0x053D00` | `0x0544C0` | `func_800847E4_54C94` |
| [`AddVec3f`](../src.us/overlay_gameplay/frontend/52690.c#L459) | 3 | `0x053D34` | `0x0544F4` | `func_800847E4_54C94` |
| [`MultiplyVec3fByScalar`](../src.us/overlay_gameplay/frontend/52690.c#L466) | 3 | `0x053D68` | `0x054528` | `func_800847E4_54C94` |
| [`func_800840C4_54574`](../src.us/overlay_gameplay/frontend/52690.c#L725) | 4 | `0x054574` | `0x054D34` | `func_8008472C_54BDC` |
| [`func_8008DDF0_5E2A0`](../src.us/overlay_gameplay/frontend/52690.c#L3790) | 4 | `0x05E2A0` | `0x05EA60` | `func_8008FE98_60348` |
| [`func_8008DE44_5E2F4`](../src.us/overlay_gameplay/frontend/52690.c#L3799) | 2 | `0x05E2F4` | `0x05EAB4` | `func_8008EB20_5EFD0` |
| [`func_8008DE7C_5E32C`](../src.us/overlay_gameplay/frontend/52690.c#L3806) | 2 | `0x05E32C` | `0x05EAEC` | `func_8008EAB0_5EF60` |
| [`func_8008DEB8_5E368`](../src.us/overlay_gameplay/frontend/52690.c#L3813) | 3 | `0x05E368` | `0x05EB28` | `func_8008EAB0_5EF60` |
| [`func_8008DF08_5E3B8`](../src.us/overlay_gameplay/frontend/52690.c#L3821) | 2 | `0x05E3B8` | `0x05EB78` | `func_8008EB20_5EFD0` |
| [`func_8008EAB0_5EF60`](../src.us/overlay_gameplay/frontend/52690.c#L3995) | 4 | `0x05EF60` | `0x05F720` | `func_8008EB20_5EFD0` |
| [`func_8008FA60_5FF10`](../src.us/overlay_gameplay/frontend/52690.c#L4302) | 4 | `0x05FF10` | `0x0606D0` | `func_8008D98C_5DE3C` |
| [`func_8008FD9C_6024C`](../src.us/overlay_gameplay/frontend/52690.c#L4369) | 2 | `0x06024C` | `0x060A0C` | `func_8007D91C_4DDCC` |

### Gameplay / Outside

| Function | C lines | US ROM | EU ROM | Example caller |
| --- | ---: | ---: | ---: | --- |
| [`func_80070FB8_7FF68`](../src.us/overlay_gameplay/outside/7F220.c#L340) | 2 | `0x07FF68` | `0x080AC8` | `DrawScene` |
| [`func_800710D4_80084`](../src.us/overlay_gameplay/outside/7F220.c#L347) | 2 | `0x080084` | `0x080BE4` | `func_80071178_80128` |
| [`func_80071148_800F8`](../src.us/overlay_gameplay/outside/7F220.c#L352) | 4 | `0x0800F8` | `0x080C58` | `func_800ED78C_FC73C` |
| [`func_800720B8_81068`](../src.us/overlay_gameplay/outside/7F220.c#L830) | 3 | `0x081068` | `0x081BC8` | `doOutsideGameplayLoop` |
| [`func_80073B30_82AE0`](../src.us/overlay_gameplay/outside/cheats.c#L336) | 2 | `0x082AE0` | `0x083640` | `func_80073B78_82B28` |
| [`func_800744E0_83490`](../src.us/overlay_gameplay/outside/missions.c#L250) | 1 | `0x083490` | `0x083FF0` | `func_80075148_840F8` |
| [`func_80074500_834B0`](../src.us/overlay_gameplay/outside/missions.c#L256) | 3 | `0x0834B0` | `0x084010` | `func_80074578_83528` |
| [`func_8007452C_834DC`](../src.us/overlay_gameplay/outside/missions.c#L265) | 3 | `0x0834DC` | `0x08403C` | `func_80074578_83528` |
| [`func_80074558_83508`](../src.us/overlay_gameplay/outside/missions.c#L274) | 2 | `0x083508` | `0x084068` | `func_8007463C_835EC` |
| [`func_800745F0_835A0`](../src.us/overlay_gameplay/outside/missions.c#L301) | 2 | `0x0835A0` | `0x084100` | `func_8007463C_835EC` |
| [`func_80074768_83718`](../src.us/overlay_gameplay/outside/missions.c#L341) | 2 | `0x083718` | `0x084278` | `func_800756DC_8468C` |
| [`func_8007562C_845DC`](../src.us/overlay_gameplay/outside/missions.c#L739) | 4 | `0x0845DC` | `0x08513C` | `func_800AE588_BD538` |
| [`func_80076208_851B8`](../src.us/overlay_gameplay/outside/missions.c#L1112) | 1 | `0x0851B8` | `0x085D18` | `func_8007562C_845DC` |
| [`func_800769A8_85958`](../src.us/overlay_gameplay/outside/857E0.c#L89) | 2 | `0x085958` | `0x0864B8` | `func_80076868_85818` |
| [`func_800786CC_8767C`](../src.us/overlay_gameplay/outside/857E0.c#L681) | 1 | `0x08767C` | `0x0881DC` | `func_80078828_877D8` |
| [`func_800794F8_884A8`](../src.us/overlay_gameplay/outside/857E0.c#L981) | 1 | `0x0884A8` | `0x089008` | `func_80129864_138814` |
| [`func_800800DC_8F08C`](../src.us/overlay_gameplay/outside/884C0.c#L2876) | 0 | `0x08F08C` | `0x08FBEC` | `func_802D7B4C_31BC9C` |
| [`func_80081C84_90C34`](../src.us/overlay_gameplay/outside/884C0.c#L3520) | 3 | `0x090C34` | `0x091794` | `func_80081F18_90EC8` |
| [`func_80085524_944D4`](../src.us/overlay_gameplay/outside/884C0.c#L4818) | 1 | `0x0944D4` | `0x095034` | `func_8008554C_944FC` |
| [`func_80085780_94730`](../src.us/overlay_gameplay/outside/884C0.c#L4884) | 4 | `0x094730` | `0x095290` | `func_802D6890_255FD0` |
| [`func_80085C50_94C00`](../src.us/overlay_gameplay/outside/884C0.c#L4995) | 3 | `0x094C00` | `0x095760` | `func_80085CE0_94C90` |
| [`func_80085DC8_94D78`](../src.us/overlay_gameplay/outside/884C0.c#L5011) | 2 | `0x094D78` | `0x0958D8` | `func_802E43FC_32854C` |
| [`func_80086230_951E0`](../src.us/overlay_gameplay/outside/884C0.c#L5089) | 2 | `0x0951E0` | `0x095D40` | `func_80090D0C_9FCBC` |
| [`func_80087188_96138`](../src.us/overlay_gameplay/outside/884C0.c#L5394) | 1 | `0x096138` | `0x096C98` | `func_8008F8D4_9E884` |
| [`func_8008735C_9630C`](../src.us/overlay_gameplay/outside/884C0.c#L5418) | 2 | `0x09630C` | `0x096E6C` | `func_800873A8_96358` |
| [`func_80087AAC_96A5C`](../src.us/overlay_gameplay/outside/884C0.c#L5600) | 4 | `0x096A5C` | `0x0975BC` | `func_8007383C_827EC` |
| [`func_80087C50_96C00`](../src.us/overlay_gameplay/outside/884C0.c#L5648) | 1 | `0x096C00` | `0x097760` | `func_802D8D84_191894` |
| [`func_80088E10_97DC0`](../src.us/overlay_gameplay/outside/884C0.c#L6044) | 1 | `0x097DC0` | `0x098920` | `func_80088E40_97DF0` |
| [`func_8008D3B0_9C360`](../src.us/overlay_gameplay/outside/9BFF0.c#L646) | 3 | `0x09C360` | `0x09CEC0` | `func_8008D3F4_9C3A4` |
| [`func_8008E0D8_9D088`](../src.us/overlay_gameplay/outside/9BFF0.c#L984) | 4 | `0x09D088` | `0x09DBE8` | `func_800950A8_A4058` |
| [`func_8008E2B4_9D264`](../src.us/overlay_gameplay/outside/9BFF0.c#L1033) | 4 | `0x09D264` | `0x09DDC4` | `func_80093438_A23E8` |
| [`func_8008EDFC_9DDAC`](../src.us/overlay_gameplay/outside/9BFF0.c#L1299) | 1 | `0x09DDAC` | `0x09E90C` | `func_80092EF4_A1EA4` |
| [`func_8008EF1C_9DECC`](../src.us/overlay_gameplay/outside/9BFF0.c#L1319) | 2 | `0x09DECC` | `0x09EA2C` | `func_8008F9E4_9E994` |
| [`func_80091A78_A0A28`](../src.us/overlay_gameplay/outside/9BFF0.c#L2457) | 4 | `0x0A0A28` | `0x0A1588` | `func_80091AC0_A0A70` |
| [`func_80094B80_A3B30`](../src.us/overlay_gameplay/outside/9BFF0.c#L3752) | 3 | `0x0A3B30` | `0x0A4690` | `func_80094BE0_A3B90` |
| [`func_800959F0_A49A0`](../src.us/overlay_gameplay/outside/A49A0.c#L210) | 4 | `0x0A49A0` | `0x0A5500` | `func_80095F08_A4EB8` |
| [`func_8009BDB8_AAD68`](../src.us/overlay_gameplay/outside/AAA70.c#L135) | 3 | `0x0AAD68` | `0x0AB8C8` | `func_8009BF64_AAF14` |
| [`func_8009C458_AB408`](../src.us/overlay_gameplay/outside/AAA70.c#L223) | 2 | `0x0AB408` | `0x0ABF68` | `doOutsideGameplayLoop` |
| [`func_8009C470_AB420`](../src.us/overlay_gameplay/outside/AAA70.c#L228) | 3 | `0x0AB420` | `0x0ABF80` | `DisplayScanner` |
| [`func_8009C4A0_AB450`](../src.us/overlay_gameplay/outside/AAA70.c#L235) | 1 | `0x0AB450` | `0x0ABFB0` | `func_8009D96C_AC91C` |
| [`func_8009C4B0_AB460`](../src.us/overlay_gameplay/outside/AAA70.c#L239) | 2 | `0x0AB460` | `0x0ABFC0` | `func_8009D96C_AC91C` |
| [`func_800A18CC_B087C`](../src.us/overlay_gameplay/outside/AE0E0.c#L728) | 2 | `0x0B087C` | `0x0B13DC` | `func_800A1A18_B09C8` |
| [`func_800A3CD0_B2C80`](../src.us/overlay_gameplay/outside/AE0E0.c#L1328) | 3 | `0x0B2C80` | `0x0B37E0` | `func_80136B50_145B00` |
| [`func_800A5EA8_B4E58`](../src.us/overlay_gameplay/outside/B49C0.c#L133) | 3 | `0x0B4E58` | `0x0B59B8` | `func_800A5F24_B4ED4` |
| [`func_800A5EE8_B4E98`](../src.us/overlay_gameplay/outside/B49C0.c#L140) | 4 | `0x0B4E98` | `0x0B59F8` | `func_80070440_7F3F0` |
| [`func_800A92E0_B8290`](../src.us/overlay_gameplay/outside/B8290.c#L39) | 2 | `0x0B8290` | `0x0B8DF0` | `func_802DA3EC_192EFC` |
| [`func_800A931C_B82CC`](../src.us/overlay_gameplay/outside/B8290.c#L46) | 4 | `0x0B82CC` | `0x0B8E2C` | `func_80094DE0_A3D90` |
| [`func_800AB32C_BA2DC`](../src.us/overlay_gameplay/outside/B8290_tail.c#L45) | 3 | `0x0BA2DC` | `0x0BAE3C` | `func_800AB390_BA340` |
| [`AddToHumanKilledCount`](../src.us/overlay_gameplay/outside/B8290_tail.c#L1410) | 2 | `0x0BD140` | `0x0BDCA0` | `func_80089574_98524` |
| [`IncrementHumanHarvestedCount`](../src.us/overlay_gameplay/outside/B8290_tail.c#L1416) | 2 | `0x0BD170` | `0x0BDCD0` | `func_8008DA24_9C9D4` |
| [`func_800AFBA4_BEB54`](../src.us/overlay_gameplay/outside/trigger.c#L694) | 3 | `0x0BEB54` | `0x0BF6B4` | `func_8007383C_827EC` |
| [`func_800B0A10_BF9C0`](../src.us/overlay_gameplay/outside/BF9C0.c#L130) | 1 | `0x0BF9C0` | `0x0C0520` | `func_800B345C_C240C` |
| [`func_800B0C4C_BFBFC`](../src.us/overlay_gameplay/outside/BF9C0.c#L206) | 3 | `0x0BFBFC` | `0x0C075C` | `func_80082C04_91BB4` |
| [`SetCurrentShieldWallBounds`](../src.us/overlay_gameplay/outside/BF9C0.c#L213) | 1 | `0x0BFC30` | `0x0C0790` | `func_80070440_7F3F0` |
| [`func_800B325C_C220C`](../src.us/overlay_gameplay/outside/BF9C0.c#L1002) | 1 | `0x0C220C` | `0x0C2D6C` | `func_8007D690_8C640` |
| [`func_800B91C8_C8178`](../src.us/overlay_gameplay/outside/BF9C0.c#L2587) | 4 | `0x0C8178` | `0x0C8CD8` | `func_800F1134_1000E4` |
| [`func_800B9954_C8904`](../src.us/overlay_gameplay/outside/BF9C0.c#L2752) | 4 | `0x0C8904` | `0x0C9464` | `func_800B9AC8_C8A78` |
| [`CloseCurrentLevelGates`](../src.us/overlay_gameplay/outside/BF9C0.c#L3898) | 4 | `0x0CC2A4` | `0x0CCE04` | `func_80070440_7F3F0` |
| [`func_800BDDA0_CCD50`](../src.us/overlay_gameplay/outside/BF9C0.c#L4169) | 2 | `0x0CCD50` | `0x0CD8B0` | `func_80070440_7F3F0` |
| [`func_800BDDB4_CCD64`](../src.us/overlay_gameplay/outside/BF9C0.c#L4175) | 2 | `0x0CCD64` | `0x0CD8C4` | `func_80089D04_98CB4` |
| [`func_800BECE0_CDC90`](../src.us/overlay_gameplay/outside/BF9C0.c#L4366) | 1 | `0x0CDC90` | `0x0CE7F0` | `func_800AFD48_BECF8` |
| [`func_800BECF0_CDCA0`](../src.us/overlay_gameplay/outside/BF9C0.c#L4370) | 2 | `0x0CDCA0` | `0x0CE800` | `func_800B0710_BF6C0` |
| [`func_800BED0C_CDCBC`](../src.us/overlay_gameplay/outside/BF9C0.c#L4375) | 2 | `0x0CDCBC` | `0x0CE81C` | `doOutsideGameplayLoop` |
| [`func_800BED24_CDCD4`](../src.us/overlay_gameplay/outside/BF9C0.c#L4380) | 1 | `0x0CDCD4` | `0x0CE834` | `func_800AA340_B92F0` |
| [`func_800C0E80_CFE30`](../src.us/overlay_gameplay/outside/CFE30.c#L353) | 3 | `0x0CFE30` | `0x0D0990` | `func_800C1150_D0100` |
| [`func_800C0F14_CFEC4`](../src.us/overlay_gameplay/outside/CFE30.c#L359) | 3 | `0x0CFEC4` | `0x0D0A24` | `func_800C1150_D0100` |
| [`func_800C0F84_CFF34`](../src.us/overlay_gameplay/outside/CFE30.c#L365) | 3 | `0x0CFF34` | `0x0D0A94` | `func_800C1024_CFFD4` |
| [`func_800C0FAC_CFF5C`](../src.us/overlay_gameplay/outside/CFE30.c#L371) | 1 | `0x0CFF5C` | `0x0D0ABC` | `func_800C0FD4_CFF84` |
| [`func_800C1090_D0040`](../src.us/overlay_gameplay/outside/CFE30.c#L398) | 1 | `0x0D0040` | `0x0D0BA0` | `func_800C25F8_D15A8` |
| [`func_800C10C0_D0070`](../src.us/overlay_gameplay/outside/CFE30.c#L402) | 3 | `0x0D0070` | `0x0D0BD0` | `func_800C3300_D22B0` |
| [`func_800C10F4_D00A4`](../src.us/overlay_gameplay/outside/CFE30.c#L408) | 3 | `0x0D00A4` | `0x0D0C04` | `func_800C3300_D22B0` |
| [`func_800C1128_D00D8`](../src.us/overlay_gameplay/outside/CFE30.c#L414) | 3 | `0x0D00D8` | `0x0D0C38` | `func_800C3300_D22B0` |
| [`func_800C1268_D0218`](../src.us/overlay_gameplay/outside/CFE30.c#L443) | 1 | `0x0D0218` | `0x0D0D78` | `func_800E82AC_F725C` |
| [`func_800C1598_D0548`](../src.us/overlay_gameplay/outside/CFE30.c#L541) | 1 | `0x0D0548` | `0x0D10A8` | `func_800C21F0_D11A0` |
| [`func_800C18D0_D0880`](../src.us/overlay_gameplay/outside/CFE30.c#L625) | 1 | `0x0D0880` | `0x0D13E0` | `func_800C1ECC_D0E7C` |
| [`func_800C4900_D38B0`](../src.us/overlay_gameplay/outside/CFE30.c#L1603) | 2 | `0x0D38B0` | `0x0D4410` | `func_802E43FC_32854C` |
| [`func_800CDD7C_DCD2C`](../src.us/overlay_gameplay/outside/CFE30.c#L4348) | 3 | `0x0DCD2C` | `0x0DD88C` | `ExecuteBlackAdamDestroysBridgeCutscene` |
| [`func_800D05A8_DF558`](../src.us/overlay_gameplay/outside/CFE30.c#L5093) | 1 | `0x0DF558` | `0x0E00B8` | `openCurrentStageGate` |
| [`func_800D0FE0_DFF90`](../src.us/overlay_gameplay/outside/CFE30.c#L5283) | 3 | `0x0DFF90` | `0x0E0AF0` | `func_800D9FF8_E8FA8` |
| [`func_800D19DC_E098C`](../src.us/overlay_gameplay/outside/CFE30.c#L5449) | 2 | `0x0E098C` | `0x0E14EC` | `func_800DA510_E94C0` |
| [`func_800D25A4_E1554`](../src.us/overlay_gameplay/outside/CFE30.c#L5750) | 1 | `0x0E1554` | `0x0E20B4` | `func_802D4DA8_318EF8` |
| [`func_800D4A78_E3A28`](../src.us/overlay_gameplay/outside/CFE30.c#L6300) | 2 | `0x0E3A28` | `0x0E4588` | `func_801238DC_13288C` |
| [`func_800D5588_E4538`](../src.us/overlay_gameplay/outside/CFE30.c#L6509) | 2 | `0x0E4538` | `0x0E5098` | `func_801238DC_13288C` |
| [`func_800D76A8_E6658`](../src.us/overlay_gameplay/outside/CFE30.c#L7159) | 4 | `0x0E6658` | `0x0E71B8` | `func_801238DC_13288C` |
| [`func_800D7FB4_E6F64`](../src.us/overlay_gameplay/outside/CFE30.c#L7330) | 4 | `0x0E6F64` | `0x0E7AC4` | `func_801238DC_13288C` |
| [`func_800D9754_E8704`](../src.us/overlay_gameplay/outside/CFE30.c#L7788) | 2 | `0x0E8704` | `0x0E9264` | `func_800DA260_E9210` |
| [`func_800D9A8C_E8A3C`](../src.us/overlay_gameplay/outside/CFE30.c#L7855) | 3 | `0x0E8A3C` | `0x0E959C` | `func_800D9F60_E8F10` |
| [`func_800D9AD4_E8A84`](../src.us/overlay_gameplay/outside/CFE30.c#L7861) | 3 | `0x0E8A84` | `0x0E95E4` | `func_800DA450_E9400` |
| [`func_800D9C60_E8C10`](../src.us/overlay_gameplay/outside/CFE30.c#L7910) | 2 | `0x0E8C10` | `0x0E9770` | `func_800DA260_E9210` |
| [`func_800D9DD8_E8D88`](../src.us/overlay_gameplay/outside/CFE30.c#L7931) | 2 | `0x0E8D88` | `0x0E98E8` | `func_80129864_138814` |
| [`DrawNonZBufferedEffects`](../src.us/overlay_gameplay/outside/CFE30.c#L8918) | 1 | `0x0EC590` | `0x0ED0F0` | `DrawScene` |
| [`func_800DDDE4_ECD94`](../src.us/overlay_gameplay/outside/CFE30.c#L9176) | 3 | `0x0ECD94` | `0x0ED8F4` | `func_800D0FE0_DFF90` |
| [`func_800DDE1C_ECDCC`](../src.us/overlay_gameplay/outside/CFE30.c#L9183) | 2 | `0x0ECDCC` | `0x0ED92C` | `func_800AA340_B92F0` |
| [`func_800DDE54_ECE04`](../src.us/overlay_gameplay/outside/CFE30.c#L9191) | 2 | `0x0ECE04` | `0x0ED964` | `func_800D0C00_DFBB0` |
| [`func_800DDE90_ECE40`](../src.us/overlay_gameplay/outside/CFE30.c#L9197) | 3 | `0x0ECE40` | `0x0ED9A0` | `func_800D0614_DF5C4` |
| [`func_800DDEE0_ECE90`](../src.us/overlay_gameplay/outside/CFE30.c#L9204) | 2 | `0x0ECE90` | `0x0ED9F0` | `func_800AA340_B92F0` |
| [`func_800DE9B8_ED968`](../src.us/overlay_gameplay/outside/CFE30.c#L9339) | 1 | `0x0ED968` | `0x0EE4C8` | `func_80091AC0_A0A70` |
| [`func_800DEED0_EDE80`](../src.us/overlay_gameplay/outside/CFE30.c#L9414) | 1 | `0x0EDE80` | `0x0EE9E0` | `func_800E1F70_F0F20` |
| [`func_800DFA34_EE9E4`](../src.us/overlay_gameplay/outside/CFE30.c#L9569) | 3 | `0x0EE9E4` | `0x0EF544` | `func_8008AAFC_99AAC` |
| [`func_800DFE68_EEE18`](../src.us/overlay_gameplay/outside/CFE30.c#L9629) | 1 | `0x0EEE18` | `0x0EF978` | `func_800E0F4C_EFEFC` |
| [`func_800DFEE4_EEE94`](../src.us/overlay_gameplay/outside/CFE30.c#L9633) | 2 | `0x0EEE94` | `0x0EF9F4` | `func_800E0F4C_EFEFC` |
| [`func_800DFFC4_EEF74`](../src.us/overlay_gameplay/outside/CFE30.c#L9638) | 3 | `0x0EEF74` | `0x0EFAD4` | `func_800E0F4C_EFEFC` |
| [`func_800E2720_F16D0`](../src.us/overlay_gameplay/outside/CFE30.c#L10151) | 3 | `0x0F16D0` | `0x0F2230` | `func_802D4E6C_1EDB7C` |
| [`func_800E35E0_F2590`](../src.us/overlay_gameplay/outside/CFE30.c#L10357) | 2 | `0x0F2590` | `0x0F30F0` | `doOutsideGameplayLoop` |
| [`func_800E552C_F44DC`](../src.us/overlay_gameplay/outside/CFE30.c#L10806) | 1 | `0x0F44DC` | `0x0F503C` | `func_800E0134_EF0E4` |
| [`DisplayFXUnderWater`](../src.us/overlay_gameplay/outside/CFE30.c#L11390) | 1 | `0x0F61A8` | `0x0F6D08` | `DrawScene` |
| [`func_800E8890_F7840`](../src.us/overlay_gameplay/outside/F6A50.c#L252) | 1 | `0x0F7840` | `0x0F83A0` | `DrawScene` |
| [`func_800EA280_F9230`](../src.us/overlay_gameplay/outside/F9230.c#L186) | 1 | `0x0F9230` | `0x0F9D90` | `func_80070440_7F3F0` |
| [`func_800EA298_F9248`](../src.us/overlay_gameplay/outside/F9230.c#L188) | 2 | `0x0F9248` | `0x0F9DA8` | `func_80133F28_142ED8` |
| [`func_800EA2B0_F9260`](../src.us/overlay_gameplay/outside/F9230.c#L193) | 1 | `0x0F9260` | `0x0F9DC0` | `func_801396A8_148658` |
| [`func_800EA2BC_F926C`](../src.us/overlay_gameplay/outside/F9230.c#L196) | 2 | `0x0F926C` | `0x0F9DCC` | `func_800739D8_82988` |
| [`func_800EB05C_FA00C`](../src.us/overlay_gameplay/outside/F9230.c#L507) | 2 | `0x0FA00C` | `0x0FAB6C` | `func_800EBD9C_FAD4C` |
| [`func_800EB090_FA040`](../src.us/overlay_gameplay/outside/F9230.c#L513) | 2 | `0x0FA040` | `0x0FABA0` | `func_800EBD9C_FAD4C` |
| [`func_800EB9B4_FA964`](../src.us/overlay_gameplay/outside/F9230.c#L775) | 1 | `0x0FA964` | `0x0FB4C4` | `func_800EC484_FB434` |
| [`func_800EB9BC_FA96C`](../src.us/overlay_gameplay/outside/F9230.c#L779) | 1 | `0x0FA96C` | `0x0FB4CC` | `func_800ED78C_FC73C` |
| [`func_800EBD5C_FAD0C`](../src.us/overlay_gameplay/outside/F9230.c#L857) | 2 | `0x0FAD0C` | `0x0FB86C` | `func_80110144_11F0F4` |
| [`func_800EC450_FB400`](../src.us/overlay_gameplay/outside/F9230.c#L1043) | 1 | `0x0FB400` | `0x0FBF60` | `func_800A5EE8_B4E98` |
| [`func_800EC468_FB418`](../src.us/overlay_gameplay/outside/F9230.c#L1045) | 1 | `0x0FB418` | `0x0FBF78` | `func_800A68CC_B587C` |
| [`func_800EFE50_FEE00`](../src.us/overlay_gameplay/outside/FEC70.c#L41) | 3 | `0x0FEE00` | `0x0FF960` | `func_800EFEB4_FEE64` |
| [`func_800F02EC_FF29C`](../src.us/overlay_gameplay/outside/FEC70.c#L217) | 4 | `0x0FF29C` | `0x0FFDFC` | `func_800F0340_FF2F0` |
| [`func_800F41E0_103190`](../src.us/overlay_gameplay/outside/101840.c#L913) | 1 | `0x103190` | `0x103CF0` | `func_800F4748_1036F8` |
| [`func_800F9C40_108BF0`](../src.us/overlay_gameplay/outside/108BF0.c#L38) | 1 | `0x108BF0` | `0x109750` | `func_8009FB58_AEB08` |
| [`func_800F9CB0_108C60`](../src.us/overlay_gameplay/outside/108BF0.c#L54) | 4 | `0x108C60` | `0x1097C0` | `func_800FA40C_1093BC` |
| [`func_800F9D24_108CD4`](../src.us/overlay_gameplay/outside/108BF0.c#L63) | 1 | `0x108CD4` | `0x109834` | `DisplayVehicles` |
| [`func_800F9EC4_108E74`](../src.us/overlay_gameplay/outside/108BF0.c#L106) | 1 | `0x108E74` | `0x1099D4` | `func_80108D80_117D30` |
| [`func_800FAE60_109E10`](../src.us/overlay_gameplay/outside/108BF0.c#L377) | 1 | `0x109E10` | `0x10A970` | `func_800FAE84_109E34` |
| [`func_800FAFB8_109F68`](../src.us/overlay_gameplay/outside/108BF0.c#L425) | 3 | `0x109F68` | `0x10AAC8` | `func_80078FE0_87F90` |
| [`func_800FB014_109FC4`](../src.us/overlay_gameplay/outside/108BF0.c#L432) | 3 | `0x109FC4` | `0x10AB24` | `func_800FB11C_10A0CC` |
| [`func_800FB098_10A048`](../src.us/overlay_gameplay/outside/108BF0.c#L439) | 3 | `0x10A048` | `0x10ABA8` | `func_800FB11C_10A0CC` |
| [`func_800FB11C_10A0CC`](../src.us/overlay_gameplay/outside/108BF0.c#L446) | 3 | `0x10A0CC` | `0x10AC2C` | `func_80078FE0_87F90` |
| [`func_800FB3A0_10A350`](../src.us/overlay_gameplay/outside/108BF0.c#L501) | 2 | `0x10A350` | `0x10AEB0` | `func_801052E8_114298` |
| [`func_800FB3C4_10A374`](../src.us/overlay_gameplay/outside/108BF0.c#L506) | 2 | `0x10A374` | `0x10AED4` | `func_80103760_112710` |
| [`func_800FB3E8_10A398`](../src.us/overlay_gameplay/outside/108BF0.c#L511) | 2 | `0x10A398` | `0x10AEF8` | `func_800FD390_10C340` |
| [`func_800FB40C_10A3BC`](../src.us/overlay_gameplay/outside/108BF0.c#L516) | 2 | `0x10A3BC` | `0x10AF1C` | `DisplayVehicles` |
| [`func_800FB430_10A3E0`](../src.us/overlay_gameplay/outside/108BF0.c#L521) | 1 | `0x10A3E0` | `0x10AF40` | `func_800734AC_8245C` |
| [`func_800FB44C_10A3FC`](../src.us/overlay_gameplay/outside/108BF0.c#L523) | 1 | `0x10A3FC` | `0x10AF5C` | `func_800734AC_8245C` |
| [`func_800FB468_10A418`](../src.us/overlay_gameplay/outside/108BF0.c#L525) | 1 | `0x10A418` | `0x10AF78` | `func_800734AC_8245C` |
| [`func_800FB484_10A434`](../src.us/overlay_gameplay/outside/108BF0.c#L527) | 1 | `0x10A434` | `0x10AF94` | `func_800734AC_8245C` |
| [`func_800FD2AC_10C25C`](../src.us/overlay_gameplay/outside/108BF0.c#L1297) | 4 | `0x10C25C` | `0x10CDBC` | `func_800FD410_10C3C0` |
| [`func_800FD2F8_10C2A8`](../src.us/overlay_gameplay/outside/108BF0.c#L1305) | 4 | `0x10C2A8` | `0x10CE08` | `func_800FD410_10C3C0` |
| [`func_800FD344_10C2F4`](../src.us/overlay_gameplay/outside/108BF0.c#L1313) | 4 | `0x10C2F4` | `0x10CE54` | `func_800FD410_10C3C0` |
| [`func_800FDD48_10CCF8`](../src.us/overlay_gameplay/outside/108BF0.c#L1539) | 3 | `0x10CCF8` | `0x10D858` | `func_800FDD8C_10CD3C` |
| [`func_800FDD8C_10CD3C`](../src.us/overlay_gameplay/outside/108BF0.c#L1547) | 4 | `0x10CD3C` | `0x10D89C` | `func_800FDB58_10CB08` |
| [`func_800FE910_10D8C0`](../src.us/overlay_gameplay/outside/108BF0.c#L1846) | 1 | `0x10D8C0` | `0x10E420` | `DisplayVehicles` |
| [`func_800FF258_10E208`](../src.us/overlay_gameplay/outside/108BF0.c#L1984) | 4 | `0x10E208` | `0x10ED68` | `DisplayVehicles` |
| [`func_800FF5A8_10E558`](../src.us/overlay_gameplay/outside/108BF0.c#L2040) | 4 | `0x10E558` | `0x10F0B8` | `DisplayVehicles` |
| [`func_800FF604_10E5B4`](../src.us/overlay_gameplay/outside/108BF0.c#L2047) | 4 | `0x10E5B4` | `0x10F114` | `DisplayVehicles` |
| [`func_800FF664_10E614`](../src.us/overlay_gameplay/outside/108BF0.c#L2054) | 4 | `0x10E614` | `0x10F174` | `DisplayVehicles` |
| [`func_800FF6C0_10E670`](../src.us/overlay_gameplay/outside/108BF0.c#L2061) | 4 | `0x10E670` | `0x10F1D0` | `DisplayVehicles` |
| [`func_801081AC_11715C`](../src.us/overlay_gameplay/outside/108BF0.c#L4733) | 2 | `0x11715C` | `0x117CBC` | `func_80110FB4_11FF64` |
| [`func_801098E8_118898`](../src.us/overlay_gameplay/outside/108BF0.c#L5243) | 3 | `0x118898` | `0x1193F8` | `func_80109C84_118C34` |
| [`func_80109960_118910`](../src.us/overlay_gameplay/outside/108BF0.c#L5250) | 4 | `0x118910` | `0x119470` | `func_801005CC_10F57C` |
| [`func_8010B5C8_11A578`](../src.us/overlay_gameplay/outside/108BF0.c#L5717) | 4 | `0x11A578` | `0x11B0D8` | `func_80113CEC_122C9C` |
| [`func_8010F93C_11E8EC`](../src.us/overlay_gameplay/outside/108BF0.c#L6992) | 1 | `0x11E8EC` | `0x11F44C` | `func_8010FAFC_11EAAC` |
| [`func_8010F96C_11E91C`](../src.us/overlay_gameplay/outside/108BF0.c#L6996) | 2 | `0x11E91C` | `0x11F47C` | `func_8010FAFC_11EAAC` |
| [`func_8010FABC_11EA6C`](../src.us/overlay_gameplay/outside/108BF0.c#L7027) | 1 | `0x11EA6C` | `0x11F5CC` | `func_80113808_1227B8` |
| [`func_8010FAC8_11EA78`](../src.us/overlay_gameplay/outside/108BF0.c#L7029) | 4 | `0x11EA78` | `0x11F5D8` | `func_8010FF84_11EF34` |
| [`func_80117F10_126EC0`](../src.us/overlay_gameplay/outside/buildings.c#L875) | 2 | `0x126EC0` | `0x127A20` | `func_80117F34_126EE4` |
| [`func_801184E4_127494`](../src.us/overlay_gameplay/outside/buildings.c#L1020) | 1 | `0x127494` | `0x127FF4` | `func_800E0134_EF0E4` |
| [`func_801184F4_1274A4`](../src.us/overlay_gameplay/outside/buildings.c#L1024) | 4 | `0x1274A4` | `0x128004` | `func_8011853C_1274EC` |
| [`func_8011C080_12B030`](../src.us/overlay_gameplay/outside/buildings.c#L2252) | 3 | `0x12B030` | `0x12BB90` | `func_800B879C_C774C` |
| [`func_8011C680_12B630`](../src.us/overlay_gameplay/outside/buildings.c#L2455) | 1 | `0x12B630` | `0x12C190` | `func_800AD240_BC1F0` |
| [`func_8011CBD8_12BB88`](../src.us/overlay_gameplay/outside/buildings.c#L2575) | 1 | `0x12BB88` | `0x12C6E8` | `func_8011CC40_12BBF0` |
| [`func_8011CC20_12BBD0`](../src.us/overlay_gameplay/outside/buildings.c#L2579) | 1 | `0x12BBD0` | `0x12C730` | `func_8011CC40_12BBF0` |
| [`func_8011DE60_12CE10`](../src.us/overlay_gameplay/outside/buildings.c#L2947) | 1 | `0x12CE10` | `0x12D970` | `func_80079F08_88EB8` |
| [`func_8011FA90_12EA40`](../src.us/overlay_gameplay/outside/buildings.c#L3541) | 3 | `0x12EA40` | `0x12F5A0` | `func_8011FB98_12EB48` |
| [`func_8012235C_13130C`](../src.us/overlay_gameplay/outside/1312D0.c#L101) | 1 | `0x13130C` | `0x131E6C` | `func_80126B80_135B30` |
| [`func_80122524_1314D4`](../src.us/overlay_gameplay/outside/1312D0.c#L141) | 4 | `0x1314D4` | `0x132034` | `func_80085690_94640` |
| [`func_80124118_1330C8`](../src.us/overlay_gameplay/outside/1312D0.c#L589) | 3 | `0x1330C8` | `0x133C28` | `func_80073814_827C4` |
| [`func_80124B5C_133B0C`](../src.us/overlay_gameplay/outside/1312D0.c#L731) | 1 | `0x133B0C` | `0x13466C` | `func_8007D690_8C640` |
| [`func_80126990_135940`](../src.us/overlay_gameplay/outside/1312D0.c#L1357) | 1 | `0x135940` | `0x1364A0` | `func_801269BC_13596C` |
| [`func_8012B110_13A0C0`](../src.us/overlay_gameplay/outside/1312D0.c#L2663) | 4 | `0x13A0C0` | `0x13AC20` | `func_800AC0E4_BB094` |
| [`func_8012B150_13A100`](../src.us/overlay_gameplay/outside/1312D0.c#L2672) | 4 | `0x13A100` | `0x13AC60` | `func_800ED78C_FC73C` |
| [`func_8012B21C_13A1CC`](../src.us/overlay_gameplay/outside/1312D0.c#L2698) | 4 | `0x13A1CC` | `0x13AD2C` | `func_800F1134_1000E4` |
| [`func_8012D684_13C634`](../src.us/overlay_gameplay/outside/1312D0.c#L3375) | 1 | `0x13C634` | `0x13D194` | `func_800A5BD0_B4B80` |
| [`func_8012D808_13C7B8`](../src.us/overlay_gameplay/outside/1312D0.c#L3431) | 1 | `0x13C7B8` | `0x13D318` | `func_8012101C_12FFCC` |
| [`func_8012D824_13C7D4`](../src.us/overlay_gameplay/outside/1312D0.c#L3433) | 4 | `0x13C7D4` | `0x13D334` | `func_80070440_7F3F0` |
| [`func_8012D84C_13C7FC`](../src.us/overlay_gameplay/outside/1312D0.c#L3441) | 4 | `0x13C7FC` | `0x13D35C` | `func_800F1134_1000E4` |
| [`func_80132730_1416E0`](../src.us/overlay_gameplay/outside/1416E0.c#L26) | 1 | `0x1416E0` | `0x142240` | `func_801333D0_142380` |
| [`func_80133E94_142E44`](../src.us/overlay_gameplay/outside/1416E0.c#L532) | 4 | `0x142E44` | `0x1439A4` | `func_800ED78C_FC73C` |
| [`func_80136198_145148`](../src.us/overlay_gameplay/outside/1416E0.c#L1401) | 1 | `0x145148` | `0x145CA8` | `func_800ED78C_FC73C` |
| [`func_80137130_1460E0`](../src.us/overlay_gameplay/outside/145D70.c#L109) | 4 | `0x1460E0` | `0x146C40` | `func_80093C7C_A2C2C` |
| [`func_801371B0_146160`](../src.us/overlay_gameplay/outside/145D70.c#L118) | 0 | `0x146160` | `0x146CC0` | `func_800A1A18_B09C8` |
| [`func_801371B8_146168`](../src.us/overlay_gameplay/outside/145D70.c#L123) | 4 | `0x146168` | `0x146CC8` | `func_80090D0C_9FCBC` |
| [`func_80137234_1461E4`](../src.us/overlay_gameplay/outside/145D70.c#L132) | 4 | `0x1461E4` | `0x146D44` | `func_800DF038_EDFE8` |
| [`func_80139020_147FD0`](../src.us/overlay_gameplay/outside/145D70.c#L597) | 0 | `0x147FD0` | `0x148B30` | `func_800A8E18_B7DC8` |
| [`func_801390F4_1480A4`](../src.us/overlay_gameplay/outside/148000.c#L56) | 3 | `0x1480A4` | `0x148C04` | `func_8013B004_149FB4` |
| [`func_8013994C_1488FC`](../src.us/overlay_gameplay/outside/148000.c#L279) | 1 | `0x1488FC` | `0x14945C` | `func_8013A764_149714` |
| [`func_8013B004_149FB4`](../src.us/overlay_gameplay/outside/148000.c#L569) | 2 | `0x149FB4` | `0x14AB14` | `func_801392FC_1482AC` |
| [`func_8013B8C8_14A878`](../src.us/overlay_gameplay/outside/148000.c#L866) | 3 | `0x14A878` | `0x14B3D8` | `func_8009E994_AD944` |

### Gameplay / Inside

| Function | C lines | US ROM | EU ROM | Example caller |
| --- | ---: | ---: | ---: | --- |
| [`func_80070270_158330`](../src.us/overlay_gameplay/inside/158330.c#L6072) | 2 | `0x158330` | `0x158E90` | `func_80006DDC_79DC` |
| [`func_800703D0_158490`](../src.us/overlay_gameplay/inside/158330.c#L6110) | 1 | `0x158490` | `0x158FF0` | `func_8007DDA0_165E60` |
| [`func_800703EC_1584AC`](../src.us/overlay_gameplay/inside/158330.c#L6115) | 1 | `0x1584AC` | `0x15900C` | `func_8007FC74_167D34` |
| [`func_800717A8_159868`](../src.us/overlay_gameplay/inside/158330.c#L6654) | 1 | `0x159868` | `0x15A3C8` | `DrawPlayerShadow` |
| [`func_800736C4_15B784`](../src.us/overlay_gameplay/inside/158330.c#L7363) | 4 | `0x15B784` | `0x15C2E4` | `func_8007290C_15A9CC` |
| [`func_80077B40_15FC00`](../src.us/overlay_gameplay/inside/158330.c#L8905) | 4 | `0x15FC00` | `0x160760` | `func_80077B94_15FC54` |
| [`func_80079304_1613C4`](../src.us/overlay_gameplay/inside/158330.c#L9592) | 1 | `0x1613C4` | `0x161F24` | `func_8007DDA0_165E60` |
| [`func_8007A618_1626D8`](../src.us/overlay_gameplay/inside/158330.c#L10111) | 1 | `0x1626D8` | `0x163238` | `func_8007D69C_16575C` |
| [`func_8007C3C0_164480`](../src.us/overlay_gameplay/inside/158330.c#L10777) | 3 | `0x164480` | `0x164FE0` | `func_80070294_158354` |
| [`func_8007C8FC_1649BC`](../src.us/overlay_gameplay/inside/1648A0.c#L1073) | 2 | `0x1649BC` | `0x16551C` | `func_8007290C_15A9CC` |
| [`DrawPlayerAndShadow`](../src.us/overlay_gameplay/inside/1648A0.c#L1079) | 2 | `0x1649FC` | `0x16555C` | `func_8007290C_15A9CC` |
| [`func_8007D52C_1655EC`](../src.us/overlay_gameplay/inside/1648A0.c#L1293) | 1 | `0x1655EC` | `0x16614C` | `func_80077B94_15FC54` |
| [`func_80080168_168228`](../src.us/overlay_gameplay/inside/167C90.c#L124) | 3 | `0x168228` | `0x168D88` | `func_8007B124_1631E4` |
| [`func_80081A18_169AD8`](../src.us/overlay_gameplay/inside/167C90.c#L735) | 1 | `0x169AD8` | `0x16A638` | `func_8007DDA0_165E60` |
| [`func_80082E70_16AF30`](../src.us/overlay_gameplay/inside/16AF30.c#L41) | 3 | `0x16AF30` | `0x16BA90` | `func_8008311C_16B1DC` |
| [`func_80082F04_16AFC4`](../src.us/overlay_gameplay/inside/16AF30.c#L48) | 3 | `0x16AFC4` | `0x16BB24` | `func_8008311C_16B1DC` |
| [`func_80082F74_16B034`](../src.us/overlay_gameplay/inside/16AF30.c#L55) | 3 | `0x16B034` | `0x16BB94` | `func_80083014_16B0D4` |
| [`func_80082F9C_16B05C`](../src.us/overlay_gameplay/inside/16AF30.c#L62) | 1 | `0x16B05C` | `0x16BBBC` | `func_80082FC4_16B084` |
| [`func_800839B8_16BA78`](../src.us/overlay_gameplay/inside/16AF30.c#L359) | 4 | `0x16BA78` | `0x16C5D8` | `func_80084258_16C318` |
| [`func_80084C18_16CCD8`](../src.us/overlay_gameplay/inside/16AF30.c#L694) | 4 | `0x16CCD8` | `0x16D838` | `func_80084C68_16CD28` |
| [`func_800858F4_16D9B4`](../src.us/overlay_gameplay/inside/16AF30.c#L1022) | 1 | `0x16D9B4` | `0x16E514` | `func_800775F0_15F6B0` |
| [`func_80086F24_16EFE4`](../src.us/overlay_gameplay/inside/16AF30.c#L1492) | 2 | `0x16EFE4` | `0x16FB44` | `func_80077A5C_15FB1C` |
| [`func_80086F58_16F018`](../src.us/overlay_gameplay/inside/16AF30.c#L1499) | 3 | `0x16F018` | `0x16FB78` | `func_80077A5C_15FB1C` |
| [`func_8008B058_173118`](../src.us/overlay_gameplay/inside/16AF30.c#L2532) | 4 | `0x173118` | `0x173C78` | `func_8008A5E4_1726A4` |
| [`func_8008BAFC_173BBC`](../src.us/overlay_gameplay/inside/173B60.c#L464) | 2 | `0x173BBC` | `0x17471C` | `func_8008D900_1759C0` |
| [`func_8008BB14_173BD4`](../src.us/overlay_gameplay/inside/173B60.c#L470) | 2 | `0x173BD4` | `0x174734` | `func_8008D900_1759C0` |
| [`func_8008BB4C_173C0C`](../src.us/overlay_gameplay/inside/173B60.c#L486) | 1 | `0x173C0C` | `0x17476C` | `func_8008D900_1759C0` |
| [`func_8008BB5C_173C1C`](../src.us/overlay_gameplay/inside/173B60.c#L491) | 1 | `0x173C1C` | `0x17477C` | `func_8008D900_1759C0` |
| [`func_8008DDC0_175E80`](../src.us/overlay_gameplay/inside/173B60.c#L1074) | 3 | `0x175E80` | `0x1769E0` | `func_8007DDA0_165E60` |

### Level / Greece

| Function | C lines | US ROM | EU ROM | Example caller |
| --- | ---: | ---: | ---: | --- |
| [`func_802D7334_18FE44`](../src.us/overlay_level/greece/18D7E0.c#L1331) | 1 | `0x18FE44` | `0x1909A4` | `func_802D4CD0_18D7E0` |
| [`func_802D7360_18FE70`](../src.us/overlay_level/greece/18D7E0.c#L1336) | 1 | `0x18FE70` | `0x1909D0` | `func_802D4CD0_18D7E0` |

### Level / Java

| Function | C lines | US ROM | EU ROM | Example caller |
| --- | ---: | ---: | ---: | --- |
| [`func_802D4E34_1EDB44`](../src.us/overlay_level/java/1ED9E0.c#L124) | 2 | `0x1EDB44` | `0x1EE6A4` | `func_802D6DF8_1EFB08` |
| [`func_802D687C_1EF58C`](../src.us/overlay_level/java/1ED9E0.c#L956) | 1 | `0x1EF58C` | `0x1F00EC` | `func_802D68F4_1EF604` |

### Level / America

| Function | C lines | US ROM | EU ROM | Example caller |
| --- | ---: | ---: | ---: | --- |
| [`func_802D5110_254850`](../src.us/overlay_level/america/254410.c#L892) | 3 | `0x254850` | `0x2553B0` | `func_802D4CD0_254410` |
| [`func_802D5190_2548D0`](../src.us/overlay_level/america/254410.c#L907) | 1 | `0x2548D0` | `0x255430` | `func_802D4FBC_2546FC` |
| [`func_802DBD08_25B448`](../src.us/overlay_level/america/254410.c#L3135) | 3 | `0x25B448` | `0x25BFA8` | `func_802DC880_25BFC0` |
| [`func_802DC7FC_25BF3C`](../src.us/overlay_level/america/254410.c#L3312) | 4 | `0x25BF3C` | `0x25CA9C` | `func_802DC880_25BFC0` |

### Level / Siberia

| Function | C lines | US ROM | EU ROM | Example caller |
| --- | ---: | ---: | ---: | --- |
| [`func_802D7508_2B9938`](../src.us/overlay_level/siberia/2B7100.c#L1471) | 2 | `0x2B9938` | `0x2BA498` | `func_802D75E4_2B9A14` |
| [`func_802D7598_2B99C8`](../src.us/overlay_level/siberia/2B7100.c#L1485) | 4 | `0x2B99C8` | `0x2BA528` | `func_802D75E4_2B9A14` |
| [`func_802DD1D0_2BF600`](../src.us/overlay_level/siberia/2B7100.c#L3333) | 4 | `0x2BF600` | `0x2C0160` | `func_802DD668_2BFA98` |

### Level / Comet

| Function | C lines | US ROM | EU ROM | Example caller |
| --- | ---: | ---: | ---: | --- |
| [`func_802DFF84_3240D4`](../src.us/overlay_level/comet/318E20.c#L4300) | 4 | `0x3240D4` | `0x324C34` | `func_802E13D4_325524` |
| [`func_802E00D0_324220`](../src.us/overlay_level/comet/318E20.c#L4343) | 3 | `0x324220` | `0x324D80` | `func_802E0234_324384` |
| [`func_802E1630_325780`](../src.us/overlay_level/comet/318E20.c#L4646) | 2 | `0x325780` | `0x3262E0` | `func_802E16A8_3257F8` |

## C bodies with indirect-call evidence

### Gameplay / Outside

| Function | C lines | US ROM | EU ROM | Example reference |
| --- | ---: | ---: | ---: | --- |
| [`func_800732C8_82278`](../src.us/overlay_gameplay/outside/cheats.c#L83) | 2 | `0x082278` | `0x082DD8` | [cheats.c](../src.us/overlay_gameplay/outside/cheats.c) (`.data`) |
| [`func_80073428_823D8`](../src.us/overlay_gameplay/outside/cheats.c#L125) | 3 | `0x0823D8` | `0x082F38` | [cheats.c](../src.us/overlay_gameplay/outside/cheats.c) (`.data`) |
| [`func_8007364C_825FC`](../src.us/overlay_gameplay/outside/cheats.c#L172) | 1 | `0x0825FC` | `0x08315C` | [cheats.c](../src.us/overlay_gameplay/outside/cheats.c) (`.data`) |
| [`func_80073670_82620`](../src.us/overlay_gameplay/outside/cheats.c#L177) | 1 | `0x082620` | `0x083180` | [cheats.c](../src.us/overlay_gameplay/outside/cheats.c) (`.data`) |
| [`func_8007367C_8262C`](../src.us/overlay_gameplay/outside/cheats.c#L182) | 1 | `0x08262C` | `0x08318C` | [cheats.c](../src.us/overlay_gameplay/outside/cheats.c) (`.data`) |
| [`func_8007368C_8263C`](../src.us/overlay_gameplay/outside/cheats.c#L188) | 4 | `0x08263C` | `0x08319C` | [cheats.c](../src.us/overlay_gameplay/outside/cheats.c) (`.data`) |
| [`func_8007377C_8272C`](../src.us/overlay_gameplay/outside/cheats.c#L196) | 1 | `0x08272C` | `0x08328C` | [cheats.c](../src.us/overlay_gameplay/outside/cheats.c) (`.data`) |
| [`func_80073794_82744`](../src.us/overlay_gameplay/outside/cheats.c#L201) | 1 | `0x082744` | `0x0832A4` | [cheats.c](../src.us/overlay_gameplay/outside/cheats.c) (`.data`) |
| [`func_800737A4_82754`](../src.us/overlay_gameplay/outside/cheats.c#L206) | 1 | `0x082754` | `0x0832B4` | [cheats.c](../src.us/overlay_gameplay/outside/cheats.c) (`.data`) |
| [`func_800737BC_8276C`](../src.us/overlay_gameplay/outside/cheats.c#L211) | 4 | `0x08276C` | `0x0832CC` | [cheats.c](../src.us/overlay_gameplay/outside/cheats.c) (`.data`) |
| [`func_80073814_827C4`](../src.us/overlay_gameplay/outside/cheats.c#L220) | 1 | `0x0827C4` | `0x083324` | [cheats.c](../src.us/overlay_gameplay/outside/cheats.c) (`.data`) |
| [`func_8007391C_828CC`](../src.us/overlay_gameplay/outside/cheats.c#L244) | 1 | `0x0828CC` | `0x08342C` | [cheats.c](../src.us/overlay_gameplay/outside/cheats.c) (`.data`) |
| [`func_800739B8_82968`](../src.us/overlay_gameplay/outside/cheats.c#L266) | 1 | `0x082968` | `0x0834C8` | [cheats.c](../src.us/overlay_gameplay/outside/cheats.c) (`.data`) |
| [`func_800739C8_82978`](../src.us/overlay_gameplay/outside/cheats.c#L271) | 1 | `0x082978` | `0x0834D8` | [cheats.c](../src.us/overlay_gameplay/outside/cheats.c) (`.data`) |
| [`func_800739D8_82988`](../src.us/overlay_gameplay/outside/cheats.c#L276) | 1 | `0x082988` | `0x0834E8` | [cheats.c](../src.us/overlay_gameplay/outside/cheats.c) (`.data`) |
| [`func_800739F8_829A8`](../src.us/overlay_gameplay/outside/cheats.c#L281) | 1 | `0x0829A8` | `0x083508` | [cheats.c](../src.us/overlay_gameplay/outside/cheats.c) (`.data`) |
| [`func_80073A08_829B8`](../src.us/overlay_gameplay/outside/cheats.c#L286) | 2 | `0x0829B8` | `0x083518` | [cheats.c](../src.us/overlay_gameplay/outside/cheats.c) (`.data`) |
| [`func_80076820_857D0`](../src.us/overlay_gameplay/outside/missions.c#L1313) | 0 | `0x0857D0` | `0x086330` | [254410.c](../src.us/overlay_level/america/254410.c) (`.data`) |
| [`func_8008CF50_9BF00`](../src.us/overlay_gameplay/outside/884C0.c#L7244) | 1 | `0x09BF00` | `0x09CA60` | US [alien_types.c](../src.us/overlay_level/greece/alien_types.c) (`.data`)<br>EU Pointer at ROM `0x1E56BC` |
| [`func_8008CF8C_9BF3C`](../src.us/overlay_gameplay/outside/884C0.c#L7248) | 1 | `0x09BF3C` | `0x09CA9C` | US [alien_types.c](../src.us/overlay_level/greece/alien_types.c) (`.data`)<br>EU Pointer at ROM `0x1E5CD4` |
| [`func_800946A4_A3654`](../src.us/overlay_gameplay/outside/9BFF0.c#L3605) | 1 | `0x0A3654` | `0x0A41B4` | US [alien_types.c](../src.us/overlay_level/greece/alien_types.c) (`.data`)<br>EU Pointer at ROM `0x1E577C` |
| [`func_80094B4C_A3AFC`](../src.us/overlay_gameplay/outside/9BFF0.c#L3745) | 2 | `0x0A3AFC` | `0x0A465C` | US [alien_types.c](../src.us/overlay_level/america/alien_types.c) (`.data`)<br>EU Pointer at ROM `0x2AEF68` |
| [`func_800ADAF8_BCAA8`](../src.us/overlay_gameplay/outside/B8290_tail.c#L1180) | 3 | `0x0BCAA8` | `0x0BD608` | US [alien_types.c](../src.us/overlay_level/america/alien_types.c) (`.data`)<br>EU Pointer at ROM `0x2AECFC` |
| [`func_800ADFC0_BCF70`](../src.us/overlay_gameplay/outside/B8290_tail.c#L1347) | 1 | `0x0BCF70` | `0x0BDAD0` | US [alien_types.c](../src.us/overlay_level/greece/alien_types.c) (`.data`)<br>EU Pointer at ROM `0x1E5CC4` |
| [`func_800ADFE8_BCF98`](../src.us/overlay_gameplay/outside/B8290_tail.c#L1352) | 1 | `0x0BCF98` | `0x0BDAF8` | US [alien_types.c](../src.us/overlay_level/greece/alien_types.c) (`.data`)<br>EU Pointer at ROM `0x1E5CC0` |
| [`func_800AF2BC_BE26C`](../src.us/overlay_gameplay/outside/trigger.c#L481) | 1 | `0x0BE26C` | `0x0BEDCC` | [trigger.c](../src.us/overlay_gameplay/outside/trigger.c) (`.text`) |
| [`func_800AF324_BE2D4`](../src.us/overlay_gameplay/outside/trigger.c#L492) | 1 | `0x0BE2D4` | `0x0BEE34` | [trigger.c](../src.us/overlay_gameplay/outside/trigger.c) (`.text`) |
| [`func_800AF390_BE340`](../src.us/overlay_gameplay/outside/trigger.c#L504) | 3 | `0x0BE340` | `0x0BEEA0` | [trigger.c](../src.us/overlay_gameplay/outside/trigger.c) (`.text`) |
| [`func_800AF870_BE820`](../src.us/overlay_gameplay/outside/trigger.c#L618) | 1 | `0x0BE820` | `0x0BF380` | [trigger.c](../src.us/overlay_gameplay/outside/trigger.c) (`.text`) |
| [`func_800AFFE8_BEF98`](../src.us/overlay_gameplay/outside/trigger.c#L799) | 0 | `0x0BEF98` | `0x0BFAF8` | [trigger.c](../src.us/overlay_gameplay/outside/trigger.c) (`.text`) |
| [`func_800AFFF0_BEFA0`](../src.us/overlay_gameplay/outside/trigger.c#L801) | 1 | `0x0BEFA0` | `0x0BFB00` | [trigger.c](../src.us/overlay_gameplay/outside/trigger.c) (`.text`) |
| [`func_800B0000_BEFB0`](../src.us/overlay_gameplay/outside/trigger.c#L805) | 2 | `0x0BEFB0` | `0x0BFB10` | [trigger.c](../src.us/overlay_gameplay/outside/trigger.c) (`.text`) |
| [`func_800B02FC_BF2AC`](../src.us/overlay_gameplay/outside/trigger.c#L884) | 3 | `0x0BF2AC` | `0x0BFE0C` | [trigger.c](../src.us/overlay_gameplay/outside/trigger.c) (`.text`) |
| [`func_800B0390_BF340`](../src.us/overlay_gameplay/outside/trigger.c#L899) | 3 | `0x0BF340` | `0x0BFEA0` | [trigger.c](../src.us/overlay_gameplay/outside/trigger.c) (`.text`) |
| [`func_800B06C4_BF674`](../src.us/overlay_gameplay/outside/trigger.c#L987) | 1 | `0x0BF674` | `0x0C01D4` | [trigger.c](../src.us/overlay_gameplay/outside/trigger.c) (`.text`) |
| [`func_800E9868_F8818`](../src.us/overlay_gameplay/outside/F7870.c#L311) | 1 | `0x0F8818` | `0x0F9378` | [F7870.c](../src.us/overlay_gameplay/outside/F7870.c) (`.text`) |
| [`func_800FE954_10D904`](../src.us/overlay_gameplay/outside/108BF0.c#L1850) | 4 | `0x10D904` | `0x10E464` | [101840.c](../src.us/overlay_gameplay/outside/101840.c) (`.data`) |
| [`func_800FE9AC_10D95C`](../src.us/overlay_gameplay/outside/108BF0.c#L1857) | 4 | `0x10D95C` | `0x10E4BC` | [101840.c](../src.us/overlay_gameplay/outside/101840.c) (`.data`) |
| [`func_800FEAA0_10DA50`](../src.us/overlay_gameplay/outside/108BF0.c#L1872) | 4 | `0x10DA50` | `0x10E5B0` | [101840.c](../src.us/overlay_gameplay/outside/101840.c) (`.data`) |
| [`func_800FEB04_10DAB4`](../src.us/overlay_gameplay/outside/108BF0.c#L1879) | 4 | `0x10DAB4` | `0x10E614` | [101840.c](../src.us/overlay_gameplay/outside/101840.c) (`.data`) |
| [`func_800FEC78_10DC28`](../src.us/overlay_gameplay/outside/108BF0.c#L1897) | 4 | `0x10DC28` | `0x10E788` | [101840.c](../src.us/overlay_gameplay/outside/101840.c) (`.data`) |
| [`func_800FECD4_10DC84`](../src.us/overlay_gameplay/outside/108BF0.c#L1904) | 4 | `0x10DC84` | `0x10E7E4` | [101840.c](../src.us/overlay_gameplay/outside/101840.c) (`.data`) |
| [`func_800FED60_10DD10`](../src.us/overlay_gameplay/outside/108BF0.c#L1911) | 4 | `0x10DD10` | `0x10E870` | [101840.c](../src.us/overlay_gameplay/outside/101840.c) (`.data`) |
| [`func_800FF164_10E114`](../src.us/overlay_gameplay/outside/108BF0.c#L1969) | 4 | `0x10E114` | `0x10EC74` | [101840.c](../src.us/overlay_gameplay/outside/101840.c) (`.data`) |
| [`func_800FF334_10E2E4`](../src.us/overlay_gameplay/outside/108BF0.c#L2001) | 4 | `0x10E2E4` | `0x10EE44` | [101840.c](../src.us/overlay_gameplay/outside/101840.c) (`.data`) |
| [`func_80100638_10F5E8`](../src.us/overlay_gameplay/outside/108BF0.c#L2370) | 1 | `0x10F5E8` | `0x110148` | [108BF0.c](../src.us/overlay_gameplay/outside/108BF0.c) (`.text`) |
| [`func_801183EC_12739C`](../src.us/overlay_gameplay/outside/buildings.c#L996) | 1 | `0x12739C` | `0x127EFC` | [buildings.c](../src.us/overlay_gameplay/outside/buildings.c) (`.text`) |
| [`func_80118418_1273C8`](../src.us/overlay_gameplay/outside/buildings.c#L1000) | 2 | `0x1273C8` | `0x127F28` | [buildings.c](../src.us/overlay_gameplay/outside/buildings.c) (`.text`) |
| [`func_8011E9F4_12D9A4`](../src.us/overlay_gameplay/outside/buildings.c#L3213) | 2 | `0x12D9A4` | `0x12E504` | [buildings.c](../src.us/overlay_gameplay/outside/buildings.c) (`.text`) |
| [`func_8011EA44_12D9F4`](../src.us/overlay_gameplay/outside/buildings.c#L3219) | 2 | `0x12D9F4` | `0x12E554` | [buildingPropertyData.c](../src.us/overlay_gameplay/outside/buildingPropertyData.c) (`.data`) |
| [`func_8011EABC_12DA6C`](../src.us/overlay_gameplay/outside/buildings.c#L3225) | 3 | `0x12DA6C` | `0x12E5CC` | [buildings.c](../src.us/overlay_gameplay/outside/buildings.c) (`.text`) |
| [`func_8011EAF8_12DAA8`](../src.us/overlay_gameplay/outside/buildings.c#L3232) | 3 | `0x12DAA8` | `0x12E608` | [buildings.c](../src.us/overlay_gameplay/outside/buildings.c) (`.text`) |
| [`func_8011F22C_12E1DC`](../src.us/overlay_gameplay/outside/buildings.c#L3383) | 1 | `0x12E1DC` | `0x12ED3C` | [buildings.c](../src.us/overlay_gameplay/outside/buildings.c) (`.text`) |
| [`func_8011FB98_12EB48`](../src.us/overlay_gameplay/outside/buildings.c#L3547) | 3 | `0x12EB48` | `0x12F6A8` | [buildingPropertyData.c](../src.us/overlay_gameplay/outside/buildingPropertyData.c) (`.data`) |
| [`func_8011FC64_12EC14`](../src.us/overlay_gameplay/outside/buildings.c#L3553) | 2 | `0x12EC14` | `0x12F774` | [buildingPropertyData.c](../src.us/overlay_gameplay/outside/buildingPropertyData.c) (`.data`) |
| [`func_8011FCF4_12ECA4`](../src.us/overlay_gameplay/outside/buildings.c#L3558) | 1 | `0x12ECA4` | `0x12F804` | [buildingPropertyData.c](../src.us/overlay_gameplay/outside/buildingPropertyData.c) (`.data`) |
| [`func_8011FD40_12ECF0`](../src.us/overlay_gameplay/outside/buildings.c#L3562) | 1 | `0x12ECF0` | `0x12F850` | [buildingPropertyData.c](../src.us/overlay_gameplay/outside/buildingPropertyData.c) (`.data`) |
| [`func_8011FD90_12ED40`](../src.us/overlay_gameplay/outside/buildings.c#L3566) | 1 | `0x12ED40` | `0x12F8A0` | [buildingPropertyData.c](../src.us/overlay_gameplay/outside/buildingPropertyData.c) (`.data`) |
| [`func_8011FDE0_12ED90`](../src.us/overlay_gameplay/outside/buildings.c#L3570) | 3 | `0x12ED90` | `0x12F8F0` | [buildingPropertyData.c](../src.us/overlay_gameplay/outside/buildingPropertyData.c) (`.data`) |
| [`func_8011FEA8_12EE58`](../src.us/overlay_gameplay/outside/buildings.c#L3576) | 2 | `0x12EE58` | `0x12F9B8` | [buildingPropertyData.c](../src.us/overlay_gameplay/outside/buildingPropertyData.c) (`.data`) |
| [`func_8011FF30_12EEE0`](../src.us/overlay_gameplay/outside/buildings.c#L3581) | 3 | `0x12EEE0` | `0x12FA40` | [buildingPropertyData.c](../src.us/overlay_gameplay/outside/buildingPropertyData.c) (`.data`) |
| [`func_8011FFF8_12EFA8`](../src.us/overlay_gameplay/outside/buildings.c#L3587) | 3 | `0x12EFA8` | `0x12FB08` | [buildingPropertyData.c](../src.us/overlay_gameplay/outside/buildingPropertyData.c) (`.data`) |
| [`func_801200B8_12F068`](../src.us/overlay_gameplay/outside/buildings.c#L3593) | 4 | `0x12F068` | `0x12FBC8` | [buildingPropertyData.c](../src.us/overlay_gameplay/outside/buildingPropertyData.c) (`.data`) |
| [`func_801201C0_12F170`](../src.us/overlay_gameplay/outside/buildings.c#L3600) | 3 | `0x12F170` | `0x12FCD0` | [buildingPropertyData.c](../src.us/overlay_gameplay/outside/buildingPropertyData.c) (`.data`) |
| [`func_8012028C_12F23C`](../src.us/overlay_gameplay/outside/buildings.c#L3606) | 1 | `0x12F23C` | `0x12FD9C` | [buildingPropertyData.c](../src.us/overlay_gameplay/outside/buildingPropertyData.c) (`.data`) |
| [`func_80120334_12F2E4`](../src.us/overlay_gameplay/outside/buildings.c#L3624) | 2 | `0x12F2E4` | `0x12FE44` | [buildingPropertyData.c](../src.us/overlay_gameplay/outside/buildingPropertyData.c) (`.data`) |
| [`func_80120414_12F3C4`](../src.us/overlay_gameplay/outside/buildings.c#L3629) | 2 | `0x12F3C4` | `0x12FF24` | [buildingPropertyData.c](../src.us/overlay_gameplay/outside/buildingPropertyData.c) (`.data`) |
| [`func_801204A4_12F454`](../src.us/overlay_gameplay/outside/buildings.c#L3634) | 4 | `0x12F454` | `0x12FFB4` | [buildingPropertyData.c](../src.us/overlay_gameplay/outside/buildingPropertyData.c) (`.data`) |
| [`func_801205AC_12F55C`](../src.us/overlay_gameplay/outside/buildings.c#L3641) | 2 | `0x12F55C` | `0x1300BC` | [buildingPropertyData.c](../src.us/overlay_gameplay/outside/buildingPropertyData.c) (`.data`) |
| [`func_8012E1F8_13D1A8`](../src.us/overlay_gameplay/outside/1312D0.c#L3719) | 0 | `0x13D1A8` | `0x13DD08` | [108BF0.c](../src.us/overlay_gameplay/outside/108BF0.c) (`.text`) |

### Level / Greece

| Function | C lines | US ROM | EU ROM | Example reference |
| --- | ---: | ---: | ---: | --- |
| [`func_802D4F50_18DA60`](../src.us/overlay_level/greece/18D7E0.c#L569) | 1 | `0x18DA60` | `0x18E5C0` | [18D7E0.c](../src.us/overlay_level/greece/18D7E0.c) (`.data`) |
| [`StartAirportTraining`](../src.us/overlay_level/greece/18D7E0.c#L671) | 3 | `0x18DDA0` | `0x18E900` | [18D7E0.c](../src.us/overlay_level/greece/18D7E0.c) (`.data`) |
| [`func_802D5434_18DF44`](../src.us/overlay_level/greece/18D7E0.c#L718) | 2 | `0x18DF44` | `0x18EAA4` | [18D7E0.c](../src.us/overlay_level/greece/18D7E0.c) (`.data`) |
| [`StartAmbulanceOnBridge`](../src.us/overlay_level/greece/18D7E0.c#L774) | 3 | `0x18E13C` | `0x18EC9C` | [18D7E0.c](../src.us/overlay_level/greece/18D7E0.c) (`.data`) |
| [`func_802D56E8_18E1F8`](../src.us/overlay_level/greece/18D7E0.c#L794) | 3 | `0x18E1F8` | `0x18ED58` | [18D7E0.c](../src.us/overlay_level/greece/18D7E0.c) (`.data`) |
| [`StartBlackAdamDestroysBridgeCutscene`](../src.us/overlay_level/greece/18D7E0.c#L802) | 3 | `0x18E230` | `0x18ED90` | [18D7E0.c](../src.us/overlay_level/greece/18D7E0.c) (`.data`) |
| [`StartBlackAdamDestroysAirplanesCutscene`](../src.us/overlay_level/greece/18D7E0.c#L810) | 3 | `0x18E270` | `0x18EDD0` | [18D7E0.c](../src.us/overlay_level/greece/18D7E0.c) (`.data`) |
| [`func_802D90C8_191BD8`](../src.us/overlay_level/greece/18D7E0.c#L1975) | 2 | `0x191BD8` | `0x192738` | US [alien_types.c](../src.us/overlay_level/greece/alien_types.c) (`.data`)<br>EU Pointer at ROM `0x1E56AC` |
| [`OnDeathHandlerWarrior2`](../src.us/overlay_level/greece/18D7E0.c#L2345) | 4 | `0x192E88` | `0x1939E8` | US [alien_types.c](../src.us/overlay_level/greece/alien_types.c) (`.data`)<br>EU Pointer at ROM `0x1E51DC` |

### Level / Java

| Function | C lines | US ROM | EU ROM | Example reference |
| --- | ---: | ---: | ---: | --- |
| [`func_802D4F70_1EDC80`](../src.us/overlay_level/java/1ED9E0.c#L151) | 1 | `0x1EDC80` | `0x1EE7E0` | [1ED9E0.c](../src.us/overlay_level/java/1ED9E0.c) (`.text`) |
| [`func_802D507C_1EDD8C`](../src.us/overlay_level/java/1ED9E0.c#L179) | 2 | `0x1EDD8C` | `0x1EE8EC` | [1ED9E0.c](../src.us/overlay_level/java/1ED9E0.c) (`.text`) |
| [`func_802D513C_1EDE4C`](../src.us/overlay_level/java/1ED9E0.c#L203) | 2 | `0x1EDE4C` | `0x1EE9AC` | [1ED9E0.c](../src.us/overlay_level/java/1ED9E0.c) (`.text`) |
| [`func_802D5508_1EE218`](../src.us/overlay_level/java/1ED9E0.c#L306) | 4 | `0x1EE218` | `0x1EED78` | [1ED9E0.c](../src.us/overlay_level/java/1ED9E0.c) (`.text`) |
| [`func_802D5560_1EE270`](../src.us/overlay_level/java/1ED9E0.c#L314) | 2 | `0x1EE270` | `0x1EEDD0` | [1ED9E0.c](../src.us/overlay_level/java/1ED9E0.c) (`.data`) |
| [`func_802D5DDC_stub`](../src.us/overlay_level/java/1ED9E0.c#L719) | 0 | `0x1EEAEC` | `0x1EF64C` | US Pointer at ROM `0x1F91CC`<br>EU Pointer at ROM `0x1F9D2C` |
| [`func_802D5DE4_1EEAF4`](../src.us/overlay_level/java/1ED9E0.c#L722) | 1 | `0x1EEAF4` | `0x1EF654` | [1ED9E0.c](../src.us/overlay_level/java/1ED9E0.c) (`.data`) |
| [`func_802D5F98_1EECA8`](../src.us/overlay_level/java/1ED9E0.c#L764) | 1 | `0x1EECA8` | `0x1EF808` | [1ED9E0.c](../src.us/overlay_level/java/1ED9E0.c) (`.data`) |
| [`func_802D5FBC_1EECCC`](../src.us/overlay_level/java/1ED9E0.c#L768) | 1 | `0x1EECCC` | `0x1EF82C` | [1ED9E0.c](../src.us/overlay_level/java/1ED9E0.c) (`.data`) |
| [`func_802D60DC_1EEDEC`](../src.us/overlay_level/java/1ED9E0.c#L797) | 1 | `0x1EEDEC` | `0x1EF94C` | [1ED9E0.c](../src.us/overlay_level/java/1ED9E0.c) (`.data`) |
| [`func_802D60FC_stub`](../src.us/overlay_level/java/1ED9E0.c#L801) | 0 | `0x1EEE0C` | `0x1EF96C` | `EnqueueCallback` |
| [`func_802D6840_1EF550`](../src.us/overlay_level/java/1ED9E0.c#L950) | 3 | `0x1EF550` | `0x1F00B0` | [1ED9E0.c](../src.us/overlay_level/java/1ED9E0.c) (`.data`) |
| [`func_802D6DBC_1EFACC`](../src.us/overlay_level/java/1ED9E0.c#L1047) | 3 | `0x1EFACC` | `0x1F062C` | [1ED9E0.c](../src.us/overlay_level/java/1ED9E0.c) (`.data`) |
| [`func_802D7938_1F0648`](../src.us/overlay_level/java/1ED9E0.c#L1184) | 1 | `0x1F0648` | `0x1F11A8` | [1ED9E0.c](../src.us/overlay_level/java/1ED9E0.c) (`.data`) |
| [`func_802D795C_1F066C`](../src.us/overlay_level/java/1ED9E0.c#L1189) | 1 | `0x1F066C` | `0x1F11CC` | [1ED9E0.c](../src.us/overlay_level/java/1ED9E0.c) (`.data`) |
| [`func_802D8D14_1F1A24`](../src.us/overlay_level/java/1ED9E0.c#L1640) | 2 | `0x1F1A24` | `0x1F2584` | US [alien_types.c](../src.us/overlay_level/java/alien_types.c) (`.data`)<br>EU Pointer at ROM `0x24C0DC` |
| [`func_802DAF5C_1F3C6C`](../src.us/overlay_level/java/1ED9E0.c#L2305) | 4 | `0x1F3C6C` | `0x1F47CC` | US [alien_types.c](../src.us/overlay_level/java/alien_types.c) (`.data`)<br>EU Pointer at ROM `0x24BC0C` |
| [`func_802DB428_1F4138`](../src.us/overlay_level/java/1ED9E0.c#L2418) | 2 | `0x1F4138` | `0x1F4C98` | US [alien_types.c](../src.us/overlay_level/java/alien_types.c) (`.data`)<br>EU Pointer at ROM `0x24BC64` |
| [`func_802DD244_1F5F54`](../src.us/overlay_level/java/1ED9E0.c#L2953) | 2 | `0x1F5F54` | `0x1F6AB4` | US [alien_types.c](../src.us/overlay_level/java/alien_types.c) (`.data`)<br>EU Pointer at ROM `0x24BED4` |
| [`func_802DD5A0_1F62B0`](../src.us/overlay_level/java/1ED9E0.c#L3047) | 1 | `0x1F62B0` | `0x1F6E10` | US [alien_types.c](../src.us/overlay_level/java/alien_types.c) (`.data`)<br>EU Pointer at ROM `0x24BEE4` |
| [`func_802DFC28_1F8938`](../src.us/overlay_level/java/1ED9E0.c#L3871) | 4 | `0x1F8938` | `0x1F9498` | [1ED9E0.c](../src.us/overlay_level/java/1ED9E0.c) (`.data`) |

### Level / America

| Function | C lines | US ROM | EU ROM | Example reference |
| --- | ---: | ---: | ---: | --- |
| [`func_802D5148_254888`](../src.us/overlay_level/america/254410.c#L898) | 1 | `0x254888` | `0x2553E8` | [254410.c](../src.us/overlay_level/america/254410.c) (`.data`) |
| [`func_802D516C_2548AC`](../src.us/overlay_level/america/254410.c#L902) | 1 | `0x2548AC` | `0x25540C` | [254410.c](../src.us/overlay_level/america/254410.c) (`.data`) |
| [`func_802D5288_2549C8`](../src.us/overlay_level/america/254410.c#L930) | 1 | `0x2549C8` | `0x255528` | [254410.c](../src.us/overlay_level/america/254410.c) (`.text`) |
| [`func_802D536C_254AAC`](../src.us/overlay_level/america/254410.c#L964) | 4 | `0x254AAC` | `0x25560C` | [254410.c](../src.us/overlay_level/america/254410.c) (`.text`) |
| [`func_802D5440_254B80`](../src.us/overlay_level/america/254410.c#L990) | 2 | `0x254B80` | `0x2556E0` | [254410.c](../src.us/overlay_level/america/254410.c) (`.data`) |
| [`func_802D55A0_254CE0`](../src.us/overlay_level/america/254410.c#L1034) | 4 | `0x254CE0` | `0x255840` | [254410.c](../src.us/overlay_level/america/254410.c) (`.data`) |
| [`func_802D55E4_254D24`](../src.us/overlay_level/america/254410.c#L1042) | 2 | `0x254D24` | `0x255884` | [254410.c](../src.us/overlay_level/america/254410.c) (`.data`) |
| [`func_802D5CA8_2553E8`](../src.us/overlay_level/america/254410.c#L1196) | 3 | `0x2553E8` | `0x255F48` | US [alien_types.c](../src.us/overlay_level/america/alien_types.c) (`.data`)<br>EU Pointer at ROM `0x2AE9BC` |
| [`func_802D998C_2590CC`](../src.us/overlay_level/america/254410.c#L2423) | 3 | `0x2590CC` | `0x259C2C` | US [alien_types.c](../src.us/overlay_level/america/alien_types.c) (`.data`)<br>EU Pointer at ROM `0x2AEE34` |
| [`func_802DD9C8_25D108`](../src.us/overlay_level/america/254410.c#L3721) | 3 | `0x25D108` | `0x25DC68` | US [alien_types.c](../src.us/overlay_level/america/alien_types.c) (`.data`)<br>EU Pointer at ROM `0x2AF108` |
| [`func_802DDA98_25D1D8`](../src.us/overlay_level/america/254410.c#L3732) | 3 | `0x25D1D8` | `0x25DD38` | US [alien_types.c](../src.us/overlay_level/america/alien_types.c) (`.data`)<br>EU Pointer at ROM `0x2AF170` |
| [`func_802DEC0C_25E34C`](../src.us/overlay_level/america/254410.c#L4116) | 2 | `0x25E34C` | `0x25EEAC` | US [alien_types.c](../src.us/overlay_level/america/alien_types.c) (`.data`)<br>EU Pointer at ROM `0x2AF11C` |
| [`func_802DECAC_25E3EC`](../src.us/overlay_level/america/254410.c#L4121) | 2 | `0x25E3EC` | `0x25EF4C` | US [alien_types.c](../src.us/overlay_level/america/alien_types.c) (`.data`)<br>EU Pointer at ROM `0x2AF184` |
| [`func_802DEE40_25E580`](../src.us/overlay_level/america/254410.c#L4141) | 4 | `0x25E580` | `0x25F0E0` | US [alien_types.c](../src.us/overlay_level/america/alien_types.c) (`.data`)<br>EU Pointer at ROM `0x2AF254` |

### Level / Siberia

| Function | C lines | US ROM | EU ROM | Example reference |
| --- | ---: | ---: | ---: | --- |
| [`func_802D62B4_2B86E4`](../src.us/overlay_level/siberia/2B7100.c#L1074) | 2 | `0x2B86E4` | `0x2B9244` | [2B7100.c](../src.us/overlay_level/siberia/2B7100.c) (`.data`) |
| [`func_802D62E4_2B8714`](../src.us/overlay_level/siberia/2B7100.c#L1080) | 4 | `0x2B8714` | `0x2B9274` | [2B7100.c](../src.us/overlay_level/siberia/2B7100.c) (`.text`) |
| [`func_802D6340_2B8770`](../src.us/overlay_level/siberia/2B7100.c#L1090) | 1 | `0x2B8770` | `0x2B92D0` | [2B7100.c](../src.us/overlay_level/siberia/2B7100.c) (`.data`) |
| [`func_802D6A4C_2B8E7C`](../src.us/overlay_level/siberia/2B7100.c#L1253) | 1 | `0x2B8E7C` | `0x2B99DC` | [2B7100.c](../src.us/overlay_level/siberia/2B7100.c) (`.data`) |
| [`func_802D7298_2B96C8`](../src.us/overlay_level/siberia/2B7100.c#L1399) | 0 | `0x2B96C8` | `0x2BA228` | [2B7100.c](../src.us/overlay_level/siberia/2B7100.c) (`.data`) |
| [`func_802D72A0_2B96D0`](../src.us/overlay_level/siberia/2B7100.c#L1402) | 1 | `0x2B96D0` | `0x2BA230` | [2B7100.c](../src.us/overlay_level/siberia/2B7100.c) (`.text`) |
| [`func_802D7350_2B9780`](../src.us/overlay_level/siberia/2B7100.c#L1423) | 2 | `0x2B9780` | `0x2BA2E0` | [2B7100.c](../src.us/overlay_level/siberia/2B7100.c) (`.data`) |
| [`func_802D7680_2B9AB0`](../src.us/overlay_level/siberia/2B7100.c#L1510) | 1 | `0x2B9AB0` | `0x2BA610` | [2B7100.c](../src.us/overlay_level/siberia/2B7100.c) (`.text`) |
| [`func_802D9FB4_2BC3E4`](../src.us/overlay_level/siberia/2B7100.c#L2285) | 2 | `0x2BC3E4` | `0x2BCF44` | US [alien_types.c](../src.us/overlay_level/siberia/alien_types.c) (`.data`)<br>EU Pointer at ROM `0x310674` |
| [`func_802DACA0_2BD0D0`](../src.us/overlay_level/siberia/2B7100.c#L2563) | 4 | `0x2BD0D0` | `0x2BDC30` | US [alien_types.c](../src.us/overlay_level/siberia/alien_types.c) (`.data`)<br>EU Pointer at ROM `0x3105A4` |
| [`func_802DC4A0_2BE8D0`](../src.us/overlay_level/siberia/2B7100.c#L3085) | 2 | `0x2BE8D0` | `0x2BF430` | US [alien_types.c](../src.us/overlay_level/siberia/alien_types.c) (`.data`)<br>EU Pointer at ROM `0x310BBC` |
| [`func_802E07B4_2C2BE4`](../src.us/overlay_level/siberia/2B7100.c#L4501) | 2 | `0x2C2BE4` | `0x2C3744` | US [alien_types.c](../src.us/overlay_level/siberia/alien_types.c) (`.data`)<br>EU Pointer at ROM `0x310E90` |
| [`func_802E0820_2C2C50`](../src.us/overlay_level/siberia/2B7100.c#L4510) | 2 | `0x2C2C50` | `0x2C37B0` | US [alien_types.c](../src.us/overlay_level/siberia/alien_types.c) (`.data`)<br>EU Pointer at ROM `0x310EF8` |
| [`func_802E0CF8_2C3128`](../src.us/overlay_level/siberia/2B7100.c#L4587) | 1 | `0x2C3128` | `0x2C3C88` | US [alien_types.c](../src.us/overlay_level/siberia/alien_types.c) (`.data`)<br>EU Pointer at ROM `0x310EA4` |
| [`func_802E0D20_2C3150`](../src.us/overlay_level/siberia/2B7100.c#L4591) | 1 | `0x2C3150` | `0x2C3CB0` | US [alien_types.c](../src.us/overlay_level/siberia/alien_types.c) (`.data`)<br>EU Pointer at ROM `0x310F0C` |

### Level / Comet

| Function | C lines | US ROM | EU ROM | Example reference |
| --- | ---: | ---: | ---: | --- |
| [`func_802D5BFC_319D4C`](../src.us/overlay_level/comet/318E20.c#L1178) | 4 | `0x319D4C` | `0x31A8AC` | [318E20.c](../src.us/overlay_level/comet/318E20.c) (`.text`) |
| [`func_802D5DA0_319EF0`](../src.us/overlay_level/comet/318E20.c#L1223) | 3 | `0x319EF0` | `0x31AA50` | [318E20.c](../src.us/overlay_level/comet/318E20.c) (`.data`) |
| [`func_802D5F24_31A074`](../src.us/overlay_level/comet/318E20.c#L1260) | 3 | `0x31A074` | `0x31ABD4` | [318E20.c](../src.us/overlay_level/comet/318E20.c) (`.data`) |
| [`func_802D60B8_31A208`](../src.us/overlay_level/comet/318E20.c#L1298) | 3 | `0x31A208` | `0x31AD68` | [318E20.c](../src.us/overlay_level/comet/318E20.c) (`.data`) |
| [`func_802D624C_31A39C`](../src.us/overlay_level/comet/318E20.c#L1336) | 3 | `0x31A39C` | `0x31AEFC` | [318E20.c](../src.us/overlay_level/comet/318E20.c) (`.data`) |
| [`func_802D63E0_31A530`](../src.us/overlay_level/comet/318E20.c#L1374) | 3 | `0x31A530` | `0x31B090` | [318E20.c](../src.us/overlay_level/comet/318E20.c) (`.data`) |
| [`func_802D6428_31A578`](../src.us/overlay_level/comet/318E20.c#L1381) | 2 | `0x31A578` | `0x31B0D8` | [318E20.c](../src.us/overlay_level/comet/318E20.c) (`.data`) |
| [`func_802D6558_31A6A8`](../src.us/overlay_level/comet/318E20.c#L1412) | 1 | `0x31A6A8` | `0x31B208` | [318E20.c](../src.us/overlay_level/comet/318E20.c) (`.data`) |
| [`func_802D657C_31A6CC`](../src.us/overlay_level/comet/318E20.c#L1416) | 1 | `0x31A6CC` | `0x31B22C` | [318E20.c](../src.us/overlay_level/comet/318E20.c) (`.data`) |
| [`func_802D6770_31A8C0`](../src.us/overlay_level/comet/318E20.c#L1460) | 3 | `0x31A8C0` | `0x31B420` | [318E20.c](../src.us/overlay_level/comet/318E20.c) (`.data`) |
| [`func_802D89F0_31CB40`](../src.us/overlay_level/comet/318E20.c#L2071) | 2 | `0x31CB40` | `0x31D6A0` | US [alien_types.c](../src.us/overlay_level/comet/alien_types.c) (`.data`)<br>EU Pointer at ROM `0x36E294` |
| [`func_802D9100_31D250`](../src.us/overlay_level/comet/318E20.c#L2247) | 1 | `0x31D250` | `0x31DDB0` | US [alien_types.c](../src.us/overlay_level/comet/alien_types.c) (`.data`)<br>EU Pointer at ROM `0x36E07C` |
| [`func_802D95F8_31D748`](../src.us/overlay_level/comet/318E20.c#L2351) | 3 | `0x31D748` | `0x31E2A8` | US [alien_types.c](../src.us/overlay_level/comet/alien_types.c) (`.data`)<br>EU Pointer at ROM `0x36DEDC` |
| [`func_802DA6A4_31E7F4`](../src.us/overlay_level/comet/318E20.c#L2655) | 2 | `0x31E7F4` | `0x31F354` | US [alien_types.c](../src.us/overlay_level/comet/alien_types.c) (`.data`)<br>EU Pointer at ROM `0x36E0E4` |
| [`func_802DC2A4_3203F4`](../src.us/overlay_level/comet/318E20.c#L3202) | 2 | `0x3203F4` | `0x320F54` | US [alien_types.c](../src.us/overlay_level/comet/alien_types.c) (`.data`)<br>EU Pointer at ROM `0x36E014` |
| [`func_802DD748_321898`](../src.us/overlay_level/comet/318E20.c#L3552) | 0 | `0x321898` | `0x3223F8` | US [alien_types.c](../src.us/overlay_level/comet/alien_types.c) (`.data`)<br>EU Pointer at ROM `0x36EBEC` |

## C calls visible only in source

### Core

| Function | C lines | US ROM | EU ROM | Example caller |
| --- | ---: | ---: | ---: | --- |
| [`__scYield`](../src.us/libultra/sched.c#L493) | 4 | `0x01C0A4` | — | `__scHandleRetrace` |
| [`_timeToSamplesNoRound`](../src.us/libultra/synthesizer.c#L293) | 2 | `0x01C8F0` | — | `_timeToSamples` |
| [`guTranslateF`](../src.us/libultra/translate.c#L19) | 4 | `0x0236A0` | — | `guTranslate` |
| [`__setUsptFromTempo`](../src.us/libultra/seqplayer.c#L1226) | 4 | `0x02A448` | — | `__handleMetaMsg` |
| [`read8`](../src.us/libultra/seq.c#L295) | 1 | `0x02E420` | — | `alSeqNextEvent` |

## Assembly bodies with direct calls

### Core

| Function | Instructions | US ROM | EU ROM | Example caller |
| --- | ---: | ---: | ---: | --- |
| [`osScGetCmdQ`](../asm.eu/libultra/sched.s#L530) | 2 | — | `0x01C490` | `func_8000091C_151C` |
| [`osAiGetLength`](../asm.eu/aigetlen.s#L12) | 3 | — | `0x01C910` | `func_8000091C_151C` |
| `sqrtf` | 2 | `0x01E540` | `0x01E570` | `func_8000393C_453C` |
| `osGetCount` | 3 | `0x020140` | `0x020170` | `func_8000F6B0_102B0` |
| [`osPiGetStatus`](../asm.eu/pigetstat.s#L12) | 3 | — | `0x020310` | `func_8000FFC0_10BC0` |
| [`alSynDelete`](../asm.eu/syndelete.s#L12) | 2 | — | `0x023C80` | `alClose` |
| [`__osPopThread`](../asm/libultra/exceptasm.s#L541) | 4 | `0x024414` | `0x024444` | `osStartThread` |
| `__osSetSR` | 4 | `0x028D90` | `0x028DC0` | `osInitialize` |
| `__osGetSR` | 3 | `0x028DA0` | `0x028DD0` | `osInitialize` |
| `__osSetFpcCsr` | 4 | `0x028DB0` | `0x028DE0` | `osInitialize` |
| [`__osViGetCurrentContext`](../asm.eu/vigetcurrcontext.s#L12) | 3 | — | `0x029530` | `func_8001EB78_1F778` |
| [`__osSpGetStatus`](../asm.eu/spgetstat.s#L12) | 3 | — | `0x02CFD0` | `osSpTaskYielded` |
| [`__osSpSetStatus`](../asm.eu/spsetstat.s#L12) | 3 | — | `0x02D2F0` | `osSpTaskLoad` |
| `__osSetCompare` | 3 | `0x02E230` | `0x02E260` | `__osTimerInterrupt` |
| [`alSeqGetTicks`](../asm.eu/libultra/seq.s#L32) | 2 | — | `0x02E448` | `__postNextSeqEvent` |
| [`alSynSetPriority`](../asm.eu/synsetpriority.s#L12) | 4 | — | `0x02EA30` | `__seqpReleaseVoice` |

## Assembly bodies with indirect entry points

### Core

| Function | Instructions | US ROM | EU ROM | Example reference |
| --- | ---: | ---: | ---: | --- |
| [`__osExceptionPreamble`](../asm/libultra/exceptasm.s#L13) | 4 | `0x023CA0` | — | Exception vector installed by [initialize.c](../src.us/libultra/initialize.c) |
| [`func_800230D0_23CD0`](../asm.eu/libultra/exceptasm.s#L13) | 4 | — | `0x023CD0` | Exception vector installed by [initialize.s](../asm.eu/initialize.s) |
| [`__osCleanupThread`](../asm/libultra/exceptasm.s#L648) | 2 | `0x0245A0` | — | Thread return address set by [createthread.c](../src.us/libultra/createthread.c) |
| [`D_800239D0_245D0`](../asm.eu/libultra/exceptasm.s#L643) | 2 | — | `0x0245D0` | Thread return address set by [createthread.s](../asm.eu/createthread.s) |
