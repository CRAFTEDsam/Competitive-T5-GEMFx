#include <std_include.hpp>

#ifdef ILLEGAL_TRACKERS
#include "box_restart.hpp"
#include "callbacks.hpp"
#include "rounds.hpp"

namespace components::box_restart
{
	namespace
	{
		struct location
		{
			const char* tag;
			const char* label;
			const char* dvar;
		};

		struct map_config
		{
			const char* name;
			const char* title;
			std::vector<location> locations;

			// Preserve existing configs. Ambiguous old checkbox selections mean Any.
			const location* selected() const
			{
				const location* result = nullptr;
				for (const auto& loc : locations)
				{
					if (game::get_dvar_bool(loc.dvar))
					{
						if (result)
						{
							return nullptr;
						}
						result = &loc;
					}
				}
				return result;
			}

			void select(const location* choice) const
			{
				for (const auto& loc : locations)
				{
					game::funcs::Dvar_SetBoolByName(loc.dvar, &loc == choice);
				}
			}
		};

		const map_config maps[] = {
			{"zombie_theater", "Kino der Toten", {
				{"crematorium_chest", "Crematorium", "pl_boxKinoCrematorium"},
				{"start_chest", "VIP Lounge", "pl_boxKinoVIP"},
				{"alleyway_chest", "Alley", "pl_boxKinoAlley"},
				{"dining_chest", "Dining Room", "pl_boxKinoDining"},
				{"control_chest", "Boiler Room", "pl_boxKinoBoiler"},
				{"dressing_chest", "Dressing Room", "pl_boxKinoDressing"},
				{"stage_chest", "Stage", "pl_boxKinoStage"},
				{"theater_chest", "Theater", "pl_boxKinoTheater"},
			}},
			{"zombie_pentagon", "Five", {
				{"start_chest", "Morgue", "pl_boxFiveMorgue"},
				{"start_chest2", "Pig Research", "pl_boxFivePig"},
				{"start_chest3", "Weapon Testing", "pl_boxFiveTesting"},
			}},
			{"zombie_coast", "Call of the Dead", {
				{"residence_chest", "Lighthouse Station Roof", "pl_boxCotdRoof"},
				{"shiphouse_chest", "Ship Sun Deck", "pl_boxCotdDeck"},
				{"start_chest", "Mule Kick", "pl_boxCotdMule"},
				{"lagoon_chest", "Boathouse", "pl_boxCotdBoathouse"},
				{"lighthouse_chest", "Lighthouse Level 4", "pl_boxCotdLighthouse"},
			}},
			{"zombie_temple", "Shangri-La", {
				{"caves1_chest", "Waterslide Exit", "pl_boxShangSlide"},
				{"bridge_chest", "Waterfall", "pl_boxShangWaterfall"},
				{"power_chest", "Water Wheels", "pl_boxShangPower"},
			}},
			{"zombie_moon", "Moon", {
				{"start_chest", "Power", "pl_boxMoonPower"},
				{"forest_chest", "Biodome", "pl_boxMoonDome"},
				{"tower_east_chest", "Teleporter Area", "pl_boxMoonTeleporter"},
			}},
		};

		class map_choices final : public settings::Setting
		{
		public:
			map_choices() : Setting("Starting locations", "", nullptr)
			{
				has_dvar_ = false;
			}

			void reset() override
			{
				for (const auto& map : maps)
				{
					map.select(nullptr);
				}
			}

