#pragma once
#include "Map.h"

/** @defgroup Pathing The pathing logic
 *  This class handles the pathing logic of the game
 *  @{
 */

/**
 *  Defines the A* pathing logic for moving between Cell objects on a Map
 */
class Astar
{
private:
    /**
	 * wether we should update each cell that the path travels through
	 * @see setPaint()
	 */
	bool shouldPaintPath;
	/**
	 * heuristic value for cell cost calculatitons
	 * @param startX the starting cell x coordinate
     * @param starty the starting cell y coordinate
     * @param endX the ending cell x coordinate
	 * @param endY the ending cell y coordinate
     * @see calculateCostfromAtoB()
	 * @see traversefromAtoB()
	 */
	float heuristic(int startX, int startY, int endX, int endY);

	/**
	 * the directions in the x axis our agents can travel to
	 * @see calculateCostfromAtoB()
	 * @see traversefromAtoB()
	 */
	const int dx[4] = { 0, 0, -1, 1 };
	/**
	 * the directions in the y axis our agents can travel to
	 * @see calculateCostfromAtoB()
	 * @see traversefromAtoB()
	 */
	const int dy[4] = { -1, 1, 0, 0 };
	
public:
	/**
	 * calculate the cost of traveling from one cell to another
	 * @param map the Map (or submap) to be used for calculations as a pointer
	 * @param cellA the starting cell on the map as a pointer
	 * @param cellA the ending cell on the map as a pointer
	 * @see heuristic()
	 * @return the cost calculated as a float value
	 */
	float calculateCostfromAtoB(Map* map, Cell* cellA, Cell* cellB);
	/**
	 * traverse from a starting cell to the end up until we run out of cost value
	 * @param map the Map (or submap) to be used for calculations as a pointer
	 * @param cellA the starting cell on the map as a pointer
	 * @param cellA the ending cell on the map as a pointer
	 * @param movementValue the total cost we can afford when moving
	 * @see heuristic()
	 * @return the pointer to the ending cell we can traverse through our path with the movement cost we have 
	 */
	Cell* traversefromAtoB(Map* map, Cell* cellA, Cell* cellB, float movementValue);

	/**
	 * The Astar constructor, no special values
	 */
	Astar();
	/**
	 * The Astar destructor
	 */
	~Astar();

	/**
	 * set the Astar object to paint each Cell that a path goes through
	 * @param shouldPaint wether the path will be painted when we use the traverse function
	 * @see traversefromAtoB()
	 */
	void setPaint(bool shouldPaint);
};

/** @} */