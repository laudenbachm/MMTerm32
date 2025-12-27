#include "../include/config.h"
#include <fstream>
#include <sstream>

Config::Config(const std::string& database) {
    config.database = database;
    filename = database + ".cfg";
    SetDefaults();
}

Config::~Config() {
}

std::string Config::GetConfigPath() const {
    // Config files are stored in the current directory
    return filename;
}

void Config::SetDefaults() {
    config.hostname = "localhost";
    config.port = 23;  // Default telnet port
    config.baudRate = 9600;  // For backward compatibility
    config.soundEnabled = true;
    config.foreColor = COLOR_WHITE;
    config.backColor = COLOR_BLACK;
    config.registered = "UNREGISTERED";
    config.fontName = "Consolas";  // Good monospace font for BBS/ANSI
    config.fontSize = 16;  // 16 pixel height
}

bool Config::Exists() const {
    std::ifstream file(GetConfigPath());
    return file.good();
}

bool Config::Load() {
    std::ifstream file(GetConfigPath());
    if (!file.is_open()) {
        return false;
    }

    std::string line;
    while (std::getline(file, line)) {
        // Skip comments and empty lines
        if (line.empty() || line[0] == '#' || line[0] == ';') {
            continue;
        }

        // Parse KEY=VALUE format
        size_t pos = line.find('=');
        if (pos == std::string::npos) {
            continue;
        }

        std::string key = line.substr(0, pos);
        std::string value = line.substr(pos + 1);

        // Trim whitespace
        key.erase(0, key.find_first_not_of(" \t"));
        key.erase(key.find_last_not_of(" \t") + 1);
        value.erase(0, value.find_first_not_of(" \t"));
        value.erase(value.find_last_not_of(" \t") + 1);

        // Set configuration values
        if (key == "hostname" || key == "HOST") {
            config.hostname = value;
        } else if (key == "port" || key == "PORT") {
            try {
                config.port = std::stoi(value);
            } catch (...) {
                config.port = 23;
            }
        } else if (key == "sound" || key == "SOUND") {
            config.soundEnabled = (value == "1" || value == "true" || value == "TRUE" || value == "yes");
        } else if (key == "forecolor" || key == "FORECOLOR") {
            try {
                config.foreColor = std::stoi(value);
            } catch (...) {
                config.foreColor = COLOR_WHITE;
            }
        } else if (key == "backcolor" || key == "BACKCOLOR") {
            try {
                config.backColor = std::stoi(value);
            } catch (...) {
                config.backColor = COLOR_BLACK;
            }
        } else if (key == "registered" || key == "REGISTERED") {
            config.registered = value;
        } else if (key == "baud" || key == "BAUD") {
            try {
                config.baudRate = std::stoi(value);
            } catch (...) {
                config.baudRate = 9600;
            }
        } else if (key == "fontname" || key == "FONTNAME") {
            config.fontName = value;
        } else if (key == "fontsize" || key == "FONTSIZE") {
            try {
                config.fontSize = std::stoi(value);
            } catch (...) {
                config.fontSize = 16;
            }
        }
    }

    file.close();
    return true;
}

bool Config::Save() {
    std::ofstream file(GetConfigPath());
    if (!file.is_open()) {
        return false;
    }

    file << "# MMTerm-Win32 Configuration File" << std::endl;
    file << "# Database: " << config.database << std::endl;
    file << std::endl;

    file << "hostname=" << config.hostname << std::endl;
    file << "port=" << config.port << std::endl;
    file << "sound=" << (config.soundEnabled ? "1" : "0") << std::endl;
    file << "forecolor=" << config.foreColor << std::endl;
    file << "backcolor=" << config.backColor << std::endl;
    file << "registered=" << config.registered << std::endl;
    file << "baud=" << config.baudRate << std::endl;
    file << "fontname=" << config.fontName << std::endl;
    file << "fontsize=" << config.fontSize << std::endl;

    file.close();
    return true;
}
