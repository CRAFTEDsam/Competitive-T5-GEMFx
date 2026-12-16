#include <std_include.hpp>

#include "settings/overlay/style.hpp"
#include "cheat_sheet.hpp"

#include "components/rounds.hpp"
#include "components/round_sph.hpp"
#include "components/overlay.hpp"
#include "components/game_timer.hpp"

#include <utils/timer.hpp>

namespace cheat_sheet
{
	using namespace components;

	static nuke_times_t nuke_times =
	{
		// solo
		{
			{ "1", "10.5" },
			{ "2", "14" },
			{ "3", "22.8" },
			{ "4", "30.6" },
			{ "5", "40.25" },
			{ "6", "42.9" },
			{ "7", "41.85" },
			{ "8", "40.5" },
			{ "9", "40.6" },
			{ "10", "43.2" },
			{ "11", "42.9" },
			{ "12", "43.75" },
			{ "13", "45.6" },
			{ "14", "46" },
			{ "15", "47.3" },
			{ "16", "48.3" },
			{ "17", "49" },
			{ "18", "49.4" },
			{ "19", "49.5" },
			{ "20", "50.15" },
			{ "21", "49.6" },
			{ "22", "52.8" },
			{ "23", "52.5" },
			{ "24", "51.8" },
			{ "25", "55.3" },
			{ "26", "53.95" },
			{ "27", "57.2" },
			{ "28", "55.8" },
			{ "29", "58.8" },
			{ "30", "57.2" },
			{ "31", "59.95" },
			{ "32", "57.5" },
			{ "33", "1:00.5" },
			{ "34", "57.15" },
			{ "35", "59.85" },
		},

		// 2p
		{
			{ "1", "12.3" },
			{ "2", "15.6" },
			{ "3", "25.9" },
			{ "4", "35" },
			{ "5", "44.2" },
			{ "6", "48" },
			{ "7", "46.5" },
			{ "8", "46.4" },
			{ "9", "46.2" },
			{ "10", "53.3" },
			{ "11", "55" },
			{ "12", "57.6" },
			{ "13", "1:00.95" },
			{ "14", "1:03.8" },
			{ "15", "1:06.15" },
			{ "16", "1:09" },
			{ "17", "1:11.25" },
			{ "18", "1:12.9" },
			{ "19", "1:13.95" },
			{ "20", "1:16" },
			{ "21", "1:16.5" },
			{ "22", "1:22.5" },
			{ "23", "1:22.6" },
			{ "24", "1:21.9" },
			{ "25", "1:27.75" },
			{ "26", "1:26.4" },
			{ "27", "1:32.4" },
			{ "28", "1:30.2" },
			{ "29", "1:35.7" },
			{ "30", "1:32.5" },
			{ "31", "1:37.5" },
			{ "32", "1:33.15" },
			{ "33", "1:38.55" },
			{ "34", "1:32.4" },
			{ "35", "1:37.2" },
		},

		// 3p
		{
			{ "1", "16.4" },
			{ "2", "17.55" },
			{ "3", "31.45" },
			{ "4", "42" },
			{ "5", "52.7" },
			{ "6", "59.2" },
			{ "7", "58.5" },
			{ "8", "1:00.9" },
			{ "9", "1:01.6" },
			{ "10", "1:16.7" },
			{ "11", "1:22.5" },
			{ "12", "1:28.8" },
			{ "13", "1:35.45" },
			{ "14", "1:42.3" },
			{ "15", "1:49.2" },
			{ "16", "1:55" },
			{ "17", "2:00.65" },
			{ "18", "2:05.1" },
			{ "19", "2:09.2" },
			{ "20", "2:13.6" },
			{ "21", "2:15.75" },
			{ "22", "2:27.75" },
			{ "23", "2:29.1" },
			{ "24", "2:29.5" },
			{ "25", "2:41.2" },
			{ "26", "2:39.6" },
			{ "27", "2:51" },
			{ "28", "2:47.75" },
			{ "29", "2:58.75" },
			{ "30", "2:53.5" },
			{ "31", "3:04" },
			{ "32", "2:55.95" },
			{ "33", "3:06.75" },
			{ "34", "2:55.6" },
			{ "35", "3:05.6" },
		},

		// 4p
		{
			{ "1", "18.45" },
			{ "2", "21.45" },
			{ "3", "37" },
			{ "4", "49" },
			{ "5", "1:01.2" },
			{ "6", "1:10.4" },
			{ "7", "1:12" },
			{ "8", "1:13.95" },
			{ "9", "1:17" },
			{ "10", "1:40.1" },
			{ "11", "1:50" },
			{ "12", "2:00" },
			{ "13", "2:11.1" },
			{ "14", "2:20.8" },
			{ "15", "2:31.2" },
			{ "16", "2:41" },
			{ "17", "2:50.05" },
			{ "18", "2:57.3" },
			{ "19", "3:04.45" },
			{ "20", "3:11.2" },
			{ "21", "3:15.75" },
			{ "22", "3:33" },
			{ "23", "3:35.6" },
			{ "24", "3:37.1" },
			{ "25", "3:54" },
			{ "26", "3:52.8" },
			{ "27", "4:09.6" },
			{ "28", "4:05.3" },
			{ "29", "4:22.35" },
			{ "30", "4:14.5" },
			{ "31", "4:30.5" },
			{ "32", "4:18.75" },
			{ "33", "4:34.95" },
			{ "34", "4:18.8" },
			{ "35", "4:33.6" },
		}
	};

