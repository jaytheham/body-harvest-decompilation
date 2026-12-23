#ifndef JAVA_1ED9E0_H
#define JAVA_1ED9E0_H

/* Functions defined in the java level overlay (1ED9E0.c). */
s32 func_802D51F8_1EDF08(void);
void func_802D5508_1EE218(void);
void func_802D5590_1EE2A0(void);

void UnloadJavaEvacuees(void);
void func_802D5E98_1EEBA8(void);
void func_802D5FE4_1EECF4(void);
s32 func_802D6338_1EF048(void);
// US func_802D6E70_1EFB80
void UpdateJavaStorm(void);
void func_802D7EAC_1F0BBC(u8);
void func_802DA844_1F3554(u8);
void func_802DD140_1F5E50(u8 arg0, u8 arg1);
void func_802DF3C0_1F80D0(u8 arg0, s16 *arg1, s16 *arg2);
void func_802DF8DC_1F85EC(u8 arg0, s32 arg1);
void func_802DCE34_1F5B44(u8 arg0);
void func_802D7980_1F0690(void);

/* Alien type handlers defined in the java level overlay (1ED9E0.c). */
void func_802D7B68_1F0878(u8 arg0);
void func_802D7FCC_1F0CDC(u8 arg0);
void func_802D8830_1F1540(u8 arg0);
void func_802D89C4_1F16D4(u8 arg0);
void func_802D8D14_1F1A24(u8 arg0);
void func_802D8D68_1F1A78(u8 arg0);
void func_802D91F8_1F1F08(u8 arg0);
void func_802D9CB8_1F29C8(u8 alienIdx);
void func_802DA548_1F3258(u8 arg0);
void func_802DAF5C_1F3C6C(u8 arg0);
void func_802DB14C_1F3E5C(u8 arg0);
void func_802DB428_1F4138(u8 arg0);
void func_802DB468_1F4178(u8 arg0);
void func_802DB7A4_1F44B4(u8 arg0);
void func_802DBCB0_1F49C0(u8 arg0);
void func_802DBDDC_1F4AEC(u8 arg0);
void func_802DBF34_1F4C44(u8 arg0);
void func_802DC230_1F4F40(u8 arg0);
void func_802DC4A8_1F51B8(u8 idx);
void func_802DCA54_1F5764(u8 arg0);
void func_802DCDD4_1F5AE4(u8 arg0);
void func_802DD244_1F5F54(u8 arg0);
void func_802DD294_1F5FA4(u8 arg0);
void func_802DD5A0_1F62B0(u8 arg0);
void func_802DD5CC_1F62DC(u8 arg0);
void func_802DD8E8_1F65F8(u8 arg0);
void func_802DE594_1F72A4(u8 arg0);
void func_802DE9B8_1F76C8(u8 arg0);
void func_802DEE4C_1F7B5C(u8 arg0);
void func_802DF69C_1F83AC(u8 arg0);
void func_802DF7BC_1F84CC(u8 arg0);
void func_802DFB94_1F88A4(u8 arg0);
void func_802DFCA8_1F89B8(u8 arg0);
void func_802DFD80_1F8A90(u8 arg0);
void func_802DFF90_1F8CA0(u8 arg0);
void func_802E01A0_1F8EB0(u8 arg0);

void func_802D4E6C_1EDB7C(void);
void CreateBlackAdam(void);
void func_802D50B0_1EDDC0(void);
void func_802D5170_1EDE80(void);
void func_802D5560_1EE270(void);
void func_802D5A78_1EE788(void);
void EndJavaEvacuation(void);
void func_802D5BF8_1EE908(void);
void ReleaseJavaVehicle79FromPath(void);
void func_802D5F98_1EECA8(void);
void func_802D5FBC_1EECCC(void);
void func_802D60DC_1EEDEC(void);
void func_802D6840_1EF550(void);
// US func_802D6DBC_1EFACC
void StartJavaStormCutscene(void);
// US func_802D7938_1F0648
void EnableJavaStorm(void);
// US func_802D795C_1F066C
void DisableJavaStorm(void);
void func_802DF99C_1F86AC(u8 arg0);
void func_802DFC28_1F8938(u8 arg0);
void func_802DEFC0_1F7CD0(u8 arg0, s16 arg1, s16 arg2, s16 arg3);
void func_802DF1F8_1F7F08(u8 arg0);
void func_802DDA64_1F6774(u8 arg0, u8 arg1, u8 arg2);
void func_802DDE04_1F6B14(u8 arg0);
void func_802DE0C8_1F6DD8(u8 arg0);
int func_802D57F4_1EE504(void);
// US func_802D68F4_1EF604
int UpdateJavaStormCutscene(void);

