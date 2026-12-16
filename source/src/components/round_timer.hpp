#pragma once

#include <chrono>

namespace components::round_timer
{
	std::chrono::milliseconds elapsed();
	bool active();
}
