# Body Harvest mission data, US ROM

The outside overlay compiles a level's mission script into indexed RAM tables during setup. A mission ID is its ordinal in the stream, starting at zero. The engine polls groups of predicates and executes the command list for the transition that fires. Dialogue shares the predicate pool but has its own rule selection. Waves use a separate table indexed by wave ID.

## Locating and checking the stream

In `src.us/core/loader.c`, `loadLevelData` selects a ROM base from the table at ROM 0x327C4, indexed by level. Walk six MIO0 blocks using the big-endian packed length at header +4 rounded up to four bytes. Then skip the fixed sizes 0x40, 8, 0x400, 0x17E8, 4, 0xC00, 8, 0xF00 and 0x900. The next 0x800 bytes are copied directly to 0x80224680. Alignment to 16 bytes occurs *after* that copy. Outside initialization in `7F220.c` calls `func_800756DC_8468C` and then `func_80075E50_84E00`.

The following counts come from walking the five US ROM blocks by operand width. Extent includes the final 87. Predicates include dialogue predicates. Command counts include generated terminators.

| Level | ROM offset | Extent | Characters | Missions | Mission groups | Predicates | Commands | Map entries | Dialogue rules | Wave pairs |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| Greece | 0x1B386C | 1937 | 13 | 23 | 87 | 206 | 91 | 3 | 61 | 151 |
| Java | 0x218088 | 1756 | 13 | 24 | 76 | 178 | 75 | 2 | 50 | 189 |
| America | 0x27D424 | 1949 | 13 | 23 | 85 | 200 | 96 | 9 | 62 | 162 |
| Siberia | 0x2DD438 | 1991 | 12 | 22 | 50 | 126 | 135 | 12 | 46 | 174 |
| Comet | 0x342844 | 1138 | 2 | 24 | 48 | 93 | 90 | 4 | 11 | 129 |

## Reading in file order

All tokens and operands below are hexadecimal bytes. The parser peeks without advancing and dispatches according to the current section. An operand can have the same value as any delimiter.

1. **Characters.** Each `A8 type` initializes the first byte of a two-byte slot at D_8004D160. The second byte holds a runtime alien instance index. The parser accepts an initial A8, B0 or 90 and consumes an optional 87 after the character list.
2. **Random object selection.** B0 introduces repeated `weight object` alternatives up to 87. Select one at load time by taking RNG modulo total weight and subtracting successive weights. Copy the selected three-byte descriptor to D_8004D180. AF references that selection thereafter. The inner reader leaves its 87 for the outer parser, so the apparent outer B0 loop does not advance directly into another group. No US level above uses this section.
3. **Missions.** Repeat the text, object metadata, predicate groups and command sections below. Every shipped mission has at least one command-section marker. This matters because the group reader only returns on 84, 85 or 86. There is no mission length, count or explicit ID. After the command sections, the next byte begins another mission or 87 ends the list.
4. **Dialogue.** After the mission-list 87, read B7-prefixed response/message rules. Consume another separator and proceed to wave pairs.
5. **Wave links.** Copy successive two-byte entries into D_8014CFF0 up to the final 87 at a pair boundary. On wave failure (state 3) the first byte schedules the next wave. On wave success/mutation (state 2) the second byte does so. 93 suppresses scheduling. See `func_800AF52C_BE4DC` and `func_800AF5B0_BE560` in `trigger.c`. Reset fills 192 pairs with C1 C1, a distinct value from the explicit 93 sentinel.

## Mission text and object metadata

Each 90 starts another text slot at D_80149B60, with 50 bytes per slot and an 11-slot stride per mission. Copy bytes up to the next 90, B7, AC or AE. Within text, 80 and 81 consume the following byte literally. Slots 0, 1 and 2 supply start, completion and failure messages to the HUD text queue. The first *byte* selects special behavior: 6E suppresses custom text (the ROM contains the literal string `no description`), and 64 in slot 1 or 2 requests the default message if enabled. Five or more slots clear the mission's bit in D_8004D15C, enabling the associated announcements. Reset clears 0x2580 bytes and explicitly seeds those first three slots for each of 24 missions. The individual display roles of higher slots are unverified.

Each `AC object` or `AE object` creates a four-byte D_8014CEF0 entry: low seven bits of byte 0 are mission ID, bit 7 distinguishes AE, and bytes 1–3 hold the object. AE also increments the per-mission scanner count D_8014D188. Unused entries have mission ID 7F.

| Object bytes | Meaning at use time |
|---|---|
| 98 | Player's current position/controlled vehicle |
| 99 i | Building instance i |
| 9A i | Vehicle instance i |
| 9B i | Mission character slot i, resolved through its stored instance ID for position/health |
| AD x z | Fixed tile, world coordinates x and z shifted left eight |
| AF i | Resolve the selected descriptor in random slot i |

## Compiling and evaluating conditions

Each B7 (start), 82 (complete) or 83 (fail) allocates a six-byte group at D_801494C0. Bytes 0–4 are kind (1/2/3), mission ID, first predicate index, predicate count and command index (initially FF). Byte 5 carries delay in the dialogue version. Each following test appends a nine-byte record to D_8004D348. Its layout is `objectA[3], objectB[3], value, threshold, operation`. Only fields needed by the operation are written. An optional leading 88 is consumed. Predicates in one group are ANDed. Repeated groups of the same kind give alternative ways to trigger the same transition. A zero-count group never fires.

