#pragma once
#include <iostream>
#include "Player.h"
#include "ConfigVars.h"

class Barbarian : public Player
{
private:
	Buff rage_buff;               
	int rage_active_turns_left;

public:
	Barbarian();
	Barbarian(int id, string name, int max_life, const Stats& base_stats, int max_buff_array_size, int max_equipment_array_size, const Buff& rage_buff);
	Barbarian(int id, const Barbarian& other);
	~Barbarian() override = default;

	bool isSkillActive();
	bool useSkill(Player* target = nullptr) override;
	void manageBuffs() override;
};

