#pragma once
#include "Stats.h"

/** @defgroup StatsAndBuffs Statistics and Buffs
 *  This group holds all the structs for stats and buffs
 *  @{
 */

/**
* Struct that represents temporary buffs
*/
struct Buff {
	Stats modifier; /**< Stats to be added when the buff is applied */
	int active_turns_left = 0; /**< Holds the ammount of turns left for the buff to be active */

	Buff() = default;

	Buff(const Stats& modifier, int active_turns_left) : modifier(modifier), active_turns_left(active_turns_left) {}
	Buff(const Buff& other_buff) : modifier(other_buff.modifier), active_turns_left(other_buff.active_turns_left) {}
};

/** @} */