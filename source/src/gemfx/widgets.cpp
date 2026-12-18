#include <std_include.hpp>

#include "overlay/style.hpp"
#include "gemfx.hpp"
#include "widgets.hpp"
#include "info.hpp"
#include "table.hpp"

namespace settings
{
	namespace
	{
		bool usable()
		{
			return gemfx::ready();
		}

		// hover text for the item that was just drawn
		void tip(const std::string& text)
		{
			if (!text.empty() && ImGui::IsItemHovered())
			{
				ImGui::PushTextWrapPos(::overlay::style::scaled(420.0f));
				ImGui::SetTooltip("%s", text.c_str());
				ImGui::PopTextWrapPos();
			}
		}

		std::string toggle_tip(const int line)
		{
			const auto* help = gemfx::line_help(line);
			return help ? help : "";
		}
	}

	// ---------------------------------------------------------------------- toggle
	void GemfxToggle::draw_ui_component()
	{
		if (!usable())
		{
			return;
		}

		auto value = gemfx::get(this->line_) != 0;
		if (ImGui::Checkbox(this->get_name().c_str(), &value))
		{
			gemfx::set(this->line_, value ? 1 : 0);
		}

		// ct5 shows the description itself when there is one
		if (this->get_description().empty())
		{
			tip(toggle_tip(this->line_));
		}
	}

	void GemfxToggle::reset()
	{
		// Intentionally empty: ct5's "Reset Tab Settings" must not touch GemFX.
		// Use "Reset All GemFX Settings" on this tab instead.
	}

	// ---------------------------------------------------------------------- slider
	void GemfxSlider::draw_ui_component()
	{
		if (!usable())
		{
			return;
		}

		auto value = std::clamp(gemfx::get(this->line_), this->min_, this->max_);
		const auto id = "##_" + this->get_id();

		ImGui::PushItemWidth(::overlay::style::scaled(COMPONENT_WIDTH));
		if (ImGui::SliderInt(id.c_str(), &value, this->min_, this->max_))
		{
			gemfx::set(this->line_, value);
		}
		ImGui::PopItemWidth();

		if (ImGui::IsItemClicked(ImGuiMouseButton_Right))
		{
			gemfx::set(this->line_, this->def_);
		}

		if (this->get_description().empty())
		{
			tip(gemfx::line_tooltip(this->line_, this->min_, this->max_, this->def_));
		}

		ImGui::SameLine();
		ImGui::TextUnformatted(this->get_name().c_str());
	}

	void GemfxSlider::reset()
	{
		// Intentionally empty: ct5's "Reset Tab Settings" must not touch GemFX.
		// Use "Reset All GemFX Settings" on this tab instead.
	}

	// ---------------------------------------------------------------------- choice
	void GemfxChoice::draw_ui_component()
	{
		if (!usable())
		{
			return;
		}

		ImGui::TextUnformatted(this->get_name().c_str());

		auto index = std::clamp(gemfx::get(this->line_), 0, static_cast<int>(this->labels_.size()) - 1);
		const auto id = "##_" + this->get_id() + "_combo";

		ImGui::PushItemWidth(::overlay::style::scaled(COMPONENT_WIDTH));
		if (ImGui::Combo(id.c_str(), &index, this->labels_.data(), static_cast<int>(this->labels_.size())))
		{
			gemfx::set(this->line_, index);
		}
		ImGui::PopItemWidth();
	}

	void GemfxChoice::reset()
	{
		// Intentionally empty: ct5's "Reset Tab Settings" must not touch GemFX.
		// Use "Reset All GemFX Settings" on this tab instead.
	}

