NAME       := lox

CXX        := clang++
PACKAGES   :=

SRC_DIR    := src
INC_DIR    := include
MODE       ?= debug

TRIPLE     := $(shell $(CXX) -dumpmachine)
EXEEXT     :=
SANITIZERS :=
LTO        :=

ifneq (,$(findstring windows-gnu,$(TRIPLE)))
    EXEEXT := .exe
    LTO := -flto=full
else ifneq (,$(findstring apple-darwin,$(TRIPLE)))
    SANITIZERS := address,undefined
    LTO := -flto=full
else ifneq (,$(findstring linux,$(TRIPLE)))
    SANITIZERS := address,undefined
    LTO := -flto=full
endif

BUILD_DIR  := build/$(MODE)
BIN_DIR    := $(BUILD_DIR)/bin
OBJ_DIR    := $(BUILD_DIR)/obj
TARGET     := $(BIN_DIR)/$(NAME)$(EXEEXT)

SRCS       := $(shell find $(SRC_DIR) -type f -name '*.cpp')
OBJS       := $(patsubst $(SRC_DIR)/%.cpp,$(OBJ_DIR)/%.o,$(SRCS))
DEPS       := $(OBJS:.o=.d)

PKG_CFLAGS := $(if $(PACKAGES),$(shell pkg-config --cflags $(PACKAGES)))
PKG_LIBS   := $(if $(PACKAGES),$(shell pkg-config --libs $(PACKAGES)))

CPPFLAGS   := -I$(INC_DIR) $(PKG_CFLAGS)
CXXFLAGS   := -std=c++26 -stdlib=libc++ -Wall -Wextra -Wpedantic -Werror \
              -Wshadow -Wconversion -Wsign-conversion \
              -Wmissing-prototypes -Wformat=2 -Wundef \
              -Wswitch-enum -Wdouble-promotion
LDFLAGS    := -stdlib=libc++
LDLIBS     := $(PKG_LIBS)

ifneq (,$(findstring linux,$(TRIPLE)))
    CXXFLAGS += -Wa,--noexecstack
    LDFLAGS  += -fuse-ld=lld -Wl,-z,relro,-z,now
endif

ifeq ($(MODE),debug)
    CPPFLAGS += -DDEBUG
    CXXFLAGS += -O0 -g3 -fno-omit-frame-pointer
    LDFLAGS  += -g
    ifneq (,$(SANITIZERS))
        CXXFLAGS += -fsanitize=$(SANITIZERS)
        LDFLAGS  += -fsanitize=$(SANITIZERS)
    endif
else ifeq ($(MODE),release)
    CPPFLAGS += -DNDEBUG
    CXXFLAGS += -O3 $(LTO)
    LDFLAGS  += $(LTO)
    ifneq (,$(findstring apple-darwin,$(TRIPLE)))
        LDFLAGS += -Wl,-dead_strip
    else
        CXXFLAGS += -ffunction-sections -fdata-sections
        LDFLAGS  += -Wl,--gc-sections -Wl,--strip-all
    endif
else
    $(error Invalid MODE '$(MODE)'; expected 'debug' or 'release')
endif

.DEFAULT_GOAL := build

.PHONY: build run release clean

build: $(TARGET)

run: build
	@./$(TARGET) $(ARGS)

release:
	@$(MAKE) build MODE=release

clean:
	rm -rf build/

$(TARGET): $(OBJS)
	@mkdir -p $(@D)
	$(CXX) $(LDFLAGS) $^ $(LDLIBS) -o $@

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp Makefile
	@mkdir -p $(@D)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -MMD -MP -c $< -o $@

-include $(DEPS)
