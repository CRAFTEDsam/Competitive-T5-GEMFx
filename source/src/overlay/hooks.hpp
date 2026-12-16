#pragma once

namespace overlay::hooks
{
	extern void** hook_table;

	void init();
	void shutdown();
}
