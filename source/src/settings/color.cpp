#include <std_include.hpp>

#include "color.hpp"

namespace settings
{
	game::color_t Color::get() const
	{
		const auto* dvar = this->get_dvar();
		if (!dvar)
		{
			return { 1.0f, 1.0f, 1.0f, 1.0f };
		}

		float color[4]{};
		game::funcs::Dvar_GetUnpackedColor(dvar, color);

		const auto r = color[0];
		const auto g = color[1];
		const auto b = color[2];
		const auto a = color[3];

		return { r, g, b, a };
	}

	void Color::set(game::color_t value)
	{
		const auto* dvar = this->get_dvar();
		if (dvar)
		{
			game::funcs::Dvar_SetColor(dvar, value.r, value.g, value.b, value.a);
		}
	}

	void Color::draw_ui_component()
	{
		const auto id = "##_" + this->get_id() + "_color";
		const auto& name = this->get_name();
		auto value = this->get();

		ImGui::Text(name.c_str());

		float color[4] = { value.r, value.g, value.b, value.a };
		if (ImGui::ColorEdit4(id.c_str(), color))
		{
			game::color_t next = { color[0], color[1], color[2], color[3] };
			const auto matches = game::compare_colors(value, next);

			if (!matches)
			{
				this->set({ color[0], color[1], color[2], color[3] });
			}
		}
	}
}
