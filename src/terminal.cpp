#include "../include/terminal.h"
#include <sstream>
#include <algorithm>

Terminal::Terminal()
    : hConsoleOut(NULL), hConsoleIn(NULL),
      currentFore(COLOR_WHITE), currentBack(COLOR_BLACK),
      savedRow(1), savedCol(1),
      inAnsiSequence(false), scrollbackSize(MAX_SCROLLBACK),
      responseCallback(nullptr) {
}

Terminal::~Terminal() {
    Cleanup();
}

bool Terminal::Initialize() {
    return Initialize("Consolas", 16);
}

bool Terminal::Initialize(const std::string& fontName, int fontSize) {
    hConsoleOut = GetStdHandle(STD_OUTPUT_HANDLE);
    hConsoleIn = GetStdHandle(STD_INPUT_HANDLE);

    if (hConsoleOut == INVALID_HANDLE_VALUE || hConsoleIn == INVALID_HANDLE_VALUE) {
        return false;
    }

    // Don't change console codepage - leave default for BBS compatibility
    // BBS systems typically use CP437 or Windows-1252, not UTF-8

    // Set console font (configurable)
    CONSOLE_FONT_INFOEX cfi;
    cfi.cbSize = sizeof(cfi);
    cfi.nFont = 0;
    cfi.dwFontSize.X = 0;  // Width computed automatically
    cfi.dwFontSize.Y = fontSize;
    cfi.FontFamily = FF_DONTCARE;
    cfi.FontWeight = FW_NORMAL;

    // Convert font name to wide string
    size_t len = fontName.length() + 1;
    size_t converted = 0;
    wchar_t wfontName[LF_FACESIZE];
    mbstowcs_s(&converted, wfontName, len, fontName.c_str(), _TRUNCATE);
    wcscpy(cfi.FaceName, wfontName);

    SetCurrentConsoleFontEx(hConsoleOut, FALSE, &cfi);

    // Set screen buffer size for scrollback (80x10000)
    COORD bufferSize;
    bufferSize.X = CONSOLE_WIDTH;
    bufferSize.Y = CONSOLE_BUFFER_HEIGHT;
    SetConsoleScreenBufferSize(hConsoleOut, bufferSize);

    // Set window size to 80x25
    SMALL_RECT windowSize;
    windowSize.Left = 0;
    windowSize.Top = 0;
    windowSize.Right = CONSOLE_WIDTH - 1;
    windowSize.Bottom = CONSOLE_HEIGHT - 1;
    SetConsoleWindowInfo(hConsoleOut, TRUE, &windowSize);

    // Enable virtual terminal processing for better ANSI support
    DWORD mode = 0;
    GetConsoleMode(hConsoleOut, &mode);
    mode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
    SetConsoleMode(hConsoleOut, mode);

    // Set initial color
    UpdateConsoleColor();

    // Clear screen
    ClearScreen();

    scrollback.reserve(scrollbackSize);

    return true;
}

void Terminal::Cleanup() {
    // Restore console mode if needed
    if (hConsoleOut != NULL) {
        SetColor(COLOR_WHITE, COLOR_BLACK);
    }
}

void Terminal::ProcessOutput(const std::string& data) {
    for (size_t i = 0; i < data.length(); i++) {
        char c = data[i];

        if (inAnsiSequence) {
            ansiBuffer += c;

            // Check if this completes the ANSI sequence
            if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z')) {
                ProcessAnsiSequence(ansiBuffer);
                ansiBuffer.clear();
                inAnsiSequence = false;
            } else if (ansiBuffer.length() > 64) {
                // Invalid sequence, abort
                ansiBuffer.clear();
                inAnsiSequence = false;
            }
        } else if (c == 27) {  // ESC
            inAnsiSequence = true;
            ansiBuffer = "";
        } else {
            PrintChar(c);
        }
    }
}

void Terminal::Print(const std::string& text) {
    ProcessOutput(text);
}

