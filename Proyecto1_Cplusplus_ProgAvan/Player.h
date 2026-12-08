#pragma once
#include <vector> 
#include <string> 
#include <algorithm>
#include "Object.h"
#include "EquippableObject.h"
#include "ConsumableObject.h"
#include "Stats.h"
#include "Buff.h"
using namespace std;

class Object;

class Player
{
private:
	int id;
	string name;

	int current_life;
	int max_life;

	Stats base_stats;
	vector<Buff> current_buffs;
	vector<Object*> equipment; 

	int max_buff_array_size;
	int max_equipment_array_size;

	void clampCurrentLife();
	void removeObjectAt(vector<Object*>::iterator it);
	bool canAddObject();
	bool canAddBuff();

public:
	Player();
	Player(int id, string name, int max_life, const Stats& base_stats, int max_buff_array_size, int max_equipment_array_size);
	Player(int id, const Player& other);
	virtual ~Player();

	int getId();
	string getName();

	int getBaseMaxLife();
	int getMaxLife();
	int getCurrentLife();
	
	Stats getBaseStats();
	vector<Buff> getCurrentBuffs();
	vector<Object*> getEquipment();
	Stats getCurrentStats();

	void damagePlayer(int damage_points);
	void healPlayer(int heal_points);
	bool isDead();

	bool addObject(Object *obj);
	bool removeObject(Object *obj);
	bool loseObject(Object* obj);

	bool addBuff(Buff new_buff);
	bool addBuffFromConsumableObject(Object* obj);
	
	virtual void manageBuffs();
	virtual bool useSkill(Player* target = nullptr);
};

