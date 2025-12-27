#include "../include/telnet.h"
#include <iostream>
#include <fstream>

// Link ws2_32 library (MSVC only - MinGW uses -lws2_32 in Makefile)
#ifdef _MSC_VER
#pragma comment(lib, "ws2_32.lib")
#endif

// Debug logging
static std::ofstream debugLog;
static bool loggingEnabled = true;

static void LogTelnet(const char* msg) {
    if (loggingEnabled && !debugLog.is_open()) {
        debugLog.open("mmterm_telnet_debug.log", std::ios::out | std::ios::trunc);
    }
    if (debugLog.is_open()) {
        debugLog << msg << std::endl;
        debugLog.flush();
    }
}

TelnetConnection::TelnetConnection()
    : sock(INVALID_SOCKET), connected(false), inIAC(false), iacCommand(0), inSubneg(false) {
    InitializeWinsock();
}

TelnetConnection::~TelnetConnection() {
    Disconnect();
    CleanupWinsock();
}

void TelnetConnection::InitializeWinsock() {
    WSADATA wsaData;
    int result = WSAStartup(MAKEWORD(2, 2), &wsaData);
    if (result != 0) {
        lastError = "WSAStartup failed: " + std::to_string(result);
    }
}

void TelnetConnection::CleanupWinsock() {
    WSACleanup();
}

bool TelnetConnection::Connect(const std::string& hostname, int port) {
    if (connected) {
        Disconnect();
    }

    // Log connection attempt
    char logMsg[256];
    sprintf(logMsg, "======================================");
    LogTelnet(logMsg);
    sprintf(logMsg, "NEW CONNECTION: %s:%d", hostname.c_str(), port);
    LogTelnet(logMsg);
    sprintf(logMsg, "======================================");
    LogTelnet(logMsg);

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (sock == INVALID_SOCKET) {
        lastError = "Socket creation failed: " + std::to_string(WSAGetLastError());
        LogTelnet("[ERROR] Socket creation failed");
        return false;
    }

    // Set socket to non-blocking mode
    u_long mode = 1;
    ioctlsocket(sock, FIONBIO, &mode);

    // Resolve hostname
    struct addrinfo hints, *result;
    ZeroMemory(&hints, sizeof(hints));
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_protocol = IPPROTO_TCP;

    std::string portStr = std::to_string(port);
    if (getaddrinfo(hostname.c_str(), portStr.c_str(), &hints, &result) != 0) {
        lastError = "Failed to resolve hostname: " + hostname;
        closesocket(sock);
        sock = INVALID_SOCKET;
        return false;
    }

    // Attempt connection
    int connectResult = connect(sock, result->ai_addr, (int)result->ai_addrlen);
    freeaddrinfo(result);

    if (connectResult == SOCKET_ERROR) {
        int error = WSAGetLastError();
        if (error != WSAEWOULDBLOCK) {
            lastError = "Connection failed: " + std::to_string(error);
            closesocket(sock);
            sock = INVALID_SOCKET;
            return false;
        }

        // Wait for connection with timeout
        fd_set writeSet;
        FD_ZERO(&writeSet);
        FD_SET(sock, &writeSet);

        struct timeval timeout;
        timeout.tv_sec = 10;  // 10 second timeout
        timeout.tv_usec = 0;

        int selectResult = select(0, NULL, &writeSet, NULL, &timeout);
        if (selectResult == 0) {
            lastError = "Connection timeout";
            closesocket(sock);
            sock = INVALID_SOCKET;
            return false;
        } else if (selectResult == SOCKET_ERROR) {
            lastError = "Select failed: " + std::to_string(WSAGetLastError());
            closesocket(sock);
            sock = INVALID_SOCKET;
            return false;
        }
    }

    connected = true;
    LogTelnet("[CONNECT] Connection established successfully");

    // Send WILL TERMINAL-TYPE proactively
    // Some BBS systems (like Major BBS) don't request it, so we must announce it
    SendTelnetCommand(TELNET_WILL, TELOPT_TTYPE);
    LogTelnet("[SEND] WILL 24 (TTYPE) - Proactively announcing terminal type support");

    LogTelnet("[INFO] Sent initial TTYPE announcement, waiting for server response");

    return true;
}

