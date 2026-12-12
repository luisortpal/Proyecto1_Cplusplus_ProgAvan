#pragma once
#include "Object.h"
#include "Buff.h"


class Player;

/** @defgroup ObjectClasses Object classes
 *  This group holds all the types of objects
 *  @{
 */

/**
* Class that represents all the objects that the player need to consume to obtain a temporary buff
*/
class ConsumableObject : public Object {
private:
	/**
	 * Holds the stats that will be applied to the player that consumes them.
	 */
	Buff applied_buff;

public:
	ConsumableObject();
	ConsumableObject(const Buff& new_buff);
	ConsumableObject(int id, string name, Player* player, const Buff& buff);
	~ConsumableObject();

	/**
	 * Function to obtain the buffs that are applied to the player that consumes the object.
	 * @return applied_buffs
	 */
	Buff getBuff();
	
	/**
	 * Function to change the buffs that are applied to the player that consumes the object.
	 * @param new_buff
	 */
	void setBuff(const Buff& new_buff);
};

/** @} */