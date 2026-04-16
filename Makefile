V=1
SOURCE_DIR=src
BUILD_DIR=build
src = main.c
include $(N64_INST)/include/n64.mk

assets_png = $(wildcard assets/*.png)
assets_xm = $(wildcard assets/*.xm)
assets_wav = $(wildcard assets/*.wav)
assets_conv = $(addprefix filesystem/,$(notdir $(assets_png:%.png=%.sprite))) \
			  $(addprefix filesystem/,$(notdir $(assets_xm:%.xm=%.xm64))) \
			  $(addprefix filesystem/,$(notdir $(assets_wav:%.wav=%.wav64))) \

ifeq ($(D),1)
CFLAGS+=-g3
CXXFLAGS+=-g3
ASFLAGS+=-g
RSPASFLAGS+=-g
LDFLAGS+=-g
endif

all: RetroErik64.z64
.PHONY: all

#OBJS = $(BUILD_DIR)/main.o

filesystem/%.sprite: assets/%.png
	@mkdir -p $(dir $@)
	@echo "    [SPRITE] $@"
	@$(N64_MKSPRITE) -f RGBA16 --compress -o "$(dir $@)" "$<"

filesystem/%.xm64: assets/%.xm
	@mkdir -p $(dir $@)
	@echo "    [AUDIO] $@"
	@$(N64_AUDIOCONV) $(AUDIOCONV_FLAGS) -o filesystem "$<"

filesystem/%.wav64: assets/%.wav
	@mkdir -p $(dir $@)
	@echo "    [AUDIO] $@"
	@$(N64_AUDIOCONV) $(AUDIOCONV_FLAGS) -o filesystem "$<"

RetroErik64.z64: N64_ROM_TITLE="Retro Erik 64"

RetroErik64.z64: $(BUILD_DIR)/RetroErik64.dfs

$(BUILD_DIR)/RetroErik64.dfs: $(assets_conv)
$(BUILD_DIR)/RetroErik64.elf: $(src:%.c=$(BUILD_DIR)/%.o)

#$(BUILD_DIR)/RetroErik64.dfs: $(wildcard $(SOURCE_DIR)/filesystem/*)
#$(BUILD_DIR)/RetroErik64.elf: $(OBJS)

clean:
	rm -f $(BUILD_DIR)/* *.z64
.PHONY: clean

-include $(wildcard $(BUILD_DIR)/*.d)