#include "../include/macro.h"
#include <fstream>
#include <sstream>

MacroSystem::MacroSystem() {
    macros.resize(MAX_MACROS);
}

MacroSystem::~MacroSystem() {
}

void MacroSystem::SetMacro(int index, const std::string& text) {
    if (index >= 0 && index < (int)macros.size()) {
        macros[index] = text;
    }
}

std::string MacroSystem::GetMacro(int index) const {
    if (index >= 0 && index < (int)macros.size()) {
        return macros[index];
    }
    return "";
}

void MacroSystem::ClearMacro(int index) {
    if (index >= 0 && index < (int)macros.size()) {
        macros[index].clear();
    }
}

void MacroSystem::ClearAll() {
    for (auto& macro : macros) {
        macro.clear();
    }
}

std::string MacroSystem::ExpandMacro(int index) const {
    return GetMacro(index);
}

bool MacroSystem::Load(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        return false;
    }

    int index = 0;
    std::string line;

    while (std::getline(file, line) && index < (int)macros.size()) {
        macros[index++] = line;
    }

    file.close();
    return true;
}

bool MacroSystem::Save(const std::string& filename) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        return false;
    }

    for (const auto& macro : macros) {
        file << macro << std::endl;
    }

    file.close();
    return true;
}

std::string MacroSystem::ProcessMacroString(const std::string& input,
                                           const std::map<std::string, std::string>& variables) {
    return SubstituteVariables(input, variables);
}

std::string MacroSystem::SubstituteVariables(const std::string& text,
                                             const std::map<std::string, std::string>& variables) {
    std::string result = text;

    // Simple variable substitution: %VAR%
    for (const auto& pair : variables) {
        std::string placeholder = "%" + pair.first + "%";
        size_t pos = 0;

        while ((pos = result.find(placeholder, pos)) != std::string::npos) {
            result.replace(pos, placeholder.length(), pair.second);
            pos += pair.second.length();
        }
    }

    return result;
}

int MacroSystem::GetFunctionKeyIndex(int virtualKey) {
    // F1-F10 map to indices 0-9
    // Shift+F1-F10 map to indices 10-19
    // Ctrl+F1-F10 map to indices 20-29
    // Alt+F1-F8 map to indices 30-37

    if (virtualKey >= VK_F1 && virtualKey <= VK_F10) {
        return virtualKey - VK_F1;
    }

    return -1;  // Not a function key
}
