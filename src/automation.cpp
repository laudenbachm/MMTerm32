#include "../include/automation.h"
#include <algorithm>
#include <sstream>

Automation::Automation()
    : autoAttack(false), autoCast(false), autoHeal(false),
      autoSneak(false), autoGrab(false), autoSearch(false),
      attackCommand("a"), castSpell(""), healSpell("cure"),
      healThreshold(50), playerAlias(""),
      currentHP(0), currentMana(0), savedHP(0),
      didHeal(false), didEnter(false) {
}

Automation::~Automation() {
}

void Automation::AddMonster(const std::string& name) {
    // Check if already exists
    for (const auto& m : monsters) {
        if (m.name == name) {
            return;
        }
    }

    MonitoredMonster monster;
    monster.name = name;
    monster.active = true;
    monsters.push_back(monster);
}

void Automation::RemoveMonster(const std::string& name) {
    monsters.erase(
        std::remove_if(monsters.begin(), monsters.end(),
            [&name](const MonitoredMonster& m) { return m.name == name; }),
        monsters.end()
    );
}

void Automation::ClearMonsters() {
    monsters.clear();
}

bool Automation::IsMonitoredMonster(const std::string& name) {
    for (const auto& m : monsters) {
        if (m.active && m.name == name) {
            return true;
        }
    }
    return false;
}

void Automation::Reset() {
    currentHP = 0;
    currentMana = 0;
    savedHP = 0;
    didHeal = false;
    didEnter = false;
}

std::string Automation::ProcessLine(const std::string& line) {
    std::string commands;

    // Check for various MajorMUD patterns and generate automatic responses

    // Handle "Obvious exits:" - reset state for new room
    if (line.find("Obvious") != std::string::npos ||
        line.find("Obv") == 0) {
        commands += HandleObvious(line);
    }

    // Handle "Also here:" - check for monsters to attack/cast on
    if (line.find("Also here:") == 0) {
        commands += HandleAlsoHere(line);
    }

    // Handle "*Off*" - attack/cast finished
    if (line.length() >= 4 && line.substr(line.length() - 4) == "Off*") {
        commands += HandleAttackOff(line);
    }

    // Handle HP/Mana updates
    if (line.length() > 2 && line.substr(1, 2) == "HP") {
        commands += HandleHPUpdate(line);
    }

    // Handle sneak lost
    if (line.find("You make a sound") != std::string::npos ||
        line.find("you're sneaking") != std::string::npos ||
        line.find("longer sneaking") != std::string::npos) {
        commands += HandleSneakLost(line);
    }

    // Handle directions (auto-enter if needed)
    if (line.length() >= 5) {
        std::string ending = line.substr(line.length() - 5);
        if (ending == "orth." || ending == "outh." ||
            ending == "east." || ending == "west.") {
            commands += HandleDirection(line);
        }
    }

    // Auto-search
    if (autoSearch && commands.find("search") == std::string::npos) {
        if (line.find("search") != std::string::npos) {
            commands += "search\r";
        }
    }

    return commands;
}

std::string Automation::HandleObvious(const std::string& line) {
    didHeal = false;
    didEnter = false;
    return "";
}

std::string Automation::HandleAlsoHere(const std::string& line) {
    std::string commands;

    // Extract monster names from "Also here: MonsterA, MonsterB"
    std::string monsterText = line.substr(11);  // Skip "Also here:"

    // Parse comma-separated monster names
    std::stringstream ss(monsterText);
    std::string monsterName;

    while (std::getline(ss, monsterName, ',')) {
        // Trim whitespace
        monsterName.erase(0, monsterName.find_first_not_of(" \t"));
        monsterName.erase(monsterName.find_last_not_of(" \t.\r\n") + 1);

        // Check if this is a monitored monster
        if (IsMonitoredMonster(monsterName)) {
            if (autoAttack) {
                commands += attackCommand + " " + monsterName + "\r";
                break;  // Only attack one at a time
            } else if (autoCast && !castSpell.empty()) {
                commands += castSpell + " " + monsterName + "\r";
                break;  // Only cast on one at a time
            }
        }
    }

    return commands;
}

