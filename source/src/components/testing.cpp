#include <std_include.hpp>

#include "callbacks.hpp"

#include <utils/hook.hpp>

#ifdef STAGING_BUILD
namespace components::testing
{
	namespace
	{
		void test_cmd_f()
		{
			const auto args = game::command::args();
			if (args.size() == 0)
			{
				LOG_ERROR("USAGE: test <type>");
				return;
			}

			LOG_INFO("test = {}", args.at(0));
		}

		void print_onlinegame_f()
		{
			const auto onlinegame = game::get_dvar_bool("onlinegame");
			const auto onlinegameandhost = game::get_dvar_bool("onlinegameandhost");

			LOG_INFO("onlinegame: {}", onlinegame);
			LOG_INFO("onlinegameandhost: {}", onlinegameandhost);
		}

		void iprintln_f()
		{
			const auto args = game::command::args();
			if (args.size() == 0)
			{
				LOG_ERROR("USAGE: iprintln <text>");
				return;
			}

			game::iprintln(args.at(0));
		}
	}

	class component final : public component_interface
	{
	public:
		void on_startup() override
		{
			game::command::add("test", test_cmd_f);
			game::command::add("print_onlinegame", print_onlinegame_f);
			game::command::add("iprintln", iprintln_f);
		}
	};
}

REGISTER_COMPONENT(components::testing::component)
#endif
