# Body Harvest save format (EEPROM)

All save code lives in `src/core/1050.c`; the RAM image is `saveFileBuffer[0x1BD]` (US `0x800431C0`). US and EU use identical code and layout (no `VERSION_EU` branches in the save routines). All multi-byte values are **little-endian**, written byte by byte.

## Device and I/O

* The cartridge has a 4 Kbit EEPROM: 64 blocks of 8 bytes = 0x200 bytes. `osEepromProbe` only gates I/O (`D_80047608 != 0`).
* Every read and write is a single `osEepromLong{Read,Write}(…, block 0, saveFileBuffer, 0x1BD)`. libultra transfers whole 8-byte blocks, so 0x38 blocks = **0x1C0 bytes** move each time:
  * EEPROM `0x1BD-0x1BF` round-trip through the three BSS bytes after the buffer (`D_8004337D`, `D_8004337E[2]`). Boot reads overwrite them; every save writes back whatever is there. No checksum covers them.
  * EEPROM `0x1C0-0x1FF` (blocks 56-63) are **never read or written**.
* Checksums are a 16-bit additive sum of bytes (`func_800015B4_21B4`, which also stamps version `0x1C` into the block's first byte). `validateSaveVersionAndChecksum` checks both.

## Requests (thread 7, `func_80002EF8_3AF8`, selector `D_800476A0`)

| Req | Action | Writes |
|---|---|---|
| 1 | Save game: high scores, `guess_prepareToSaveGame(currentSaveFileIndex)`, global checksum | whole image |
| 6 | High scores only | whole image |
| 3 | Reset current slot (`func_800021CC_2DCC`) | whole image |
| 4 | Wipe everything, then reload high scores | whole image |
| 5 | Copy slot `D_80047F88` to `D_80047F8C` (0x76 data bytes) | whole image |

Boot (`guess_restoreSavedData`): read, check the global block; on failure **wipe everything** (zero `0x000-0x1BC`, default high scores, three empty slots). High scores are then checked separately and defaulted on failure. A slot is checked only when loaded; a bad slot is reset to empty and loaded.

## Global layout

| EEPROM | Size | Contents | Checksum coverage |
|---|---|---|---|
| 0x000 | 1 | Version `0x1C` | — |
| 0x001 | 1 | 3× or adaptive terrain distance and hi-res size in modded builds, 0 otherwise. See "Display options" | none |
| 0x002 | 2 | Global checksum = sum of 0x004-0x1BC (0x1B9 bytes) | — |
| 0x004 | 1 | High-score block version `0x1C` | global |
| 0x005 | 1 | Display options (modded builds; vanilla never writes it, so 0 on vanilla saves). See "Display options" | global |
| 0x006 | 2 | High-score checksum = sum of 0x008-0x04E (0x47 bytes) | global |
| 0x008 | 1 | `languageIndex` (`D_800431C8`); `0xFF` after defaults are written | both |
| 0x009 | 5 × 14 | High-score table `D_80047FB8[5]` (below) | both |
| 0x04F | 0x7A | Slot 0 | global + slot |
| 0x0C9 | 0x7A | Slot 1 | global + slot |
| 0x143 | 0x7A | Slot 2 | global + slot |
| 0x1BD | 3 | Garbage carried by `D_8004337D/E` (see above) | none |
| 0x1C0 | 0x40 | **Never accessed** | none |

High-score entry (14 bytes): `name[6]`, `score` s32 (4), `humansKilled` (1 byte; RAM is s16, so totals above 255 wrap), `secondsTaken` (3 bytes, 24-bit). Defaults come from `D_80031310_31F10`.

## Slot layout

Slot n starts at `0x4F + n*0x7A`: `[+0]` version `0x1C`, `[+1]` **unused** (0, covered only by the global checksum), `[+2..3]` slot checksum = sum of the 0x76 data bytes, `[+4..+0x79]` data. Data offsets below are relative to `+4` (slot 0 data is at EEPROM 0x053, slot 1 at 0x0CD, slot 2 at 0x147). "Lifetime" says when the game clears the RAM variable: **save** = only by new game/slot reset, **level** = cleared at every level start by `func_80007570_8170`.

| Data off | Size | Variable | Encoding / bits | Empty-slot value | Lifetime |
|---|---|---|---|---|---|
| 0x00 | 6×8 | `D_80052A98[6]` per-level stats | per entry: score s32 (4); humansKilled (1, RAM u16 → wraps at 256); secondsElapsed (3, but RAM is **u16**, so byte 3 is always 0 and ignored on load) | 0 | save |
| 0x30 | 1 | `currentLevel` (bits 0-3), `levelsCompleted` (bits 4-7) | level 1-5 (Greece, Java, America, Siberia, Comet), completed 0-5. Load: level = `b & 0xF`, completed = `b >> 4` | 0x01 | save |
| 0x31 | 1 | `warpPointNumber` | bits 0-3 = warp 0-5; load masks `& 0xF`, so bits 4-7 are discarded | 0 | level |
| 0x32 | 4 | `gameState` (options) | bits 0-1 blood (0/1/3; German load clears bit 1), bit 2 invert aim, bits 3-4 music vol, bits 5-6 SFX vol, **bits 7-31 unused** | 0x7B | save |
| 0x36 | 6 | `D_80047FA8` save-file name | ASCII-ish (name entry writes `windowSelection + 0x2B`, space-padded); not NUL-terminated (`D_80047FAE` is zeroed on load) | `"Empty\0"` | save |
| 0x3C | 7 | `weaponSlots[7]` | weapon IDs (index into `aAmmunition` and the shift table, < 20) | `{2,0,0,0,0,0,0}` | level |
| 0x43 | 8 | `D_8004DC48` key/mission flags u64 | see "Key flags" | 1 (bit 0) | level |
| 0x4B | 1 | `D_8004DC5C` (bits 4-7) / `D_8004DC5E` (bits 0-3) | weapon crystals this level 0-3 / total alien artifacts 0-12. Load uses `b >> 4`, so all 4 high bits are read | 0 | crystals: level; artifacts: save |
| 0x4C | 2 | `alienArtefacts` | 3 bits per level: bit `3*(level-1)+i`, i = event building 0-2 (`D_8009CE14_184ED4`). Bits 0-11 used (4 levels); Comet has no entries, so bits 12-14 are only set by the artifact cheat on Comet; **bit 15 unused** | 0 | save |
| 0x4E | 2 | `D_80048028` weapon-crystal buildings visited | same 3-per-level layout (`D_8009CE34_184EF4`). Bits 0-11 used; bits 12-14 are read at Comet start as its crystal count; **bit 15 unused** | 0 | save |
| 0x50 | 8 | `D_8004DC50` Daisy messages played | see "Daisy message bits" | 0 | level |
| 0x58 | 4 | `D_80052A90` ms in current level | forced to 1 if 0 when saving | 0 | level |
| 0x5C | 1 | `beaconsDeployed` | 0-5, index into `D_8003E000_3EC00`; raised to `warpPointNumber` on load | 0 | level |
| 0x5D | 4 | `missionCompleteSet` | bit m = mission m done. Parser allows ≤ 24 missions (Greece 23, Java 24, America 23, Siberia 22, Comet 24): **bits 24-31 unused** | 0 | level |
| 0x61 | 4 | `missionFailSet` | same, **bits 24-31 unused** | 0 | level |
| 0x65 | 7 | ammo for each `weaponSlots[i]` | `aAmmunition[w] >> D_80031374_31F74[w]` (shotgun /2, machine gun /4, others /1), whole byte used | 0 | level |
| 0x6C | 1 | `currentObjective` | whole byte | 0 | level |
| 0x6D | 1 | `gameInfoFlags` | bit 0 set on level complete but **never read**; bit 1 Black Adam cheat; bit 2 Snuffle cheat; **bit 3 unused**; bit 4 boss-replay mode (skip dialogue, return to menu); **bit 5 unused**; bit 6 easy mode (re-derived from bit 7 at level start); bit 7 easy mode chosen | 0 | save (cleared by new game) |
| 0x6E | 4 | `aAmmunition[14]`, `[16]`, `[17]`, `[15]` | Alpha-1 ammo, 1 byte each | 0 | level |
| 0x72 | 1 | `weaponSlots[7]` (mod) | the added weapon slot: weapon ID as at 0x3C. Unused in vanilla | 0 | level |
| 0x73 | 1 | its ammo (mod) | shifted as at 0x65. Unused in vanilla | 0 | level |
| 0x74 | 2 | **Unused** | never written by `guess_prepareToSaveGame`, never read | 0 only after a full wipe | — |

Notes:

* `func_800021CC_2DCC` (reset slot) clears data 0x00-0x73 only (0x00-0x71 in vanilla). **0x74-0x75 keep their old contents** until a full wipe; `guess_prepareToSaveGame` also leaves them alone, so they survive saves, and request 5 copies them.
* Stats entry 5 (data 0x28-0x2F) belongs to no level (levels 1-5 use entries 0-4) and is always 0, but the 6-iteration loops in `GetSaveFileTotalScore` and in `src/overlay_gameplay/frontend/40720.c` add it to total score and time.
* The frontend reads the slot buffer directly: `GetSaveFileLevel` (data 0x30), `getSaveFileName` (0x36), `GetSaveFileTotalScore` (0x00-0x2F, score words). `func_80002C58_3858` has no callers and reads data 0x49-0x4C, a stale offset for the play-time word, which is now at 0x58.

### Key flags (`D_8004DC48`, data 0x43)

Per-level flag space, reset to 1 at level start. Set by `func_800072CC_7ECC` (bit 0x41 instead triggers level completion), cleared by `func_800073B8_7FB8` and tested by `func_8000726C_7E6C`. Sources:

* Bits 0-11 are the level's inventory items shown in the inventory screen (`func_800722A4_42754`). Bit 0 is also set when entering an interior.
* Bits 0x38-0x3F are cleared when an interior loads; bit 0x3F is America's key 2 from dialogue.
* Mission scripts: `B9 k`/`BA k` test, command `A2 (k+100)` sets. Dialogue sets `keyNumber`; interiors set room and event IDs from interior data; there are a few hard-coded IDs in C.

Bits referenced by mission scripts (parsed from the US ROM with the `ParseMissionFile` grammar; the mission and dialogue counts match `docs/mission-data-runtime.md`), plus hard-coded code literals:

| Level | Tested (B9/BA) | Set (A2) |
|---|---|---|
| Greece | 0 6-15 18-21 25 26 28-32 34 36 46 47 49 | 12-14 24 44 46-48 |
| Java | 0 1 3-8 11 12 15-22 30 32 56-62 | 8 11-13 18-21 |
| America | 2 4-8 13-18 20 22-24 29 30 44-46 49 52 54 55 63 | 13 18 24 44-46 51 52 |
| Siberia | 0 2-5 12-15 28 30 31 33 36 40 41 44 46 49 52 54 56 | 11 20 26-28 30 31 35 37 38 40 44 46 52 |
| Comet | 0 19 20 22 27 28 30 31 | 10-20 22 28 40 |

Bits 42, 50 and 53 are the only ones unreferenced in every level by scripts, the inventory range, the interior-temporary range and C literals. **Check them against interior room/event data and dialogue key numbers before using them.**

### Daisy message bits (`D_8004DC50`, data 0x50)

`guess_checkMissions` walks the 64 dialogue rules; rule k uses index `63-k`, but the flag is computed as an **int** `1 << index` (32-bit `sllv`, then sign-extended to 64 bits; confirmed in asm). Consequences:

* Indices i and i+32 share bit `i & 31`. In America, two Daisy rules (indices 36 and 4) share bit 4, so playing either one suppresses the other.
* Indices 31 and 63 OR `0xFFFFFFFF80000000`. Every level has a Daisy rule at index 31 (Greece, Java, America, Siberia) or 63 (Comet), so the high word is only ever all-zeros or all-ones.
* Low-word usage: Greece uses all 32 bits; Java bits 0-1 and 14-31; America 0-4, 9-19 and 23-27 plus 31; Siberia 0-6 and 18-31; Comet 21 and 24-31.

### Display options (global 0x001 and 0x005)

Modded builds keep the pause-menu display and controller settings in these bytes, shared by every save slot. Zero in both bytes selects the default display and input behavior.

| Bit | Meaning |
|---|---|
| 0 | Anti-aliasing off (VI AA mode 2) |
| 1 | VI dither filter off |
| 2 | Widescreen (16:9) on |
| 3 | Hi-res on (applied only with an Expansion Pak): 480 pixels wide, or the width in byte 0x001 |
| 4 | Extended terrain distance (applied only with an Expansion Pak). Defaults to 2× when set. Byte 0x001 can change it to 3× or adaptive. |
| 5-7 | Analog stick curve: 0 is the default straight line, 1-3 bow above linear, 4-6 bow below linear; 7 is reserved |

Byte 0x001 is 0, or `0xA` in the high nibble with these low bits (`PackExtraDisplaySettings`, `FD80.c`):

| Bit | Meaning |
|---|---|
| 0-1 | 3 for 3× terrain distance, 2 for adaptive, otherwise 0 |
| 2-3 | Hi-res width: 0 is 480, 1 is 640. The height isn't saved: it is 280 on PAL and 240 on NTSC |

* Load: `LoadDisplaySettings` in `GameThreadMain`, after the boot restore and `InitTextAndViFeatures`, applies them with `ApplyDisplaySettings` (`FD80.c`).
* Save: a setting change sets `displaySettingsSavePending`. The controller thread writes both settings bytes in EEPROM block 0 and patches the global checksum by the change to byte 0x005. Full-image saves retain both settings bytes.
* `guess_deleteSavedData` re-stamps the current value after zeroing, so the options survive an "erase all" (request 4).
* The global checksum stays compatible with the vanilla game. Older modded builds read adaptive terrain distance as 2×, and 3× saves as 2× through bit 4 (or as 3× while byte 0x001 is `0xA3`, that is, at 480 or 320 pixels wide) and every hi-res size as 480×270.

## Free space

### Usable without changing the vanilla format

Old saves stay valid, and the vanilla game loads and re-saves these bits without disturbing them unless noted.

| Where | Bits | Scope | Caveats |
|---|---|---|---|
| `gameState` bits 7-31 (data 0x32-0x35) | **25** | per slot, persistent | The best option. Fully round-tripped by load and save; only the options menu writes bits 0-6. Empty slots default to 0 |
| Slot data 0x74-0x75 | **16** | per slot, persistent | Round-tripped and checksummed. Clear them yourself in `func_800021CC_2DCC`, because reset leaves stale data |
| `gameInfoFlags` bits 3 and 5 (data 0x6D) | 2 | per slot, persistent | Round-tripped. Bit 0 is also free if you drop its write in `func_800072CC_7ECC` (nothing reads it) |
| `alienArtefacts` bit 15, `D_80048028` bit 15 | 2 | per slot, persistent | — |
| `missionCompleteSet`/`missionFailSet` bits 24-31 | 16 | per slot, cleared each level | Mission IDs stop at 23 |
| Slot header byte +1 (EEPROM 0x050/0x0CA/0x144) | 8 ×3 | per slot | Global checksum only. Vanilla never writes it and a full wipe zeroes it |
| `warpPointNumber` high nibble (data 0x31) | 4 | per slot | Load masks it off, so read the raw buffer; vanilla re-saves zero it |
| Stats byte 7 of each entry (data 0x07, 0x0F, … 0x2F) | 8 ×6 | per slot | Load discards it (u16); vanilla re-saves zero it |
| EEPROM 0x1C0-0x1FF | **512** | global | Never touched by vanilla, so it is the place for anything big. Give it its own version byte and checksum. Extend the buffer to 0x200 and the transfer length to 0x200; requests 3, 4 and 5 must reset, wipe and copy your per-slot parts |
| EEPROM 0x1BD-0x1BF | 24 | global | Already persisted through `D_8004337D/E`, with no checksum; old saves hold garbage. Fold them into the extended block instead of relying on BSS placement |

### Free only with code changes

* Stats entry 5 (data 0x28-0x2F, 8 bytes per slot): stop the 6-entry totals from summing it.
* `D_8004DC50` high word (32 bits): change the OR/test to `(u32)(1 << index)` to drop the sign extension. Using `1ULL << index` instead would move indices 32-63 into the high word, which then would not be free.
* Name bytes bit 7 (6 bits per slot), level byte bits 3 and 7: mask them on load and in `GetSaveFileLevel`/`getSaveFileName`.
* Key flags 42/50/53: after verifying them against interior and dialogue data.

Not free: weapon slot IDs and ammo bytes, `currentObjective`, `beaconsDeployed`, the crystal/artifact nibble byte (both nibbles are read back whole) and the play-time word.

## Vanilla quirks found

* Per-level `humansKilled` and the high-score `humansKilled` are saved as one byte (mod 256).
* `D_8004DC50` aliasing and sign extension (above).
* EEPROM transfers move 3 bytes past `saveFileBuffer`.
* `func_80002C58_3858` is dead code with a stale offset.
* `include/structs.h` `SaveSlotData` is partly mislabelled: `levelAndArea` high nibble is `levelsCompleted`, `saveData[6]` is the save name, `pad[2]` is the free 0x74-0x75, and `secondsElapsed[2]` of each `SaveAreaStat` is always 0.
