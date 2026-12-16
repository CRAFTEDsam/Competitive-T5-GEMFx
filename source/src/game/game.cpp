#include <std_include.hpp>

#include "game.hpp"

#include <utils/finally.hpp>

namespace game
{
	std::string get_dvar_string(const char* name)
	{
		const auto* dvar = game::funcs::Dvar_FindVar(name);
		if (!dvar)
		{
			return {};
		}

		return dvar->current.string;
	}

	bool get_dvar_bool(const char* name)
	{
		const auto* dvar = game::funcs::Dvar_FindVar(name);
		if (!dvar)
		{
			return false;
		}

		return dvar->current.enabled;
	}

	int get_dvar_int(const char* name)
	{
		const auto* dvar = game::funcs::Dvar_FindVar(name);
		if (!dvar)
		{
			return 0;
		}

		return dvar->current.integer;
	}

	float get_dvar_float(const char* name)
	{
		const auto* dvar = game::funcs::Dvar_FindVar(name);
		if (!dvar)
		{
			return 0.0f;
		}

		return dvar->current.value;
	}

	bool is_ingame()
	{
		return get_dvar_bool("cl_ingame");
	}

	bool is_paused()
	{
		return get_dvar_int("cl_paused") == 1;
	}

	bool is_coop()
	{
		if (get_map_name() == "frontend")
		{
			return false;
		}

		return get_dvar_bool("onlinegame");
	}

	bool is_coop_and_hosting()
	{
		return get_dvar_bool("onlinegameandhost");
	}

	bool is_non_host()
	{
		return is_coop() && !is_coop_and_hosting();
	}

	bool is_multiplayer()
	{
		return *reinterpret_cast<int*>(0x401337) == 0x281488C0;
	}

	bool in_strat_tester()
	{
		const auto fs_game = get_dvar_string("fs_game");
		return fs_game == "mods/Strat Tester";
	}

	bool compare_colors(color_t a, color_t b)
	{
		return a.r == b.r
			&& a.g == b.g
			&& a.b == b.b
			&& a.a == b.a;
	}

	void iprintln(const std::string& text)
	{
		if (!get_dvar_bool("sv_running") || text.empty())
		{
			return;
		}

		std::string command = "f \"\x15";

		for (const unsigned char ch : text)
		{
			if (command.size() >= 1022)
			{
				break;
			}

			command += ch == '"' ? '\'' : (ch < ' ' ? ' ' : static_cast<char>(ch));
		}

		command += '"';

		constexpr int all_clients = -1;
		constexpr int sv_cmd_can_ignore = 0;
		funcs::SV_GameSendServerCommand(all_clients, sv_cmd_can_ignore, command.c_str());
	}

	void show_error(const std::string& message)
	{
		MessageBoxA(nullptr, message.c_str(), "Competitive T5", MB_ICONERROR | MB_SETFOREGROUND | MB_TOPMOST);
		ExitProcess(0);
	}

	// Resolve names while the compiler still owns the server string slots.
	unsigned short find_script_field(std::string_view name)
	{
		const auto* pool = *vars::server_string_pool;
		if (!pool || name.empty() || name.size() >= 255)
		{
			return 0;
		}

		for (unsigned int slot = 1; slot < 65536; ++slot)
		{
			const auto field = vars::canonical_strings.get()[slot];
			const auto* entry = pool + slot * 16;
			if (field && (entry[2] & 2) && entry[3] == name.size() + 1
				&& slot * 16 + 4 + name.size() < 0x100000
				&& std::memcmp(entry + 4, name.data(), name.size()) == 0)
			{
				return field;
			}
		}
		return 0;
	}

	std::optional<int> get_level_int(unsigned short field)
	{
		static_assert(offsetof(structs::scrVarPub_t, levelId) == 0x20);
		static_assert(offsetof(structs::scrVarGlob_t, childVariables) == 0x60000);
		const auto* glob = *vars::gScrVarGlob;
		const auto level = vars::gScrVarPub->levelId;
		if (!glob || !field || !level || level >= VARIABLELIST_CHILD_BEGIN - 1)
		{
			return std::nullopt;
		}

		const auto& parent = glob->parentVariables[level + 1];
		if (!parent.w.bits.status || parent.w.bits.type != 0x11) // T5 SP level object
		{
			return std::nullopt;
		}

		// The first sibling is a child ID. Subsequent links are hash slots.
		auto id = parent.nextSibling;
		for (int remaining = VARIABLELIST_CHILD_SIZE; id && remaining > 0; --remaining)
		{
			const auto& child = glob->childVariables[id];
			if (!child.w.bits.status)
			{
				break;
			}
			if (child.w.bits.name == field)
			{
				if (static_cast<structs::VarType>(child.w.bits.type) == structs::VarType::INTEGER)
				{
					return child.u.u.intValue;
				}
				break;
			}
			id = child.nextSibling ? glob->childVariables[child.nextSibling].hash.id : 0;
		}
		return std::nullopt;
	}

	int get_free_variables()
	{
		if (!game::vars::gScrVarGlob)
		{
			return 0;
		}

		const auto glob = *game::vars::gScrVarGlob;
		if (!glob)
		{
			return 0;
		}

		int free = 0;
		for (int i = 0; i < MAX_VARIABLES; ++i)
		{
			const auto variable = glob->childVariables[i];
			const auto status = static_cast<structs::VarStat>(variable.w.bits.status);

			if (status == structs::VarStat::FREE)
			{
				++free;
			}
		}

		return free;
	}

	int get_pluto_version()
	{
		const auto shortver = get_dvar_string("shortversion");
		const auto version = shortver.substr(1);
		return std::stoi(version);
	}

	std::string get_map_name()
	{
		return get_dvar_string("mapname");
	}

	gameType_t get_game_type()
	{
		if (get_dvar_bool("spmode"))
		{
			return gameType_t::GAMETYPE_SP;
		}
		else if (get_map_name() == "zombietron")
		{
			return gameType_t::GAMETYPE_ZT;
		}
		else if (get_dvar_bool("zombiemode"))
		{
			return gameType_t::GAMETYPE_ZM;
		}
		else if (get_map_name() == "frontend")
		{
			return gameType_t::GAMETYPE_FRONTEND;
		}

		return gameType_t::GAMETYPE_UNKNOWN;
	}

	std::filesystem::path get_pluto_path()
	{
		static utils::nt::library self{};
		return self.get_folder().parent_path();
	}

	std::filesystem::path get_plugin_path()
	{
		static auto self = utils::nt::library::get_by_address(get_plugin_path);
		return self.get_path();
	}
}
