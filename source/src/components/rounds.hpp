#pragma once

namespace components::rounds
{
	extern std::set<int> special_rounds;
	extern int round_number;
	std::optional<int> get_round_number();
}
