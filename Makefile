BASENAME  = bh
VERSION  := us
.DEFAULT_GOAL := default

# Colors

NO_COL  := \033[0m
RED     := \033[0;31m
RED2    := \033[1;31m
GREEN   := \033[0;32m
YELLOW  := \033[0;33m
BLUE    := \033[0;34m
PINK    := \033[0;35m
CYAN    := \033[0;36m

# Directories

ifeq ($(VERSION),eu)
BUILD_DIR = build.eu
ASM_DIRS  = asm.eu \
			asm.eu/libultra \
			asm.eu/core \
			asm.eu/data \
			asm.eu/data/core \
			asm.eu/data/libultra \
			asm.eu/data/overlay_gameplay/frontend \
			asm.eu/data/rsp
BIN_DIRS  = assets.eu \
			assets.eu/core \
			assets.eu/overlay_level/greece \
			assets.eu/overlay_level/java \
			assets.eu/overlay_level/america \
			assets.eu/overlay_level/siberia \
			assets.eu/overlay_level/comet
LD_SCRIPT = bh.eu.ld
ASSET_DIR = assets.eu
UNDEFINED_SYMS_AUTO = undefined_syms_auto.eu.txt
else
BUILD_DIR = build
ASM_DIRS  = asm \
			asm/libultra \
			asm/core \
			asm/overlay_gameplay/frontend asm/overlay_gameplay/outside asm/overlay_gameplay/inside \
			asm/overlay_level/greece \
			asm/overlay_level/java \
			asm/overlay_level/america \
			asm/overlay_level/siberia \
			asm/overlay_level/comet \
			asm/data \
			asm/data/rsp \
			asm/data/overlay_gameplay/outside
BIN_DIRS  = assets
LD_SCRIPT = bh.ld
ASSET_DIR = assets
UNDEFINED_SYMS_AUTO = undefined_syms_auto.txt
endif
BIN_DIRS += $(ASSET_DIR)/audio \
			$(ASSET_DIR)/audio/sequences
SRC_DIR   = src

SRC_DIRS  = $(SRC_DIR) \
			$(SRC_DIR)/core \
			$(SRC_DIR)/libultra \
			$(SRC_DIR)/overlay_gameplay/frontend \
			$(SRC_DIR)/overlay_gameplay/outside \
			$(SRC_DIR)/overlay_gameplay/inside \
			$(SRC_DIR)/overlay_level/greece \
			$(SRC_DIR)/overlay_level/java \
			$(SRC_DIR)/overlay_level/america \
			$(SRC_DIR)/overlay_level/siberia \
			$(SRC_DIR)/overlay_level/comet \
			$(SRC_DIR)/data \
			$(SRC_DIR)/bss
# Single files of src (outside core) that a build of another version compiles too: the rest of their directory is not shared.
# The list is shared_overlay_files.txt, also used by the progress tools.
SHARED_OVERLAY_FILES = $(shell grep -v '^\#' shared_overlay_files.txt)
SHARED_C_FILES = $(addprefix $(SRC_DIR)/,$(SHARED_OVERLAY_FILES))
ifneq ($(VERSION),us)
SRC_DIRS = $(SRC_DIR)/core $(SRC_DIR)/libultra
endif

TOOLS_DIR = tools

# Files

S_FILES         = $(foreach dir,$(ASM_DIRS),$(wildcard $(dir)/*.s))
# BSS gaps that splat generates as labelled storage (gap_bss subsegments in the yaml).
S_FILES        += $(foreach dir,$(firstword $(ASM_DIRS)),$(wildcard $(dir)/data/*/*.gap_bss.s $(dir)/data/*/*/*.gap_bss.s $(dir)/data/*/*.shared_bss.s))
# Generated tables whose entries are code labels (a C table of pointers would be .data).
S_FILES        += $(wildcard $(firstword $(ASM_DIRS))/data/libultra/exceptasm_jtbl.rodata.s)
C_FILES         = $(foreach dir,$(SRC_DIRS),$(wildcard $(dir)/*.c)) $(if $(filter-out us,$(VERSION)),$(SHARED_C_FILES))
# H_FILES       = $(foreach dir,$(SRC_DIRS),$(wildcard $(dir)/*.h))
BIN_FILES       = $(foreach dir,$(BIN_DIRS),$(wildcard $(dir)/*.bin))

S_O_FILES := $(foreach file,$(S_FILES),$(BUILD_DIR)/$(file).o)
# Extraction writes asm for data that C now defines (asm.eu/data/core/*.data.s, ...).
# Those files are not linked and can hold duplicate labels, so assemble only the
# asm objects the linker script uses, as tools/native_build.py does.
ifneq ($(wildcard $(LD_SCRIPT)),)
LINKED_O_FILES := $(shell grep -oE '$(BUILD_DIR)/[^ ()]+\.o' $(LD_SCRIPT))
S_O_FILES := $(filter $(LINKED_O_FILES),$(S_O_FILES))
endif

O_FILES := $(S_O_FILES) \
		   $(foreach file,$(C_FILES),$(BUILD_DIR)/$(file).o) \
		   $(foreach file,$(BIN_FILES),$(BUILD_DIR)/$(file).o)

LIBULTRA = lib/libultra_rom.a

# Language data

LANG_RNC_FILES      = $(wildcard assets/lang/*.dat.rnc)
LANG_RNC_O_FILES    = $(foreach file,$(LANG_RNC_FILES),$(BUILD_DIR)/$(file:.dat.rnc=.dat.rnc.o))

# Compressed Images

RGBA16_RNC_FILES    = $(shell find assets/img/ -name "*.rgba16.rnc.png" 2> /dev/null)
RGBA16_RNC_O_FILES  = $(foreach file,$(RGBA16_RNC_FILES),$(BUILD_DIR)/$(file:.rgba16.rnc.png=.rgba16.rnc.o))

I4_RNC_FILES        = $(shell find assets/img/ -name "*.i4.rnc.png" 2> /dev/null)
I4_RNC_O_FILES      = $(foreach file,$(I4_RNC_FILES),$(BUILD_DIR)/$(file:.i4.rnc.png=.i4.rnc.o))

# Uncompressed Images

RGBA16_FILES        = $(shell find assets/img/ -name "*.rgba16.png" 2> /dev/null)
I4_FILES            = $(shell find assets/img/ -name "*.i4.png" 2> /dev/null)
I8_FILES            = $(shell find assets/img/ -name "*.i8.png" 2> /dev/null)
IA16_FILES          = $(shell find assets/img/ -name "*.ia16.png" 2> /dev/null)
CI4_FILES           = $(shell find assets/img/ -name "*.ci4.png" 2> /dev/null)
CI8_FILES           = $(wildcard $(ASSET_DIR)/img/dialogue_portraits/*.ci8.png)


RGBA16_O_FILES      = $(foreach file,$(RGBA16_FILES),$(BUILD_DIR)/$(file:.png=.png.o))
I4_O_FILES          = $(foreach file,$(I4_FILES),$(BUILD_DIR)/$(file:.png=.png.o))
I8_O_FILES          = $(foreach file,$(I8_FILES),$(BUILD_DIR)/$(file:.png=.png.o))
IA16_O_FILES        = $(foreach file,$(IA16_FILES),$(BUILD_DIR)/$(file:.png=.png.o))
CI4_O_FILES         = $(foreach file,$(CI4_FILES),$(BUILD_DIR)/$(file:.png=.png.o))
CI4_PAL_O_FILES     = $(foreach file,$(CI4_FILES),$(BUILD_DIR)/$(file:.ci4.png=.pal.o))
CI8_O_FILES         = $(addprefix $(BUILD_DIR)/,$(addsuffix .o,$(CI8_FILES)) $(CI8_FILES:.ci8.png=.pal.o))

MODEL_IMAGES        = $(wildcard $(ASSET_DIR)/models/*/*.png)
MODEL_IMAGE_O_FILES = $(addprefix $(BUILD_DIR)/,$(addsuffix .o,$(MODEL_IMAGES)))
MODEL_PAL_O_FILES   = $(addprefix $(BUILD_DIR)/,$(patsubst %.ci4.png,%.pal.o,$(filter %.ci4.png,$(MODEL_IMAGES))) $(patsubst %.ci8.png,%.pal.o,$(filter %.ci8.png,$(MODEL_IMAGES))))
# Display lists and vertex arrays that splat writes as C (gfx/bh_gfx and vtx subsegments)
MODEL_C_FILES       = $(wildcard $(ASSET_DIR)/models/*/*.inc.c)
MODEL_C_O_FILES     = $(addprefix $(BUILD_DIR)/,$(addsuffix .o,$(MODEL_C_FILES)))

# All Images

IMAGE_O_FILES       = $(RGBA16_RNC_O_FILES) $(I4_RNC_O_FILES) $(RGBA16_O_FILES) $(I4_O_FILES) $(I8_O_FILES) $(IA16_O_FILES) $(CI4_O_FILES) $(CI4_PAL_O_FILES)
IMAGE_O_FILES      += $(CI8_O_FILES)

# Generic RNC compressed files
ALL_RNC_FILES       := $(wildcard assets/rnc*.bin) $(wildcard assets/levels/*.bin)
ALL_RNC_EXTRACTED   := $(foreach file,$(ALL_RNC_FILES),rnc/$(file))
ALL_RNC_COMPRESSED  := $(foreach file,$(ALL_RNC_FILES),build/$(file))

RNC_FILES       := $(shell find assets/ -name "*.rnc" 2> /dev/null)
RNC_O_FILES     := $(foreach file,$(RNC_FILES),$(BUILD_DIR)/$(file:.rnc=.rnc.o))


# function is not included unless explicitly undefined
# these are pulled from libultra_rom as lib subsegments but nothing else
# references their symbols, so force extraction from the archive
UNDEFINED_SYMS  := osViGetCurrentLine osAiGetLength osPiGetStatus __osLeoInterrupt guTranslate

# Tools
find-command = $(shell which $(1) 2>/dev/null)

CROSS    = mips-linux-gnu-

AS       = $(CROSS)as
CPP      = cpp
LD       = $(CROSS)ld
OBJCOPY  = $(CROSS)objcopy
PYTHON   = python3
GCC      = gcc

XGCC     = $(CROSS)gcc

# prefer clang as CC_CHECK
ifneq (,$(call find-command,clang))
  HOSTCC = clang
  HOSTCC_CHECK_FLAGS = --target=i686-linux-gnu
else
  HOSTCC = gcc
  HOSTCC_CHECK_FLAGS = -m32
endif

# prefer modern gcc for data, but fall back to IDO if not available
ifneq (,$(call find-command,$(CROSS)gcc))
  DCC        = $(XGCC)
  DCC_CFLAGS = $(GCC_FLAGS)
else
  DCC        = $(CC)
  DCC_CFLAGS = $(CFLAGS)
endif

GREP     = grep -rl
CC       = $(TOOLS_DIR)/ido5.3_recomp/cc
RNC64    = $(TOOLS_DIR)/rnc_propack_source/rnc64
RNCU     = $(PYTHON) $(TOOLS_DIR)/rncu.py
SPLAT    = $(TOOLS_DIR)/splat/split.py
N64CRC   = $(TOOLS_DIR)/n64crc.py

IMG_CONVERT = $(PYTHON) $(TOOLS_DIR)/image_converter.py

LIBRNCU  = $(TOOLS_DIR)/librncu.so

# Build output control
# Use QUIET=1 to hide successful compile/status output while keeping errors.
# Still show important messages for known patterns even in quiet mode.
QUIET ?= 0

ifeq ($(QUIET),1)
RUN = @tmp="$@.log"; { $(1); } >"$$tmp" 2>&1 || { status=$$?; cat "$$tmp" >&2; rm -f "$$tmp"; exit $$status; }; grep -E "warning: implicit declaration of function" "$$tmp" >&2 || true; rm -f "$$tmp"
PRINT = @:
else
RUN = @$(1)
PRINT = @printf
endif

# Flags

OPT_FLAGS      = -O2
LOOP_UNROLL    =

MIPSISET       = -mips2 -32

INCLUDE_CFLAGS = -I. -Iinclude -Iinclude/2.0I -Iinclude/libc -Iassets \
				 -I$(SRC_DIR) -I$(SRC_DIR)/libultra/audio

ASFLAGS        = -EB -mtune=vr4300 -march=vr4300 -mabi=32 -I include
OBJCOPYFLAGS   = -O binary

# Files requiring pre/post-processing
GLOBAL_ASM_C_FILES := $(shell $(GREP) GLOBAL_ASM $(C_FILES) </dev/null 2>/dev/null)
GLOBAL_ASM_O_FILES := $(foreach file,$(GLOBAL_ASM_C_FILES),$(BUILD_DIR)/$(file).o)


DEFINES := -D_LANGUAGE_C -D_FINALROM -DF3DEX_GBI -DWIN32 -DSSSV -DNDEBUG

ifeq ($(VERSION),us)
DEFINES += -DVERSION_US
endif
ifeq ($(VERSION),eu)
DEFINES += -DVERSION_EU
# EU links core rodata as asm whose jump tables reference jlabels in other objects.
ASFLAGS += --defsym GLOBAL_JLABELS=1
endif

# The game draws with F3DEX3, so no build matches the retail ROM.
DEFINES += -DNON_MATCHING

CFLAGS := -G0 -fullwarn -Xcpluscomm -signed -nostdinc -non_shared -Wab,-r4300_mul
CFLAGS += $(DEFINES)
# ignore compiler warnings about anonymous structs
CFLAGS += -woff 649,838
CFLAGS += $(INCLUDE_CFLAGS)

CHECK_WARNINGS := -Wall -Wextra -Wno-format-security -Wno-unknown-pragmas -Wno-unused-parameter -Wno-unused-variable -Wno-missing-braces -Wno-int-conversion
# CHECK_WARNINGS += -Wdouble-promotion
CC_CHECK := $(HOSTCC) $(HOSTCC_CHECK_FLAGS) -fsyntax-only -fno-builtin -fsigned-char -std=gnu90 $(CHECK_WARNINGS) $(INCLUDE_CFLAGS) $(DEFINES)
CC_DEPFLAGS = -MMD -MP -MF $@.d -MT $@
-include $(addprefix $(BUILD_DIR)/,$(addsuffix .o.d,$(C_FILES)))

-include $(SRC_DIR)/libultra/compiler_flags.mk

GCC_FLAGS := $(INCLUDE_CFLAGS) $(DEFINES)
GCC_FLAGS += -G0 -mno-shared -march=vr4300 -mfix4300 -mabi=32 -mhard-float
GCC_FLAGS += -mdivide-breaks -fno-stack-protector -fno-common -fno-zero-initialized-in-bss -fno-PIC -mno-abicalls -fno-strict-aliasing -fno-inline-functions -ffreestanding -fwrapv
GCC_FLAGS += -Wall -Wextra -Wno-missing-braces

TARGET     = $(BUILD_DIR)/$(BASENAME).$(VERSION)

# splat's auto assignments, minus symbols that an object or undefined_syms defines (tools/filter_undefined_syms.py).
UNDEFINED_SYMS_AUTO_LINKED = $(BUILD_DIR)/$(notdir $(UNDEFINED_SYMS_AUTO))
# The linker script as linked: code in the version's link order (tools/link_order.py), and VRAM classes at the
# alignment the RDP needs (tools/class_alignment.py). tools/native_build.py applies the same two steps.
LINK_ORDER = link_order.$(VERSION).txt
LD_SCRIPT_ORDERED = $(TARGET).ordered.ld
LD_SCRIPT_LINKED  = $(TARGET).aligned.ld
LD_FLAGS   = -T $(LD_SCRIPT_LINKED) -T undefined_syms.$(VERSION).txt -T $(UNDEFINED_SYMS_AUTO_LINKED)
LD_FLAGS  += -Map $(TARGET).map --no-check-sections

LD_FLAGS_EXTRA  = -L$(BUILD_DIR)/lib -lultra_rom
LD_FLAGS_EXTRA += $(foreach sym,$(UNDEFINED_SYMS),-u $(sym))

ASM_PROCESSOR_DIR := $(TOOLS_DIR)/asm-processor
ASM_PROCESSOR      = $(PYTHON) $(ASM_PROCESSOR_DIR)/asm_processor.py --version $(VERSION)
ifeq ($(VERSION),eu)
# Shared GLOBAL_ASM pragmas use the assembly tree for the selected ROM.
ASM_PROCESSOR     += --asm-root asm=asm.eu
endif
# The asm-processor command line decides which version's .s files an object is built from. A stamp that is rewritten
# only when that command line changes makes every GLOBAL_ASM object rebuild after a change of it (dropping --asm-root by
# mistake, then restoring it), instead of keeping objects built from the other version's assembly.
# The stamp is brought up to date while the Makefile is read, not by a rule: a rule that always runs (a FORCE
# prerequisite) makes make -n list every GLOBAL_ASM object, and make -q report them out of date, on an idle tree.
# A dry run (make -n) therefore also rewrites the stamp when the command line changed; the objects are then older
# than the stamp, so the next real make rebuilds them.
ASM_PROCESSOR_STAMP := $(BUILD_DIR)/.asm_processor.stamp
ifndef PERMUTER
ASM_PROCESSOR_STAMP_UPDATE := $(shell mkdir -p $(BUILD_DIR) && \
	{ echo '$(ASM_PROCESSOR)' | cmp -s - $(ASM_PROCESSOR_STAMP) || echo '$(ASM_PROCESSOR)' > $(ASM_PROCESSOR_STAMP); })
endif

### Optimisation Overrides
# $(BUILD_DIR)/$(SRC_DIR)/main_1050.c.o: OPT_FLAGS := -O1
# $(BUILD_DIR)/$(SRC_DIR)/core/eeprom.c.o: OPT_FLAGS := -O2
# $(BUILD_DIR)/$(SRC_DIR)/overlay2_6AB090.c.o: LOOP_UNROLL := -Wo,-loopunroll,0
# $(BUILD_DIR)/$(SRC_DIR)/overlay1%.c.o: OPT_FLAGS := -g
# $(BUILD_DIR)/$(SRC_DIR)/core/1000.c.o: LOOP_UNROLL := -Wo,-loopunroll,0

### Targets

default: all

all: dirs $(TARGET).z64

dirs:
	$(foreach dir,$(SRC_DIRS) $(ASM_DIRS) $(BIN_DIRS) $(if $(filter-out us,$(VERSION)),$(dir $(SHARED_C_FILES))),$(shell mkdir -p $(BUILD_DIR)/$(dir)))

tools: $(RNC64) $(LIBRNCU)

progress: dirs $(TARGET).z64 progress.csv

splat: $(SPLAT)

extract: splat tools
	$(PYTHON) $(SPLAT) $(BASENAME).$(VERSION).yaml
	$(PYTHON) $(TOOLS_DIR)/fixup_tlut.py $(ASSET_DIR)

# The model and texture segments (intro_models onwards) as one bin each (tools/fast_yaml.py):
# far fewer files to extract, convert, compile and link. The ROM still matches.
FAST_YAML = $(BUILD_DIR)/$(BASENAME).$(VERSION).fast.yaml
extract-fast: splat tools
	$(PYTHON) $(TOOLS_DIR)/fast_yaml.py $(BASENAME).$(VERSION).yaml $(FAST_YAML)
	$(PYTHON) $(SPLAT) $(FAST_YAML)
	$(PYTHON) $(TOOLS_DIR)/fixup_tlut.py $(ASSET_DIR)

decompress: $(ALL_RNC_EXTRACTED)

compress: dirs $(ALL_RNC_COMPRESSED)
	# DO NOT UNCOMMENT NEXT LINE UNTIL COMPRESSION IS MATCHING
	#cp $(BUILD_DIR)/assets/rnc*.bin assets/

clean:
	rm -rf $(BUILD_DIR)

distclean: clean
	rm -rf asm asm.eu
	rm -rf assets assets.eu
	rm -f *auto.txt undefined_syms_auto.*.txt
	rm -f src/data/inc/*


### Recipes

$(UNDEFINED_SYMS_AUTO_LINKED): $(UNDEFINED_SYMS_AUTO) undefined_syms.$(VERSION).txt $(LD_SCRIPT) $(O_FILES) common_symbols.txt
	@$(PYTHON) $(TOOLS_DIR)/common_symbols.py common_symbols.txt $(LD_SCRIPT)
	@$(PYTHON) $(TOOLS_DIR)/filter_undefined_syms.py $(UNDEFINED_SYMS_AUTO) $(LD_SCRIPT) $@ undefined_syms.$(VERSION).txt

$(LD_SCRIPT_ORDERED): $(LD_SCRIPT) $(LINK_ORDER) $(TOOLS_DIR)/link_order.py
	@mkdir -p $(@D)
	@$(PYTHON) $(TOOLS_DIR)/link_order.py $(LD_SCRIPT) $(LINK_ORDER) $@

$(LD_SCRIPT_LINKED): $(LD_SCRIPT_ORDERED) $(BASENAME).$(VERSION).yaml $(TOOLS_DIR)/class_alignment.py
	@$(PYTHON) $(TOOLS_DIR)/class_alignment.py $(LD_SCRIPT_ORDERED) $(BASENAME).$(VERSION).yaml $@

# The loader places the model banks at run time, so the linker can't tell when they no longer fit
# (tools/check_memory_limits.py). Without the ELF, the next make checks again.
$(TARGET).elf: $(LD_SCRIPT_LINKED) $(UNDEFINED_SYMS_AUTO_LINKED) $(BUILD_DIR)/$(LIBULTRA) $(O_FILES) $(LANG_RNC_O_FILES) $(IMAGE_O_FILES) $(MODEL_IMAGE_O_FILES) $(MODEL_PAL_O_FILES) $(MODEL_C_O_FILES) $(RNC_O_FILES)
	@$(LD) $(LD_FLAGS) $(LD_FLAGS_EXTRA) -o $@
	@$(PYTHON) $(TOOLS_DIR)/check_memory_limits.py $@ || { rm -f $@; exit 1; }
	$(PRINT) "[$(PINK) linker $(NO_COL)]  $<\n"

ifndef PERMUTER
$(GLOBAL_ASM_O_FILES): $(BUILD_DIR)/%.c.o: %.c Makefile \
		$(ASM_PROCESSOR_STAMP) $(ASM_PROCESSOR_DIR)/asm_processor.py
	$(call RUN,$(CC_CHECK) $(CC_DEPFLAGS) $<)
	$(PRINT) "[$(YELLOW) syntax $(NO_COL)] $<\n"
	@$(ASM_PROCESSOR) $(OPT_FLAGS) $< > $(BUILD_DIR)/$<
	$(call RUN,$(CC) -c $(CFLAGS) $(OPT_FLAGS) $(LOOP_UNROLL) $(MIPSISET) -o $@ $(BUILD_DIR)/$<)
	@$(ASM_PROCESSOR) $(OPT_FLAGS) $< --post-process $@ \
		--assembler "$(AS) $(ASFLAGS)" --asm-prelude $(ASM_PROCESSOR_DIR)/prelude.inc
	$(PRINT) "[$(GREEN) ido5.3 $(NO_COL)]  $<\n"
endif

# non asm-processor recipe
$(BUILD_DIR)/%.c.o: %.c Makefile
	$(call RUN,$(CC_CHECK) $(CC_DEPFLAGS) $<)
	$(PRINT) "[$(YELLOW) syntax $(NO_COL)]  $<\n"
	$(call RUN,$(CC) -c $(CFLAGS) $(OPT_FLAGS) $(LOOP_UNROLL) $(MIPSISET) -o $@ $<)
	$(if $(filter -mips3,$(MIPSISET)),$(call RUN,$(PYTHON) tools/set_o32abi_bit.py $@))
	$(PRINT) "[$(GREEN) ido5.3 $(NO_COL)]  $<\n"

# use modern gcc or IDO for data
$(BUILD_DIR)/$(SRC_DIR)/data/%.c.o: $(SRC_DIR)/data/%.c
	$(call RUN,$(DCC) -c $(DCC_CFLAGS) -o $@ $<)
	$(PRINT) "[$(GREEN)  data  $(NO_COL)]  $<\n"

# Model display lists keep the original encoding; the ROM rule translates them to F3DEX3.
$(BUILD_DIR)/$(ASSET_DIR)/%.gfx.inc.c.o: CFLAGS += -DBH_ASSET_GBI

# Generated asset data: IDO, then drop its 16-byte padding of .data (the banks pack at 8 bytes)
$(BUILD_DIR)/$(ASSET_DIR)/%.inc.c.o: $(ASSET_DIR)/%.inc.c
	@mkdir -p $(@D)
	$(call RUN,$(CC) -c $(CFLAGS) $(OPT_FLAGS) $(MIPSISET) -o $@ $<)
	@$(PYTHON) $(TOOLS_DIR)/trim_ido_data.py $@
	$(PRINT) "[$(GREEN)  data  $(NO_COL)]  $<\n"

$(BUILD_DIR)/%.s.o: %.s
	@mkdir -p $(@D)
	@$(AS) $(ASFLAGS) -o $@ $<
	$(PRINT) "[$(GREEN)   as   $(NO_COL)]  $<\n"

$(BUILD_DIR)/%.bin.o: %.bin
	@mkdir -p $(@D)
	@$(LD) -r -b binary -o $@ $<
	$(PRINT) "[$(PINK) linker $(NO_COL)]  $<\n"

$(TARGET).bin: $(TARGET).elf
	@$(OBJCOPY) $(OBJCOPYFLAGS) $< $@
	$(PRINT) "[$(CYAN) objcpy $(NO_COL)]  $<\n"

# Translate the model display lists to F3DEX3 in the linked ROM (tools/f3dex3_assets.py), then
# recompute the header CRC so the changed ROM boots.
$(TARGET).z64: $(TARGET).bin $(TOOLS_DIR)/f3dex3_assets.py
	@cp $< $@
	@$(PYTHON) $(TOOLS_DIR)/f3dex3_assets.py $@ $(TARGET).map $(BASENAME).$(VERSION).yaml
	@$(PYTHON) $(N64CRC) $@ > /dev/null

$(BUILD_DIR)/$(LIBULTRA): $(LIBULTRA)
	@mkdir -p $$(dirname $@)
	@cp $< $@
	@$(PYTHON) $(TOOLS_DIR)/set_o32abi_bit.py --quiet $@

rnc/%.bin: %.bin
	@mkdir -p rnc/assets/levels
	@$(RNCU) $< $@
	$(PRINT) "[$(RED) rnc u. $(NO_COL)]  $<\n"

$(RNC64): $(TOOLS_DIR)/rnc_propack_source/main.c
	make -C $(TOOLS_DIR)/rnc_propack_source rnc64

$(LIBRNCU): $(TOOLS_DIR)/rncu.c
	$(HOSTCC) -o $@ $< --shared -O3 -fPIC

# language files
%.dat.rnc.json: %.dat.rnc
	@mkdir -p $$(dirname $@)
	@$(PYTHON) $(TOOLS_DIR)/lang2json.py $< $@
	$(PRINT) "[$(YELLOW)  lang  $(NO_COL)]  $<\n"

$(BUILD_DIR)/%.dat: %.dat.rnc.json
	@mkdir -p $$(dirname $@)
	@$(PYTHON) $(TOOLS_DIR)/lang2json.py $< $@ --encode
	$(PRINT) "[$(RED2)  lang  $(NO_COL)]  $<\n"

# compressed images
$(BUILD_DIR)/%.rgba16: %.rgba16.rnc.png
	@mkdir -p $$(dirname $@)
	@$(IMG_CONVERT) rgba16 $< $@
	$(PRINT) "[$(GREEN) rgba16 $(NO_COL)]  $<\n"

$(BUILD_DIR)/%.i4: %.i4.rnc.png
	@mkdir -p $$(dirname $@)
	@$(IMG_CONVERT) i4 $< $@
	$(PRINT) "[$(GREEN)   i4   $(NO_COL)]  $<\n"

# uncompressed images
$(BUILD_DIR)/%.rgba16.png: %.rgba16.png
	@mkdir -p $$(dirname $@)
	@$(IMG_CONVERT) rgba16 $< $@
	$(PRINT) "[$(GREEN) rgba16 $(NO_COL)]  $<\n"

$(BUILD_DIR)/%.rgba32.png: %.rgba32.png
	@mkdir -p $$(dirname $@)
	@$(IMG_CONVERT) rgba32 $< $@
	$(PRINT) "[$(GREEN) rgba32 $(NO_COL)]  $<\n"

$(BUILD_DIR)/%.i4.png: %.i4.png
	@mkdir -p $$(dirname $@)
	@$(IMG_CONVERT) i4 $< $@
	$(PRINT) "[$(GREEN)   i4   $(NO_COL)]  $<\n"

$(BUILD_DIR)/%.i8.png: %.i8.png
	@mkdir -p $$(dirname $@)
	@$(IMG_CONVERT) i8 $< $@
	$(PRINT) "[$(GREEN)   i8   $(NO_COL)]  $<\n"

$(BUILD_DIR)/%.ia4.png: %.ia4.png
	@mkdir -p $$(dirname $@)
	@$(IMG_CONVERT) ia4 $< $@
	$(PRINT) "[$(GREEN)  ia4   $(NO_COL)]  $<\n"

$(BUILD_DIR)/%.ia8.png: %.ia8.png
	@mkdir -p $$(dirname $@)
	@$(IMG_CONVERT) ia8 $< $@
	$(PRINT) "[$(GREEN)  ia8   $(NO_COL)]  $<\n"

$(BUILD_DIR)/%.ia16.png: %.ia16.png
	@mkdir -p $$(dirname $@)
	@$(IMG_CONVERT) ia16 $< $@
	$(PRINT) "[$(GREEN)  ia16  $(NO_COL)]  $<\n"

$(BUILD_DIR)/%.ci4.png: %.ci4.png
	@mkdir -p $$(dirname $@)
	@$(IMG_CONVERT) ci4 $< $@
	$(PRINT) "[$(GREEN)  ci4   $(NO_COL)]  $<\n"

$(BUILD_DIR)/%.pal: %.ci4.png
	@mkdir -p $$(dirname $@)
	@$(IMG_CONVERT) palette $< $@
	$(PRINT) "[$(GREEN)  pal   $(NO_COL)]  $<\n"

$(BUILD_DIR)/%.ci8.png: %.ci8.png
	@mkdir -p $$(dirname $@)
	@$(IMG_CONVERT) ci8 $< $@
	$(PRINT) "[$(GREEN)  ci8   $(NO_COL)]  $<\n"

$(BUILD_DIR)/%.pal: %.ci8.png
	@mkdir -p $$(dirname $@)
	@$(IMG_CONVERT) palette $< $@
	$(PRINT) "[$(GREEN)  pal   $(NO_COL)]  $<\n"

# BUILD_DIR prefix to suppress circular dependency
$(BUILD_DIR)/%.png.o: $(BUILD_DIR)/%.png
	@$(LD) -r -b binary -o $@ $<
	$(PRINT) "[$(PINK) linker $(NO_COL)]  $<\n"

$(BUILD_DIR)/%.pal.o: $(BUILD_DIR)/%.pal
	@$(LD) -r -b binary -o $@ $<
	$(PRINT) "[$(PINK) linker $(NO_COL)]  $<\n"


# rnc compress
%.rnc: %
	@$(RNC64) p $< $@ /f >/dev/null
	@$(PYTHON) $(TOOLS_DIR)/pad.py $@ $@.pad
	@mv $@.pad $@
	$(PRINT) "[$(RED) rnc p. $(NO_COL)]  $<\n"

$(BUILD_DIR)/%.collision.rnc: %.collision.rnc
	@$(RNC64) p $< $@ /f >/dev/null
	@$(PYTHON) $(TOOLS_DIR)/pad.py $@ $@.pad
	@mv $@.pad $@
	$(PRINT) "[$(RED) rnc p. $(NO_COL)]  $<\n"

%.rnc.o: %.rnc
	@$(LD) -r -b binary -o $@ $<
	$(PRINT) "[$(PINK) linker $(NO_COL)]  $<\n"

# progress
progress.csv: progress.main.csv progress.overlay1.csv
	@awk "(NR == 1) || (FNR > 1)" $^ > $@
	@rm $^

progress.main.csv: $(TARGET).elf
	$(PYTHON) $(TOOLS_DIR)/progress.py . $(TARGET).map _mainSegmentTextStart main_libultra_start_OFFSET main --version $(VERSION) > $@
#progress.lib.csv: $(TARGET).elf
#	$(PYTHON) $(TOOLS_DIR)/progress.py . $(TARGET).map main_libultra_start_OFFSET _mainSegmentTextEnd lib --version $(VERSION) > $@
progress.overlay_frontend.csv: $(TARGET).elf
	$(PYTHON) $(TOOLS_DIR)/progress.py . $(TARGET).map _overlay1SegmentTextStart _overlay1SegmentTextEnd overlay_frontend --version $(VERSION) > $@
#progress.overlay2.csv: $(TARGET).elf
#	$(PYTHON) $(TOOLS_DIR)/progress.py . $(TARGET).map _overlay2SegmentTextStart _overlay2SegmentTextEnd overlay2 --version $(VERSION) > $@

# fake targets for better error handling
$(SPLAT):
	$(info Repo cloned without submodules, attempting to fetch them now...)
	@which git >/dev/null || echo "ERROR: git binary not found on PATH"
	@which git >/dev/null
	git submodule update --init --recursive

baserom.$(VERSION).z64:
	$(error Place the BH ROM, named '$@', in the root of this repo and try again.)

### Settings
.SECONDARY:
.PHONY: all clean default
SHELL = /bin/bash -e -o pipefail
