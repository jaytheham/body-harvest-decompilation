#ifndef SIBERIA_2B7100_H
#define SIBERIA_2B7100_H

/* Functions defined in the siberia level overlay (2B7100.c). */
void RunSiberiaMissionFunction(s32 arg0, s32 arg1);
void func_802D4DCC_2B71FC(void);
void func_802D4F1C_2B734C(void);
void func_802D5754_2B7B84(void);
void func_802D5C24_2B8054(void);
void func_802D5F28_2B8358(void);
void func_802D62E4_2B8714(void);
void func_802D63E8_2B8818(s32 arg0, s16 *arg1);
void func_802D6674_2B8AA4(void);
s32 func_802D6768_2B8B98(void);
void func_802D6CA0_2B90D0(void);
s32 func_802D7398_2B97C8(void);
void func_802D75E4_2B9A14(void);
void func_802D769C_2B9ACC(void);
s32 func_802D7818_2B9C48(u8 arg0, s16 arg1);
void func_802D7934_2B9D64(u8 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4);
void func_802D7BCC_2B9FFC(u8 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6, s16 arg7);
void func_802D7CD4_2BA104(u8 arg0);
void func_802D806C_2BA49C(u8 arg0, s16 arg1, s16 arg2);
void func_802D8120_2BA550(u8 arg0, s16 arg1, s16 arg2);
void func_802D81C0_2BA5F0(u8 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5);
void func_802D84B0_2BA8E0(u8 arg0);
void func_802D8930_2BAD60(u8 arg0);
void func_802D9B08_2BBF38(u8 arg0, s16 arg1, s16 arg2);
void func_802D923C_2BB66C(u8 arg0);
void func_802D9BFC_2BC02C(u8 arg0);
void func_802D9FB4_2BC3E4(u8 arg0);
void func_802D9FE4_2BC414(u8 arg0);
void func_802DA4CC_2BC8FC(u8 arg0);
void func_802DA7CC_2BCBFC(u8 arg0);
void func_802DAA20_2BCE50(u8 arg0);
void func_802DACA0_2BD0D0(u8 arg0);
void func_802DAD00_2BD130(u8 arg0);
void func_802DAEBC_2BD2EC(u8 arg0);
void func_802DB390_2BD7C0(u8 arg0);
void func_802DB3F0_2BD820(u8 arg0);
void func_802DB620_2BDA50(u8 arg0);
void func_802DBF54_2BE384(u8 arg0);
void func_802DC4A0_2BE8D0(u8 arg0);
void func_802DC4D0_2BE900(u8 arg0);
void func_802DD668_2BFA98(u8 arg0);
void func_802DDE3C_2C026C(s32 arg0);
void func_802DEB5C_2C0F8C(u8 arg0);
void func_802DEDE4_2C1214(u8 arg0);
void func_802DF4C8_2C18F8(u8 arg0);
void func_802DF98C_2C1DBC(u8 arg0);
void func_802E07B4_2C2BE4(u8 arg0);
void func_802E0820_2C2C50(u8 arg0);
void func_802E088C_2C2CBC(u8 arg0);
void func_802E0958_2C2D88(u8 arg0);
void func_802E0CF8_2C3128(u8 arg0);
void func_802E0D20_2C3150(u8 arg0);
void func_802E0D48_2C3178(u8 arg0);
void func_802E0B08_2C2F38(u8);

void func_802D5980_2B7DB0(void);
void MakeTrainVulnerable(void);
void func_802D62B4_2B86E4(void);
void func_802D6340_2B8770(void);
void func_802D670C_2B8B3C(void);
void func_802D69EC_2B8E1C(void);
void func_802D6A4C_2B8E7C(void);
void func_802D6F4C_2B937C(void);
void func_802D7114_2B9544(void);
void func_802D7298_2B96C8(void);
void func_802D7350_2B9780(void);
void func_802D77BC_2B9BEC(void);
void func_802DE584_2C09B4(u8 arg0);
void func_802DEFB4_2C13E4(u8 arg0);
void func_802DDFF0_2C0420(u8 arg0);
void func_802DB8D8_2BDD08(u8 arg0, s32 arg1, u8 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6, s16 arg7, f32 arg8);

