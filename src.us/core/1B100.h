#ifndef CORE_1B100_H
#define CORE_1B100_H

/* Functions defined in 1B100.c. */
void func_8001A500_1B100(s32);
void func_8001A54C_1B14C(u8 *arg0);
void func_8001A598_1B198(u8 *arg0);
void func_8001A650_1B250(s16);
s32 func_8001A7A0_1B3A0(s16);
void func_8001A828_1B428(void);

extern NameRef D_800344B4_350B4[]; // English string table
extern NameRef D_80034C44_35844[]; // French string table
extern NameRef D_80034D0C_3590C[]; // German string table
extern s32 D_80034574_35174[];
extern MessageEntry D_800344B0_350B0[];
extern u8 D_8006C580[]; // comms ring buffer (8 entries x 0x28 bytes)
extern u16 D_8006C6C0;
extern u16 D_8006C6C2;
extern u16 D_8006C6C8;
extern u16 D_8006C6CA;
extern u16 D_8006C6CC;
extern u16 D_8006C6CE;
extern s32 D_8006C6D0;
extern s16 D_8006C6D4;
extern u8 D_8006C6D8;
extern u8 D_8006C6D9;

#endif
