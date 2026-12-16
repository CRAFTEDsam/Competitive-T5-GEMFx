#pragma once

namespace settings
{
	class Toggle final : public Setting
	{
	public:
		Toggle(const std::string name, const std::string description, const char* dvar, const layout_type layout = layout_type::HALF)
			: Setting(name, description, dvar)
		{
			this->layout_ = layout;
		}

		void draw_ui_component() override;
		bool get() const;

	private:
		void set(bool value);
	};
}
