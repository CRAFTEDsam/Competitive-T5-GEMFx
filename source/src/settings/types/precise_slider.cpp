#include <std_include.hpp>

#include "settings/overlay/style.hpp"
#include "precise_slider.hpp"

namespace settings
{
	float PreciseSlider::get() const
	{
		return game::get_dvar_float(this->get_dvar()->name);
	}

	void PreciseSlider::set(float value)
	{
		const auto* dvar = this->get_dvar();
		game::funcs::Dvar_SetFloat(dvar, value);
	}

	void PreciseSlider::draw_ui_component()
	{
		const auto& name = this->get_name();
		const auto* dvar = this->get_dvar();
		auto value = this->get();

		// do not change the min/max values
		const auto min = dvar->limits.value.min;
		const auto max = dvar->limits.value.max;

		ImGui::Text(name.c_str());
		ImGui::PushItemWidth(::overlay::style::scaled(COMPONENT_WIDTH));

		// slider input
		const auto slider_id = "##_" + this->get_id() + "_slider";
		auto changed = ImGui::SliderFloat(slider_id.c_str(), &value, min, max, "%.2f");
		ImGui::PopItemWidth();

		// manual input to the right of the slider
		ImGui::SameLine();
		ImGui::PushItemWidth(::overlay::style::scaled(COMPONENT_WIDTH));

		const auto input_id = "##_" + this->get_id() + "_input";
		changed |= ImGui::InputFloat(input_id.c_str(), &value, this->step_, this->step_fast_, "%.2f");
		ImGui::PopItemWidth();

		if (changed)
		{
			value = std::clamp(value, min, max);
			this->set(value);
		}
	}
}
