#include <std_include.hpp>

#include "settings/overlay/style.hpp"
#include "slider.hpp"

namespace settings
{
	int Slider::get() const
	{
		return game::get_dvar_int(this->get_dvar()->name);
	}

	void Slider::set(int value)
	{
		const auto min = this->min_;
		const auto max = this->max_;

		if (min > 0 && max > 0)
		{
			value = std::clamp(value, min, max);
		}

		const auto* dvar = this->get_dvar();
		game::funcs::Dvar_SetInt(dvar, value);
	}

	void Slider::draw_ui_component()
	{
		const auto& name = this->get_name();
		const auto* dvar = this->get_dvar();
		auto value = this->get();

		// do not change the min/max values
		const auto s_min = this->min_;
		const auto s_max = this->max_;
		const auto min = s_min > 0 ? s_min : dvar->limits.integer.min;
		const auto max = s_max > 0 ? s_max : dvar->limits.integer.max;

		ImGui::Text(name.c_str());
		ImGui::PushItemWidth(::overlay::style::scaled(COMPONENT_WIDTH));

		// slider input
		const auto slider_id = "##_" + this->get_id() + "_slider";
		auto changed = ImGui::SliderInt(slider_id.c_str(), &value, min, max);
		ImGui::PopItemWidth();

		// manual input to the right of the slider
		ImGui::SameLine();
		ImGui::PushItemWidth(::overlay::style::scaled(COMPONENT_WIDTH));

		const auto input_id = "##_" + this->get_id() + "_input";
		changed |= ImGui::InputInt(input_id.c_str(), &value, this->step_, this->step_fast_);
		ImGui::PopItemWidth();

		if (changed)
		{
			value = std::clamp(value, min, max);
			this->set(value);
		}
	}
}
