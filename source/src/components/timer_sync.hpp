#pragma once

#include <chrono>
#include <optional>
#include <sstream>
#include <vector>

namespace components::timer_sync
{
	using ms = std::chrono::milliseconds;
	using clock = std::chrono::steady_clock;
	inline constexpr int max_traps = 16;

	struct trap
	{
		ms remaining;
		ms cooldown;
	};

	struct snapshot
	{
		ms level{}, control{}, round{};
		bool controlled{}, active{};
		std::vector<trap> traps;

		std::string encode() const
		{
			std::ostringstream out;
			out << level.count() << ' ' << control.count() << ' ' << round.count()
				<< ' ' << controlled << ' ' << active << ' ' << traps.size();
			for (const auto& t : traps)
			{
				out << ' ' << t.remaining.count() << ' ' << t.cooldown.count();
			}
			return out.str();
		}

		static std::optional<snapshot> decode(const std::string& value)
		{
			if (value.size() > 512)
			{
				return {};
			}
			std::istringstream in(value);
			snapshot s;
			int level, control, round, count;
			if (!(in >> level >> control >> round >> s.controlled >> s.active >> count)
				|| level < 0 || control < 0 || round < 0 || count < 0 || count > max_traps)
			{
				return {};
			}
			s.level = ms(level);
			s.control = ms(control);
			s.round = ms(round);
			for (int i = 0; i < count; ++i)
			{
				int left, cooldown;
				if (!(in >> left >> cooldown) || left < 0 || cooldown < 0)
				{
					return {};
				}
				s.traps.push_back({ms(left), ms(cooldown)});
			}
			in >> std::ws;
			if (!in.eof())
			{
				return {};
			}
			return s;
		}

		void advance(ms delta)
		{
			level += delta;
			if (controlled) control += delta;
			if (active) round += delta;
			for (auto& t : traps)
			{
				t.remaining -= delta;
			}
		}
	};

	class receiver
	{
		std::optional<snapshot> state;
		clock::time_point updated{}, last_tick{};

	public:
		void accept(const std::string& value, clock::time_point now)
		{
			state = snapshot::decode(value);
			updated = last_tick = now;
		}

		void tick(clock::time_point now)
		{
			if (!state) return;
			if (now - updated >= std::chrono::seconds(3))
			{
				state.reset();
				return;
			}
			const auto delta = std::chrono::duration_cast<ms>(now - last_tick);
			state->advance(delta);
			last_tick += delta;
		}

		const snapshot* current() const
		{
			return state ? &*state : nullptr;
		}
	};

	const snapshot* remote();
}
