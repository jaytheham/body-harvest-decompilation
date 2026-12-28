#ifndef AMERICA_254410_H
#define AMERICA_254410_H

/* Functions defined in the america level overlay (254410.c). */
void RunAmericaMissionFunction(s32 arg0, s32 arg1);
void func_802D4E70_2545B0(void);
void func_802D5110_254850(void);
void func_802D5190_2548D0(void);
void func_802D53BC_254AFC(void);
void func_802D5440_254B80(void);
s32 func_802D563C_254D7C(void);
void func_802DBD08_25B448(u8, s32, s32);
void func_802DE990_25E0D0(u8 arg0, s16 arg1, s16 arg2, s16 arg3, Unk8014DD50 **arg4);

/* Alien type handlers defined in the america level overlay (254410.c). */
void func_802D5CA8_2553E8(u8 arg0);
void func_802D5D08_255448(u8 arg0);
void func_802D6138_255878(u8 arg0);
void func_802D6684_255DC4(u8 arg0);
void func_802D6824_255F64(u8 arg0);
void func_802D6890_255FD0(u8 arg0);
void func_802D736C_256AAC(u8 alienIdx);
void func_802D803C_25777C(u8 arg0);
void func_802D83D0_257B10(u8 arg0);
void func_802D86D8_257E18(u8 arg0);
void func_802D9038_258778(u8 arg0);
void func_802D9510_258C50(u8 arg0);
void func_802D998C_2590CC(u8 arg0);
void func_802DA878_259FB8(u8 arg0);
void func_802DAAF0_25A230(u8 arg0);
void func_802DAEDC_25A61C(u8 arg0);
void func_802DB6B0_25ADF0(u8 arg0);
void func_802DC880_25BFC0(u8 arg0);
void func_802DD9C8_25D108(u8 arg0);
void func_802DDA98_25D1D8(u8 arg0);
void func_802DDC88_25D3C8(u8 arg0);
void func_802DDF50_25D690(u8 arg0);
void func_802DE5E8_25DD28(u8 arg0);
void func_802DEC0C_25E34C(u8 arg0);
void func_802DECAC_25E3EC(u8 arg0);
void func_802DED4C_25E48C(u8 arg0);
void func_802DEE40_25E580(u8 arg0);

void func_802D4DD4_254514(void);
void func_802D5148_254888(void);
void func_802D516C_2548AC(void);
void func_802D51B8_2548F8(void);
void func_802D52B0_2549F0(void);
void func_802D546C_254BAC(void);
void func_802D5530_254C70(void);
void func_802D55A0_254CE0(void);
void func_802D55E4_254D24(void);
void func_802DEED4_25E614(void);
s32 func_802DCCD8_25C418(u8 arg0);

