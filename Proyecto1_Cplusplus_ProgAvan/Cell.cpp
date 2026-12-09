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
	isOutside = false;
	debug = 0;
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
	debug = 0;
	movementDificulty = abs(height) + 1;
	if(isOutside){
		movementDificulty += 1;
	}
}

std::string Cell::toString()
{	
	std::string returnValue = "";
	std::string color;
	std::string character;
	if (player != nullptr) {
		color = ANSI_COLOR_CODE(CONSOLE_FRONT_RED, CONSOLE_BACK_BRIGHT_BLUE);
		character = "A";
	}
	else if (object != nullptr) {
		color = ANSI_COLOR_CODE(CONSOLE_FRONT_GREEN, CONSOLE_BACK_YELLOW);
		character = "o";
	}
	else if (height > 0.75f) {
		color = ANSI_COLOR_CODE(CONSOLE_FRONT_WHITE, CONSOLE_BACK_BLACK);
		character = "█";
	}
	else if (height > 0.25f) {
		color = ANSI_COLOR_CODE(CONSOLE_FRONT_WHITE, CONSOLE_BACK_BLACK);
		character = "▓";
	}
	else if (height > -0.25f) {
		color = ANSI_COLOR_CODE(CONSOLE_FRONT_GREEN, CONSOLE_BACK_BLACK);
		character = "▒";
	}
	else if (height > -0.75f) {
		color = ANSI_COLOR_CODE(CONSOLE_FRONT_GREEN, CONSOLE_BACK_BLUE);
		character = "░";
	}
	else {
		color = ANSI_COLOR_CODE(CONSOLE_FRONT_BRIGHT_BLUE, CONSOLE_BACK_BLUE);
		character = " ";
	}
	if(this->getOutside()){
		color = ANSI_COLOR_CODE(CONSOLE_FRONT_MAGENTA, CONSOLE_BACK_BLACK);
	}

	if (this->debug == 1) {
		color = ANSI_COLOR_CODE(CONSOLE_FRONT_BRIGHT_YELLOW, CONSOLE_BACK_BLACK);
	}
	if (this->debug == 2) {
		color = ANSI_COLOR_CODE(CONSOLE_FRONT_RED, CONSOLE_BACK_BLACK);
	}

	returnValue.append(color);
	returnValue.append(character);
	returnValue.append(CONSOLE_RESET_COLOR);

	return returnValue;
}

Player* Cell::getPlayer()
{
	return player;
}

Object* Cell::getObject()
{
	return object;
}

bool Cell::setPlayer(Player* player)
{
	bool returnValue = false;

	if (this->player == nullptr || player == nullptr) {
		this->player = player;
		returnValue = true;
	}

	return returnValue;
}

bool Cell::setObject(Object* object)
{
	bool returnValue = false;

	if (this->object == nullptr || object == nullptr) {
		this->object = object;
		returnValue = true;
	}

	return returnValue;
}

void Cell::setOutside(bool isOutside){
	this->isOutside = isOutside;
}

bool Cell::getOutside(){
	return this->isOutside;
}