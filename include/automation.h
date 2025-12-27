#ifndef MMTERM_AUTOMATION_H
#define MMTERM_AUTOMATION_H

#include "common.h"

class Automation {
public:
    Automation();
    ~Automation();

    // Feature toggles
    void SetAutoAttack(bool enabled) { autoAttack = enabled; }
    bool GetAutoAttack() const { return autoAttack; }

    void SetAutoCast(bool enabled) { autoCast = enabled; }
    bool GetAutoCast() const { return autoCast; }

    void SetAutoHeal(bool enabled) { autoHeal = enabled; }
    bool GetAutoHeal() const { return autoHeal; }

    void SetAutoSneak(bool enabled) { autoSneak = enabled; }
    bool GetAutoSneak() const { return autoSneak; }

    void SetAutoGrab(bool enabled) { autoGrab = enabled; }
    bool GetAutoGrab() const { return autoGrab; }

    void SetAutoSearch(bool enabled) { autoSearch = enabled; }
    bool GetAutoSearch() const { return autoSearch; }

    // Configuration
    void SetAttackCommand(const std::string& cmd) { attackCommand = cmd; }
    std::string GetAttackCommand() const { return attackCommand; }

    void SetCastSpell(const std::string& spell) { castSpell = spell; }
    std::string GetCastSpell() const { return castSpell; }

    void SetHealSpell(const std::string& spell) { healSpell = spell; }
    std::string GetHealSpell() const { return healSpell; }

    void SetHealThreshold(int threshold) { healThreshold = threshold; }
    int GetHealThreshold() const { return healThreshold; }

    void SetPlayerAlias(const std::string& alias) { playerAlias = alias; }
    std::string GetPlayerAlias() const { return playerAlias; }

    // Monster tracking
    void AddMonster(const std::string& name);
    void RemoveMonster(const std::string& name);
    void ClearMonsters();
    bool IsMonitoredMonster(const std::string& name);
    std::vector<MonitoredMonster> GetMonsters() const { return monsters; }

    // Line processing
    std::string ProcessLine(const std::string& line);

    // State
    void Reset();
    int GetCurrentHP() const { return currentHP; }
    int GetCurrentMana() const { return currentMana; }

private:
    // Feature flags
    bool autoAttack;
    bool autoCast;
    bool autoHeal;
    bool autoSneak;
    bool autoGrab;
    bool autoSearch;

    // Configuration
    std::string attackCommand;
    std::string castSpell;
    std::string healSpell;
    int healThreshold;
    std::string playerAlias;

    // State
    int currentHP;
    int currentMana;
    int savedHP;
    bool didHeal;
    bool didEnter;
    std::vector<MonitoredMonster> monsters;

    // Processing helpers
    std::string HandleObvious(const std::string& line);
    std::string HandleAlsoHere(const std::string& line);
    std::string HandleAttackOff(const std::string& line);
    std::string HandleHPUpdate(const std::string& line);
    std::string HandleSneakLost(const std::string& line);
    std::string HandleDirection(const std::string& line);

    // Parsing helpers
    bool ParseHP(const std::string& line, int& hp);
    bool ParseMana(const std::string& line, int& mana);
    std::string ExtractMonsterName(const std::string& alsoHereLine);
};

#endif // MMTERM_AUTOMATION_H