	static std::vector<table_entry_t> claymores_per_round =
	{
		{ "30-33",	"2" },
		{ "34-39",	"3" },
		{ "40-43",	"4" },
		{ "44-46",	"5" },
		{ "47-49",	"6" },
		{ "50-51",	"7" },
		{ "52-53",	"8" },
		{ "54",		"9" },
		{ "55-56",	"10" },
		{ "57",		"11" },
		{ "58",		"12" },
		{ "59",		"13" },
		{ "60-61",	"14" },
		{ "62",		"15" },
		{ "63",		"17" },
		{ "64",		"18" },
		{ "65",		"21" },
		{ "66",		"22" },
		{ "67",		"24" },
		{ "68",		"26" },
		{ "69",		"28" },
		{ "70",		"31" },
		{ "71",		"33" },
		{ "72",		"36" },
		{ "73",		"39" },
		{ "74",		"42" },
		{ "75",		"46" },
	};

	static std::vector<table_entry_t> insta_work_rounds =
	{
		{ "139", "1 shot" },
		{ "147", "1 shot" },
		{ "148", "1 shot" },
		{ "154", "2 shots" },
		{ "155", "1 shot" },
		{ "161", "2 shots" },
	};

	static std::vector<table_entry_t> scav_per_round =
	{
		{ "1-33",	"1 shot" },
		{ "34-41",	"2 shots" },
		{ "42-45",	"3 shots" },
		{ "46-48",	"4 shots" },
		{ "49-50",	"5 shots" },
		{ "51-52",	"6 shots" },
		{ "53-54",	"7 shots" },
		{ "55",		"8 shots" },
		{ "56-57",	"9 shots" },
		{ "58-59",	"11 shots" },
		{ "60-61",	"13 shots" },
		{ "62-63",	"15 shots" },
		{ "64-65",	"18 shots" },
		{ "66-67",	"22 shots" },
		{ "68-69",	"27 shots" },
		{ "70-71",	"32 shots" },
		{ "72-73",	"39 shots" },
		{ "74-75",	"47 shots" },
		{ "76-77",	"57 shots" },
		{ "78",		"69 shots" },
	};

	std::set<int> insta_rounds =
	{
		163, 165, 167, 169,
		171, 173, 175, 177, 179,
		181, 183, 185, 188, 189,
		191, 194, 196, 197, 199,
		202, 204, 205, 207,
		210, 211, 214, 216, 217, 219,
		222, 224, 225, 228, 229,
		231, 234, 236, 237, 239,
		242, 243, 246, 248, 249,
		252, 253, 255, 258, 259,
		262, 264, 265
	};

	static const char* const pull_trap_note = "Pulling traps will leak 1 permanent variable.";

	static const std::vector<const char*> global_box_error_factors =
	{
		"Box Error is based on the amount of \"variables\" accumulated, however it is only one of many in-game actions that can \"leak\" variables, others are temporary but most permanent. You only get 65535 variables to work with.",
		"Versions of the game before the Rezzurection DLC have double the box error, due to the hacker device being added in Moon.",
		"A hit on the box on the latest version of the game is the equivalent of 5 variables. This will be the most common permanent variable leak on most maps.",
		"Shooting the M16 grenade launcher leaks 1 permanent variable.",
		"Shooting the M72 Law or China Lake normally leaks 1 permanent variable per shot. Holding down shoot with the M72 Anarchy until the clip runs out only leaks permanent 1 variable per clip.",
		"1 claymore will take away 2 and a half permanent box hits. Betties will still consume some permanent variables, but it is a significantly lower amount.",
		"Falling from high distances, such as the top of lighthouse on Call of The Dead or the PHD platform on Ascension, will temporarily increase your variables by 500-600, this can error the game very early.",
		"Spraying the horde with a bullet weapon will temporarily spike your variables by about 90-100, which can error your game early, due to temporary variable consumption from gaining points.",
		"Any attraction weapon, such as the Awful Lawton, will temporarily leak about 50-90 variables PER SHOT until the zombies attracted to it die. Using more will leak even more.",
	};

