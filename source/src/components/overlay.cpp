#include <std_include.hpp>

#include "settings/overlay/handler.hpp"
#include "settings/overlay/style.hpp"
#include "settings/cheat_sheet.hpp"
#include "callbacks.hpp"
#include "rounds.hpp"
#include "overlay.hpp"

namespace components::overlay
{
	bool open = false;
	bool set_overlay_pos = false;
	bool key_pressed = false;

	utils::hook::detour in_frame_hook;
	utils::hook::detour in_mouse_event_hook;

	static char search_buffer[512] = "";
	settings::Category* current_category = nullptr;

	namespace
	{
		void in_frame_stub()
		{
			if (open)
			{
				return;
			}

			in_frame_hook.invoke<void>();
		}

		void in_mouse_event_stub(int mState)
		{
			if (open)
			{
				return;
			}

			in_mouse_event_hook.invoke(mState);
		}

		void toggle_overlay()
		{
			open = !open;

			if (!open)
			{
				set_overlay_pos = false;
				game::command::execute("writeconfig config.cfg");
			}

			// auto pause to prevent ending a game
			const auto pause = !game::is_paused()
				&& game::get_game_type() != game::GAMETYPE_FRONTEND;
			if (open && pause)
			{
				game::command::execute("pause");
			}
		}

		scheduler::evaluation check_toggle_key()
		{
			if (!key_pressed && GetAsyncKeyState(VK_F9) & 1)
			{
				toggle_overlay();
				key_pressed = true;
			}
			else if (!(GetAsyncKeyState(VK_F9) & 1))
			{
				key_pressed = false;
			}

			return scheduler::reschedule;
		}

		bool should_draw_setting(const settings::Setting* s)
		{
			if (s->has_dvar() && !s->get_dvar())
			{
				return false;
			}

			const bool search_active = search_buffer[0] != '\0';
			if (search_active)
			{
				// hide non-filterable settings when searching
				if (!s->is_filterable())
				{
					return false;
				}

				// hide filterable settings that don't match
				const auto& name = s->get_name();
				const auto& desc = s->get_description();

				return utils::string::contains(name, search_buffer) ||
					utils::string::contains(desc, search_buffer);
			}

			return true;
		}

		void draw_header()
		{
			using ::overlay::style::scaled;
			if (ImGui::BeginTable("##Header", 2, ImGuiTableFlags_SizingStretchSame | ImGuiTableFlags_NoSavedSettings))
			{
				// far left
				ImGui::TableNextColumn();
				{
					if (ImGui::Button("Open Gitlab Page", ImVec2(scaled(175), scaled(30))))
					{
						auto* ctx = ImGui::GetCurrentContext();
						ImGui::GetPlatformIO().Platform_OpenInShellFn(ctx, REPOSITORY_URL);
					}

					// allow them to reset the tab's settings
					if (current_category)
					{
						ImGui::SameLine();
						if (ImGui::Button("Reset Tab Settings", ImVec2(scaled(175), scaled(30))))
						{
							ImGui::OpenPopup("Confirm Reset");
						}

						if (ImGui::BeginPopupModal("Confirm Reset", nullptr, ImGuiWindowFlags_AlwaysAutoResize))
						{
							const auto name = current_category->get_name();
							ImGui::TextWrapped("Reset all settings in \"%s\"?", name.c_str());
							ImGui::Separator();

							if (ImGui::Button("Yes", ImVec2(scaled(120), 0)))
							{
								for (const auto& setting : current_category->get_settings())
								{
									auto* dvar = setting->get_dvar();

									if (!dvar)
									{
										continue;
									}

									game::funcs::Dvar_Reset(dvar, game::structs::DVAR_SOURCE_INTERNAL);
								}

								ImGui::CloseCurrentPopup();
							}

							ImGui::SameLine();

							if (ImGui::Button("Cancel", ImVec2(scaled(120), 0)))
							{
								ImGui::CloseCurrentPopup();
							}

							ImGui::EndPopup();
						}
					}
				}

				// far right
				if (current_category)
				{
					ImGui::TableNextColumn();
					{
						const auto right_width = scaled(250);
						const auto avail = ImGui::GetContentRegionAvail().x;
						if (avail > right_width)
						{
							ImGui::SetCursorPosX(ImGui::GetCursorPosX() + (avail - right_width));
						}

						ImGui::SetNextItemWidth(right_width);
						ImGui::InputTextWithHint("##search", "Search...", search_buffer, IM_ARRAYSIZE(search_buffer));
					}
				}

				ImGui::EndTable();
			}
		}
	}

