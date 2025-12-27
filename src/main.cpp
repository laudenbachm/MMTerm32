#include "../include/common.h"
#include "../include/telnet.h"
#include "../include/terminal.h"
#include "../include/config.h"
#include "../include/macro.h"
#include "../include/automation.h"
#include "../include/recorder.h"
#include <conio.h>
#include <iostream>
#include <string>

// Global objects
TelnetConnection* connection = nullptr;
Terminal* terminal = nullptr;
Config* config = nullptr;
MacroSystem* macros = nullptr;
Automation* automation = nullptr;
Recorder* recorder = nullptr;

// Function prototypes
void ShowTitle();
void ShowHelp();
void ProcessKeyPress(int key);
void ProcessServerData();
void HandleFunctionKey(int key);
void ShowConnectionDialog();
void ShowOptionsMenu();
void Cleanup();
void SendToServer(const std::string& data);

int main(int argc, char* argv[]) {
    std::string database;

    // Get database name from command line or prompt
    if (argc > 1) {
        database = argv[1];
    } else {
        std::cout << "Enter database name: ";
        std::getline(std::cin, database);
    }

    if (database.empty()) {
        std::cerr << "Error: No database specified" << std::endl;
        return 1;
    }

    // Initialize components
    terminal = new Terminal();
    config = new Config(database);
    connection = new TelnetConnection();
    macros = new MacroSystem();
    automation = new Automation();
    recorder = new Recorder();

    // Load configuration
    if (config->Exists()) {
        config->Load();
    } else {
        // First time setup - need basic terminal for prompts
        if (!terminal->Initialize()) {
            std::cerr << "Failed to initialize terminal" << std::endl;
            return 1;
        }

        terminal->Print("No configuration found. Creating new configuration.\r\n");
        terminal->Print("Enter hostname or IP address: ");

        std::string hostname;
        std::getline(std::cin, hostname);
        if (!hostname.empty()) {
            config->SetHostname(hostname);
        }

        terminal->Print("Enter port (default 23): ");
        std::string portStr;
        std::getline(std::cin, portStr);
        if (!portStr.empty()) {
            try {
                config->SetPort(std::stoi(portStr));
            } catch (...) {
                config->SetPort(23);
            }
        }

        config->Save();
    }

    // Initialize terminal with configured font
    if (!terminal->Initialize(config->GetFontName(), config->GetFontSize())) {
        std::cerr << "Failed to initialize terminal" << std::endl;
        return 1;
    }

    // Load macros
    std::string macroFile = database + ".mac";
    macros->Load(macroFile);

    // Show title
    ShowTitle();

    // Connect to server
    terminal->Print("\r\nConnecting to " + config->GetHostname() + ":" + std::to_string(config->GetPort()) + "...\r\n");

    if (!connection->Connect(config->GetHostname(), config->GetPort())) {
        terminal->Print("Connection failed: " + connection->GetLastError() + "\r\n");
        terminal->Print("Press any key to exit...\r\n");
        _getch();
        Cleanup();
        return 1;
    }

    terminal->Print("Connected!\r\n\r\n");
    terminal->SetColor(config->GetForeColor(), config->GetBackColor());

    // Set up callback for terminal responses (cursor position reports, etc.)
    terminal->SetResponseCallback(SendToServer);

    // Main loop
    bool running = true;
    while (running) {
        // Process server data
        if (connection->IsConnected() && connection->HasData()) {
            ProcessServerData();
        }

        // Check for keyboard input
        if (_kbhit()) {
            int key = _getch();

            if (key == 27) {  // ESC key
                terminal->Print("\r\nReally quit? (Y/N): ");
                int confirm = _getch();
                if (confirm == 'y' || confirm == 'Y') {
                    running = false;
                } else {
                    terminal->Print("N\r\n");
                }
            } else if (key == 0 || key == 224) {
                // Extended key (function key, arrow key, etc.)
                int extKey = _getch();
                ProcessKeyPress(extKey | 0x100);  // Mark as extended
            } else {
                ProcessKeyPress(key);
            }
        }

        // Process playback if active
        if (recorder->IsPlayingBack() && recorder->HasMoreLines()) {
            std::string line = recorder->GetNextLine();
            if (!line.empty()) {
                terminal->Print(line + "\r\n");
                Sleep(100);  // Small delay for readability
            }
        }

        // Small sleep to prevent CPU spinning
        Sleep(10);
    }

    // Cleanup
    Cleanup();

    return 0;
}

