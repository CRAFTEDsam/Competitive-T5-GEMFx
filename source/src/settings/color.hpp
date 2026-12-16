#pragma once

namespace settings
{
	class Color final : public Setting
	{
	public:
		Color(const std::string name, const std::string description, const char* dvar)
			: Setting(name, description, dvar)
		{
		}

		void draw_ui_component() override;
		game::color_t get() const;

	private:
		void set(game::color_t value);
	};
}