void TelnetConnection::Disconnect() {
    if (sock != INVALID_SOCKET) {
        closesocket(sock);
        sock = INVALID_SOCKET;
    }
    connected = false;
    while (!inputBuffer.empty()) {
        inputBuffer.pop();
    }
}

bool TelnetConnection::IsConnected() const {
    return connected && sock != INVALID_SOCKET;
}

bool TelnetConnection::Send(const std::string& data) {
    if (!IsConnected()) {
        return false;
    }

    // Escape IAC characters in data
    std::string escaped;
    for (char c : data) {
        if ((unsigned char)c == TELNET_IAC) {
            escaped += (char)TELNET_IAC;  // Double IAC to escape it
        }
        escaped += c;
    }

    int result = send(sock, escaped.c_str(), escaped.length(), 0);
    if (result == SOCKET_ERROR) {
        int error = WSAGetLastError();
        if (error != WSAEWOULDBLOCK) {
            lastError = "Send failed: " + std::to_string(error);
            connected = false;
            return false;
        }
    }

    return true;
}

bool TelnetConnection::SendChar(char c) {
    return Send(std::string(1, c));
}

bool TelnetConnection::HasData() {
    if (!inputBuffer.empty()) {
        return true;
    }

    if (!IsConnected()) {
        return false;
    }

    fd_set readSet;
    FD_ZERO(&readSet);
    FD_SET(sock, &readSet);

    struct timeval timeout;
    timeout.tv_sec = 0;
    timeout.tv_usec = 0;

    int result = select(0, &readSet, NULL, NULL, &timeout);
    return (result > 0);
}

int TelnetConnection::Receive(char* buffer, int maxLen) {
    if (!IsConnected()) {
        return 0;
    }

    // First, drain input buffer
    int copied = 0;
    while (copied < maxLen && !inputBuffer.empty()) {
        buffer[copied++] = inputBuffer.front();
        inputBuffer.pop();
    }

    if (copied > 0) {
        return copied;
    }

    // Read from socket
    char tempBuffer[4096];
    int received = recv(sock, tempBuffer, sizeof(tempBuffer), 0);

    if (received == SOCKET_ERROR) {
        int error = WSAGetLastError();
        if (error != WSAEWOULDBLOCK) {
            lastError = "Receive failed: " + std::to_string(error);
            connected = false;
        }
        return 0;
    }

    if (received == 0) {
        // Connection closed
        connected = false;
        return 0;
    }

    // Process telnet commands and extract data
    int pos = 0;
    while (pos < received && copied < maxLen) {
        unsigned char byte = tempBuffer[pos];

        if (inSubneg) {
            // We're collecting subnegotiation data
            if (inIAC) {
                if (byte == TELNET_SE) {
                    // End of subnegotiation
                    HandleSubnegotiation();
                    inSubneg = false;
                    inIAC = false;
                } else if (byte == TELNET_IAC) {
                    // Escaped IAC in subnegotiation
                    subnegBuffer.push_back(TELNET_IAC);
                    inIAC = false;
                } else {
                    // Other command in subneg (shouldn't happen)
                    inIAC = false;
                }
                pos++;
            } else if (byte == TELNET_IAC) {
                inIAC = true;
                pos++;
            } else {
                // Regular data in subnegotiation
                subnegBuffer.push_back(byte);
                pos++;
            }
        } else if (inIAC) {
            if (iacCommand == 0) {
                if (byte == TELNET_IAC) {
                    // Escaped IAC, treat as data
                    buffer[copied++] = TELNET_IAC;
                    inIAC = false;
                } else if (byte == TELNET_SB) {
                    // Start subnegotiation
                    inSubneg = true;
                    subnegBuffer.clear();
                    inIAC = false;
                } else if (byte == TELNET_WILL || byte == TELNET_WONT ||
                          byte == TELNET_DO || byte == TELNET_DONT) {
                    iacCommand = byte;
                } else {
                    // Single byte command
                    inIAC = false;
                }
                pos++;
            } else {
                // Option byte for WILL/WONT/DO/DONT
                HandleTelnetNegotiation(iacCommand, byte);
                iacCommand = 0;
                inIAC = false;
                pos++;
            }
        } else if (byte == TELNET_IAC) {
            inIAC = true;
            pos++;
        } else {
            buffer[copied++] = byte;
            pos++;
        }
    }

    // Store remaining processed bytes in input buffer
    while (pos < received) {
        unsigned char byte = tempBuffer[pos];

        if (inSubneg) {
            // We're collecting subnegotiation data
            if (inIAC) {
                if (byte == TELNET_SE) {
                    // End of subnegotiation
                    HandleSubnegotiation();
                    inSubneg = false;
                    inIAC = false;
                } else if (byte == TELNET_IAC) {
                    // Escaped IAC in subnegotiation
                    subnegBuffer.push_back(TELNET_IAC);
                    inIAC = false;
                } else {
                    // Other command in subneg
                    inIAC = false;
                }
                pos++;
            } else if (byte == TELNET_IAC) {
                inIAC = true;
                pos++;
            } else {
                // Regular data in subnegotiation
                subnegBuffer.push_back(byte);
                pos++;
            }
        } else if (inIAC) {
            if (iacCommand == 0) {
                if (byte == TELNET_IAC) {
                    inputBuffer.push(TELNET_IAC);
                    inIAC = false;
                } else if (byte == TELNET_SB) {
                    // Start subnegotiation
                    inSubneg = true;
                    subnegBuffer.clear();
                    inIAC = false;
                } else if (byte == TELNET_WILL || byte == TELNET_WONT ||
                          byte == TELNET_DO || byte == TELNET_DONT) {
                    iacCommand = byte;
                } else {
                    inIAC = false;
                }
                pos++;
            } else {
                HandleTelnetNegotiation(iacCommand, byte);
                iacCommand = 0;
                inIAC = false;
                pos++;
            }
        } else if (byte == TELNET_IAC) {
            inIAC = true;
            pos++;
        } else {
            inputBuffer.push(byte);
            pos++;
        }
    }

    return copied;
}

