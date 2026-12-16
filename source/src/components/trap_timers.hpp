#pragma once

#include <utils/timer.hpp>
#include "timer_sync.hpp"

namespace components::trap_timers
{
	using timing = std::chrono::milliseconds;
	std::vector<timer_sync::trap> snapshot();
	size_t active_count();

	struct map_timings_t
	{
		timing active_time;
		timing cooldown_time;
	};

	struct trap_timer_t
	{
		timing active_time;
		timing cooldown_time;

		bool cooldown_started = false;
		utils::timer::Timer timer;
	};
}
