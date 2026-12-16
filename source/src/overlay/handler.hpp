#pragma once

namespace overlay::handler
{
	extern bool initialized;
	extern IDirect3DDevice9* device;

	void setup_menu(IDirect3DDevice9* pDevice);
	void draw_menu();

	void init();
	void reinit_device();
	void shutdown();
}