std::string Automation::HandleAttackOff(const std::string& line) {
    std::string commands;

    // If auto-attack or auto-cast is on, press Enter to continue
    if ((autoAttack || autoCast) && !didEnter) {
        commands += "\r";
        didEnter = true;
    }

    return commands;
}

std::string Automation::HandleHPUpdate(const std::string& line) {
    std::string commands;

    int hp, mana;
    if (ParseHP(line, hp)) {
        currentHP = hp;

        if (ParseMana(line, mana)) {
            currentMana = mana;
        }

        // Check if we need healing
        if (autoHeal && !didHeal && currentHP > 0 && currentHP <= healThreshold) {
            if (currentHP != savedHP) {
                savedHP = currentHP;

                if (!healSpell.empty()) {
                    // Check if it's a drink/potion
                    if (healSpell.substr(0, 2) == "DR" || healSpell.substr(0, 2) == "dr") {
                        commands += healSpell + "\r";
                        didHeal = true;
                        if (!didEnter) {
                            commands += "\r";
                            didEnter = true;
                        }
                    } else {
                        // It's a spell, check if we have mana
                        if (currentMana > 1) {
                            commands += healSpell + " ";
                            if (!playerAlias.empty()) {
                                commands += playerAlias;
                            }
                            commands += "\r";
                            didHeal = true;
                            if (!didEnter) {
                                commands += "\r";
                                didEnter = true;
                            }
                        }
                    }
                }
            }
        }
    }

    return commands;
}

std::string Automation::HandleSneakLost(const std::string& line) {
    if (autoSneak) {
        return "sneak\r";
    }
    return "";
}

std::string Automation::HandleDirection(const std::string& line) {
    std::string commands;

    // If monster is nearby and we have auto-attack/cast, press Enter
    if ((autoAttack || autoCast) && !didEnter) {
        if (line.find("from the") != std::string::npos) {
            // Check if any monitored monster is mentioned
            for (const auto& m : monsters) {
                if (line.find(m.name) != std::string::npos) {
                    commands += "\r";
                    didEnter = true;
                    break;
                }
            }
        }
    }

    return commands;
}

bool Automation::ParseHP(const std::string& line, int& hp) {
    // Look for "HP=123" pattern
    size_t pos = line.find("HP=");
    if (pos == std::string::npos) {
        return false;
    }

    pos += 3;  // Skip "HP="

    // Extract number
    size_t endPos = pos;
    while (endPos < line.length() && isdigit(line[endPos])) {
        endPos++;
    }

    if (endPos > pos) {
        try {
            hp = std::stoi(line.substr(pos, endPos - pos));
            return true;
        } catch (...) {
            return false;
        }
    }

    return false;
}

bool Automation::ParseMana(const std::string& line, int& mana) {
    // Look for "MA=" or "KAI=" pattern
    size_t pos = line.find("MA=");
    if (pos == std::string::npos) {
        pos = line.find("KAI=");
        if (pos == std::string::npos) {
            return false;
        }
        pos += 4;  // Skip "KAI="
    } else {
        pos += 3;  // Skip "MA="
    }

    // Extract number
    size_t endPos = pos;
    while (endPos < line.length() && isdigit(line[endPos])) {
        endPos++;
    }

    if (endPos > pos) {
        try {
            mana = std::stoi(line.substr(pos, endPos - pos));
            return true;
        } catch (...) {
            return false;
        }
    }

    return false;
}

std::string Automation::ExtractMonsterName(const std::string& alsoHereLine) {
    // This is a simplified version
    // In practice, you'd want more sophisticated parsing
    if (alsoHereLine.find("Also here:") == 0) {
        std::string name = alsoHereLine.substr(11);
        size_t comma = name.find(',');
        if (comma != std::string::npos) {
            name = name.substr(0, comma);
        }
        // Trim
        name.erase(0, name.find_first_not_of(" \t"));
        name.erase(name.find_last_not_of(" \t.\r\n") + 1);
        return name;
    }
    return "";
}