	// ---------------------------------------------------------------------- section
	void GemfxSection::draw_ui_component()
	{
		if (!usable())
		{
			return;
		}

		const auto& d = this->def_;
		ImGui::PushID(&d);

		const auto has_body = d.slider_count > 0 || d.toggle_count > 0;

		const auto group_switched_off = (std::strcmp(d.tab, "GEM Shaders") == 0 && !gemfx::group_on(gemfx::group::gem))
			|| (std::strcmp(d.tab, "SweetFX") == 0 && !gemfx::group_on(gemfx::group::sweet));

		auto draw_enable = [&](const char* label)
		{
			auto on = gemfx::get(d.enable_line) != 0;
			ImGui::BeginDisabled(group_switched_off);
			if (ImGui::Checkbox(label, &on))
			{
				gemfx::set(d.enable_line, on ? 1 : 0);
			}
			ImGui::EndDisabled();
		};

		if (d.enable_line >= 0 && !has_body)
		{
			draw_enable(d.name);
			tip(gemfx::effect_tooltip(d.name));
			ImGui::PopID();
			return;
		}

		std::string title = d.name;
		if (d.mode_required >= 0)
		{
			title += gemfx::get(gemfx::L_BASE_MODE) == d.mode_required ? "  (active)" : "  (not selected)";
		}

		if (d.enable_line >= 0)
		{
			draw_enable("##enable");
			tip(gemfx::effect_tooltip(d.name));
			ImGui::SameLine();
		}

		const auto open = ImGui::CollapsingHeader(title.c_str());
		tip(gemfx::effect_tooltip(d.name));

		if (open)
		{
			ImGui::Indent();

			for (int i = 0; i < d.toggle_count; i++)
			{
				const auto& t = d.toggles[i];
				ImGui::PushID(t.line);

				auto on = gemfx::get(t.line) != 0;
				if (ImGui::Checkbox(t.label, &on))
				{
					gemfx::set(t.line, on ? 1 : 0);
				}

				tip(toggle_tip(t.line));

				ImGui::PopID();
			}

			for (int i = 0; i < d.slider_count; i++)
			{
				const auto& s = d.sliders[i];
				ImGui::PushID(s.line);

				auto value = std::clamp(gemfx::get(s.line), s.min, s.max);
				ImGui::PushItemWidth(::overlay::style::scaled(COMPONENT_WIDTH));
				if (ImGui::SliderInt("##v", &value, s.min, s.max))
				{
					gemfx::set(s.line, value);
				}
				ImGui::PopItemWidth();

				if (ImGui::IsItemClicked(ImGuiMouseButton_Right))
				{
					gemfx::set(s.line, s.def);
				}

				tip(gemfx::line_tooltip(s.line, s.min, s.max, s.def));

				ImGui::SameLine();
				ImGui::TextUnformatted(s.label);
				ImGui::PopID();
			}

			ImGui::Unindent();
		}

		ImGui::PopID();
	}

	void GemfxSection::reset()
	{
		// Intentionally empty: ct5's "Reset Tab Settings" must not touch GemFX.
		// Use "Reset All GemFX Settings" on this tab instead.
	}

	// ---------------------------------------------------------------------- status
	void GemfxStatus::draw_ui_component()
	{
		if (!usable())
		{
			ImGui::TextWrapped("%s", gemfx::status().c_str());
			return;
		}

		auto effects = gemfx::effects_on();
		ImGui::BeginDisabled(!gemfx::can_toggle_effects());
		if (ImGui::Checkbox("GemFX effects on", &effects))
		{
			gemfx::set_effects_on(effects);
		}
		ImGui::EndDisabled();

		if (ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenDisabled))
		{
			ImGui::SetTooltip(gemfx::can_toggle_effects()
				? "Switches every GemFX effect off and on so you can compare."
				: "Unavailable: GemFX was not loaded at launch, or its toggle key is still F9 (see the notice below).");
		}

		if (gemfx::pending())
		{
			const auto live = game::get_dvar_bool("pl_gemLiveApply");
			ImGui::TextColored(ImVec4(1.0f, 0.82f, 0.3f, 1.0f), "%s", live ? "Applying..." : "Changes waiting - click Apply Now.");
		}
		else
		{
			ImGui::TextDisabled("%s", gemfx::status().c_str());
		}

		using ::overlay::style::scaled;
		if (ImGui::Button("Apply Now", ImVec2(scaled(120), scaled(26))))
		{
			gemfx::apply_now();
		}

