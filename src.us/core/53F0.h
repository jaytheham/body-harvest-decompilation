#ifndef CORE_53F0_H
#define CORE_53F0_H

/* Functions defined in 53F0.c. */
void debug_drawTimingGraphBars(void);
s32 func_800047FC_53FC(s16 arg0);
s32 IsPlayerWithinXTilesOf(s8, s8, u8);
void func_800048B8_54B8(void);
void func_800048E8_54E8(void);
void func_80004918_5518(void);
void func_80004948_5548(void);
void func_800049D4_55D4(u16 arg0, u16 arg1);
void func_80004A38_5638(u8 arg0, s8 *arg1, s8 *arg2, s8 *arg3);
void func_80004AEC_56EC(void);
void func_80004C34_5834(void);
void func_80004C8C_588C(void);
void func_80004CC8_58C8(void);
void func_80004D38_5938(void);
void func_80004DDC_59DC(u8 arg0, u8 arg1, u8 arg2, s32 arg3, s32 arg4);
void func_80004F64_5B64(void);
void func_8000505C_5C5C(void);
void func_800050C4_5CC4(void);
void func_80005110_5D10(s16 arg0, s16 arg1, u8 arg2, u8 arg3, u8 arg4);
void func_80005654_6254(u8, u8, u8);
void func_800056A8_62A8(void);
s32 func_800056D0_62D0(s16 arg0, s16 arg1);
void func_8000577C_637C(void);
void func_80005844_6444(u8, u8, u8, u8);
void func_80005AEC_66EC(u8, u8, u8, u8);
s32 func_80005B30_6730(void);
void func_80005B84_6784(void);
void func_80005C5C_685C(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, f32 arg8, f32 arg9, u16 *arg10);
s16 func_80006520_7120(s16 arg0, s16 arg1, u16 arg2);
s16 func_800065A4_71A4(s16 arg0, s16 arg1, u16 arg2);
s16 func_80006654_7254(s16 arg0, s16 arg1, u16 arg2);
s16 func_800067B4_73B4(s16 arg0, s16 arg1, u16 arg2, s16 arg3, s16 arg4);
void func_800069FC_75FC(void);
void func_80006DAC_79AC(s32 arg0, s32 arg1);
void func_80006DDC_79DC(void);
void func_800071D8_7DD8(void);
s32 func_8000726C_7E6C(u64);
void func_800072CC_7ECC(u64);
void func_800073B8_7FB8(u64);
void EnqueueCallback(void *arg0);
void DequeueCallback(void *arg0);
void func_800074F4_80F4(void);
void func_80007548_8148(void);
void func_80007570_8170(void);
void func_80007690_8290(void);
void SetObjective(s32 arg0);
void func_80007728_8328(u8 *, s16 *, s16 *);
u8 func_8000789C_849C(s32 arg0);
s32 func_800078B8_84B8(s32, s32*);
void func_800078CC_84CC(s32, s32*);
void func_800078E4_84E4(s32 arg0, s32 *arg1);
void func_80007900_8500(u8 *arg0);
void func_80007A20_8620(u8 *arg0);
void func_80007C78_8878(u8 *arg0);
s32 func_80007D44_8944(u8 *arg0);
s32 func_80007DE0_89E0(u8 *arg0);
s32 func_80007F60_8B60(u8 *arg0);
int func_8000807C_8C7C(u8 *arg0, u8 *arg1);
int func_800081D4_8DD4(u8 *arg0);
s32 func_80008478_9078(void);
u8 func_8000851C_911C(s16 arg0);
void func_80008C18_9818(void);
s32 func_80008C44_9844(s32 arg0);
void func_80008CA8_98A8(int arg0);
void func_800092B8_9EB8(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u8 arg4);
s32 func_80009F18_AB18(s32);
void guess_checkMissions(void);
s32 guess_displayInventory(void);
void leoInitUnit_atten(void);
void setFullResolution(void);
void setGameplayResolution(void);

