#pragma once

#include <utils/nt.hpp>
#include <game/symbols.hpp>

namespace game
{
	struct color_t
	{
		float r, g, b, a;
	};

	struct vec3_t
	{
		float x, y, z;
	};

	struct vec2_t
	{
		float x, y;
	};

	enum gameType_t
	{
		GAMETYPE_SP = 0x0,
		GAMETYPE_ZM = 0x1,
		GAMETYPE_ZT = 0x2,
		GAMETYPE_FRONTEND = 0x4,
		GAMETYPE_UNKNOWN = 0x5,

		GAMETYPE_COUNT
	};;

	std::string get_dvar_string(const char* name);
	bool get_dvar_bool(const char* name);
	int get_dvar_int(const char* name);
	float get_dvar_float(const char* name);

	bool is_ingame();
	bool is_paused();
	bool is_coop();
	bool is_coop_and_hosting();
	bool is_non_host();
	bool is_multiplayer();
	bool in_strat_tester();
	bool compare_colors(color_t a, color_t b);
	void iprintln(const std::string& text);

	void show_error(const std::string& message);

	int get_free_variables();
	unsigned short find_script_field(std::string_view name);
	std::optional<int> get_level_int(unsigned short field);
	int get_pluto_version();

	gameType_t get_game_type();
	std::string get_map_name();

	std::filesystem::path get_pluto_path();
	std::filesystem::path get_plugin_path();
}
