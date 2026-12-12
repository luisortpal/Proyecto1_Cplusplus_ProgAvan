#pragma once
#include <string> 


using namespace std;

class Player;

/** @defgroup ObjectClasses Object classes
 *  This group holds all the types of objects
 *  @{
 */

/**
* Abstract class that contains the common functions and attributes from all the Objects
*/
class Object
{
private:

	/**
	 * Holds the object id.
	 */
	int id;
	
	/**
	 * Holds the object name.
	 */
	string name;

	/**
	 * Pointer that holds the player who owns the object.
	 */
	Player* who_owns_me = nullptr;

protected:
	
	/**
	 * Gives the object a new owner.
	 * @param player who is going to be the new owner
	 */
	void setOwner(Player* player);
	friend class Player;

public: 
	Object();
	Object(int id, string name, Player* player);
	virtual ~Object();

	/**
	 * Function to obtain the object name.
	 * @return name 
	 */
	string getName();

	/**
	 * Function to obtain the object owner.
	 * @return who_owns_me
	 */
	Player* getOwner();
};

/** @} */