#pragma once
#include "Object.h"
#include "Buff.h"


class Player;

class ConsumableObject : public Object {
private:
	Buff applied_buff;

public:
	ConsumableObject();
	ConsumableObject(const Buff& new_buff);
	ConsumableObject(int id, string name, Player* player, const Buff& buff);
	~ConsumableObject();
	Buff getBuff();
	void setBuff(const Buff& new_buff);
};