# Technical Documentation

## Architecture Overview

MMTerm-Win32 is a modernized C++ implementation of the original QuickBASIC MMTerm terminal program. The architecture follows a modular design with clear separation of concerns.

## Core Components

### 1. TelnetConnection (telnet.h/cpp)

**Responsibility**: Handles TCP/IP socket communication and telnet protocol negotiation

**Key Features**:
- Non-blocking socket I/O
- RFC 854 telnet protocol support
- Automatic option negotiation (ECHO, SGA, NAWS)
- IAC (Interpret As Command) byte escaping
- Connection state management

**Protocol Details**:
- Implements WILL/WONT/DO/DONT negotiation
- Handles IAC escape sequences
- Buffers input data for seamless processing

### 2. Terminal (terminal.h/cpp)

**Responsibility**: ANSI terminal emulation and Windows console management

**Key Features**:
- Full ANSI escape sequence support
- Cursor control (positioning, save/restore)
- Color management (16-color palette)
- Screen manipulation (clear, scroll, erase)
- Scrollback buffer
- Virtual Terminal Processing on Windows 10+

**ANSI Commands Supported**:
- Cursor Movement: A (up), B (down), C (forward), D (back)
- Cursor Position: H, f
- Erase: J (display), K (line)
- SGR (Select Graphic Rendition): Colors and attributes

### 3. Config (config.h/cpp)

**Responsibility**: Configuration file management

**Format**: Simple KEY=VALUE pairs

**Stored Settings**:
- hostname: Server address
- port: Telnet port (default 23)
- sound: Sound effects toggle
- forecolor/backcolor: Default colors
- registered: License information
- baud: Legacy setting for compatibility

### 4. MacroSystem (macro.h/cpp)

**Responsibility**: Keyboard macro management

**Features**:
- 38 macro slots (F1-F10 with modifiers)
- Simple text replacement
- Variable substitution support
- File-based storage (.mac files)

**Usage**:
- F1: Reserved for help
- F2-F10: Macros 1-9
- Shift+F1-F10: Macros 10-19
- Ctrl+F1-F10: Macros 20-29
- Alt+F1-F8: Macros 30-37

### 5. Automation (automation.h/cpp)

**Responsibility**: MajorMUD-specific gameplay automation

**Features**:
- **Auto-Attack**: Automatically attack monsters
- **Auto-Cast**: Cast spells on monsters
- **Auto-Heal**: Self-healing when HP < threshold
- **Auto-Sneak**: Re-enable sneaking when lost
- **Monster Tracking**: Target specific creature types

**Pattern Matching**:
The automation system scans incoming text for specific MajorMUD patterns:

- `"Obvious exits:"` or `"Obv"` - New room entry, reset state
- `"Also here:"` - Monster presence, trigger attack/cast
- `"*Off*"` - Combat finished, send ENTER
- `"HP="` - Health update, check healing
- `"MA="` or `"KAI="` - Mana update
- Directional text - Auto-enter combat if monster nearby

### 6. Recorder (recorder.h/cpp)

**Responsibility**: Session recording and playback

**Features**:
- Line-by-line text recording
- Playback with timing
- Simple text file format

## Data Flow

```
User Input (Keyboard)
    ↓
Main Loop (main.cpp)
    ↓
[Function Key?] → MacroSystem → Expanded Text
    ↓
TelnetConnection::Send()
    ↓
[Network] → MUD Server
    ↑
TelnetConnection::Receive()
    ↓
Terminal::ProcessOutput() (ANSI parsing)
    ↓
Automation::ProcessLine() (Pattern matching)
    ↓
[Auto-command?] → TelnetConnection::Send()
    ↓
Recorder::RecordLine() (if recording)
    ↓
Display to User
```

## Threading Model

**Current Implementation**: Single-threaded with non-blocking I/O

The main loop:
1. Checks for server data (non-blocking)
2. Processes keyboard input (_kbhit())
3. Handles playback if active
4. Sleeps briefly (10ms) to prevent CPU spinning

**Future Enhancement**: Could use multi-threading:
- Dedicated network receive thread
- Main thread for UI and processing
- Synchronization via message queue

## Memory Management

- Uses RAII principles
- Objects cleaned up in `Cleanup()` function
- Config/macros saved on exit
- No dynamic allocation in hot paths

## Windows API Usage

### Winsock2
- `WSAStartup()` / `WSACleanup()` - Initialize networking
- `socket()`, `connect()`, `send()`, `recv()` - Socket operations
- `select()` - Non-blocking I/O check
- `ioctlsocket()` - Set non-blocking mode

### Console API
- `GetStdHandle()` - Get console handles
- `SetConsoleMode()` - Enable virtual terminal processing
- `WriteConsole()` - Output text
- `SetConsoleTextAttribute()` - Set colors
- `SetConsoleCursorPosition()` - Move cursor
- `FillConsoleOutputCharacter()` - Clear regions
- `ScrollConsoleScreenBuffer()` - Scroll display

### Keyboard Input
- `_kbhit()` - Check for key press
- `_getch()` - Read character without echo
- `ReadConsoleInput()` - Read input events

## Performance Considerations

### Optimizations
- Buffered socket I/O (4KB buffers)
- String operations use std::string (efficient)
- ANSI parsing is incremental
- Minimal allocations in main loop

### Limitations
- Max line length: 1024 characters
- Scrollback buffer: 140 lines
- No compression support
- Synchronous automation (waits for patterns)

## Security Considerations

### Input Validation
- Telnet IAC escaping prevents command injection
- Config file parsing validates data types
- No shell command execution from user data

### Network Security
- No encryption (plaintext telnet)
- No authentication in client (server handles)
- Basic connection timeout (10 seconds)

**Enhancement Needed**: SSH/TLS support for encrypted connections

## Portability

### Windows-Specific Code
- Console API calls (terminal.cpp)
- Winsock2 (telnet.cpp)
- _kbhit() / _getch() (main.cpp)

### Cross-Platform Considerations
To port to Linux:
- Replace Winsock with Berkeley sockets
- Replace Console API with ncurses or ANSI terminal directly
- Replace _kbhit()/_getch() with termios raw mode

## Build System

### Makefile (MinGW)
- Simple rule-based build
- Static linking for portability
- Optimized (-O2) with warnings (-Wall)

### CMakeLists.txt
- Cross-platform build definition
- Automatic library detection
- Install targets

### build.bat
- Auto-detects compiler (MinGW or MSVC)
- Fallback build script for Windows users

## Testing

Currently manual testing. Future enhancements:

1. **Unit Tests**: Test individual components
2. **Integration Tests**: Test telnet protocol handling
3. **Mock Server**: Test automation against known patterns
4. **Regression Tests**: Ensure behavior matches original MMTerm

## Future Enhancements

### High Priority
1. SSH/TLS support for secure connections
2. Better macro editor (in-app)
3. Scripting language (Lua integration)
4. Improved ANSI support (256-color, true color)

### Medium Priority
1. Multi-server support (tabs)
2. Trigger system (pattern → action)
3. Status bar with stats display
4. Sound effects (WAV playback)

### Low Priority
1. Plugin system
2. Graphical front-end (Win32 GUI)
3. Log analysis tools
4. Remote control API

## Code Style

- C++11 standard
- Class-based OOP design
- Clear naming conventions
- Header guards (#ifndef)
- Minimal dependencies

## License

Based on original MMTerm 2.6 by Will Boyett
See LICENSE file for terms
