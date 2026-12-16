#pragma once

#include <utils/uuid.hpp>

namespace settings
{
	constexpr auto COMPONENT_WIDTH = 200.0f;

	enum class layout_type
	{
		FULL,
		HALF
	};

	class Setting
	{
	public:
		virtual ~Setting() = default;

		std::string get_name() const
		{
			return this->name_;
		}

		std::string get_id() const
		{
			return this->id_;
		}

		std::string get_description() const
		{
			return this->description_;
		}

		game::structs::dvar_s* get_dvar() const
		{
			return game::funcs::Dvar_FindVar(dvar_name_);
		}

		bool has_dvar() const
		{
			return this->has_dvar_;
		}

		bool is_filterable() const
		{
			return this->filterable_;
		}

		virtual void draw_ui_component() {}

		virtual void reset()
		{
			if (auto* dvar = has_dvar_ ? get_dvar() : nullptr)
			{
				game::funcs::Dvar_Reset(dvar, game::structs::DVAR_SOURCE_INTERNAL);
			}
		}

		virtual layout_type get_layout() const
		{
			return this->layout_;
		}

	protected:
		Setting(const std::string name, const std::string description, const char* dvar)
			: name_(name), description_(description), dvar_name_(dvar)
		{
			id_ = utils::uuid::generate();
			layout_ = layout_type::FULL;
		}

	protected:
		bool has_dvar_ = true;
		bool filterable_ = true;
		layout_type layout_;

	private:
		std::string name_;
		std::string description_;
		std::string id_;
		const char* dvar_name_;
	};

	class Category
	{
	public:
		Category(const std::string name)
			: name_(name)
		{
		}

		virtual ~Category() = default;

	public:
		std::string get_name() const
		{
			return this->name_;
		}

		std::vector<Setting*> get_settings()
		{
			return this->settings_;
		}

		void add_setting(Setting* setting)
		{
			this->settings_.emplace_back(setting);
		}

	private:
		std::string name_;
		std::vector<Setting*> settings_;
	};

	void register_category(Category* category);
	void register_setting(Setting* setting, Category* category);
	game::structs::Font_s* get_font(const char* value);

	std::vector<Category*> get_categories();
}

#include "settings/types/toggle.hpp"
#include "settings/types/choice.hpp"
#include "settings/types/slider.hpp"
#include "settings/types/precise_slider.hpp"
#include "settings/types/color.hpp"
#include "settings/types/separator.hpp"
#include "settings/types/button.hpp"
#include "settings/types/text.hpp"