extern Gfx D_504FD38[];
extern void (*americaMissionFuncTable[])(s32); // (US D_802DF350_25EA90) (src: GUESS, high)
extern f32 D_802DF3A4_25EAE4;
extern f32 D_802DF3A8_25EAE8;
extern Unk8014DD50 D_802DF3AC_25EAEC[];
extern Unk8014DD50 *D_802DF4BC_25EBFC[2];
extern Unk8014DD50 *D_802DF4C4_25EC04[2];
extern Unk8014DD50 D_802DF4CC_25EC0C[];
extern Unk8014DD50 *D_802DF5CC_25ED0C[4];
extern Unk8014DD50 D_802DF5DC_25ED1C[];
extern Unk8014DD50 *D_802DF69C_25EDDC[4];
extern Unk8014DD50 D_802DF6AC_25EDEC[];
extern Unk8014DD50 *D_802DF8DC_25F01C[7];
extern Unk8014DD50 D_802DF8F8_25F038[];
extern Unk8014DD50 *D_802DFA38_25F178[6];
extern u32 D_802DFA50_25F190[];
extern Unk8014DD50 D_802DFA68_25F1A8[];
extern Unk8014DD50 D_802DFA98_25F1D8[];
extern Unk8014DD50 D_802DFAC8_25F208[];
extern Unk8014DD50 D_802DFAF8_25F238[];
extern Unk8014DD50 *D_802DFB28_25F268[4];
extern Unk8014DD50 D_802DFB38_25F278[];
extern Unk8014DD50 D_802DFB58_25F298[];
extern Unk8014DD50 D_802DFBB8_25F2F8[];
extern Unk8014DD50 D_802DFC18_25F358[];
extern Unk8014DD50 D_802DFC78_25F3B8[];
extern Unk8014DD50 D_802DFCD8_25F418[];
extern Unk8014DD50 D_802DFD38_25F478[];
extern Unk8014DD50 D_802DFD98_25F4D8[];
extern Unk8014DD50 D_802DFDF8_25F538[];
extern Unk8014DD50 D_802DFE58_25F598[];
extern Unk8014DD50 D_802DFEB8_25F5F8[];
extern Unk8014DD50 D_802DFF18_25F658[];
extern Unk8014DD50 *D_802DFF78_25F6B8[11];
extern Unk8014DD50 D_802DFFA4_25F6E4[];
extern Unk8014DD50 *D_802DFFC4_25F704[1];
extern Unk8014DD50 D_802DFFC8_25F708[];
extern Unk8014DD50 D_802E0038_25F778[];
extern Unk8014DD50 D_802E00A8_25F7E8[];
extern Unk8014DD50 D_802E0118_25F858[];
extern Unk8014DD50 D_802E0188_25F8C8[];
extern Unk8014DD50 D_802E01F8_25F938[];
extern Unk8014DD50 D_802E0268_25F9A8[];
extern Unk8014DD50 *D_802E02D8_25FA18[7];
extern Unk8014DD50 D_802E02F4_25FA34[];
extern Unk8014DD50 D_802E0324_25FA64[];
extern Unk8014DD50 D_802E0354_25FA94[];
extern Unk8014DD50 D_802E0384_25FAC4[];
extern Unk8014DD50 D_802E03B4_25FAF4[];
extern Unk8014DD50 D_802E03E4_25FB24[];
extern Unk8014DD50 D_802E0414_25FB54[];
extern Unk8014DD50 *D_802E0444_25FB84[7];
extern Unk8014DD50 D_802E0460_25FBA0[];
extern Unk8014DD50 D_802E04C0_25FC00[];
extern Unk8014DD50 D_802E0520_25FC60[];
extern Unk8014DD50 D_802E0580_25FCC0[];
extern Unk8014DD50 D_802E05E0_25FD20[];
extern Unk8014DD50 *D_802E0640_25FD80[5];
extern EffectRgb D_802E0654_25FD94;
extern Unk8014DD50 D_802E0658_25FD98[];
extern Unk8014DD50 *D_802E0698_25FDD8[1];
extern Unk8014DD50 D_802E069C_25FDDC[];
extern Unk8014DD50 D_802E070C_25FE4C[];
extern Unk8014DD50 D_802E077C_25FEBC[];
extern Unk8014DD50 D_802E07F8_25FF38[];
extern Unk8014DD50 D_802E0868_25FFA8[];
extern Unk8014DD50 D_802E08D8_260018[];
extern u16 D_802E0954_260094[32];
extern Unk8014DD50 *D_802E07EC_25FF2C[3];
extern Unk8014DD50 *D_802E0948_260088[3];
extern s32 D_802E099C_2600DC;
extern s32 D_802E09A0_2600E0;
extern Unk80052B40 D_802E09A4_2600E4;
extern Unk80052B40 D_802E09AC_2600EC;
extern Unk80052B40 D_802E09B4_2600F4;
extern Unk80052B40 D_802E09BC_2600FC;
extern Unk8014DD50 D_802E09C4_260104[];
extern Unk8014DD50 D_802E0A44_260184[];
extern Unk8014DD50 D_802E0AC4_260204[];
extern Unk8014DD50 *D_802E0B44_260284[3];
extern Unk8014DD50 D_802E0B50_260290[];
extern Unk8014DD50 D_802E0BD0_260310[];
extern Unk8014DD50 D_802E0C50_260390[];
extern Unk8014DD50 *D_802E0CD0_260410[3];
extern s16 D_802E0CE4_260424[2];
extern s16 D_802E0CE8_260428[4];
extern const char D_802E0CF0_260430[];
extern const char D_802E0D08_260448[];
extern const char D_802E0D28_260468[];
extern const f64 D_802E0D78_2604B8[];
extern char D_E020FB0[];
extern char D_E020FF0[];
extern char D_E021030[];
extern char D_E021070[];

/* Mod: the Bloodbug's blood hose (MOD_BLOOD_WEAPON) */
s32 ModSprayBlood(AlienInstance *alien, s32 gob);
void ModUpdateBloodGob(Projectile *gob, s16 previousX, s16 previousY, s16 previousZ);
void ModSplatBloodGob(Projectile *gob, s16 groundY);
void ModUpdateBloodPools(void);

void ModAmericaQueenDeath(u8 arg0); // Mod
void ModBloodBrainUpdate(u8 arg0); // Mod
void ModResonatorBrainUpdate(u8 arg0); // Mod

#endif
