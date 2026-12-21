# Shiftable builds

The matching build places everything by layout: code, data and BSS can grow or shrink, and what follows moves with it. Both ROMs still match. This page explains how, and what to keep in mind when adding to the yaml or the symbol files.

## What moves

- **Overlays follow what precedes them.** `vram_classes` in `bh.us.yaml`/`bh.eu.yaml` link the gameplay overlays at the end of core's BSS, the shared buffers after the largest gameplay overlay, and each level overlay after the buffers. Core at `0x80000400` is the only fixed section address.
- **BSS that no C file declares yet is generated.** A `gap_bss` subsegment (`tools/splat_ext/gap_bss.py`) becomes an asm file of labelled `.space`, so the BSS after it reaches its original address without `. = ABSOLUTE()`. Each file ends with a `<path>_end` label.
- **Core's shared BSS block is C.** From the start of core's BSS (0x8003FB20, the audio command buffers and audio thread) the variables of 1050.c, 53F0.c and others are interleaved in one block. `src/core/commons.c` and `commons_2.c` define it in address order (both versions; EU is the same layout 0x30 higher). A name for a field or element inside one is written as the member or element in C; the few that IDO needs as second names are listed in `undefined_syms.<version>.txt` with the files that still need them.
- **Overlay BSS that no owning C file defines yet is C too.** `bss_<vram>.c` files in the outside, inside and frontend overlays (and `src/libultra/bss_800700C0.c`) define it in address order, each linked where its gap was. EU shares them, except the frontend (laid out differently in EU), which keeps its gap_bss.
- **A C file's own BSS is `.c_bss`** (`tools/splat_ext/c_bss.py`): it is linked in order with no fixed address. Loading that type also defines `<path>_c_bss` before each C object's BSS and `<path>_c_rodata` before its rodata (splat already defines `<path>_c` before its data), and writes auto symbols inside a C file's BSS or data relative to those labels.
- **The shared gameplay buffers** (frame buffers, level tables, ...) are a BSS-only segment of type `shared_bss` (`tools/splat_ext/shared_bss.py`), labelled for every segment that references them.
- **Symbols are relative.** Entries in `undefined_syms.<version>.txt` are written as `label + offset`, `ALIGN(<path>_c_bss, 0x10) + offset`, a segment symbol such as `_overlay_gameplay_insideSegmentTextEnd`, or `overlay_level_<level>_data_bin + offset` for the level variables in each level's data area.
- **Auto symbols never override definitions.** `tools/filter_undefined_syms.py` drops undefined_syms_auto entries for names that an object or `undefined_syms.<version>.txt` defines, so a variable stops being pinned once C defines it. It also drops entries that pin a name to an address in the RAM the layout moves (0x80000400 to 0x803FFFFF) when nothing references the name, so a later use of such a name fails to link instead of reading the old address.

## What stays fixed

These do not depend on where anything is linked:

- hardware registers and the boot globals in low memory (`osTvType`, ...);
- segmented addresses (`0x05001234`), which are offsets into asset banks;
- the Z-buffer, at the top of 4 MB RDRAM (`D_803DA800 = 0x80400000 - 0x25800`).

The level's model banks are loaded after its code at run time and must end below the Z-buffer. The linker does not see them, so both build paths run `tools/check_memory_limits.py` after linking, which repeats the loader's arithmetic and fails the build when they no longer fit. Run it with `--verbose` to see how much room each level has left.

## Adding to it

- Name a new BSS gap `gap_bss` with the vram where the preceding BSS ends, and give the segment `bss_size`. A symbol that only C uses must be in `symbol_addrs.<version>.txt` to get a label.
- The outside overlay's `.data` is reloaded after every building and full-screen menu, while its BSS keeps its values. State that describes something in BSS must be in BSS too, and be set at level start.
- Don't add a numeric RAM address to `undefined_syms.<version>.txt`. Write it relative to the label, file or segment it lives in.
- A variable that a file must define for codegen but that lives in another file goes in `common_symbols.txt` (see Common symbols below).
- In EU, plain `D_` names mean US addresses. Generated EU names use `eu_D_<vram>`.

## Custom builds

Every build on this branch is a custom build: the game draws with F3DEX3, so `.\tools\make.ps1` (or `make`) builds a ROM that does not match the original and checks no SHA1. The ROM is complete, and its header CRC is recomputed on every build so it boots.