	void draw()
	{
		const auto window_width = ImGui::GetIO().DisplaySize.x;
		const auto window_height = ImGui::GetIO().DisplaySize.y;

		// calculate size relative to the window
		constexpr auto size = 0.75f;
		const auto overlay_width = window_width * size;
		const auto overlay_height = window_height * size;

		// center position
		const auto center_pos = ImVec2(
			(window_width - overlay_width) * 0.5f,
			(window_height - overlay_height) * 0.5f
		);

		const ImVec2 overlay_size(overlay_width, overlay_height);
		ImGui::SetNextWindowSize(overlay_size, ImGuiCond_Always);

		// set position and size only once
		if (!set_overlay_pos)
		{
			ImGui::SetNextWindowPos(center_pos, ImGuiCond_Always);
			set_overlay_pos = true;
		}

		// title bar
		constexpr ImGuiWindowFlags window_flags = ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse;
		ImGui::Begin("Competitive T5 " GIT_REVISION_STR, &open, window_flags);

		// header for searching and other stuff
		draw_header();

		if (ImGui::BeginTabBar("MainTabs", ImGuiTabBarFlags_NoCloseWithMiddleMouseButton))
		{
			const auto categories = settings::get_categories();

			// add each category
			for (const auto& category : categories)
			{
				const auto& category_name = category->get_name();

				if (ImGui::BeginTabItem(category_name.c_str()))
				{
					current_category = category;
					bool table_open = false;

					// draw settings individually
					for (const auto& setting : category->get_settings())
					{
						if (!should_draw_setting(setting))
						{
							continue;
						}

						// makes stuff like checkboxes side by side, meant to help condense menu real estate
						const auto layout = setting->get_layout();
						if (layout == settings::layout_type::HALF)
						{
							if (!table_open)
							{
								const auto flags = ImGuiTableFlags_SizingFixedFit | ImGuiTableFlags_NoSavedSettings;
								if (ImGui::BeginTable( "##ToggleTable", 2, flags))
								{
									table_open = true;
								}
							}

							ImGui::TableNextColumn();

							ImGui::BeginGroup();
							setting->draw_ui_component();
							ImGui::EndGroup();
						}
						else
						{
							// end the table
							if (table_open)
							{
								ImGui::EndTable();
								table_open = false;
							}

							ImGui::BeginGroup();
							setting->draw_ui_component();
							ImGui::EndGroup();
						}

						// do the description after drawing, but only if we have one
						const auto& description = setting->get_description();
						if (!description.empty() && ImGui::IsItemHovered())
						{
							ImGui::PushTextWrapPos();
							ImGui::SetTooltip(description.c_str());
							ImGui::PopTextWrapPos();
						}
					}

					if (table_open)
					{
						ImGui::EndTable();
					}

					ImGui::EndTabItem();
				}
			}

			cheat_sheet::draw();

			ImGui::EndTabBar();
		}

		// closed from title close button
		// give the game control back
		if (!open)
		{
			set_overlay_pos = false;
		}

		ImGui::End();
	}

	class component final : public component_interface
	{
	public:
		void on_startup() override
		{
			in_frame_hook.create(game::funcs::IN_Frame, in_frame_stub);
			in_mouse_event_hook.create(game::funcs::IN_MouseEvent, in_mouse_event_stub);
		}

		void on_shutdown() override
		{
			::overlay::handler::shutdown();
		}

		void on_post_startup() override
		{
			try
			{
				MH_Initialize();
				::overlay::handler::init();
				MH_EnableHook(MH_ALL_HOOKS);
			}
			catch (const std::exception& e)
			{
				game::show_error(e.what());
			}

			// toggles
			callbacks::on_frame(check_toggle_key);
			game::command::add("ct5", toggle_overlay);
		}
	};
}

REGISTER_COMPONENT(components::overlay::component)
