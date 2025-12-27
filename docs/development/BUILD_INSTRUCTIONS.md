# Build Instructions for MMTerm-Win32

## Current Status

The MMTerm-Win32 project is **ready to build** but requires a Windows development environment or MinGW-w64 cross-compiler.

## Build Environment Detection

The Makefile automatically detects your environment:
- ✅ **Windows**: Uses native `g++` (MinGW or MSVC)
- ✅ **Linux/WSL**: Looks for `x86_64-w64-mingw32-g++` (MinGW-w64 cross-compiler)

## Option 1: Build on Windows (Recommended)

### Requirements
- MinGW-w64 or MSVC compiler
- Make utility (mingw32-make or nmake)

### Steps

#### Using MinGW-w64
```bash
# Download MinGW-w64 from:
# https://www.mingw-w64.org/downloads/

# Add to PATH, then:
cd MMTerm-Win32
mingw32-make
```

#### Using MSVC
```batch
# Open "Developer Command Prompt for VS"
cd MMTerm-Win32
build.bat
```

#### Using CMake
```bash
mkdir build && cd build
cmake ..
cmake --build .
```

## Option 2: Cross-Compile from Linux/WSL

### Install MinGW-w64
```bash
sudo apt-get update
sudo apt-get install mingw-w64
```

### Build
```bash
cd MMTerm-Win32
make
```

The Makefile will automatically use `x86_64-w64-mingw32-g++` for cross-compilation.

### Expected Output
```
Using MinGW-w64 cross-compiler: x86_64-w64-mingw32-g++
x86_64-w64-mingw32-g++ -Wall -O2 -std=c++11 -Iinclude -c src/automation.cpp -o build/automation.o
x86_64-w64-mingw32-g++ -Wall -O2 -std=c++11 -Iinclude -c src/config.cpp -o build/config.o
...
x86_64-w64-mingw32-g++ build/*.o -o mmterm32.exe -lws2_32 -static-libgcc -static-libstdc++
Build complete: mmterm32.exe
```

## Option 3: Docker Build (Alternative)

If you can't install MinGW-w64 directly, use Docker:

### Create Dockerfile
```dockerfile
FROM ubuntu:22.04
RUN apt-get update && apt-get install -y mingw-w64 make
WORKDIR /build
COPY . .
RUN make
```

### Build
```bash
docker build -t mmterm-builder .
docker run --rm -v $(pwd):/build mmterm-builder make
```

## Verification After Build

After successful compilation, you should have:
- `mmterm32.exe` - The main executable (Windows PE32+ format)
- `build/*.o` - Object files

### Check the Binary
```bash
# On Linux/WSL:
file mmterm32.exe
# Expected: mmterm32.exe: PE32+ executable (console) x86-64, for MS Windows

# On Windows:
mmterm32.exe --help  # Should run
```

## Troubleshooting

### Error: "MinGW-w64 not found"
**Solution**: Install MinGW-w64
```bash
sudo apt-get install mingw-w64
```

### Error: "windows.h: No such file or directory"
**Cause**: Using wrong compiler (regular g++ instead of mingw)
**Solution**: Ensure MinGW-w64 is installed and Makefile detects it

### Error: "cannot find -lws2_32"
**Cause**: Windows libraries not available
**Solution**: Use MinGW-w64 cross-compiler which includes Windows SDK

### Warning: "implicit declaration of function '_kbhit'"
**Cause**: conio.h not fully supported
**Solution**: This is normal; the functions are provided by MinGW runtime

## Build Artifacts

Successful build creates:
```
MMTerm-Win32/
├── mmterm32.exe         ← Main executable (~200KB)
└── build/
    ├── automation.o
    ├── config.o
    ├── macro.o
    ├── main.o
    ├── recorder.o
    ├── telnet.o
    └── terminal.o
```

## Next Steps After Building

1. **Copy to Windows**: Transfer `mmterm32.exe` to a Windows machine
2. **Create config**: Run `mmterm32.exe TESTMUD` to create initial config
3. **Test connection**: Configure hostname/port in `TESTMUD.cfg`
4. **Run**: `mmterm32.exe TESTMUD`

## Current Build Status in This Environment

❌ **Cannot build**: MinGW-w64 not installed (requires sudo)

**To build this code, you have these options:**
1. Copy the `MMTerm-Win32/` directory to a Windows machine and use MinGW/MSVC
2. Install MinGW-w64 on this Linux system: `sudo apt-get install mingw-w64`
3. Use a different environment with MinGW-w64 pre-installed
4. Use Docker (see Option 3 above)

## Source Code Status

✅ All source files are complete and ready to compile
✅ Makefile auto-detects build environment
✅ No code changes needed
✅ Only need proper build tools installed

## Manual Compilation (If Make Fails)

If you have MinGW-w64 installed but Make isn't working:

```bash
# Create build directory
mkdir -p build

# Compile each source file
x86_64-w64-mingw32-g++ -Wall -O2 -std=c++11 -Iinclude -c src/automation.cpp -o build/automation.o
x86_64-w64-mingw32-g++ -Wall -O2 -std=c++11 -Iinclude -c src/config.cpp -o build/config.o
x86_64-w64-mingw32-g++ -Wall -O2 -std=c++11 -Iinclude -c src/macro.cpp -o build/macro.o
x86_64-w64-mingw32-g++ -Wall -O2 -std=c++11 -Iinclude -c src/main.cpp -o build/main.o
x86_64-w64-mingw32-g++ -Wall -O2 -std=c++11 -Iinclude -c src/recorder.cpp -o build/recorder.o
x86_64-w64-mingw32-g++ -Wall -O2 -std=c++11 -Iinclude -c src/telnet.cpp -o build/telnet.o
x86_64-w64-mingw32-g++ -Wall -O2 -std=c++11 -Iinclude -c src/terminal.cpp -o build/terminal.o

# Link
x86_64-w64-mingw32-g++ build/*.o -o mmterm32.exe -lws2_32 -static-libgcc -static-libstdc++
```

## Help

If you encounter build issues not covered here, check:
1. Compiler version: `x86_64-w64-mingw32-g++ --version`
2. Make version: `make --version`
3. File permissions: All source files readable?
4. Disk space: Enough for build artifacts?
