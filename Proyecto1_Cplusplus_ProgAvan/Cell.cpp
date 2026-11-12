#include "Cell.h"

Cell::Cell()
{
	height = 0;
	movementDificulty = 0;
	object = nullptr;
	player = nullptr;
}

void Cell::setHeight(float height)
{
	this->height = height;
}

float Cell::getMovementDificulty()
{
	return movementDificulty;
}

void Cell::update()
{
	movementDificulty = height;
}

std::string Cell::toString()
{
	std::string returnValue;
	if (player != nullptr) {
		returnValue = "A";
	}
	else if (object != nullptr) {
		returnValue = "o";
	}
	else if (height > 0.75f) {
		returnValue = "█";
	}
	else if (height > 0.25f) {
		returnValue = "▓";
	}
	else if (height > -0.25f) {
		returnValue = "▒";
	}
	else if (height > -0.75f) {
		returnValue = "░";
	}
	else {
		returnValue = "·";
	}
	return returnValue;
}
