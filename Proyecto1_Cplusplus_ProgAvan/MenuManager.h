#pragma once
#include <iostream>
#include "Player.h"
#include "ConfigVars.h"
using namespace std;

/** @defgroup MenuManager Menu Manager
 *  This group holds the menu manager
 *  @{
 */


/**
* Class that handles all the menus needed for the game
*/
class MenuManager
{
private:
	/**
	 * Contains the menu needed to select what to configure in the game.
	 */
	void ConfigMenu();

	/**
	 * Contains the menu needed to change the values related to the map generation.
	 */
	void MapMenu();

	/**
	 * Contains the menu needed to change the values related to the player and object spawning.
	 */
	void SpawnMenu();

	/**
	 * Contains the menu needed to change the values related to the player.
	 */
	void PlayerMenu();

	/**
	 * Contains the menu needed to choose which information is shown when playing the game.
	 */
	void InfoMenu();

public:

	/**
	 * Contains the menu shown at the beginning of the game. It allows you to start a game, exit or enter the game configuration menu
	 */
	bool StartMenu();

	/**
	 * It prints the winner of the game
	 * @param winner player whose id and name will be printed
	 */
	void EndMenu(Player* winner);
};

/** @} */