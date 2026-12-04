# Shiftable builds

The matching build places everything by layout: code, data and BSS can grow or shrink, and what follows moves with it. Both ROMs still match. This page explains how, and what to keep in mind when adding to the yaml or the symbol files.

## What moves

- **Overlays follow what precedes them.** `vram_classes` in `bh.us.yaml`/`bh.eu.yaml` link the gameplay overlays at the end of core's BSS, the shared buffers after the largest gameplay overlay, and each level overlay after the buffers. Core at `0x80000400` is the only fixed section address.
- **BSS that no C file declares yet is generated.** A `gap_bss` subsegment (`tools/splat_ext/gap_bss.py`) becomes an asm file of labelled `.space`, so the BSS after it reaches its original address without `. = ABSOLUTE()`. Each file ends with a `<path>_end` label.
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
- Tentative definitions that C needs for codegen (53F0, FD80, CFE30, 1312D0, 158330) keep their storage in a gap under a `<name>_storage` label, and the C name is an alias of it.
- In EU, plain `D_` names mean US addresses. Generated EU names use `eu_D_<vram>`.

## Checking a moved build

A build where something has moved will not match, but you can check it:

- `tools/check_shared_hi.py <build dir> <elf> <map>` checks that no IDO `%lo` access relies on another variable's `%hi`. None does today.
- Moving symbols can be compared against the matching build's ELF: every symbol should move by the same amount as the object it is in.
