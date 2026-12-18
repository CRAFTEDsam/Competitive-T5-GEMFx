#include <std_include.hpp>

#include "round_sph.hpp"
#include "round_timer.hpp"
#include "rounds.hpp"

#include <cmath>

namespace components::round_sph
{
	namespace
	{
		std::set<unsigned int> connected_players;
		std::vector<entry> history;
		std::optional<int> timed_round;
		int round_zombies = 0;

		// Zombacus "normal" calculator uses fixed counts before round 10.
		constexpr int scheduled_zombies(int round, int players)
		{
			if (round < 1 || round > 255 || players < 1 || players > 4)
			{
				return 0;
			}

			if (round < 10)
			{
				constexpr int counts[4][9] = {
					{ 6, 8, 13, 18, 24, 27, 28, 28, 29 },
					{ 7, 9, 15, 21, 27, 31, 32, 33, 34 },
					{ 9, 10, 18, 25, 32, 38, 40, 43, 45 },
					{ 10, 12, 21, 29, 37, 45, 49, 52, 56 }
				};
				return counts[players - 1][round - 1];
			}

			const int extra = players == 1 ? 3 : (players - 1) * 6;
			return static_cast<int>(24 + extra * (round / 5.0 * (0.15 * round)));
		}

		std::string format_sph(std::chrono::milliseconds elapsed, int zombies)
		{
			const auto seconds = std::chrono::duration_cast<std::chrono::seconds>(elapsed).count();
			const auto sph = seconds / (zombies / 24.0);
			const auto whole = std::floor(sph * 1000.0);
			const auto round_up = std::fma(sph, 1000.0, -whole) >= 0.5;
			return std::format("{:.3f}", (whole + round_up) / 1000.0);
		}

		// Below a full horde (24) the count is zombies, from a full horde up it is hordes.
		std::string format_round_zombies(int round, int zombies)
		{
			if (zombies < 24)
			{
				return std::format("Round {}: {} zombies", round, zombies);
			}

			return std::format("Round {}: {:.2f} hordes ({} zombies)", round, zombies / 24.0, zombies);
		}

		void reset()
		{
			connected_players.clear();
			history.clear();
			timed_round.reset();
		}
	}

	const std::vector<entry>& get_history()
	{
		return history;
	}

	class component final : public component_interface
	{
	public:
		component_priority priority() const override
		{
			// Read the final elapsed time after the round timer stops.
			return component_priority::low;
		}

		void on_startup() override
		{
			auto* events = plugin::get()->get_interface()->callbacks();
			events->on_player_connect([](unsigned int client)
			{
				connected_players.insert(client);
			});
			events->on_player_disconnect([](unsigned int client)
			{
				connected_players.erase(client);
			});
		}

		void on_game_init() override
		{
			reset();
		}

		void on_game_shutdown() override
		{
			reset();
		}

		void on_round_start() override
		{
			timed_round = rounds::get_round_number();
			const int players = game::is_coop() ? static_cast<int>(connected_players.size()) : 1;
			round_zombies = scheduled_zombies(timed_round.value_or(0), players);

			if (round_zombies && timed_round && !rounds::special_rounds.contains(*timed_round)
				&& game::get_game_type() == game::GAMETYPE_ZM
				&& game::get_dvar_bool("pl_showRoundZombies"))
			{
				game::iprintln(format_round_zombies(*timed_round, round_zombies));
			}
		}

		void on_round_end() override
		{
			const auto round = std::exchange(timed_round, std::nullopt);
			if (!round || game::get_game_type() != game::GAMETYPE_ZM)
			{
				return;
			}

			if (rounds::special_rounds.contains(*round))
			{
				history.push_back({ *round, "Special" });
				return;
			}

			if (!round_zombies)
			{
				history.push_back({ *round, "N/A" });
				return;
			}

			const auto value = format_sph(round_timer::elapsed(), round_zombies);
			history.push_back({ *round, value });
			if (game::get_dvar_bool("pl_showRoundSph"))
			{
				game::iprintln("SPH: " + value);
			}
		}
	};
}

REGISTER_COMPONENT(components::round_sph::component)