void Terminal::PrintChar(char c) {
    if (c == '\r') {
        // Carriage return
        CONSOLE_SCREEN_BUFFER_INFO csbi;
        GetConsoleScreenBufferInfo(hConsoleOut, &csbi);
        csbi.dwCursorPosition.X = 0;
        SetConsoleCursorPosition(hConsoleOut, csbi.dwCursorPosition);
        return;
    }

    if (c == '\n') {
        // Line feed
        currentLine += c;
        AddToScrollback(currentLine);
        currentLine.clear();
        DWORD written;
        WriteConsole(hConsoleOut, &c, 1, &written, NULL);
        return;
    }

    if (c == '\b') {
        // Backspace
        CONSOLE_SCREEN_BUFFER_INFO csbi;
        GetConsoleScreenBufferInfo(hConsoleOut, &csbi);
        if (csbi.dwCursorPosition.X > 0) {
            csbi.dwCursorPosition.X--;
            SetConsoleCursorPosition(hConsoleOut, csbi.dwCursorPosition);
        }
        return;
    }

    // Regular character
    currentLine += c;
    DWORD written;
    WriteConsole(hConsoleOut, &c, 1, &written, NULL);
}

void Terminal::ProcessAnsiSequence(const std::string& sequence) {
    if (sequence.empty()) return;

    // Expected format: [<params><command>
    if (sequence[0] != '[') {
        return;  // Not a CSI sequence
    }

    char command = sequence[sequence.length() - 1];
    std::string params = sequence.substr(1, sequence.length() - 2);

    std::vector<int> paramList = ParseAnsiParams(params);

    // Handle different ANSI commands
    switch (command) {
        case 'A':  // Cursor Up
        case 'B':  // Cursor Down
        case 'C':  // Cursor Forward
        case 'D':  // Cursor Back
        case 'H':  // Cursor Position
        case 'f':  // Horizontal and Vertical Position
        case 's':  // Save Cursor Position
        case 'u':  // Restore Cursor Position
            ProcessAnsiCursorCommand(command, paramList);
            break;

        case 'J':  // Erase Display
        case 'K':  // Erase Line
            ProcessAnsiEraseCommand(command, paramList);
            break;

        case 'm':  // Select Graphic Rendition (colors)
        case 'M':
            ProcessAnsiColorCommand(paramList);
            break;

        case 'n':  // Device Status Report / Cursor Position Report
            ProcessAnsiDeviceQuery(command, paramList);
            break;

        default:
            // Unsupported command, ignore
            break;
    }
}

void Terminal::ProcessAnsiCursorCommand(char command, const std::vector<int>& params) {
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(hConsoleOut, &csbi);

    int param1 = params.empty() ? 1 : params[0];
    if (param1 < 1) param1 = 1;

    switch (command) {
        case 'A':  // Cursor Up
            MoveCursor(-param1, 0);
            break;

        case 'B':  // Cursor Down
            MoveCursor(param1, 0);
            break;

        case 'C':  // Cursor Forward
            MoveCursor(0, param1);
            break;

        case 'D':  // Cursor Back
            MoveCursor(0, -param1);
            break;

        case 'H':  // Cursor Position
        case 'f': {
            int row = params.empty() ? 1 : params[0];
            int col = params.size() < 2 ? 1 : params[1];
            SetCursorPosition(row, col);
            break;
        }

        case 's':  // Save Cursor Position
            SaveCursorPosition();
            break;

        case 'u':  // Restore Cursor Position
            RestoreCursorPosition();
            break;
    }
}

void Terminal::ProcessAnsiEraseCommand(char command, const std::vector<int>& params) {
    int param = params.empty() ? 0 : params[0];

    switch (command) {
        case 'J':  // Erase Display
            if (param == 0) {
                // Clear from cursor to end of screen
                ClearToEndOfLine();
            } else if (param == 2) {
                // Clear entire screen
                ClearScreen();
            }
            break;

        case 'K':  // Erase Line
            if (param == 0) {
                // Clear from cursor to end of line
                ClearToEndOfLine();
            } else if (param == 2) {
                // Clear entire line
                ClearLine();
            }
            break;
    }
}

