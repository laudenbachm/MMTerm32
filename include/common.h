#ifndef MMTERM_COMMON_H
#define MMTERM_COMMON_H

#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <string>
#include <vector>
#include <queue>
#include <map>

// Version information
#define MMTERM_VERSION "1.05"
#define MMTERM_VERSION_FULL "MMTerm32 Beta 1.05"
#define MMTERM_BUILD_DATE "2025-12-27"
#define MMTERM_AUTHOR "Mark Laudenbach"
#define MMTERM_YEAR "2025"

// Configuration constants
#define MAX_LINE_LENGTH 1024
#define MAX_SCROLLBACK 10000  // 10k lines of scrollback
#define MAX_MACROS 38
#define MAX_MONSTERS 20
#define DEFAULT_PORT 23  // Telnet

// Console display constants
#define CONSOLE_WIDTH 80
#define CONSOLE_HEIGHT 25
#define CONSOLE_BUFFER_HEIGHT 10000  // Match scrollback size

// Color constants (matching ANSI/DOS colors)
#define COLOR_BLACK 0
#define COLOR_BLUE 1
#define COLOR_GREEN 2
#define COLOR_CYAN 3
#define COLOR_RED 4
#define COLOR_MAGENTA 5
#define COLOR_YELLOW 6
#define COLOR_WHITE 7
#define COLOR_GRAY 8
#define COLOR_BRIGHT_BLUE 9
#define COLOR_BRIGHT_GREEN 10
#define COLOR_BRIGHT_CYAN 11
#define COLOR_BRIGHT_RED 12
#define COLOR_BRIGHT_MAGENTA 13
#define COLOR_BRIGHT_YELLOW 14
#define COLOR_BRIGHT_WHITE 15

// Telnet protocol constants (RFC 854)
#define TELNET_IAC 255   // Interpret As Command
#define TELNET_DONT 254
#define TELNET_DO 253
#define TELNET_WONT 252
#define TELNET_WILL 251
#define TELNET_SB 250    // Subnegotiation Begin
#define TELNET_GA 249    // Go Ahead
#define TELNET_EL 248    // Erase Line
#define TELNET_EC 247    // Erase Character
#define TELNET_AYT 246   // Are You There
#define TELNET_AO 245    // Abort Output
#define TELNET_IP 244    // Interrupt Process
#define TELNET_BREAK 243
#define TELNET_DM 242    // Data Mark
#define TELNET_NOP 241   // No Operation
#define TELNET_SE 240    // Subnegotiation End
#define TELNET_EOR 239   // End of Record

// Telnet options
#define TELOPT_BINARY 0  // Binary Transmission
#define TELOPT_ECHO 1
#define TELOPT_SGA 3     // Suppress Go Ahead
#define TELOPT_NAWS 31   // Negotiate About Window Size
#define TELOPT_TTYPE 24  // Terminal Type

// Forward declarations
class TelnetConnection;
class Terminal;
class Config;
class MacroSystem;
class Automation;
class Recorder;

// Global structures
struct AppConfig {
    std::string database;
    std::string hostname;
    int port;
    int baudRate;  // For backward compatibility
    bool soundEnabled;
    int foreColor;
    int backColor;
    std::string registered;
    std::string fontName;  // Default font (e.g., "Consolas")
    int fontSize;          // Font height in pixels (default 16)
};

struct MonitoredMonster {
    std::string name;
    bool active;
};

#endif // MMTERM_COMMON_H
