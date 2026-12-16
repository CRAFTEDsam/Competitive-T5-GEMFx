#include <std_include.hpp>

#include "callbacks.hpp"
#include "round_timer.hpp"
#include "timer_sync.hpp"

#include <utils/timer.hpp>

namespace components::round_timer
{
	static settings::Toggle* draw_timer;
	static settings::Toggle* draw_millis;
	static settings::Toggle* draw_shadow;
	static settings::Choice* timer_font;
	static settings::Choice* timer_alignment;
	static settings::PreciseSlider* timer_scale;
	static settings::PreciseSlider* timer_x;
	static settings::PreciseSlider* timer_y;
	static settings::Color* timer_color;

	static utils::timer::Timer timer;
	bool initialized = false;

	namespace
	{
		bool round_active = false;
		std::chrono::milliseconds round_time{};

		void reset_round()
		{
			timer.stop();
			timer.reset();
			round_active = false;
			round_time = 0ms;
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

		void update_round_timer()
		{
			if (!round_active)
			{
				return;
			}

			// Timer accumulates on elapsed(), even when the HUD is hidden.
			round_time = timer.elapsed();
			if (!game::is_coop() && game::is_paused())
			{
				timer.pause();
			}
			else
			{
				timer.resume();
			}
		}

		void draw_round_timer()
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
				return;
			}

			// format the time
			const auto time_text = timer.format(elapsed(), draw_ms);

			// calculate the width
			const auto len = std::strlen(time_text.c_str());
			const auto text_width = static_cast<float>(game::funcs::R_TextWidth(time_text.c_str(), len, font));
			const auto final_width = text_width * scale;

			// factor in the anchor value
			apply_alignment(final_width, x);

			// draw game time
			game::drawing::text(
				time_text.c_str(),
				font,
				x,
				y * scale,
				scale,
				color,
				shadow
			);
		}
	}

	bool active()
	{
		return round_active;
	}

	std::chrono::milliseconds elapsed()
	{
		const auto* remote = timer_sync::remote();
		return remote ? remote->round : round_time;
	}

	class component final : public component_interface
	{
	public:
		void on_startup() override
		{
			callbacks::on_draw(draw_round_timer);
			callbacks::on_frame(update_round_timer);
		}

		void on_game_init() override
		{
			reset_round();
		}

		void on_game_shutdown() override
		{
			reset_round();
		}

		void on_round_start() override
		{
			round_active = true;
			round_time = 0ms;
			timer.start();
		}

		void on_round_end() override
		{
			if (!round_active)
			{
				return;
			}

			round_active = false;
			round_time = timer.elapsed();
			timer.stop();
		}

		void register_settings() override
		{
			game::funcs::Dvar_RegisterBool("pl_drawRt", false, game::structs::DVAR_ARCHIVE, "");
			game::funcs::Dvar_RegisterBool("pl_rtMilliseconds", true, game::structs::DVAR_ARCHIVE, "");
			game::funcs::Dvar_RegisterBool("pl_rtShadow", true, game::structs::DVAR_ARCHIVE, "");
			game::funcs::Dvar_RegisterString("pl_rtFont", "Large", game::structs::DVAR_ARCHIVE, "");
			game::funcs::Dvar_RegisterString("pl_rtAlignment", "Left", game::structs::DVAR_ARCHIVE, "");
			game::funcs::Dvar_RegisterFloat("pl_rtScale", 1.0f, 0.5f, 2.0f, game::structs::DVAR_ARCHIVE, "");
			game::funcs::Dvar_RegisterColor("pl_rtColor", 1.0f, 1.0f, 1.0f, 1.0f, game::structs::DVAR_ARCHIVE, "");
			game::funcs::Dvar_RegisterFloat("pl_rtX", 10.0f, 0.0f,
				static_cast<float>(game::vars::vidConfig->displayWidth), game::structs::DVAR_ARCHIVE, "");
			game::funcs::Dvar_RegisterFloat("pl_rtY", 105.0f, 0.0f,
				static_cast<float>(game::vars::vidConfig->displayHeight), game::structs::DVAR_ARCHIVE, "");

			// category
			static auto* category = new settings::Category("Round Timer");
			settings::register_category(category);

			// toggle
			{
				draw_timer = new settings::Toggle("Enabled", "", "pl_drawRt");
				settings::register_setting(draw_timer, category);
			}

			// milliseconds
			{
				draw_millis = new settings::Toggle("Milliseconds", "", "pl_rtMilliseconds");
				settings::register_setting(draw_millis, category);
			}

			// shadow
			{
				draw_shadow = new settings::Toggle("Text Shadow", "", "pl_rtShadow");
				settings::register_setting(draw_shadow, category);
			}

			// font
			{
				timer_font = new settings::Choice(
					"Font", "",
					{ "Debug (Large)", "Debug (Small)", "Console",
						"Extra Large", "Large", "Bold", "Normal", "Small" },
					"pl_rtFont"
				);
				settings::register_setting(timer_font, category);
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

					"pl_rtAlignment"
				);
				settings::register_setting(timer_alignment, category);
			}

			// scale
			{
				timer_scale = new settings::PreciseSlider("Scale", "", "pl_rtScale", 0.1f, 0.5f);
				settings::register_setting(timer_scale, category);
			}

			// x
			{
				timer_x = new settings::PreciseSlider("X Position", "", "pl_rtX");
				settings::register_setting(timer_x, category);
			}

			// y
			{
				timer_y = new settings::PreciseSlider("Y Position", "", "pl_rtY");
				settings::register_setting(timer_y, category);
			}

			// color
			{
				timer_color = new settings::Color("Color", "", "pl_rtColor");
				settings::register_setting(timer_color, category);
			}

			initialized = true;
		}

		setting_priority settings_priority() const override
		{
			return setting_priority::round_timer;
		}
	};
}

REGISTER_COMPONENT(components::round_timer::component)