| Stream form | Runtime operation in core/53F0.c, func_800081D4_8DD4 |
|---|---|
| B3 / B2 | Always / never |
| obj 89 n 8B obj / obj 8A n 8B obj | Convert both X/Z positions to tiles, then compare squared distance with **2 × n²**, using < / ≥ |
| obj 8C / 8D | Damaged / undamaged, comparing current and type health, also checking the character removal flag |
| obj 8E / 8F | Destroyed / surviving, using health below one or the character removal flag |
| building B5 / B1 | B5 tests status bit 0x10. B1 succeeds when either 0x10 or bit 0 is clear |
| obj 91 obj / obj 92 obj | Inside / outside. Implemented cases include player in vehicle, player in building and character assigned to building |
| 95 m / 96 m | Mission m completed / failed |
| AA w / AB w | Wave w in state 2 / state 3 |
| 94 t 89 n 97 / 94 t 8A n 97 | Compile to A6 / A7 with timer t and threshold n. Test elapsed < n / ≥ n. Timer 1 also writes remaining time |
| B9 k / BA k | Player has / lacks key or game flag k |

84, 85 and 86 introduce the start, completion and failure command lists, in that order, each optional individually. The compiler patches *every* matching group for this mission and transition with the current D_801497C8 index. It converts each command to three bytes and appends a synthetic A9, even for an empty list. FF as a list index means there is nothing to execute.

During `func_80075AA4_84A54`, groups are visited in reverse allocation order. Start requires the active, completed and failed bits all clear. Completion and failure require active. Start sets D_8004D150 before executing its list. Completion/failure execute their lists, then clear active and set D_8004D154/D_8004D158 respectively. State changes are visible to later checks in the same pass, so order can decide competing transitions. Sixteen callback slots are visited after the groups. The timer array is initialized to FF. The update walks slots 14 down to 0 every twentieth counter tick. The matching C compares a u8 with -1, so that expression should not be relied on to preserve FF as a stopped value.

**Worked example.** Greece starts its mission list at ROM 0x1B3887. Mission 0 reads `B7 B3 | 82 B9 0B | 83 B2 | 85 A2 7C A3 00`. Its three groups test always, possession of key 11, and never, respectively. Only the completion group receives command index 0. The generated list is `[A2,7C,00] [A3,00,00] [A9,–,–]`. Completion sets flag 24 (0x7C minus 0x64) and calls Greece's level handler with argument zero. Because the groups run backwards, its completion check on the initial pass precedes its unconditional start.

## Command dispatch

Every source command 9C–A5 consumes one argument byte. 9E can additionally consume `B4 object`, placing the descriptor in D_80149AF8 and its index in command byte 2. Without B4 the reader leaves that byte untouched, though the executor still uses it. Other commands set byte 2 to zero.

| Opcode | Effect of argument v in func_80073DC0_82D70 |
|---|---|
| 9C | Activate/place vehicle instance v through func_800FD858_10C808 |
| 9D | Invoke cheat v and queue its message |
| 9E | Assign character slot v to the destination. For a building, write v into its rotationIndex field. Otherwise resolve X/Z, create the slot's alien type, set its X to X−0x104 and Z to Z, and remember its instance index |
| 9F | Schedule wave v through func_800AF764_BE714 |
| A0 | Spawn a power-up of type v at a randomized position near and ahead of the player |
| A1 | Consumes its argument and occupies a record. The executor has no case for it |
| A2 | v ≤ 100 decimal awards 100 × v score. A5–AB hex invoke inventory handler func_801391DC_14818C with slot v−A3. In argument order the amounts are −32768, 10, 10, 100, 5, 3 and −32768. Other values above 100 call the key/flag setter with v−100 |
| A3 | Call the level overlay dispatcher with v−20×(level−1), second argument zero |
| A4 | Play dialogue v+50×(level−1) |
| A5 | Reset timer v to zero. Timer 1 also records the current mission and clears its remaining-time display value |

## Dialogue conversion and selection

The dialogue parser builds six-byte entries in D_8004D1C8: `[4, selector, predicateStart, predicateCount, dialogueID−1, delay]`. The selector prefix is special syntax. For example, Greece uses `B7 98 89 00 8B 9B 02 88 B9 00 84 A4 01`. The apparent zero-distance test supplies **character selector 2**. Only `B9 00` enters the predicate pool. Asking character 2 for a response while flag 0 is set returns dialogue index 0. The lookup scans forward for the first qualifying response and returns 1 as its fallback.

The other prefix is `B7 B9 selector separator`; the parser expects selectors 46 or 47 and warns on others. If 94 immediately follows, it strips a five-byte timer expression and retains its threshold as a delay. Otherwise the delay defaults to 3. Remaining conditions compile normally. Both forms consume two trailer bytes and store the following byte minus one. Several prefix and trailer bytes are simply skipped by the game.

The automatic Daisy-message checker scans selectors ≥46 starting when the outside update counter reaches 0xDD. A qualifying rule starts a shared countdown at delay × 30. Losing eligibility can cancel it. At expiry the checker plays the stored index, changes the first predicate to B2, disables the rule and records a played bit. These rules and character responses share the general predicate evaluator.

## Post-parse processing

Immediately after compilation, `func_80075E50_84E00` walks the generated commands and adjusts each 9C vehicle's initial state, then calls `func_800FAD10_109CC0`. It builds an eight-word building mask from 99 descriptors in all 64 map slots. It independently scans the raw block for `82 99 id 8E` (a completion group starting with that building's destruction), then intersects the two masks. This scan checks every byte offset and looks ahead three bytes, even near the end. The matching implementation ORs into a local mask without clearing it first, so only the positively identified bits are dependable before intersection. A second raw scan tracks 82/83 ordering but yields no stored result. The scanner code in `AE0E0.c` queries the resulting bitset.

The parse and mask passes have different purposes. To decode mission logic, preserve operand boundaries, group ordering, and the command-index fixups. Searching for individual token values inside the raw 0x800 bytes cannot recover those relationships.
