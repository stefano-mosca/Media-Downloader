.DEFAULT_GOAL := all

TARGET     := media_downloader
SOURCES    := $(wildcard src/*.c)
WARNINGS   := -Wall -Wextra -Werror -Wpedantic -Wconversion -Wshadow \
              -Wformat=2 -Wstrict-prototypes -Wmissing-prototypes \
              -Wmissing-declarations -Wundef -Wwrite-strings -Wswitch-default
CFLAGS     ?= -O2

# Windows uses the MinGW development packages. Unix uses system SDL packages.
ifeq ($(OS),Windows_NT)
    PLATFORM       := windows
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

.PHONY: all run clean rebuild debug release check-sdl

all: $(PROGRAM)

$(PROGRAM): $(OBJECTS)
	$(CC) $(LDFLAGS) $(PLATFORM_FLAGS) $^ -o "$@" $(SDL_LIBS) $(LDLIBS)

$(BUILD_DIR)/%.o: src/%.c Makefile | $(BUILD_DIR) check-sdl
	$(CC) $(CPPFLAGS) -Iinclude $(SDL_CFLAGS) -std=c17 $(WARNINGS) $(CFLAGS) -MMD -MP -c "$<" -o "$@"

$(BUILD_DIR):
	mkdir -p "$@"

check-sdl:
ifeq ($(OS),Windows_NT)
	@test -f "$(SDL_PREFIX)/include/SDL3/SDL.h" && test -f "$(SDL_PREFIX)/include/SDL3_image/SDL_image.h" && test -f "$(SDL_PREFIX)/include/SDL3_ttf/SDL_ttf.h" || { echo "Install the SDL development packages or set SDL_PREFIX (see README.md)."; exit 1; }
else
	@$(PKG_CONFIG) --print-errors --exists $(foreach p,$(SDL_PACKAGES),'$(p) >= 3.2.0')
endif

run: all
	./$(PROGRAM)

debug:   CFLAGS := -O0 -g3 -DDEBUG
release: CFLAGS := -O3
debug release rebuild:
	$(MAKE) clean
	$(MAKE) all CFLAGS="$(CFLAGS)"

clean:
	$(RM) $(OBJECTS) $(OBJECTS:.o=.d) $(PROGRAM)

-include $(OBJECTS:.o=.d)