char TelnetConnection::ReadChar() {
    if (!inputBuffer.empty()) {
        char c = inputBuffer.front();
        inputBuffer.pop();
        return c;
    }

    char buffer[1];
    if (Receive(buffer, 1) > 0) {
        return buffer[0];
    }

    return 0;
}

void TelnetConnection::SendTelnetCommand(unsigned char command, unsigned char option) {
    unsigned char buf[3] = { TELNET_IAC, command, option };
    send(sock, (char*)buf, 3, 0);
}

void TelnetConnection::HandleTelnetNegotiation(unsigned char command, unsigned char option) {
    // BBS-compatible telnet negotiation handling with debug logging

    // Log received command
    char logMsg[256];
    const char* optName =
        option == TELOPT_BINARY ? "BINARY" :
        option == TELOPT_ECHO ? "ECHO" :
        option == TELOPT_SGA ? "SGA" :
        option == TELOPT_TTYPE ? "TTYPE" :
        option == TELOPT_NAWS ? "NAWS" : "UNKNOWN";

    sprintf(logMsg, "[RECV] %s %d (%s)",
            command == TELNET_WILL ? "WILL" :
            command == TELNET_WONT ? "WONT" :
            command == TELNET_DO ? "DO" :
            command == TELNET_DONT ? "DONT" : "???",
            option, optName);
    LogTelnet(logMsg);

    switch (command) {
        case TELNET_WILL:
            // Server is offering to enable an option
            if (option == TELOPT_BINARY || option == TELOPT_ECHO || option == TELOPT_SGA) {
                // Accept binary mode, server echo, and suppress go-ahead
                SendTelnetCommand(TELNET_DO, option);
                sprintf(logMsg, "[SEND] DO %d (%s) - Accepting server option", option, optName);
                LogTelnet(logMsg);
            } else {
                SendTelnetCommand(TELNET_DONT, option);
                sprintf(logMsg, "[SEND] DONT %d (%s) - Rejecting server option", option, optName);
                LogTelnet(logMsg);
            }
            break;

        case TELNET_WONT:
            // Server is refusing to enable an option
            SendTelnetCommand(TELNET_DONT, option);
            sprintf(logMsg, "[SEND] DONT %d (%s) - Acknowledging refusal", option, optName);
            LogTelnet(logMsg);
            break;

        case TELNET_DO:
            // Server wants us to enable an option
            if (option == TELOPT_TTYPE) {
                // We support terminal type - accept and will respond with ANSI
                SendTelnetCommand(TELNET_WILL, option);
                sprintf(logMsg, "[SEND] WILL %d (TTYPE) - We support terminal type", option);
                LogTelnet(logMsg);
            } else if (option == TELOPT_BINARY) {
                // Binary mode - accept
                SendTelnetCommand(TELNET_WILL, option);
                sprintf(logMsg, "[SEND] WILL %d (BINARY) - We support binary mode", option);
                LogTelnet(logMsg);
            } else if (option == TELOPT_ECHO) {
                // Server wants US to echo - refuse (server should echo)
                SendTelnetCommand(TELNET_WONT, option);
                sprintf(logMsg, "[SEND] WONT %d (ECHO) - Server should echo, not client", option);
                LogTelnet(logMsg);
            } else if (option == TELOPT_SGA) {
                // Suppress go-ahead - accept
                SendTelnetCommand(TELNET_WILL, option);
                sprintf(logMsg, "[SEND] WILL %d (SGA) - We support suppress go-ahead", option);
                LogTelnet(logMsg);
            } else if (option == TELOPT_NAWS) {
                // Window size - accept
                SendTelnetCommand(TELNET_WILL, option);
                sprintf(logMsg, "[SEND] WILL %d (NAWS) - We support window size", option);
                LogTelnet(logMsg);
            } else {
                // Unknown option - decline
                SendTelnetCommand(TELNET_WONT, option);
                sprintf(logMsg, "[SEND] WONT %d (%s) - Unknown option, declining", option, optName);
                LogTelnet(logMsg);
            }
            break;

        case TELNET_DONT:
            // Server wants us to disable an option
            SendTelnetCommand(TELNET_WONT, option);
            sprintf(logMsg, "[SEND] WONT %d (%s) - Acknowledging disable request", option, optName);
            LogTelnet(logMsg);
            break;
    }
}

