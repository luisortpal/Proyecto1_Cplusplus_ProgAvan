#pragma once
#include <iostream>
#include "Player.h"
#include "ConfigVars.h"


/** @defgroup PlayerClasses Player classes
 *  This group holds all the player classes
 *  @{
 */


/**
 *  Defines the specific functions of the player class barbarian
 */
class Barbarian : public Player
{
private:
	/**
	 * Holds the buff that will be applied when the barbarian rages.
	 */
	Buff rage_buff;            
	
	/**
	 * Holds how many turns does the rage buff have left.
	 */
	int rage_active_turns_left;

public:
	Barbarian();
	Barbarian(int id, string name, int max_life, const Stats& base_stats, int max_buff_array_size, int max_equipment_array_size, const Buff& rage_buff);
	Barbarian(int id, const Barbarian& other);
	~Barbarian() override = default;

	/**
	 * Function to check whether the barbarian is raging or not.
	 * @return whether the buff can be added or not.
	 */
	bool isSkillActive();

	/**
	 * Function that makes the barbarian rage.
	 * @param target is a vestige of the Player class. Not needed for the function to be used
	 * @return whether the buff was added or not.
	 */
	bool useSkill(Player* target = nullptr) override;

	/**
	 * It ticks down the counter for each buff. When the buff counter reaches 0 it removes the buff
	 * @see Player::manageBuffs()
	 */
	void manageBuffs() override;
};

/** @} */