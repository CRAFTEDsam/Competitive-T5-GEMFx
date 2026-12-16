#pragma once

#include <utils/symbol.hpp>

namespace game
{
	namespace vars
	{
		WEAK symbol<IDirect3DDevice9*> dx_device{ 0x3963448 };
		WEAK symbol<structs::vidConfig_t> vidConfig{ 0x3966148 };
		WEAK symbol<float> h_viewangle{ 0x2911E24 };

		WEAK symbol<int> eventTime{ 0x1A79870 };
		WEAK symbol<int> num_entities{ 0x1C0314C };

		WEAK symbol<structs::scrVarGlob_t*> gScrVarGlob{ 0x32C8580 };
		WEAK symbol<structs::scrVarPub_t> gScrVarPub{ 0x32C8680 };
		WEAK symbol<unsigned short> canonical_strings{ 0x30257B0 + 0x1C };
		WEAK symbol<const unsigned char*> server_string_pool{ 0x3067C00 };

		WEAK pointer<structs::Font_s> smallDevFont{ 0x2FF55F8 };
		WEAK pointer<structs::Font_s> bigDevFont{ 0x2FF55FC };
		WEAK pointer<structs::Font_s> consoleFont{ 0x257613C };
		WEAK pointer<structs::Font_s> bigFont{ 0x2576134 };
		WEAK pointer<structs::Font_s> smallFont{ 0x2576138 };
		WEAK pointer<structs::Font_s> boldFont{ 0x2576140 };
		WEAK pointer<structs::Font_s> normalFont{ 0x2576144 };
		WEAK pointer<structs::Font_s> extraBigFont{ 0x2576148 };
	}

	namespace funcs
	{
		//g 
		WEAK symbol<int __cdecl(const char*)> G_ModelIndex{ 0x4294B0 };

		// r
		WEAK symbol<structs::Font_s* __cdecl(const char*, int)> R_RegisterFont{ 0x4DD5F0 };

		WEAK symbol<int __cdecl(const char* text, int maxChars,
			structs::Font_s* font)> R_TextWidth{ 0x6D3110 };

		WEAK symbol<void __cdecl(const char* text, int maxChars, structs::Font_s* font,
			float x, float y, float xScale, float yScale,
			float rotation, const float* color, int style)> R_AddCmdDrawText{ 0x6D6460 };

		// cg
		WEAK symbol<float __cdecl(int localClientNum,
			const structs::ScreenPlacement* scrPlace,
			float y, structs::meminfo_t* meminfo)> CG_DrawFPS{ 0x6779D0 };

		WEAK symbol<float __cdecl(structs::ScreenPlacement* scrPlace, float x, float y,
			float xScale, float yScale,
			const char* s, const float* color,
			int align, structs::Font_s* font)> CG_DrawDevString{ 0x589F90 };

		// sl
		WEAK symbol<const char* __cdecl(unsigned int stringValue,
			structs::scriptInstance_t scriptInstance)> SL_ConvertToString{ 0x687530 };

		// in
		WEAK symbol<void()> IN_Frame{ 0x58C520 };
		WEAK symbol<void(int)> IN_MouseEvent{ 0x5C24A0 };

		// vm
		WEAK symbol<void(structs::scriptInstance_t inst, unsigned int notifyListOwnerId, unsigned int stringValue,
			structs::VariableValue* top)> VM_Notify{ 0x8A87C0 };

		// com
		WEAK symbol<void()> Com_Frame_Try_Block_Function{ 0x82C850 };
		WEAK symbol<void(int channel, const char* fmt, ...)> Com_Error{ 0x651D90 };

		// snd
		WEAK symbol<void __cdecl()> SND_EndFrame{ 0x55C2E0 };
		WEAK symbol<int __cdecl(const char*)> SND_FindAliasID{ 0x653280 };
		WEAK symbol<int __cdecl(structs::SndStartAliasInfo* startAliasInfo, unsigned int voice)> SD_StartAlias{ 0x5642B0 };

