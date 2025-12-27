#ifndef MMTERM_TERMINAL_H
#define MMTERM_TERMINAL_H

#include "common.h"

class Terminal {
public:
    Terminal();
    ~Terminal();

    // Initialization
    bool Initialize();
    bool Initialize(const std::string& fontName, int fontSize);
    void Cleanup();

    // Display methods
    void ProcessOutput(const std::string& data);
    void Print(const std::string& text);
    void PrintChar(char c);

    // ANSI processing
    void ProcessAnsiSequence(const std::string& sequence);

    // Cursor control
    void SetCursorPosition(int row, int col);
    void GetCursorPosition(int& row, int& col);
    void MoveCursor(int deltaRow, int deltaCol);
    void SaveCursorPosition();
    void RestoreCursorPosition();

    // Screen control
    void ClearScreen();
    void ClearLine();
    void ClearToEndOfLine();
    void ScrollUp(int lines);

    // Color control
    void SetColor(int foreground, int background);
    void SetForeground(int color);
    void SetBackground(int color);
    int GetForeground() const { return currentFore; }
    int GetBackground() const { return currentBack; }

    // Input handling
    char GetChar();
    bool HasInput();

    // Scrollback
    void AddToScrollback(const std::string& line);
    std::vector<std::string> GetScrollback() const { return scrollback; }

    // Callback for sending data back to server (for cursor position reports, etc.)
    void SetResponseCallback(void (*callback)(const std::string&)) { responseCallback = callback; }

private:
    HANDLE hConsoleOut;
    HANDLE hConsoleIn;

    // Current state
    int currentFore;
    int currentBack;
    int savedRow;
    int savedCol;
    std::string currentLine;

    // ANSI parsing
    bool inAnsiSequence;
    std::string ansiBuffer;

    // Scrollback buffer
    std::vector<std::string> scrollback;
    int scrollbackSize;

    // Callback for responses
    void (*responseCallback)(const std::string&);

    // Helper methods
    void ProcessAnsiCursorCommand(char command, const std::vector<int>& params);
    void ProcessAnsiEraseCommand(char command, const std::vector<int>& params);
    void ProcessAnsiColorCommand(const std::vector<int>& params);
    void ProcessAnsiDeviceQuery(char command, const std::vector<int>& params);
    std::vector<int> ParseAnsiParams(const std::string& params);
    WORD GetWin32ColorAttribute(int fore, int back);
    void UpdateConsoleColor();
};

#endif // MMTERM_TERMINAL_H
