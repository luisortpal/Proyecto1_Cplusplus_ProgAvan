#pragma once
#include "Object.h"
#include "Stats.h"


class Player;

/** @defgroup ObjectClasses Object classes
 *  This group holds all the types of objects
 *  @{
 */

/**
* Class that represents all the objects that gives the player a buff as long as they are holding them
*/
class EquippableObject : public Object {
private:
	/**
	 * Holds the stats that will be applied to the player that owns them.
	 */
	Stats passive_buffs;

public:
	EquippableObject();
	EquippableObject(const Stats& buff);
	EquippableObject(int id, string name, Player* player, const Stats& buff);
	~EquippableObject();

	/**
	 * Function to obtain the buffs that are applied to the player that holds the object.
	 * @return passive_buffs
	 */
	Stats getPassiveBuffs();

	/**
	 * Function to change the buffs that are applied to the player that holds the object.
	 * @param new_buff
	 */
	void setPassiveBuffs(const Stats& new_buff);
};

/** @} */