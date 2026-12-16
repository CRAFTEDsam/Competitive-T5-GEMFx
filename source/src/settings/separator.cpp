#include <std_include.hpp>

#include "separator.hpp"

namespace settings
{
	void Separator::draw_ui_component()
	{
		const auto& name = this->get_name();
		ImGui::SeparatorText(name.c_str());
	}
}
