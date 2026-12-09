#include "EquippableObject.h"

EquippableObject::EquippableObject() : Object(), passive_buffs(){}

EquippableObject::EquippableObject(const Stats& buff) : Object(), passive_buffs(buff) {}

EquippableObject::EquippableObject(int id, string name, Player* player, const Stats& buff) : Object(id, name, player), passive_buffs(buff){}

EquippableObject::~EquippableObject()
{
}

Stats EquippableObject::getPassiveBuffs()
{
    return passive_buffs;
}

void EquippableObject::setPassiveBuffs(const Stats& new_buff)
{
    passive_buffs = new_buff;
}
