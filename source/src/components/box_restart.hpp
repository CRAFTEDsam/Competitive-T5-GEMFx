#pragma once

#ifdef ILLEGAL_TRACKERS
#include <cstddef>
#include <cstdint>
#include <span>
#include <string_view>

namespace components::box_restart
{
	int displayed_restarts();

	// T5 SP server entity layout. Only the fields needed for initial placement.
	struct entity
	{
		int number;
		unsigned int flags;
		std::byte pad0[0xDD - 8];
		bool in_use;
		std::byte pad1[0x13C - 0xDE];
		std::uint32_t client;
		std::byte pad_client[0x160 - 0x140];
		std::uint16_t noteworthy;
		std::uint16_t target;
		std::uint16_t target_name;
		std::byte pad2[0x34C - 0x166];
	};
	static_assert(sizeof(entity) == 0x34C);
	static_assert(offsetof(entity, client) == 0x13C);
	static_assert(offsetof(entity, noteworthy) == 0x160);

	// init_starting_chest_location hides every other lid with hide() (EF_NODRAW).
	// The lid's animation and the interaction state are irrelevant.
	inline std::string_view opening_location(std::span<const entity> entities,
		std::string_view (*resolve)(std::uint16_t), bool coop)
	{
		std::string_view result;
		int triggers = 0;
		for (const auto& trigger : entities)
		{
			if (!trigger.in_use)
			{
				continue;
			}
			if (trigger.client)
			{
				if (!coop && trigger.number != 0)
				{
					return {};
				}
				continue;
			}
			if (!trigger.target_name || resolve(trigger.target_name) != "treasure_chest_use")
			{
				continue;
			}

			++triggers;
			if (!trigger.target || !trigger.noteworthy)
			{
				return {};
			}

			const entity* lid = nullptr;
			for (const auto& candidate : entities)
			{
				if (candidate.in_use && !candidate.client && candidate.target_name == trigger.target)
				{
					if (lid)
					{
						return {};
					}
					lid = &candidate;
				}
			}

			if (!lid)
			{
				return {};
			}
			if (!(lid->flags & 0x20))
			{
				if (!result.empty())
				{
					return {};
				}
				result = resolve(trigger.noteworthy);
				if (result.empty())
				{
					return {};
				}
			}
		}
		return triggers > 1 ? result : std::string_view{};
	}
}
#endif
