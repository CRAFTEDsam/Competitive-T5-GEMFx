#include <std_include.hpp>

#include "callbacks.hpp"
#include "box_restart.hpp"
#include "dvars.hpp"

namespace components::trackers
{
	static game::structs::dvar_s* pl_debugInfoX;
	static game::structs::dvar_s* pl_debugInfoY;

#ifdef ILLEGAL_TRACKERS
	static game::structs::dvar_s* pl_dropsGrabbed;
	static game::structs::dvar_s* pl_drawClaymores;
#endif
	static game::structs::dvar_s* pl_drawHitsRemaining;

	utils::hook::detour cg_draw_fps_hook;
#ifdef ILLEGAL_TRACKERS
	int powerups_grabbed = 0;
#endif

	namespace
	{
	#ifdef ILLEGAL_TRACKERS
		// TODO: get the structs for this, still untested but should work (in theory)
		int get_claymore_count()
		{
			auto* gentities = reinterpret_cast<gentity_s*>(0x1A7981C);
			auto num_entities = *game::vars::num_entities;
			int clay_count = 0;

			for (int i = 0; i < num_entities; ++i)
			{
				auto ent = &gentities[i];

				if (!ent->r.inuse)
				{
					continue;
				}

				const auto* model_name = game::funcs::SL_ConvertToString(ent->model);
				if (!model_name)
				{
					continue;
				}

				// TODO: verify this name
				if (utils::string::compare(model_name, "weapon_claymore_no_legs"))
				{
					clay_count++;
				}
			}

			return clay_count;
		}
	#endif

		int get_hits_remaining()
		{
			const auto variables = game::get_free_variables();
			return static_cast<int>(variables / 9.25);
		}

		void draw_trackers(float& y)
		{
			const auto show_labels = game::get_dvar_bool("cg_drawFPSLabels");

		#ifdef ILLEGAL_TRACKERS
			if (const int count = box_restart::displayed_restarts())
			{
				y += game::drawing::debug_line(std::format("box restarts: {}", count), y);
			}
		#endif

		#ifdef ILLEGAL_TRACKERS
			if (game::get_dvar_bool("pl_dropsGrabbed"))
			{
				const auto text = show_labels
					? powerups_grabbed == 1
					? std::format("{} drop grabbed", powerups_grabbed)
					: std::format("{} drops grabbed", powerups_grabbed)
					: std::format("{}", powerups_grabbed);
				y += game::drawing::debug_line(text, y);
			}

			if (game::get_dvar_bool("pl_drawClaymores"))
			{
				const auto clays = get_claymore_count();
				const auto text = show_labels
					? clays == 1
					? std::format("{} claymore", clays)
					: std::format("{} claymores", clays)
					: std::format("{}", clays);
				y += game::drawing::debug_line(text, y);
			}
		#endif

			if (game::get_dvar_bool("pl_drawHitsRemaining"))
			{
				const auto hits = get_hits_remaining();
				const auto text = show_labels
					? hits == 1
					? std::format("{} hit left", hits)
					: std::format("{} hits left", hits)
					: std::format("{}", hits);
				y += game::drawing::debug_line(text, y);
			}

			// campaign speedruns require this information
			// doa might also require it soon
			if (game::get_game_type() == game::GAMETYPE_SP
				|| game::get_game_type() == game::GAMETYPE_ZT)
			{
				const auto fov = game::get_dvar_float("cg_fov");
				const auto fov_min = game::get_dvar_float("cg_fovMin");
				const auto fov_scale = game::get_dvar_float("cg_fovScale");

				const auto text = std::format("{:.2f}, {:.2f}, {:.2f}", fov, fov_scale, fov_min);
				y += game::drawing::debug_line(text.c_str(), y);
			}
		}

		float cg_draw_fps_stub(int localClientNum, const game::structs::ScreenPlacement* scrPlace,
			float y, game::structs::meminfo_t* meminfo)
		{
			if (game::get_dvar_int("cg_drawFPS") > 0
				|| game::get_game_type() == game::GAMETYPE_SP)
			{
				y = cg_draw_fps_hook.invoke<float>(localClientNum, scrPlace, y, meminfo);
			}

			// don't draw for non-host players
			if (game::is_non_host())
			{
				return y;
			}

			draw_trackers(y);
			return y;
		}
	}

