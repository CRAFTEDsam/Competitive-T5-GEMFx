#include <std_include.hpp>

#include <cctype>
#include <ctime>

#include "components/overlay.hpp"
#include "gemfx.hpp"
#include "table.hpp"

namespace fs = std::filesystem;
using clock_type = std::chrono::steady_clock;

namespace gemfx
{
	namespace
	{
		// plugin options, registered as archived dvars by components/graphics.cpp
		constexpr auto DVAR_LIVE_APPLY = "pl_gemLiveApply";
		constexpr auto DVAR_PRESS_RELOAD = "pl_gemReloadKey";
		constexpr auto DVAR_DELAY = "pl_gemDelay";
		constexpr auto DVAR_FOLDER = "pl_gemFolder";

		constexpr int MAX_WAIT_MS = 1500;	// never hold changes back longer than this while dragging

		fs::path root_dir;
		bool is_ready = false;

		std::vector<std::string> lines;
		std::vector<std::string> session_start;
		std::vector<std::string> default_lines;

		bool dirty = false;
		bool tex_dirty = false;
		bool backed_up = false;
		bool reload_waiting = false;
		bool loaded_at_start = false;
		bool effects_state = true;	// GemFX starts enabled on every launch
		clock_type::time_point first_dirty;
		clock_type::time_point last_change;
		std::string status_text = "GemFX has not been looked for yet.";

		// ------------------------------------------------------------------ paths
		fs::path cfg_path() { return root_dir / "GEMFX" / "Presets" / "current" / "GEMFX_settings.cfg"; }
		fs::path presets_dir() { return root_dir / "GEMFX" / "Presets"; }
		fs::path tex_dir() { return root_dir / "GEMFX" / "Resources" / "Textures"; }

		bool has_gemfx(const fs::path& dir)
		{
			std::error_code ec;
			return !dir.empty() && fs::exists(dir / "GEMFX" / "Presets" / "current" / "GEMFX_settings.cfg", ec);
		}

		fs::path exe_dir()
		{
			wchar_t buffer[MAX_PATH]{};
			GetModuleFileNameW(nullptr, buffer, MAX_PATH);
			return fs::path(buffer).parent_path();
		}

		void set_status(const std::string& text)
		{
			status_text = text;
			LOG_INFO("[GemFX] {}", text);
		}

		// ------------------------------------------------------------------ options
		bool live_apply() { return game::get_dvar_bool(DVAR_LIVE_APPLY); }
		bool press_reload() { return game::get_dvar_bool(DVAR_PRESS_RELOAD); }
		int delay_ms() { return std::clamp(game::get_dvar_int(DVAR_DELAY), 0, 2000); }

		// ------------------------------------------------------------------ file helpers
		std::vector<std::string> read_lines(const fs::path& path)
		{
			std::vector<std::string> result;
			std::ifstream file(path, std::ios::binary);
			if (!file)
			{
				return result;
			}

			std::string line;
			while (std::getline(file, line))
			{
				while (!line.empty() && (line.back() == '\r' || line.back() == '\n'))
				{
					line.pop_back();
				}
				result.push_back(line);
			}

			return result;
		}

		void normalise(std::vector<std::string>& v)
		{
			// the configurator ends the file with a newline, which can leave an empty last element
			while (v.size() > LINE_COUNT && v.back().empty())
			{
				v.pop_back();
			}

			while (v.size() < LINE_COUNT)
			{
				v.emplace_back("0");
			}
		}

		bool write_lines(const fs::path& path, const std::vector<std::string>& v)
		{
			const auto tmp = fs::path(path).concat(".tmp");
			{
				std::ofstream file(tmp, std::ios::binary | std::ios::trunc);
				if (!file)
				{
					return false;
				}

				for (const auto& line : v)
				{
					file << line << "\r\n";
				}

				file.flush();
				if (!file)
				{
					return false;
				}
			}

			// swap in atomically so GemFX can never read a half-written file
			return MoveFileExW(tmp.c_str(), path.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH) != 0;
		}

		bool write_current()
		{
			// keep the player's original file the first time it is touched
			if (!backed_up)
			{
				std::error_code ec;
				const auto backup = fs::path(cfg_path()).concat(".ct5_backup");
				if (!fs::exists(backup, ec))
				{
					fs::copy_file(cfg_path(), backup, fs::copy_options::none, ec);
				}
				backed_up = true;
			}

			return write_lines(cfg_path(), lines);
		}

		void mark_dirty()
		{
			const auto now = clock_type::now();
			if (!dirty)
			{
				first_dirty = now;
			}

			dirty = true;
			last_change = now;
		}

