#pragma once
#include "Cell.h"

/** @defgroup Mapping The Map group
 *  This group handles the map generation and objects
 *  @{
 */

/**
 *  Defines the Map to be used by MapManager and Astar
 */
class Map
{
private:
    /**
	 * the total width of the map.
	 */
    int width;
    /**
	 * the total height of the map.
	 */
    int height;

public:
    /**
	 * the cells that compose the map, as a two dimensional pointer array.
	 */
    Cell*** cells;

    /**
	 * Returns the map as a list of characters, based on each cell's string
     * @see Map()
	 * @return The overall calculated string
	 */
    std::string toString();

    /**
	 * Returns the coordinates of the given cell pointer on this map
     * @param cell the cell to find.
     * @param x pointer to store the x coordinate that is found, unaffected if returning false.
     * @param y pointer to store the y coordinate that is found, unaffected if returning false.
     * @see Map()
	 * @return false if the cell couldn't be found in the map, true otherwise
	 */
    bool findCoordinates(const Cell* cell, int* x, int* y);
    /**
	 * Cleans and re-starts the map object with new given dimensions. May optionally clear (or not) the map's cells too
     * @param newWidth new map width.
     * @param newHeight new map height.
     * @param cleanInternalCells wether the cells on the map will be cleared too or not. Set to true by default.
     * @see Map()
	 * @return false if the map couldn't be reset for some reason, true otherwise
	 */
    bool setupMemory(int newWidth, int newHeight, bool cleanInternalCells = true);

    /**
	 * Clears the cells of the map, leaving the width and height defined
     * @see setupMemory()
	 */
    void cleanCellsMemory();

    /**
	 * Initialises cells pointer array (but not the cells themselves), will cause memory leaks if it wasn't cleaned beforehand
     * @see cleanCellsMemory()
	 * @return false if the array couldn't be initialised for some reason, true otherwise
	 */
    bool initCellsArrayMemory();

    /**
	 * returns the map width
     * @see Map()
     * @see setupMemory()
	 * @return the map width
	 */
    int getWidth() const;
    /**
	 * returns the map height
     * @see Map()
     * @see setupMemory()
	 * @return the map height
	 */
    int getHeight() const;

    /**
	 * calls all of the internal update functions for each cell
	 */
    void update();

    /**
	 * The map constructor
	 * @param width the total width of the map to create.
	 * @param height the total height of the map to create.
	 */
    Map(int width, int height);

    /**
	 * Another map constructor, intended for submaps
	 */
    Map();


};

/** @} */
