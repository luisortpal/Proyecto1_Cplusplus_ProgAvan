#include "Object.h"

Object::Object() : id(0), name("base_object"), who_owns_me(nullptr) {}

Object::Object(int id, string name, Player* player) : id(id), name(name), who_owns_me(player) {}

Object::~Object()
{
}

void Object::setOwner(Player* player)
{
    who_owns_me = player;
}

Player* Object::getOwner()
{
    return who_owns_me;
}