void Terminal::ProcessAnsiColorCommand(const std::vector<int>& params) {
    if (params.empty()) {
        // Reset to defaults
        SetColor(COLOR_WHITE, COLOR_BLACK);
        return;
    }

    for (size_t i = 0; i < params.size(); i++) {
        int param = params[i];

        switch (param) {
            case 0:  // Reset
                SetColor(COLOR_WHITE, COLOR_BLACK);
                break;

            case 1:  // Bold/Bright
                currentFore |= 8;
                UpdateConsoleColor();
                break;

            case 2:  // Dim
                currentFore &= 7;
                UpdateConsoleColor();
                break;

            case 5:  // Blink
                // Windows console doesn't support blink, ignore
                break;

            case 7:  // Reverse video
                SetColor(COLOR_BLACK, COLOR_WHITE);
                break;

            case 8:  // Hidden
                SetColor(COLOR_BLACK, COLOR_BLACK);
                break;

            // Foreground colors
            case 30: SetForeground(COLOR_BLACK); break;
            case 31: SetForeground(COLOR_RED); break;
            case 32: SetForeground(COLOR_GREEN); break;
            case 33: SetForeground(COLOR_YELLOW); break;
            case 34: SetForeground(COLOR_BLUE); break;
            case 35: SetForeground(COLOR_MAGENTA); break;
            case 36: SetForeground(COLOR_CYAN); break;
            case 37: SetForeground(COLOR_WHITE); break;

            // Background colors
            case 40: SetBackground(COLOR_BLACK); break;
            case 41: SetBackground(COLOR_RED); break;
            case 42: SetBackground(COLOR_GREEN); break;
            case 43: SetBackground(COLOR_YELLOW); break;
            case 44: SetBackground(COLOR_BLUE); break;
            case 45: SetBackground(COLOR_MAGENTA); break;
            case 46: SetBackground(COLOR_CYAN); break;
            case 47: SetBackground(COLOR_WHITE); break;

            // Bright foreground colors
            case 90: SetForeground(COLOR_GRAY); break;
            case 91: SetForeground(COLOR_BRIGHT_RED); break;
            case 92: SetForeground(COLOR_BRIGHT_GREEN); break;
            case 93: SetForeground(COLOR_BRIGHT_YELLOW); break;
            case 94: SetForeground(COLOR_BRIGHT_BLUE); break;
            case 95: SetForeground(COLOR_BRIGHT_MAGENTA); break;
            case 96: SetForeground(COLOR_BRIGHT_CYAN); break;
            case 97: SetForeground(COLOR_BRIGHT_WHITE); break;

            default:
                // Unsupported, ignore
                break;
        }
    }
}

void Terminal::ProcessAnsiDeviceQuery(char command, const std::vector<int>& params) {
    // Handle Device Status Report (DSR) commands
    // ESC[6n - Report Cursor Position (most common ANSI detection method)

    int param = params.empty() ? 0 : params[0];

    if (param == 6) {
        // Cursor Position Report - BBS is testing for ANSI support!
        int row, col;
        GetCursorPosition(row, col);

        // Format response: ESC[row;colR
        char response[32];
        sprintf(response, "\x1B[%d;%dR", row, col);

        // Send response back through telnet connection
        if (responseCallback) {
            responseCallback(std::string(response));
        }
    }
    // Other DSR codes (5=status, etc.) are rare and can be ignored
}

std::vector<int> Terminal::ParseAnsiParams(const std::string& params) {
    std::vector<int> result;

    if (params.empty()) {
        return result;
    }

    std::stringstream ss(params);
    std::string item;

    while (std::getline(ss, item, ';')) {
        if (!item.empty()) {
            try {
                result.push_back(std::stoi(item));
            } catch (...) {
                result.push_back(0);
            }
        } else {
            result.push_back(0);
        }
    }

    return result;
}

void Terminal::SetCursorPosition(int row, int col) {
    COORD pos;
    pos.X = col - 1;  // ANSI is 1-based, Windows is 0-based
    pos.Y = row - 1;

    SetConsoleCursorPosition(hConsoleOut, pos);
}

void Terminal::GetCursorPosition(int& row, int& col) {
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(hConsoleOut, &csbi);

    row = csbi.dwCursorPosition.Y + 1;  // Convert to 1-based
    col = csbi.dwCursorPosition.X + 1;
}

void Terminal::MoveCursor(int deltaRow, int deltaCol) {
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(hConsoleOut, &csbi);

    csbi.dwCursorPosition.X += deltaCol;
    csbi.dwCursorPosition.Y += deltaRow;

    // Clamp to valid range
    if (csbi.dwCursorPosition.X < 0) csbi.dwCursorPosition.X = 0;
    if (csbi.dwCursorPosition.Y < 0) csbi.dwCursorPosition.Y = 0;

    SetConsoleCursorPosition(hConsoleOut, csbi.dwCursorPosition);
}

