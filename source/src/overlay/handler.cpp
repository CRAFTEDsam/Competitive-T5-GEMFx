#include <std_include.hpp>

#include "components/overlay.hpp"
#include "handler.hpp"
#include "hooks.hpp"
#include "style.hpp"

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

namespace overlay::handler
{
	bool initialized = false;
	bool raw_input = false;

	// winapi
	HWND window = nullptr;
	WNDPROC orig_win_proc = nullptr;

	// directx
	IDirect3DDevice9* device = nullptr;

	namespace
	{
		bool handle_raw_input(HWND hwnd, LPARAM lParam) noexcept
		{
			// data
			UINT size = 0;
			if (GetRawInputData(reinterpret_cast<HRAWINPUT>(lParam),
				RID_INPUT,
				nullptr,
				&size,
				sizeof(RAWINPUTHEADER)) == static_cast<UINT>(-1) || size == 0)
			{
				return false;
			}

			std::vector<BYTE> buffer(size);
			if (GetRawInputData(reinterpret_cast<HRAWINPUT>(lParam),
				RID_INPUT,
				buffer.data(),
				&size,
				sizeof(RAWINPUTHEADER)) != size)
			{
				return false;
			}

			auto raw = reinterpret_cast<RAWINPUT*>(buffer.data());
			if (!raw || raw->header.dwType != RIM_TYPEMOUSE)
			{
				return false;
			}

			ImGuiIO& io = ImGui::GetIO();

			// mouse pos
			POINT p;
			if (GetCursorPos(&p) && ScreenToClient(hwnd, &p))
			{
				io.AddMousePosEvent(static_cast<float>(p.x), static_cast<float>(p.y));
			}

			// buttons
			const USHORT f = raw->data.mouse.usButtonFlags;
			if (f & RI_MOUSE_LEFT_BUTTON_DOWN)   io.AddMouseButtonEvent(0, true);
			if (f & RI_MOUSE_LEFT_BUTTON_UP)     io.AddMouseButtonEvent(0, false);
			if (f & RI_MOUSE_RIGHT_BUTTON_DOWN)  io.AddMouseButtonEvent(1, true);
			if (f & RI_MOUSE_RIGHT_BUTTON_UP)    io.AddMouseButtonEvent(1, false);
			if (f & RI_MOUSE_MIDDLE_BUTTON_DOWN) io.AddMouseButtonEvent(2, true);
			if (f & RI_MOUSE_MIDDLE_BUTTON_UP)   io.AddMouseButtonEvent(2, false);
			if (f & RI_MOUSE_BUTTON_4_DOWN)      io.AddMouseButtonEvent(3, true);
			if (f & RI_MOUSE_BUTTON_4_UP)        io.AddMouseButtonEvent(3, false);
			if (f & RI_MOUSE_BUTTON_5_DOWN)      io.AddMouseButtonEvent(4, true);
			if (f & RI_MOUSE_BUTTON_5_UP)        io.AddMouseButtonEvent(4, false);

			// wheel
			if (f & RI_MOUSE_WHEEL)
			{
				SHORT wheel = static_cast<SHORT>(raw->data.mouse.usButtonData);
				io.AddMouseWheelEvent(0.0f, static_cast<float>(wheel) / static_cast<float>(WHEEL_DELTA));
			}

			return (io.WantCaptureMouse || io.WantCaptureKeyboard);
		}

		LRESULT APIENTRY wnd_proc(const HWND hwnd, const UINT uMsg, const WPARAM wParam, const LPARAM lParam)
		{
			if (components::overlay::open)
			{
				// close the menu when they tab out, looks cleaner
				if (uMsg == WM_ACTIVATEAPP && wParam == FALSE)
				{
					components::overlay::open = false;
					components::overlay::set_overlay_pos = false;
					ImGui::GetIO().MouseDrawCursor = false;
					ReleaseCapture();
				}

				if (ImGui_ImplWin32_WndProcHandler(hwnd, uMsg, wParam, lParam))
				{
					return TRUE;
				}

				// handle raw input
				if (raw_input && uMsg == WM_INPUT && handle_raw_input(hwnd, lParam))
				{
					return TRUE;
				}

				// stuff to deny the game
				switch (uMsg)
				{
				// keyboard input
				case WM_KEYDOWN:
				case WM_KEYUP:
				case WM_SYSKEYDOWN:
				case WM_SYSKEYUP:
				case WM_CHAR:
				case WM_SYSCHAR:

				// mouse scrolling
				case WM_MOUSEWHEEL:
				case WM_MOUSEHWHEEL:
					return TRUE;
				}
			}

			return CallWindowProc(orig_win_proc, hwnd, uMsg, wParam, lParam);
		}

		bool set_device()
		{
			device = *game::vars::dx_device;
			hooks::hook_table = *reinterpret_cast<void***>(device);

			if (!device)
			{
				return false;
			}

			return true;
		}
	}

	void setup_menu(IDirect3DDevice9* pDevice)
	{
		auto params = D3DDEVICE_CREATION_PARAMETERS{};
		pDevice->GetCreationParameters(&params);

		window = params.hFocusWindow;
		orig_win_proc = reinterpret_cast<WNDPROC>(
			SetWindowLongPtr(window, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(wnd_proc))
		);

		ImGui::CreateContext();
		style::apply();

		ImGui_ImplWin32_Init(window);
		ImGui_ImplDX9_Init(pDevice);

		initialized = true;
	}

	void draw_menu()
	{
		// force cursor on
		ImGuiIO& io = ImGui::GetIO();
		io.MouseDrawCursor = components::overlay::open;

		const auto previous_size = io.DisplaySize;
		ImGui_ImplWin32_NewFrame();
		if (io.DisplaySize.x <= 0 || io.DisplaySize.y <= 0)
		{
			return;
		}

		if (previous_size.x != io.DisplaySize.x || previous_size.y != io.DisplaySize.y)
		{
			components::overlay::set_overlay_pos = false;
			style::update_scale();
		}

		ImGui_ImplDX9_NewFrame();
		ImGui::NewFrame();

		components::overlay::draw();

		ImGui::EndFrame();
		ImGui::Render();
		ImGui_ImplDX9_RenderDrawData(ImGui::GetDrawData());
	}

	void init()
	{
		raw_input = game::get_dvar_bool("raw_input");

		if (!set_device())
		{
			throw std::runtime_error("Failed to set device.");
		}

		hooks::init();
	}

	void reinit_device()
	{
		shutdown();
		if (!set_device()) return;
		hooks::init();
	}

	void shutdown()
	{
		SetWindowLongPtr(window, GWLP_WNDPROC,
			reinterpret_cast<LONG_PTR>(orig_win_proc));

		ImGui_ImplDX9_Shutdown();
		ImGui_ImplWin32_Shutdown();
		ImGui::DestroyContext();

		initialized = false;
	}
}
