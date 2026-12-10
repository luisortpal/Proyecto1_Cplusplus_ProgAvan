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

    if (ConfigVars::showCombatLogs)
        cout << "It hit doing " << damage << " points of damage." << endl;
}

bool CombatManager::RunAway(Player* player)
{
    return rand() % 5 == 0;
}

bool CombatManager::UseConsumableObject(Player* player)
{
    vector<Object*> equipment = player->getEquipment();

    for (int i = 0; i < equipment.size(); i++) {

        if (player->addBuffFromConsumableObject(equipment[i])) {
            if (ConfigVars::showCombatLogs) {
                Buff added_buff = player->getCurrentBuffs().back();
                cout << "ATTACKER used a consumable object." << endl;
                cout << "For the next " << added_buff.active_turns_left << " turns. The player will have the following buff: " << endl;
                cout << added_buff.modifier;
            }

            return true;
        }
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
        if (UseConsumableObject(player)) {
            return;
        }

        break;
    
    case 2:
        if (UseSkill(player, defender)) {
            if (ConfigVars::showCombatLogs)
                cout << "ATTACKER used his skill." << endl;
            return;
        }

        break;
    }

    if (ConfigVars::showCombatLogs)
        cout << "ATTACKER launched an attack." << endl;

    Attack(player, defender);
}

void CombatManager::runDefender(Player* player, Player* attacker)
{
    int selected_action = rand() % 2;

    switch (selected_action) {
    case 0:
        
        if (RunAway(player)) {
            if (ConfigVars::showCombatLogs)
                cout << "DEFENDER ran away." << endl;
            return;
        }

        break;
    }

    if (ConfigVars::showCombatLogs)
        cout << "DEFENDER launched an attack." << endl;

    Attack(player, attacker);
}

void CombatManager::RunCombat(Player* attacker, Player* defender)
{   
    if (ConfigVars::showCombatLogs) {
        cout << endl << "COMBAT HAS STARTED." << endl;
        cout << "ATTACKER (ID: " << attacker->getId() << ", NAME: " << attacker->getName() << ", CURRENT HP: " << attacker->getCurrentLife() << ")" << endl;
        cout << "DEFENDER (ID: " << defender->getId() << ", NAME: " << defender->getName() << ", CURRENT HP: " << defender->getCurrentLife() << ")" << endl << endl;
        cout << "ATTACKER STATS:" << endl << attacker->getCurrentStats();
        cout << "DEFENDER STATS: " << endl << defender->getCurrentStats() << endl;
    }

    runAttacker(attacker, defender);

    if(!defender->isDead())
        runDefender(defender, attacker);
}
