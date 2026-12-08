#pragma once
#include "Stats.h"

struct Buff {
	Stats modifier;
	int active_turns_left = 0;

	Buff() = default;

	Buff(const Stats& modifier, int active_turns_left) : modifier(modifier), active_turns_left(active_turns_left) {}
	Buff(const Buff& other_buff) : modifier(other_buff.modifier), active_turns_left(other_buff.active_turns_left) {}
};