		ImGui::SameLine();
		if (ImGui::Button("Revert to Game Start", ImVec2(scaled(170), scaled(26))))
		{
			gemfx::revert_to_session_start();
		}
	}

	void GemfxStatus::reset()
	{
		// nothing of its own to reset
	}

	// ---------------------------------------------------------------------- key notice
	void GemfxKeyNotice::draw_ui_component()
	{
		if (!usable() || !gemfx::toggle_key_conflicts())
		{
			return;
		}

		ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 0.75f, 0.3f, 1.0f));
		ImGui::TextWrapped(
			"GemFX's own toggle key is F9, the same key that opens this menu, so pressing it does both. "
			"Move GemFX's key to F24 (a key no keyboard has) and restart the game.");
		ImGui::PopStyleColor();

		using ::overlay::style::scaled;
		if (ImGui::Button("Move GemFX Toggle Key to F24", ImVec2(scaled(250), scaled(26))))
		{
			gemfx::move_toggle_key_off_f9();
		}
	}

	// ---------------------------------------------------------------------- presets
	void GemfxPresets::draw_ui_component()
	{
		if (!usable())
		{
			return;
		}

		const auto presets = gemfx::list_presets();
		const auto* preview = (this->index_ >= 0 && this->index_ < static_cast<int>(presets.size()))
			? presets[this->index_].c_str()
			: "Choose a preset...";

		ImGui::TextUnformatted("GemFX Presets");

		ImGui::PushItemWidth(::overlay::style::scaled(COMPONENT_WIDTH));
		if (ImGui::BeginCombo("##_gemfx_presets", preview))
		{
			for (int i = 0; i < static_cast<int>(presets.size()); i++)
			{
				if (ImGui::Selectable(presets[i].c_str(), i == this->index_))
				{
					this->index_ = i;
				}
			}

			ImGui::EndCombo();
		}
		ImGui::PopItemWidth();

		using ::overlay::style::scaled;
		ImGui::SameLine();
		if (ImGui::Button("Load", ImVec2(scaled(80), scaled(24))) && this->index_ >= 0 && this->index_ < static_cast<int>(presets.size()))
		{
			gemfx::load_preset(presets[this->index_]);
		}

		ImGui::PushItemWidth(scaled(COMPONENT_WIDTH));
		ImGui::InputTextWithHint("##_gemfx_preset_name", "New preset name", this->name_, sizeof(this->name_));
		ImGui::PopItemWidth();

		ImGui::SameLine();
		if (ImGui::Button("Save As", ImVec2(scaled(80), scaled(24))))
		{
			gemfx::save_preset(this->name_);
		}
	}

	// ---------------------------------------------------------------------- install
	void GemfxInstall::draw_ui_component()
	{
		auto installed = gemfx::installed();
		if (ImGui::Checkbox("GemFX enabled (restart the game to apply)", &installed))
		{
			this->message_ = gemfx::set_installed(installed)
				? "Done. Restart the game for this to take effect."
				: "Could not rename d3d9.dll / d3d9.off.";
		}

		if (!this->message_.empty())
		{
			ImGui::TextWrapped("%s", this->message_.c_str());
		}
	}
}

namespace settings
{
	namespace
	{
		void reset_everything_to_defaults()
		{
			// base look and anti-aliasing
			gemfx::set(gemfx::L_BASE_MODE, gemfx::default_value(gemfx::L_BASE_MODE));
			gemfx::set(gemfx::L_AA_MODE, gemfx::default_value(gemfx::L_AA_MODE));

			// every slider, toggle and enable switch in the sections
			for (int s = 0; s < gemfx::section_count; s++)
			{
				const auto& d = gemfx::sections[s];

				if (d.enable_line >= 0)
				{
					gemfx::set(d.enable_line, gemfx::default_value(d.enable_line));
				}

				for (int i = 0; i < d.toggle_count; i++)
				{
					gemfx::set(d.toggles[i].line, d.toggles[i].def);
				}

				for (int i = 0; i < d.slider_count; i++)
				{
					gemfx::set(d.sliders[i].line, d.sliders[i].def);
				}
			}

			// dirt lens
			gemfx::set(gemfx::L_DIRT_ENABLE, gemfx::default_value(gemfx::L_DIRT_ENABLE));
			gemfx::set(gemfx::L_DIRT_SCRATCHY, gemfx::default_value(gemfx::L_DIRT_SCRATCHY));
			gemfx::set(gemfx::L_DIRT_ADAPTIVE, gemfx::default_value(gemfx::L_DIRT_ADAPTIVE));
			gemfx::set(gemfx::L_DIRT_STRENGTH, 150);
			gemfx::set(gemfx::L_DIRT_OVERLAY, 115);
			gemfx::set(gemfx::L_DIRT_INDEX, 1);

			gemfx::clear_group_state();

			// hotkeys, compatibility mode and the injection method are left alone on purpose
		}
	}

	void GemfxResetAll::draw_ui_component()
	{
		if (!usable())
		{
			return;
		}

		using ::overlay::style::scaled;

		if (!this->confirm_)
		{
			if (ImGui::Button("Reset All GemFX Settings", ImVec2(scaled(220), scaled(26))))
			{
				this->confirm_ = true;
			}

			if (ImGui::IsItemHovered())
			{
				ImGui::SetTooltip("Sets every GemFX slider and switch back to its default.\n"
					"Your hotkeys, compatibility mode and injection method are kept.\n"
					"\"Revert to Game Start\" can undo it.");
			}
			return;
		}

		ImGui::TextColored(ImVec4(1.0f, 0.82f, 0.3f, 1.0f), "Reset every GemFX value to default?");

		if (ImGui::Button("Yes, Reset", ImVec2(scaled(120), scaled(26))))
		{
			reset_everything_to_defaults();
			this->confirm_ = false;
		}

		ImGui::SameLine();
		if (ImGui::Button("Cancel", ImVec2(scaled(120), scaled(26))))
		{
			this->confirm_ = false;
		}
	}
}

