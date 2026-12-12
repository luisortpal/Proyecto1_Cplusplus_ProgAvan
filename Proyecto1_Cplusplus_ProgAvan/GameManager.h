#pragma once
#include "MapManager.h"
#include "Astar.h"
#include "Player.h"
#include "Object.h"
#include "CombatManager.h"

/** @defgroup GameManager Main handler of the game
 *  This class handles the game loop
 *  @{
 */

/**
 *  Defines the game manager to handle the start and update ticks of the game
 */
class GameManager
{
private:
    /**
	 * Private manager constructor, singleton instance
     * @see getInstance()
	 */
    GameManager();
    /**
	 * the singleton instance
	 */
    static GameManager* instance;
    /**
	 * the combat manager to use for combat between players
	 */
    CombatManager* combatManager;
    /**
	 * the map manager to use for map generation and handleing
	 */
    MapManager* mapManager;
    /**
	 * the a* pathing manager to use for player movement
	 */
    Astar* pathing;

    /**
	 * list of all players that were created for this game, dead or otherwise
	 */
    std::vector<Player*> players;
    /**
	 * list of all objects that were created for this game
	 */
    std::vector<Object*> objects;

    /**
	 * Clears the memory of the objects and players lists
     * @see startObjects()
     * @see startPlayers()
	 */
    void clearMemory();

    /**
	 * Generates and starts the objects vector list
     * @param totalObjects total ammount of objects to generate
	 */
    void startObjects(int totalObjects);

    /**
	 * Generates and starts the players vector list, will default to base class players
     * @param totalPlayers total ammount of players to generate
     * @param totalBarbarians out of the total ammount of players, the ammount that are barbarians
     * @param totalThiefs out of the total ammount of players, the ammount that are thiefs
     * @param playerInventorySize the inventory size players will have
     * @param playerBuffSize the maximum ammount of buffs players will have
	 */
    void startPlayers(int totalPlayers, int totalBarbarians, int totalThiefs, int playerInventorySize, int playerBuffSize);

    /**
	 * Attempts to place all players on the map, retrying 5 times for each player
	 * @return false if no player at all could be placed, true otherwise
	 */
    bool placePlayersonMap();

    /**
	 * Attempts to place all objects on the map, retrying 5 times for each object
	 * @return false if no object at all could be placed, true otherwise
	 */
    bool placeObjectsonMap();

    /**
	 * Handles the turn of the given player, moving and attacking based on the following logic:
     * First, the player finds the three most interesting points of interest that they can see
     * based on the vision range on the map. Then we find out which one is the closest and the
     * player attempts to move there. 
     * If no objects could be found then we target instead the weakest and closest player we could find,
     * starting combat if we reach their destination.
     * If no object or player is found the player traverses towards the center of the map.
     * @param player pointer to the player to handle
     * @see update()
	 * @return false if the player wasn't found on the map (it's dead), true otherwise
	 */
    bool handlePlayerTurn(Player* player);

    /**
	 * sorts a list of cells based on the values of their objects and players based on their stats.
     * Players will get their total stats in negative values while objects get positive values, giving
     * priority to objects at all times.
     * @param cells pointer to the original list of cells to short.
     * @see handlePlayerTurn()
	 * @return the sorted list of cells
	 */
    std::vector<Cell*> shortCellsByAttractiveness(std::vector<Cell*> cells);

    /**
	 * attempts to move the player withing a starting cell to the target cell, stopping in the middle
     * of the path if the player cannot reach that far due to their speed stat.
     * @param startCell pointer to the starting cell of the player.
     * @param targetCell pointer to the desired ending cell of the player.
     * @see handlePlayerTurn()
	 * @return true if the ending cell has a player and combat should start, false otherwise
	 */
    bool MovePlayerToCell(Cell* startCell, Cell* targetCell);

    /**
	 * gives a turn update to the game, based on the already started values
     * @see start()
     * @see handlePlayerTurn()
	 * @return the last player that is alive if there's only one, nullptr otherwise
	 */
    Player * update();


public:
    GameManager(const GameManager&) = delete;
    GameManager& operator=(const GameManager&) = delete;

    /**
	 * static function to get singleton instance. Will initialise singleton if not already initialised
     * @see GameManager()
	 * @return the singleton instance
	 */
    static GameManager* getInstance();

    /**
	 * starts the game with the values defined in the ConfigVars, setting up the players, objects and map
     * @see clearMemory()
     * @see startObjects()
     * @see startPlayers()
     * @see placePlayersonMap()
     * @see placeObjectsonMap()
	 * @return false if something failed and we couldn't start the game, true otherwise
	 */
    bool start();

    /**
	 * sets wether paths should be drawn when handleing player movement
     * @param shouldShowPaths wether the paths should be painted or not.
     * @see MovePlayerToCell()
	 */
    void UpdatePlayerPathVisibility(bool shouldShowPaths);

    /**
	 * draws the map on it's current state to the console
	 */
    void showMap();

    /**
	 * handles the complete game from its starting point to it's finish, pressing enter or esc while 
     * this function is running will make it handle a turn or cancel the game entirely, respectively
     * @see start()
     * @see update()
	 * @return pointer to the last player that is alive or nullptr if the game was canceled
	 */
    Player * handleGame();
};

/** @} */