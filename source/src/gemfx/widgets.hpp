#pragma once

#include "table.hpp"

// Settings whose value lives in GemFX's cfg file instead of a game dvar.
// They derive from settings::Setting with no dvar, exactly like Button and Separator do,
// so the overlay's tab layout, search box and "Reset Tab Settings" treat them like any other setting.
namespace settings
{
	class GemfxToggle final : public Setting
	{
	public:
		GemfxToggle(const std::string name, const std::string description, const int line, const layout_type layout = layout_type::HALF)
			: Setting(name, description, ""), line_(line)
		{
			this->has_dvar_ = false;
			this->layout_ = layout;
		}

		void draw_ui_component() override;
		void reset() override;

	private:
		int line_;
	};

	class GemfxSlider final : public Setting
	{
	public:
		GemfxSlider(const std::string name, const std::string description, const int line, const int min, const int max, const int def)
			: Setting(name, description, ""), line_(line), min_(min), max_(max), def_(def)
		{
			this->has_dvar_ = false;
		}

		void draw_ui_component() override;
		void reset() override;

	private:
		int line_;
		int min_;
		int max_;
		int def_;
	};

	// a short list of exclusive options stored as 0, 1, 2 ... on one cfg line
	class GemfxChoice final : public Setting
	{
	public:
		GemfxChoice(const std::string name, const std::string description, const int line, const std::vector<const char*> labels)
			: Setting(name, description, ""), line_(line), labels_(labels)
		{
			this->has_dvar_ = false;
		}

		void draw_ui_component() override;
		void reset() override;

	private:
		int line_;
		std::vector<const char*> labels_;
	};

	// one GemFX / SweetFX effect: an enable box plus a collapsible list of its sliders
	class GemfxSection final : public Setting
	{
	public:
		GemfxSection(const gemfx::section_def& def)
			: Setting(def.name, "", ""), def_(def)
		{
			this->has_dvar_ = false;
		}

		void draw_ui_component() override;
		void reset() override;

	private:
		const gemfx::section_def& def_;
	};

	// effects on/off, apply state and the buttons that act on the whole file
	class GemfxStatus final : public Setting
	{
	public:
		GemfxStatus() : Setting("GemFX status", "", "")
		{
			this->has_dvar_ = false;
			this->filterable_ = false;
		}

		void draw_ui_component() override;
		void reset() override;
	};

	// warns when GemFX's toggle key is F9, the key that opens this menu
	class GemfxKeyNotice final : public Setting
	{
	public:
		GemfxKeyNotice() : Setting("GemFX key notice", "", "")
		{
			this->has_dvar_ = false;
			this->filterable_ = false;
		}

		void draw_ui_component() override;
		void reset() override {}
	};

	class GemfxPresets final : public Setting
	{
	public:
		GemfxPresets() : Setting("Presets", "", "")
		{
			this->has_dvar_ = false;
		}

		void draw_ui_component() override;
		void reset() override {}

	private:
		int index_ = -1;
		char name_[64] = "";
	};

	class GemfxInstall final : public Setting
	{
	public:
		GemfxInstall() : Setting("GemFX installed", "Renames d3d9.dll to d3d9.off (and back). Needs a game restart.", "")
		{
			this->has_dvar_ = false;
		}

		void draw_ui_component() override;
		void reset() override {}

	private:
		std::string message_;
	};

	class GemfxResetAll final : public Setting
	{
	public:
		GemfxResetAll() : Setting("Reset All GemFX Settings", "", "")
		{
			this->has_dvar_ = false;
		}

		void draw_ui_component() override;
		void reset() override {}

	private:
		bool confirm_ = false;
	};

	// one switch for a whole group of effects (all GemFX shaders, or all SweetFX)
	class GemfxGroupSwitch final : public Setting
	{
	public:
		GemfxGroupSwitch(const std::string name, const std::string description, const gemfx::group group)
			: Setting(name, description, ""), group_(group)
		{
			this->has_dvar_ = false;
		}

		void draw_ui_component() override;
		void reset() override {}

	private:
		gemfx::group group_;
	};

	// Unpauses the game while the menu is open on this tab, so the picture moves while you edit.
	class GemfxRunSwitch final : public Setting
	{
	public:
		GemfxRunSwitch() : Setting("Keep Game Running While Editing", "", "")
		{
			this->has_dvar_ = false;
		}

		void draw_ui_component() override;
		void reset() override {}
	};

	// Puts the game back on pause if the player leaves the Graphics tab while it is running.
	// on_graphics_tab: the ct5 menu is open on the Graphics tab right now.
	void run_switch_tick(bool menu_open, bool on_graphics_tab);

	// the H hotkey that switches GemFX's Blur effect on and off; off by default so the menu is the only control
	class GemfxBlurKey final : public Setting
	{
	public:
		GemfxBlurKey() : Setting("Blur Hotkey (H)", "", "")
		{
			this->has_dvar_ = false;
		}

		void draw_ui_component() override;
		void reset() override {}
	};
}
