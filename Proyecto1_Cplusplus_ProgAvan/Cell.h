#pragma once
#include <string>

class Object;
class Player;

class Cell
{
private:
	int x, y;
	float height;
	float movementDificulty;
	bool isOutside;
	bool wasTraversed;
	
	Object* object;
	Player* player;
public:
	Cell(int x, int y);

	void setHeight(float height);

	float getMovementDificulty();

	void update();

	std::string toString();

	Player* getPlayer();
	Object* getObject();

	bool setPlayer(Player* player);
	bool setObject(Object* object);

	void setOutside(bool isOutside);
	bool getOutside();

	void WasTraversed();

};

