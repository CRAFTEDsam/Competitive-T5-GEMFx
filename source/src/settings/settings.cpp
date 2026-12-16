#include <std_include.hpp>

#include "settings.hpp"

namespace settings
{
	static std::vector<Category*> categories_{};

	void register_category(Category* category)
	{
		if (category->get_name().empty())
		{
			throw std::exception("Category name can not be empty.");
		}

		LOG_INFO("Registering category \"{}\"", category->get_name());
		categories_.emplace_back(category);
	}

	void register_setting(Setting* setting, Category* category)
	{
		if (setting->get_name().empty())
		{
			throw std::exception("Setting name can not be empty.");
		}

		LOG_INFO("Registering setting \"{}\" into category \"{}\"", setting->get_name(), category->get_name());
		category->add_setting(setting);
	}

	std::vector<Category*> get_categories()
	{
		return categories_;
	}

	game::structs::Font_s* get_font(const char* value)
	{
		std::string_view sv(value);

		if (sv == "Debug (Large)")
		{
			return game::vars::bigDevFont;
		}
		else if (sv == "Debug (Small)")
		{
			return game::vars::smallDevFont;
		}
		else if (sv == "Console")
		{
			return game::vars::consoleFont;
		}
		else if (sv == "Extra Large")
		{
			return game::vars::extraBigFont;
		}
		else if (sv == "Large")
		{
			return game::vars::bigFont;
		}
		else if (sv == "Bold")
		{
			return game::vars::boldFont;
		}
		else if (sv == "Small")
		{
			return game::vars::smallFont;
		}

		// default to normal
		return game::vars::normalFont;
	}
}
