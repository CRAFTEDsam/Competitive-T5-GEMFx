#include <std_include.hpp>

#include "callbacks.hpp"
#include "graphics.hpp"
#include "overlay.hpp"

#include "gemfx/gemfx.hpp"
#include "gemfx/widgets.hpp"

namespace components::graphics
{
	namespace
	{
		settings::Category* graphics_category = nullptr;

		void register_dvars()
		{
			constexpr auto flags = game::structs::DVAR_ARCHIVE;

			game::funcs::Dvar_RegisterBool("pl_gemLiveApply", true, flags, "");
			game::funcs::Dvar_RegisterBool("pl_gemReloadKey", true, flags, "");
			game::funcs::Dvar_RegisterInt("pl_gemDelay", 250, 0, 2000, flags, "");
			game::funcs::Dvar_RegisterBool("pl_gemClearPause", true, flags, "");
			game::funcs::Dvar_RegisterString("pl_gemFolder", "", flags, "");
			game::funcs::Dvar_RegisterInt("pl_gemGemOff", 0, 0, 0x7FFFFFFF, flags, "");
			game::funcs::Dvar_RegisterInt("pl_gemSweetOff", 0, 0, 0x7FFFFFFF, flags, "");
		}

		void add_sections(settings::Category* category, const char* tab)
		{
			for (int i = 0; i < gemfx::section_count; i++)
			{
				if (std::strcmp(gemfx::sections[i].tab, tab) == 0)
				{
					settings::register_setting(new settings::GemfxSection(gemfx::sections[i]), category);
				}
			}
		}
	}

	bool hide_pause_dim()
	{
		return overlay::open
			&& graphics_category
			&& overlay::current_category == graphics_category
			&& game::get_dvar_bool("pl_gemClearPause");
	}

	class component final : public component_interface
	{
	public:
		void on_startup() override
		{
			register_dvars();

			// writes pending changes once the delay has passed, also while the menu is closed
			callbacks::on_frame(gemfx::tick);

			// pause again if the player leaves the Graphics tab while the game is running
			callbacks::on_frame([]
			{
				settings::run_switch_tick(overlay::open,
					overlay::open && graphics_category && overlay::current_category == graphics_category);
			});
		}

		void on_post_startup() override
		{
			gemfx::init();
		}

		void on_shutdown() override
		{
			gemfx::shutdown();
		}

