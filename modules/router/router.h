

#pragma once

#include <stddef.h>


// command handler returns true if it claimed the message even on failure  write the reason into error  return false only if it is not yours

using CommandHandler   = bool (*)(const char * name, const char * payload, char * error);
using SettingsHandler  = bool (*)(const char * key,  const char * value);
using ActionHandler    = void (*)();
using TrackedActionHandler = void (*)(const char * code);


class Router {

	public:

		Router();

		static bool main_handler(char *, char *);


		void set_settings_handler(SettingsHandler);
		void set_command_handler(CommandHandler);

		void set_clear_counter_handler(TrackedActionHandler);
		void set_restart_handler(TrackedActionHandler);





	private:

		SettingsHandler  _settings_handler      = nullptr;
		CommandHandler   _command_handler       = nullptr;
		TrackedActionHandler _clear_counter_handler = nullptr;
		TrackedActionHandler _restart_handler       = nullptr;

		void _print_message(char * topic, char * message);
		void _get_segment(char * topic, int index, char * result, size_t result_len);

};


extern Router router;
