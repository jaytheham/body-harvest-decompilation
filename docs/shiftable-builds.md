# Shiftable builds

The matching build places everything by layout: code, data and BSS can grow or shrink, and what follows moves with it. Both ROMs still match. This page explains how, and what to keep in mind when adding to the yaml or the symbol files.

## What moves

- **Overlays follow what precedes them.** `vram_classes` in `bh.us.yaml`/`bh.eu.yaml` link the gameplay overlays at the end of core's BSS, the shared buffers after the largest gameplay overlay, and each level overlay after the buffers. Core at `0x80000400` is the only fixed section address.
- **BSS that no C file declares yet is generated.** A `gap_bss` subsegment (`tools/splat_ext/gap_bss.py`) becomes an asm file of labelled `.space`, so the BSS after it reaches its original address without `. = ABSOLUTE()`. Each file ends with a `<path>_end` label.
- **Core's common symbols are C.** The original linked core's uninitialised globals as common symbols after loader.o's BSS. `src/core/commons.c` and `commons_2.c` define them in address order (both versions; EU is the same layout 0x30 higher). Names for a field or element inside one are views in `undefined_syms.<version>.txt`.
- **Overlay BSS that no owning C file defines yet is C too.** `bss_<vram>.c` files in the outside, inside and frontend overlays (and `src/libultra/bss_800700C0.c`) define it in address order, each linked where its gap was. EU shares them, except the frontend (laid out differently in EU) and EU's libultra BSS, which keep their gap_bss.
- **A C file's own BSS is `.c_bss`** (`tools/splat_ext/c_bss.py`): it is linked in order with no fixed address. Loading that type also defines `<path>_c_bss` before each C object's BSS and `<path>_c_rodata` before its rodata (splat already defines `<path>_c` before its data), and writes auto symbols inside a C file's BSS or data relative to those labels.
- **The shared gameplay buffers** (frame buffers, level tables, ...) are a BSS-only segment of type `shared_bss` (`tools/splat_ext/shared_bss.py`), labelled for every segment that references them.
- **Symbols are relative.** Entries in `undefined_syms.<version>.txt` are written as `label + offset`, `ALIGN(<path>_c_bss, 0x10) + offset`, a segment symbol such as `_overlay_gameplay_insideSegmentTextEnd`, or `overlay_level_<level>_data_bin + offset` for the level variables in each level's data area.
- **Auto symbols never override definitions.** `tools/filter_undefined_syms.py` drops undefined_syms_auto entries for names that an object or `undefined_syms.<version>.txt` defines, so a variable stops being pinned once C defines it.

## What stays fixed

These do not depend on where anything is linked:

- hardware registers and the boot globals in low memory (`osTvType`, ...);
- segmented addresses (`0x05001234`), which are offsets into asset banks;
- the Z-buffer, at the top of 4 MB RDRAM (`D_803DA800 = 0x80400000 - 0x25800`).

## Adding to it

- Name a new BSS gap `gap_bss` with the vram where the preceding BSS ends, and give the segment `bss_size`. A symbol that only C uses must be in `symbol_addrs.<version>.txt` to get a label.
- Don't add a numeric RAM address to `undefined_syms.<version>.txt`. Write it relative to the label, file or segment it lives in.
- Tentative definitions that C needs for codegen (53F0, FD80, CFE30, 158330) keep their storage in a gap under a `<name>_storage` label, and the C name is an alias of it.
- In EU, plain `D_` names mean US addresses. Generated EU names use `eu_D_<vram>`.

## Checking a moved build

A build where something has moved will not match, but you can check it:

- `tools/check_shared_hi.py <build dir> <elf> <map>` checks that no IDO `%lo` access relies on another variable's `%hi`. None does today.
- Moving symbols can be compared against the matching build's ELF: every symbol should move by the same amount as the object it is in.

## Moving a gap into C

A gap is BSS of the C files linked around it: the tail of the file before it, the head of the file after it, or both (see the order in `bh.ld`). To define it in C:

- IDO lays out a file's BSS in the order variables are first defined or referenced (a function-local static counts at its declaration). Defining the variables before the first function that uses them, in address order, gives that order. An expression statement such as `&var;` counts as a reference and emits no code; `sizeof` does not count.
- A reference through an `extern` declaration counts as the first appearance: a variable used in an early function and defined at the end of the file still lands at its first use, ahead of a static declared in a later function. An `extern` declaration alone (in a header) does not count. So when a global must follow a function-local static but is used before it, there is no ordering that gives it (F9230.c's `D_801575CC` after `interactionProgress`), and making the static file-scope changes the code that uses it.
- Objects of 2 bytes or more are 2-aligned, 4 bytes or more 4-aligned and 8 bytes or more 8-aligned, arrays included (a `u8[3]` is 2-aligned). Fill unused space with variables named by address (`u8 D_80159DD4[6];`), split so that no piece is aligned past its address.
- Past about 256 variables in one file IDO no longer lays out BSS in definition order; split the file (commons.c / commons_2.c).
- A label inside a larger object is a view of it: replace its uses with the member or element (`D_8015F9D0.unk8`), or with a cast when it is part of a scalar (`(u8)D_80157FD2` reads the low byte with `lbu`, as the asm did).
- Defining a variable in the file that uses it can change that file's code: a defined 8-aligned object shares `%hi` across its first 8 bytes, and more uses of one symbol can make IDO keep its address in a register. Check every function of the file.
- In the yaml, remove (or shorten) the `gap_bss`, give a file that gains BSS a `.c_bss` entry, and move the vram of a `.c_bss` whose head moved into C. Remove the EU `D_... = eu_D_...` lines for the names that C now defines, then re-extract both versions.
