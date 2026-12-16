#pragma once

namespace settings
{
	class Slider final : public Setting
	{
	public:
		Slider(
			const std::string name,
			const std::string description,
			const char* dvar,
			int step = 1,
			int step_fast = 2
		) : Setting(name, description, dvar)
		{
			step_ = step;
			step_fast_ = step_fast;
		}

		void draw_ui_component() override;
		int get() const;

	private:
		void set(int value);

	private:
		int step_;
		int step_fast_;

	public:
		int min_ = -1;
		int max_ = -1;
	};
}
