#include "Player.h"

Player::Player()
	: id(0),
	name("base_player"),
	current_life(100),
	max_life(100),
	base_stats(),
	max_buff_array_size(5),
	max_equipment_array_size(5)
{}

Player::Player(int id, string name, int max_life, const Stats& base_stats, int max_buff_array_size, int max_equipment_array_size)
	: id(id),
	name(name),
	current_life(max_life + base_stats.life),
	max_life(max_life),
	base_stats(base_stats),
	max_buff_array_size(max_buff_array_size),
	max_equipment_array_size(max_equipment_array_size)
{}

Player::Player(int id, const Player& other)
	: id(id),
	name(other.name),
	current_life(other.current_life),
	max_life(other.max_life),
	base_stats(other.base_stats),
	max_buff_array_size(other.max_buff_array_size),
	max_equipment_array_size(other.max_equipment_array_size)
{}

Player::~Player()
{
	for (int i = 0; i < equipment.size(); i++) {
		delete equipment[i];
	}
	equipment.clear();
}

int Player::getId()
{
	return id;
}

string Player::getName()
{
	return name;
}

int Player::getBaseMaxLife()
{
	return max_life + base_stats.life;
}

int Player::getMaxLife()
{
	Stats current_stats = getCurrentStats();
	return max_life + current_stats.life;
}

int Player::getCurrentLife()
{
	return current_life;
}

void Player::clampCurrentLife()
{
	if (current_life < 0)
		current_life = 0;

	else {
		int current_max_life = getMaxLife();

		if (current_life > current_max_life)
			current_life = current_max_life;
	}
}

Stats Player::getBaseStats()
{
	return base_stats;
}

vector<Buff> Player::getCurrentBuffs()
{
	return current_buffs;
}

vector<Object*> Player::getEquipment()
{
	return equipment;
}

Stats Player::getCurrentStats()
{
	Stats result = base_stats;

	for (int i = 0; i < current_buffs.size(); i++) {
		result += current_buffs[i].modifier;
	}

	for (int i = 0; i < equipment.size(); i++) {

		EquippableObject* equipable_ptr = dynamic_cast<EquippableObject*>(equipment[i]);

		if (equipable_ptr != nullptr)
			result += equipable_ptr->getPassiveBuffs();
	}

	return result;
}

void Player::damagePlayer(int damage_points)
{
	current_life -= damage_points;

	clampCurrentLife();
}

void Player::healPlayer(int heal_points)
{
	current_life += heal_points;
	
	clampCurrentLife();
}

bool Player::isDead()
{
	return current_life == 0;
}

bool Player::canAddObject()
{
	return equipment.size() < max_equipment_array_size;
}

bool Player::addObject(Object* obj)
{
	vector<Object*>::iterator it = find(equipment.begin(), equipment.end(), obj);

	if (obj != nullptr && canAddObject() && it == equipment.end()) {
		obj->setOwner(this);
		equipment.push_back(obj);
		return true;
	}

	return false;
}

bool Player::removeObject(Object* obj)
{
	vector<Object*>::iterator it = find(equipment.begin(), equipment.end(), obj);

	if (it != equipment.end()) {
		removeObjectAt(it);
		return true;
	}

	return false;
}

bool Player::loseObject(Object* obj)
{
	vector<Object*>::iterator it = find(equipment.begin(), equipment.end(), obj);

	if (it != equipment.end()) {
		(*it)->setOwner(nullptr);
		equipment.erase(it);
		clampCurrentLife(); 
		return true;
	}

	return false;
}

void Player::removeObjectAt(vector<Object*>::iterator it)
{
	delete* it;
	equipment.erase(it);
	clampCurrentLife();
}

bool Player::canAddBuff()
{
	return current_buffs.size() < max_buff_array_size;
}

bool Player::addBuff(Buff new_buff)
{
	if (canAddBuff()) {
		current_buffs.push_back(new_buff);
		healPlayer(new_buff.modifier.life);
		return true;
	}
	return false;
}

bool Player::addBuffFromConsumableObject(Object* obj)
{
	ConsumableObject* consumable_ptr = dynamic_cast<ConsumableObject*>(obj);

	if (consumable_ptr != nullptr && consumable_ptr->getBuffPointer() != nullptr) {
		vector<Object*>::iterator it = find(equipment.begin(), equipment.end(), obj);

		if (it != equipment.end() && addBuff(*consumable_ptr->getBuffPointer())) {
			removeObjectAt(it);
			return true;
		}
	}

	return false;
}

void Player::manageBuffs()
{
	for (int i = 0; i < current_buffs.size(); i++) {
		
		current_buffs[i].active_turns_left-- ;
		
		if (current_buffs[i].active_turns_left <= 0) {
			current_buffs.erase(current_buffs.begin() + i);
			i--;

			clampCurrentLife();
		}
	}
}

bool Player::useSkill(Player* target)
{
	return false;
}



