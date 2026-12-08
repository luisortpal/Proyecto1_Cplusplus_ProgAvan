#pragma once
#include "Object.h"
#include "Buff.h"


class Player;

class ConsumableObject : public Object {
private:
	Buff* applied_buff;

public:
	ConsumableObject();
	ConsumableObject(Buff* buff);
	ConsumableObject(int id, string name, Player* player, Buff* buff);
	~ConsumableObject();
	Buff* getBuffPointer();
	void setBuffPointer(Buff* new_buff);
};