void ShowTitle() {
    terminal->ClearScreen();
    terminal->SetColor(COLOR_BRIGHT_CYAN, COLOR_BLACK);
    terminal->Print("===============================================================================\r\n");
    terminal->Print("                     MMTERM32 BETA v" MMTERM_VERSION "                            \r\n");
    terminal->Print("                 Modern Telnet Terminal for MajorMUD                          \r\n");
    terminal->Print("                                                                              \r\n");
    terminal->Print("           Based on MMTerm 2.6 by Will Boyett (1995)                         \r\n");
    terminal->Print("           Modernized by Mark Laudenbach (2025)                              \r\n");
    terminal->Print("           Build Date: " MMTERM_BUILD_DATE "                                          \r\n");
    terminal->Print("===============================================================================\r\n\r\n");

    terminal->SetColor(COLOR_YELLOW, COLOR_BLACK);
    terminal->Print("Registered to: ");
    terminal->SetColor(COLOR_BRIGHT_WHITE, COLOR_BLACK);
    terminal->Print(config->GetRegistered() + "\r\n");

    terminal->SetColor(COLOR_YELLOW, COLOR_BLACK);
    terminal->Print("Database: ");
    terminal->SetColor(COLOR_BRIGHT_WHITE, COLOR_BLACK);
    terminal->Print(config->GetDatabase() + "\r\n\r\n");

    terminal->SetColor(COLOR_GRAY, COLOR_BLACK);
    terminal->Print("Press F1 for help, ESC to quit\r\n");
    terminal->Print("===============================================================================\r\n\r\n");
}

void ShowHelp() {
    terminal->SetColor(COLOR_BRIGHT_CYAN, COLOR_BLACK);
    terminal->Print("\r\n=== MMTERM HELP ===\r\n\r\n");

    terminal->SetColor(COLOR_BRIGHT_YELLOW, COLOR_BLACK);
    terminal->Print("Function Keys:\r\n");
    terminal->SetColor(COLOR_WHITE, COLOR_BLACK);
    terminal->Print("  F1-F10   - Execute macros 1-10\r\n");
    terminal->Print("  F11      - Options menu\r\n");
    terminal->Print("  F12      - Toggle recording\r\n");
    terminal->Print("  ESC      - Exit program\r\n\r\n");

    terminal->SetColor(COLOR_BRIGHT_YELLOW, COLOR_BLACK);
    terminal->Print("MajorMUD Automation:\r\n");
    terminal->SetColor(COLOR_WHITE, COLOR_BLACK);
    terminal->Print("  Auto-attack, auto-cast, auto-heal can be configured in options menu\r\n");
    terminal->Print("  Monster tracking allows targeting specific creatures\r\n\r\n");

    terminal->SetColor(COLOR_GRAY, COLOR_BLACK);
    terminal->Print("Press any key to continue...\r\n");
    _getch();
}

void ProcessKeyPress(int key) {
    // Check if it's a function key
    if (key & 0x100) {
        int scanCode = key & 0xFF;

        // F1-F12 keys
        if (scanCode >= 0x3B && scanCode <= 0x44) {
            // F1-F10
            int macroIndex = scanCode - 0x3B;

            if (macroIndex == 0) {
                // F1 = Help
                ShowHelp();
                return;
            }

            std::string macro = macros->GetMacro(macroIndex);
            if (!macro.empty()) {
                connection->Send(macro + "\r");
            }
            return;
        } else if (scanCode == 0x57) {
            // F11 - Options
            ShowOptionsMenu();
            return;
        } else if (scanCode == 0x58) {
            // F12 - Toggle recording
            if (recorder->IsRecording()) {
                recorder->StopRecording();
                terminal->Print("\r\n*** Recording stopped ***\r\n");
            } else {
                std::string filename = config->GetDatabase() + "_session.log";
                if (recorder->StartRecording(filename)) {
                    terminal->Print("\r\n*** Recording to " + filename + " ***\r\n");
                } else {
                    terminal->Print("\r\n*** Failed to start recording ***\r\n");
                }
            }
            return;
        }
    }

    // Regular key - send to server
    if (connection->IsConnected()) {
        char c = (char)key;
        connection->SendChar(c);

        // Local echo for some characters
        if (c == '\r') {
            terminal->PrintChar('\r');
            terminal->PrintChar('\n');
        } else if (c >= 32 && c < 127) {
            // Printable character - server will echo
        }
    }
}

