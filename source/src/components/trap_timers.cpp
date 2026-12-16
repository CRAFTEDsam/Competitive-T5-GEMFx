#include <std_include.hpp>

#include "trap_timers.hpp"
#include "callbacks.hpp"
#include "overlay.hpp"

namespace components::trap_timers
{
	static settings::Toggle* draw_timers;
	static settings::Toggle* draw_millis;
	static settings::Toggle* draw_shadow;
	static settings::Choice* timers_font;
	static settings::Choice* timers_alignment;
	static settings::PreciseSlider* timers_scale;
	static settings::PreciseSlider* timers_x;
	static settings::PreciseSlider* timers_y;
	static settings::PreciseSlider* timer_spacing;
	static settings::Color* timers_color;
	static settings::Color* cooldown_color;

	static std::unordered_map<std::string, map_timings_t> map_timing_data;
	static std::vector<trap_timer_t> active_trap_timers;
	bool initialized = false;

	namespace
	{
		map_timings_t get_timings()
		{
			const auto mapname = game::get_map_name();

			auto it = map_timing_data.find(mapname);
			if (it != map_timing_data.end())
			{
				return it->second;
			}

			return { 0s, 0s };
		}

		void on_switch_activated()
		{
			// timings are map based with notifies
			const auto timings = get_timings();
			if (timings.active_time == 0s
				|| timings.cooldown_time == 0s)
			{
				return;
			}

			trap_timer_t t{};
			t.active_time = timings.active_time;
			t.cooldown_time = timings.cooldown_time + 1500ms;

			const auto total_time = t.active_time + t.cooldown_time;
			t.timer.set_countdown(true);
			t.timer.set_remaining(total_time);
			t.timer.start();

			active_trap_timers.emplace_back(std::move(t));
		}

		void on_lever_down()
		{
			if (game::get_map_name() != "zombie_cod5_sumpf")
			{
				return;
			}

			trap_timer_t t{};
			t.active_time = 30s;
			t.cooldown_time = 45s + 1500ms;

			const auto total_time = t.active_time + t.cooldown_time;
			t.timer.set_countdown(true);
			t.timer.set_remaining(total_time);
			t.timer.start();

			active_trap_timers.emplace_back(std::move(t));
		}

		void watch_for_pauses()
		{
			auto coop = game::is_coop();
			auto game_paused = game::is_paused();

			// don't pause timer in coop
			if (!coop)
			{
				for (auto it = active_trap_timers.begin(); it != active_trap_timers.end();)
				{
					auto& t = *it;
					const auto elasped = t.timer.elapsed();

					if (game_paused)
					{
						t.timer.pause();
					}
					else
					{
						t.timer.resume();
					}

					++it;
				}
			}
		}

		void update_trap_timers()
		{
			for (auto it = active_trap_timers.begin(); it != active_trap_timers.end();)
			{
				if (it->timer.remaining() <= 0ms)
				{
					it = active_trap_timers.erase(it);
					continue;
				}

				++it;
			}
		}

		void apply_alignment(float total_width, float& x)
		{
			const auto alignment = timers_alignment->get();
			if (std::strcmp(alignment, "Right") == 0)
			{
				x -= total_width;
			}
		}

		void draw_trap_timers()
		{
			if (!initialized)
			{
				return;
			}

			update_trap_timers();

			const auto draw = draw_timers->get();
			if (!draw)
			{
				return;
			}

			auto* font = settings::get_font(timers_font->get());
			if (!font)
			{
				return;
			}

			const auto x = timers_x->get();
			auto y = timers_y->get();

			const auto scale = timers_scale->get();
			const auto time_height = font->pixelHeight;

			const auto shadow = draw_shadow->get();
			const auto show_ms = draw_millis->get();

			bool drew_timer = false;
			const auto draw_one = [&](timing remaining, timing cooldown)
			{
				if (remaining <= 0ms) return;
				drew_timer = true;
				const auto c = timers_color->get();
				float color[4] = { c.r, c.g, c.b, c.a };

				// change when the traps are recharging
				if (remaining <= cooldown)
				{
					const auto cdc = cooldown_color->get();
					float final_cdc[4] = { cdc.r, cdc.g, cdc.b, cdc.a };
					std::memcpy(color, final_cdc, sizeof(color));
				}

				const auto time_str = utils::timer::Timer::format(remaining, show_ms);
				const auto* time = time_str.c_str();

				const auto time_len = std::strlen(time);
				const auto time_width = game::funcs::R_TextWidth(time, time_len, font);

				auto time_x = x;
				apply_alignment(time_width * scale, time_x);

				game::drawing::text(
					time,
					font,
					time_x,
					y,
					scale,
					color,
					shadow
				);

				const auto spacing = timer_spacing->get();
				y += (time_height + spacing) * scale;
			};

			if (const auto* remote = timer_sync::remote())
			{
				for (const auto& t : remote->traps)
				{
					draw_one(t.remaining, t.cooldown);
				}
			}
			else
			{
				for (const auto& t : active_trap_timers)
				{
					draw_one(t.timer.remaining(), t.cooldown_time);
				}
			}

			if (overlay::open && !drew_timer)
			{
				// Preview both colors and the spacing between timers.
				draw_one(75s, 45s);
				draw_one(30s, 45s);
			}
		}
	}

	size_t active_count()
	{
		return active_trap_timers.size();
	}