		// ------------------------------------------------------------------ keys
		void send_key(const int vk)
		{
			if (vk <= 0 || vk > 254)
			{
				return;
			}

			static std::atomic<bool> busy{ false };
			if (busy.exchange(true))
			{
				return;
			}

			std::thread([vk]
			{
				INPUT down{};
				down.type = INPUT_KEYBOARD;
				down.ki.wVk = static_cast<WORD>(vk);
				down.ki.wScan = static_cast<WORD>(MapVirtualKeyW(static_cast<UINT>(vk), MAPVK_VK_TO_VSC));
				SendInput(1, &down, sizeof(INPUT));

				// hold briefly so a polling hook is certain to see it
				Sleep(60);

				INPUT up = down;
				up.ki.dwFlags = KEYEVENTF_KEYUP;
				SendInput(1, &up, sizeof(INPUT));

				busy = false;
			}).detach();
		}

		int session_key(const int line)
		{
			if (line < 0 || line >= static_cast<int>(session_start.size()))
			{
				return 0;
			}

			return std::atoi(session_start[line].c_str());
		}

		// The reload key is Pause by default. Black Ops can bind Pause to its own pause command, so it is only ever
		// sent while this menu is open (the game ignores keys then and the menu has already paused it).
		void send_reload_if_allowed()
		{
			if (!press_reload())
			{
				reload_waiting = false;
				return;
			}

			if (components::overlay::open)
			{
				reload_waiting = false;
				send_key(session_key(L_KEY_RELOAD));
			}
			else
			{
				reload_waiting = true;
			}
		}

		// ------------------------------------------------------------------ dirt textures
		std::mutex tex_mutex;
		bool tex_busy = false;
		bool tex_pending = false;
		int tex_dirt = 1;
		bool tex_scratchy = true;

		void copy_texture(const fs::path& from, const fs::path& to)
		{
			std::error_code ec;
			fs::copy_file(from, to, fs::copy_options::overwrite_existing, ec);
			if (ec)
			{
				LOG_WARN("[GemFX] texture copy failed: {} ({})", from.filename().string(), ec.message());
			}
		}

		void texture_worker()
		{
			for (;;)
			{
				int dirt = 1;
				bool scratchy = true;
				{
					std::lock_guard<std::mutex> lock(tex_mutex);
					if (!tex_pending)
					{
						tex_busy = false;
						return;
					}

					dirt = tex_dirt;
					scratchy = tex_scratchy;
					tex_pending = false;
				}

				// same file layout the official configurator uses
				const auto sources = tex_dir() / "Sources";
				const std::string suffix = scratchy ? "scr" : "clr";
				copy_texture(sources / ("dirt_" + std::to_string(dirt) + ".dds"), tex_dir() / "dirt.dds");
				copy_texture(sources / ("dirtOVR_" + suffix + ".dds"), tex_dir() / "dirtOVR.dds");
				copy_texture(sources / ("dirtOVB_" + suffix + ".dds"), tex_dir() / "dirtOVB.dds");
			}
		}

		void queue_textures()
		{
			std::lock_guard<std::mutex> lock(tex_mutex);
			tex_dirt = std::clamp(get(L_DIRT_INDEX), 1, 32);
			tex_scratchy = get(L_DIRT_SCRATCHY) != 0;
			tex_pending = true;

			if (!tex_busy)
			{
				tex_busy = true;
				std::thread(texture_worker).detach();
			}
		}

		bool valid_preset_name(const std::string& name)
		{
			if (name.empty() || name.size() > 40)
			{
				return false;
			}

			for (const char c : name)
			{
				const bool ok = std::isalnum(static_cast<unsigned char>(c)) || c == ' ' || c == '_' || c == '-';
				if (!ok)
				{
					return false;
				}
			}

			return name != "current";
		}

		std::string now_text()
		{
			const auto t = std::time(nullptr);
			std::tm tm{};
			localtime_s(&tm, &t);
			char buffer[16]{};
			std::strftime(buffer, sizeof(buffer), "%H:%M:%S", &tm);
			return buffer;
		}
	}

	// ---------------------------------------------------------------------- lifecycle
	bool ready() { return is_ready; }
	const std::string& status() { return status_text; }
	fs::path root() { return root_dir; }

	bool init()
	{
		std::vector<fs::path> candidates;

		const auto override_path = game::get_dvar_string(DVAR_FOLDER);
		if (!override_path.empty())
		{
			candidates.emplace_back(override_path);
		}

		candidates.push_back(exe_dir());

		std::error_code ec;
		candidates.push_back(fs::current_path(ec));

		for (const auto& dir : candidates)
		{
			if (!has_gemfx(dir))
			{
				continue;
			}

			auto loaded = read_lines(dir / "GEMFX" / "Presets" / "current" / "GEMFX_settings.cfg");
			if (loaded.empty())
			{
				continue;
			}

			normalise(loaded);
			root_dir = dir;
			lines = loaded;
			session_start = loaded;
			default_lines = read_lines(presets_dir() / "default" / "GEMFX_settings.cfg");
			if (!default_lines.empty())
			{
				normalise(default_lines);
			}

			dirty = false;
			tex_dirty = false;
			is_ready = true;
			loaded_at_start = installed();
			set_status("Connected to " + root_dir.string());
			return true;
		}

		is_ready = false;
		set_status("GemFX was not found next to the game. Install it with Install-GemFX.bat from the ct5 download page, or point to it with: set pl_gemFolder \"C:\\path\\to\\game\" and restart.");
		return false;
	}

