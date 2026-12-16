#pragma once

namespace cheat_sheet
{
	extern std::set<int> insta_rounds;

	struct table_entry_t
	{
		const char* key;
		const char* value;
	};

	struct nuke_times_t
	{
		std::vector<table_entry_t> solo;
		std::vector<table_entry_t> two;
		std::vector<table_entry_t> three;
		std::vector<table_entry_t> four;
	};

	struct map_record_t
	{
		const char* map;
		const char* version;
		const char* predicted;
		const char* legitimate;
		const char* notes;
	};

	struct contributor_group_t
	{
		const char* name;
		std::vector<const char*> items;
	};

	void draw();
}
