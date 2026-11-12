#pragma once
#include <string>
class Cell
{
private:
	float height;
	float movementDificulty;
	//TODO: change to object pointer
	void* object;
	//TODO: change to player pointer
	void* player;
public:

	Cell();

	void setHeight(float height);

	float getMovementDificulty();

	void update();

	std::string toString();

};

