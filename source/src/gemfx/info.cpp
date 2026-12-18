#include <std_include.hpp>

#include <cstring>

#include "info.hpp"

namespace gemfx
{
	namespace
	{
		struct line_text
		{
			int line;
			const char* text;
		};

		constexpr effect_info effects[] = {
			{ "Realistic base shader", "GemFX's Realistic base look: re-lights the scene and changes depth, saturation and shadows. Only used when Base Shader is set to Realistic.", fps_cost::medium, "SSAO inside it is much more expensive than the rest." },
			{ "TrueColor base shader", "GemFX's TrueColor base look, a different balance of color and shadow from Realistic. Only used when Base Shader is set to TrueColor.", fps_cost::medium, "SSAO inside it is much more expensive than the rest." },

			{ "Blur", "Blurs the picture using a power, a radius and a focus value.", fps_cost::medium, "A larger Radius costs more." },
			{ "ClearVision", "GemFX's ClearVision shader. It has no values to adjust, only on or off.", fps_cost::low, "" },
			{ "Davinci", "GemFX's Davinci color shader. It has no values to adjust, only on or off.", fps_cost::low, "" },
			{ "HBO", "Mixes sharpening, a little blur and a color shift for a sharper, punchier picture.", fps_cost::medium, "" },
			{ "Gaussian", "A Gaussian blur and glow pass with several modes.", fps_cost::high, "Cost goes up with Quality." },
			{ "FilmGrain", "Adds film grain over the picture, with separate strength for shadows, mid tones and highlights.", fps_cost::low, "" },
			{ "AmbienteLight", "Makes bright parts of the picture glow and spill light into their surroundings.", fps_cost::high, "" },
			{ "ALVibrance", "GemFX's vibrance shader for AmbienteLight. It has no values to adjust, only on or off.", fps_cost::low, "" },
			{ "NaturalLight", "GemFX's NaturalLight shader. It has no values to adjust, only on or off.", fps_cost::medium, "" },
			{ "GodRays", "Light shafts that stream out from bright areas such as the sun or lamps.", fps_cost::high, "Usually one of the heavier effects." },
			{ "AnamorphicFlares", "Long horizontal streaks of light from bright spots, like an anamorphic movie lens.", fps_cost::high, "" },
			{ "LensFlares", "Lens flare ghosts and halos from bright spots.", fps_cost::high, "" },
			{ "MotionBlur", "Blurs movement. Basic is a simple blur, Smart looks at how the picture is moving.", fps_cost::high, "Smart costs more than Basic." },

			{ "Bloom", "Makes bright areas glow.", fps_cost::medium, "A larger Width costs more." },
			{ "HDR", "Fake HDR: brings out detail in both bright and dark areas.", fps_cost::high, "" },
			{ "LumaSharpen", "Sharpens the picture without adding much noise.", fps_cost::low, "" },
			{ "TechniColor", "A bright, saturated old-film color look.", fps_cost::low, "" },
			{ "DPX", "Gives the colors a cinema film (Cineon) look.", fps_cost::low, "" },
			{ "MonoChrome", "Turns the picture black and white. The three values set how much each color contributes to the grey.", fps_cost::low, "" },
			{ "LiftGammaGain", "Color grading for shadows (lift), mid tones (gamma) and highlights (gain) of each color channel.", fps_cost::low, "" },
			{ "ToneMap", "Overall tone control: gamma, exposure, saturation, bleach and a defog correction.", fps_cost::low, "" },
			{ "Vibrance", "Boosts the colors that are least saturated, so the picture gets more colorful without overdoing colors that are already strong.", fps_cost::low, "" },
			{ "Curves", "Adds contrast with an S-shaped curve.", fps_cost::low, "" },
			{ "Sepia", "Gives the picture a brown, old photograph tint.", fps_cost::low, "" },
			{ "Vignette", "Darkens the edges and corners of the screen.", fps_cost::low, "" },
			{ "Dither", "Hides color banding by adding a tiny amount of noise.", fps_cost::low, "" },
			{ "Border", "Draws colored bars at the screen edges, for example black letterbox bars.", fps_cost::low, "" },
			{ "SplitScreen", "Shows the picture with and without the effects side by side so you can compare.", fps_cost::low, "" },
			{ "Advanced CRT", "Makes the game look like it is on an old CRT monitor, with scan lines and curved glass.", fps_cost::high, "Curvature and Oversample make it cost more." },
			{ "Cartoon", "Draws dark outlines at edges for a cartoon look.", fps_cost::medium, "" },
			{ "Explosion", "A pixel scattering distortion effect.", fps_cost::medium, "" },
		};

