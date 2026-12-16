#include <std_include.hpp>

#include "game_timer.hpp"
#include "callbacks.hpp"
#include "rounds.hpp"
#include "round_timer.hpp"
#include "trap_timers.hpp"

#include <utils/timer.hpp>

namespace components::timer_sync
{
	static const game::structs::dvar_s* channel;
	static receiver client;
	static clock::time_point next_send;
	static bool dirty = true;

	const snapshot* remote()
	{
		return client.current();
	}

	static void reset()
	{
		client = {};
		dirty = true;
		if (channel && *channel->current.string)
		{
			game::funcs::Dvar_SetString(channel, "");
		}
	}

	static void receive(clock::time_point now)
	{
		// Consume each update once. A disconnected or older host must not
		// leave a locally ticking clock behind.
		if (*channel->current.string)
		{
			client.accept(channel->current.string, now);
			game::funcs::Dvar_SetString(channel, "");
		}
		client.tick(now);
	}
}

namespace components::game_timer
{
	static settings::Toggle* draw_timer;
	static settings::Toggle* draw_millis;
	static settings::Toggle* draw_shadow;
	static settings::Choice* timing_method;
	static settings::Choice* timer_font;
	static settings::Choice* timer_alignment;
	static settings::PreciseSlider* timer_scale;
	static settings::PreciseSlider* timer_x;
	static settings::PreciseSlider* timer_y;
	static settings::Color* timer_color;

	static utils::timer::Timer level_timer;
	static utils::timer::Timer control_timer;
	static bool controlled = false;
	static std::vector<round_time_t> times{};
	bool initialized = false;

	static std::unordered_set<int> rounds_being_tracked =
	{
		5, 10, 15, 20, 25, 30, 35, 40, 45, 50, 55, 60, 65, 67, 70, 75, 80, 85,
		90, 95, 100, 110, 120, 130, 140, 150, 160, 163, 170, 180, 190, 200,
		210, 220, 230, 240, 250, 255
	};

	namespace
	{
		utils::timer::Timer& get_timer()
		{
			const auto method = timing_method->get();
			if (std::strcmp(method, "Level Time") == 0)
			{
				return level_timer;
			}

			return control_timer;
		}

		void apply_alignment(float total_width, float& x)
		{
			const auto alignment = timer_alignment->get();

			if (std::strcmp(alignment, "Center") == 0)
			{
				x -= total_width * 0.5f;
			}
			else if (std::strcmp(alignment, "Right") == 0)
			{
				x -= total_width;
			}
		}

		void update_timers()
		{
			if (!timer_sync::channel) return;
			if (!game::is_ingame())
			{
				timer_sync::reset();
				return;
			}

			const auto now = timer_sync::clock::now();
			if (game::is_non_host())
			{
				timer_sync::receive(now);
				return;
			}
			if (timer_sync::remote()) timer_sync::reset();
			if (!game::is_coop() && game::is_paused())
			{
				control_timer.pause();
			}
			else
			{
				control_timer.resume();
			}

			// Host timing must run even when the host hides both HUDs.
			const auto level = 50ms * *game::vars::eventTime;
			level_timer.set_elapsed(level);
			level_timer.stop();
			const auto control = control_timer.elapsed();
			if (!game::is_coop_and_hosting() || !game::get_dvar_bool("sv_running")
				|| game::get_game_type() != game::GAMETYPE_ZM)
			{
				return;
			}

			static size_t last_count = 0;
			static bool last_active = false;
			const auto count = trap_timers::active_count();
			const bool active = round_timer::active();
			if (!timer_sync::dirty && now < timer_sync::next_send
				&& active == last_active && count == last_count)
			{
				return;
			}
			last_count = count;
			last_active = active;
			timer_sync::dirty = false;
			timer_sync::next_send = now + 1s;
			const timer_sync::snapshot state{level, control, round_timer::elapsed(),
				controlled, active, trap_timers::snapshot()};
			// T5 setclientdvar command. Periodic snapshots also cover late joins.
			const auto command = std::format("v pl_ct5Timers1 \"{}\"", state.encode());
			game::funcs::SV_GameSendServerCommand(-1, 0, command.c_str());
		}

		void draw_game_timer()
		{
			if (!initialized)
			{
				return;
			}

			const auto* remote = timer_sync::remote();
			if (game::is_non_host() && !remote)
			{
				return;
			}

			const auto draw = draw_timer->get();
			if (!draw)
			{
				return;
			}

			// get the position
			auto x = timer_x->get();
			const auto y = timer_y->get();
			const auto draw_ms = draw_millis->get();

			// get the scale
			const auto scale = timer_scale->get();

			// get the color
			const auto c = timer_color->get();
			const float color[4] = { c.r, c.g, c.b, c.a };

			// decide if we should draw a shadow
			const auto shadow = draw_shadow->get();

			// attempt to get the font
			auto* font = settings::get_font(timer_font->get());
			if (!font)
			{
			#ifdef STAGING_BUILD
				LOG_ERROR("Game timer font was nullptr. ({})", timer_font->get());
			#endif
				return;
			}

			const auto& timer_to_use = get_timer();
			const auto elapsed = remote
				? (&timer_to_use == &level_timer ? remote->level : remote->control)
				: timer_to_use.elapsed();
			const auto game_time = timer_to_use.format(elapsed, draw_ms);
			const auto len = std::strlen(game_time.c_str());
			const auto non_ms_width = static_cast<float>(game::funcs::R_TextWidth(game_time.c_str(), len, font));
			const auto total_width = non_ms_width * scale;

			// factor in the anchor value
			apply_alignment(total_width, x);

			// draw game time
			game::drawing::text(
				game_time.c_str(),
				font,
				x,
				y * scale,
				scale,
				color,
				shadow
			);
		}
	}

