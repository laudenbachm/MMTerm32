# Getting Started with MMTerm-Win32

## Prerequisites

To build MMTerm-Win32, you'll need one of the following:

1. **MinGW-w64** (Recommended for WSL/Linux cross-compilation)
   - Install: `apt-get install mingw-w64`

2. **Microsoft Visual C++** (MSVC)
   - Part of Visual Studio or Build Tools for Visual Studio

3. **CMake** (Optional, for modern build)
   - Download from https://cmake.org/

## Building

### Option 1: Using Make (MinGW)

```bash
cd MMTerm-Win32
make
```

This will produce `mmterm32.exe` in the current directory.

### Option 2: Using CMake

```bash
cd MMTerm-Win32
mkdir build
cd build
cmake ..
cmake --build .
```

### Option 3: Visual Studio

1. Open Developer Command Prompt for VS
2. Navigate to MMTerm-Win32 directory
3. Run: `nmake /f Makefile.msvc` (if provided)

## First Run

### Configuration

When you run MMTerm-Win32 for the first time, it will create a configuration file:

```bash
mmterm32.exe MUDNAME
```

Replace `MUDNAME` with the name of your MUD/BBS server. This creates `MUDNAME.cfg`.

### Manual Configuration

You can manually edit the `.cfg` file:

```ini
# Example: MAJORMUD.cfg
hostname=yourmud.com
port=23
sound=1
forecolor=7
backcolor=0
registered=Your Name
```

## Using the Terminal

### Basic Controls

- **F1**: Show help
- **F2-F10**: Execute macros
- **F11**: Options menu (automation settings)
- **F12**: Toggle session recording
- **ESC**: Exit (with confirmation)

### MajorMUD Automation

Access the options menu (F11) to configure:

1. **Auto-Attack**: Automatically attack monsters in the same room
2. **Auto-Cast**: Automatically cast spells on monsters
3. **Auto-Heal**: Heal yourself when HP drops below threshold
4. **Auto-Sneak**: Automatically re-enable sneaking when lost

### Macros

Macros are stored in `MUDNAME.mac` files. Each line represents one macro:

- F1: (Reserved for help)
- F2: Line 1 of .mac file
- F3: Line 2 of .mac file
- ...and so on

Example `MAJORMUD.mac`:
```
(help)
rest
search
north
south
east
west
get all
drop all
stats
```

### Monster Tracking

To track specific monsters for auto-attack/auto-cast, you need to add them to the monster list programmatically or via the interface (feature to be added).

## Session Recording

Press F12 to start/stop recording your session. Recordings are saved to `MUDNAME_session.log`.

To playback a session (feature to be enhanced), use the built-in playback function.

## Troubleshooting

### Connection Failed

- Verify the hostname and port in your `.cfg` file
- Check firewall settings
- Ensure the MUD server is running and accessible

### Display Issues

- MMTerm uses ANSI escape codes
- Ensure your console supports ANSI color codes
- On Windows 10+, virtual terminal sequences are enabled automatically

### Input Not Working

- Make sure the console window has focus
- Check if another program is intercepting keyboard input

## Advanced Configuration

### Telnet Options

MMTerm-Win32 automatically negotiates telnet options:
- ECHO
- SUPPRESS GO AHEAD (SGA)
- NAWS (Negotiate About Window Size)

### Custom Scripts

You can create custom automation by modifying the source code in:
- `src/automation.cpp` - MajorMUD-specific automation logic
- `src/macro.cpp` - Macro system

## Support

For issues and feature requests, visit:
https://github.com/TheMajorBBS/MMTerm/issues

## Credits

Original MMTerm 2.6 by Will Boyett (1995)
Win32 Modernization (2025)