	void shutdown()
	{
		if (is_ready && dirty)
		{
			write_current();
			dirty = false;
		}
	}

	// ---------------------------------------------------------------------- values
	int get(const int line)
	{
		if (line < 0 || line >= static_cast<int>(lines.size()))
		{
			return 0;
		}

		return std::atoi(lines[line].c_str());
	}

	void set(const int line, const int value)
	{
		if (line < 0 || line >= static_cast<int>(lines.size()))
		{
			return;
		}

		const auto text = std::to_string(value);
		if (lines[line] == text)
		{
			return;
		}

		lines[line] = text;

		if (line == L_DIRT_INDEX || line == L_DIRT_SCRATCHY)
		{
			tex_dirty = true;
		}

		mark_dirty();
	}

	int default_value(const int line)
	{
		if (line < 0 || line >= static_cast<int>(default_lines.size()))
		{
			return 0;
		}

		return std::atoi(default_lines[line].c_str());
	}

	// ---------------------------------------------------------------------- applying
	bool pending() { return dirty; }

	void apply_now()
	{
		if (!is_ready || !dirty)
		{
			return;
		}

		dirty = false;

		if (!write_current())
		{
			set_status("Could not write GEMFX_settings.cfg (is the file read-only?).");
			return;
		}

		if (tex_dirty)
		{
			tex_dirty = false;
			queue_textures();
		}

		send_reload_if_allowed();
		set_status("Applied at " + now_text());
	}

	void tick()
	{
		if (!is_ready)
		{
			return;
		}

		// a change was written while the menu was closed; reload as soon as it is safe to
		if (reload_waiting && components::overlay::open)
		{
			send_reload_if_allowed();
		}

		if (!dirty || !live_apply())
		{
			return;
		}

		const auto now = clock_type::now();
		const auto since_change = std::chrono::duration_cast<std::chrono::milliseconds>(now - last_change).count();
		const auto since_first = std::chrono::duration_cast<std::chrono::milliseconds>(now - first_dirty).count();

		if (since_change >= delay_ms() || since_first >= MAX_WAIT_MS)
		{
			apply_now();
		}
	}

	void revert_to_session_start()
	{
		if (!is_ready || session_start.empty())
		{
			return;
		}

		// keep a moved toggle key, otherwise reverting would put the F9 clash back
		const auto keep_toggle = lines[L_KEY_TOGGLE];
		const auto keep_blur = lines[L_KEY_BLUR];
		lines = session_start;
		lines[L_KEY_TOGGLE] = keep_toggle;
		lines[L_KEY_BLUR] = keep_blur;
		clear_group_state();
		tex_dirty = true;
		mark_dirty();
		set_status("Reverted to the values from when the game started.");
	}

	// ---------------------------------------------------------------------- effect groups
	namespace
	{
		constexpr int GROUP_OFF_FLAG = 1 << 30;

		const char* group_dvar(const group g)
		{
			return g == group::gem ? "pl_gemGemOff" : "pl_gemSweetOff";
		}

		const char* group_tab(const group g)
		{
			return g == group::gem ? "GEM Shaders" : "SweetFX";
		}

		// the bit that stands for one effect's enable line in the saved mask
		int group_bit(const group g, const int line)
		{
			return g == group::gem ? line - 1 : line - 60;
		}

		template <typename F>
		void for_each_enable_line(const group g, F&& f)
		{
			for (int i = 0; i < section_count; i++)
			{
				const auto& d = sections[i];
				if (std::strcmp(d.tab, group_tab(g)) == 0 && d.enable_line >= 0)
				{
					const auto bit = group_bit(g, d.enable_line);
					if (bit >= 0 && bit < 30)
					{
						f(d.enable_line, bit);
					}
				}
			}
		}
	}

	bool group_on(const group g)
	{
		const auto saved = game::get_dvar_int(group_dvar(g));
		if ((saved & GROUP_OFF_FLAG) == 0)
		{
			return true;
		}

		// the file was changed some other way (a preset, GemFX's own configurator):
		// if anything in the group is on again, the group is on
		auto any_on = false;
		for_each_enable_line(g, [&](const int line, int)
		{
			any_on = any_on || get(line) != 0;
		});

		if (any_on)
		{
			game::funcs::Dvar_SetIntByName(group_dvar(g), 0);
			return true;
		}

		return false;
	}