	std::vector<round_time_t>& get_times()
	{
		return times;
	}

	class component final : public component_interface
	{
	public:
		void on_startup() override
		{
			callbacks::on_draw(draw_game_timer);
			timer_sync::channel = game::funcs::Dvar_RegisterString("pl_ct5Timers1", "",
				game::structs::DVAR_NOFLAG, "Co-op timer snapshot");
			callbacks::on_frame(update_timers);

			callbacks::on_gsc_notify("fade_in_complete", []
			{
				if (!controlled && !game::is_non_host())
				{
					controlled = true;
					control_timer.start();
					timer_sync::dirty = true;
				}
			});
		}

		void on_game_init() override
		{
			timer_sync::reset();
			controlled = false;
			level_timer.stop();
			level_timer.reset();
			times.clear();
			control_timer.stop();
			control_timer.reset();
		}

		void on_game_shutdown() override
		{
			on_game_init();
		}

		void on_round_switch() override
		{
			const auto& timer = get_timer();
			const auto round = rounds::round_number;
			const auto time = std::chrono::duration_cast<std::chrono::milliseconds>(timer.accumulated_);
			const auto data = round_time_t{ round, time };

			if (rounds_being_tracked.contains(round))
			{
				times.emplace_back(data);
			}
		}

		void register_settings() override
		{
			game::funcs::Dvar_RegisterBool("pl_drawGt", false, game::structs::DVAR_ARCHIVE, "");
			game::funcs::Dvar_RegisterBool("pl_gtMilliseconds", true, game::structs::DVAR_ARCHIVE, "");
			game::funcs::Dvar_RegisterBool("pl_gtShadow", true, game::structs::DVAR_ARCHIVE, "");
			game::funcs::Dvar_RegisterString("pl_gtTimingMethod", "Level Time", game::structs::DVAR_ARCHIVE, "");
			game::funcs::Dvar_RegisterString("pl_gtFont", "Large", game::structs::DVAR_ARCHIVE, "");
			game::funcs::Dvar_RegisterString("pl_gtAlignment", "Left", game::structs::DVAR_ARCHIVE, "");
			game::funcs::Dvar_RegisterFloat("pl_gtScale", 1.0f, 0.5f, 2.0f, game::structs::DVAR_ARCHIVE, "");
			game::funcs::Dvar_RegisterColor("pl_gtColor", 1.0f, 1.0f, 1.0f, 1.0f, game::structs::DVAR_ARCHIVE, "");
			game::funcs::Dvar_RegisterFloat("pl_gtX", 10.0f, 0.0f,
				static_cast<float>(game::vars::vidConfig->displayWidth), game::structs::DVAR_ARCHIVE, "");
			game::funcs::Dvar_RegisterFloat("pl_gtY", 60.0f, 0.0f,
				static_cast<float>(game::vars::vidConfig->displayHeight), game::structs::DVAR_ARCHIVE, "");

			// category
			static auto* game_timer = new settings::Category("Game Timer");
			settings::register_category(game_timer);

			// disclaimer
			{
				static auto* info = new settings::Text(
					"Off-host timers require the updated plugin on the host and client."
					"\nOn coop games, you may have to fast restart in order for it to be accurate.",
					{
						1.0f,
						200.0f / 255.0f,
						55.0f / 255.0f,
						0.85f
					}
				);
				settings::register_setting(info, game_timer);
			}

			// toggle
			{
				draw_timer = new settings::Toggle("Enabled", "", "pl_drawGt");
				settings::register_setting(draw_timer, game_timer);
			}

			// milliseconds
			{
				draw_millis = new settings::Toggle("Milliseconds", "", "pl_gtMilliseconds");
				settings::register_setting(draw_millis, game_timer);
			}

			// shadow
			{
				draw_shadow = new settings::Toggle("Text Shadow", "", "pl_gtShadow");
				settings::register_setting(draw_shadow, game_timer);
			}

			// timing method
			{
				timing_method = new settings::Choice(
					"Timing Method", "",
					{
						"Level Time",
						"Player Control"
					},
					"pl_gtTimingMethod"
				);
				settings::register_setting(timing_method, game_timer);
			}

			// font
			{
				timer_font = new settings::Choice(
					"Font", "",
					{ "Debug (Large)", "Debug (Small)", "Console",
						"Extra Large", "Large", "Bold", "Normal", "Small" },
					"pl_gtFont"
				);
				settings::register_setting(timer_font, game_timer);
			}

			// anchor
			{
				timer_alignment = new settings::Choice(
					"Alignment", "",
					{
						"Left",
						"Center",
						"Right"
					},
					"pl_gtAlignment"
				);
				settings::register_setting(timer_alignment, game_timer);
			}

			// scale
			{
				timer_scale = new settings::PreciseSlider("Scale", "", "pl_gtScale", 0.1f, 0.5f);
				settings::register_setting(timer_scale, game_timer);
			}

			// x
			{
				timer_x = new settings::PreciseSlider("X Position", "", "pl_gtX");
				settings::register_setting(timer_x, game_timer);
			}

			// y
			{
				timer_y = new settings::PreciseSlider("Y Position", "", "pl_gtY");
				settings::register_setting(timer_y, game_timer);
			}

			// color
			{
				timer_color = new settings::Color("Color", "", "pl_gtColor");
				settings::register_setting(timer_color, game_timer);
			}

			initialized = true;
		}

		setting_priority settings_priority() const override
		{
			return setting_priority::game_timer;
		}
	};
}

REGISTER_COMPONENT(components::game_timer::component)
