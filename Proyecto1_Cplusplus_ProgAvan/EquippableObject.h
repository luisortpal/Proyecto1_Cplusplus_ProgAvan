#pragma once
#include "Object.h"
#include "Stats.h"


class Player;

class EquippableObject : public Object {
private:
	Stats passive_buffs;

public:
	EquippableObject();
	EquippableObject(Stats buff_ptr);
	EquippableObject(int id, string name, Player* player, Stats buff);
	~EquippableObject();
	Stats getPassiveBuffs();
	void setPassiveBuffs(Stats new_buff);
};
