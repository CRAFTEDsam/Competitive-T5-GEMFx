#include <std_include.hpp>

#include "text.hpp"

namespace settings
{
	void Text::draw_ui_component()
	{
		const auto& text = this->get_name();
		const auto& col = this->color_;

		ImGui::PushStyleColor(ImGuiCol_Text, col);
		ImGui::TextWrapped(text.c_str());
		ImGui::PopStyleColor();
	}
}
