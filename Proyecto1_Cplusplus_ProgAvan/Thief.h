#pragma once
#include <cstdlib>
#include <iostream>
#include "Player.h"
#include "ConfigVars.h"

class Thief : public Player
{
public:
	Thief();
	Thief(int id, string name, int max_life, const Stats& base_stats, int max_buff_array_size, int max_equipment_array_size);
	Thief(int id, const Thief& other);
	~Thief() override = default;

	bool useSkill(Player* target = nullptr) override;
};

