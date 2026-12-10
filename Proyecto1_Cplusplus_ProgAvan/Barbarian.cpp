#include "Barbarian.h"

Barbarian::Barbarian() : Player(), rage_buff(), rage_active_turns_left(0) {}

Barbarian::Barbarian(int id, string name, int max_life, const Stats& base_stats, int max_buff_array_size, int max_equipment_array_size, const Buff& rage_buff)
    : Player(id, name, max_life, base_stats, max_buff_array_size, max_equipment_array_size),
      rage_buff(rage_buff),
      rage_active_turns_left(0)
{}

Barbarian::Barbarian(int id, const Barbarian& other) 
    : Player(id, other),
      rage_buff(other.rage_buff),
      rage_active_turns_left(0)
{}

bool Barbarian::isSkillActive()
{
    return rage_active_turns_left > 0;
}

bool Barbarian::useSkill(Player* target)
{
    if (!isSkillActive() && addBuff(rage_buff)) {
        rage_active_turns_left = rage_buff.active_turns_left;

        if (ConfigVars::showCombatLogs) {
            cout << "Rage was activated. For the next " << rage_active_turns_left << " turns the Barbarian will have the following buff:" << endl;
            cout << rage_buff.modifier << endl;
        }
        
        return true;
    }

    return false;
}

void Barbarian::manageBuffs()
{
    Player::manageBuffs();

    if (isSkillActive()) {
        rage_active_turns_left--;
    }
}
