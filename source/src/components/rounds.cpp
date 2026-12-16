#include <std_include.hpp>

#include "rounds.hpp"
#include "callbacks.hpp"

namespace components::rounds
{
	std::set<int> special_rounds{};

	int round_number = 0;
	static unsigned short round_field = 0;

	std::optional<int> get_round_number()
	{
		if (round_field)
		{
			return game::get_level_int(round_field);
		}

		// Map scripts change the checksum even when the common Zombies fields
		// are unchanged. Verify the layout before using the standard field ID.
		constexpr unsigned short zombie_total = 5421;
		constexpr unsigned short zombie_ai_limit = 5538;
		constexpr unsigned short round_start_time = 5545;
		constexpr unsigned short standard_round_field = 4748;
		const auto* pub = game::vars::gScrVarPub.get();
		const bool known_scripts = (pub->checksum == 0x7A6D82F3 && pub->canonicalStrCount == 0x1E97)
			|| (pub->checksum == 0xBAEE7AA4 && pub->canonicalStrCount == 0x1C67);
		if (!known_scripts && (game::get_game_type() != game::GAMETYPE_ZM
			|| game::get_level_int(zombie_ai_limit) != 24
			|| !game::get_level_int(zombie_total) || !game::get_level_int(round_start_time)))
		{
			return std::nullopt;
		}
		return game::get_level_int(standard_round_field);
	}

	namespace moon
	{
		bool at_nml = false;
		bool initial_nml_leave = false;
		bool skip_teleport_start = false;
		bool skip_teleport_end = false;

		void reset()
		{
			at_nml = false;
			initial_nml_leave = false;
			skip_teleport_start = false;
			skip_teleport_end = false;
		}
	}

	namespace cotd
	{
		bool director_attacked = false;

		void reset()
		{
			director_attacked = false;
		}
	}

	namespace
	{
		bool is_moon()
		{
			const auto mapname = game::get_map_name();
			return mapname == "zombie_moon";
		}

		void add_special_round()
		{
			round_number = get_round_number().value_or(round_number);
			// prevent vanilla from placing the next round in there
			if (!special_rounds.empty())
			{
				const auto last_special_round = *std::prev(special_rounds.end());
				if (round_number - last_special_round < 4)
				{
					return;
				}
			}

			special_rounds.insert(round_number);
		}

		void round_start()
		{
			round_number = get_round_number().value_or(round_number);

			// cotd
			if (game::get_map_name() == "zombie_coast"
				&& !cotd::director_attacked
				&& !game::in_strat_tester())
			{
				return;
			}

			// moon
			if (is_moon() && (moon::at_nml || moon::skip_teleport_start))
			{
			#ifdef NML_STATE_PRINTS
				LOG_WARN("Skipped round start");
			#endif

				moon::skip_teleport_start = false;
				return;
			}

			component_loader::on_round_start();
		}

		void round_end()
		{
			// moon
			if (is_moon() && (moon::at_nml || moon::skip_teleport_end))
			{
			#ifdef NML_STATE_PRINTS
				LOG_WARN("Skipped round end");
			#endif

				moon::skip_teleport_end = false;
				return;
			}

			component_loader::on_round_end();
		}

		void enter_nml()
		{
			if (!is_moon())
			{
				return;
			}

		#ifdef NML_STATE_PRINTS
			LOG_WARN("enter_nml");
		#endif

			if (!moon::initial_nml_leave)
			{
				moon::at_nml = true;

			#ifdef NML_STATE_PRINTS
				LOG_WARN("Set at_nml to 1 (should only do this twice here)");
			#endif
			}
			else
			{
				moon::at_nml = !moon::at_nml;

			#ifdef NML_STATE_PRINTS
				LOG_WARN("Inverted at_nml to {}", moon::at_nml);
			#endif

				if (!moon::at_nml)
				{
					moon::skip_teleport_start = true;
					moon::skip_teleport_end = true;
				}
			}
		}

		void leave_nml()
		{
			if (!is_moon())
			{
				return;
			}

		#ifdef NML_STATE_PRINTS
			LOG_WARN("leave_nml");
		#endif

			if (moon::initial_nml_leave)
			{
				return;
			}

		#ifdef NML_STATE_PRINTS
			LOG_WARN("Setting at_nml to 0");
		#endif

			moon::at_nml = false;
			moon::initial_nml_leave = true;
		}
	}

	class component final : public component_interface
	{
	public:
		void on_startup() override
		{
			auto* events = plugin::get()->get_interface()->callbacks();
			events->on_scripts_load([]
			{
				round_field = game::find_script_field("round_number");
			});
			events->on_scripts_execute([]
			{
				if (!round_field)
				{
					round_field = game::find_script_field("round_number");
				}
			});

			callbacks::on_gsc_notify("between_round_over", []
			{
				round_number = get_round_number().value_or(round_number + 1);
				component_loader::on_round_switch();
			});
			callbacks::on_gsc_notify("start_of_round", round_start);
			callbacks::on_gsc_notify("end_of_round", round_end);

			callbacks::on_gsc_notify("director_spawn_zombies", []
			{
				// this notify is sent every time a player
				// attacks george, so don't set it again
				if (cotd::director_attacked)
				{
					return;
				}

				cotd::director_attacked = true;
				round_start();
			});

			// moon specifics
			callbacks::on_gsc_notify("enter_nml", enter_nml);
			callbacks::on_gsc_notify("track_nml_time", leave_nml);

			// kino, five, asc, snn, der
			callbacks::on_gsc_notify("dog_round", add_special_round);
			callbacks::on_gsc_notify("thief_round", add_special_round);
			callbacks::on_gsc_notify("monkey_round", add_special_round);
		}

		void on_game_init() override
		{
			if (game::get_game_type() != game::GAMETYPE_ZM)
			{
				round_number = 0;
				return;
			}

			round_number = 1;
			special_rounds.clear();

			moon::reset();
			cotd::reset();

			if (is_moon())
			{
				moon::at_nml = true;
			}
		}
	};
}

REGISTER_COMPONENT(components::rounds::component)
