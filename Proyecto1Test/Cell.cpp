#include "Cell.h"
#include <Windows.h>
#include "MapUtils.h"

Cell::Cell(int x, int y)
{
	this->x = x;
	this->y = y;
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
		returnValue = ANSI_COLOR_CODE(CONSOLE_FRONT_RED, CONSOLE_BACK_BRIGHT_BLUE) "A";
	}
	else if (object != nullptr) {

		returnValue = ANSI_COLOR_CODE(CONSOLE_FRONT_GREEN, CONSOLE_BACK_YELLOW) "o";
	}
	else if (height > 0.75f) {
		returnValue = "█";
	}
	else if (height > 0.25f) {
		returnValue = "▓";
	}
	else if (height > -0.25f) {
		returnValue = ANSI_COLOR_CODE(CONSOLE_FRONT_GREEN, CONSOLE_BACK_BLACK) "▒";
	}
	else if (height > -0.75f) {
		returnValue = ANSI_COLOR_CODE(CONSOLE_FRONT_GREEN, CONSOLE_BACK_BLUE) "░";
	}
	else {
		returnValue = ANSI_COLOR_CODE(CONSOLE_FRONT_BRIGHT_BLUE, CONSOLE_BACK_BLUE) " ";
	}
	returnValue.append(CONSOLE_RESET_COLOR);

	return returnValue;
}

void* Cell::getPlayer()
{
	return player;
}

void* Cell::getObject()
{
	return object;
}

bool Cell::setPlayer(void* player)
{
	bool returnValue = false;

	if (this->player == nullptr) {
		this->player == player;
		returnValue = true;
	}

	return returnValue;
}

bool Cell::setObject(void* object)
{
	bool returnValue = false;

	if (this->object == nullptr) {
		this->object == object;
		returnValue = true;
	}

	return returnValue;
}
