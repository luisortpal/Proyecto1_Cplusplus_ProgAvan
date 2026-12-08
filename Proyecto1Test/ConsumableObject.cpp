#include "ConsumableObject.h"

ConsumableObject::ConsumableObject() : Object(), applied_buff(nullptr) {}

ConsumableObject::ConsumableObject(Buff* buff_ptr) : Object(), applied_buff(buff_ptr){}

ConsumableObject::ConsumableObject(int id, string name, Player* player, Buff* buff) : Object(id, name, player), applied_buff(buff) {}

ConsumableObject::~ConsumableObject()
{
	delete applied_buff;
	applied_buff = nullptr;
}

Buff* ConsumableObject::getBuffPointer()
{
	return applied_buff;
}

void ConsumableObject::setBuffPointer(Buff* new_buff)
{
	if (applied_buff != new_buff) {
		delete applied_buff;
		applied_buff = new_buff;
	}
}
