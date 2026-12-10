#include "Thief.h"

Thief::Thief() : Player() {}

Thief::Thief(int id, string name, int max_life, const Stats& base_stats, int max_buff_array_size, int max_equipment_array_size)
	: Player(id, name, max_life, base_stats, max_buff_array_size, max_equipment_array_size) 
{}

Thief::Thief(int id, const Thief& other) : Player(id, other) {}

bool Thief::useSkill(Player* target)
{
	if (target == nullptr)
		return false;

	vector<Object*> target_equipment = target->getEquipment();

	if (target_equipment.empty())
		return false;

	int selected_obj = rand() % target_equipment.size();
	Object* stolen_obj = target_equipment[selected_obj];

	if (target->loseObject(stolen_obj)) {
		if (addObject(stolen_obj)) {
			if (ConfigVars::showCombatLogs) 
				cout << "Thief stole " << stolen_obj->getName() << " successfully." << endl;
			
			return true;
		}

		else 
			target->addObject(stolen_obj);
	}

	return false;
}
