#ifndef MMTERM_MACRO_H
#define MMTERM_MACRO_H

#include "common.h"

class MacroSystem {
public:
    MacroSystem();
    ~MacroSystem();

    // Macro management
    void SetMacro(int index, const std::string& text);
    std::string GetMacro(int index) const;
    void ClearMacro(int index);
    void ClearAll();

    // Execution
    std::string ExpandMacro(int index) const;

    // File operations
    bool Load(const std::string& filename);
    bool Save(const std::string& filename);

    // Macro substitution
    std::string ProcessMacroString(const std::string& input, const std::map<std::string, std::string>& variables);

    // Function key mapping
    int GetFunctionKeyIndex(int virtualKey);

private:
    std::vector<std::string> macros;

    // Helper methods
    std::string SubstituteVariables(const std::string& text, const std::map<std::string, std::string>& variables);
};

#endif // MMTERM_MACRO_H
