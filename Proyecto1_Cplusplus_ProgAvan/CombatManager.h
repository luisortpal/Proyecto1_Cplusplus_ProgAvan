#pragma once
#include <cstdlib>
#include "Player.h"
#include "Object.h"
#include "ConfigVars.h"

class CombatManager
{
private:
	int calculateDamage(Stats attacker_stats, Stats defender_stats);
	void Attack(Player* attacker, Player* defender);
	bool RunAway(Player* player);
	bool UseConsumableObject(Player* player);
	bool UseSkill(Player* player, Player* defender);
	void runAttacker(Player* player, Player* defender);
	void runDefender(Player* player, Player* attacker);
public:
	void RunCombat(Player* attacker, Player* defender);
};

