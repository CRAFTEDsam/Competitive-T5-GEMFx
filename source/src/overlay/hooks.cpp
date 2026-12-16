#include <std_include.hpp>

#include "components/overlay.hpp"
#include "hooks.hpp"
#include "handler.hpp"

namespace overlay::hooks
{
	typedef HRESULT(APIENTRY* EndScene)(IDirect3DDevice9*);
	EndScene end_scene_hook = nullptr;

	typedef HRESULT(APIENTRY* Reset)(IDirect3DDevice9*, D3DPRESENT_PARAMETERS*);
	Reset reset_hook = nullptr;

	void** hook_table;

	namespace
	{
		bool create_window_hook(const uint16_t index, void** original, void* function)
		{
			assert(index >= 0 && original != NULL && function != NULL);

			const auto target = reinterpret_cast<void*>(hook_table[index]);
			const auto create = MH_CreateHook(target, function, original) == MH_OK;
			const auto enable = MH_EnableHook(target) == MH_OK;

			if (!create || !enable)
			{
				return false;
			}

			return true;
		}

		HRESULT APIENTRY end_scene_stub(IDirect3DDevice9* pDevice)
		{
			try
			{
				if (!handler::initialized)
				{
					handler::setup_menu(pDevice);
				}

				// device can get lost when someone loads a mod
				if (pDevice != handler::device)
				{
					handler::reinit_device();
					return end_scene_hook(pDevice);
				}

				if (components::overlay::open)
				{
					handler::draw_menu();
				}
			}
			catch (const std::exception& e)
			{
				LOG_ERROR("EndScene error: {}", e.what());
			}

			return end_scene_hook(pDevice);
		}

		HRESULT APIENTRY reset_stub(IDirect3DDevice9* pDevice, D3DPRESENT_PARAMETERS* pPresentationParameters)
		{
			ImGui_ImplDX9_InvalidateDeviceObjects();
			const auto result = reset_hook(pDevice, pPresentationParameters);
			ImGui_ImplDX9_CreateDeviceObjects();
			return result;
		}
	}

	void init()
	{
		if (!hook_table)
		{
			throw std::runtime_error("Hook table not set.");
		}

		if (!create_window_hook(42, reinterpret_cast<void**>(&end_scene_hook), end_scene_stub))
		{
			throw std::runtime_error("Couldn't hook EndScene.");
		}

		if (!create_window_hook(16, reinterpret_cast<void**>(&reset_hook), reset_stub))
		{
			throw std::runtime_error("Couldn't hook Reset.");
		}
	}
}
