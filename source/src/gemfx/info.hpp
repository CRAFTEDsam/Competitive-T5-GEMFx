#pragma once

#include <string>

// Hover text for the GemFX / SweetFX options. The FPS ratings are rough estimates
// of the relative cost of each effect, not measurements.
namespace gemfx
{
	enum class fps_cost
	{
		low,
		medium,
		high,
		extreme,
	};

	struct effect_info
	{
		const char* name;		// matches section_def::name
		const char* what;
		fps_cost cost;
		const char* cost_note;	// may be empty
	};

	const char* fps_cost_name(fps_cost cost);

	// nullptr if there is nothing for this effect
	const effect_info* find_effect(const char* section_name);

	// text for one slider or toggle, nullptr if there is nothing for this line
	const char* line_help(int line);

	// tooltip text for a section header: what it does plus the FPS rating
	std::string effect_tooltip(const char* section_name);

	// tooltip text for one line, with its range and default added
	std::string line_tooltip(int line, int min, int max, int def);
}
