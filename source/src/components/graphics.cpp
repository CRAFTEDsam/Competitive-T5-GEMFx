#include <std_include.hpp>

#include "callbacks.hpp"

#include "gemfx/gemfx.hpp"
#include "gemfx/widgets.hpp"

namespace components::graphics
{
	namespace
	{
		void register_dvars()
		{
			constexpr auto flags = game::structs::DVAR_ARCHIVE;

			game::funcs::Dvar_RegisterBool("pl_gemLiveApply", true, flags, "");
			game::funcs::Dvar_RegisterBool("pl_gemReloadKey", true, flags, "");
			game::funcs::Dvar_RegisterInt("pl_gemDelay", 250, 0, 2000, flags, "");
			game::funcs::Dvar_RegisterString("pl_gemFolder", "", flags, "");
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

	class component final : public component_interface
	{
	public:
		void on_startup() override
		{
			register_dvars();

			// writes pending changes once the delay has passed, also while the menu is closed
			callbacks::on_frame(gemfx::tick);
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
			settings::register_category(graphics);

			settings::register_setting(new settings::Text(
				"Edits your GemFX preset live. GemFX must be installed next to the game (d3d9.dll and the GEMFX folder)."), graphics);
			settings::register_setting(new settings::GemfxStatus(), graphics);
			settings::register_setting(new settings::GemfxKeyNotice(), graphics);

			settings::register_setting(new settings::Separator("Live Apply"), graphics);

			settings::register_setting(new settings::Toggle(
				"Apply Changes Automatically",
				"On: changes are written a moment after you stop dragging a slider.\n"
				"Off: they wait until you click \"Apply Now\".",
				"pl_gemLiveApply"), graphics);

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
				"Base Shader", "", gemfx::L_BASE_MODE, { "None", "Realistic", "TrueColor" }), graphics);
			settings::register_setting(new settings::GemfxChoice(
				"Anti-Aliasing", "", gemfx::L_AA_MODE, { "Off", "FXAA x1", "FXAA x2" }), graphics);
			add_sections(graphics, "Look");

			settings::register_setting(new settings::Separator("GemFX Shaders"), graphics);
			add_sections(graphics, "GEM Shaders");

			settings::register_setting(new settings::Separator("SweetFX"), graphics);
			add_sections(graphics, "SweetFX");

			settings::register_setting(new settings::Separator("Dirt Lens"), graphics);
			settings::register_setting(new settings::GemfxToggle("Enable Dirt Lens", "", gemfx::L_DIRT_ENABLE), graphics);
			settings::register_setting(new settings::GemfxToggle("Scratchy Overlay", "", gemfx::L_DIRT_SCRATCHY), graphics);
			settings::register_setting(new settings::GemfxToggle("Adaptive", "", gemfx::L_DIRT_ADAPTIVE), graphics);
			settings::register_setting(new settings::GemfxSlider(
				"Dirt Texture (1-32)",
				"Copies GEMFX\\Resources\\Textures\\Sources\\dirt_N.dds into place a moment after you stop dragging.",
				gemfx::L_DIRT_INDEX, 1, 32, 1), graphics);
			settings::register_setting(new settings::GemfxSlider("Dirt Strength", "", gemfx::L_DIRT_STRENGTH, 0, 300, 150), graphics);
			settings::register_setting(new settings::GemfxSlider("Overlay Strength", "", gemfx::L_DIRT_OVERLAY, 0, 300, 115), graphics);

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