	static const std::vector<contributor_group_t> map_box_error_factors =
	{
		{
			"Kino",
			{
				"The mannequin with blood on it in the dressing room will leak 8-12 permanent variables every time you step near it.",
			}
		},
		{
			"Call of The Dead",
			{
				"Allowing the zombies to take any zipline will spike your variables by a significant amount, causing an early error.",
				"Allowing the zombies to go into the water will spike your variables by a significant amount, causing an early error.",
			}
		},
		{
			"Shang",
			{
				"Killing the first room monkeys will free up 100 variables per monkey, even more if you use the babygun or konami code to kill them. In Co-Op, if a player stays in MPL or the first room, they will not respawn, this is useful for gaining box hits during a trade.",
			}
		},
		{
			"Shi No Numa",
			{
				"Each flogger activation will leak permanent variables. How much is unknown at this time.",
				"Each zipline activation when going up to the main hut will leak permanent variables. The exact amount is unclear, it is predicted to be between 1-5.",
				pull_trap_note,
			}
		},
		{
			"Der Riese",
			{
				pull_trap_note,
				"Completing the Fly Trap easter egg will free up a small amount of variables. It is currently unknown how much.",
			}
		},
		{
			"Verruckt",
			{
				pull_trap_note,
			}
		},
	};

	static const std::vector<const char*> box_error_misinformation =
	{
		"Blinking HUD elements, such as the Waffe icon on Call of The Dead, does NOT leak variables.",
		"Throwing a Semtex does NOT leak variables.",
		"Killing zombies with the centrifuge on Ascension does NOT leak variables.",
	};

	static const std::vector<map_record_t> reset_times =
	{
		{ "Kino Der Toten", "Latest", "76:00", "76:01:49", "Games played with novas active will vary by as much as 2 hours." },
		{ "", "1.0 - 1.1", "around 78:00", "N/A", "" },
		{ "\"FIVE\"", "Latest", "71:00", "70:57:00", "" },
		{ "", "1.0 - 1.1", "around 74:00", "N/A", "" },
		{ "Ascension", "Latest", "70:20", "70:50:58", "" },
		{ "", "1.2", "Untested", "N/A", "" },
		{ "Call of The Dead", "Latest", "78:15", "77:33:29", "Finishing the easter egg will add a bunch of entities permanently.\nNo power reduces entities by an amount we haven't measured yet." },
		{ "", "1.4", "Untested", "N/A", "" },
		{ "Shang", "Latest", "68:45", "70:12:34", "Sample size for Shang is very small. Optimal reset time may be longer.\nNo power reduces entities by an amount we haven't measured yet." },
		{ "", "1.6", "Untested", "N/A", "" },
		{ "Moon", "Latest", "77:00", "77:01:31", "" },
		{ "", "1.9", "Untested", "N/A", "" },
		{ "Verruckt", "Latest", "85:00", "84:57:45", "" },
		{ "", "1.9", "Untested", "N/A", "" },
		{ "Shi No Numa", "Latest", "around 100:00:00", "98:47:48", "" },
		{ "", "1.9", "Untested", "N/A", "" },
		{ "Der Riese", "Latest", "77:40-77:45", "77:26:19", "" },
		{ "", "1.9", "Untested", "N/A", "" },
	};