		// cmd
		WEAK symbol<int __cdecl()> Cmd_Argc{ 0x5E50C0 };
		WEAK symbol<const char* __cdecl(int index)> Cmd_Argv{ 0x557360 };
		WEAK symbol<void(const char* cmdName)> Cmd_RemoveCommand{ 0x5F1A90 };
		WEAK symbol<int __cdecl(const char* cmdName)> Cmd_CommandExists{ 0x479DD0 };
		WEAK symbol<void __cdecl(const char*, void (*)(void), structs::cmd_function_s*)> Cmd_AddCommandInternal{ 0x661400 };

		// scr
		WEAK symbol<void __cdecl()> GScr_SetZombieName{ 0x8060E0 };

		// cbuf
		WEAK symbol<void __cdecl(int client_num, const char* text)> Cbuf_AddText{ 0x49B930 };

		// dvar
		WEAK symbol<const char* __cdecl(const char*)> Dvar_GetString{ 0x57FF80 };

		WEAK symbol<void __cdecl(const structs::dvar_s*, float*)> Dvar_GetUnpackedColor{ 0x407310 };

		WEAK symbol<void __cdecl(const structs::dvar_s*, int)> Dvar_SetInt{ 0x45A170 };

		WEAK symbol<void __cdecl(const structs::dvar_s*, bool)> Dvar_SetBool{ 0x4B0C10 };

		WEAK symbol<void __cdecl(const structs::dvar_s*, float)> Dvar_SetFloat{ 0x4FBD90 };

		WEAK symbol<void __cdecl(const structs::dvar_s*, float, float)> Dvar_SetVec2{ 0x4B0F20 };

		WEAK symbol<void __cdecl(const structs::dvar_s*, const char*)> Dvar_SetString{ 0x44A2A0 };

		WEAK symbol<void __cdecl(const structs::dvar_s*, float, float, float, float)> Dvar_SetColor{ 0x5E27C0 };

		WEAK symbol<void __cdecl(const char*, int)> Dvar_SetIntByName{ 0x500100 };

		WEAK symbol<void __cdecl(const char*, bool)> Dvar_SetBoolByName{ 0x454000 };

		WEAK symbol<void __cdecl(const char*, float)> Dvar_SetFloatByName{ 0x441470 };

		WEAK symbol<const char* __cdecl(structs::dvar_s* dvar)> Dvar_DisplayableValue{ 0x5B56F0 };

		WEAK symbol<structs::dvar_s* __cdecl(const char* dvarName, const char* string,
			structs::DvarSetSource source, unsigned int flags)>
			Dvar_SetFromStringByNameFromSource{ 0x426820 };

		WEAK symbol<void __cdecl(structs::dvar_s*, structs::DvarSetSource)> Dvar_Reset{ 0x51D1C0 };

		WEAK symbol<structs::dvar_s* __cdecl(const char* dvarName)> Dvar_FindVar{ 0x5AE810 };

		WEAK symbol<structs::dvar_s* __cdecl(const char* dvarName, bool value,
			unsigned __int16 flags, const char* description)> Dvar_RegisterBool{ 0x45BB20 };

		WEAK symbol<structs::dvar_s* __cdecl(const char* dvarName, const char* value,
			unsigned __int16 flags, const char* description)> Dvar_RegisterString{ 0x59B3B0 };

		WEAK symbol<structs::dvar_s* __cdecl(const char* dvarName, int value, int min, int max,
			unsigned __int16 flags, const char* description)> Dvar_RegisterInt{ 0x651910 };

		WEAK symbol<structs::dvar_s* __cdecl(const char* dvarName, float value, float min, float max,
			unsigned __int16 flags, const char* description)> Dvar_RegisterFloat{ 0x679020 };

		WEAK symbol<structs::dvar_s* __cdecl(const char* dvarName, float r, float g, float b,
			float a, unsigned __int16 flags, const char* description)> Dvar_RegisterColor{ 0x619AA0 };

		// sv
		WEAK symbol<int __cdecl(int client_num, int command_type, const char* commands)>
			SV_GameSendServerCommand{ 0x543CF0 };
	}
}
