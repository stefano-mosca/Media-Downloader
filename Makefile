.DEFAULT_GOAL := all

TARGET     := Media Downloader
SOURCES    := $(wildcard src/*.c)
WARNINGS   := -Wall -Wextra -Werror -Wpedantic -Wconversion -Wshadow \
              -Wformat=2 -Wstrict-prototypes -Wmissing-prototypes \
              -Wmissing-declarations -Wundef -Wwrite-strings -Wswitch-default
CFLAGS     ?= -O2

# Windows uses the MinGW development packages. Unix uses system SDL packages.
ifeq ($(OS),Windows_NT)
    PLATFORM       := windows
    WINDRES        ?= windres
    PROGRAM        := $(TARGET).exe
    SDL_PREFIX     ?= $(subst \,/,$(USERPROFILE))/.local
    SDL_CFLAGS     := -isystem "$(SDL_PREFIX)/include"
    PLATFORM_FLAGS := -mwindows -L"$(SDL_PREFIX)/lib"
    SDL_LIBS       := -lSDL3_image -lSDL3_ttf -lSDL3
else
    PLATFORM       := $(shell uname -s)
    PROGRAM        := $(TARGET)
    PKG_CONFIG     ?= pkg-config
    SDL_PACKAGES   := sdl3 sdl3-image sdl3-ttf
    SDL_CFLAGS      = $(shell $(PKG_CONFIG) --cflags $(SDL_PACKAGES))
    SDL_LIBS        = $(shell $(PKG_CONFIG) --libs $(SDL_PACKAGES))
endif

BUILD_DIR := .build/$(PLATFORM)/src
OBJECTS   := $(patsubst src/%.c,$(BUILD_DIR)/%.o,$(SOURCES))

# Escape spaces only in make targets. Shell commands use the quoted filename.
empty :=
space := $(empty) $(empty)
PROGRAM_TARGET := $(subst $(space),\ ,$(PROGRAM))

ifeq ($(OS),Windows_NT)
    ICON := $(BUILD_DIR)/logo.ico
    ICON_OBJECT := $(BUILD_DIR)/icon.o

$(ICON): assets/Images/logo.png | $(BUILD_DIR)
	ffmpeg -nostdin -loglevel error -y -i "$<" \
	    -filter_complex "format=rgba,pad=max(iw\,ih):max(iw\,ih):(ow-iw)/2:(oh-ih)/2:color=black@0,split=3[a][b][c];[a]scale=16:16[s];[b]scale=32:32[m];[c]scale=48:48[l]" \
	    -map "[s]" -map "[m]" -map "[l]" -c:v bmp -pix_fmt bgra "$@"

$(ICON_OBJECT): assets/icon.rc $(ICON) | $(BUILD_DIR)
	$(WINDRES) -I "$(BUILD_DIR)" -i "$<" -O coff -o "$@"
endif

.PHONY: all run clean rebuild debug release check-sdl

all: $(PROGRAM_TARGET)

$(PROGRAM_TARGET): $(OBJECTS) $(ICON_OBJECT)
	$(CC) $(LDFLAGS) $(PLATFORM_FLAGS) $^ -o "$@" $(SDL_LIBS) $(LDLIBS)

ASSET_INCLUDES := $(BUILD_DIR)/logo.inc $(BUILD_DIR)/inter.inc
$(BUILD_DIR)/frontend.o: $(ASSET_INCLUDES)
$(BUILD_DIR)/logo.inc: assets/Images/logo.png
$(BUILD_DIR)/inter.inc: assets/Fonts/Inter_18pt-SemiBold.ttf
$(ASSET_INCLUDES): | $(BUILD_DIR)
	@od -An -v -tu1 "$<" > "$@.tmp"
	@awk 'BEGIN { OFS="," } { $$1=$$1; print $$0 "," }' "$@.tmp" > "$@"
	@$(RM) "$@.tmp"

$(BUILD_DIR)/%.o: src/%.c Makefile | $(BUILD_DIR) check-sdl
	$(CC) $(CPPFLAGS) -Iinclude -I"$(BUILD_DIR)" $(SDL_CFLAGS) -std=c17 $(WARNINGS) $(CFLAGS) -MMD -MP -c "$<" -o "$@"

$(BUILD_DIR):
	mkdir -p "$@"

check-sdl:
ifeq ($(OS),Windows_NT)
	@test -f "$(SDL_PREFIX)/include/SDL3/SDL.h" && test -f "$(SDL_PREFIX)/include/SDL3_image/SDL_image.h" && test -f "$(SDL_PREFIX)/include/SDL3_ttf/SDL_ttf.h" || { echo "Install the SDL development packages or set SDL_PREFIX (see README.md)."; exit 1; }
else
	@$(PKG_CONFIG) --print-errors --exists $(foreach p,$(SDL_PACKAGES),'$(p) >= 3.2.0')
endif

run: all
	"./$(PROGRAM)"

debug:   CFLAGS := -O0 -g3 -DDEBUG
release: CFLAGS := -O3
debug release rebuild:
	$(MAKE) clean
	$(MAKE) all CFLAGS="$(CFLAGS)"

clean:
	$(RM) $(OBJECTS) $(OBJECTS:.o=.d) $(ASSET_INCLUDES) $(ICON) $(ICON_OBJECT) "$(PROGRAM)"

-include $(OBJECTS:.o=.d)