		void register_settings() override
		{
			static auto* graphics = new settings::Category("Graphics");
			graphics_category = graphics;
			settings::register_category(graphics);

			settings::register_setting(new settings::Text(
				"Edits your GemFX preset live. GemFX must be installed next to the game (d3d9.dll and the GEMFX folder)."), graphics);
			settings::register_setting(new settings::Text(
				"Hover over any effect or option to see what it does and a rough FPS impact (Low, Medium, High or Extreme). "
				"The FPS ratings are estimates, not measurements, and change with your graphics card and resolution.",
				ImVec4(0.7f, 0.7f, 0.7f, 1.0f)), graphics);
			settings::register_setting(new settings::GemfxStatus(), graphics);
			settings::register_setting(new settings::GemfxKeyNotice(), graphics);
			settings::register_setting(new settings::GemfxBlurKey(), graphics);

			settings::register_setting(new settings::Separator("Live Apply"), graphics);

			settings::register_setting(new settings::Toggle(
				"Apply Changes Automatically",
				"On: changes are written a moment after you stop dragging a slider.\n"
				"Off: they wait until you click \"Apply Now\".",
				"pl_gemLiveApply"), graphics);

			settings::register_setting(new settings::Text(
				"To see your changes in real time: go into god mode first (type god in the console, if your game allows it), "
				"then use the switch below to unpause the game. Zombies can still attack you while the menu is open. "
				"The game pauses again if you move to another tab.",
				ImVec4(1.0f, 0.82f, 0.3f, 1.0f)), graphics);
			settings::register_setting(new settings::GemfxRunSwitch(), graphics);

			settings::register_setting(new settings::Toggle(
				"Hide Pause Dimming on This Tab",
				"The menu pauses the game, and the pause screen dims and blurs the picture.\n"
				"With this on, that dimming is removed while this tab is open so you can see what your changes do. "
				"It comes back on the other tabs and when the menu closes.",
				"pl_gemClearPause"), graphics);

			settings::register_setting(new settings::Toggle(
				"Press GemFX Reload Key",
				"After each change, press GemFX's reload key (Pause by default) so it re-reads the file.\n"
				"This only happens while this menu is open.\n\n"
				"Turn it off if GemFX turns out to reload by itself when the file changes.",
				"pl_gemReloadKey"), graphics);

			settings::register_setting(new settings::Slider(
				"Delay After Last Change (ms)",
				"Each reload makes GemFX recompile its shaders, so changes are grouped. "
				"Lower is snappier, higher means fewer reloads while dragging.",
				"pl_gemDelay", 25, 100), graphics);

			settings::register_setting(new settings::Separator("Presets"), graphics);
			settings::register_setting(new settings::GemfxPresets(), graphics);
			settings::register_setting(new settings::GemfxResetAll(), graphics);

			settings::register_setting(new settings::Separator("Base Look"), graphics);
			settings::register_setting(new settings::GemfxChoice(
				"Base Shader",
				"None turns the base look off. Realistic and TrueColor are GemFX's two base looks, each with its own settings below.\n\n"
				"FPS impact: None is free, Realistic and TrueColor are Medium (rough estimate, depends on your graphics card and resolution).",
				gemfx::L_BASE_MODE, { "None", "Realistic", "TrueColor" }), graphics);
			settings::register_setting(new settings::GemfxChoice(
				"Anti-Aliasing",
				"FXAA smooths jagged edges. x2 is stronger than x1.\n\n"
				"FPS impact: Off is free, FXAA x1 is Low, FXAA x2 is Low to Medium (rough estimate).",
				gemfx::L_AA_MODE, { "Off", "FXAA x1", "FXAA x2" }), graphics);
			add_sections(graphics, "Look");

			settings::register_setting(new settings::Separator("GemFX Shaders"), graphics);
			settings::register_setting(new settings::GemfxGroupSwitch(
				"GemFX Shaders On",
				"Turns every GemFX shader below off and on in one go, without touching SweetFX. "
				"Your individual choices are remembered, so switching back on restores exactly the effects that were on.",
				gemfx::group::gem), graphics);
			add_sections(graphics, "GEM Shaders");

			settings::register_setting(new settings::Separator("SweetFX"), graphics);
			settings::register_setting(new settings::GemfxGroupSwitch(
				"SweetFX On",
				"Turns every SweetFX effect below off and on in one go, without touching the GemFX shaders. "
				"Your individual choices are remembered, so switching back on restores exactly the effects that were on.",
				gemfx::group::sweet), graphics);
			add_sections(graphics, "SweetFX");

			settings::register_setting(new settings::Separator("Dirt Lens"), graphics);
			settings::register_setting(new settings::GemfxToggle("Enable Dirt Lens",
				"Draws a dirty lens texture over the picture, strongest around bright lights.\n\nFPS impact: Low (rough estimate).", gemfx::L_DIRT_ENABLE), graphics);
			settings::register_setting(new settings::GemfxToggle("Scratchy Overlay",
				"Uses the scratched version of the dirt textures instead of the clear one.", gemfx::L_DIRT_SCRATCHY), graphics);
			settings::register_setting(new settings::GemfxToggle("Adaptive",
				"Uses the adaptive version of the dirt textures.", gemfx::L_DIRT_ADAPTIVE), graphics);
			settings::register_setting(new settings::GemfxSlider(
				"Dirt Texture (1-32)",
				"Copies GEMFX\\Resources\\Textures\\Sources\\dirt_N.dds into place a moment after you stop dragging.",
				gemfx::L_DIRT_INDEX, 1, 32, 1), graphics);
			settings::register_setting(new settings::GemfxSlider("Dirt Strength", "How strong the dirt shows up.\n\nRange 0 to 300, default 150. Right-click to reset.", gemfx::L_DIRT_STRENGTH, 0, 300, 150), graphics);
			settings::register_setting(new settings::GemfxSlider("Overlay Strength", "How strong the dirt overlay texture is.\n\nRange 0 to 300, default 115. Right-click to reset.", gemfx::L_DIRT_OVERLAY, 0, 300, 115), graphics);

			settings::register_setting(new settings::Separator("Install"), graphics);
			settings::register_setting(new settings::GemfxInstall(), graphics);
			settings::register_setting(new settings::GemfxToggle(
				"Compatibility Mode",
				"GemFX's compatibility mode. Only enable it if GemFX has problems running.\n\n"
				"Restart the game after changing it.",
				gemfx::L_COMPAT), graphics);
			settings::register_setting(new settings::GemfxToggle(
				"Alternative Injection Method",
				"GemFX's alternative injection method, for use with tools such as ReShade.\n\n"
				"Restart the game after changing it.",
				gemfx::L_ALT_INJECT), graphics);
			settings::register_setting(new settings::Text(
				"If GemFX is in a different folder than the game exe, use the console: set pl_gemFolder \"C:\\path\\to\\folder\" and restart.",
				ImVec4(0.7f, 0.7f, 0.7f, 1.0f)), graphics);
		}

		setting_priority settings_priority() const override
		{
			return setting_priority::graphics;
		}
	};
}

REGISTER_COMPONENT(components::graphics::component)