	std::vector<timer_sync::trap> snapshot()
	{
		std::vector<timer_sync::trap> result;
		for (const auto& t : active_trap_timers)
		{
			if (result.size() == timer_sync::max_traps) break;
			result.push_back({t.timer.remaining(), t.cooldown_time});
		}
		return result;
	}

	class component final : public component_interface
	{
	public:
		void on_startup() override
		{
			map_timing_data =
			{
				{
					"zombie_theater",
					{ 40s, 60s }
				},
				{
					"zombie_pentagon",
					{ 40s, 60s }
				},
				{
					"zombie_cosmodrome",
					{ 40s, 60s }
				},
				{
					"zombie_cod5_asylum",
					{ 25s, 25s }
				},
				{
					"zombie_cod5_sumpf",
					{ 25s, 90s }
				},
				{
					"zombie_cod5_factory",
					{ 25s, 25s }
				},
			};

			callbacks::on_draw(draw_trap_timers);
			callbacks::on_frame(watch_for_pauses);

			callbacks::on_gsc_notify("switch_activated", on_switch_activated);
			callbacks::on_gsc_notify("leverDown", on_lever_down);
		}

		void on_game_init() override
		{
			active_trap_timers.clear();
		}

		void on_game_shutdown() override
		{
			active_trap_timers.clear();
		}

		void register_settings() override
		{
			game::funcs::Dvar_RegisterBool("pl_drawTt", false, game::structs::DVAR_ARCHIVE, "");
			game::funcs::Dvar_RegisterBool("pl_ttMilliseconds", true, game::structs::DVAR_ARCHIVE, "");
			game::funcs::Dvar_RegisterBool("pl_ttShadow", true, game::structs::DVAR_ARCHIVE, "");
			game::funcs::Dvar_RegisterString("pl_ttFont", "Normal", game::structs::DVAR_ARCHIVE, "");
			game::funcs::Dvar_RegisterString("pl_ttAlignment", "Left", game::structs::DVAR_ARCHIVE, "");
			game::funcs::Dvar_RegisterFloat("pl_ttScale", 1.0f, 0.5f, 2.0f, game::structs::DVAR_ARCHIVE, "");
			game::funcs::Dvar_RegisterColor("pl_ttColor", 1.0f, 1.0f, 1.0f, 1.0f, game::structs::DVAR_ARCHIVE, "");
			game::funcs::Dvar_RegisterColor("pl_ttCooldownColor", 1.0f, 1.0f, 0.0f, 1.0f, game::structs::DVAR_ARCHIVE, "");
			game::funcs::Dvar_RegisterFloat("pl_ttX", 12.0f, 0.0f,
				static_cast<float>(game::vars::vidConfig->displayWidth), game::structs::DVAR_ARCHIVE, "");
			game::funcs::Dvar_RegisterFloat("pl_ttY", 210.0f, 0.0f,
				static_cast<float>(game::vars::vidConfig->displayHeight), game::structs::DVAR_ARCHIVE, "");
			game::funcs::Dvar_RegisterFloat("pl_ttSpacing", 0.0f, 0.0f, 10.0f, game::structs::DVAR_ARCHIVE, "");

			// category
			static auto* category = new settings::Category("Trap Timers");
			settings::register_category(category);

			// toggle
			{
				draw_timers = new settings::Toggle("Enabled", "", "pl_drawTt");
				settings::register_setting(draw_timers, category);
			}

			// milliseconds
			{
				draw_millis = new settings::Toggle("Milliseconds", "", "pl_ttMilliseconds");
				settings::register_setting(draw_millis, category);
			}

			// shadow
			{
				draw_shadow = new settings::Toggle("Text Shadow", "", "pl_ttShadow");
				settings::register_setting(draw_shadow, category);
			}

			// font
			{
				timers_font = new settings::Choice(
					"Font", "",
					{ "Debug (Large)", "Debug (Small)", "Console",
						"Extra Large", "Large", "Bold", "Normal", "Small" },
					"pl_ttFont"
				);
				settings::register_setting(timers_font, category);
			}

			// anchor
			{
				timers_alignment = new settings::Choice(
					"Alignment", "",
					{ "Left", "Right" },
					"pl_ttAlignment"
				);
				settings::register_setting(timers_alignment, category);
			}

			// scale
			{
				timers_scale = new settings::PreciseSlider("Scale", "", "pl_ttScale", 0.1f, 0.5f);
				settings::register_setting(timers_scale, category);
			}

			// x
			{
				timers_x = new settings::PreciseSlider("X Position", "", "pl_ttX");
				settings::register_setting(timers_x, category);
			}

			// y
			{
				timers_y = new settings::PreciseSlider("Y Position", "", "pl_ttY");
				settings::register_setting(timers_y, category);
			}

			// spacing
			{
				timer_spacing = new settings::PreciseSlider("Spacing", "", "pl_ttSpacing");
				settings::register_setting(timer_spacing, category);
			}

			// color
			{
				timers_color = new settings::Color("Active Color", "", "pl_ttColor");
				settings::register_setting(timers_color, category);
			}

			// cooldown color
			{
				cooldown_color = new settings::Color("Cooldown Color", "", "pl_ttCooldownColor");
				settings::register_setting(cooldown_color, category);
			}

			initialized = true;
		}

		setting_priority settings_priority() const override
		{
			return setting_priority::trap_timers;
		}
	};
}

REGISTER_COMPONENT(components::trap_timers::component)