	static const std::vector<map_record_t> box_error_records =
	{
		{ "Kino Der Toten", "Latest", "Untested", "2375 (didn't error)", "It is very unlikely you will hit box error on this map." },
		{ "", "1.0", "Untested", "N/A", "" },
		{ "\"FIVE\" (No Power)", "Latest", "Untested", "3190 (didn't error)", "" },
		{ "", "1.0", "Untested", "N/A", "" },
		{ "Ascension", "Latest", "3600+ w/ HK + M16", "3673 (didn't error)", "" },
		{ "", "1.2", "Untested", "N/A", "" },
		{ "Ascension (No Power)", "Latest", "4650-4700", "4699", "" },
		{ "", "1.2", "9200+", "N/A", "" },
		{ "Call of The Dead", "Latest", "3600-3700", "3714", "Graphic content set to \"unrestricted\" can lower box error by over 1000 hits.\nKilling zombies in the water is a leak. By how much is unknown at this time.\nPicking up the fuse early on will help prolong the box error, as the crew won't be spamming voicelines, which leaks an unmeasured amount of permanent variables." },
		{ "", "1.4", "7000+", "N/A", "" },
		{ "Shangri-La", "Latest", "3000+", "2865 (no power)", "For games that use noob tube spam on instas, expected error should be around 1500 box hits." },
		{ "", "1.6", "Untested", "N/A", "" },
		{ "Moon", "Latest", "3000+", "2790 (didn't error)", "Box error is avoidable on this map, as hacking the box will clear any leaked variables from hitting the box." },
		{ "Nacht Der Untoten", "Latest", "4900", "4909", "" },
		{ "Verruckt (No Power)", "Latest", "Untested", "N/A", "" },
		{ "Shi No Numa", "Latest", "Untested", "N/A", "" },
		{ "Der Riese", "Latest", "2800", "2821", "" },
	};

	static const std::vector<const char*> reset_factors =
	{
		"\"Reset\" is when the map restarts after the entity counter reaches the signed 32 bit integer limit.",
		"1 entity = 12-15 minutes, it depends on the map's base entities. Each map is different.",
		"In Co-Op, each player is 1 entity.",
		"Removing the Quick Revive machine saves 3 entities.",
		"Playing with Mule Kick disabled removes 3 entities with the power on, 2 entities with the power off.",
		"Automatic Turrets add 1 entity while active.",
		"Tiny corpses extends the reset time by a significant amount. Console can not change corpse count for some reason, making PC the most optimal platform.",
		"Fast restarting/Restart level will carry over all entities accumulated during the previous session.",
		"Reloading the map from the loading screen, map_restart command or normal map command will reset the entity counter to 0.",
		"Changing \"Graphic Content\" in the settings to \"Reduced\" will increase reset time.",
		"\"Debris\" style doors are entities, the number of which depends on how many objects the debris is made up of.",
		"Pre Patch versions of each map has a longer reset due to Treyarch patching out of bounds exploits with invisible entities.",
		"COTD/Shang/Moon: Doing the EE song removes 3 entities.",
		"Shang: Going underground or leaving the maze increases reset time by a significant amount, as the monkeys in the first room despawn.",
		"SNN: Activating the zipline will add 4 permanent entities upon the first activation.",
	};

	namespace
	{
		void draw_numbered_list(const std::vector<const char*>& items)
		{
			const float text_offset = ImGui::CalcTextSize("00. ").x;

			for (std::size_t i = 0; i < items.size(); ++i)
			{
				const float start_x = ImGui::GetCursorPosX();
				ImGui::Text("%zu.", i + 1);
				ImGui::SameLine();
				ImGui::SetCursorPosX(start_x + text_offset);
				ImGui::TextWrapped("%s", items[i]);
			}
		}

		void draw_contributor_groups(const std::vector<contributor_group_t>& groups)
		{
			for (const auto& group : groups)
			{
				if (ImGui::CollapsingHeader(group.name))
				{
					draw_numbered_list(group.items);
				}
			}
		}

		void draw_map_record_table(
			const char* id,
			const char* predicted_header,
			const char* legitimate_header,
			const std::vector<map_record_t>& records)
		{
			const char* columns[] = { "Map", "Version", predicted_header, legitimate_header, "Notes" };

			if (!ImGui::BeginTable(id, IM_ARRAYSIZE(columns), ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg))
			{
				return;
			}

			for (int i = 0; i < IM_ARRAYSIZE(columns); ++i)
			{
				const bool is_notes = i == IM_ARRAYSIZE(columns) - 1;
				ImGui::TableSetupColumn(columns[i], is_notes ? ImGuiTableColumnFlags_WidthStretch : ImGuiTableColumnFlags_WidthFixed);
			}

			ImGui::TableHeadersRow();

			for (const auto& row : records)
			{
				ImGui::TableNextRow();

				for (const char* cell : { row.map, row.version, row.predicted, row.legitimate })
				{
					ImGui::TableNextColumn();
					ImGui::TextUnformatted(cell);
				}

				ImGui::TableNextColumn();
				ImGui::TextWrapped("%s", row.notes);
			}

			ImGui::EndTable();
		}

