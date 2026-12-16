#include <std_include.hpp>

#include "toggle.hpp"

namespace settings
{
	bool Toggle::get() const
	{
		return game::get_dvar_bool(this->get_dvar()->name);
	}

	void Toggle::set(bool value)
	{
		const auto* dvar = this->get_dvar();
		game::funcs::Dvar_SetBool(dvar, value);
	}

	void Toggle::draw_ui_component()
	{
		const auto& name = this->get_name();
		auto value = this->get();

		if (ImGui::Checkbox(name.c_str(), &value))
		{
			this->set(value);
		}
	}
}
