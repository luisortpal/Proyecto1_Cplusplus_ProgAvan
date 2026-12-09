#include "ConsumableObject.h"

ConsumableObject::ConsumableObject() : Object(), applied_buff() {}

ConsumableObject::ConsumableObject(const Buff& new_buff) : Object(), applied_buff(new_buff){}

ConsumableObject::ConsumableObject(int id, string name, Player* player, const Buff& new_buff) : Object(id, name, player), applied_buff(new_buff) {}

ConsumableObject::~ConsumableObject()
{
}

Buff ConsumableObject::getBuff()
{
	return applied_buff;
}

void ConsumableObject::setBuff(const Buff& new_buff)
{
	applied_buff = new_buff;
}
