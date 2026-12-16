#pragma once

namespace settings
{
	class Separator final : public Setting
	{
	public:
		Separator(const std::string name)
			: Setting(name, "", nullptr)
		{
			this->has_dvar_ = false;
			this->filterable_ = false;
		}

		void draw_ui_component() override;
	};
}
