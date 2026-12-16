#pragma once

#include <string>
#include <vector>

namespace components::round_sph
{
	struct entry
	{
		int round;
		std::string value;
	};

	const std::vector<entry>& get_history();
}
