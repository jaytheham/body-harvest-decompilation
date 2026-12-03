#ifndef OVERLAY_GAMEPLAY_INSIDE_158330_H
#define OVERLAY_GAMEPLAY_INSIDE_158330_H

void func_800705E0_1586A0(InteriorRoomData *arg0);
void func_800717B4_159874(void);
void func_80072300_15A3C0(void);
void func_8007343C_15B4FC(void);
void func_80072FB4_15B074(void);
void func_80073058_15B118(void);
void func_800736C4_15B784(void);
void func_800775F0_15F6B0(s32 arg0, s32 arg1);
void func_800787E8_1608A8(u8 arg0, u8 arg1);
void func_80071F08_159FC8(void);
u8 func_8007899C_160A5C(s32 arg0, s32 arg1);
void func_80078AD4_160B94(s32 arg0);
void func_800774E0_15F5A0(s32 arg0, f32 *arg1, f32 *arg2);
s32 func_8007A168_162228(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
s32 func_8007A370_162430(s32 arg0, s32 arg1);
s32 func_8007A414_1624D4(s32 arg0, s32 arg1, s32 arg2);
void func_80071D94_159E54(int arg0, unsigned char arg1, unsigned char arg2, unsigned char arg3);
s32 func_800703D0_158490(void);
s32 func_80079304_1613C4(void);
u8 func_800703EC_1584AC(void);
void func_80073A50_15BB10(void);
void func_80074FF0_15D0B0(void);
void func_80076538_15E5F8(s32 arg0);
void func_80076678_15E738(s32 arg0);
void func_800768B8_15E978(s32 arg0);
s32 func_8007C428_1644E8(s16 arg0, s16 arg1, s16 arg2, u16 arg3, s32 arg4, s32 arg5, s32 arg6, u32 arg7, s16 arg8);
void func_8007568C_15D74C(void);
void func_80071854_159914(void);
void func_8007313C_15B1FC(void);
void func_8007356C_15B62C(void);
void func_8007B124_1631E4(s32 arg0);
void func_8007A618_1626D8(void);
void func_80073714_15B7D4(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7);
s32 func_8007B51C_1635DC(s32 arg0);
s32 func_8007C2D0_164390(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s32 arg4, s32 arg5);
s32 func_8007C3C0_164480(f32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5);
void func_8007C420_1644E0(void);
s32 func_8007C698_164758(s32 arg0, s32 arg1);
void func_800794BC_16157C(void);
void func_80079658_161718(void);
void func_8007978C_16184C(void);
void func_80079954_161A14(void);
void func_80079C4C_161D0C(void);
void func_80079E50_161F10(void);
void func_8007A8AC_16296C(s32 arg0);
void func_8007B65C_16371C(Vec3f *arg0, Vec3f *arg1, f32 arg2, Unk8007CAA8_6A40 *arg3);
void func_8007BC18_163CD8(u8 arg0, f32 *arg1, f32 *arg2, s32 *arg3, s32 *arg4);
s32 func_8007BEC8_163F88(Vec3f *arg0, Vec3f *arg1, f32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, Unk8007CAA8_6A40 *arg7);
void func_80070294_158354(Unk8007CAA8_6A40 *arg0);
void func_80070F7C_15903C(s16 arg0, u8 arg1, u8 arg2);
void func_8007290C_15A9CC(void);
void func_8007279C_15A85C(void);
void func_80078D68_160E28(void);
void func_80077B94_15FC54(void);
void func_800784B8_160578(void);
void func_80073200_15B2C0(void);
void func_80071304_1593C4(void);
void func_8007A784_162844(s32 arg0);
void func_8007A818_1628D8(s32 arg0);
s32 func_8007A634_1626F4(s32 arg0);
s32 func_8007A6DC_16279C(s32 arg0);
void func_8007B1E0_1632A0(s32 arg0);
s32 func_8007B2F0_1633B0(s32 arg0);
void func_80071510_1595D0(void);
void func_80079330_1613F0(void);
void DrawOrCullRoomTile(s32 arg0, s32 arg1);
void func_80074D98_15CE58(s32 arg0);
void func_800773F4_15F4B4(Gfx *arg0, s32 arg1, s32 arg2, s32 arg3, u16 arg4, u16 arg5, u16 arg6, Mtx *arg7, s32 arg8, s16 arg9);
void func_80076A58_15EB18(u8 arg0, u16 *arg1, s32 *arg2, s16 *arg3, Gfx *arg4);
void func_80076C08_15ECC8(s32 *arg0, u16 *arg1, s16 *arg2, Mtx *arg3);
void func_80077010_15F0D0(s32 *arg0, u16 *arg1, s16 *arg2, s32 *arg3);
void func_8007774C_15F80C(s32 arg0, s32 arg1);
void func_80077A5C_15FB1C(s32 arg0, s32 arg1);
s32 func_80072E88_15AF48(void);
void func_8007AE40_162F00(void);
s32 func_8007C1DC_16429C(f32 arg0, f32 arg1, f32 arg2, f32 arg3, Unk8007CAA8_6A40 *arg4);
u8 func_800717A8_159868(void);

extern Vp screenViewportPhysical[];
// AI - Interior lighting constants
extern f32 D_8008DE00_175EC0;
extern f32 D_8008DE04_175EC4;
// AI - Interior lighting/room transition table
extern s32 D_8008DE08_175EC8[];
// AI - Interior lighting data block (contains ambient/light entries D_8008DE58, D_8008DE68, D_8008DE78)
extern InteriorLightData D_8008DE50_175F10;
// AI - Ambient light color (overlaps D_8008DE50_175F10)
extern u8 D_8008DE58_175F18;
// AI - Light list (overlaps D_8008DE50_175F10)
extern u8 D_8008DE68_175F28[];
// AI - Lighting/color data (overlaps D_8008DE50_175F10)
extern Unk8008DE78 D_8008DE78_175F38;
// AI - Interior special-effect entries (effect display list + enabled flag)
extern Unk8008DED0Entry D_8008DED0_175F90[];
// AI - Per-room effect/overlay display lists (indexed by currentLevel*0xB + variant)
extern Gfx *D_8008DFA0_176060[][11];
extern u8 D_F019540[];
// AI - Room object catalog: 25 rooms x 32 room-object types (geometry, dimensions, spawns, flags)
extern RoomObjectType interiorObjectCatalogue[25][32]; // was D_8008E0A8_176168 (src: GUESS, medium)
// AI - Per-room display-list pointers (8 pointers per room, 32 bytes each; indexed by levelIndex << 5)
extern InteriorRoomDisplayListTable D_8009C1A8_184268;
extern s32 D_8009C4C4_184584[]; // Fake symbol - dont' use
// AI - Per-world base offsets into the room object catalog (D_8008E0A8_176168) / room ranges
extern s32 D_8009C4C8_184588[];
// AI - Per-room misc data (8 s32 per room, 32 bytes each; indexed by levelIndex << 5)
extern InteriorRoomOffsetTable D_8009C4E4_1845A4;
// AI - Per-room configuration table (25 rooms; runtime pointer D_800E65C8)
extern Unk9C804 D_8009C804_1848C4[];
// AI - Room map/layout data (per-room tile map, 0x1E bytes per currentLevel)
extern InteriorRoomMapSize D_8009CD7C_184E3C[5][15];
// AI - Event building interior IDs (first set) that count as visited for missions
extern InteriorPrimaryEventBuildings D_8009CE14_184ED4;
// AI - Second event building interior IDs that count as visited for missions
extern InteriorEventBuildings D_8009CE34_184EF4;
extern InteriorRoomData D_800D6460[254];
extern u8 roomGridFlags[0x132]; // was D_800E6468 (src: GUESS, medium)
extern s32 D_800E65B0;
extern s32 D_800E65B4;
// AI - Pointer to the current room's object catalog (D_8008E0A8_176168[levelIndex][0])
extern RoomObjectType *D_800E65BC;
// AI - Pointer to the current room's display lists (D_8009C1A8 + levelIndex*32)
extern Gfx **D_800E65C0;
// AI - Pointer to the current room's misc data (D_8009C4E4 + levelIndex*32)
extern s32 *D_800E65C4;
// AI - Pointer to the current room's configuration record (D_8009C804[levelIndex])
extern Unk9C804 *currentRoomConfig; // was D_800E65C8 (src: GUESS, high)
// AI - Camera/interaction center X offset for the current room
extern s32 D_800E65CC;
extern s32 D_800E65D0;
extern s32 D_800E65D4;
extern s32 D_800E65D8;
extern s32 D_800E65DC;
extern f32 D_800E65E0;
// AI - Current building interior layout record (D_800D6460 + buildingInteriorToLoadId*0x100)
extern InteriorRoomData *D_800E65E8;
extern u8 D_800E65EC;
extern u8 D_800E65ED;
extern s32 D_800E65F0;
extern s32 D_800E65F4;
extern s32 D_800E65F8;
extern s32 D_800E65FC;
extern s32 D_800E6600;
extern s32 D_800E6604;
extern s32 D_800E6608;
extern s32 D_800E660C;
extern s32 D_800E6610;
extern s32 D_800E6614;
extern s32 D_800E6618;
extern s32 D_800E661C;
extern s32 D_800E6620;
extern s32 D_800E6624;
extern s32 D_800E6628;
extern s32 D_800E662C;
extern s32 D_800E6630;
extern s16 D_800E6632;
extern u8 D_800E6633;
extern s32 D_800E6634;
extern s32 D_800E6638;
extern Vec3f D_800E6640;
extern s16 D_800E664C;
extern u8 D_800E664E;
extern Vec3f D_800E6650;
extern Vec3f D_800E6660;
extern Vec3f D_800E6670;
extern Vec3f D_800E6680;
extern s32 D_800E668C; // Number of objects in the current room (D_800E66A8 entries)
extern s32 D_800E6690;
extern s32 D_800E6694;
extern s32 D_800E6698;
extern s32 D_800E669C;
extern s8 D_800E66A0;
extern s8 D_800E66A1;
// AI - Room sub-selector (InteriorRoomData.roomSetIndex); added to the world base to form levelIndex
extern s32 D_800E66A4;
// AI - Placed room object instances for the current room (built from the InteriorRoomData record)
extern RoomObjectInstance D_800E66A8[];
extern u8 D_800E69A7[];
// AI - Tile map copied from the interior record (InteriorRoomData.tileMap)
extern u8 D_800E69A8[100];
extern s32 D_800EAE90;
extern const f64 D_800A4AA0_18CB60[1];
extern const f64 D_800A4AA8_18CB68[1];
extern const f32 D_800A4AB8_18CB78[1];
extern const InteriorAngleScale D_800A4AC0_18CB80;

#endif