extern u8 D_8004D1B1; // AI - Part of mission flag array D_8004D1B0
extern void (*siberiaMissionFuncTable[])(void); // (US D_802E0DF0_2C3220) (src: GUESS, high)
extern Vec3s D_802E0E6C_2C329C[5];
extern u32 D_802E0E8C_2C32BC[4];
extern Vec3s D_802E0E9C_2C32CC[5];
extern s32 D_802E0EBC_2C32EC[3][2];
extern Unk8014DD50 D_802E0ED4_2C3304[16];
extern Unk8014DD50 *D_802E0FD4_2C3404[4];
extern Unk8014DD50 D_802E0FE4_2C3414[12];
extern Unk8014DD50 *D_802E10A4_2C34D4[4];
extern Unk8014DD50 D_802E10B4_2C34E4[35];
extern Unk8014DD50 *D_802E12E4_2C3714[7];
extern Unk8014DD50 D_802E1300_2C3730[14];
extern Unk8014DD50 *D_802E13E0_2C3810[4];
extern Unk8014DD50 D_802E13F0_2C3820[4];
extern Unk8014DD50 *D_802E1430_2C3860[2];
extern Unk8014DD50 D_802E1438_2C3868[4];
extern Unk8014DD50 *D_802E1478_2C38A8[2];
extern Unk8014DD50 D_802E1480_2C38B0[12];
extern Unk8014DD50 *D_802E1540_2C3970[4];
extern u8 D_802E1550_2C3980[4];
extern Unk8014DD50 D_802E1554_2C3984[66];
extern Unk8014DD50 *D_802E1974_2C3DA4[11];
extern Unk8014DD50 D_802E1DA0_2C3DD0[54];
extern Unk8014DD50 *D_802E1D00_2C4130[9];
extern Unk8014DD50 *D_802E1D24_2C4154[4];
extern Unk8014DD50 D_802E1D34_2C4164[26];
extern Unk8014DD50 *D_802E1ED4_2C4304[2];
extern u32 D_802E1EDC_2C430C;
extern Unk8014DD50 D_802E1EE0_2C4310[22];
extern Unk8014DD50 *D_802E2040_2C4470[4];
extern Unk8014DD50 D_802E2050_2C4480[20];
extern Unk8014DD50 *D_802E2190_2C45C0[4];
extern Unk8014DD50 D_802E21A0_2C45D0[4];
extern Unk8014DD50 *D_802E21E0_2C4610[2];
extern Unk8014DD50 D_802E21E8_2C4618[4];
extern Unk8014DD50 *D_802E2228_2C4658[2];
extern u8 D_802E2230_2C4660[12];
extern Unk8014DD50 D_802E223C_2C466C[2];
extern Unk8014DD50 *D_802E225C_2C468C[1];
extern Unk8014DD50 D_802E2260_2C4690[2];
extern Unk8014DD50 *D_802E2280_2C46B0[1];
extern Unk8014DD50 D_802E2284_2C46B4[2];
extern Unk8014DD50 *D_802E22A4_2C46D4[1];
extern Unk8014DD50 D_802E22A8_2C46D8[22];
extern Unk8014DD50 *D_802E2408_2C4838[11];
extern Unk8014DD50 D_802E2434_2C4864[48];
extern Unk8014DD50 *D_802E2734_2C4B64[12];
extern s32 D_802E2764_2C4B94;
extern Unk8014DD50 D_802E2768_2C4B98;
extern Unk8014DD50 D_802E2778_2C4BA8;
extern Unk8014DD50 *D_802E2788_2C4BB8[1];
extern Unk8014DD50 D_802E2790_2C4BC0[97];
extern Unk8014DD50 *D_802E2DA0_2C51D0[12];
extern Unk8014DD50 D_802E2DD0_2C5200[4];
extern Unk8014DD50 D_802E2E10_2C5240;
extern Unk8014DD50 D_802E2E20_2C5250;
extern Unk8014DD50 *D_802E2E30_2C5260[2];
extern Unk8014DD50 D_802E2E38_2C5268;
extern Unk8014DD50 D_802E2E48_2C5278;
extern Unk8014DD50 D_802E2E58_2C5288;
extern Unk8014DD50 D_802E2E68_2C5298;
extern Unk8014DD50 D_802E2E78_2C52A8;
extern const u32 jtbl_802E2FA8_2C53D8[5];
extern const u32 jtbl_802E2FBC_2C53EC[7];
extern const u32 jtbl_802E2FF8_2C5428[5];
extern const u32 jtbl_802E300C_2C543C[13];
extern const f64 D_802E3070_2C54A0[];
extern const f64 D_802E3078_2C54A8[];
extern const f64 D_802E3080_2C54B0[];
extern const f64 D_802E3088_2C54B8[];
extern s32 siberiaWarriorsRemaining; // (US D_802E3100) (src: GUESS, medium)
extern Unk8014DD50 modFlierParts[7]; // Mod
void ModFlyingGunnerUpdate(u8 arg0); // Mod
void ModFlierDeath(u8 arg0); // Mod

void ModSiberiaQueenDeath(u8 arg0); // Mod

/* Mod: the Vampire */
#define MOD_SIBERIA_VAMPIRE 0x2C // its alien type
extern Gfx modVampireNoModel[];
void ModVampireUpdate(u8 arg0);
void ModVampireDeath(u8 arg0);

#endif