		constexpr line_text lines[] = {
			// base shader (the TrueColor lines are mapped onto these, see line_help)
			{ 16, "Screen space ambient occlusion: darkens creases and corners where objects meet. Adds depth, but this is one of the most expensive options here. FPS impact: Extreme." },
			{ 17, "Boosts the colors in the picture." },
			{ 18, "Automatically adds highlights to bright areas." },
			{ 19, "How strongly the depth of the scene is used by the shader. Higher values give a stronger sense of depth." },
			{ 20, "How much the depth information is smoothed. Higher is smoother." },
			{ 21, "Color saturation. Lower is more washed out." },
			{ 22, "Brightness of textures." },
			{ 23, "Brightness of the contrasty parts of the picture." },
			{ 24, "How much ambient light is added to the scene." },
			{ 25, "How dark the shadows are." },
			{ 26, "Overall brightness added by the shader." },

			// GEM shaders
			{ 38, "How wide an area is used for sharpening." },
			{ 39, "How strong the sharpening is." },
			{ 40, "How much blur is mixed in." },
			{ 41, "How much the colors are shifted." },
			{ 42, "Which Gaussian mode is used (0 to 3)." },
			{ 43, "Quality of the Gaussian pass (0 to 3). Higher looks smoother but costs more FPS." },
			{ 44, "Spread of the Gaussian blur (0 to 4)." },
			{ 45, "Warmth of the glow color (0 to 2)." },
			{ 46, "Brightness a pixel must reach before it is included." },
			{ 47, "Exposure of the effect." },
			{ 48, "How strongly the effect is mixed into the picture." },
			{ 49, "How strong the blur is." },
			{ 50, "How far the blur spreads. Larger values cost more FPS." },
			{ 51, "How much of the picture stays in focus." },
			{ 53, "Overall exposure of the grain." },
			{ 54, "Size of the grain." },
			{ 55, "Brightness below which a pixel counts as shadow." },
			{ 56, "Strength of the grain in shadows." },
			{ 57, "Strength of the grain in mid tones." },
			{ 58, "Brightness above which a pixel counts as a highlight." },
			{ 59, "Strength of the grain in highlights." },
			{ 173, "Brightness a pixel must reach before it makes light shafts." },
			{ 174, "Brightness of the light shafts." },
			{ 175, "Red amount of the light shafts." },
			{ 176, "Green amount of the light shafts." },
			{ 177, "Blue amount of the light shafts." },
			{ 178, "Brightness a pixel must reach before it glows." },
			{ 179, "Strength of the glow." },
			{ 180, "Upper limit on how much light is added." },
			{ 181, "Brightness a pixel must reach before it makes a streak." },
			{ 182, "Brightness of the streaks." },
			{ 183, "Brightness a pixel must reach before it makes a flare." },
			{ 184, "Brightness of the flares." },
			{ 185, "Strength of the basic motion blur. 0 is off." },
			{ 186, "Softness of the basic motion blur." },
			{ 187, "Precision of the smart motion blur. 0 is off. Higher costs more FPS." },
			{ 188, "How much of the previous picture the smart blur remembers." },
			{ 189, "Strength of the smart motion blur." },
			{ 190, "Multiplier for the smart motion blur." },

			// SweetFX
			{ 83, "How large the effect is." },
			{ 84, "Strength of the cartoon outlines." },
			{ 85, "How sharp the outline edges are." },
			{ 86, "How strongly the CRT look is applied." },
			{ 87, "Horizontal resolution of the fake CRT." },
			{ 88, "Vertical resolution of the fake CRT." },
			{ 89, "Gamma of the picture going into the CRT effect." },
			{ 90, "Gamma of the simulated monitor." },
			{ 91, "Brightness of the CRT picture." },
			{ 92, "How dark the scan lines are." },
			{ 93, "Gaussian shaped scan lines. 1 is on, 0 is off." },
			{ 94, "Curves the screen like CRT glass. 1 is on, 0 is off. Costs more FPS." },
			{ 95, "How strong the screen curve is." },
			{ 96, "Size of the rounded corners." },
			{ 97, "Distance of the viewer from the screen." },
			{ 98, "Horizontal viewing angle." },
			{ 99, "Vertical viewing angle." },
			{ 100, "How much of the edge of the picture is cut off." },
			{ 101, "Smooths the CRT effect. 1 is on, 0 is off. Costs more FPS." },
			{ 102, "Brightness a pixel must reach before it glows." },
			{ 103, "Strength of the glow." },
			{ 104, "How wide the glow spreads. Larger values cost more FPS." },
			{ 105, "Strength of the HDR effect." },
			{ 106, "How far the HDR effect reaches." },
			{ 107, "Strength of the sharpening." },
			{ 108, "Upper limit on how much sharpening is added, to avoid harsh edges." },
			{ 109, "Which sampling pattern is used (0 to 4). Higher patterns look at more pixels." },
			{ 110, "Offset bias." },
			{ 111, "1 shows only the sharpening so you can see what it does, 0 is the normal picture." },
			{ 112, "How much the TechniColor look is mixed in." },
			{ 113, "Strength of the TechniColor colors." },
			{ 114, "Amount of red removed." },
			{ 115, "Amount of green removed." },
			{ 116, "Amount of blue removed." },
			{ 117, "Red channel curve." },
			{ 118, "Green channel curve." },
			{ 119, "Blue channel curve." },
			{ 120, "Gamma of the film colors." },
			{ 121, "Color saturation." },
			{ 122, "Red color balance." },
			{ 123, "Green color balance." },
			{ 124, "Blue color balance." },
			{ 125, "How much of the film look is mixed with the normal picture." },
			{ 126, "How much red contributes to the grey." },
			{ 127, "How much green contributes to the grey." },
			{ 128, "How much blue contributes to the grey." },
			{ 129, "Red lift, affects the shadows. 100 is no change." },
			{ 130, "Green lift, affects the shadows. 100 is no change." },
			{ 131, "Blue lift, affects the shadows. 100 is no change." },
			{ 132, "Red gamma, affects the mid tones. 100 is no change." },
			{ 133, "Green gamma, affects the mid tones. 100 is no change." },
			{ 134, "Blue gamma, affects the mid tones. 100 is no change." },
			{ 135, "Red gain, affects the highlights. 100 is no change." },
			{ 136, "Green gain, affects the highlights. 100 is no change." },
			{ 137, "Blue gain, affects the highlights. 100 is no change." },
			{ 138, "Overall gamma. 100 is no change." },
			{ 139, "Overall exposure. 100 is no change." },
			{ 140, "Color saturation. 100 is no change." },
			{ 141, "Bleach bypass: washed out, high contrast film look." },
			{ 142, "How much haze is removed." },
			{ 143, "Red part of the haze color." },
			{ 144, "Green part of the haze color." },
			{ 145, "Blue part of the haze color." },
			{ 146, "How much the colors are boosted." },
			{ 147, "Red balance of the boost." },
			{ 148, "Green balance of the boost." },
			{ 149, "Blue balance of the boost." },
			{ 150, "Which part of the picture the curve affects (0 to 2)." },
			{ 151, "How much contrast is added." },
			{ 152, "Which curve shape is used (1 to 9)." },
			{ 153, "Red part of the tint." },
			{ 154, "Green part of the tint." },
			{ 155, "Blue part of the tint." },
			{ 156, "How much of the picture is turned grey." },
			{ 157, "How strong the sepia tint is." },
			{ 158, "Shape of the dark area. 100 is a circle." },
			{ 159, "Size of the dark area." },
			{ 160, "How dark the edges get." },
			{ 161, "How quickly the picture fades to dark." },
			{ 162, "Horizontal center of the vignette. 500 is the middle." },
			{ 163, "Vertical center of the vignette. 500 is the middle." },
			{ 164, "Dither method: 1 or 2." },
			{ 165, "Width of the bars on the left and right." },
			{ 166, "Height of the bars on the top and bottom." },
			{ 167, "Red part of the bar color." },
			{ 168, "Green part of the bar color." },
			{ 169, "Blue part of the bar color." },
			{ 170, "How the screen is split to compare with and without the effects (0 to 5)." },
		};
	}

