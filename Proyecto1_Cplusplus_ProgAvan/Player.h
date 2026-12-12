#pragma once
#include <vector> 
#include <string> 
#include <algorithm>
#include "Object.h"
#include "EquippableObject.h"
#include "ConsumableObject.h"
#include "Stats.h"
#include "Buff.h"
using namespace std;

class Object;

/** @defgroup PlayerClasses Player classes
 *  This group holds all the player classes
 *  @{
 */

/**
 *  Defines the specific functions of the player class 
 */
class Player
{
private:
	/**
	 * Holds the player id.
	 */
	int id;

	/**
	 * Holds the player name.
	 */
	string name;

	/**
	 * Holds the player current life points.
	 */
	int current_life;

	/**
	 * Holds the player max life points.
	 */
	int max_life;

	/**
	 * Holds the player base stats.
	 */
	Stats base_stats;

	/**
	 * Holds the player active buffs.
	 */
	vector<Buff> current_buffs;

	/**
	 * Holds the objects that the player is carrying.
	 */
	vector<Object*> equipment; 

	/**
	 * Holds the max ammount of concurrent buffs the player is allowed to have.
	 */
	int max_buff_array_size;
	
	/**
	 * Holds the max ammount of objects the player is allowed to carry.
	 */
	int max_equipment_array_size;

	/**
	 * Function to make sure that current_life is within its allowed limits [0,max_life].
	 */
	void clampCurrentLife();

	/**
	 * Removes an object from equipment at the given position.
	 * @param it holds the object position that will be removed
	 */
	void removeObjectAt(vector<Object*>::iterator it);

	/**
	 * Checks whether an object can be added to the equipment.
	 * @return whether it can or cant be added.
	 */
	bool canAddObject();

	/**
	 * Checks whether an buff can be added to current_buffs.
	 * @return whether it can or cant be added
	 */
	bool canAddBuff();

public:
	Player();
	Player(int id, string name, int max_life, const Stats& base_stats, int max_buff_array_size, int max_equipment_array_size);
	Player(int id, const Player& other);
	virtual ~Player();

	/**
	 * Used for getting the player id.
	 * @return id
	 */
	int getId();

	/**
	 * Used for getting the player name.
	 * @return name
	 */
	string getName();

	/**
	 * Used for getting the player max life without the buffs being applied.
	 * @return max_life
	 */
	int getBaseMaxLife();

	/**
	 * Used for getting the player max life with the buffs applied.
	 * @return max_life with the added life parameter froma all the current active buffs and all the equipment
	 */
	int getMaxLife();

	/**
	 * Used for getting the player current life points.
	 * @return current_life 
	 */
	int getCurrentLife();
	
	/**
	 * Used for getting the player base stats.
	 * @return base_stats
	 */
	Stats getBaseStats();

	/**
	 * Used for getting the player current active buffs vector.
	 * @return current_buffs
	 */
	vector<Buff> getCurrentBuffs();

	/**
	 * Used for getting the player equipment vector.
	 * @return equipment
	 */
	vector<Object*> getEquipment();

	/**
	 * Used for getting the player current stats.
	 * @return the sum of base_stats, all the stats from the EquippableObjects in equipment and all the active buffs
	 */
	Stats getCurrentStats();

	/**
	 * Used for damaging the player.
	 * @param damage_points ammount of life points to take from current_life
	 */
	void damagePlayer(int damage_points);

	/**
	 * Used for healing the player.
	 * @param heal_points ammount of life points to add to current_life
	 */
	void healPlayer(int heal_points);

	/**
	 * Checks whether the player is dead or not.
	 * @return Whether current_life is equal to 0 or not
	 */
	bool isDead();

	/**
	 * Adds the given object to the player equipment.
	 * @param obj pointer to the object to be added.
	 * @return Whether the object was added succesfully to the player equipment or not.
	 */
	bool addObject(Object *obj);

	/**
	 * Removes the given object from equipment destroying the object in the process.
	 * @param obj pointer to the object to be removed.
	 * @return Whether the object was removed succesfully or not.
	 */
	bool removeObject(Object *obj);

	/**
	 * Removes the given object from equipment without destroying the object.
	 * @param obj pointer to the object to be removed.
	 * @return Whether the object was removed succesfully or not.
	 */
	bool loseObject(Object* obj);

	/**
	 * Adds the given buff to the current_buffs vector.
	 * @param new_buff buff to be added.
	 * @return Whether the buff was added succesfully or not.
	 */
	bool addBuff(Buff new_buff);

	/**
	 * Adds the buff from a consumable object to the current_buffs vector removing the object in the process.
	 * @see removeObject(Object *obj)
	 * @param obj consumable object from whom to take the buff.
	 * @return Whether the buff was added succesfully or not.
	 */
	bool addBuffFromConsumableObject(Object* obj);
	
	/**
	 * Goes throug all the current_buffs vector and counts down each of their counter. When a counter reaches 0 the buff gets removed from current_buffs.
	 */
	virtual void manageBuffs();

	/**
	 * This class does nothing. It exist so that the classes that inherit player can implement their own skill.
	 * @return false.
	 */
	virtual bool useSkill(Player* target = nullptr);
};

/** @} */