extern u8 javaBlackAdamId; // (US D_802E04A0_1F91B0) (src: GUESS, high)
extern void (*javaMissionFuncTable[])(void); // (US D_802E04A4_1F91B4) (src: GUESS, high)
extern Unk802E04F8Entry D_802E04F8_1F9208[];
extern s32 D_802E0568_1F9278;
extern s8 D_802E0570_1F9280[];
extern Unk8014DD50 D_802E0580_1F9290[2];
extern Unk8014DD50 D_802E05A0_1F92B0[2];
extern Unk8014DD50 *D_802E05C0_1F92D0[2];
extern Unk8014DD50 D_802E05C8_1F92D8[2];
extern Unk8014DD50 D_802E05E8_1F92F8[2];
extern Unk8014DD50 *D_802E0608_1F9318[2];
extern Unk8014DD50 D_802E0610_1F9320[];
extern Unk8014DD50 *D_802E06D0_1F93E0;
extern Unk8014DD50 *D_802E06D4_1F93E4;
extern Unk8014DD50 *D_802E06D8_1F93E8;
extern Unk8014DD50 *D_802E06DC_1F93EC;
extern Unk8014DD50 D_802E06E0_1F93F0[];
extern Unk8014DD50 D_802E0710_1F9420[];
extern Unk8014DD50 *D_802E0870_1F9580;
extern Unk8014DD50 *D_802E0874_1F9584;
extern s8 D_802E0878_1F9588[];
extern EffectRgb D_802E0884_1F9594[];
extern Unk8014DD50 D_802E0890_1F95A0[];
extern Unk8014DD50 *D_802E09C0_1F96D0;
extern Unk8014DD50 *D_802E09C4_1F96D4;
extern Unk8014DD50 D_802E09C8_1F96D8[];
extern Unk8014DD50 *D_802E0B08_1F9818;
extern Unk8014DD50 *D_802E0B0C_1F981C;
extern Unk8014DD50 *D_802E0B10_1F9820;
extern Unk8014DD50 *D_802E0B14_1F9824;
extern Unk8014DD50 *D_802E0B18_1F9828;
extern Unk8014DD50 D_802E0B1C_1F982C[];
extern Unk8014DD50 *D_802E0C9C_1F99AC;
extern Unk8014DD50 *D_802E0CA0_1F99B0;
extern Unk8014DD50 *D_802E0CA4_1F99B4;
extern Unk8014DD50 *D_802E0CA8_1F99B8;
extern Unk8014DD50 *D_802E0CAC_1F99BC;
extern Unk8014DD50 *D_802E0CB0_1F99C0;
extern Vec3s D_802E0CB4_1F99C4;
extern Vec3s D_802E0CBC_1F99CC;
extern AlienType D_802E0CE4_1F99F4; // 0x802E0CE4
extern const u32 jtbl_802E0E90_1F9BA0[];
extern const f64 D_802E0EA8_1F9BB8[];
extern const f64 D_802E0EB0_1F9BC0[];
extern const u32 jtbl_802E0EB8_1F9BC8[];
extern const f64 D_802E0ED8_1F9BE8[];
extern const f32 D_802E0EE0_1F9BF0[];
extern const f32 D_802E0EE4_1F9BF4[];
extern const f32 D_802E0EE8_1F9BF8[];
extern const f64 D_802E0EF0_1F9C00[];
extern const f64 D_802E0EF8_1F9C08[];
extern const f32 D_802E0F00_1F9C10[];
extern const f32 D_802E0F04_1F9C14[];
extern const f64 D_802E0F08_1F9C18[];
extern const f64 D_802E0F10_1F9C20[];
extern const f64 D_802E0F18_1F9C28[];
extern const u32 jtbl_802E0F20_1F9C30[];
extern const f64 D_802E0F58_1F9C68[];
extern const f32 D_802E0F88_1F9C98[];
extern const f32 D_802E0F8C_1F9C9C[];
void ModGroundSlammerUpdate(u8 arg0); // Mod
extern s16 javaEvacuationTimer; // (US D_802E0FB0) (src: GUESS, medium)
extern s16 D_802E0FB2;
extern s16 D_802E0FB4;
extern s16 D_802E0FB6;
extern s16 D_802E0FB8;
extern char D_802E0FBA[];
extern Vec3s D_802E0CC4_1F99D4;
extern Vec3s D_802E0CCC_1F99DC;
extern Vec3s D_802E0CD4_1F99E4;
extern Vec3s D_802E0CDC_1F99EC;

void ModJavaQueenDeath(u8 arg0); // Mod

#endif
