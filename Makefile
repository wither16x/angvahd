SHELL = /bin/sh

# Override built-in rules
.SUFFIXES:

# Directories
# ----------------------------------------------------------------------------
source_dir := src
include_dir := include
build_dir := build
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
CPPFLAGS = -U_FORTIFY_SOURCE \
	-D_FORTIFY_SOURCE=3 \
	-I $(include_dir) \
	-I $(third_party_dir)/raylib/src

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
	-fstack-protector-strong \
	-fstack-clash-protection \
	-fcf-protection=full \
	-ftrivial-auto-var-init=zero \
	-fstrict-flex-arrays=3 \
	-fno-strict-aliasing \
	-fPIE \
	-flto=thin \
	-O2 \
	-g

LDFLAGS = -pie \
	-Wl,-z,relro \
	-Wl,-z,now \
	-Wl,-z,noexecstack \
	-fuse-ld=lld \
	-flto=thin
LDLIBS = -L $(third_party_dir)/raylib/src \
	-lraylib \
	-lm \
	-lGL \
	-lX11
# ----------------------------------------------------------------------------

# Files
# ----------------------------------------------------------------------------
source_files := $(shell find $(source_dir) -name '*.c')
object_files := $(patsubst $(source_dir)/%.c,$(objects_dir)/%.o,$(source_files))
binary := $(binaries_dir)/DoomedKingdom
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