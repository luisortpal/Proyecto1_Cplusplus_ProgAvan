#pragma once
#include <cstdlib>
#include "Player.h"
#include "Object.h"
#include "ConfigVars.h"

/** @defgroup CombatManager Combat Manager
 *  This group holds the combat manager
 *  @{
 */

/**
* Class that handles all the combat logic of the game and the combat logs
*/
class CombatManager
{
private:
	
	/**
	 * Calculates the ammount of damage that the attacker does to the defender. 
	 * @param attacker_stats strength is taken to determine the damage points.
	 * @param attacker_stats armor is taken to determine damage mitigation.
	 * @return the calculated damage.
	 */
	int calculateDamage(Stats attacker_stats, Stats defender_stats);

	/**
	 * Calls the function needed to calculate the damage and applies it to the player.
	 * @param attacker player who hits
	 * @param defender player who is being hit
	 */
	void Attack(Player* attacker, Player* defender);

	/**
	 * Calculates whether the player was successful running away.
	 * @param player TODO: Ideally the chance of running away is influenced by player speed but is not currently implemented. 
	 * @return Whether the attempt was successful
	 */
	bool RunAway(Player* player);

	/**
	 * Manages when a player decides to use a consumable object on its equipment.
	 * @param player that will consume object.
	 * @return Whether the attempt was successful
	 */
	bool UseConsumableObject(Player* player);

	/**
	 * Manages when a player decides to use its skill.
	 * @param player that will use skill.
	 * @param defender that will be affected by the skill if it applies.
	 * @return Whether the attempt was successful
	 */
	bool UseSkill(Player* player, Player* defender);

	/**
	 * Manages which decision the attacker will select.
	 * @param player attacker.
	 * @param defender defender.
	 */
	void runAttacker(Player* player, Player* defender);

	/**
	 * Manages which decision the defender will select.
	 * @param player defender.
	 * @param attacker attacker.
	 */
	void runDefender(Player* player, Player* attacker);

public:

	/**
	 * Manages which player turn goes first and whether they can take their combat turn.
	 * @param attacker player who initiates combat.
	 * @param defender player who is attacked.
	 */
	void RunCombat(Player* attacker, Player* defender);
};

/** @} */