	class component final : public component_interface
	{
	public:
		void on_startup() override
		{
			cg_draw_fps_hook.create(game::funcs::CG_DrawFPS, cg_draw_fps_stub);

			// force CG_DrawFps to always run
			utils::hook::nop(0x5BF13C, 2);
			utils::hook::nop(0x5BF148, 2);

		#ifdef ILLEGAL_TRACKERS
			// notify listener for powerup grab
			callbacks::on_gsc_notify("powerup_grabbed", []
			{
				powerups_grabbed++;
			});
		#endif

			pl_debugInfoX = game::funcs::Dvar_RegisterFloat("pl_debugInfoX", 0.0f, -200.0f, 640.0f, game::structs::DVAR_ARCHIVE, "");
			pl_debugInfoY = game::funcs::Dvar_RegisterFloat("pl_debugInfoY", 16.0f, 16.0f, 640.0f, game::structs::DVAR_ARCHIVE, "");

			pl_drawHitsRemaining = game::funcs::Dvar_RegisterBool("pl_drawHitsRemaining", false, game::structs::DVAR_ARCHIVE, "");
			game::funcs::Dvar_RegisterBool("pl_showRoundSph", false, game::structs::DVAR_ARCHIVE, "");
			game::funcs::Dvar_RegisterBool("pl_showRoundZombies", false, game::structs::DVAR_ARCHIVE, "");
		#ifdef ILLEGAL_TRACKERS
			pl_dropsGrabbed = game::funcs::Dvar_RegisterBool("pl_dropsGrabbed", false, game::structs::DVAR_ARCHIVE, "");
			pl_drawClaymores = game::funcs::Dvar_RegisterBool("pl_drawClaymores", false, game::structs::DVAR_ARCHIVE, "");
		#endif

			// cg_debugInfoCornerOffset
			dvars::register_sync<game::vec2_t>("cg_debugInfoCornerOffset", []
			{
				const auto x = game::get_dvar_float("pl_debugInfoX");
				const auto y = game::get_dvar_float("pl_debugInfoY");
				return game::vec2_t{ x, y };
			});
		}

	#ifdef ILLEGAL_TRACKERS
		void on_round_start() override
		{
			powerups_grabbed = 0;
		}

		void on_game_init() override
		{
			powerups_grabbed = 0;
		}

		void on_game_shutdown() override
		{
			powerups_grabbed = 0;
		}
	#endif