namespace settings
{
	void GemfxGroupSwitch::draw_ui_component()
	{
		if (!gemfx::ready())
		{
			return;
		}

		auto on = gemfx::group_on(this->group_);
		if (ImGui::Checkbox(this->get_name().c_str(), &on))
		{
			gemfx::set_group_on(this->group_, on);
		}
	}
}

namespace settings
{
	namespace
	{
		// The pause command only takes effect on a later frame, so the switch goes through
		// waiting (asked to unpause, not running yet) before running (confirmed unpaused).
		enum class run_state
		{
			idle,
			waiting,
			running,
		};

		run_state state = run_state::idle;
		std::uint64_t waiting_since = 0;

		bool can_run_unpaused()
		{
			return game::is_ingame()
				&& game::get_game_type() != game::GAMETYPE_FRONTEND
				&& !game::is_coop();
		}
	}

	void GemfxRunSwitch::draw_ui_component()
	{
		const auto allowed = can_run_unpaused();
		auto running = allowed && !game::is_paused();

		ImGui::BeginDisabled(!allowed);
		if (ImGui::Checkbox(this->get_name().c_str(), &running))
		{
			// the game toggles between paused and running with this command
			game::command::execute("pause");

			// running is the new value of the box: true means we just asked the game to unpause
			state = running ? run_state::waiting : run_state::idle;
			waiting_since = GetTickCount64();
		}
		ImGui::EndDisabled();

		if (ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenDisabled))
		{
			ImGui::PushTextWrapPos(::overlay::style::scaled(420.0f));
			ImGui::SetTooltip("%s", allowed
				? "Unpauses the game while this menu is open, so you can see lighting and effects move while you edit.\n\n"
				  "Careful: in a solo game, zombies can still hurt you while you are in the menu. "
				  "The game pauses again if you leave this tab. Close the menu or turn this off before you play."
				: "Only available in a solo game, not in the main menu or co-op.");
			ImGui::PopTextWrapPos();
		}

		if (running)
		{
			ImGui::TextColored(ImVec4(1.0f, 0.82f, 0.3f, 1.0f), "The game is running. Zombies can still attack you.");
		}
	}

	void run_switch_tick(const bool menu_open, const bool on_graphics_tab)
	{
		if (state == run_state::idle)
		{
			return;
		}

		if (!can_run_unpaused())
		{
			state = run_state::idle;
			return;
		}

		if (state == run_state::waiting)
		{
			if (!game::is_paused())
			{
				state = run_state::running;
			}
			else if (GetTickCount64() - waiting_since > 2000)
			{
				// the game never unpaused, so there is nothing to undo
				state = run_state::idle;
			}

			return;
		}

		// running: the game was paused some other way
		if (game::is_paused())
		{
			state = run_state::idle;
			return;
		}

		// the menu was closed: the player is going back to the game
		if (!menu_open)
		{
			state = run_state::idle;
			return;
		}

		// still in the menu but on another tab: pause again, the menu does not let you move
		if (!on_graphics_tab)
		{
			game::command::execute("pause");
			state = run_state::idle;
		}
	}
}

namespace settings
{
	void GemfxBlurKey::draw_ui_component()
	{
		if (!gemfx::ready())
		{
			return;
		}

		struct key_choice
		{
			const char* label;
			int code;
		};

		// 135 is F24, a key no keyboard has, so it switches the shortcut off
		static constexpr key_choice choices[] = {
			{ "Off", 135 },
			{ "H", 72 },
			{ "K", 75 },
			{ "B", 66 },
			{ "F11", 122 },
		};

		const auto current = gemfx::get(gemfx::L_KEY_BLUR);
		auto preview = std::string("Key code ") + std::to_string(current);
		for (const auto& c : choices)
		{
			if (c.code == current)
			{
				preview = c.label;
			}
		}

		ImGui::TextUnformatted(this->get_name().c_str());
		ImGui::PushItemWidth(::overlay::style::scaled(COMPONENT_WIDTH));
		if (ImGui::BeginCombo("##_gemfx_blurkey", preview.c_str()))
		{
			for (const auto& c : choices)
			{
				if (ImGui::Selectable(c.label, c.code == current))
				{
					gemfx::set(gemfx::L_KEY_BLUR, c.code);
				}
			}

			ImGui::EndCombo();
		}
		ImGui::PopItemWidth();

		if (ImGui::IsItemHovered())
		{
			ImGui::PushTextWrapPos(::overlay::style::scaled(420.0f));
			ImGui::SetTooltip("%s", "GemFX can switch its Blur effect on and off with a key while you play. "
				"The Bahngos preset uses H, GemFX's own default is K. Choose Off if you press it by accident. "
				"Restart the game if it does not change right away.");
			ImGui::PopTextWrapPos();
		}
	}
}
