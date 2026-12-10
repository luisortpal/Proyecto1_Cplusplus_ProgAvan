#pragma once
#include <string> 


using namespace std;

class Player;

// Abstract Class
class Object
{
private:
	int id;
	string name;
	Player* who_owns_me = nullptr;

protected:
	void setOwner(Player* player);
	friend class Player;

public: 
	Object();
	Object(int id, string name, Player* player);
	virtual ~Object();
	string getName();
	Player* getOwner();
};

