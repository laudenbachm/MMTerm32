# Makefile for MMTerm-Win32
# Compile with MinGW: mingw32-make
# Cross-compile from Linux: make (auto-detects MinGW-w64)

# Detect if we're cross-compiling from Linux
ifeq ($(OS),Windows_NT)
    # Native Windows build
    CXX = g++
else
    # Linux - check for MinGW-w64 cross-compiler
    MINGW_CXX := $(shell which x86_64-w64-mingw32-g++ 2>/dev/null)
    ifneq ($(MINGW_CXX),)
        CXX = x86_64-w64-mingw32-g++
        $(info Using MinGW-w64 cross-compiler: $(CXX))
    else
        $(error MinGW-w64 not found. Install with: sudo apt-get install mingw-w64)
    endif
endif

CXXFLAGS = -Wall -O2 -std=c++11 -Iinclude
LDFLAGS = -lws2_32 -static-libgcc -static-libstdc++

TARGET = mmterm32.exe
SRC_DIR = src
OBJ_DIR = build
INCLUDE_DIR = include

SOURCES = $(wildcard $(SRC_DIR)/*.cpp)
OBJECTS = $(SOURCES:$(SRC_DIR)/%.cpp=$(OBJ_DIR)/%.o)

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(OBJECTS) -o $@ $(LDFLAGS)
	@echo "Build complete: $(TARGET)"

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

clean:
	rm -rf $(OBJ_DIR) $(TARGET)
	@echo "Clean complete"

rebuild: clean all

run: $(TARGET)
	./$(TARGET) TEST