	const char* fps_cost_name(const fps_cost cost)
	{
		switch (cost)
		{
		case fps_cost::low: return "Low";
		case fps_cost::medium: return "Medium";
		case fps_cost::high: return "High";
		case fps_cost::extreme: return "Extreme";
		}

		return "";
	}

	const effect_info* find_effect(const char* section_name)
	{
		for (const auto& e : effects)
		{
			if (std::strcmp(e.name, section_name) == 0)
			{
				return &e;
			}
		}

		return nullptr;
	}

	const char* line_help(int line)
	{
		// the TrueColor base shader uses the same controls as Realistic, 11 lines further on
		if (line >= 27 && line <= 37)
		{
			line -= 11;
		}

		for (const auto& l : lines)
		{
			if (l.line == line)
			{
				return l.text;
			}
		}

		return nullptr;
	}

	std::string effect_tooltip(const char* section_name)
	{
		const auto* e = find_effect(section_name);
		if (!e)
		{
			return {};
		}

		std::string text = e->what;
		text += "\n\nFPS impact: ";
		text += fps_cost_name(e->cost);
		text += " (rough estimate, depends on your graphics card and resolution)";

		if (e->cost_note && e->cost_note[0])
		{
			text += "\n";
			text += e->cost_note;
		}

		return text;
	}

	std::string line_tooltip(const int line, const int min, const int max, const int def)
	{
		const auto* help = line_help(line);
		if (!help)
		{
			return {};
		}

		std::string text = help;
		text += "\n\nRange " + std::to_string(min) + " to " + std::to_string(max) + ", default " + std::to_string(def) + ". Right-click a slider to reset it.";
		return text;
	}
}