	void set_group_on(const group g, const bool on)
	{
		if (!is_ready || on == group_on(g))
		{
			return;
		}

		if (on)
		{
			const auto saved = game::get_dvar_int(group_dvar(g));
			for_each_enable_line(g, [&](const int line, const int bit)
			{
				set(line, (saved >> bit) & 1);
			});

			game::funcs::Dvar_SetIntByName(group_dvar(g), 0);
		}
		else
		{
			auto mask = 0;
			for_each_enable_line(g, [&](const int line, const int bit)
			{
				if (get(line) != 0)
				{
					mask |= 1 << bit;
				}

				set(line, 0);
			});

			game::funcs::Dvar_SetIntByName(group_dvar(g), GROUP_OFF_FLAG | mask);
		}
	}

	void clear_group_state()
	{
		game::funcs::Dvar_SetIntByName(group_dvar(group::gem), 0);
		game::funcs::Dvar_SetIntByName(group_dvar(group::sweet), 0);
	}

	// ---------------------------------------------------------------------- hotkeys
	bool effects_on() { return effects_state; }

	bool toggle_key_conflicts()
	{
		return is_ready && session_key(L_KEY_TOGGLE) == VK_F9_CODE;
	}

	bool can_toggle_effects()
	{
		return is_ready && loaded_at_start && !toggle_key_conflicts();
	}

	void set_effects_on(const bool on)
	{
		if (!can_toggle_effects() || on == effects_state)
		{
			return;
		}

		effects_state = on;
		send_key(session_key(L_KEY_TOGGLE));
	}

	bool move_toggle_key_off_f9()
	{
		if (!is_ready || get(L_KEY_TOGGLE) != VK_F9_CODE)
		{
			return false;
		}

		lines[L_KEY_TOGGLE] = std::to_string(VK_F24_CODE);
		const auto ok = write_current();
		set_status(ok
			? "GemFX's toggle key moved from F9 to F24. Restart the game for it to take effect."
			: "Could not write GEMFX_settings.cfg.");
		return ok;
	}

	// ---------------------------------------------------------------------- presets
	std::vector<std::string> list_presets()
	{
		std::vector<std::string> names;
		if (!is_ready)
		{
			return names;
		}

		std::error_code ec;
		for (const auto& entry : fs::directory_iterator(presets_dir(), ec))
		{
			if (!entry.is_directory(ec))
			{
				continue;
			}

			const auto name = entry.path().filename().string();
			if (name != "current" && fs::exists(entry.path() / "GEMFX_settings.cfg", ec))
			{
				names.push_back(name);
			}
		}

		std::sort(names.begin(), names.end());
		return names;
	}

	bool save_preset(const std::string& name)
	{
		if (!is_ready || !valid_preset_name(name))
		{
			set_status("Preset names are 1-40 letters, numbers, spaces, _ or -.");
			return false;
		}

		std::error_code ec;
		const auto dir = presets_dir() / name;
		fs::create_directories(dir, ec);

		if (!write_lines(dir / "GEMFX_settings.cfg", lines))
		{
			set_status("Could not save preset \"" + name + "\".");
			return false;
		}

		set_status("Saved preset \"" + name + "\".");
		return true;
	}

	bool load_preset(const std::string& name)
	{
		if (!is_ready || !valid_preset_name(name))
		{
			return false;
		}

		auto loaded = read_lines(presets_dir() / name / "GEMFX_settings.cfg");
		if (loaded.empty())
		{
			set_status("Could not read preset \"" + name + "\".");
			return false;
		}

		normalise(loaded);

		// a preset must not replace this machine's own hotkeys or hook settings
		for (const int keep : { 52, 78, 79, 80, 81, 82, 196 })
		{
			loaded[keep] = lines[keep];
		}

		lines = loaded;
		clear_group_state();
		tex_dirty = true;
		mark_dirty();
		set_status("Loaded preset \"" + name + "\".");
		return true;
	}

	// ---------------------------------------------------------------------- install
	bool installed()
	{
		std::error_code ec;
		return fs::exists(exe_dir() / "d3d9.dll", ec) || (is_ready && fs::exists(root_dir / "d3d9.dll", ec));
	}

	bool set_installed(const bool enabled)
	{
		const auto base = is_ready ? root_dir : exe_dir();
		const auto on = base / "d3d9.dll";
		const auto off = base / "d3d9.off";

		std::error_code ec;
		if (enabled && fs::exists(off, ec) && !fs::exists(on, ec))
		{
			fs::rename(off, on, ec);
		}
		else if (!enabled && fs::exists(on, ec) && !fs::exists(off, ec))
		{
			fs::rename(on, off, ec);
		}
		else
		{
			return false;
		}

		return !ec;
	}
}
