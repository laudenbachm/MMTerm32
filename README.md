# MMTerm32 Beta

**Modern Windows Telnet Terminal for MajorMUD**

A complete C++ rewrite of the classic MMTerm 2.6 (QuickBASIC 1995) by Will Boyett, modernized for Windows with full telnet protocol support and ANSI terminal emulation.

[![Version](https://img.shields.io/badge/version-1.05-blue.svg)](CHANGELOG.md)
[![License](https://img.shields.io/badge/license-MIT-green.svg)](LICENSE)
[![Platform](https://img.shields.io/badge/platform-Windows-lightgrey.svg)](https://www.microsoft.com/windows)

---

## Features

### 🎮 MajorMUD Automation
- **Auto-Attack** - Automatically engage monsters
- **Auto-Cast** - Cast spells automatically in combat
- **Auto-Heal** - Heal when health drops below threshold
- **Auto-Sneak** - Automatic sneaking in dangerous areas
- **Monster Tracking** - Target specific creatures

### ⌨️ Macro System
- **F1-F10** - Quick macro keys
- **Custom Commands** - Execute complex command sequences
- **Variable Support** - Dynamic macro content
- **Easy Configuration** - Simple .mac file format

### 📡 Telnet Protocol
- **RFC 854** - Full telnet protocol support
- **Binary Mode** - 8-bit clean transmission
- **ANSI Detection** - Automatic via cursor position reporting (ESC[6n)
- **Compatible** - Works with The Major BBS / WorldGroup systems

### 🖥️ Terminal Emulation
- **ANSI Colors** - Full 16-color support
- **Cursor Control** - Complete ANSI cursor movement
- **80x25 Display** - Classic BBS terminal size
- **10,000 Lines** - Extensive scrollback buffer
- **Configurable Font** - Choose your preferred display font

### 📝 Session Features
- **Recording** - Capture entire sessions to file
- **Scrollback** - Review up to 10,000 lines of history
- **Configuration** - Per-database settings

---

## Quick Start

### Prerequisites
- **Windows 10 or later** (Windows 11 recommended)
- **Telnet BBS Server** to connect to

### Running MMTerm32

1. **Download** the latest release
2. **Extract** files to a folder
3. **Run** `mmterm32.exe [database_name]`

Example:
```cmd
mmterm32.exe majormud
```

4. **Configure** on first run:
   - Enter BBS hostname
   - Enter port (default: `23`)

5. **Connect** and play!

---

## Configuration

Configuration is stored in `[database].cfg` files. Example:

```ini
# MMTerm-Win32 Configuration File
hostname=yourbbs.com
port=23
sound=1
forecolor=7
backcolor=0
registered=Your Name
fontname=Consolas
fontsize=16
```

### Font Settings

Choose your preferred terminal font:

- **Consolas** (default) - Modern, clean monospace
- **Lucida Console** - Classic Windows console
- **Courier New** - Traditional typewriter
- **Terminal** - Vintage DOS/OEM look

Font sizes: 12 (small), 16 (medium/default), 20 (large), 24 (extra large)

---

## Macros

Macros are stored in `[database].mac` files. Example:

```
# MMTerm Macro File
# F1-F10 macros

F1=rest
F2=search
F3=cast heal
F4=attack
F5=north;search
```

See [MACRO_QUICK_REFERENCE.txt](MACRO_QUICK_REFERENCE.txt) for detailed syntax.

---

## Keyboard Commands

### Function Keys
- **F1-F10** - Execute macros 1-10
- **F11** - Options menu (future)
- **F12** - Toggle recording
- **ESC** - Exit program

### Console
- **Scroll Wheel** - Scroll through history
- **PageUp/PageDown** - Navigate scrollback
- **Scroll Bar** - Access full 10,000 line buffer

---

## Building from Source

### Requirements
- **MinGW-w64** GCC compiler
- **Make** (or use build.bat)
- **Windows SDK** headers

### Compile

```bash
make
```

Or on Windows:
```cmd
build.bat
```

The compiled `mmterm32.exe` will be in the project directory.

---

## Architecture

```
MMTerm32/
├── src/           # C++ source files
├── include/       # Header files
├── docs/          # Documentation
├── build/         # Build artifacts (auto-generated)
├── Makefile       # Build configuration
└── README.md      # This file
```

### Key Components

- **Telnet** (`telnet.cpp/h`) - RFC 854 telnet protocol, ANSI detection
- **Terminal** (`terminal.cpp/h`) - ANSI escape sequence processing, display
- **Config** (`config.cpp/h`) - Configuration file management
- **Macros** (`macro.cpp/h`) - Macro system and execution
- **Automation** (`automation.cpp/h`) - MajorMUD auto-features
- **Recorder** (`recorder.cpp/h`) - Session recording

---

## ANSI Detection

MMTerm32 uses **Device Status Report (ESC[6n)** for ANSI detection:

1. BBS sends: `ESC[6n` (cursor position query)
2. MMTerm32 responds: `ESC[row;colR` (cursor position)
3. BBS detects ANSI support and enables color mode

This is the industry-standard method used by Major BBS and most telnet BBS systems.

---

## Compatibility

### Tested BBS Systems
- ✅ The Major BBS / Worldgroup


### Operating Systems
- ✅ Windows 10
- ✅ Windows 11
- ✅ WSL (Windows Subsystem for Linux) with Windows interop

---

## Version History

See [CHANGELOG.md](CHANGELOG.md) for detailed version history.

### Latest Release: v1.05 (2025-12-27)

**Display Enhancements:**
- 80x25 standard terminal size
- 10,000 line scrollback buffer
- Configurable font support

**Previous Major Fixes:**
- v1.04: Device Status Report (ESC[6n) ANSI detection
- v1.03: Proactive terminal type announcement
- v1.02: Debug logging for troubleshooting
- v1.01: ECHO negotiation fix
- v1.00: Passive telnet negotiation

---

## Credits

### Original MMTerm 2.6
- **Author:** Will Boyett (1995)
- **Platform:** MS-DOS, QuickBASIC
- **Purpose:** MajorMUD terminal for serial/modem connections

### MMTerm32 Beta
- **Author:** Mark Laudenbach (2025)
- **Platform:** Windows 32/64-bit
- **Purpose:** Modern telnet terminal for MajorMUD and BBS systems

---

## License

MIT License - See [LICENSE](LICENSE) file for details.

---

## Support

- **Issues:** [GitHub Issues](https://github.com/laudenbachm/MMTerm32/issues)
- **Documentation:** See `docs/` folder
- **Community:** MajorMUD forums and Discord servers

---

## Contributing

Contributions welcome! Please:

1. Fork the repository
2. Create a feature branch
3. Make your changes
4. Submit a pull request

---

## Roadmap

### Planned Features
- [ ] GUI configuration editor
- [ ] Multiple profile support
- [ ] Enhanced automation scripting
- [ ] Plugin system
- [ ] SSH protocol support
- [ ] Cross-platform (Linux/macOS)

---

## Acknowledgments

- **Will Boyett** - Original MMTerm creator
- **Major BBS Community** - Continued support and testing
- **Telnet RFC Authors** - Protocol specifications
- **ANSI Terminal Standards** - Escape sequence documentation

---

**MMTerm32 Beta - Bringing classic BBS gaming into the modern era!** 🎮✨
