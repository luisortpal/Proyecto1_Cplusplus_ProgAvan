#pragma once
#include <string>

class Object;
class Player;

/** @defgroup Mapping The Map group
 *  This group handles the map generation and objects
 *  @{
 */

/**
 *  Defines the cells to be used on the Map
 */
class Cell
{
private:
	/**
	 * x and y coordinates of the cell.
	 */
	int x, y;
	/**
	 * height of the cell.
	 */
	float height;
	/**
	 * movement cost for players of the cell.
	 */
	float movementDificulty;
	/**
	 * wether the cell is outside or inside the map border.
	 */
	bool isOutside;
	/**
	 * wether the cell was traversed this turn or not.
	 */
	bool wasTraversed;
	
	/**
	 * the object that is asigned to this cell or nullptr.
	 */
	Object* object;
	/**
	 * the player that is asigned to this cell or nullptr.
	 */
	Player* player;
public:
	/**
	 * The cell constructor
	 * @param x the position on the x axis of this cell on the map.
	 * @param y the position on the y axis of this cell on the map.
	 */
	Cell(int x, int y);

	/**
	 * Sets the height of the cell for movement dificulty and display.
	 * @param height the height of the cell, given as a float.
	 * @see Cell()
	 * @see getMovementDificulty()
	 * @see toString()
	 */
	void setHeight(float height);

	/**
	 * Sets the height of the cell for movement dificulty and display.
	 * @see setHeight()
	 * @see setOutside()
	 * @see getOutside()
	 * @return The calculated movement dificulty based on height and wether the cell is outside of border
	 */
	float getMovementDificulty();

	/**
	 * Updates the cell's movement dificulty and resets the traversed state
	 * @see getMovementDificulty()
	 * @see setOutside()
	 * @see getOutside()
	 */
	void update();

	/**
	 * Returns the cell as a colored character, based on player, object, height, wether it's outside or inside and wether it was traversed
	 * @see getMovementDificulty()
	 * @see setOutside()
	 * @see getOutside()
	 * @see getPlayer()
	 * @see getObject()
	 * @return The calculated string
	 */
	std::string toString();

	/**
	 * Returns the pointer to the player asigned to this cell.
	 * @see setPlayer()
	 * @return The pointer to the player or nullptr
	 */
	Player* getPlayer();
	/**
	 * Returns the pointer to the object asigned to this cell.
	 * @see setObject()
	 * @return The pointer to the object or nullptr
	 */
	Object* getObject();

	/**
	 * Sets the pointer to the player to be asigned to this cell. Won't overwrite players with anything else than nullptr
	 * @param player the player pointer to store in the cell.
	 * @see getPlayer()
	 * @return true when it was successfull, false when it fails
	 */
	bool setPlayer(Player* player);
	/**
	 * Sets the pointer to the object to be asigned to this cell. Won't overwrite objects with anything else than nullptr
	 * @param object the object pointer to store in the cell.
	 * @see getObject()
	 * @return true when it was successfull, false when it fails
	 */
	bool setObject(Object* object);

	/**
	 * Sets the state of wether this cell is outside or inside the map
	 * @param isOutside the state to update the outsideness of this cell to.
	 * @see getOutside()
	 */
	void setOutside(bool isOutside);
	/**
	 * returns the state of wether this cell is outside or inside the map
	 * @see setOutside()
	 * @return true when it is outside, false when it is inside
	 */
	bool getOutside();

	/**
	 * Sets wether this cell was traverse this turned, cleaned each update
	 * @see update()
	 */
	void WasTraversed();

};

/** @} */