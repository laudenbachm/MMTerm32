#ifndef MMTERM_TELNET_H
#define MMTERM_TELNET_H

#include "common.h"

class TelnetConnection {
public:
    TelnetConnection();
    ~TelnetConnection();

    // Connection management
    bool Connect(const std::string& hostname, int port);
    void Disconnect();
    bool IsConnected() const;

    // Data transmission
    bool Send(const std::string& data);
    bool SendChar(char c);

    // Data reception
    bool HasData();
    int Receive(char* buffer, int maxLen);
    char ReadChar();

    // Telnet protocol handling
    void ProcessTelnetCommand(unsigned char* buffer, int& pos, int len);
    void SendTelnetCommand(unsigned char command, unsigned char option);

    // Connection status
    bool CheckConnection();
    std::string GetLastError() const { return lastError; }

private:
    SOCKET sock;
    bool connected;
    std::string lastError;

    // Telnet state
    bool inIAC;
    unsigned char iacCommand;
    bool inSubneg;
    std::vector<unsigned char> subnegBuffer;
    std::queue<unsigned char> inputBuffer;

    // Helper methods
    void InitializeWinsock();
    void CleanupWinsock();
    void HandleTelnetNegotiation(unsigned char command, unsigned char option);
    void HandleSubnegotiation();
    void SendTerminalType();
};

#endif // MMTERM_TELNET_H