extern u8 D_800313F4_31FF4;
extern s16 D_800313F8_31FF8;
extern s16 D_800313FC_31FFC;
extern u8 D_1010C80[];
extern u8 D_1011C80[];
extern u8 D_1012C80[];
extern u8 D_1013080[];
extern s16 D_800313D0_31FD0; // Language
extern s32 D_800313D4_31FD4;
extern s16 D_800313D8;
extern s16 D_800313DC;
extern s16 D_800313E0;
extern s16 D_800313E4_31FE4;
extern u8 D_800313E8;
extern u8 D_800313EC;
extern u8 D_800313F0;
extern u8 D_800313F4; // World fog alpha value
extern s16 D_800313F8; // World fog near distance
extern s16 D_800313FC; // World fog far distance
extern f32 D_80031404;
extern f32 D_8003140C;
extern s32 D_80031410;
extern s32 D_80031414;
extern f32 D_80031418;
extern f32 D_8003141C;
extern s32 D_80031420; // AI - the saved options word: bits 0-1 blood setting, bit 2 aim option, bits 3-4 music volume, bits 5-6 sound effect volume; see GameStateFlags (read)
extern s32 D_80031420_32020;
extern u32 D_80031420_Options[1];
extern s32 D_80031424[];
extern s32 D_80031450_32050;
extern s32 D_80031454;
extern s32 D_80031458[];
extern s32 D_80031474[];
extern s8 D_800314C4; // Human Meter Game Over value - 40 easy mode, 25 hero mode
extern s32 D_800314C8_320C8;
extern OSMesg D_800314CC;
extern OSMesg D_800314CC_320CC;
extern Vp D_800314D0_320D0[];
extern u8 *D_800314F0_320F0[];
extern u8 *D_80031508_32108[];
extern u8 *D_80031520_32120[];
extern u8 *D_80031538_32138[]; // level number strings "-1-".."-5-"
extern u8 D_80031534[];
extern u8 D_80031535[];
extern u8 D_80031536[]; // is actually an array of beacon data
extern u8 D_80031537[];
extern u8 D_8003153A[];
extern u8 D_8003153E[];
extern s32 D_80031548;
extern BeaconEntry D_8003154C[][6]; // beacon data array (indexed as [level-1][beacon], level 0 is at D_80031534)
extern Unk80052B40 D_800315C4_321C4;
extern Unk80052B40 D_800315CC_321CC;
extern Vtx D_800315D8_321D8[];
extern f32 D_80031618_32218;
extern s32 D_8003161C_3221C;
extern Unk80031620 D_80031620_32220[];
extern s16 D_80031634_32234[];
extern s32 D_80031636[];
extern u16 D_80031648_32248;
extern u16 D_80031648_32248_W;
extern u16 D_80031648_32248_Reset;
extern Acmd *D_8003FB20[];
extern BhAudioTask *D_8003FB28[];
extern Acmd *D_8003FB2C;
extern OSThread D_8003FB38;
extern Unk8004773C D_8004773C;
extern Unk8004773C D_80047740;
extern u16 D_80047748;
extern s16 D_80047F60[];
extern u8 weaponSlots[7]; // 80048138
extern u8 D_8004D161[]; // AI - Overlaps D_8004D160, character spawned instance indices
extern u8 D_8004D350[]; // AI - Overlaps D_8004D348, game condition data
extern BitFlags64 D_8004DC48; // AI - missionFlags: bit n is set once the mission it names is done (measured)
extern Flags2x32 D_8004DC50;
extern s32 D_8004DC68[4]; // Callback function pointers
extern s32 D_8004DC74; /* = D_8004DC68[3] */
extern s32 D_8005BB4C[]; // ptr to framebuffer B
extern u8 D_8021F250[];
extern s32 leomecha_bss_0004;
#ifdef CORE_53F0_BSS
/* Local tentative definitions let IDO share address loads within these objects.
 * The linker resolves their addresses through the existing absolute symbols. */
BitFlags64 D_8004DC48;
Flags2x32 D_8004DC50;
u8 weaponSlots[7];
#endif

#endif
