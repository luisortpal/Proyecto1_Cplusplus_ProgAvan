#pragma once
#include <cstdlib>
#include <iostream>
#include "Player.h"
#include "ConfigVars.h"

/** @defgroup PlayerClasses Player classes
 *  This group holds all the player classes
 *  @{
 */

/**
 *  Defines the specific functions of the player class thief
 */
class Thief : public Player
{
public:
	Thief();
	Thief(int id, string name, int max_life, const Stats& base_stats, int max_buff_array_size, int max_equipment_array_size);
	Thief(int id, const Thief& other);
	~Thief() override = default;

	/**
	 * Function that makes the thief steal an object from .
	 * @param target is the player who is going to get robbed.
	 * @return whether the theft was succesfull or not.
	 */
	bool useSkill(Player* target = nullptr) override;
};

/** @} */