Every variable is defined where it lives. Where IDO's layout rules get in the way, the C works around them rather than the build: in F9230.c, `D_801575C8` and `D_801575CC` follow a function static, and IDO lays out BSS in order of first use, so they are defined after that function, and the function before it reaches `D_801575CC` through a second name, `D_801575CC_Turn` (undefined_syms).

### Common symbols

Some files define a variable that lives in another file: 53F0.c and FD80.c define variables of commons.c and commons_2.c, CFE30.c one of bss_8014F820.c, and 158330.c one of bss_800A5860.c. IDO 5.3 shares a `%hi` across a variable's offsets only when the variable is defined in the same file; `extern` (or `-common`) gives each offset its own `%hi` and changes 5 functions. The original storage is in the owner's BSS, interleaved with its variables the way a linker places common symbols, so the original link had them as common symbols, but IDO 5.3 emits a definition as plain `.bss`.

`tools/common_symbols.py` does what the original link did. Before every link (both build paths), it makes each name in `common_symbols.txt` a common symbol in every object but its owner's, and empties a `.bss` that holds nothing else. The code is unchanged, the linker resolves the name to the owner's definition, and the four files' BSS is linked in the layout like any other file's (at the end of its segment's BSS, empty in the matching build), so variables added to them take room of their own. The build stops, before any object is written, if a listed owner does not define its name or defines it smaller, or if an object has a common symbol that is not listed.

To add one: define the variable where it lives, keep the file's own definition, and list the name with the owner's source path.

### File boundaries

Where a variable sat right after another file's statics with no 16-byte padding, the two were one file in the original: AE0E0.c is part of AAA70.c. Two places where that is not the explanation are the F9230.c words above and core's shared block, which commons.c defines.

## Checking a moved build

A build where something has moved will not match, but you can check it:

- `tools/check_shared_hi.py <build dir> <elf> <map>` checks that no IDO `%lo` access relies on another variable's `%hi`. None does today. (It skips sites where both use one symbol, such as a file's statics through its section symbol; those move together.)
- `tools/check_moved_symbols.py <ref elf> <ref map> <new elf> <new map>` compares a moved build against a copy of the matching build's ELF and map: every symbol should move by the same amount as the object section it is in. A symbol that doesn't is pinned, or is an offset into something that changed size.

## Moving a gap into C

A gap is BSS of the C files linked around it: the tail of the file before it, the head of the file after it, or both (see the order in `bh.ld`). To define it in C:

- IDO lays out a file's BSS in the order variables are first defined or referenced (a function-local static counts at its declaration). Defining the variables before the first function that uses them, in address order, gives that order. An expression statement such as `&var;` counts as a reference and emits no code; `sizeof` does not count.
- A reference through an `extern` declaration counts as the first appearance: a variable used in an early function and defined at the end of the file still lands at its first use, ahead of a static declared in a later function. An `extern` declaration alone (in a header) does not count. So when a global must follow a function-local static but is used before it, there is no ordering that gives it (F9230.c's `D_801575CC` after `interactionProgress`), and making the static file-scope changes the code that uses it.
- Objects of 2 bytes or more are 2-aligned, 4 bytes or more 4-aligned and 8 bytes or more 8-aligned, arrays included (a `u8[3]` is 2-aligned). Fill unused space with variables named by address (`u8 D_80159DD4[6];`), split so that no piece is aligned past its address.
- Past about 256 variables in one file IDO no longer lays out BSS in definition order; split the file (commons.c / commons_2.c).
- A label inside a larger object is a view of it: replace its uses with the member or element (`D_8015F9D0.unk8`), or with a cast when it is part of a scalar (`(u8)D_80157FD2` reads the low byte with `lbu`, as the asm did).
- If writing a label as a member changes the code (IDO then loads the base address once and uses offsets from it, where the original loaded each name separately), the original most likely had separate variables there, not one object: define them separately in address order. `D_80047708` in commons.c is two words and twelve halfwords, `Unk80157600` ends at 0x428 with the variables after each instance defined on their own (bss_801575D0.c), and `D_801591F8` is a hit record followed by a function pointer and a `Vec3s` (bss_80158B80.c). Check with the code of every file that used the label, and that nothing reaches the object through a pointer past its new end.
- Defining a variable in the file that uses it can change that file's code: a defined 8-aligned object shares `%hi` across its first 8 bytes, and more uses of one symbol can make IDO keep its address in a register. Check every function of the file.
- In the yaml, remove (or shorten) the `gap_bss`, give a file that gains BSS a `.c_bss` entry, and move the vram of a `.c_bss` whose head moved into C. Remove the EU `D_... = eu_D_...` lines for the names that C now defines, then re-extract both versions.
