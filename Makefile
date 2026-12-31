SHELL = /bin/sh

# Override built-in rules
.SUFFIXES:

# Build type can be either "debug" or "release".
# In debug mode:
# * debug and info logs are enabled
# * debug symbols are generated
# * address sanitizers are enabled
# * developer features such as the level editor are enabled
BUILD_TYPE ?= debug
$(info Build type: $(BUILD_TYPE))

# Directories
# ----------------------------------------------------------------------------
source_dir := src
include_dir := include
build_dir := build/$(BUILD_TYPE)
objects_dir := $(build_dir)/obj
binaries_dir := $(build_dir)/bin
third_party_dir := third_party
# ----------------------------------------------------------------------------

# Toolchain
# ----------------------------------------------------------------------------
CC = clang
LD = clang
# ----------------------------------------------------------------------------

# Flags
# ----------------------------------------------------------------------------
CPPFLAGS = -I $(include_dir) \
	-I $(third_party_dir)/raylib/src
ifeq ($(BUILD_TYPE),debug)
CPPFLAGS += -U_FORTIFY_SOURCE \
	-D_FORTIFY_SOURCE=3 \
	-DBUILD_TYPE_DEBUG
endif

cwarnings = -Wall \
	-Wextra \
	-Wshadow \
	-Wconversion \
	-Wcast-qual \
	-Wcast-align \
	-Wbad-function-cast \
	-Wundef \
	-Wvla \
	-Walloca \
	-Wformat=2 \
	-Wmissing-prototypes \
	-Wnull-dereference \
	-Wwrite-strings \
	-Wimplicit-fallthrough \
	-Wswitch-enum \
	-Wfloat-equal \
	-Wdouble-promotion \
	-Wredundant-decls \
	-Wconditional-uninitialized \
	-Wunreachable-code-aggressive \
	-Wcomma \
	-Wassign-enum \
	-Warray-bounds-pointer-arithmetic \
	-Wmissing-variable-declarations \
	-Werror=format-security
cstd = -std=gnu23
CFLAGS = $(cstd) \
	$(cwarnings) \
	-O2 \
	-fPIE \
	-flto=thin
ifeq ($(BUILD_TYPE),debug)
CFLAGS += -fstack-protector-strong \
	-fstack-clash-protection \
	-fcf-protection=full \
	-ftrivial-auto-var-init=zero \
	-fstrict-flex-arrays=3 \
	-fno-strict-aliasing \
	-g \
	-fsanitize=address,leak
endif

LDFLAGS = -pie \
	-Wl,-z,relro \
	-Wl,-z,now \
	-Wl,-z,noexecstack \
	-fuse-ld=lld \
	-flto=thin
LDLIBS =
# ASAN must come first in libraries list
ifeq ($(BUILD_TYPE),debug)
LDLIBS += -lasan
endif
LDLIBS += -L $(third_party_dir)/raylib/src \
	-lraylib \
	-lm \
	-lGL \
	-lX11
# ----------------------------------------------------------------------------

# Files
# ----------------------------------------------------------------------------
source_files := $(shell find $(source_dir) -name '*.c')
object_files := $(patsubst $(source_dir)/%.c,$(objects_dir)/%.o,$(source_files))
binary := $(binaries_dir)/Angvahd
# ----------------------------------------------------------------------------

# Build
# ----------------------------------------------------------------------------
all: build
.PHONY: all

build: $(binary)

$(binary): $(object_files)
	@mkdir -p $(@D)
	$(LD) $(LDFLAGS) -o $@ $^ $(LDLIBS)

$(objects_dir)/%.o: $(source_dir)/%.c
	@mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c -o $@ $<
# ----------------------------------------------------------------------------

# Clean
# ----------------------------------------------------------------------------
clean: clean-objects clean-binaries
.PHONY: clean

clean-objects:
	rm -rf $(objects_dir)

clean-binaries:
	rm -rf $(binaries_dir)
# ----------------------------------------------------------------------------

# Run
# ----------------------------------------------------------------------------
run: run-game
.PHONY: run

run-game:
	./$(binary)
# ----------------------------------------------------------------------------