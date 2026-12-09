#pragma once
#include "Object.h"
#include "Stats.h"


class Player;

class EquippableObject : public Object {
private:
	Stats passive_buffs;

public:
	EquippableObject();
	EquippableObject(const Stats& buff);
	EquippableObject(int id, string name, Player* player, const Stats& buff);
	~EquippableObject();
	Stats getPassiveBuffs();
	void setPassiveBuffs(const Stats& new_buff);
};