		float calc_table_height(int rows, int max_rows)
		{
			auto& style = ImGui::GetStyle();
			auto row_height = ImGui::GetTextLineHeight() + style.CellPadding.y * 2.0f;
			auto header_height = row_height;
			return header_height + (std::min(rows, max_rows) * row_height);
		}

		template <typename T, typename draw_row_t>
		void draw_table(
			const char* id,
			const char* name,
			const char* description,
			const std::vector<T>& data,
			const std::vector<const char*>& columns,
			const float width,
			const int max_rows,
			draw_row_t&& draw_row
		)
		{
			if (columns.empty())
			{
				return;
			}

			const auto table_flags = ImGuiTableFlags_SizingFixedFit
				| ImGuiTableFlags_Borders
				| ImGuiTableFlags_RowBg
				| ImGuiTableFlags_ScrollY;

			const float table_height = calc_table_height(data.size(), max_rows);
			const auto table_size = ImVec2(::overlay::style::scaled(width), table_height);

			ImGui::BeginGroup();

			if (name)
			{
				ImGui::SeparatorText(name);
			}

			if (description)
			{
				ImGui::TextWrapped(description);
			}

			if (ImGui::BeginTable(
				id,
				static_cast<int>(columns.size()),
				table_flags,
				table_size))
			{
				// headers
				for (const auto* column : columns)
				{
					ImGui::TableSetupColumn(column);
				}

				ImGui::TableHeadersRow();

				// rows
				for (const auto& item : data)
				{
					ImGui::TableNextRow();
					draw_row(item);
				}

				ImGui::EndTable();
			}

			ImGui::EndGroup();
		}
	}

