#pragma once
#include <iostream>
using namespace std;

struct Stats {
	int life = 0;
	int armor = 0;
	int strength = 1;
	int speed = 1;
	int range_vision = 1;

	Stats() = default;

	Stats(int life, int armor, int strength, int speed, int range_vision)
		: life(life),
		armor(armor),
		strength(strength),
		speed(speed),
		range_vision(range_vision) 
	{}

	Stats(const Stats& other_stats)
		: life(other_stats.life),
		armor(other_stats.armor),
		strength(other_stats.strength),
		speed(other_stats.speed),
		range_vision(other_stats.range_vision)
	{}

	Stats& operator=(const Stats& other_stats) {
		if (this != &other_stats) { 
			life = other_stats.life;
			armor = other_stats.armor;
			strength = other_stats.strength;
			speed = other_stats.speed;
			range_vision = other_stats.range_vision;
		}
		return *this;
	}

	Stats& operator+=(const Stats& other_stats) {
		life += other_stats.life;
		armor += other_stats.armor;
		strength += other_stats.strength;
		speed += other_stats.speed;
		range_vision += other_stats.range_vision;
		return *this;
	}

	Stats operator+(const Stats& other_stats) const {
		Stats result(*this);
		result += other_stats;
		return result;
	}

	Stats& operator-=(const Stats& other_stats) {
		life -= other_stats.life;
		armor -= other_stats.armor;
		strength -= other_stats.strength;
		speed -= other_stats.speed;
		range_vision -= other_stats.range_vision;
		return *this;
	}

	Stats operator-(const Stats& other_stats) const {
		Stats result(*this);
		result -= other_stats;
		return result;
	}


	bool operator==(const Stats& other_stats) const {
		return life == other_stats.life &&
			armor == other_stats.armor &&
			strength == other_stats.strength &&
			speed == other_stats.speed &&
			range_vision == other_stats.range_vision;
	}

	friend ostream& operator<<(std::ostream& os, const Stats& stats) {
		os  <<"[Life: " << stats.life
			<< ",\n Armor: " << stats.armor
			<< ",\n Strength: " << stats.strength
			<< ",\n Speed: " << stats.speed
			<< ",\n Range Vision: " << stats.range_vision << "]\n";
		return os;
	}

};