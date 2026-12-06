#pragma once
#include <string>
class Cell
{
private:
	int x, y;
	float height;
	float movementDificulty;
	bool isOutside;

	//TODO: change to object pointer
	void* object;
	//TODO: change to player pointer
	void* player;
public:

	Cell(int x, int y);

	int getX();
	int getY();

	void setHeight(float height);

	float getMovementDificulty();

	void update();

	std::string toString();

	void* getPlayer();
	void* getObject();

	bool setPlayer(void* player);
	bool setObject(void* object);

	void setOutside(bool isOutside);
	bool getOutside();

};

