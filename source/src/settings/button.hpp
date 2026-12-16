#pragma once

namespace settings
{
	class Button final : public Setting
	{
	public:
		Button(
			const std::string name,
			const std::string description,
			const std::function<void()> on_click,
			const float width = 200.0f,
			const float height = 30.0f
		) : Setting(name, description, nullptr)
		{
			this->width_ = width;
			this->height_ = height;
			this->on_click_ = on_click;
			this->has_dvar_ = false;
			this->layout_ = layout_type::HALF;
		}

		void draw_ui_component() override;

	private:
		float width_;
		float height_;
		std::function<void()> on_click_;
	};
}
