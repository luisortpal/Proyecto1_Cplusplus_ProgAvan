#pragma once

/** @defgroup ConfigVars Configurable Variables
 *  This group holds the ConfigVars namespace
 *  @{
 */

/**
 * Holds all the configurable variables of the game.
 */

namespace ConfigVars {
	extern int map_width; /**< Holds the width with wich the map will be created */
	extern int map_height; /**< Holds height with wich the map will be created */
	extern int num_players; /**< Holds the number of players that will be spawned at the beginning of the game */
	extern int num_barbarians; /**< Holds how many of the spawned players will be barbarians */
	extern int num_thiefs; /**< Holds how many of the spawned players will be thiefs */
	extern int num_objects; /**< Holds the number of objects that will be spawned at the beginning of the game */
	extern int max_equipment_size; /**< Holds the maximum ammount of objects that players are allowed to have on their equipment */
	extern int max_buff_size; /**< Holds the maximum ammount of buffs that players are allowed to have active at the same time*/
	extern bool shouldShowPaths; /**< Holds whether the paths taken between by players each turn should be shown */
	extern bool showCombatLogs; /**< Holds whether the combat log should be printed */
}

/** @} */