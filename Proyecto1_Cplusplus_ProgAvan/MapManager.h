#pragma once
#include "Cell.h"
#include "MapNoise.h"
#include "Map.h"

class Object;
class Player;

/** @defgroup Mapping The Map group
 *  This group handles the map generation and objects
 *  @{
 */

/**
 *  Defines the Managed for the main Map of the game
 */
class MapManager
{
private:
    /**
	 * Private manager constructor, singleton instance
     * @see getInstance()
	 */
    MapManager();
    /**
	 * the singleton instance
	 */
    static MapManager* instance;
    /**
	 * the noise generator to use for terrain generation
	 */
    MapNoise* noiseGenerator;

    /**
	 * the actual map object for the main game
	 */
    Map* baseMap;

    /**
	 * the current border radious, updated each turn
	 */
    int borderRadious;

    /**
	 * Copies the cells from one map to another, intended for submap creation for Astar
     * @param mapA pointer to the original map.
     * @param mapB pointer to the map that will be copied into, memory and size parameters should be initialised already.
     * @param mapAx x coordinate from where to start copying from the original map.
     * @param mapAy y coordinate from where to start copying from the original map.
     * @see getSubMap()
	 * @return false if the maps couldn't be copied, true otherwise
	 */
    bool copyMapCellPointers(const Map* mapA, Map* mapB, int mapAx, int mapAy);

    /**
	 * starts all the cell objects and generates their heights inside of the given map
     * @param map pointer to the map to initialise.
     * @see MapManager()
	 * @return false if the map couldn't be initialised, true otherwise
	 */
    bool startMap(Map* map);
    
public:
    MapManager(const MapManager&) = delete;
    MapManager& operator=(const MapManager&) = delete;

    /**
	 * static function to get singleton instance. Will initialise singleton if not already initialised
     * @see MapManager()
	 * @return the singleton instance
	 */
    static MapManager* getInstance();

    /**
     * Initialises the game, setting up the map and the cells
     *
     * @param width The width of the map.
     * @param height The height of the map.
     * @see update()
     * @return false if it couldn't initialise the game, true otherwise
     */
    bool start(int width, int height);

    /**
     * Handles each tick for the map, updating each cell and the map border
     * @see start()
     */
    void update();

    /**
     * Returns the game map as a string to be displayed
     *
     * @return the map string
     */
    std::string toString();

    /**
     * gets a submap to be used for astar or other purposes
     *
     * @param cornerA the first corner of the submap based on the game map
     * @param cornerB the second corner of the submap based on the game map
     * @param map the pointer to the submap to be returned. Will be memory wiped and reinitialised
     * @param padding the ammount of cells to add as padding around the corners
     * @return false if it couldn't get the submap, true otherwise
     */
    bool getSubMap(const Cell * cornerA, const Cell * cornerB, Map * map, int padding);

    /**
     * gets the cell of the game map based on an object
     *
     * @param object pointer to the object to use for the search
     * @return the pointer to the cell that contains that object, nullptr otherwise
     */
    Cell * findCellbyObject(const Object * object);
    /**
     * gets the cell of the game map based on a player
     *
     * @param player pointer to the player to use for the search
     * @return the pointer to the cell that contains that player, nullptr otherwise
     */
    Cell * findCellbyPlayer(const Player * player);
    /**
     * gets the cell of the game map based on its coordinates
     *
     * @param x the x coordinate of the cell
     * @param y the y coordinate of the cell
     * @return the pointer to the cell that contains that is on that coordinate, nullptr otherwise
     */
    Cell * getCellByIndex(int x, int y);
    /**
     * gets a random cell of the game map 
     *
     * @return the pointer to the randomly selected cell
     */
    Cell * getRandomCell();
    /**
     * gets a nearby cell to the given cell that doesn't have a player on it
     *
     * @param cell the original cell to search nearby for
     * @return the pointer to the first nearby cell that is free, nullptr if it can't find it in a 3x3 radius
     */
    Cell * getPlayerFreeCellNearby(Cell * cell);
    /**
     * gets the cell closest to the map center
     *
     * @return the pointer to the cell closest to the map center
     */
    Cell * getMapCenter();

    /**
     * returns a list of cell pointers with object or players on them near another cell
     *
     * @param center the original cell to search nearby for
     * @param radius the radius to search around for
     * @return the list of pointers to the cells with objects or players in them, will be empty if none are found
     */
    std::vector<Cell *> getPOIinRadius(Cell* center, int radius);

    /**
     * returns a list of cell pointers with object or players on them near a given coordinate
     *
     * @param x the x coordinate to use as a center for the search
     * @param y the y coordinate to use as a center for the search
     * @param radius the radius to search around for
     * @return the list of pointers to the cells with objects or players in them, will be empty if none are found
     */
    std::vector<Cell *> getPOIinRadius(int x, int y, int radius);

    /**
     * places the given object and/or player on a random cell of the map that is free
     *
     * @param object the pointer to the object to be placed on the map
     * @param player the pointer to the player to be placed on the map
     * @return returns a bit mask -> 00 = no success - 01 = object success - 10 = player success - 11 = both success
     */
    int placeOnRandomCell(Object * object, Player * player);
};

/** @} */