void Terminal::SaveCursorPosition() {
    GetCursorPosition(savedRow, savedCol);
}

void Terminal::RestoreCursorPosition() {
    SetCursorPosition(savedRow, savedCol);
}

void Terminal::ClearScreen() {
    COORD coordScreen = { 0, 0 };
    DWORD cCharsWritten;
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    DWORD dwConSize;

    GetConsoleScreenBufferInfo(hConsoleOut, &csbi);
    dwConSize = csbi.dwSize.X * csbi.dwSize.Y;

    FillConsoleOutputCharacter(hConsoleOut, (TCHAR)' ', dwConSize, coordScreen, &cCharsWritten);
    GetConsoleScreenBufferInfo(hConsoleOut, &csbi);
    FillConsoleOutputAttribute(hConsoleOut, csbi.wAttributes, dwConSize, coordScreen, &cCharsWritten);

    SetConsoleCursorPosition(hConsoleOut, coordScreen);
}

void Terminal::ClearLine() {
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(hConsoleOut, &csbi);

    COORD lineStart = { 0, csbi.dwCursorPosition.Y };
    DWORD cCharsWritten;

    FillConsoleOutputCharacter(hConsoleOut, (TCHAR)' ', csbi.dwSize.X, lineStart, &cCharsWritten);
    FillConsoleOutputAttribute(hConsoleOut, csbi.wAttributes, csbi.dwSize.X, lineStart, &cCharsWritten);

    SetConsoleCursorPosition(hConsoleOut, lineStart);
}

void Terminal::ClearToEndOfLine() {
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(hConsoleOut, &csbi);

    DWORD remaining = csbi.dwSize.X - csbi.dwCursorPosition.X;
    DWORD cCharsWritten;

    FillConsoleOutputCharacter(hConsoleOut, (TCHAR)' ', remaining, csbi.dwCursorPosition, &cCharsWritten);
    FillConsoleOutputAttribute(hConsoleOut, csbi.wAttributes, remaining, csbi.dwCursorPosition, &cCharsWritten);
}

void Terminal::ScrollUp(int lines) {
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(hConsoleOut, &csbi);

    SMALL_RECT scrollRect;
    scrollRect.Left = 0;
    scrollRect.Top = lines;
    scrollRect.Right = csbi.dwSize.X - 1;
    scrollRect.Bottom = csbi.dwSize.Y - 1;

    COORD destOrigin = { 0, 0 };
    CHAR_INFO fill;
    fill.Char.AsciiChar = ' ';
    fill.Attributes = csbi.wAttributes;

    ScrollConsoleScreenBuffer(hConsoleOut, &scrollRect, NULL, destOrigin, &fill);
}

void Terminal::SetColor(int foreground, int background) {
    currentFore = foreground;
    currentBack = background;
    UpdateConsoleColor();
}

void Terminal::SetForeground(int color) {
    currentFore = color;
    UpdateConsoleColor();
}

void Terminal::SetBackground(int color) {
    currentBack = color;
    UpdateConsoleColor();
}

WORD Terminal::GetWin32ColorAttribute(int fore, int back) {
    // Convert our color codes to Windows console attributes
    WORD attr = 0;

    // Foreground
    attr |= (fore & 0x0F);

    // Background
    attr |= ((back & 0x0F) << 4);

    return attr;
}

void Terminal::UpdateConsoleColor() {
    WORD attr = GetWin32ColorAttribute(currentFore, currentBack);
    SetConsoleTextAttribute(hConsoleOut, attr);
}

char Terminal::GetChar() {
    INPUT_RECORD irec;
    DWORD numRead;

    while (true) {
        if (!ReadConsoleInput(hConsoleIn, &irec, 1, &numRead)) {
            return 0;
        }

        if (irec.EventType == KEY_EVENT && irec.Event.KeyEvent.bKeyDown) {
            return irec.Event.KeyEvent.uChar.AsciiChar;
        }
    }
}

bool Terminal::HasInput() {
    DWORD numEvents;
    GetNumberOfConsoleInputEvents(hConsoleIn, &numEvents);
    return numEvents > 0;
}

void Terminal::AddToScrollback(const std::string& line) {
    scrollback.push_back(line);

    if (scrollback.size() > (size_t)scrollbackSize) {
        scrollback.erase(scrollback.begin());
    }
}
