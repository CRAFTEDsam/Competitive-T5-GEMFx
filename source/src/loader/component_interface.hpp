#pragma once

enum class component_priority
{
	low = 0,
	normal,
	high
};

enum class setting_priority
{
	none = 0,
	general,
	trackers,
	demos,
	game_ui,
	graphics,
	game_timer,
	round_timer,
	trap_timers
#ifdef ILLEGAL_TRACKERS
	,
	box_restart
#endif
};

struct component_interface
{
	virtual ~component_interface() = default;

	virtual void on_startup() {}
	virtual void on_shutdown() {}
	virtual void on_post_startup() {}
	virtual void register_settings() {}

	virtual void on_game_init() {}
	virtual void on_game_shutdown() {}

	virtual void on_round_start() {}
	virtual void on_round_switch() {}
	virtual void on_round_end() {}

	virtual component_priority priority() const
	{
		return component_priority::normal;
	}

	virtual setting_priority settings_priority() const
	{
		return setting_priority::none;
	}

	virtual std::string get_name() const
	{
		const std::string name = typeid(*this).name();
		return name;
	}
};