			void draw_ui_component() override
			{
				const auto flags = ImGuiTableFlags_SizingStretchSame | ImGuiTableFlags_NoSavedSettings;
				if (!ImGui::BeginTable("##BoxLocations", std::size(maps), flags))
				{
					return;
				}
				// Keep the combo frame padding out of the labels' shared baseline.
				ImGui::TableNextRow();
				for (const auto& map : maps)
				{
					ImGui::TableNextColumn();
					ImGui::TextUnformatted(map.title);
				}
				ImGui::TableNextRow();
				for (const auto& map : maps)
				{
					ImGui::TableNextColumn();
					ImGui::PushID(map.name);
					const auto* selected = map.selected();
					const char* preview = selected ? selected->label : "Any";
					ImGui::SetNextItemWidth(-FLT_MIN);
					if (ImGui::BeginCombo("##Location", preview, ImGuiComboFlags_HeightLarge))
					{
						if (ImGui::Selectable("Any", !selected))
						{
							map.select(nullptr);
						}
						for (const auto& loc : map.locations)
						{
							if (ImGui::Selectable(loc.label, selected == &loc))
							{
								map.select(&loc);
							}
						}
						ImGui::EndCombo();
					}
					else if (ImGui::IsItemHovered())
					{
						ImGui::SetTooltip("%s - %s", map.title, preview);
					}
					ImGui::PopID();
				}
				ImGui::EndTable();
			}
		};

		std::string_view server_string(std::uint16_t id)
		{
			const auto* value = game::funcs::SL_ConvertToString(id, game::structs::SCRIPTINSTANCE_SERVER);
			return value ? value : "";
		}

		std::atomic<int> counter = 0;
	}

	int displayed_restarts()
	{
		const int count = counter.load();
		return count && game::get_dvar_bool("pl_boxShowRestarts") ? count : 0;
	}

	class component final : public component_interface
	{
		using clock = std::chrono::steady_clock;
		bool loading = false;
		bool coop = false;
		const map_config* pending = nullptr;
		const map_config* retry = nullptr;
		const location* initial = nullptr;
		std::atomic<bool> fading = false;
		std::atomic<bool> ready = false;
		clock::time_point send_at{};
		clock::time_point deadline{};
		int attempts = 0;
		int sends = 0;

		bool enabled_for_session() const
		{
			return game::is_coop() == coop && (!coop || game::is_coop_and_hosting())
				&& game::get_dvar_bool("pl_boxRestart");
		}

		void begin_check()
		{
			loading = false;
			const auto* previous = std::exchange(retry, nullptr);

			const auto name = game::get_map_name();
			const auto map = std::ranges::find(maps, name, &map_config::name);
			if (map == std::end(maps))
			{
				return;
			}
			if (!map->selected())
			{
				LOG_INFO("Box check: accepting any start on {}.", map->title);
				return;
			}

			pending = map;
			attempts = previous == pending ? attempts + 1 : 0;
			counter = attempts;
			if (attempts)
			{
				LOG_INFO("Box restart #{} confirmed on {}.", attempts, map->title);
			}
			LOG_INFO("Checking starting box on {}.", map->title);
			deadline = clock::now() + 5s;
		}

