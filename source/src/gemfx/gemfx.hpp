#pragma once

// File-backed access to a GemFX install (https://www.gem-fx.tk).
//
// GemFX is a Direct3D9 proxy (d3d9.dll next to the game exe) that is configured through
// GEMFX\Presets\current\GEMFX_settings.cfg: 197 lines, one bare value per line, in the order
// the official GEMFX configurator writes them. Nothing in here hooks the game; it only reads and
// writes that file (and a few texture copies) and presses GemFX's own hotkeys.
namespace gemfx
{
	constexpr int LINE_COUNT = 197;

	constexpr int VK_F9_CODE = 120;
	constexpr int VK_F24_CODE = 135;	// no keyboard has one, so it can never clash with a menu key

	// 0-based line numbers in GEMFX_settings.cfg
	enum line_id : int
	{
		L_BASE_MODE = 0,		// 0 = none, 1 = Realistic, 2 = TrueColor
		L_DIRT_ENABLE = 8,
		L_AA_MODE = 15,			// 0 = off, 1 = FXAA x1, 2 = FXAA x2
		L_KEY_BLUR = 52,		// virtual-key code that toggles GemFX's Blur effect (72 = H, 75 = K)
		L_KEY_TOGGLE = 78,		// virtual-key code that toggles GemFX
		L_KEY_RELOAD = 79,		// virtual-key code that reloads shaders (19 = Pause)
		L_ALT_INJECT = 82,		// alternative injection method (for use with ReShade and similar)
		L_DIRT_STRENGTH = 191,
		L_DIRT_OVERLAY = 192,
		L_DIRT_INDEX = 193,		// 1..32 -> Resources\Textures\Sources\dirt_N.dds
		L_DIRT_SCRATCHY = 194,
		L_DIRT_ADAPTIVE = 195,
		L_COMPAT = 196
	};

	// lifecycle
	bool init();				// find the GEMFX folder and read the cfg (safe to call again)
	void shutdown();			// writes anything still pending
	bool ready();
	const std::string& status();
	std::filesystem::path root();

	// values
	int get(int line);
	void set(int line, int value);
	int default_value(int line);	// from Presets\default, 0 if missing

	// applying
	void tick();				// call every frame; writes the cfg after the debounce delay
	void apply_now();
	bool pending();
	void revert_to_session_start();

	// hotkeys
	// Switch a whole group of effects off and on without losing which ones were on.
	// The state is kept in an archived dvar, so it survives restarts.
	enum class group
	{
		gem,		// the "GEM Shaders" tab
		sweet,		// the "SweetFX" tab
	};

	bool group_on(group g);
	void set_group_on(group g, bool on);
	void clear_group_state();	// forget what was switched off, used after a preset or reset

	bool effects_on();
	bool can_toggle_effects();	// false when the toggle key is F9 (it would also open this menu) or GemFX is not loaded
	void set_effects_on(bool on);
	bool toggle_key_conflicts();
	bool move_toggle_key_off_f9();	// rewrites the cfg; takes effect on the next game launch

	// presets (GEMFX\Presets\<name>\GEMFX_settings.cfg)
	std::vector<std::string> list_presets();
	bool save_preset(const std::string& name);
	bool load_preset(const std::string& name);

	// d3d9.dll <-> d3d9.off, needs a restart
	bool installed();
	bool set_installed(bool enabled);
}
