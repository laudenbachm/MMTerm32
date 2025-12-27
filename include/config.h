#ifndef MMTERM_CONFIG_H
#define MMTERM_CONFIG_H

#include "common.h"

class Config {
public:
    Config(const std::string& database);
    ~Config();

    // File operations
    bool Load();
    bool Save();
    bool Exists() const;

    // Configuration access
    std::string GetHostname() const { return config.hostname; }
    void SetHostname(const std::string& host) { config.hostname = host; }

    int GetPort() const { return config.port; }
    void SetPort(int port) { config.port = port; }

    bool GetSoundEnabled() const { return config.soundEnabled; }
    void SetSoundEnabled(bool enabled) { config.soundEnabled = enabled; }

    int GetForeColor() const { return config.foreColor; }
    void SetForeColor(int color) { config.foreColor = color; }

    int GetBackColor() const { return config.backColor; }
    void SetBackColor(int color) { config.backColor = color; }

    std::string GetRegistered() const { return config.registered; }
    void SetRegistered(const std::string& name) { config.registered = name; }

    std::string GetDatabase() const { return config.database; }

    std::string GetFontName() const { return config.fontName; }
    void SetFontName(const std::string& font) { config.fontName = font; }

    int GetFontSize() const { return config.fontSize; }
    void SetFontSize(int size) { config.fontSize = size; }

    // Full config access
    AppConfig& GetConfig() { return config; }
    const AppConfig& GetConfig() const { return config; }

private:
    std::string filename;
    AppConfig config;

    // Helper methods
    std::string GetConfigPath() const;
    void SetDefaults();
};

#endif // MMTERM_CONFIG_H