void TelnetConnection::HandleSubnegotiation() {
    // Process subnegotiation buffer
    if (subnegBuffer.size() < 2) {
        LogTelnet("[SUBNEG] Buffer too short, ignoring");
        return;  // Too short
    }

    unsigned char option = subnegBuffer[0];
    char logMsg[256];

    if (option == TELOPT_TTYPE) {
        // Terminal type subnegotiation
        if (subnegBuffer.size() >= 2 && subnegBuffer[1] == 1) {
            // SEND command - server is asking for our terminal type
            LogTelnet("[SUBNEG] TTYPE SEND received - server asking for terminal type");
            SendTerminalType();
        } else {
            sprintf(logMsg, "[SUBNEG] TTYPE subneg with unknown command: %d",
                    subnegBuffer.size() >= 2 ? subnegBuffer[1] : -1);
            LogTelnet(logMsg);
        }
    } else {
        sprintf(logMsg, "[SUBNEG] Unknown option %d, ignoring", option);
        LogTelnet(logMsg);
    }

    // Clear subnegotiation buffer
    subnegBuffer.clear();
}

void TelnetConnection::SendTerminalType() {
    // Send: IAC SB TERMINAL-TYPE IS "ANSI" IAC SE
    const char* termType = "ANSI";
    unsigned char response[100];
    int len = 0;

    response[len++] = TELNET_IAC;
    response[len++] = TELNET_SB;
    response[len++] = TELOPT_TTYPE;
    response[len++] = 0;  // IS command

    // Add terminal type string
    while (*termType) {
        response[len++] = *termType++;
    }

    response[len++] = TELNET_IAC;
    response[len++] = TELNET_SE;

    char logMsg[256];
    sprintf(logMsg, "[SEND] SB TTYPE IS \"ANSI\" SE (%d bytes)", len);
    LogTelnet(logMsg);

    send(sock, (char*)response, len, 0);
}

bool TelnetConnection::CheckConnection() {
    if (!IsConnected()) {
        return false;
    }

    // Try to peek at the socket to see if it's still valid
    char buffer[1];
    int result = recv(sock, buffer, 0, 0);

    if (result == SOCKET_ERROR) {
        int error = WSAGetLastError();
        if (error != WSAEWOULDBLOCK && error != WSAEMSGSIZE) {
            connected = false;
            return false;
        }
    }

    return true;
}