	void draw()
	{
		if (ImGui::BeginTabItem("Cheat Sheet"))
		{
			components::overlay::current_category = nullptr;
			const auto& special_rounds = rounds::special_rounds;

		#ifdef STAGING_BUILD
			if (const auto round = rounds::get_round_number())
			{
				ImGui::Text("Current Round: %i", *round);
			}
			else
			{
				ImGui::TextUnformatted("Current Round: Unavailable");
			}
		#endif

			// round times
			{
				const auto& times = game_timer::get_times();
				draw_table(
					"round_times_table",
					nullptr,
					"Round Times",
					times,
					{ "Round", "Time" },
					235.0f,
					5,
					[](const auto& data)
					{
						ImGui::TableSetColumnIndex(0);
						ImGui::Text("%i", data.round);

						ImGui::TableSetColumnIndex(1);
						const auto time = utils::timer::Timer::format(data.accumulated);
						ImGui::Text("%s", time.c_str());
					}
				);
			}

			ImGui::SameLine();

			draw_table(
				"round_sph_table",
				nullptr,
				"Round SPH",
				round_sph::get_history(),
				{ "Round", "SPH" },
				180.0f,
				5,
				[](const auto& data)
				{
					ImGui::TableSetColumnIndex(0);
					ImGui::Text("%d", data.round);

					ImGui::TableSetColumnIndex(1);
					ImGui::TextUnformatted(data.value.c_str());
				}
			);

			ImGui::SameLine();

			// !dogs !doc !monks
			{
				std::vector<int> special_round_entries{};
				special_round_entries.reserve(special_rounds.size());
				for (auto round : special_rounds)
				{
					special_round_entries.emplace_back(round);
				}

				draw_table(
					"special_rounds_table",
					nullptr,
					"Special Rounds",
					special_round_entries,
					{ "Round" },
					125.0f,
					5,
					[](const auto& data)
					{
						ImGui::TableSetColumnIndex(0);
						ImGui::Text("%d", data);
					}
				);
			}

			ImGui::SameLine();

			// !missed
			{
				std::vector<int> missed_instas_entries{};
				for (auto round : special_rounds)
				{
					const bool is_insta_round = insta_rounds.contains(round);
					if (!is_insta_round)
					{
						continue;
					}

					missed_instas_entries.emplace_back(round);
				}

				draw_table(
					"missed_instas_table",
					nullptr,
					"Missed Instas",
					missed_instas_entries,
					{ "Round" },
					125.0f,
					5,
					[](const auto& data)
					{
						ImGui::TableSetColumnIndex(0);
						ImGui::Text("%d", data);
					}
				);
			}

			ImGui::SeparatorText("Common Information");

			// nuke times
			draw_table(
				"nuke_times_table",
				nullptr,
				"Nuke Times (Solo)",
				nuke_times.solo,
				{ "Round", "Time" },
				235.0f,
				5,
				[](const auto& data)
				{
					ImGui::TableSetColumnIndex(0);
					ImGui::Text("%s", data.key);

					ImGui::TableSetColumnIndex(1);
					ImGui::Text("%s", data.value);
				}
			);

			ImGui::SameLine();

			draw_table(
				"nuke_times2p_table",
				nullptr,
				"Nuke Times (2P)",
				nuke_times.two,
				{ "Round", "Time" },
				235.0f,
				5,
				[](const auto& data)
				{
					ImGui::TableSetColumnIndex(0);
					ImGui::Text("%s", data.key);

					ImGui::TableSetColumnIndex(1);
					ImGui::Text("%s", data.value);
				}
			);

			ImGui::SameLine();

			draw_table(
				"nuke_times3p_table",
				nullptr,
				"Nuke Times (3P)",
				nuke_times.three,
				{ "Round", "Time" },
				235.0f,
				5,
				[](const auto& data)
				{
					ImGui::TableSetColumnIndex(0);
					ImGui::Text("%s", data.key);

					ImGui::TableSetColumnIndex(1);
					ImGui::Text("%s", data.value);
				}
			);

			ImGui::SameLine();

			draw_table(
				"nuke_times4p_table",
				nullptr,
				"Nuke Times (4P)",
				nuke_times.four,
				{ "Round", "Time" },
				235.0f,
				5,
				[](const auto& data)
				{
					ImGui::TableSetColumnIndex(0);
					ImGui::Text("%s", data.key);

					ImGui::TableSetColumnIndex(1);
					ImGui::Text("%s", data.value);
				}
			);

			ImGui::Separator();

			// 2nd row of info tables
			draw_table(
				"claymores_table",
				nullptr,
				"Claymores Per Round",
				claymores_per_round,
				{ "Rounds", "Claymores" },
				235.0f,
				5,
				[](const auto& data)
				{
					ImGui::TableSetColumnIndex(0);
					ImGui::Text("%s", data.key);

					ImGui::TableSetColumnIndex(1);
					ImGui::Text("%s", data.value);
				}
			);

			ImGui::SameLine();

			draw_table(
				"scav_shots_table",
				nullptr,
				"Scavenger Shots Per Round",
				scav_per_round,
				{ "Round", "Shots to Kill" },
				250.0f,
				5,
				[](const auto& data)
				{
					ImGui::TableSetColumnIndex(0);
					ImGui::Text("%s", data.key);

					ImGui::TableSetColumnIndex(1);
					ImGui::Text("%s", data.value);
				}
			);

			ImGui::SameLine();

			draw_table(
				"insta_work_table",
				nullptr,
				"Insta Kill Drop Working Rounds",
				insta_work_rounds,
				{ "Round", "Shots to Kill" },
				235.0f,
				5,
				[](const auto& data)
				{
					ImGui::TableSetColumnIndex(0);
					ImGui::Text("%s", data.key);

					ImGui::TableSetColumnIndex(1);
					ImGui::Text("%s", data.value);
				}
			);

			ImGui::Separator();

			ImGui::Text("All Known Insta Kill Rounds");
			if (ImGui::BeginTable(
				"insta_rounds_table",
				4,
				ImGuiTableFlags_Borders |
				ImGuiTableFlags_RowBg |
				ImGuiTableFlags_SizingStretchSame))
			{
				for (auto round : insta_rounds)
				{
					ImGui::TableNextColumn();
					ImGui::Text("%d", round);
				}

				ImGui::EndTable();
			}

			ImGui::SeparatorText("Map Reset Times");
			draw_map_record_table("reset_times_table", "Predicted Time", "Longest Legitimate Time", reset_times);

			ImGui::SeparatorText("Reset Factors");
			draw_numbered_list(reset_factors);

			ImGui::SeparatorText("Box Error");
			draw_map_record_table("box_error_table", "Predicted Amount", "Most Legitimate Amount", box_error_records);

			ImGui::SeparatorText("Global Box Error Factors");
			draw_numbered_list(global_box_error_factors);

			ImGui::SeparatorText("Map Specific Box Error Factors");
			draw_contributor_groups(map_box_error_factors);

			ImGui::SeparatorText("Common Box Error Misinformation");
			draw_numbered_list(box_error_misinformation);

			ImGui::EndTabItem();
		}
	}
}
