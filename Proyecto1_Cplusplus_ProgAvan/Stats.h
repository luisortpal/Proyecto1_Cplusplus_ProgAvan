#pragma once
#include <iostream>
using namespace std;

/** @defgroup StatsAndBuffs Statistics and Buffs
 *  This group holds all the structs for stats and buffs
 *  @{
 */

/**
* Holds all the statistics that are applied to a player 
*/
struct Stats {
	int life = 0; /**< How many life points will be added to a players max life */
	int armor = 0; /**< How many armor points will be added to the player. It mitigates damage */
	int strength = 1; /**< How much strength points will be added to the player. It indicates the ammount of damage the player will do on an attack */
	int speed = 1; /**< How many speed points will be added to the player. It indicates how far he will be able to go */
	int range_vision = 1; /**< How many range of vision points will be added to the player. It indicates how many cells will he able to consider when doing A_star */

	Stats() = default;

	Stats(int life, int armor, int strength, int speed, int range_vision)
		: life(life),
		armor(armor),
		strength(strength),
		speed(speed),
		range_vision(range_vision) 
	{}

	Stats(const Stats& other_stats)
		: life(other_stats.life),
		armor(other_stats.armor),
		strength(other_stats.strength),
		speed(other_stats.speed),
		range_vision(other_stats.range_vision)
	{}

	/**
	* @overload
	* @brief Allows to use the = operator with the struct without needing to through each value.
	* @param other_stats to copy to this one
	* @return this Stats with the updaated values.
	*/

	Stats& operator=(const Stats& other_stats) {
		if (this != &other_stats) { 
			life = other_stats.life;
			armor = other_stats.armor;
			strength = other_stats.strength;
			speed = other_stats.speed;
			range_vision = other_stats.range_vision;
		}
		return *this;
	}

	/**
	* @overload
	* @brief Allows to use the += operator with the struct without needing to through each value.
	* @param other_stats to add to this one
	* @return this with the updated values.
	*/

	Stats& operator+=(const Stats& other_stats) {
		life += other_stats.life;
		armor += other_stats.armor;
		strength += other_stats.strength;
		speed += other_stats.speed;
		range_vision += other_stats.range_vision;
		return *this;
	}

	/**
	* @overload
	* @brief Allows to use the + operator with the struct without needing to through each value.
	* @param other_stats to add to this one
	* @return this with the updated values.
	*/

	Stats operator+(const Stats& other_stats) const {
		Stats result(*this);
		result += other_stats;
		return result;
	}

	/**
	* @overload
	* @brief Allows to use the -= operator with the struct without needing to through each value.
	* @param other_stats to subtract from this one
	* @return this with the updated values.
	*/

	Stats& operator-=(const Stats& other_stats) {
		life -= other_stats.life;
		armor -= other_stats.armor;
		strength -= other_stats.strength;
		speed -= other_stats.speed;
		range_vision -= other_stats.range_vision;
		return *this;
	}

	/**
	* @overload
	* @brief Allows to use the - operator with the struct without needing to through each value.
	* @param other_stats to subtract from this one
	* @return this with the updated values.
	*/

	Stats operator-(const Stats& other_stats) const {
		Stats result(*this);
		result -= other_stats;
		return result;
	}

	/**
	* @overload
	* @brief Allows to use the == comparator with the struct without needing to through each value.
	* @param other_stats to compare to this one
	* @return this with the updated values.
	*/

	bool operator==(const Stats& other_stats) const {
		return life == other_stats.life &&
			armor == other_stats.armor &&
			strength == other_stats.strength &&
			speed == other_stats.speed &&
			range_vision == other_stats.range_vision;
	}

	/**
	* @overload
	* @brief Allows standarize the way the struct is printed through the terminal.
	* @param os stream through which the text will be sent
	* @param stats struct with the values that will be printed 
	* @return os the stream with the saved text.
	*/

	friend ostream& operator<<(std::ostream& os, const Stats& stats) {
		os  <<"[Life: " << stats.life
			<< ",\n Armor: " << stats.armor
			<< ",\n Strength: " << stats.strength
			<< ",\n Speed: " << stats.speed
			<< ",\n Range Vision: " << stats.range_vision << "]\n";
		return os;
	}

};

/** @} */