		void register_settings() override
		{
			static auto* trackers = new settings::Category("Trackers");
			settings::register_category(trackers);

			// pluto
			{
				static auto* pluto_sep = new settings::Separator("Plutonium Trackers");
				settings::register_setting(pluto_sep, trackers);

				// reset
				{
					static auto* draw_reset = new settings::Toggle(
						"Reset/Black Screen",

						"Will display the following information:"
						"\n- Current accumulated entities count"
						"\n- Estimated time until reset occurs"
						"\n- Time the server has been alive for"
						"\n- Frame time, useful for the 25 day black screen",

						"cg_drawReset"
					);
					settings::register_setting(draw_reset, trackers);
				}

				// hunk
				{
					static auto* draw_mem_usage = new settings::Toggle(
						"Memory Usage (Hunk Error)",

						"Will display the following information:"
						"\n- Hunk high value"
						"\n- Hunk low value"
						"\n- Current MB in use"
						"\n- Peak MB used by the game",

						"cg_drawMemUsage"
					);
					settings::register_setting(draw_mem_usage, trackers);
				}

				// anims
				{
					static auto* draw_anim_usage = new settings::Toggle(
						"Anim Usage",

						"Will display the following information:"
						"\n- g_xAnimInfo value"
						"\n- g_xAnimInfo value peak",

						"cg_drawAnimInfo"
					);
					settings::register_setting(draw_anim_usage, trackers);
				}

				// entities
				{
					static auto* draw_ent_usage = new settings::Toggle(
						"Entity Usage (G_Spawn Error)",

						"Will display the following information:"
						"\n- Fake entities value"
						"\n- Fake entities value peak"
						"\n- Current entities count"
						"\n- Current entities count peak"
						"\n- Current entity handles value"
						"\n- Entity handles value peak"
						"\n- Current snapshot entities",

						"cg_drawEntityUsage"
					);
					settings::register_setting(draw_ent_usage, trackers);
				}

				// variables
				{
					static auto* draw_script_usage = new settings::Toggle(
						"Script Usage (Box Error)",

						"Will display the following information:"
						"\n- Current GSC parent variables"
						"\n- GSC parent variables peak"
						"\n- Current GSC child variables"
						"\n- GSC child variables peak"
						"\n- Current GSC threads count"
						"\n- Current CSC parent variables"
						"\n- CSC parent variables peak"
						"\n- Current CSC child variables"
						"\n- CSC child variables peak"
						"\n- Current CSC threads count",

						"cg_drawScriptUsage"
					);
					settings::register_setting(draw_script_usage, trackers);
				}

				// velocity
				{
					static auto* velocity = new settings::Toggle(
						"Player Velocity",
						"",
						"cg_drawVelocity"
					);
					settings::register_setting(velocity, trackers);
				}

				// view angles
				{
					static auto* view_angles = new settings::Toggle(
						"View Angles",
						"If the middle value reaches a certain amount, you will be unable to turn.\n"
						"You can also reset it back to 0 by clicking the \"Reset View Angles\" button.",
						"cg_drawViewAngles"
					);
					settings::register_setting(view_angles, trackers);
				}

				// memtree
				{
					static auto* draw_string_usage = new settings::Slider(
						"String Usage (Memtree Error)",

						"Will display the following information:"
						"\n- 0: Nothing"
						"\n- 1: Peak client/server memtree values"
						"\n- 2: Client/server memtree values, plus peak values",

						"cg_drawStringUsage"
					);
					settings::register_setting(draw_string_usage, trackers);
				}

				// reset
				{
					static auto* reset_view_angles = new settings::Button(
						"Reset View Angles",
						"When you click this, you will be turned around, so be careful when unpausing.",
						[] {
							*game::vars::h_viewangle = 0.0f;
						}
					);
					settings::register_setting(reset_view_angles, trackers);
				}
			}

			// plugin
			{
				static auto* ct5_sep = new settings::Separator("Plugin Trackers");
				settings::register_setting(ct5_sep, trackers);

				// disclaimer
				{
					static auto* info = new settings::Text(
						"Disclaimer: Some trackers will not work for offhost players.",
						{
							1.0f,
							200.0f / 255.0f,
							55.0f / 255.0f,
							0.85f
						}
					);
					settings::register_setting(info, trackers);
				}

			#ifdef ILLEGAL_TRACKERS
				// drops grabbed counter
				{
					static auto* drops_grabbed = new settings::Toggle(
						"Drops Grabbed",
						"This will display the amount of drops that have been grabbed on the current round.",
						"pl_dropsGrabbed"
					);
					settings::register_setting(drops_grabbed, trackers);
				}

				// claymores counter
				{
					static auto* claymores = new settings::Toggle(
						"Claymores Counter",
						"This will display the amount of claymores that are on the map.",
						"pl_drawClaymores"
					);
					settings::register_setting(claymores, trackers);
				}
			#endif

				// hits remaining estimate
				{
					static auto* hits_remaining = new settings::Toggle(
						"Box Hits Remaining",
						"Displays the amount of box hits that are left in your game.",
						"pl_drawHitsRemaining"
					);
					settings::register_setting(hits_remaining, trackers);
				}

				{
					static auto* round_sph = new settings::Toggle(
						"Round SPH",
						"Show seconds per horde to all players at the end of each normal round. "
						"Only the host controls this message. The Cheat Sheet always records round SPH.",
						"pl_showRoundSph"
					);
					settings::register_setting(round_sph, trackers);
				}

				{
					static auto* round_zombies = new settings::Toggle(
						"Round Zombie Count",
						"Show how many zombies are in the round at the start of each normal round. "
						"Once a round has a full horde of 24 or more, it is shown as hordes instead. "
						"Only the host controls this message.",
						"pl_showRoundZombies"
					);
					settings::register_setting(round_zombies, trackers);
				}
			}

			// cg_draws
			{
				static auto* debug_info_sep = new settings::Separator("Tracker Options");
				settings::register_setting(debug_info_sep, trackers);

				// debug info labels
				{
					static auto* info_labels = new settings::Toggle(
						"Tracker Labels",
						"Allows for toggling of labels from cg_drawFPS, cg_drawReset, etc.",
						"cg_drawFPSLabels"
					);
					settings::register_setting(info_labels, trackers);
				}

				// debug info position
				{
					static auto* debug_info_x = new settings::PreciseSlider(
						"Trackers X Offset",
						"",
						"pl_debugInfoX"
					);
					settings::register_setting(debug_info_x, trackers);

					static auto* debug_info_y = new settings::PreciseSlider(
						"Tracker Y Offset",
						"",
						"pl_debugInfoY"
					);
					settings::register_setting(debug_info_y, trackers);
				}
			}
		}

		setting_priority settings_priority() const override
		{
			return setting_priority::trackers;
		}
	};
}

REGISTER_COMPONENT(components::trackers::component)
