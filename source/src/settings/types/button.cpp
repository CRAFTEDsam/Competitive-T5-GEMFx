#include <std_include.hpp>

#include "settings/overlay/style.hpp"
#include "button.hpp"

namespace settings
{
	void Button::draw_ui_component()
	{
		const auto& name = this->get_name();

		if (ImGui::Button(name.c_str(), ImVec2(::overlay::style::scaled(this->width_), ::overlay::style::scaled(this->height_))))
		{
			this->on_click_();
		}
	}
}