void ProcessServerData() {
    char buffer[4096];
    int received = connection->Receive(buffer, sizeof(buffer) - 1);

    if (received > 0) {
        buffer[received] = '\0';
        std::string data(buffer, received);

        // Record if active
        if (recorder->IsRecording()) {
            recorder->RecordLine(data);
        }

        // Process automation
        std::string autoCommands = automation->ProcessLine(data);

        // Display on terminal
        terminal->ProcessOutput(data);

        // Send auto-commands if any
        if (!autoCommands.empty() && connection->IsConnected()) {
            connection->Send(autoCommands);
        }
    }
}

void ShowOptionsMenu() {
    terminal->SetColor(COLOR_BRIGHT_CYAN, COLOR_BLACK);
    terminal->Print("\r\n═══ OPTIONS MENU ═══\r\n\r\n");

    terminal->SetColor(COLOR_WHITE, COLOR_BLACK);
    terminal->Print("1. Toggle Auto-Attack (");
    terminal->Print(automation->GetAutoAttack() ? "ON" : "OFF");
    terminal->Print(")\r\n");

    terminal->Print("2. Toggle Auto-Cast (");
    terminal->Print(automation->GetAutoCast() ? "ON" : "OFF");
    terminal->Print(")\r\n");

    terminal->Print("3. Toggle Auto-Heal (");
    terminal->Print(automation->GetAutoHeal() ? "ON" : "OFF");
    terminal->Print(")\r\n");

    terminal->Print("4. Toggle Auto-Sneak (");
    terminal->Print(automation->GetAutoSneak() ? "ON" : "OFF");
    terminal->Print(")\r\n");

    terminal->Print("5. Set heal threshold (current: ");
    terminal->Print(std::to_string(automation->GetHealThreshold()));
    terminal->Print(")\r\n");

    terminal->Print("0. Back\r\n\r\n");

    terminal->Print("Select option: ");

    int choice = _getch();
    terminal->PrintChar((char)choice);
    terminal->Print("\r\n");

    switch (choice) {
        case '1':
            automation->SetAutoAttack(!automation->GetAutoAttack());
            break;
        case '2':
            automation->SetAutoCast(!automation->GetAutoCast());
            break;
        case '3':
            automation->SetAutoHeal(!automation->GetAutoHeal());
            break;
        case '4':
            automation->SetAutoSneak(!automation->GetAutoSneak());
            break;
        case '5': {
            terminal->Print("Enter new heal threshold: ");
            std::string input;
            // Simple input (would need better input handling)
            char c;
            while ((c = _getch()) != '\r') {
                if (c >= '0' && c <= '9') {
                    input += c;
                    terminal->PrintChar(c);
                }
            }
            terminal->Print("\r\n");
            try {
                int threshold = std::stoi(input);
                automation->SetHealThreshold(threshold);
            } catch (...) {
                terminal->Print("Invalid input\r\n");
            }
            break;
        }
    }
}

void SendToServer(const std::string& data) {
    // Callback function for terminal to send responses back to server
    // Used for cursor position reports (ESC[6n responses) and other ANSI queries
    if (connection && connection->IsConnected()) {
        connection->Send(data);
    }
}

void Cleanup() {
    // Save configuration
    if (config) {
        config->Save();
    }

    // Save macros
    if (macros && config) {
        std::string macroFile = config->GetDatabase() + ".mac";
        macros->Save(macroFile);
    }

    // Stop recording
    if (recorder && recorder->IsRecording()) {
        recorder->StopRecording();
    }

    // Disconnect
    if (connection) {
        connection->Disconnect();
        delete connection;
    }

    // Cleanup objects
    delete terminal;
    delete config;
    delete macros;
    delete automation;
    delete recorder;
}
