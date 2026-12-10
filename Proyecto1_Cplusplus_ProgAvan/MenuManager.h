#pragma once
#include <iostream>
#include "Player.h"
#include "ConfigVars.h"
using namespace std;

class MenuManager
{
private:
	void ConfigMenu();
	void MapMenu();
	void SpawnMenu();
	void PlayerMenu();
	void InfoMenu();
public:
	bool StartMenu();
	bool EndMenu(Player* winner);
};

