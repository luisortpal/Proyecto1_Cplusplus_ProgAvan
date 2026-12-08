#include "CombatManager.h"
#include "Player.h"

int CombatManager::calculateDamage(Stats attacker_stats, Stats defender_stats)
{
    int damage = attacker_stats.strength;
    int max_armor_mitigation = damage / 2;

    if (defender_stats.armor > max_armor_mitigation)
        damage = max_armor_mitigation;
    else
        damage = damage - defender_stats.armor;

    return damage;
}

void CombatManager::Attack(Player* attacker, Player* attacked)
{
    int damage = calculateDamage(attacker->getCurrentStats(), attacked->getCurrentStats());
    attacked->damagePlayer(damage);
}

bool CombatManager::RunAway(Player* player)
{
    return rand() % 5 == 0;
}

bool CombatManager::UseConsumableObject(Player* player)
{
    vector<Object*> equipment = player->getEquipment();

    for (int i = 0; i < equipment.size(); i++) {
        if (player->addBuffFromConsumableObject(equipment[i]))
            return true;
    }

    return false;
}

bool CombatManager::UseSkill(Player* player, Player* defender)
{
    return player->useSkill(defender);
}

void CombatManager::runAttacker(Player* player, Player* defender)
{
    int selected_action = rand() % 3;

    switch (selected_action) {
    case 1:
        if (UseConsumableObject(player))
            return;
        break;
    
    case 2:
        if (UseSkill(player, defender))
            return;
        break;
    }

    Attack(player, defender);
}

void CombatManager::runDefender(Player* player, Player* attacker)
{
    int selected_action = rand() % 4;

    switch (selected_action) {
    case 0:
        if(RunAway(player))
            return;
        break;
    }

    Attack(player, attacker);
}

void CombatManager::RunCombat(Player* attacker, Player* defender)
{
    runAttacker(attacker, defender);

    if(!defender->isDead())
        runDefender(defender, attacker);
}
