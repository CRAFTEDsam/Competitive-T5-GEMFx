// Generated from the official GEMFX configurator's save routine (labels, ranges, defaults).
#pragma once
namespace gemfx
{
	struct slider_def { int line; const char* label; int min; int max; int def; };
	struct toggle_def { int line; const char* label; int def; };
	struct section_def { const char* tab; const char* name; int enable_line; int mode_required; const toggle_def* toggles; int toggle_count; const slider_def* sliders; int slider_count; };
	inline constexpr slider_def sliders_0[] = {
	{ 19, "Scene Depth", 100, 200, 102 },
	{ 20, "Filter Depth", 0, 20, 2 },
	{ 21, "Saturation", 0, 100, 92 },
	{ 22, "Tex Bright", 100, 200, 126 },
	{ 23, "Contr Bright", 0, 200, 90 },
	{ 24, "Amb Light", 0, 200, 128 },
	{ 25, "Shadow Depth", 0, 100, 62 },
	{ 26, "Shader Bright", 0, 100, 25 }
	};
	inline constexpr toggle_def toggles_0[] = {
	{ 16, "SSAO", 0 },
	{ 17, "Color Boost", 0 },
	{ 18, "Auto HighLight", 0 }
	};
	inline constexpr slider_def sliders_1[] = {
	{ 30, "Scene Depth", 100, 200, 103 },
	{ 31, "Filter Depth", 0, 20, 6 },
	{ 32, "Saturation", 0, 100, 95 },
	{ 33, "Tex Bright", 100, 200, 120 },
	{ 34, "Contr Bright", 0, 200, 86 },
	{ 35, "Amb Light", 0, 200, 150 },
	{ 36, "Shadow Depth", 0, 100, 92 },
	{ 37, "Shader Bright", 0, 100, 25 }
	};
	inline constexpr toggle_def toggles_1[] = {
	{ 27, "SSAO", 0 },
	{ 28, "Color Boost", 1 },
	{ 29, "Auto HighLight", 0 }
	};
	inline constexpr slider_def sliders_2[] = {
	{ 49, "Power", 0, 1000, 50 },
	{ 50, "Radius", 0, 1000, 200 },
	{ 51, "Focus", 0, 100, 44 }
	};
	inline constexpr toggle_def toggles_2[] = {
	{ -1, "", 0 }
	};
	inline constexpr slider_def sliders_3[] = {
	{ -1, "", 0, 0, 0 }
	};
	inline constexpr toggle_def toggles_3[] = {
	{ -1, "", 0 }
	};
	inline constexpr slider_def sliders_4[] = {
	{ -1, "", 0, 0, 0 }
	};
	inline constexpr toggle_def toggles_4[] = {
	{ -1, "", 0 }
	};
	inline constexpr slider_def sliders_5[] = {
	{ 38, "Sharp Range", 0, 200, 74 },
	{ 39, "Sharp Amount", 0, 100, 42 },
	{ 40, "Blur Amount", 0, 100, 18 },
	{ 41, "Shift Amount", 0, 500, 295 }
	};
	inline constexpr toggle_def toggles_5[] = {
	{ -1, "", 0 }
	};
	inline constexpr slider_def sliders_6[] = {
	{ 42, "Effect", 0, 3, 0 },
	{ 43, "Quality", 0, 3, 0 },
	{ 44, "Sigma", 0, 4, 0 },
	{ 45, "Warmth", 0, 2, 0 },
	{ 46, "Threshold", 0, 100, 0 },
	{ 47, "Exposure", 0, 100, 100 },
	{ 48, "Strength", 0, 100, 17 }
	};
	inline constexpr toggle_def toggles_6[] = {
	{ -1, "", 0 }
	};
	inline constexpr slider_def sliders_7[] = {
	{ 53, "General: Exposure", 0, 100, 35 },
	{ 54, "General: Size", 0, 100, 45 },
	{ 55, "Shadows: Threshold", 0, 100, 25 },
	{ 56, "Shadows: Intensity", 0, 100, 45 },
	{ 57, "MidTones: Intensity", 0, 100, 45 },
	{ 58, "HighLights: Threshold", 0, 100, 75 },
	{ 59, "HighLights: Intensity", 0, 100, 45 }
	};
	inline constexpr toggle_def toggles_7[] = {
	{ -1, "", 0 }
	};
	inline constexpr slider_def sliders_8[] = {
	{ 178, "Threshold", 0, 100, 45 },
	{ 179, "Intensity", 0, 200, 150 },
	{ 180, "Limit", 0, 100, 15 }
	};
	inline constexpr toggle_def toggles_8[] = {
	{ -1, "", 0 }
	};
	inline constexpr slider_def sliders_9[] = {
	{ -1, "", 0, 0, 0 }
	};
	inline constexpr toggle_def toggles_9[] = {
	{ -1, "", 0 }
	};
	inline constexpr slider_def sliders_10[] = {
	{ -1, "", 0, 0, 0 }
	};
	inline constexpr toggle_def toggles_10[] = {
	{ -1, "", 0 }
	};
	inline constexpr slider_def sliders_11[] = {
	{ 173, "Threshold", 0, 1000, 876 },
	{ 174, "Intensity", 0, 100, 20 },
	{ 175, "Red", 0, 100, 100 },
	{ 176, "Green", 0, 100, 100 },
	{ 177, "Blue", 0, 100, 100 }
	};
	inline constexpr toggle_def toggles_11[] = {
	{ -1, "", 0 }
	};
	inline constexpr slider_def sliders_12[] = {
	{ 181, "Threshold", 0, 100, 20 },
	{ 182, "Intensity", 0, 200, 200 }
	};
	inline constexpr toggle_def toggles_12[] = {
	{ -1, "", 0 }
	};
	inline constexpr slider_def sliders_13[] = {
	{ 183, "Threshold", 0, 200, 70 },
	{ 184, "Intensity", 0, 200, 105 }
	};
	inline constexpr toggle_def toggles_13[] = {
	{ -1, "", 0 }
	};
	inline constexpr slider_def sliders_14[] = {
	{ 185, "Basic: Intensity", 0, 100, 0 },
	{ 186, "Basic: Softness", 0, 100, 35 },
	{ 187, "Smart: Precision", 0, 100, 0 },
	{ 188, "Smart: Recall", 0, 100, 40 },
	{ 189, "Smart: Smart Intensity", 0, 100, 94 },
	{ 190, "Smart: Multiplier", 0, 1000, 350 }
	};
	inline constexpr toggle_def toggles_14[] = {
	{ -1, "", 0 }
	};
	inline constexpr slider_def sliders_15[] = {
	{ 102, "Threshold", 0, 500, 202 },
	{ 103, "Power", 0, 800, 145 },
	{ 104, "Width", 0, 1000, 14 }
	};
	inline constexpr toggle_def toggles_15[] = {
	{ -1, "", 0 }
	};
	inline constexpr slider_def sliders_16[] = {
	{ 105, "Power", 0, 800, 130 },
	{ 106, "Radius", 0, 800, 87 }
	};
	inline constexpr toggle_def toggles_16[] = {
	{ -1, "", 0 }
	};
	inline constexpr slider_def sliders_17[] = {
	{ 107, "Strength", 0, 300, 60 },
	{ 108, "Clamp", 0, 1000, 35 },
	{ 109, "Pattern", 0, 4, 2 },
	{ 110, "Offset Bias", 0, 100, 100 },
	{ 111, "Show", 0, 1, 0 }
	};
	inline constexpr toggle_def toggles_17[] = {
	{ -1, "", 0 }
	};
	inline constexpr slider_def sliders_18[] = {
	{ 112, "Amount", 0, 10, 4 },
	{ 113, "Power", 0, 800, 400 },
	{ 114, "RNegAmnt", 0, 100, 88 },
	{ 115, "GNegAmnt", 0, 100, 88 },
	{ 116, "BNegAmnt", 0, 100, 88 }
	};
	inline constexpr toggle_def toggles_18[] = {
	{ -1, "", 0 }
	};
	inline constexpr slider_def sliders_19[] = {
	{ 117, "Red", 1, 15, 8 },
	{ 118, "Green", 1, 15, 8 },
	{ 119, "Blue", 1, 15, 8 },
	{ 120, "Color Gamma", 0, 100, 25 },
	{ 121, "Saturation", 0, 100, 30 },
	{ 122, "RedC", 20, 60, 36 },
	{ 123, "GreenC", 20, 60, 36 },
	{ 124, "BlueC", 20, 60, 34 },
	{ 125, "Blend", 0, 100, 20 }
	};
	inline constexpr toggle_def toggles_19[] = {
	{ -1, "", 0 }
	};
	inline constexpr slider_def sliders_20[] = {
	{ 126, "ConValX", 0, 100, 18 },
	{ 127, "ConValY", 0, 100, 41 },
	{ 128, "ConValZ", 0, 100, 41 }
	};
	inline constexpr toggle_def toggles_20[] = {
	{ -1, "", 0 }
	};
	inline constexpr slider_def sliders_21[] = {
	{ 129, "LiftX", 0, 200, 100 },
	{ 130, "LiftY", 0, 200, 100 },
	{ 131, "LiftZ", 0, 200, 100 },
	{ 132, "GammaX", 0, 200, 100 },
	{ 133, "GammaY", 0, 200, 100 },
	{ 134, "GammaZ", 0, 200, 100 },
	{ 135, "GainX", 0, 200, 100 },
	{ 136, "GainY", 0, 200, 100 },
	{ 137, "GainZ", 0, 200, 100 }
	};
	inline constexpr toggle_def toggles_21[] = {
	{ -1, "", 0 }
	};
	inline constexpr slider_def sliders_22[] = {
	{ 138, "Gamma", 0, 200, 100 },
	{ 139, "Exposure", 0, 200, 100 },
	{ 140, "Saturation", 0, 200, 100 },
	{ 141, "Bleach", 0, 100, 0 },
	{ 142, "Defog", 0, 100, 0 },
	{ 143, "FogColorX", 0, 255, 0 },
	{ 144, "FogColorY", 0, 255, 0 },
	{ 145, "FogColorZ", 0, 255, 255 }
	};
	inline constexpr toggle_def toggles_22[] = {
	{ -1, "", 0 }
	};
	inline constexpr slider_def sliders_23[] = {
	{ 146, "Amount", 0, 200, 115 },
	{ 147, "BalanceR", 0, 200, 110 },
	{ 148, "BalanceG", 0, 200, 110 },
	{ 149, "BalanceB", 0, 200, 110 }
	};
	inline constexpr toggle_def toggles_23[] = {
	{ -1, "", 0 }
	};
	inline constexpr slider_def sliders_24[] = {
	{ 150, "Mode", 0, 2, 0 },
	{ 151, "Contrast", 0, 2000, 1150 },
	{ 152, "Formula", 1, 9, 2 }
	};
	inline constexpr toggle_def toggles_24[] = {
	{ -1, "", 0 }
	};
	inline constexpr slider_def sliders_25[] = {
	{ 153, "ColorToneX", 0, 255, 140 },
	{ 154, "ColorToneY", 0, 255, 110 },
	{ 155, "ColorToneZ", 0, 255, 90 },
	{ 156, "Grey Power", 0, 100, 11 },
	{ 157, "Sepia Power", 0, 100, 58 }
	};
	inline constexpr toggle_def toggles_25[] = {
	{ -1, "", 0 }
	};
	inline constexpr slider_def sliders_26[] = {
	{ 158, "Ratio", 15, 9000, 100 },
	{ 159, "Radius", 0, 2000, 100 },
	{ 160, "Amount", 0, 300, 100 },
	{ 161, "Slope", 1, 100, 8 },
	{ 162, "CenterX", 0, 1000, 500 },
	{ 163, "CenterY", 0, 1000, 500 }
	};
	inline constexpr toggle_def toggles_26[] = {
	{ -1, "", 0 }
	};
	inline constexpr slider_def sliders_27[] = {
	{ 164, "Method", 1, 2, 1 }
	};
	inline constexpr toggle_def toggles_27[] = {
	{ -1, "", 0 }
	};
	inline constexpr slider_def sliders_28[] = {
	{ 165, "WidthX", 0, 2048, 0 },
	{ 166, "WidthY", 0, 2048, 89 },
	{ 167, "Red", 0, 255, 0 },
	{ 168, "Green", 0, 255, 0 },
	{ 169, "Blue", 0, 255, 0 }
	};
	inline constexpr toggle_def toggles_28[] = {
	{ -1, "", 0 }
	};
	inline constexpr slider_def sliders_29[] = {
	{ 170, "Mode", 0, 5, 1 }
	};
	inline constexpr toggle_def toggles_29[] = {
	{ -1, "", 0 }
	};
	inline constexpr slider_def sliders_30[] = {
	{ 86, "Amount", 0, 100, 8 },
	{ 87, "ResolutionX", 0, 2048, 512 },
	{ 88, "ResolutionY", 0, 2048, 304 },
	{ 89, "Gamma", 0, 100, 24 },
	{ 90, "Mon Gamma", 0, 100, 22 },
	{ 91, "Brightness", 0, 100, 9 },
	{ 92, "Scan Int", 0, 100, 20 },
	{ 93, "Scan Gauss", 0, 1, 1 },
	{ 94, "Curvature", 0, 1, 0 },
	{ 95, "Curv Radius", 0, 20, 15 },
	{ 96, "Corner Size", 0, 100, 100 },
	{ 97, "Distance", 0, 40, 20 },
	{ 98, "AngleX", 0, 40, 20 },
	{ 99, "AngleY", 0, 40, 20 },
	{ 100, "Over Scan", 100, 110, 101 },
	{ 101, "Oversample", 0, 1, 1 }
	};
	inline constexpr toggle_def toggles_30[] = {
	{ -1, "", 0 }
	};
	inline constexpr slider_def sliders_31[] = {
	{ 84, "Power", 0, 100, 10 },
	{ 85, "Edge Slope", 0, 100, 15 }
	};
	inline constexpr toggle_def toggles_31[] = {
	{ -1, "", 0 }
	};
	inline constexpr slider_def sliders_32[] = {
	{ 83, "Explosion Radius", 0, 1000, 5 }
	};
	inline constexpr toggle_def toggles_32[] = {
	{ -1, "", 0 }
	};
	inline constexpr section_def sections[] = {
	{ "Look", "Realistic base shader", -1, 1, toggles_0, 3, sliders_0, 8 },
	{ "Look", "TrueColor base shader", -1, 2, toggles_1, 3, sliders_1, 8 },
	{ "GEM Shaders", "Blur", 1, -1, toggles_2, 0, sliders_2, 3 },
	{ "GEM Shaders", "ClearVision", 2, -1, toggles_3, 0, sliders_3, 0 },
	{ "GEM Shaders", "Davinci", 3, -1, toggles_4, 0, sliders_4, 0 },
	{ "GEM Shaders", "HBO", 4, -1, toggles_5, 0, sliders_5, 4 },
	{ "GEM Shaders", "Gaussian", 5, -1, toggles_6, 0, sliders_6, 7 },
	{ "GEM Shaders", "FilmGrain", 6, -1, toggles_7, 0, sliders_7, 7 },
	{ "GEM Shaders", "AmbienteLight", 7, -1, toggles_8, 0, sliders_8, 3 },
	{ "GEM Shaders", "ALVibrance", 12, -1, toggles_9, 0, sliders_9, 0 },
	{ "GEM Shaders", "NaturalLight", 13, -1, toggles_10, 0, sliders_10, 0 },
	{ "GEM Shaders", "GodRays", 9, -1, toggles_11, 0, sliders_11, 5 },
	{ "GEM Shaders", "AnamorphicFlares", 10, -1, toggles_12, 0, sliders_12, 2 },
	{ "GEM Shaders", "LensFlares", 11, -1, toggles_13, 0, sliders_13, 2 },
	{ "GEM Shaders", "MotionBlur", 14, -1, toggles_14, 0, sliders_14, 6 },
	{ "SweetFX", "Bloom", 63, -1, toggles_15, 0, sliders_15, 3 },
	{ "SweetFX", "HDR", 64, -1, toggles_16, 0, sliders_16, 2 },
	{ "SweetFX", "LumaSharpen", 65, -1, toggles_17, 0, sliders_17, 5 },
	{ "SweetFX", "TechniColor", 66, -1, toggles_18, 0, sliders_18, 5 },
	{ "SweetFX", "DPX", 67, -1, toggles_19, 0, sliders_19, 9 },
	{ "SweetFX", "MonoChrome", 68, -1, toggles_20, 0, sliders_20, 3 },
	{ "SweetFX", "LiftGammaGain", 69, -1, toggles_21, 0, sliders_21, 9 },
	{ "SweetFX", "ToneMap", 70, -1, toggles_22, 0, sliders_22, 8 },
	{ "SweetFX", "Vibrance", 71, -1, toggles_23, 0, sliders_23, 4 },
	{ "SweetFX", "Curves", 72, -1, toggles_24, 0, sliders_24, 3 },
	{ "SweetFX", "Sepia", 73, -1, toggles_25, 0, sliders_25, 5 },
	{ "SweetFX", "Vignette", 74, -1, toggles_26, 0, sliders_26, 6 },
	{ "SweetFX", "Dither", 75, -1, toggles_27, 0, sliders_27, 1 },
	{ "SweetFX", "Border", 76, -1, toggles_28, 0, sliders_28, 5 },
	{ "SweetFX", "SplitScreen", 77, -1, toggles_29, 0, sliders_29, 1 },
	{ "SweetFX", "Advanced CRT", 62, -1, toggles_30, 0, sliders_30, 16 },
	{ "SweetFX", "Cartoon", 61, -1, toggles_31, 0, sliders_31, 2 },
	{ "SweetFX", "Explosion", 60, -1, toggles_32, 0, sliders_32, 1 }
	};
	inline constexpr int section_count = 33;
}