		void check_start()
		{
			if (!loading && !pending)
			{
				return;
			}

			const auto now = clock::now();
			if (rounds::round_number > 1 || !enabled_for_session() ||
				(coop && (ready || now >= deadline)))
			{
				loading = false;
				pending = retry = nullptr;
				return;
			}

			// The host can be in-game while other players are still loading.
			// Only act during the opening fade, before control returns to the group.
			if (coop && !fading)
			{
				return;
			}

			// Game init precedes script and client loading on a full map change.
			// Resolve the map and start the detection window on the first live frame.
			if (loading && game::is_ingame() && game::get_dvar_bool("sv_running"))
			{
				begin_check();
			}
			if (!pending)
			{
				return;
			}

			if (now >= deadline || game::get_map_name() != pending->name)
			{
				if (now >= deadline)
				{
					LOG_WARN("Box check on {} timed out: {}.", pending->title,
						retry ? "no new match after fast_restart" : "no confirmed starting box");
				}
				else
				{
					LOG_INFO("Box check cancelled on {}: settings or session changed.", pending->title);
				}
				retry = nullptr;
				pending = nullptr;
				return;
			}
			if (!game::is_ingame() || !game::get_dvar_bool("sv_running") || game::is_paused() || sends >= 2)
			{
				return;
			}

			// Keep the original placement while the server finishes the previous restart.
			// Maps without the normal intro notifications use a bounded time fallback.
			if (initial && now < send_at && !(sends == 0 ? fading.load() : ready.load()))
			{
				return;
			}

			const int count = *game::vars::num_entities;
			const auto* entities = reinterpret_cast<const entity*>(0x1A796F8);
			if (count < 2 || count > 1024 || !entities[0].in_use || !entities[0].client || entities[0].number != 0)
			{
				return;
			}

			const auto tag = opening_location({entities, static_cast<size_t>(count)}, server_string, coop);
			if (tag.empty())
			{
				return;
			}

			const auto it = std::ranges::find(pending->locations, tag, &location::tag);
			if (it == pending->locations.end() || (initial && initial != &*it))
			{
				LOG_WARN("Keeping start on {}: unknown or changing box location '{}'.", pending->title, tag);
				pending = retry = nullptr;
				return;
			}
			const auto* selected = pending->selected();
			if (!selected || selected == &*it)
			{
				LOG_INFO("Keeping starting box at {} on {}.", it->label, pending->title);
				pending = retry = nullptr;
				return;
			}

			if (attempts >= game::get_dvar_int("pl_boxRestartLimit"))
			{
				LOG_WARN("Box restart limit reached after {} restarts. Keeping this start.", attempts);
				pending = retry = nullptr;
				return;
			}

			if (!initial)
			{
				initial = &*it;
				send_at = now + 500ms;
				LOG_INFO("Starting box at {} on {}.", initial->label, pending->title);
				return;
			}

			if (coop && (ready || !enabled_for_session()))
			{
				pending = retry = nullptr;
				return;
			}
			retry = pending;
			if (coop)
			{
				// One command per group start. Keep retry for confirmation on the next init.
				pending = nullptr;
			}
			else
			{
				// Solo can retry once if the engine ignored an early request.
				++sends;
				if (ready.load())
				{
					sends = 2;
				}
				send_at = now + 2s;
			}
			LOG_INFO("Queuing fast_restart #{} for {}.", attempts + 1, initial->label);
			game::command::execute("fast_restart");
		}

	public:
		void on_startup() override
		{
			callbacks::on_frame([this] { check_start(); });
			callbacks::on_gsc_notify("fade_introblack", [this] { fading = true; });
			callbacks::on_gsc_notify("fade_in_complete", [this] { ready = true; });
		}

		void on_game_init() override
		{
			const bool previous_coop = coop;
			coop = game::is_coop();
			loading = enabled_for_session();
			deadline = clock::now() + 30s;
			pending = nullptr;
			initial = nullptr;
			fading = ready = false;
			sends = 0;
			counter = 0;
			if (!loading || previous_coop != coop)
			{
				retry = nullptr;
			}
		}

		void on_game_shutdown() override
		{
			loading = false;
			pending = nullptr;
			counter = 0;
		}

		void register_settings() override
		{
			auto* category = new settings::Category("First Box");
			settings::register_category(category);
			const auto toggle = [category](const char* name, const char* dvar, bool initial, const char* description)
			{
				game::funcs::Dvar_RegisterBool(dvar, initial, game::structs::DVAR_ARCHIVE, description);
				settings::register_setting(new settings::Toggle(name, description, dvar), category);
			};

			toggle("Auto Fast Restart", "pl_boxRestart", false, "Applies in solo and when hosting co-op. In co-op, the match restarts for everyone.");
			toggle("Show Restart Count", "pl_boxShowRestarts", true, "Show automatic box restarts in the trackers.");

			game::funcs::Dvar_RegisterInt("pl_boxRestartLimit", 25, 1, 100, game::structs::DVAR_ARCHIVE, "");
			settings::register_setting(new settings::Slider("Maximum Restarts", "Keep the next start after this many retries.", "pl_boxRestartLimit"), category);
			settings::register_setting(new settings::Separator("Starting Locations"), category);

			for (const auto& map : maps)
			{
				for (const auto& loc : map.locations)
				{
					game::funcs::Dvar_RegisterBool(loc.dvar, false, game::structs::DVAR_ARCHIVE, map.title);
				}
			}
			settings::register_setting(new map_choices(), category);
		}

		setting_priority settings_priority() const override
		{
			return setting_priority::box_restart;
		}
	};
}

REGISTER_COMPONENT(components::box_restart::component)
#endif
